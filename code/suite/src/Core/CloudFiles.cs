using System;
using System.IO;
using System.Linq;
using System.Collections.Generic;

namespace GtavxrSuite {
    // OneDrive "online only" files: the name is on the disk, the bytes are not. With OneDrive closed or offline Windows
    // answers a read with one of its cloud errors. Nothing of the player's is moved, changed or downloaded here.
    public sealed class CloudFileException : IOException {
        public readonly List<string> Files;
        public CloudFileException(IEnumerable<string> files,Exception inner):base("CLOUD_FILE_UNAVAILABLE",inner){Files=files.ToList();}
    }
    static class CloudFiles {
        // ERROR_CLOUD_FILE_*: provider not running, authentication, network, unsuccessful, canceled, provider terminated, timeout.
        static readonly HashSet<int> Codes=new HashSet<int>{362,386,388,389,398,404,426};
        internal static bool Unavailable(Exception error) {
            for(;error!=null;error=error.InnerException)
                if(error is IOException&&(error.HResult&unchecked((int)0xffff0000))==unchecked((int)0x80070000)&&Codes.Contains(error.HResult&0xffff))return true;
            return false;
        }
    }
}
