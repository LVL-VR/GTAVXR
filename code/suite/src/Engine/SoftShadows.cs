using System;
using System.IO;
using System.Linq;
using System.Xml;

namespace GtavxrSuite {
    // "Soft Shadows: NVIDIA PCSS" draws different or flickering shadows in each eye (reported by several players; the cause
    // inside NVIDIA's code is not known). GTAVXR can use GTA's own softest shadows instead, in the VR session's copy of the
    // settings only: the player's normal GTA never changes, and the profile keeps NVIDIA PCSS as its choice.
    internal static class SoftShadows {
        internal const string OptionKey="vr.shadows",Soft="soft",Keep="keep";
        internal const int Nvidia=5,Softest=3;   // GTA: 0 sharp, 1 soft, 2 softer, 3 softest, 4 AMD CHS, 5 NVIDIA PCSS

        static XmlDocument Load(string xml,out XmlElement field) {
            var doc=new XmlDocument { PreserveWhitespace=true,XmlResolver=null };
            using(var reader=XmlReader.Create(new StringReader(xml),new XmlReaderSettings { DtdProcessing=DtdProcessing.Prohibit,XmlResolver=null })) doc.Load(reader);
            var nodes=doc.SelectNodes("/Settings/graphics/Shadow_SoftShadows");
            field=nodes.Count==1?nodes[0] as XmlElement:null;
            return doc;
        }
        // The value GTA would use, null when the file does not say it.
        internal static int? Value(string xml) {
            XmlElement field;int value;
            try { Load(xml,out field); }
            catch(XmlException) { return null; }
            return field!=null&&Int32.TryParse(field.GetAttribute("value"),out value)?value:(int?)null;
        }
        internal static string Replace(string xml,int from,int to) {
            XmlElement field;
            var doc=Load(xml,out field);
            int value;
            if(field==null||!Int32.TryParse(field.GetAttribute("value"),out value)||value!=from) return xml;
            field.SetAttribute("value",to.ToString(System.Globalization.CultureInfo.InvariantCulture));
            return doc.OuterXml;
        }
        // The settings.xml a Play of this profile starts from: its own, else the normal game's.
        internal static bool UsesNvidia(Env env,Profile profile) {
            string own=SafeFs.Under(new Library(env).UserDir(profile.id),"settings.xml");
            string file=File.Exists(own)?own:String.IsNullOrEmpty(env.UserDataDir)?null:Path.Combine(env.UserDataDir,"settings.xml");
            if(file==null||!File.Exists(file)||new FileInfo(file).Length>1024*1024) return false;
            return Value(File.ReadAllText(file))==Nvidia;
        }
        internal static bool MustAsk(Env env,Profile profile) {
            if(profile.Option(OptionKey,null)!=null) return false;
            try { return UsesNvidia(env,profile); }
            catch(IOException) { return false; }          // Play reads the file again and explains what is wrong with it
            catch(UnauthorizedAccessException) { return false; }
            catch(InvalidDataException) { return false; }
        }
        // Before the captured files are listed: the profile gets NVIDIA PCSS back unless the player picked something else in game.
        internal static void Restore(string userDir) {
            string file=SafeFs.Under(userDir,"settings.xml");
            if(!File.Exists(file)) return;
            string xml=File.ReadAllText(file),back;
            try { back=Replace(xml,Softest,Nvidia); }
            catch(XmlException) { return; }
            if(back!=xml) SafeFs.WriteText(file,back);
        }
    }
}
