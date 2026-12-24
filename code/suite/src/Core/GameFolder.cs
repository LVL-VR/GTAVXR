using System;
using System.ComponentModel;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using Microsoft.Win32.SafeHandles;

namespace GtavxrSuite {
    // The GTA folder the player chose, as the real folder on its own disk. A Steam library can be reached through a link
    // (a junction or symbolic link to another folder or drive): the link is followed once, here, and only the real path is
    // shown, stored and used. Everything after this keeps refusing links (SafeFs.NoLinks).
    internal static class GameFolder {
        internal const string Broken="GAME_LINK_BROKEN:",DataInside="DATA_GAME_OVERLAP";

        [DllImport("kernel32.dll",CharSet=CharSet.Unicode,SetLastError=true)]
        static extern SafeFileHandle CreateFileW(string path,uint access,uint share,IntPtr security,uint disposition,uint flags,IntPtr template);
        [DllImport("kernel32.dll",CharSet=CharSet.Unicode,SetLastError=true)]
        static extern uint GetFinalPathNameByHandleW(SafeFileHandle handle,StringBuilder path,uint size,uint flags);

        internal static bool Linked(string path) {
            for(string p=Path.GetFullPath(path);!String.IsNullOrEmpty(p);p=Path.GetDirectoryName(p)) {
                try { if((File.GetAttributes(p)&FileAttributes.ReparsePoint)!=0) return true; }
                catch(FileNotFoundException) { }
                catch(DirectoryNotFoundException) { }
            }
            return false;
        }

        internal static string Real(string chosen) {
            if(String.IsNullOrWhiteSpace(chosen)||!Path.IsPathRooted(chosen)) throw new InvalidDataException("Absolute root required");
            if(!Linked(chosen)) return SafeFs.Root(chosen);
            string found;
            using(var folder=CreateFileW(Path.GetFullPath(chosen),0,7,IntPtr.Zero,3,0x02000000,IntPtr.Zero)) {   // an existing folder, its links followed
                if(folder.IsInvalid) throw new InvalidDataException(Broken+chosen);
                var buffer=new StringBuilder(32768);
                uint length=GetFinalPathNameByHandleW(folder,buffer,(uint)buffer.Capacity,0);
                if(length==0||length>=buffer.Capacity) throw new InvalidDataException(Broken+chosen);
                found=buffer.ToString();
            }
            // A network share, or a disk without its own letter: there is no plain local path to work with.
            if(!found.StartsWith(@"\\?\",StringComparison.Ordinal)||found.StartsWith(@"\\?\UNC\",StringComparison.OrdinalIgnoreCase)||
               found.Length<7||found[5]!=':') throw new InvalidDataException(Broken+chosen);
            found=found.Substring(4);
            if(Linked(found)||!Directory.Exists(found)) throw new InvalidDataException(Broken+chosen);
            return SafeFs.Root(found);
        }

        internal static bool Overlaps(string first,string second) {
            if(String.IsNullOrEmpty(first)||String.IsNullOrEmpty(second)) return false;
            string a=Path.GetFullPath(first).TrimEnd('\\')+"\\",b=Path.GetFullPath(second).TrimEnd('\\')+"\\";
            return a.StartsWith(b,StringComparison.OrdinalIgnoreCase)||b.StartsWith(a,StringComparison.OrdinalIgnoreCase);
        }

        // What every screen that picks the GTA folder uses: the real folder, never one that shares files with the Suite's data.
        internal static string Choose(Env env,string chosen) {
            string game=Real(chosen);
            if(Overlaps(env.DataRoot,game)) throw new InvalidDataException(DataInside);
            return game;
        }

        // A library an earlier Suite remembers through a link gets its real path, in the settings and in the record of what
        // is installed. The files are the same ones; nothing in the game folder is touched.
        internal static bool Adopt(Env env) {
            if(String.IsNullOrEmpty(env.GameDir)||!Linked(env.GameDir)) return false;
            string old=Path.GetFullPath(env.GameDir).TrimEnd('\\'),game=Real(env.GameDir);
            var layer=new GameLayer(env);
            if(layer.Pending||new PlaySession(env).Unfinished().Count!=0) return false;
            layer.FollowLink(old,game);
            string installed=SafeFs.Under(env.DataRoot,"embedded");
            if(Directory.Exists(installed)) foreach(string file in Directory.GetFiles(installed,"*.json")) {
                var record=Json.Read<InstalledEmbeddedRelease>(file);
                if(record==null||!String.Equals(record.game,old,StringComparison.OrdinalIgnoreCase)) continue;
                record.game=game;Json.Atomic(file,record);
            }
            var settings=env.LoadSettings();
            if(String.Equals((settings.game_dir??"").TrimEnd('\\'),old,StringComparison.OrdinalIgnoreCase)) { settings.game_dir=game;env.SaveSettings(settings); }
            env.GameDir=game;
            return true;
        }
    }
}
