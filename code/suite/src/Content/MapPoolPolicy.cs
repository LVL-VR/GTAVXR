using System;
using System.IO;
using System.Linq;
using System.Xml;
using System.Xml.Linq;
using System.Text.RegularExpressions;
using System.Collections.Generic;

namespace GtavxrSuite.Content {
    // Profile policy, not an engine default. Inspect final, enabled payloads only.
    public static class MapPoolPolicy {
        public const int Minimum=20000, Maximum=65536;
        public static List<string> Reasons(IEnumerable<ContentFile> files,bool onlineMaps,Func<GtaKeys> keys) {
            var result=new List<string>();
            if(onlineMaps)result.Add("online-maps");
            int archives=0,entries=0;
            foreach(var f in files) {
                if(f.Relative.EndsWith(".ymap",StringComparison.OrdinalIgnoreCase))result.Add(f.Mount+f.Relative);
                else if(f.Relative.EndsWith(".rpf",StringComparison.OrdinalIgnoreCase)) {
                    var a=RpfArchive.Open(f.Source,keys());
                    if(HasMap(a,0,ref archives,ref entries))result.Add(f.Mount+f.Relative);
                }
            }
            return result;
        }
        static bool HasMap(RpfArchive a,int depth,ref int archives,ref int entries) {
            if(depth>8||++archives>512||(entries+=a.Entries.Count)>1000000)
                throw new InvalidDataException("MAP_POOL_ARCHIVE_LIMIT: "+a.Name);
            if(a.Files().Any(e=>e.Name.EndsWith(".ymap",StringComparison.OrdinalIgnoreCase)))return true;
            foreach(var e in a.Files().Where(e=>e.Name.EndsWith(".rpf",StringComparison.OrdinalIgnoreCase)))
                if(HasMap(a.OpenNested(e),depth+1,ref archives,ref entries))return true;
            return false;
        }
        // Only applicable Release/x64 configurations. Preserve every other character, including comments,
        // line endings and quoting. XML parsing supplies structure; positions supply exact value edits.
        public static string Apply(string text,List<string> changes) {
            int bom=text.Length>0&&text[0]=='\uFEFF'?1:0;
            string xml=text.Substring(bom);
            XDocument doc;
            using(var reader=XmlReader.Create(new StringReader(xml),new XmlReaderSettings { DtdProcessing=DtdProcessing.Prohibit,XmlResolver=null }))
                doc=XDocument.Load(reader,LoadOptions.PreserveWhitespace|LoadOptions.SetLineInfo);
            var starts=new List<int>{0};
            for(int i=0;i<xml.Length;i++)if(xml[i]=='\n')starts.Add(i+1);
            var edits=new List<KeyValuePair<int,KeyValuePair<int,string>>>();int found=0;
            foreach(var name in doc.Descendants("PoolName").Where(e=>e.Value.Trim()=="Dummy Object")) {
                var filter=name.Ancestors().FirstOrDefault(e=>e.Element("Build")!=null||e.Element("Platforms")!=null);
                if(filter!=null&&(!Matches((string)filter.Element("Build"),true)||!Matches((string)filter.Element("Platforms"),false)))continue;
                found++;
                var sizes=name.Parent.Elements("PoolSize").ToList();
                if(sizes.Count!=1)throw new InvalidDataException("MAP_POOL_CONFIG: Dummy Object PoolSize missing or repeated");
                var attr=sizes[0].Attribute("value");int value;
                if(attr==null||!Int32.TryParse(attr.Value,out value)||value<0)
                    throw new InvalidDataException("MAP_POOL_CONFIG: invalid Dummy Object PoolSize");
                int target=Math.Min(Maximum,Math.Max(Minimum,value));
                if(target==value)continue;
                var pos=(IXmlLineInfo)attr;
                int at=starts[pos.LineNumber-1]+pos.LinePosition-1;
                var match=Regex.Match(xml.Substring(at),"^value\\s*=\\s*([\"'])(?<number>.*?)\\1",RegexOptions.Singleline);
                if(!match.Success)throw new InvalidDataException("MAP_POOL_CONFIG: value position");
                var number=match.Groups["number"];
                edits.Add(new KeyValuePair<int,KeyValuePair<int,string>>(at+bom+number.Index,new KeyValuePair<int,string>(number.Length,target.ToString(System.Globalization.CultureInfo.InvariantCulture))));
                changes.Add("PoolSize Dummy Object "+value+" -> "+target+" (active map content)");
            }
            if(found==0)throw new InvalidDataException("MAP_POOL_CONFIG: no applicable Dummy Object pool");
            foreach(var edit in edits.OrderByDescending(e=>e.Key))text=text.Remove(edit.Key,edit.Value.Key).Insert(edit.Key,edit.Value.Value);
            return text;
        }
        static bool Matches(string filter,bool build) {
            // Config filters are ordered name prefixes, ORed within a list. Unknown tokens do not match.
            if(String.IsNullOrWhiteSpace(filter))return true;
            string[] names=build?new[]{"any","bank","bankrelease","beta","debug","dev","final","profile","release","nonfinal"}:
                new[]{"any","ps3","psn","psp2","xbox360","xenon","xboxone","ps4","x64"};
            foreach(string token in filter.Split(new[]{' ','\t',','},StringSplitOptions.RemoveEmptyEntries)) {
                string name=names.FirstOrDefault(n=>token.StartsWith(n,StringComparison.OrdinalIgnoreCase));
                if(name=="any"||name=="release"||name=="nonfinal"||name=="x64")return true;
            }
            return false;
        }
    }
}
