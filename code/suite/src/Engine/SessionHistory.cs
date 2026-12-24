using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;

namespace GtavxrSuite {
    internal sealed class OldSessions {
        internal List<string> Folders=new List<string>();   // can go to the Recycle Bin
        internal long Bytes;
        internal int Kept;                                   // old ones that stay: they hold something that is nowhere else
    }

    // Every Play leaves a folder with its logs and a copy of the normal game's saves. The last ten stay; the older ones go to
    // the Windows Recycle Bin when the player asks. A session that did not finish, or that still holds a file of the player
    // that exists nowhere else, is never offered.
    internal sealed class SessionHistory {
        internal const int Keep=10;
        [StructLayout(LayoutKind.Sequential,CharSet=CharSet.Unicode)] struct Operation {
            public IntPtr window;public uint function;
            [MarshalAs(UnmanagedType.LPWStr)] public string from;[MarshalAs(UnmanagedType.LPWStr)] public string to;
            public ushort flags;[MarshalAs(UnmanagedType.Bool)] public bool aborted;public IntPtr names;
            [MarshalAs(UnmanagedType.LPWStr)] public string title;
        }
        [DllImport("shell32.dll",CharSet=CharSet.Unicode)] static extern int SHFileOperationW(ref Operation operation);

        readonly Env env;
        internal Action<string> Recycle;   // tests put the folder in one of their own
        internal SessionHistory(Env e) { env=e;Recycle=ToRecycleBin; }

        internal OldSessions Find() {
            var found=new OldSessions();
            var rows=new List<Tuple<string,SessionRecord>>();
            foreach(string directory in Directory.GetDirectories(env.Dir("sessions"))) {
                SessionRecord record=null;
                try { string file=SafeFs.Under(directory,"session.json");if(File.Exists(file)) record=Json.Read<SessionRecord>(file); }
                catch(InvalidDataException) { }
                catch(ArgumentException) { }
                catch(InvalidOperationException) { }
                if(record!=null&&record.schema=="gtavxr-suite2-session-v1"&&record.id==Path.GetFileName(directory)) rows.Add(Tuple.Create(directory,record));
            }
            var old=rows.OrderByDescending(row=>row.Item2.started_utc,StringComparer.Ordinal).Skip(Keep).ToList();
            if(old.Count==0) return found;
            var known=new Lazy<HashSet<string>>(KnownSaves);
            foreach(var row in old) {
                if(row.Item2.phase!="CLOSED"||Unique(row.Item1,known)) { found.Kept++;continue; }
                found.Folders.Add(row.Item1);
                found.Bytes+=Directory.EnumerateFiles(row.Item1,"*",SearchOption.AllDirectories).Sum(file=>new FileInfo(file).Length);
            }
            return found;
        }

        internal int Clean() {
            using(var library=GameScope.Acquire(env.DataRoot)) {
                if(new PlaySession(env).GameRunning()) throw new InvalidOperationException("GAME_RUNNING");
                int done=0;
                // Looked at again now: what the window showed can be minutes old.
                foreach(string directory in Find().Folders) {
                    CheckTree(directory);
                    Recycle(directory);
                    if(Directory.Exists(directory)) throw new IOException("DIRECTORY_BUSY:"+directory);
                    done++;
                }
                return done;
            }
        }

        static bool Any(string directory) { return Directory.Exists(directory)&&Directory.EnumerateFiles(directory,"*",SearchOption.AllDirectories).Any(); }
        static bool IsSave(string file) { return Path.GetFileName(file).StartsWith("SGTA",StringComparison.OrdinalIgnoreCase); }
        static bool Unique(string directory,Lazy<HashSet<string>> known) {
            foreach(string name in new[]{"recovered-profile","aside","asi-aside"}) if(Any(SafeFs.Under(directory,name))) return true;
            string user=SafeFs.Under(directory,"retail-user");
            return Directory.Exists(user)&&Directory.EnumerateFiles(user,"*",SearchOption.AllDirectories).Where(IsSave).Any(file=>!known.Value.Contains(SafeFs.Hash(file)));
        }
        // By content: the normal game's saves folder as it is now, and every profile with its earlier copies.
        HashSet<string> KnownSaves() {
            var known=new HashSet<string>(StringComparer.OrdinalIgnoreCase);
            foreach(string root in new[]{env.UserDataDir,env.Dir("profiles")}) {
                if(String.IsNullOrEmpty(root)||!Directory.Exists(root)) continue;
                foreach(string file in Directory.EnumerateFiles(root,"*",SearchOption.AllDirectories).Where(IsSave)) known.Add(SafeFs.Hash(file));
            }
            return known;
        }
        static void CheckTree(string directory) {
            foreach(string item in Directory.EnumerateFileSystemEntries(directory)) {
                SafeFs.NoLinks(item);
                if(Directory.Exists(item)) CheckTree(item);
            }
        }
        static void ToRecycleBin(string directory) {
            // allow undo | no confirmation | silent | no error window | warn instead of deleting for good (the call then fails)
            var operation=new Operation { function=3,from=directory+"\0",flags=0x0040|0x0010|0x0004|0x0400|0x4000 };
            int result=SHFileOperationW(ref operation);
            if(result!=0||operation.aborted) throw new IOException("RECYCLE_FAILED:"+directory);
        }
    }
}
