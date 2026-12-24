using System;
using System.IO;
using System.Linq;
using System.Text;
using System.Collections.Generic;
using GtavxrSuite.Content;

namespace GtavxrSuite {
    public static class MapPoolTests {
        static void Check(bool ok,string name){if(!ok)throw new Exception("map pool: "+name);}
        static string Item(string n,string value){return "<Item><PoolName>"+n+"</PoolName><PoolSize value='"+value+"' /></Item>";}
        static string Config(string body,string build,string platform){return "<Item><Build>"+build+"</Build><Platforms>"+platform+"</Platforms><Pools>"+body+"</Pools></Item>";}
        public static void Xml(){
            string head="\uFEFF<?xml version='1.0' encoding='UTF-8'?>\r\n<!-- untouched -->\r\n<Root>";
            string body=Item("Dummy Object","10010")+Item("Building","80000")+Item("PortalInst","900");
            string text=head+Config(body,"Any","Any")+Config(Item("Dummy Object","11000"),"nonfinal","x64")+
                Config(Item("Dummy Object","10010"),"debug","Any")+Config(Item("Dummy Object","10010"),"Any","ps4")+"</Root>";
            var changes=new List<string>();var result=MapPoolPolicy.Apply(text,changes);
            string expected=head+Config(body.Replace("10010","20000"),"Any","Any")+Config(Item("Dummy Object","20000"),"nonfinal","x64")+
                Config(Item("Dummy Object","10010"),"debug","Any")+Config(Item("Dummy Object","10010"),"Any","ps4")+"</Root>";
            Check(result==expected&&changes.Count==2,"byte-preserving edits, applicable configs only, other pools unchanged");
            Check(MapPoolPolicy.Apply(result,new List<string>())==result,"idempotent");
            foreach(string value in new[]{"20000","30000","65536","75000"}){
                string input="<Root>"+Config(Item("Dummy Object",value),"release","x64")+"</Root>";
                Check(MapPoolPolicy.Apply(input,new List<string>())==input.Replace(value,value=="75000"?"65536":value),"minimum and ceiling "+value);
            }
            string spaced="<Root>\n<Item><PoolName>Dummy Object</PoolName><PoolSize value = \"10010\" /></Item>\n</Root>";
            Check(MapPoolPolicy.Apply(spaced,new List<string>())==spaced.Replace("10010","20000"),"spaces and double quotes");
            foreach(string bad in new[]{"<Root/>","<Root>"+Item("Dummy Object","-1")+"</Root>","<Root>"+Item("Dummy Object","bad")+"</Root>","<Root><Item><PoolName>Dummy Object</PoolName></Item></Root>"}){
                bool refused=false;try{MapPoolPolicy.Apply(bad,new List<string>());}catch(InvalidDataException){refused=true;}Check(refused,"invalid/missing pool rejected");
            }
        }
        public static byte[] Pack(string name,byte[] payload){
            byte[] names=Encoding.ASCII.GetBytes("\0"+name+"\0");var b=new byte[512+payload.Length];
            Action<int,uint> w=(at,v)=>BitConverter.GetBytes(v).CopyTo(b,at);
            w(0,0x52504637);w(4,2);w(8,(uint)names.Length);w(12,RpfArchive.EncOpen);
            w(20,0x7FFFFF00);w(24,1);w(28,1);b[32]=1;b[37]=1;w(40,(uint)payload.Length);
            names.CopyTo(b,48);payload.CopyTo(b,512);return b;
        }
        public static void Payload(string root){
            Directory.CreateDirectory(root);
            Func<string,byte[],ContentFile> f=(name,data)=>{string path=Path.Combine(root,name);File.WriteAllBytes(path,data);return new ContentFile {Mount="dlcpacks:/",Relative=name,Source=path};};
            var audio=f("sound.rpf",Pack("sound.awc",new byte[]{1}));
            var map=f("map.rpf",Pack("example.YMAP",new byte[]{1}));
            var nested=f("nested.rpf",Pack("inside.rpf",Pack("example.ymap",new byte[]{1})));
            Check(MapPoolPolicy.Reasons(new[]{audio},false,()=>null).Count==0,"audio pack has no map");
            Check(MapPoolPolicy.Reasons(new[]{map},false,()=>null).Count==1,"map in DLC");
            Check(MapPoolPolicy.Reasons(new[]{nested},false,()=>null).Count==1,"nested map in DLC");
            Check(MapPoolPolicy.Reasons(new ContentFile[0],false,()=>null).Count==0,"disabled maps absent from final payload");
            Check(MapPoolPolicy.Reasons(new ContentFile[0],true,()=>null).SequenceEqual(new[]{"online-maps"}),"Online Maps without imported source");
            Check(MapPoolPolicy.Reasons(new[]{new ContentFile{Mount="platform:/",Relative="custom.ymap"}},false,()=>null).Count==1,"loose final YMAP");
            bool refused=false;try{MapPoolPolicy.Reasons(new[]{f("bad.rpf",new byte[16])},false,()=>null);}catch(InvalidDataException){refused=true;}Check(refused,"corrupt archive fails closed");
        }
        public static void Selection(string root){
            var env=Env.ForFixture(root);var lib=new Library(env);var blobs=new Blobs(env);var content=new ContentSources(env);
            string seed=Path.Combine(root,"seed.ini");File.WriteAllText(seed,"[VR]\r\nmods_mp_maps166=1\r\n");
            var v=new VersionManifest{id="gtavxr-1-0-6",content="profile",vr_settings_seed=blobs.PutFile(seed,"vr-settings.ini")};
            var p=new Profile{id="pool-test",has_vr_settings=false};var none=new List<ModManifest>();
            Check(content.OnlineMaps(p,v,none),"version seed");
            string mine=lib.VrSettingsFile(p.id);Directory.CreateDirectory(Path.GetDirectoryName(mine));File.WriteAllText(mine,"[VR]\r\nmods_mp_maps166=0\r\n");p.has_vr_settings=true;
            Check(!content.OnlineMaps(p,v,none),"profile off overrides seed on");
            File.WriteAllText(mine,"[VR]\r\nmods_mp_maps166=1\r\n");Check(content.OnlineMaps(p,v,none),"profile on");
            File.WriteAllText(mine,"[VR]\r\nmods_mp_maps166=0\r\n");
            var script=new ModManifest{kind="script",source=new ContentSourceInfo{catalog="owi"}};
            Check(content.OnlineMaps(p,v,new[]{script}),"active OWI forces on");
            Check(!content.OnlineMaps(p,v,none),"omitted OWI does not force on");
            var plan=content.Plan(p,none);string off=content.Key(plan,v);plan.Options.OnlineMaps=true;
            Check(off!=content.Key(plan,v),"Online Maps participates in cache identity");
            Check(content.Build(p,v,none,null,false)==null,"no sources and no Online Maps removes previous overlay");
            v.content=null;Check(!content.OnlineMaps(p,v,new[]{script}),"historical versions without content support keep their existing path");v.content="profile";
            var fixedContent=new List<ModManifest>{new ModManifest{kind="content-native"}};
            var selection=typeof(PlaySession).GetMethod("BuildSelection",System.Reflection.BindingFlags.NonPublic|System.Reflection.BindingFlags.Instance)
                .Invoke(new PlaySession(env),new object[]{p,v,fixedContent,null});
            Check(Object.ReferenceEquals(selection.GetType().GetProperty("mods").GetValue(selection,null),fixedContent),"prebuilt content never receives a second manifest");
        }
    }
}
