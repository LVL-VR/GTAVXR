using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;

namespace GtavxrSuite {
    public class SetAsideFile { public string path {get;set;} public string sha256 {get;set;} public long bytes {get;set;} }
    public class SetAsideList {
        public string schema {get;set;}
        public string id {get;set;}
        public string game_dir {get;set;}
        public string created_utc {get;set;}
        public List<SetAsideFile> files {get;set;}
    }
    public class SetAsideReturn {
        public List<string> returned=new List<string>();
        public List<string> occupied=new List<string>();   // another file has the name now: ours stays in the folder
    }

    // Files another program or an old copy of GTAVXR left where GTAVXR needs its own. With the player's yes they move to a
    // folder of the Suite with a list, and can go back. They are never deleted, and GTA's own files are never offered.
    internal sealed class SetAside {
        const string Schema="gtavxr-set-aside-v1",Folder="set-aside";
        readonly Env env;
        internal SetAside(Env e) { env=e; }
        internal string Root { get { return SafeFs.Under(env.DataRoot,Folder); } }

        // GTA itself has no loose "common" folder, no script host and nothing with our name.
        internal static bool Movable(string relative) {
            string first=SafeFs.Relative(relative).Split('/')[0];
            return first.Equals("common",StringComparison.OrdinalIgnoreCase)||first.Equals("scripthost",StringComparison.OrdinalIgnoreCase)||
                   first.StartsWith("gtavxr",StringComparison.OrdinalIgnoreCase);
        }

        internal List<SetAsideList> Lists() {
            var lists=new List<SetAsideList>();
            if(!Directory.Exists(Root)) return lists;
            foreach(string directory in Directory.GetDirectories(Root)) {
                string file=SafeFs.Under(directory,"list.json");
                if(!File.Exists(file)) continue;
                SetAsideList list;
                try { list=Json.Read<SetAsideList>(file); }
                catch(InvalidDataException) { continue; }
                catch(ArgumentException) { continue; }
                if(list!=null&&list.schema==Schema&&list.id==Path.GetFileName(directory)&&list.files!=null) lists.Add(list);
            }
            return lists.OrderBy(list=>list.created_utc,StringComparer.Ordinal).ToList();
        }
        internal int Count() {
            return Lists().Sum(list=>list.files.Count(file=>File.Exists(Kept(list,file.path))));
        }
        string Kept(SetAsideList list,string path) { return SafeFs.Under(SafeFs.Under(Root,list.id),"files/"+SafeFs.Relative(path)); }

        internal SetAsideList Move(IEnumerable<string> paths) {
            using(var library=GameScope.Acquire(env.DataRoot))
            using(var game=GameScope.Acquire(env.GameDir)) {
                Idle();
                string root=SafeFs.Root(env.GameDir);
                var list=new SetAsideList { schema=Schema,id=DateTime.UtcNow.ToString("yyyyMMddTHHmmss")+"-"+Ids.New().Substring(0,8),
                    game_dir=root,created_utc=DateTime.UtcNow.ToString("o"),files=new List<SetAsideFile>() };
                foreach(string path in paths.Distinct(StringComparer.OrdinalIgnoreCase)) {
                    if(!Movable(path)) throw new InvalidDataException("Not a file GTAVXR may set aside: "+path);
                    string source=SafeFs.Under(root,path);
                    if(!File.Exists(source)) continue;
                    list.files.Add(new SetAsideFile { path=SafeFs.Relative(path),sha256=SafeFs.Hash(source),bytes=new FileInfo(source).Length });
                }
                if(list.files.Count==0) return list;
                if(!SameVolume(root,Root)) SafeFs.Budget(env.DataRoot,list.files.Sum(file=>file.bytes));
                Directory.CreateDirectory(SafeFs.Under(Root,list.id));
                // The list comes first: whatever happens in the middle, every file is either in its place or in the list.
                Json.New(SafeFs.Under(SafeFs.Under(Root,list.id),"list.json"),list);
                foreach(var file in list.files) Transfer(SafeFs.Under(root,file.path),Kept(list,file.path),file);
                return list;
            }
        }

        internal SetAsideReturn Return() {
            var result=new SetAsideReturn();
            using(var library=GameScope.Acquire(env.DataRoot))
            using(var game=GameScope.Acquire(env.GameDir)) {
                Idle();
                string root=SafeFs.Root(env.GameDir);
                foreach(var list in Lists()) {
                    if(!String.Equals(list.game_dir,root,StringComparison.OrdinalIgnoreCase)) { result.occupied.AddRange(Remaining(list));continue; }
                    foreach(var file in list.files) {
                        string kept=Kept(list,file.path),target=SafeFs.Under(root,file.path);
                        if(!File.Exists(kept)) continue;
                        if(File.Exists(target)||Directory.Exists(target)) { result.occupied.Add(file.path);continue; }
                        Transfer(kept,target,file);result.returned.Add(file.path);
                    }
                    if(Remaining(list).Count==0) {
                        string directory=SafeFs.Under(Root,list.id);
                        File.Delete(SafeFs.Under(directory,"list.json"));Directory.Delete(directory,true);
                    }
                }
            }
            return result;
        }
        List<string> Remaining(SetAsideList list) {
            string files=SafeFs.Under(SafeFs.Under(Root,list.id),"files");
            return Directory.Exists(files)?Directory.GetFiles(files,"*",SearchOption.AllDirectories).Select(f=>f.Substring(files.Length+1).Replace('\\','/')).ToList():new List<string>();
        }

        static bool SameVolume(string a,string b) { return String.Equals(Path.GetPathRoot(a),Path.GetPathRoot(b),StringComparison.OrdinalIgnoreCase); }
        static void Transfer(string source,string target,SetAsideFile file) {
            Directory.CreateDirectory(Path.GetDirectoryName(target));
            if(SameVolume(source,target)) { File.Move(source,target);return; }
            SafeFs.CopyNew(source,target,file.sha256,file.bytes);   // verified before the first copy goes
            SafeFs.DeleteName(source);
        }
        void Idle() {
            var session=new PlaySession(env);
            if(session.GameRunning()) throw new InvalidOperationException("GAME_RUNNING");
            if(new GameLayer(env).Pending||session.Unfinished().Count!=0) throw new InvalidOperationException("RECOVERY_REQUIRED");
        }
    }
}
