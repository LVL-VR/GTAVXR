using System;
using System.IO;
using System.Threading;
namespace GtavxrSuite {
 internal static class SessionReliabilityTests {
  static void Check(bool value,string text){if(!value)throw new Exception("reliability: "+text);}
  internal static void Outcome(string root){
   string native=Path.Combine(root,"native");Directory.CreateDirectory(native);
   Func<int,SessionRecord> record=code=>new SessionRecord{exit_code=code,native_session=native};
   var r=record(0);SessionOutcome.Apply(r,root);Check(r.result=="played"&&r.error==null,"normal exit");
   File.WriteAllText(Path.Combine(native,"startup-window.log"),"elapsed_ms=20 no_window cpu_ms=1\nelapsed_ms=900 responding cpu_ms=200\n");
   r=record(0);SessionOutcome.Apply(r,root);Check(r.result=="played","normal startup initially has no window");
   File.WriteAllText(Path.Combine(native,"startup-window.log"),"elapsed_ms=2000 no_window cpu_ms=1\n");
   r=record(0);SessionOutcome.Apply(r,root);Check(r.result=="failed"&&r.error=="GAME_NO_WINDOW","exit without window");
   File.Delete(Path.Combine(native,"startup-window.log"));
   r=record(unchecked((int)0xC00000FD));SessionOutcome.Apply(r,root);Check(r.error=="GAME_EXIT_FAILED:0xC00000FD","exception status");
   r=record(-1);r.close_requested=true;SessionOutcome.Apply(r,root);Check(r.result=="stopped","intentional user stop");
   File.WriteAllText(Path.Combine(native,"native-runtime.log"),"[00264590:00014580] Fatal Error: Dummy Object Pool Full, Size == 10010\n");
   r=record(0);SessionOutcome.Apply(r,root);Check(r.result=="failed"&&r.error.StartsWith("GAME_FATAL:"),"fatal survives zero exit");
   r=record(-1);r.close_requested=true;SessionOutcome.Apply(r,root);Check(r.result=="failed"&&r.error.StartsWith("GAME_FATAL:"),"closing fatal dialog does not hide primary failure");
   File.Delete(Path.Combine(native,"native-runtime.log"));r=record(0);r.exit_hang="closed-after-exit-file";SessionOutcome.Apply(r,root);Check(r.result=="failed","shutdown hang");
   r=record(-1);r.exit_hang="closed-after-exit-file";SessionOutcome.Apply(r,root);Check(r.error.StartsWith("GAME_EXIT_HANG:"),"known shutdown hang is the cause; Suite termination status is secondary");
  }
  internal static void Rename(string root){
   Directory.CreateDirectory(root);string source=Path.Combine(root,"source"),target=Path.Combine(root,"target");Directory.CreateDirectory(source);
   string file=Path.Combine(source,"saved.ini");File.WriteAllText(file,"preserved");
   var hold=new FileStream(file,FileMode.Open,FileAccess.Read,FileShare.Read);
   var release=new Thread(()=>{Thread.Sleep(180);hold.Dispose();});release.Start();
   try{DirectoryCommit.Move(source,target);}finally{release.Join();}
   Check(File.ReadAllText(Path.Combine(target,"saved.ini"))=="preserved"&&!Directory.Exists(source),"transient handle closes and move completes");
   source=Path.Combine(root,"permanent");target=Path.Combine(root,"blocked-target");Directory.CreateDirectory(source);file=Path.Combine(source,"saved.ini");File.WriteAllText(file,"intact");
   bool denied=false;using(var locked=new FileStream(file,FileMode.Open,FileAccess.Read,FileShare.Read))try{DirectoryCommit.Move(source,target,120);}catch(IOException){denied=true;}
   Check(denied&&Directory.Exists(source)&&!Directory.Exists(target)&&File.ReadAllText(file)=="intact","permanent lock preserves source and no destination");
   DirectoryCommit.Move(source,target);Check(File.ReadAllText(Path.Combine(target,"saved.ini"))=="intact","retry after release");
  }
 }
}
