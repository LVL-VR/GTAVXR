using System;
using System.IO;
using System.Linq;
using System.Text;
using System.Text.RegularExpressions;

namespace GtavxrSuite {
    // Why VR did not start, stopped, or showed nothing: read from this session's own logs when the game closes.
    // Every F10 writes its own folder (native/activation-0001, 0002...); the last one is the one the player saw.
    internal static class HeadsetReport {
        internal const string Adapter="adapter",Headset="headset",Lost="lost",Black="black",Device="device",Other="other";
        internal static readonly string[] Known={Adapter,Headset,Lost,Black,Device,Other};

        internal static void Read(SessionRecord record,string sessionDir) {
            record.headset_problem=null;record.headset_detail=null;record.headset_started=false;
            string native=record.native_session??Path.Combine(sessionDir,"native");
            if(!Directory.Exists(native)) return;
            string last=Directory.GetDirectories(native,"activation-*").Where(d=>Regex.IsMatch(Path.GetFileName(d),@"\Aactivation-[0-9]{4,}\z"))
                .OrderBy(d=>Path.GetFileName(d).Length).ThenBy(d=>d,StringComparer.OrdinalIgnoreCase).LastOrDefault();
            if(last==null) return;
            string game=Text(Path.Combine(last,"native.log")),bridge=Text(Path.Combine(last,"xr.log"));
            record.headset_started=bridge.IndexOf("REFERENCE_READY",StringComparison.Ordinal)>=0;
            string detail,problem=Classify(game,bridge,out detail);
            record.headset_problem=problem;record.headset_detail=detail;
        }

        internal static string Classify(string game,string bridge,out string detail) {
            detail=null;
            string fault=game.Split('\n').Select(line=>line.Trim()).LastOrDefault(line=>line.StartsWith("event=XR_FAULT_DETAIL ",StringComparison.Ordinal)||
                line.StartsWith("event=XR_TRANSIENT_FAULT_DETAIL ",StringComparison.Ordinal)||line.StartsWith("event=XR_CONNECTION_LOST_DETAIL ",StringComparison.Ordinal));
            if(fault!=null) {
                int at=fault.IndexOf(" error=",StringComparison.Ordinal);
                string error=at<0?"":fault.Substring(at+7).Trim();
                detail=error.Length>300?error.Substring(0,300):error;
                Func<string,bool> has=text=>error.IndexOf(text,StringComparison.Ordinal)>=0;
                if(fault.StartsWith("event=XR_CONNECTION_LOST_DETAIL",StringComparison.Ordinal)||error.StartsWith("XR_CONNECTION_LOST",StringComparison.Ordinal)) return Lost;
                if(has("XR_ADAPTER_OR_FEATURE")) return Adapter;
                if(has("GetSystem")||has("CreateInstance")||has("XR_LOADER")||has("XR_ENTRYPOINTS")) return Headset;
                if(has("XR_DEVICE_")||has("XR_NO_DEVICE")) return Device;
                return Other;
            }
            // The session runs but the image never started: the bridge says which condition is missing.
            if(bridge.IndexOf("REFERENCE_READY",StringComparison.Ordinal)>=0) return null;
            var wait=Regex.Matches(bridge,@"HEAD_WAIT missing=([a-z_]{1,24}) elapsed_ms=([0-9]{1,12})([^\r\n]{0,200})").Cast<Match>().LastOrDefault();
            long elapsed;
            // A few seconds are normal: the headset wakes up, its app asks for permission.
            if(wait==null||!Int64.TryParse(wait.Groups[2].Value,out elapsed)||elapsed<4000) return null;
            detail=wait.Groups[1].Value+wait.Groups[3].Value;
            return Black;
        }
        // "eye_distance eyes_mm=..." -> eye_distance
        internal static string Missing(string detail) {
            return String.IsNullOrEmpty(detail)?null:detail.Split(' ')[0];
        }
        static string Text(string file) {
            try {
                if(!File.Exists(file)) return "";
                using(var stream=new FileStream(file,FileMode.Open,FileAccess.Read,FileShare.ReadWrite|FileShare.Delete)) {
                    // Both ends: the start of a session and its last lines. The middle of a long one says nothing here.
                    const int part=512*1024;
                    if(stream.Length<=part*2) using(var reader=new StreamReader(stream,new UTF8Encoding(false,false))) return reader.ReadToEnd();
                    var head=new byte[part];int used=0,read;
                    while(used<part&&(read=stream.Read(head,used,part-used))>0) used+=read;
                    stream.Seek(-part,SeekOrigin.End);
                    using(var reader=new StreamReader(stream,new UTF8Encoding(false,false))) return new UTF8Encoding(false,false).GetString(head,0,used)+"\n"+reader.ReadToEnd();
                }
            }
            catch(IOException) { return ""; }
            catch(UnauthorizedAccessException) { return ""; }
        }
    }
}
