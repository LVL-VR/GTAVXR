using System;
using System.IO;
using System.Linq;
namespace GtavxrSuite {
    // Guidance is recomputed after Reload. It never authorizes a write or replaces
    // launch/repair validation, and does not impose a fixed installation wizard.
    internal static class NextStep {
        internal static string Choose(bool busy,bool recovery,bool game,bool update,bool installed,bool profile,bool repair,bool runtime) {
            if(busy)return "busy";
            if(recovery)return "recover";
            if(!game)return "settings";
            if(update)return "update";
            if(!installed)return "install";
            if(!profile)return "profile";
            if(repair)return "check";
            if(!runtime)return "settings";
            return "play";
        }
        internal static string For(AppState s) {
            bool update=!s.Demo&&(new ReleaseMigration(s.Env).Pending||
                EmbeddedRelease.Available&&ReleaseMigration.HasPrevious(EmbeddedRelease.VersionId,s.Versions,s.Profiles));
            bool installed=s.Installed!=null;
            bool profile=s.Selected!=null&&s.Version(s.Selected.version)!=null;
            bool repair=s.Settings.check_files_required;
            if(installed&&!s.Busy&&!s.Recovery){
                try{
                    repair|=s.Installed.files==null||s.Installed.files.Any(f=>f==null||String.IsNullOrEmpty(f.path)||!File.Exists(SafeFs.Under(s.Installed.game_dir,f.path)));
                    var v=s.Version(s.Installed.version);
                    repair|=v==null||EmbeddedRelease.RuntimeGaps(v).Count!=0;
                }catch(IOException){repair=true;}catch(UnauthorizedAccessException){repair=true;}catch(ArgumentException){repair=true;}
            }
            return Choose(s.Busy,s.Recovery,s.GameFound,update,installed,profile,repair,s.RuntimeName!=null);
        }
    }
}
