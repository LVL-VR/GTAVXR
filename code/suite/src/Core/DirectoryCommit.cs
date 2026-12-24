using System;
using System.IO;
using System.Diagnostics;
using System.Threading;
namespace GtavxrSuite {
    internal static class DirectoryCommit {
        internal static void Move(string source,string destination,int timeoutMs=2500){
            var clock=Stopwatch.StartNew();int attempt=0;Exception last=null;
            for(;;){
                try{Directory.Move(source,destination);return;}
                catch(IOException e){int code=e.HResult&0xffff;if(code!=5&&code!=32&&code!=33)throw;last=e;}
                catch(UnauthorizedAccessException e){last=e;}
                int left=Math.Max(0,timeoutMs)-(int)clock.ElapsedMilliseconds;
                if(left<=0)throw new IOException("DIRECTORY_BUSY:"+source,last);
                Thread.Sleep(Math.Min(left,Math.Min(400,25*(1<<Math.Min(attempt++,4)))));
            }
        }
    }
}
