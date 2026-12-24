using System;
using System.IO;
using System.Linq;
using System.Text;
using System.Globalization;
using System.Collections.Generic;

namespace GtavxrSuite {
    // Read only, session-local telemetry. Never infer current GPU processing from
    // a saved preference, an installed DLL, or another profile's last launch.
    internal sealed class ResolutionReport {
        internal SessionRecord Session;
        internal DateTime Observed;
        internal bool PreviousConfiguration;
        internal string Runtime,Reason;
        internal int RecommendedWidth,RecommendedHeight,OutputWidth,OutputHeight,InternalWidth,InternalHeight,SR,NR,Transition;
        internal int Mode;
        internal uint Scale,ManualWidth,ManualHeight;
        internal string ReasonText() {
            string key=Reason;
            var known=new[]{"none","fallback_pending","runtime_max_or_4096","minimum_256","scale_25_200","no_dlss_components","window_resolution","awaiting_pair"};
            if(!known.Contains(key))key=SR!=0?"sr_only":"native_fallback";
            return L.S("gfx.reason."+key);
        }
        static uint Unsigned(Dictionary<string,string> rows,string key) {
            string text;uint value;
            if(!rows.TryGetValue(key,out text)||!UInt32.TryParse(text,NumberStyles.None,CultureInfo.InvariantCulture,out value))
                throw new InvalidDataException("RESOLUTION_VALUE: "+key);
            return value;
        }
        internal bool SameResolution(string ini) {
            string mode=(Ini.Get(ini,"VR","render_resolution")??"auto").Trim().ToLowerInvariant();
            int selected=mode=="native"?0:mode=="manual"?2:1;
            uint scale,width,height;
            if(!UInt32.TryParse(Ini.Get(ini,"VR","render_scale"),out scale))scale=100;
            if(!UInt32.TryParse(Ini.Get(ini,"VR","render_width"),out width))width=0;
            if(!UInt32.TryParse(Ini.Get(ini,"VR","render_height"),out height))height=0;
            return Mode==selected&&Scale==scale&&ManualWidth==width&&ManualHeight==height;
        }
        static int Number(Dictionary<string,string> rows,string name,int max) {
            string text;int value;
            if(!rows.TryGetValue(name,out text)||!Int32.TryParse(text,NumberStyles.None,CultureInfo.InvariantCulture,out value)||value<0||value>max)
                throw new InvalidDataException("RESOLUTION_VALUE: "+name);
            return value;
        }
        internal static ResolutionReport Parse(string text,SessionRecord session,DateTime now) {
            if(text==null||text.Length>8192||session==null||session.game==null)throw new InvalidDataException("RESOLUTION_IDENTITY");
            var rows=new Dictionary<string,string>(StringComparer.Ordinal);
            foreach(string raw in text.TrimStart('\uFEFF').Split('\n')) {
                string line=raw.TrimEnd('\r');if(line.Length==0)continue;
                int at=line.IndexOf('=');
                if(at<=0||rows.ContainsKey(line.Substring(0,at)))throw new InvalidDataException("RESOLUTION_FORMAT");
                rows.Add(line.Substring(0,at),line.Substring(at+1));
            }
            string schema,stamp,runtime,reason;long time;
            if(!rows.TryGetValue("schema",out schema)||schema!="gtavxr-resolution-v1"||
                Number(rows,"pid",Int32.MaxValue)!=session.game.pid||
                !rows.TryGetValue("observed_filetime",out stamp)||!Int64.TryParse(stamp,out time)||
                !rows.TryGetValue("runtime",out runtime)||runtime.Length>63||
                !rows.TryGetValue("reason",out reason)||reason.Length>63)
                throw new InvalidDataException("RESOLUTION_IDENTITY");
            DateTime observed=DateTime.FromFileTimeUtc(time),started,ended;
            if(!DateTime.TryParse(session.launched_utc??session.started_utc,CultureInfo.InvariantCulture,DateTimeStyles.AdjustToUniversal|DateTimeStyles.AssumeUniversal,out started)||
                observed<started.AddSeconds(-2)||observed>now.AddSeconds(2)||
                DateTime.TryParse(session.ended_utc,CultureInfo.InvariantCulture,DateTimeStyles.AdjustToUniversal|DateTimeStyles.AssumeUniversal,out ended)&&observed>ended.AddSeconds(2))
                throw new InvalidDataException("RESOLUTION_TIME");
            var result=new ResolutionReport { Session=session,Observed=observed,Runtime=runtime,Reason=reason,
                RecommendedWidth=Number(rows,"recommended_width",65536),RecommendedHeight=Number(rows,"recommended_height",65536),
                OutputWidth=Number(rows,"output_width",4096),OutputHeight=Number(rows,"output_height",4096),
                InternalWidth=Number(rows,"internal_width",4096),InternalHeight=Number(rows,"internal_height",4096),
                SR=Number(rows,"effective_sr",4),NR=Number(rows,"effective_nr",1),Transition=Number(rows,"transition",1),
                Mode=Number(rows,"requested_mode",2),Scale=Unsigned(rows,"requested_scale"),
                ManualWidth=Unsigned(rows,"requested_width"),ManualHeight=Unsigned(rows,"requested_height") };
            if(result.OutputWidth==0||result.OutputHeight==0||result.InternalWidth==0||result.InternalHeight==0||
                result.InternalWidth>result.OutputWidth||result.InternalHeight>result.OutputHeight)
                throw new InvalidDataException("RESOLUTION_SIZE");
            return result;
        }
        internal static ResolutionReport Latest(Env env,Profile profile,VersionManifest version,string runtimeManifest,GraphicsChoice graphics,string ini) {
            if(profile==null||version==null)return null;
            try {
                SessionRecord last=null;string lastDirectory=null;
                string root=env.Dir("sessions");
                foreach(string directory in Directory.EnumerateDirectories(root)) {
                    string path=SafeFs.Under(directory,"session.json");
                    if(!File.Exists(path)||new FileInfo(path).Length>4*1024*1024)continue;
                    SessionRecord row;
                    try { row=Json.Read<SessionRecord>(path); }catch(InvalidDataException){continue;}catch(ArgumentException){continue;}
                    if(row==null||row.schema!="gtavxr-suite2-session-v1"||row.id!=Path.GetFileName(directory)||row.profile!=profile.id)continue;
                    if(last==null||String.CompareOrdinal(row.started_utc,last.started_utc)>0){last=row;lastDirectory=directory;}
                }
                if(last==null||last.game==null)return null;
                string native=SafeFs.Under(lastDirectory,"native");
                if(!String.Equals(SafeFs.Root(last.native_session),SafeFs.Root(native),StringComparison.OrdinalIgnoreCase))return null;
                string report=SafeFs.Under(native,"effective-resolution.ini");
                SafeFs.NoLinks(report);
                using(var stream=new FileStream(report,FileMode.Open,FileAccess.Read,FileShare.ReadWrite|FileShare.Delete)) {
                    if(stream.Length>8192)return null;
                    var buffer=new byte[8193];int count=0,read;
                    while(count<buffer.Length&&(read=stream.Read(buffer,count,buffer.Length-count))>0)count+=read;
                    if(count>8192)return null;
                    var result=Parse(new UTF8Encoding(false,true).GetString(buffer,0,count),last,DateTime.UtcNow);
                    var exe=version.files==null?null:version.files.FirstOrDefault(f=>f!=null&&String.Equals(f.path,"GTAVXR_SourceBaseline.exe",StringComparison.OrdinalIgnoreCase));
                    result.PreviousConfiguration=last.version!=version.id||exe==null||!String.Equals(last.game.sha256,exe.sha256,StringComparison.OrdinalIgnoreCase)||
                        !String.Equals(last.runtime_manifest,runtimeManifest,StringComparison.OrdinalIgnoreCase)||last.graphics==null||graphics==null||
                        last.graphics.upscale!=graphics.upscale||last.graphics.neural!=graphics.neural||last.graphics.intensity!=graphics.intensity||!result.SameResolution(ini);
                    return result;
                }
            }catch(IOException){return null;}catch(UnauthorizedAccessException){return null;}catch(ArgumentException){return null;}
             catch(InvalidOperationException){return null;}catch(FormatException){return null;}
        }
    }
}
