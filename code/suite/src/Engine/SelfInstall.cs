using System;
using System.IO;
using System.Linq;
using System.Diagnostics;
using System.Threading;

namespace GtavxrSuite {
    // The Suite installs and updates itself: one EXE in %LOCALAPPDATA%\Programs\GTAVXR, shortcuts in Start and on the Desktop.
    // The developer-only channel is separate from public release discovery.
    public static class SelfInstall {
        const string Public110Hash="488E75CF63F3D17E467FFCD37F74C57528D77B7B3B877A1D1CEC81A200DF7203";
        const string Public105Hash="83469B72C10F2D35F9F6025C4E31C75AE7632E413165B46343749DE5A31FFF7C";
        const string Public100Hash="ABB7544718CC7D33CDA7891AF6B81654615D992D924CB55D935B5D5613132613";
        const string Public102Hash="B6E996BBBB64F454227B33B04C7675D634324AE95DC702C973FCADD040AFC013";
        const string HudCandidate103Hash="83A8FFB825727CAF6C6990C53AA23A34A18A7CEAAFC548F291976CE8BDAAC08E";
        const string Candidate103Hash="FFF9568A6C91988311BD43787C0D77CB5DD8555E0168ACF0BE0AAA19F4A0308E";
        const string OriginalCandidate104Hash="CBE42CB95692DBF16AC53F6BEF8C1FF13DB59A2C5FD99AC725B32B4EC1A9F333";
        const string CorrectedCandidate104Hash="0B9AA38383D237F19D9DCC8EE5FD4E33D31CAED96A9F5004EF8684707DBB9C49";
        const string FixCandidate104Hash="CE8C4E5C52A4789BE5444D3C27D6A6E3A1805C89E683F7D33335A75C68325D50";
        const string FixV2Candidate104Hash="3B16466FD31E34669593259995AA24F3CA1CEF8C4E7F598B04240405BA8D132E";
        public static string InstallDir(){return Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),"Programs","GTAVXR");}
        public static string InstalledExe(){return Path.Combine(InstallDir(),"GTAVXR.exe");}
        public static bool RunningInstalled(){return String.Equals(Path.GetFullPath(Program.SelfPath),Path.GetFullPath(InstalledExe()),StringComparison.OrdinalIgnoreCase);}
        public static bool Installed(){return File.Exists(InstalledExe());}

        internal static bool IsPreviousLauncher(string path){
            SafeFs.NoLinks(path);
            var file=new FileInfo(path);
            if(!file.Exists)return false;
            // Only previously verified private launchers may be replaced in place.
            if(file.Length==25817088||file.Length==25824256||file.Length==25837568||file.Length==25838080||file.Length==25867776||file.Length==25868288||file.Length==25868800||file.Length==25880064||file.Length==25881600||file.Length==25883136||file.Length==25885696||file.Length==25886720||file.Length==25892864||file.Length==25895936){
                string prior=SafeFs.Hash(path);
                if(prior=="58132B1BEE364ED49CD71DBF8572EB910E247C56B83019DDBF007454FB9265E0"||
                   prior=="9E8EB734F051385FC4730D6DC075104FE361E8CF3FCA771F039C7BE1CB77B5C3"||
                   prior=="D4E6A119A6B5BD6FB63F6F134FF39B4C7BD76DE8A3187907955E78499A452CB1"||
                   prior=="B9E6005A5662E6E19BB3511DD202CB6FA28008728F062A3C0F453178C2DCB3E8"||
                   prior=="D40CF9B2CE37E81DCA641E464AFFDE43DA814388E218121926059489945A9D37"||
                   prior=="4CFB87C4B81A0A211D072E12B30AF4F700CD5B4ED8D2CBD944FAC50DA76EF862"||
                   prior=="FE98AEF71752D29F3EA6FFAE3AE306950453E63C5CCB5CEF719F40A78A554E20"||
                   prior=="EBC55C59C4AE366C639189C93F6910CC9E4AEDD488822A400B00F3512FD6DA1F"||
                   prior=="91DC7CC793ADB114ED740714F075E6DE10B17AE6EE73BF7AA38481D826B3267E"||
                   prior=="603BAF975159FA88F98582C8D396859441A797AEA32CFD16B16DAD5C8B81807F"||
                   prior=="B2ADC56D9D7BE1E0A13DE275EA683897D38BF59DBE1D49D1CC9B653FDABB9D3B"||
                   prior=="124694C5DE9D82915308C44B1E128A30FC8AFC057AA51E3B9E673809BBEDF27C"||
                   prior=="13C438E540149D576EA396289363114661A788DE6A5269DF8AE4D8712A568542"||
                   prior=="8DF42BD0F894F1D513F89FB1676647EB811B0C816D9A7A2E591624DCFA6888C4"||
                   prior=="CF658637A18281C1739888FE6B94045302CE825CB3497C8A79EC38BFF19EEA45"||
                   prior=="8D05E2000C5D442BA62C5E312D6B9C992B05827E09CE3E24F0A666629E5919F0"||
                   prior=="C0644261EC2A8D7A12A4DDBB9E88E6674BF54D478B120272A5ED9478EA57125B"||
                   prior=="48B08A2273B31EBA9987038CBFAF92366B52BA10C6DE385969DF36695BA23697"||
                   prior=="880307DB80D79E3C3E75CD2598D94878CBBEC6B35009DBF6377D92FAB1AAF603"||
                   prior=="8836DB03FDD513BB7933A9D0B80DDE02D35A05B27733DBBAB1EB18A3ABC89A43"||
                   prior=="85FDB0603E69F3F931E054F63DC4D8DFD2C5CDD2F30391CAAA1D6ABE7F7FB02F")return true;
            }
            // 1.1.0: the published launcher and its two last candidates.
            if(file.Length==27763712)return SafeFs.Hash(path)==Public110Hash;
            if(file.Length==27748864)return SafeFs.Hash(path)=="4F46FC69C795B792E716FC04C73EF732A41F2203E90E1611C1F9B277E07DEFD3";
            if(file.Length==27577344)return SafeFs.Hash(path)=="4B0FD60FF381AC7E5A0CE4909344C5EECA2D84EB813C56453B561C31482126FD";
            if(file.Length==25691648)return SafeFs.Hash(path)==Public105Hash;
            if(file.Length==25687040)return SafeFs.Hash(path)=="295286884E5D7053AF01BE8D1A745CA8E2FA905CE79EE7773F3D69753C561C82";
            if(file.Length==25437184)return SafeFs.Hash(path)==Public100Hash;
            if(file.Length==25580032)return SafeFs.Hash(path)==Public102Hash;
            if(file.Length==25581568)return SafeFs.Hash(path)==HudCandidate103Hash;
            if(file.Length==25585664)return SafeFs.Hash(path)==Candidate103Hash;
            if(file.Length==25603072)return SafeFs.Hash(path)==OriginalCandidate104Hash;
            if(file.Length==25604096)return SafeFs.Hash(path)==CorrectedCandidate104Hash;
            if(file.Length==25607168)return SafeFs.Hash(path)==FixCandidate104Hash;
            if(file.Length==25696768)return SafeFs.Hash(path)=="3FA7FB3B299797F2558636E9773C8FA14532C42BD8DC482D057B8FFB593EC8FD";
            return file.Length==25612288&&SafeFs.Hash(path)==FixV2Candidate104Hash;
        }

        internal static void RefreshInstalledLauncher(){
            if(!RunningInstalled()&&IsPreviousLauncher(InstalledExe()))ReplacePreviousLauncher(InstalledExe());
        }

        internal static void ReplacePreviousLauncher(string path){
            path=Path.GetFullPath(path);
            if(!IsPreviousLauncher(path))throw new InvalidDataException("Select a recognized earlier GTAVXR launcher.");
            var current=new FileInfo(Program.SelfPath);
            string hash=SafeFs.Hash(current.FullName);
            string temporary=Path.Combine(Path.GetDirectoryName(path),".gtavxr-update-"+Ids.New()+".tmp");
            try{
                SafeFs.CopyNew(current.FullName,temporary,hash,current.Length);
                if(!IsPreviousLauncher(path))throw new IOException("The selected launcher changed: "+path);
                File.Replace(temporary,path,null);
                SafeFs.AssertFile(path,hash,current.Length);
            }finally{
                if(File.Exists(temporary))SafeFs.DeleteName(temporary);
            }
        }

        internal static void RemovePreviousLauncher(string path){
            if(!IsPreviousLauncher(path))throw new InvalidDataException("Select a recognized earlier GTAVXR launcher.");
            SafeFs.DeleteName(path);
            if(File.Exists(path))throw new IOException("Could not remove: "+path);
        }

        internal static void RemoveOwnShortcuts(string installed,System.Collections.Generic.IEnumerable<string> targets){
            foreach(string directory in targets.Where(p=>!String.IsNullOrEmpty(p)).Distinct(StringComparer.OrdinalIgnoreCase)){
                string path=SafeFs.Under(directory,"GTAVXR.lnk");
                if(!File.Exists(path))continue;
                var type=Type.GetTypeFromProgID("WScript.Shell");
                if(type==null)throw new IOException("Could not verify shortcut: "+path);
                dynamic shell=Activator.CreateInstance(type);
                dynamic link=null;
                try{
                    link=shell.CreateShortcut(path);
                    string destination=link.TargetPath;
                    if(!String.Equals(destination,installed,StringComparison.OrdinalIgnoreCase))continue;
                    SafeFs.DeleteName(path);
                    if(File.Exists(path))throw new IOException("Could not remove shortcut: "+path);
                }finally{
                    if(link!=null)System.Runtime.InteropServices.Marshal.FinalReleaseComObject(link);
                    System.Runtime.InteropServices.Marshal.FinalReleaseComObject(shell);
                }
            }
        }

        // Copy this EXE into place and create the shortcuts. Returns the installed path.
        public static string Install(string targetDir,string startMenu,string desktop){
            Directory.CreateDirectory(targetDir);
            string dest=Path.Combine(targetDir,"GTAVXR.exe");
            string tmp=dest+"."+Ids.New()+".tmp";File.Copy(Program.SelfPath,tmp);
            if(SafeFs.Hash(tmp)!=SafeFs.Hash(Program.SelfPath)){File.Delete(tmp);throw new IOException("Copy check failed");}
            if(File.Exists(dest))File.Replace(tmp,dest,null);else File.Move(tmp,dest);
            if(startMenu!=null)Shortcut(Path.Combine(startMenu,"GTAVXR.lnk"),dest);
            if(desktop!=null)Shortcut(Path.Combine(desktop,"GTAVXR.lnk"),dest);
            return dest;
        }
        public static string Install(){
            return Install(InstallDir(),Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.Programs)),Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory));
        }
        static void Shortcut(string lnk,string target){
            var t=Type.GetTypeFromProgID("WScript.Shell");if(t==null)return;
            dynamic shell=Activator.CreateInstance(t);
            try{dynamic s=shell.CreateShortcut(lnk);s.TargetPath=target;s.WorkingDirectory=Path.GetDirectoryName(target);s.Description="GTAVXR";s.IconLocation=target+",0";s.Save();}
            finally{System.Runtime.InteropServices.Marshal.FinalReleaseComObject(shell);}
        }

        // ---- updates from the local channel ----
        public class ChannelBuild { public string schema {get;set;} public string version {get;set;} public string sha256 {get;set;} public long bytes {get;set;} public string notes {get;set;} }
        public static string ChannelDir(Env env){return env.DevRepo==null?null:Path.Combine(env.DevRepo,"local-cache","suite","channel");}
        public static ChannelBuild Available(Env env){
            string d=ChannelDir(env);if(d==null)return null;string f=Path.Combine(d,"latest.json");if(!File.Exists(f))return null;
            var b=Json.Read<ChannelBuild>(f);
            if(b.schema!="gtavxr-suite2-channel-v1"||!SafeFs.IsHash(b.sha256))return null;
            string exe=Path.Combine(d,b.sha256.ToUpperInvariant()+".exe");if(!File.Exists(exe))return null;
            if(String.Equals(SafeFs.Hash(Program.SelfPath),b.sha256,StringComparison.OrdinalIgnoreCase))return null;
            if(Compare(b.version,SuiteApp.Version)<=0)return null;
            return b;
        }
        public static int Compare(string a,string b){
            var x=(a??"0").Split('.','-').Select(p=>{int n;return Int32.TryParse(p,out n)?n:0;}).ToArray();
            var y=(b??"0").Split('.','-').Select(p=>{int n;return Int32.TryParse(p,out n)?n:0;}).ToArray();
            for(int i=0;i<Math.Max(x.Length,y.Length);i++){int u=i<x.Length?x[i]:0,v=i<y.Length?y[i]:0;if(u!=v)return u.CompareTo(v);}
            return 0;
        }
        // Start the new EXE as a helper that waits for this process to exit, replaces this EXE and restarts it.
        public static void ApplyUpdate(Env env,ChannelBuild b,bool restart){
            string src=Path.Combine(ChannelDir(env),b.sha256.ToUpperInvariant()+".exe");
            SafeFs.AssertFile(src,b.sha256,b.bytes);
            string helper=Path.Combine(Path.GetTempPath(),"gtavxr-update-"+Ids.New()+".exe");File.Copy(src,helper);
            using(var self=Process.GetCurrentProcess())
                Process.Start(new ProcessStartInfo(helper,ProcessText.Join(new[]{"--finish-update",Program.SelfPath,self.Id.ToString(),restart?"restart":"no-restart"})){UseShellExecute=false,CreateNoWindow=true});
        }
        // Runs inside the helper copy. Never touches anything but the target EXE.
        public static int FinishUpdate(string target,int pid,bool restart){
            try{using(var p=Process.GetProcessById(pid))p.WaitForExit(60000);}catch(ArgumentException){}
            string self=Program.SelfPath;string tmp=target+"."+Ids.New()+".tmp";
            for(int i=0;i<50;i++){
                try{File.Copy(self,tmp,true);if(File.Exists(target))File.Replace(tmp,target,null);else File.Move(tmp,target);break;}
                catch(IOException){Thread.Sleep(200);if(i==49)throw;}
                catch(UnauthorizedAccessException){Thread.Sleep(200);if(i==49)throw;}
            }
            if(restart)Process.Start(new ProcessStartInfo(target){UseShellExecute=true});
            return 0;
        }
        // Development pipeline: publish a built EXE to the channel (called from tools/publish_channel.ps1 via --publish-channel).
        public static object Publish(string repo,string exe,string version,string notes){
            string d=Path.Combine(repo,"local-cache","suite","channel");Directory.CreateDirectory(d);
            string sha=SafeFs.Hash(exe);long bytes=new FileInfo(exe).Length;string dest=Path.Combine(d,sha+".exe");
            if(!File.Exists(dest))SafeFs.CopyNew(exe,dest,sha,bytes);
            Json.Atomic(Path.Combine(d,"latest.json"),new ChannelBuild{schema="gtavxr-suite2-channel-v1",version=version,sha256=sha,bytes=bytes,notes=notes});
            return new{status="PUBLISHED",version=version,sha256=sha,bytes=bytes};
        }
    }
}
