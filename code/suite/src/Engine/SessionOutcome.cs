using System;
using System.IO;
using System.Linq;
using System.Text;
namespace GtavxrSuite {
    internal static class SessionOutcome {
        internal static void Apply(SessionRecord record,string sessionDir){
            string cause=null;
            // "Close GTA" and "Force close" are the player's decision: the exit code they cause is not a failure.
            // A crash the game had already written down still is.
            bool byPlayer=record.close_requested||record.aborted;
            string native=record.native_session??Path.Combine(sessionDir,"native");
            foreach(string name in new[]{"native-runtime.log","native-stdout.log","native-stderr.log"}){
                string text=Tail(Path.Combine(native,name));
                string fatal=text.Split('\n').Select(x=>x.Trim()).LastOrDefault(x=>x.StartsWith("Fatal Error:",StringComparison.OrdinalIgnoreCase)||x.Contains("] Fatal Error:"));
                if(fatal!=null){cause="GAME_FATAL:"+fatal;break;}
                if(text.Contains("*** EXCEPTION ")&&text.Contains(" CAUGHT"))cause="GAME_EXCEPTION: see "+name;
            }
            if(cause==null&&File.Exists(Path.Combine(native,"gtavxr-crash.dmp")))cause="GAME_CRASH_DUMP:"+Path.Combine(native,"gtavxr-crash.dmp");
            if(cause==null&&record.exit_hang!=null&&!byPlayer)cause="GAME_EXIT_HANG:"+record.exit_hang;
            if(cause==null&&record.exit_code.HasValue&&record.exit_code.Value!=0&&!byPlayer)
                cause="GAME_EXIT_FAILED:0x"+unchecked((uint)record.exit_code.Value).ToString("X8");
            string startup=Tail(Path.Combine(native,"startup-window.log"));
            bool windowObserved=startup.Contains(" responding ")||startup.Contains(" not_responding ")||startup.Contains("script_registration_started");
            if(cause==null&&!byPlayer&&!windowObserved&&(startup.Contains("no_window")||startup.Contains("NO_WINDOW")))cause="GAME_NO_WINDOW";
            if(cause==null){record.result=byPlayer?"stopped":"played";return;}
            record.result="failed";record.error=record.error==null?cause:record.error+" | "+cause;
        }
        static string Tail(string file){
            try{
                if(!File.Exists(file))return "";
                using(var stream=new FileStream(file,FileMode.Open,FileAccess.Read,FileShare.ReadWrite|FileShare.Delete)){
                    if(stream.Length>128*1024)stream.Seek(-128*1024,SeekOrigin.End);
                    using(var reader=new StreamReader(stream,new UTF8Encoding(false,false)))return reader.ReadToEnd();
                }
            }catch(IOException){return "";}catch(UnauthorizedAccessException){return "";}
        }
    }
}
