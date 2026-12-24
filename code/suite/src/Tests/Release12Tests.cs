using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;

namespace GtavxrSuite {
    // 1.1 RC-12: cloud files, linked libraries, files set aside, interrupted writes, NVIDIA shadows, graphics card, why the
    // headset showed nothing, closing by the player, reasons of omitted mods and old sessions. Owned folders only.
    static partial class EngineTests {
        [DllImport("kernel32.dll",CharSet=CharSet.Unicode,SetLastError=true)]
        static extern bool SetVolumeMountPointW(string mount,string volume);

        static void Release12(Action<string,Action> t,string fresh) {
            Directory.CreateDirectory(fresh);
            Func<string,World> world=name=>new World(Path.Combine(fresh,name));
            t("OneDrive: unreadable save or settings stops with the file named; any other file is left out and noted",()=>CloudFilesTest(Path.Combine(fresh,"cloud")));
            t("a settings file cut in the middle of a write keeps the previous one whole",()=>InterruptedWrite(Path.Combine(fresh,"write")));
            t("force close is the player's decision; a crash the game had written down is still a failure",()=>ForcedClose(Path.Combine(fresh,"forced")));
            t("force close in a real session says stopped and whether something was saved",()=>world("forced-play").ForcedCloseSession());
            t("mods with generic code are read; a really missing member still blocks",()=>GenericMods(Path.Combine(fresh,"generic")));
            t("linked library: real folder used and stored; network, broken and inner links refused; installed record follows",()=>LinkedLibrary(Path.Combine(fresh,"link")));
            t("Suite data inside GTA, or GTA inside it, is refused when the folder is chosen",()=>DataInsideGame(Path.Combine(fresh,"overlap")));
            t("files of others: listed together, set aside, install, uninstall and put back; GTA's own never offered",()=>world("aside").SetAsideFiles());
            t("NVIDIA PCSS: replaced only in the VR copy, given back, and the player's own change respected",()=>world("shadows").NvidiaShadows());
            t("graphics preference keeps other values, is asked once and can be taken away",()=>GraphicsPreference(Path.Combine(fresh,"gpu")));
            t("why the headset showed nothing: every cause, last activation only, normal sessions silent",()=>HeadsetReasons(Path.Combine(fresh,"headset")));
            t("a session keeps why VR did not show",()=>world("headset-play").HeadsetSession());
            t("old sessions: last ten stay; open, recovered, aside and unique saves are never offered",()=>world("history").OldSessionsTest());
            t("a mod file type GTAVXR cannot apply is listed, not fatal",()=>UnsupportedList(Path.Combine(fresh,"unsupported")));
            t("texts: every new text in three languages, codes with details in words",Texts);
        }

        static void Write12(string dir,string rel,string text) {
            string p=SafeFs.Under(dir,rel);Directory.CreateDirectory(Path.GetDirectoryName(p));File.WriteAllText(p,text);
        }
        static T Throws<T>(Action action,string what) where T:Exception {
            try { action(); }
            catch(T error) { return error; }
            throw new Exception("expected "+typeof(T).Name+": "+what);
        }

        static void CloudFilesTest(string root) {
            Directory.CreateDirectory(root);
            Write12(root,"Profiles/ABCD/SGTA50000","save");Write12(root,"settings.xml","settings");Write12(root,"Screenshots/one.jpg","photo");Write12(root,"cfg.dat","x");
            var identity=UserTree.Identity;
            try {
                foreach(int code in new[]{362,389,404}) {
                    string blocked=null;int current=code;
                    UserTree.Identity=file=>{
                        if(blocked!=null&&file.EndsWith(blocked,StringComparison.OrdinalIgnoreCase)) throw new IOException("cloud",unchecked((int)0x80070000)|current);
                        return identity(file);
                    };
                    foreach(string name in new[]{"SGTA50000","settings.xml"}) {
                        blocked=name;var left=new List<string>();
                        var stopped=Throws<CloudFileException>(()=>UserTree.Snapshot(root,false,left),name);
                        Check(stopped.Files.Count==1&&stopped.Files[0].EndsWith(name)&&left.Count==0,"the save or setting is named and never skipped");
                        L.Lang="es";string words=Shell.Explain(stopped);
                        Check(words.Contains(name)&&words.Contains("OneDrive")&&words.Contains("Conservar siempre en este dispositivo"),"both ways out, got "+words);
                    }
                    blocked="one.jpg";var omitted=new List<string>();
                    var files=UserTree.Snapshot(root,false,omitted);
                    Check(omitted.Count==1&&omitted[0]=="Screenshots/one.jpg"&&files.Count==3,"a foreign file is left out and noted");
                    Throws<CloudFileException>(()=>UserTree.Snapshot(root,false,null),"nothing is skipped where a copy would later delete it");
                }
                UserTree.Identity=file=>{throw new IOException("busy",unchecked((int)0x80070020));};
                Check(!(Throws<IOException>(()=>UserTree.Snapshot(root,false,new List<string>()),"sharing violation") is CloudFileException),"another read error is not called OneDrive");
            }
            finally { UserTree.Identity=identity;L.Lang="es"; }
        }

        static void InterruptedWrite(string root) {
            Directory.CreateDirectory(root);
            string file=Path.Combine(root,"vr-settings.ini"),source=Path.Combine(root,"source.ini");
            File.WriteAllText(file,"[VR]\nold=1\n");File.WriteAllText(source,"[VR]\nnew=1\n");
            try {
                SafeFs.BeforeCommit=()=>{throw new IOException("power cut");};
                Throws<IOException>(()=>SafeFs.WriteText(file,"[VR]\nhalf"),"write stopped");
                Throws<IOException>(()=>SafeFs.CopyOver(source,file),"copy stopped");
                Check(File.ReadAllText(file)=="[VR]\nold=1\n","previous file whole");
            }
            finally { SafeFs.BeforeCommit=null; }
            Check(Directory.GetFiles(root).Length==2,"no leftovers");
            SafeFs.CopyOver(source,file);Check(File.ReadAllText(file)=="[VR]\nnew=1\n","complete replacement");
            SafeFs.WriteText(Path.Combine(root,"fresh.ini"),"é");Check(File.ReadAllBytes(Path.Combine(root,"fresh.ini")).Length==2,"UTF-8 without a mark, new file");
        }

        static void ForcedClose(string root) {
            string native=Path.Combine(root,"native");Directory.CreateDirectory(native);
            var r=new SessionRecord{exit_code=-1,aborted=true,exit_hang="forced-by-user",native_session=native};
            SessionOutcome.Apply(r,root);Check(r.result=="stopped"&&r.error==null,"forced close, got "+r.result+" "+r.error);
            File.WriteAllText(Path.Combine(native,"startup-window.log"),"elapsed_ms=2000 no_window cpu_ms=1\n");
            r=new SessionRecord{exit_code=-1,aborted=true,exit_hang="forced-by-user",native_session=native};
            SessionOutcome.Apply(r,root);Check(r.result=="stopped","closed before the window appeared");
            File.WriteAllText(Path.Combine(native,"native-runtime.log"),"[1] Fatal Error: Pool Full\n");
            r=new SessionRecord{exit_code=-1,aborted=true,exit_hang="forced-by-user",native_session=native};
            SessionOutcome.Apply(r,root);Check(r.result=="failed"&&r.error.StartsWith("GAME_FATAL:"),"a crash written before the close is not hidden");
        }

        // Compiled here with .NET's own compiler: a ScriptHookVDotNet-like library and a mod with generic classes and methods.
        static void Compile(string output,string source,params string[] references) {
            using(var compiler=new Microsoft.CSharp.CSharpCodeProvider()) {
                var options=new System.CodeDom.Compiler.CompilerParameters { GenerateExecutable=false,OutputAssembly=output,GenerateInMemory=false,TreatWarningsAsErrors=false };
                options.ReferencedAssemblies.Add("System.Core.dll");options.ReferencedAssemblies.AddRange(references);
                var result=compiler.CompileAssemblyFromSource(options,source);
                if(result.Errors.HasErrors) throw new Exception("fixture compile: "+result.Errors[0]);
            }
        }
        static void GenericMods(string root) {
            Directory.CreateDirectory(root);
            var env=Env.ForFixture(Path.Combine(root,"world"));var blobs=new Blobs(env);
            string runtime=env.Dir("runtime"),host=SafeFs.Under(runtime,"scripthost/ScriptHookVDotNet3.dll");
            Directory.CreateDirectory(Path.GetDirectoryName(host));
            string full=Path.Combine(root,"full"),less=Path.Combine(root,"less");Directory.CreateDirectory(full);Directory.CreateDirectory(less);
            const string head="using System;[assembly:System.Reflection.AssemblyVersion(\"3.6.0.0\")]namespace GTA{public class Script{public event EventHandler Tick;protected void Fire(){if(Tick!=null)Tick(this,null);}}public class Pool<T>{public T First;public T Take(T t){return t;}";
            Compile(Path.Combine(full,"ScriptHookVDotNet3.dll"),head+"public T Extra(T t){return t;}}public static class Tools{public static T Same<T>(T t) where T:struct{return t;}}}");
            Compile(Path.Combine(less,"ScriptHookVDotNet3.dll"),head+"}public static class Tools{public static T Same<T>(T t) where T:struct{return t;}}}");
            const string mod="using System;using System.Linq;using System.Collections.Generic;using GTA;"+
                "public class Bag<T,U> where T:class where U:struct{readonly List<T> items=new List<T>();readonly Dictionary<T,List<U>> map=new Dictionary<T,List<U>>();readonly Pool<T> pool=new Pool<T>();"+
                "public void Add(T t,U u){items.Add(pool.Take(t));List<U> l;if(!map.TryGetValue(t,out l))map[t]=l=new List<U>();l.Add(Tools.Same<U>(u));pool.First=t;}"+
                "public IEnumerable<V> Map<V>(Func<T,V> f){return items.Select(f).Where(v=>v!=null).ToArray();}}"+
                "public class Mod:Script{public Mod(){Tick+=(s,e)=>{var b=new Bag<string,int>();b.Add(\"a\",1);b.Map(x=>x.Length).Count();};}}";
            string plain=Path.Combine(root,"GenericMod.dll"),needs=Path.Combine(root,"NeedsExtra.dll");
            Compile(plain,mod,Path.Combine(full,"ScriptHookVDotNet3.dll"));
            Compile(needs,mod+"public class More<T>{Pool<T> p=new Pool<T>();public T Get(T t){return p.Extra(t);}}",Path.Combine(full,"ScriptHookVDotNet3.dll"));
            Func<string,ModManifest> manifest=file=>new ModManifest{kind="script",script_files=new List<FileRef>{blobs.PutFile(file,Path.GetFileName(file))}};
            File.Copy(Path.Combine(full,"ScriptHookVDotNet3.dll"),host);
            Check(new ModCompatibility(env,runtime).Check(manifest(plain))==null,"generic mod accepted, got "+new ModCompatibility(env,runtime).Check(manifest(plain)));
            Check(new ModCompatibility(env,runtime).Check(manifest(needs))==null,"generic mod that uses every member accepted");
            File.Copy(Path.Combine(less,"ScriptHookVDotNet3.dll"),host,true);
            Check(new ModCompatibility(env,runtime).Check(manifest(plain))==null,"still accepted without a member it does not use");
            string issue=new ModCompatibility(env,runtime).Check(manifest(needs));
            Check(issue!=null&&issue.StartsWith("MOD_CLR_UNRESOLVED",StringComparison.Ordinal),"a member missing from a generic type is still found, got "+issue);
        }

        static void Junction(string link,string target) {
            using(var p=Process.Start(new ProcessStartInfo("cmd.exe","/c mklink /J \""+link+"\" \""+target+"\""){UseShellExecute=false,CreateNoWindow=true,RedirectStandardOutput=true,RedirectStandardError=true})) {
                p.WaitForExit();
                if(p.ExitCode!=0) throw new NotExercisedException("Windows could not create a junction here");
            }
        }
        static void LinkedLibrary(string root) {
            string real=Path.Combine(root,"disk","SteamLibrary"),game=Path.Combine(real,"steamapps","common","Grand Theft Auto V"),link=Path.Combine(root,"linked");
            Write12(game,"GTA5.exe","fixture");Junction(link,real);
            string through=Path.Combine(link,"steamapps","common","Grand Theft Auto V");
            try {
                Check(GameFolder.Linked(through)&&!GameFolder.Linked(game),"link seen");
                Check(String.Equals(GameFolder.Real(through),game,StringComparison.OrdinalIgnoreCase),"real folder, got "+GameFolder.Real(through));
                Check(GameFolder.Real(game+"\\")==game,"a plain folder stays as it is");
                Throws<InvalidDataException>(()=>SafeFs.Root(through),"the protection itself still refuses the link");
                // a link inside the game folder is refused after the real folder was found
                string inner=Path.Combine(game,"common");Junction(inner,Path.Combine(root,"disk"));
                Throws<InvalidDataException>(()=>SafeFs.Under(GameFolder.Real(through),"common/data/x.txt"),"link inside the game");
                Directory.Delete(inner);
                // settings and installed record written by an earlier version through the link
                var env=Env.ForFixture(Path.Combine(root,"world"));
                var settings=env.LoadSettings();settings.game_dir=through;env.SaveSettings(settings);env.GameDir=through;
                Json.New(SafeFs.Under(env.Dir("game"),"state.json"),new GameState{schema="gtavxr-suite2-game-v1",game_dir=through,version="x",mods=new List<string>(),files=new List<FileRef>()});
                Json.New(SafeFs.Under(env.Dir("embedded"),"gtavxr-1-1-0.json"),new InstalledEmbeddedRelease{game=through,bundle_sha256="A",retail_stamp=new List<string>()});
                Json.New(SafeFs.Under(env.Dir("embedded"),"other.json"),new InstalledEmbeddedRelease{game=@"C:\\Other",bundle_sha256="B",retail_stamp=new List<string>()});
                Check(GameFolder.Adopt(env)&&env.GameDir==GameFolder.Real(game),"adopted");
                Check(env.LoadSettings().game_dir==env.GameDir&&new GameLayer(env).State().game_dir==env.GameDir,"settings and state follow");
                Check(Json.Read<InstalledEmbeddedRelease>(SafeFs.Under(env.DataRoot,"embedded/gtavxr-1-1-0.json")).game==env.GameDir&&
                      Json.Read<InstalledEmbeddedRelease>(SafeFs.Under(env.DataRoot,"embedded/other.json")).game==@"C:\\Other","only this game's record follows");
                Check(!GameFolder.Adopt(env),"nothing to do the second time");
                // changed after choosing: the stored path is the real one, so the link no longer matters
                Directory.Delete(link);Junction(link,Path.Combine(root,"world"));
                Check(File.Exists(Path.Combine(env.GameDir,"GTA5.exe")),"a changed link changes nothing");
                Directory.Delete(link);
                string gone=Path.Combine(root,"gone");Directory.CreateDirectory(gone);Junction(link,gone);Directory.Delete(gone);
                var broken=Throws<InvalidDataException>(()=>GameFolder.Real(Path.Combine(link,"game")),"broken link");
                Check(broken.Message.StartsWith(GameFolder.Broken)&&Shell.Explain(broken).StartsWith(L.S("err.link.broken")),"broken link explained, got "+broken.Message);
                env.GameDir=Path.Combine(link,"game");Throws<InvalidDataException>(()=>GameFolder.Adopt(env),"broken link at start");
            }
            finally { if(Directory.Exists(link)||GameFolder.Linked(link)) Directory.Delete(link); }
        }

        static void DataInsideGame(string root) {
            string game=Path.Combine(root,"GTA");Directory.CreateDirectory(game);
            Check(GameFolder.Overlaps(Path.Combine(game,"data"),game)&&GameFolder.Overlaps(game,Path.Combine(game,"data"))&&GameFolder.Overlaps(game,game+"\\"),"inside either way");
            Check(!GameFolder.Overlaps(game,game+" data")&&!GameFolder.Overlaps(null,game),"a similar name is another folder");
            var env=Env.ForFixture(Path.Combine(root,"world"));
            string holder=Path.GetDirectoryName(env.DataRoot);
            Check(Throws<InvalidDataException>(()=>GameFolder.Choose(env,holder),"game that contains the data").Message==GameFolder.DataInside,"named");
            Check(GameFolder.Choose(env,env.GameDir)==SafeFs.Root(env.GameDir),"a good folder");
            string data=Path.Combine(game,"GTAVXR Suite");Directory.CreateDirectory(data);
            Json.New(Path.Combine(data,"settings.json"),new SuiteSettings{schema="gtavxr-suite2-settings-v1",language="en"});
            var location=new DataLocation(Path.Combine(root,"default","Suite"));
            Check(Throws<InvalidDataException>(()=>location.SelectExisting(data,new[]{game}),"existing data inside a found game").Message==GameFolder.DataInside,"refused when chosen");
            Check(!File.Exists(location.Pointer),"nothing stored");
            Json.Atomic(Path.Combine(data,"settings.json"),new SuiteSettings{schema="gtavxr-suite2-settings-v1",language="en",game_dir=game});
            Throws<InvalidDataException>(()=>location.SelectExisting(data),"the library's own game");
            Check(Shell.Explain(new InvalidDataException("BUNDLE_STAGING_PATH"))==L.S("err.data.game"),"the old code is a sentence too");
        }

        static void GraphicsPreference(string root) {
            Check(GraphicsCards.Preference("SwapEffectUpgradeEnable=1;GpuPreference=2;")=="2"&&GraphicsCards.Preference(null)==null&&GraphicsCards.Preference("GpuPreferences=1;")==null,"read");
            Check(GraphicsCards.WithPreference("SwapEffectUpgradeEnable=1;GpuPreference=1;","2")=="SwapEffectUpgradeEnable=1;GpuPreference=2;","other values kept");
            Check(GraphicsCards.WithPreference(null,"2")=="GpuPreference=2;"&&GraphicsCards.WithPreference("GpuPreference=2;",null)==null,"alone");
            var env=Env.ForFixture(root);
            env.GraphicsCards=()=>new List<GraphicsCard>{new GraphicsCard{id="10DE:2704",name="A"},new GraphicsCard{id="8086:A780",name="B"}};
            Func<string,string,bool,SessionRecord> after=(problem,detail,image)=>new SessionRecord{headset_problem=problem,headset_detail=detail,headset_started=image};
            const string wrong="XR_ADAPTER_OR_FEATURE game=8086:A780 headset=10DE:2704 high=headset";
            // Two cards alone never bring the question: it takes the headset's own answer, and a fix that works.
            foreach(var fine in new[]{null,after(null,null,true),after(null,null,false),after(HeadsetReport.Headset,"xrGetSystem:-35",false),after(HeadsetReport.Lost,"x",false),
                after(HeadsetReport.Black,"session state=1",false),after(HeadsetReport.Device,"XR_DEVICE_REMOVED",false),after(HeadsetReport.Other,"XR_FEATURE_LEVEL",false),after(HeadsetReport.Adapter,wrong,true)})
                Check(!GraphicsCards.Mismatch(fine)&&!GraphicsCards.CanFix(env,fine),"no question without the problem");
            var failed=after(HeadsetReport.Adapter,wrong,false);
            Check(GraphicsCards.CanFix(env,failed)&&String.Join("/",GraphicsCards.Names(env,wrong))=="B/A","offered to who has it, with the names");
            foreach(string other in new[]{"XR_ADAPTER_OR_FEATURE","XR_ADAPTER_OR_FEATURE game=10DE:2704 headset=8086:A780 high=game",wrong.Replace("high=headset","high=other")})
                Check(GraphicsCards.Mismatch(after(HeadsetReport.Adapter,other,false))&&!GraphicsCards.CanFix(env,after(HeadsetReport.Adapter,other,false)),"not offered when it would not help");
            Check(GraphicsCards.Names(env,wrong.Replace("2704","9999"))==null,"unknown card: no invented name");
            string exe=GraphicsCards.GameExe(env);env.SetGpuPreference(exe,"AutoHDREnable=1;");
            GraphicsCards.Set(env,true);
            Check(env.GpuPreference(exe)=="AutoHDREnable=1;GpuPreference=2;"&&GraphicsCards.Preferred(env)&&!GraphicsCards.CanFix(env,failed),"set once");
            GraphicsCards.Forget(env);Check(env.GpuPreference(exe)=="AutoHDREnable=1;"&&env.LoadSettings().gpu_preference==null,"taken away with the game");
            GraphicsCards.Set(env,false);Check(!GraphicsCards.Preferred(env),"undone");
            env.SetGpuPreference(exe,"GpuPreference=2;");GraphicsCards.Forget(env);Check(env.GpuPreference(exe)=="GpuPreference=2;","the player's own choice in Windows is never removed");
            Check(GraphicsCards.Installed().All(card=>!String.IsNullOrEmpty(card.name)&&System.Text.RegularExpressions.Regex.IsMatch(card.id,"\\A[0-9A-F]{4}:[0-9A-F]{4}\\z")),"this PC's cards can be listed");
        }

        const string Good="REFERENCE_READY\r\n";
        static void HeadsetReasons(string root) {
            string detail;
            Func<string,string> fault=error=>"event=XR_INITIALIZE generation=0 pair=0\nevent=XR_TRANSIENT_FAULT_DETAIL where=XR_INITIALIZE generation=0 error="+error+"\n";
            Check(HeadsetReport.Classify(fault("XR_ADAPTER_OR_FEATURE"),"",out detail)==HeadsetReport.Adapter,"adapter");
            Check(HeadsetReport.Classify(fault("xrGetSystem:-35"),"",out detail)==HeadsetReport.Headset&&detail=="xrGetSystem:-35","headset");
            Check(HeadsetReport.Classify(fault("XR_LOADER"),"",out detail)==HeadsetReport.Headset,"loader");
            Check(HeadsetReport.Classify(fault("xrCreateSwapchain:-2"),"",out detail)==HeadsetReport.Other,"other");
            Check(HeadsetReport.Classify("event=XR_FAULT_DETAIL where=FRAME generation=4 error=XR_DEVICE_REMOVED\n",Good,out detail)==HeadsetReport.Device,"device");
            Check(HeadsetReport.Classify("event=XR_CONNECTION_LOST_DETAIL where=SESSION generation=4 error=XR_CONNECTION_LOST xrSyncActions\n",Good,out detail)==HeadsetReport.Lost,"lost");
            string wait="STATE value=5\r\nHEAD_WAIT missing=session elapsed_ms=0 state=1 should_render=0 views=0 flags=0x0 eyes_mm=0.0 cant_deg=0.0\r\n";
            Check(HeadsetReport.Classify("",wait,out detail)==null,"waking up is normal");
            foreach(string missing in new[]{"should_render","position","eye_distance","tracking"}) {
                string line=wait+"HEAD_WAIT missing="+missing+" elapsed_ms=25000 state=5 should_render=1 views=2 flags=0x3 eyes_mm=63.0 cant_deg=10.0\r\n";
                Check(HeadsetReport.Classify("",line,out detail)==HeadsetReport.Black&&HeadsetReport.Missing(detail)==missing&&detail.Contains("cant_deg=10.0"),"black: "+missing);
                Check(HeadsetReport.Classify("",line+Good,out detail)==null,"it started in the end");
                var row=new SessionRecord{headset_problem=HeadsetReport.Black,headset_detail=missing+" state=5",runtime_name="SteamVR"};
                string said=Shell.HeadsetText(row);Check(said.Contains("SteamVR")&&said.Contains(missing)&&!said.Contains("vr."),"words for "+missing+", got "+said);
            }
            foreach(string kind in new[]{HeadsetReport.Adapter,HeadsetReport.Headset,HeadsetReport.Device,HeadsetReport.Other})
                Check(Shell.HeadsetText(new SessionRecord{headset_problem=kind}).Length>60,"words for "+kind);
            Check(Shell.HeadsetText(new SessionRecord{headset_problem=HeadsetReport.Lost})==null&&Shell.HeadsetText(new SessionRecord())==null&&
                  Shell.HeadsetText(new SessionRecord{headset_problem=HeadsetReport.Other,headset_started=true})==null,"switching the headset off is not a problem to explain");
            // the last activation decides, also past 9999
            Write12(root,"native/activation-0001/native.log",fault("XR_ADAPTER_OR_FEATURE"));Write12(root,"native/activation-0002/xr.log",Good);
            var r=new SessionRecord();HeadsetReport.Read(r,root);Check(r.headset_problem==null&&r.headset_started,"second F10 worked");
            Write12(root,"native/activation-0010/native.log",fault("xrGetSystem:-35"));
            HeadsetReport.Read(r,root);Check(r.headset_problem==HeadsetReport.Headset&&!r.headset_started,"last one");
            string report=Support116.Format(new SessionRecord{headset_problem=HeadsetReport.Other,headset_detail=@"XR_LOADER C:\\Examples\\Somebody\\x.dll",omitted_reasons=new Dictionary<string,string>{{"m","Secret name · MOD_CLR_UNRESOLVED · C:\\Examples\\Somebody"}}},null);
            Check(report.Contains("Headset = other / XR_LOADER")&&report.Contains("MOD_CLR_UNRESOLVED")&&!report.Contains("Somebody")&&!report.Contains("Secret"),"the report has codes, never paths or names: "+report);
        }

        static void UnsupportedList(string root) {
            var env=Env.ForFixture(root);
            Json.New(SafeFs.Under(env.Dir("content-build/reports"),"built.json"),new{skipped=new[]{new{target="common/data/carcols.ymt",reason=Content.ContentBuilder.Unsupported},new{target="x.ydr",reason="something else"}}});
            var list=ContentSources.Unsupported(env,new[]{new ModManifest{id="built",built_key="k"},new ModManifest{id="plain"}});
            Check(list!=null&&list.Count==1&&list[0]=="common/data/carcols.ymt","only what GTAVXR cannot apply");
            Check(ContentSources.Unsupported(env,new ModManifest[0])==null,"nothing to say");
        }

        static void Texts() {
            string before=L.Lang;
            try {
                foreach(string lang in new[]{"es","en","pt"}) {
                    L.Lang=lang;
                    Check(L.Code("My Mod · MOD_CLR_UNRESOLVED · GTA.Tools").StartsWith("My Mod · "+L.S("code.MOD_CLR_UNRESOLVED")+" (MOD_CLR_UNRESOLVED) · GTA.Tools"),"code with detail in "+lang);
                    Check(L.Code("My Mod · MOD_MISSING")=="My Mod · "+L.S("code.MOD_MISSING")+" (MOD_MISSING)"&&L.Code("plain line")=="plain line","code alone and plain line");
                }
                L.Lang="es";Check(L.S("support.last")=="Última sesión local","accents in the report");
                var v=new VersionManifest{notes=new List<string>{"es"},notes_en=new List<string>{"en"},notes_pt=new List<string>{"pt"}};
                Check(v.Notes("pt")[0]=="pt"&&v.Notes("en")[0]=="en"&&v.Notes("es")[0]=="es","version notes in each language");
                v.notes_pt=null;Check(v.Notes("pt")[0]=="en","Portuguese without its own notes reads English");
            }
            finally { L.Lang=before; }
        }

        sealed partial class World {
            public void ForcedCloseSession() {
                foreach(bool saves in new[]{true,false}) {
                    var ps=new PlaySession(env);bool saving=saves;
                    ps.Starter=psi=>{psi.Arguments+=" --fixture-hang";return Process.Start(psi);};
                    // hanging game: writes its save, then stays. The second time it can only leave the save the profile already has.
                    ps.AfterLaunched=child=>{
                        if(!saving) { if(!ps.Abort()) throw new Exception("could not close");return; }
                        var th=new System.Threading.Thread(()=>{System.Threading.Thread.Sleep(1500);ps.Abort();});th.IsBackground=true;th.Start();
                    };
                    var r=ps.Play(b.id,null);
                    Check(r.phase=="CLOSED"&&r.aborted&&r.result=="stopped"&&r.error==null,"closed by the player, got "+r.result+" "+r.error);
                    if(saving) Check(r.story_saved==true,"what was saved is said");
                    else Check(r.story_saved==false,"and when nothing new was");
                }
                var again=new PlaySession(env).Play(b.id,null);
                Check(again.result=="played"&&again.story_saved==true,"a normal session still says played, got "+again.result);
            }

            public void SetAsideFiles() {
                string one=SafeFs.Under(env.GameDir,"common/data/only125.txt"),two=SafeFs.Under(env.GameDir,"common/data/one.txt");
                Write(env.GameDir,"common/data/only125.txt",Encoding.UTF8.GetBytes("FOREIGN 1"));Write(env.GameDir,"common/data/one.txt",Encoding.UTF8.GetBytes("FOREIGN 2"));
                var conflict=Throws<GameConflictException>(()=>new PlaySession(env).Play(a.id,null),"conflict");
                Check(conflict.Files.Count==2&&conflict.Files.Contains("common/data/one.txt")&&new GameLayer(env).State()==null&&!new GameLayer(env).Pending,"both at once, nothing written");
                var aside=new SetAside(env);
                Check(!SetAside.Movable("GTA5.exe")&&!SetAside.Movable("update/update.rpf")&&!SetAside.Movable("x64a.rpf")&&!SetAside.Movable("bink2w64.dll")&&SetAside.Movable("common/shaders/preload.list")&&SetAside.Movable("GTAVXRHost.dll"),"GTA's own files are never offered");
                Throws<InvalidDataException>(()=>aside.Move(new[]{"x64a.rpf"}),"GTA file");
                Throws<InvalidDataException>(()=>aside.Move(new[]{"common/../GTA5.exe"}),"path tricks");
                Check(File.Exists(Path.Combine(env.GameDir,"x64a.rpf"))&&aside.Count()==0,"untouched");
                aside.Move(conflict.Files);
                Check(aside.Count()==2&&!File.Exists(one)&&!File.Exists(two),"set aside");
                Check(new PlaySession(env).Play(a.id,null).result=="played","plays after that");
                var back=aside.Return();
                Check(back.returned.Count==0&&back.occupied.Count==2&&aside.Count()==2,"places taken: they stay safe");
                Check(File.ReadAllText(two)!="FOREIGN 2","GTAVXR's own file not replaced");
                // one of ours changed by another program is found before anything moves, and can be set aside too
                File.SetAttributes(two,FileAttributes.Normal);File.Delete(two);File.WriteAllText(two,"CHANGED");
                conflict=Throws<GameConflictException>(()=>new PlaySession(env).Play(b.id,null),"changed file");
                Check(conflict.Files.Count==1&&conflict.Files[0]=="common/data/one.txt"&&!new GameLayer(env).Pending,"changed file named, no half change");
                aside.Move(conflict.Files);
                Check(new PlaySession(env).Play(b.id,null).result=="played"&&aside.Count()==3,"plays again");
                new GameLayer(env).Uninstall(null);
                back=aside.Return();
                Check(back.returned.Count==2&&back.occupied.Count==1,"back after uninstalling; two with one name: the second stays, got "+back.returned.Count+"/"+back.occupied.Count);
                Check(File.ReadAllText(one)=="FOREIGN 1"&&File.ReadAllText(two)=="FOREIGN 2","same bytes in the same place");
                Check(aside.Lists().Count==1&&aside.Count()==1,"only the folder that still holds a file remains");
                Throws<InvalidDataException>(()=>aside.Move(new[]{"GTA5.exe"}),"never the game");
            }

            public void NvidiaShadows() {
                Func<int,string> xml=value=>SettingsXml.Replace("</video>","</video>\r\n  <graphics>\r\n    <Shadow_SoftShadows value=\""+value+"\" />\r\n  </graphics>");
                Func<string> own=()=>File.ReadAllText(SafeFs.Under(lib.UserDir(a.id),"settings.xml"));
                Action<string> choose=value=>{var p=lib.Profile(a.id);p.options=value==null?null:new Dictionary<string,string>{{SoftShadows.OptionKey,value}};lib.SaveProfile(p);};
                Action<int> profile=value=>{
                    Write(lib.UserDir(a.id),"settings.xml",Encoding.UTF8.GetBytes(xml(value)));
                    var p=lib.Profile(a.id);p.user=UserTree.Snapshot(lib.UserDir(a.id));lib.SaveProfile(p);
                };
                Write(env.UserDataDir,"settings.xml",Encoding.UTF8.GetBytes(xml(5)));string normal=File.ReadAllText(SafeFs.Under(env.UserDataDir,"settings.xml"));
                Check(SoftShadows.Value(own())==null,"a file without the setting");Check(!SoftShadows.MustAsk(env,lib.Profile(a.id)),"no question then");
                profile(5);
                Check(SoftShadows.MustAsk(env,lib.Profile(a.id)),"asked with PCSS");
                foreach(string answer in new[]{null,SoftShadows.Keep}) {
                    choose(answer);var kept=new PlaySession(env).Play(a.id,null);
                    Check(!kept.nvidia_shadows_replaced&&SoftShadows.Value((string)Report(kept)["settings_seen"])==5,"unchanged without a yes");
                }
                choose(SoftShadows.Soft);Check(!SoftShadows.MustAsk(env,lib.Profile(a.id)),"asked once");
                var r=new PlaySession(env).Play(a.id,null);
                Check(r.nvidia_shadows_replaced&&SoftShadows.Value((string)Report(r)["settings_seen"])==3,"GTAVXR runs with the softest GTA shadows");
                Check(SoftShadows.Value(own())==5&&File.ReadAllText(SafeFs.Under(env.UserDataDir,"settings.xml"))==normal,"the profile and the normal game keep PCSS");
                // the player picks sharp shadows in the VR session: that stays
                var ps=new PlaySession(env);
                ps.AfterLaunched=child=>{child.WaitForExit();string file=SafeFs.Under(env.UserDataDir,"settings.xml");File.WriteAllText(file,SoftShadows.Replace(File.ReadAllText(file),3,0));};
                ps.Play(a.id,null);Check(SoftShadows.Value(own())==0,"the player's own change wins, got "+SoftShadows.Value(own()));
                // cut in the middle: recover gives it back too
                profile(5);ps=new PlaySession(env);
                ps.Starter=psi=>{psi.Arguments+=" --suite-dies";return Process.Start(psi);};
                ps.AfterLaunched=child=>{child.WaitForExit();throw new SimulatedSuiteDeath();};
                try { ps.Play(a.id,null); } catch(SimulatedSuiteDeath) { }
                Check(new PlaySession(env).Recover()=="OK"&&SoftShadows.Value(own())==5,"after a cut, got "+SoftShadows.Value(own()));
                Check(File.ReadAllText(SafeFs.Under(env.UserDataDir,"settings.xml"))==normal,"normal game as before");
            }

            public void HeadsetSession() {
                var ps=new PlaySession(env);
                ps.AfterLaunched=child=>{child.WaitForExit();Write12(ps.Last().native_session,"activation-0001/native.log","event=XR_TRANSIENT_FAULT_DETAIL where=XR_INITIALIZE generation=0 error=XR_ADAPTER_OR_FEATURE\n");};
                var r=ps.Play(a.id,null);
                Check(r.headset_problem==HeadsetReport.Adapter&&r.result=="played"&&new PlaySession(env).LastFor(a.id).headset_problem==HeadsetReport.Adapter,"kept in the session, got "+r.headset_problem);
                Check(new PlaySession(env).Play(b.id,null).headset_problem==null&&new PlaySession(env).LastFor(a.id).id==r.id,"each profile its own");
            }

            public void OldSessionsTest() {
                string sessions=env.Dir("sessions"),saved=SafeFs.Under(env.UserDataDir,"Profiles/ABCD/SGTA50000");
                Func<int,string,string> make=(n,phase)=>{
                    string id="20260101T0000"+n.ToString("00")+"-aaaaaaaaaaaa",d=Path.Combine(sessions,id);
                    Directory.CreateDirectory(Path.Combine(d,"retail-user","Profiles","ABCD"));
                    File.Copy(saved,Path.Combine(d,"retail-user","Profiles","ABCD","SGTA50000"));File.WriteAllText(Path.Combine(d,"retail-user","settings.xml"),"changes all the time "+n);
                    Json.New(Path.Combine(d,"session.json"),new SessionRecord{schema="gtavxr-suite2-session-v1",id=id,phase=phase,started_utc="2026-01-01T00:00:"+n.ToString("00")+"Z"});
                    return d;
                };
                var all=Enumerable.Range(0,18).Select(n=>make(n,n==1?"LAUNCHED":"CLOSED")).ToList();
                Write(all[2],"recovered-profile/user/SGTA50001",new byte[]{1});Write(all[3],"aside/dinput8.dll",new byte[]{1});Write(all[4],"asi-aside/x.asi",new byte[]{1});
                File.WriteAllText(Path.Combine(all[5],"retail-user","Profiles","ABCD","SGTA50000"),"a save that is nowhere else");
                Directory.CreateDirectory(Path.Combine(sessions,"not-a-session"));
                var bin=new List<string>();var history=new SessionHistory(env);
                history.Recycle=d=>{bin.Add(d);Directory.Delete(d,true);};
                var old=history.Find();
                Check(old.Folders.Count==3&&old.Kept==5&&old.Bytes>0,"three can go, five stay, got "+old.Folders.Count+"/"+old.Kept);
                Check(history.Clean()==3&&bin.OrderBy(x=>x).SequenceEqual(new[]{all[0],all[6],all[7]}),"exactly those");
                Check(all.Skip(8).All(Directory.Exists)&&Directory.Exists(Path.Combine(sessions,"not-a-session")),"the last ten and anything unknown stay");
                Check(history.Find().Folders.Count==0&&history.Clean()==0,"nothing left to clean");
                File.Copy(Path.Combine(all[5],"retail-user","Profiles","ABCD","SGTA50000"),SafeFs.Under(lib.UserDir(a.id),"SGTA59999"));
                Check(history.Find().Folders.SequenceEqual(new[]{all[5]}),"once a profile has that save, the session can go");
                history.Recycle=d=>{};Throws<IOException>(()=>history.Clean(),"a folder that did not move is said");
            }
        }
    }
}
