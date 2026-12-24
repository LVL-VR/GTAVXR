using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using Microsoft.Win32;

namespace GtavxrSuite {
    public class GraphicsCard { public string id {get;set;} public string name {get;set;} public long video_memory {get;set;} public bool monitor {get;set;} }

    // A PC with two graphics cards can run GTA on the one the headset is not using, and then VR cannot start. Windows has a
    // per-program preference for that (Settings > System > Display > Graphics). The Suite sets it for GTAVXR's own game file,
    // only after the player says yes, and can take it away again.
    // Having two cards is not the problem: most of those PCs work. Only the headset's own answer counts. When VR starts, its
    // program names the card it needs and the bridge compares it with the one GTA is running on. No failure, no question.
    internal static class GraphicsCards {
        internal const string High="high",Declined="no",Key=@"Software\Microsoft\DirectX\UserGpuPreferences";

        [ComImport,Guid("770aae78-f26f-4dba-a829-253c83d1b387"),InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
        interface IDXGIFactory1 {
            void SetPrivateData();void SetPrivateDataInterface();void GetPrivateData();void GetParent();
            void EnumAdapters();void MakeWindowAssociation();void GetWindowAssociation();void CreateSwapChain();void CreateSoftwareAdapter();
            [PreserveSig] int EnumAdapters1(uint index,out IDXGIAdapter1 adapter);
        }
        [ComImport,Guid("29038f61-3839-4626-91fd-086879011a05"),InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
        interface IDXGIAdapter1 {
            void SetPrivateData();void SetPrivateDataInterface();void GetPrivateData();void GetParent();
            [PreserveSig] int EnumOutputs(uint index,out IntPtr output);
            void GetDesc();void CheckInterfaceSupport();
            [PreserveSig] int GetDesc1(out Description description);
        }
        [StructLayout(LayoutKind.Sequential,CharSet=CharSet.Unicode)] struct Description {
            [MarshalAs(UnmanagedType.ByValTStr,SizeConst=128)] public string name;
            public uint vendor,device,subsystem,revision;
            public UIntPtr video,system,shared;
            public uint luidLow;public int luidHigh;public uint flags;
        }
        [DllImport("dxgi.dll")] static extern int CreateDXGIFactory1(ref Guid id,out IDXGIFactory1 factory);

        // The real cards of this PC, without Windows' software one. Empty when it cannot be known.
        internal static List<GraphicsCard> Installed() {
            var cards=new List<GraphicsCard>();var seen=new HashSet<string>();
            IDXGIFactory1 factory=null;
            try {
                var id=typeof(IDXGIFactory1).GUID;
                if(CreateDXGIFactory1(ref id,out factory)<0||factory==null) return cards;
                for(uint index=0;index<16;index++) {
                    IDXGIAdapter1 adapter;
                    if(factory.EnumAdapters1(index,out adapter)<0||adapter==null) break;
                    try {
                        Description d;IntPtr output;
                        if(adapter.GetDesc1(out d)<0||(d.flags&2)!=0||d.vendor==0x1414||!seen.Add(d.luidHigh+":"+d.luidLow)) continue;
                        bool monitor=adapter.EnumOutputs(0,out output)>=0&&output!=IntPtr.Zero;
                        if(monitor) Marshal.Release(output);
                        cards.Add(new GraphicsCard { id=d.vendor.ToString("X4")+":"+d.device.ToString("X4"),name=(d.name??"").Trim(),video_memory=(long)d.video.ToUInt64(),monitor=monitor });
                    }
                    finally { Marshal.ReleaseComObject(adapter); }
                }
            }
            catch(DllNotFoundException) { }
            catch(EntryPointNotFoundException) { }
            catch(COMException) { }
            finally { if(factory!=null) Marshal.ReleaseComObject(factory); }
            return cards;
        }

        // Windows keeps "name=value;" pairs for each program, for example "GpuPreference=2;". The others stay as they are.
        internal static string Preference(string text) {
            foreach(string part in (text??"").Split(';')) {
                var pair=part.Split('=');
                if(pair.Length==2&&pair[0].Trim().Equals("GpuPreference",StringComparison.OrdinalIgnoreCase)) return pair[1].Trim();
            }
            return null;
        }
        internal static string WithPreference(string text,string value) {
            var parts=(text??"").Split(';').Where(part=>part.Trim().Length>0&&!part.Split('=')[0].Trim().Equals("GpuPreference",StringComparison.OrdinalIgnoreCase)).ToList();
            if(value!=null) parts.Add("GpuPreference="+value);
            return parts.Count==0?null:String.Join(";",parts)+";";
        }
        internal static string RegistryGet(string exe) {
            try { using(var key=Registry.CurrentUser.OpenSubKey(Key)) return key==null?null:key.GetValue(exe) as string; }
            catch(System.Security.SecurityException) { return null; }
            catch(UnauthorizedAccessException) { return null; }
        }
        internal static void RegistrySet(string exe,string text) {
            using(var key=Registry.CurrentUser.CreateSubKey(Key)) {
                if(text==null) key.DeleteValue(exe,false);
                else key.SetValue(exe,text,RegistryValueKind.String);
            }
        }

        internal static string GameExe(Env env) {
            return String.IsNullOrEmpty(env.GameDir)?null:System.IO.Path.Combine(env.GameDir,"GTAVXR_SourceBaseline.exe");
        }
        internal static bool Preferred(Env env) {
            string exe=GameExe(env);
            return exe!=null&&env.GpuPreference!=null&&Preference(env.GpuPreference(exe))=="2";
        }
        // Did VR fail in this session because of the card, by the headset's own word?
        internal static bool Mismatch(SessionRecord record) {
            return record!=null&&record.headset_problem==HeadsetReport.Adapter&&!record.headset_started;
        }
        // The Windows preference moves GTA to the high-performance card. It is offered only when that is the headset's card.
        internal static bool CanFix(Env env,SessionRecord record) {
            return Mismatch(record)&&!Preferred(env)&&GameExe(env)!=null&&env.SetGpuPreference!=null&&Part(record.headset_detail,"high")=="headset";
        }
        // "XR_ADAPTER_OR_FEATURE game=8086:A780 headset=10DE:2704 high=headset"
        internal static string Part(string detail,string name) {
            var match=System.Text.RegularExpressions.Regex.Match(detail??"","(?:\\A| )"+name+"=([0-9A-Za-z:]+)");
            return match.Success?match.Groups[1].Value:null;
        }
        // The names of GTA's card and the headset's, or null when they are not both known.
        internal static string[] Names(Env env,string detail) {
            var cards=env.GraphicsCards==null?new List<GraphicsCard>():env.GraphicsCards();
            var names=new[]{"game","headset"}.Select(part=>{string id=Part(detail,part);var card=id==null?null:cards.FirstOrDefault(c=>c.id==id);return card==null?null:card.name;}).ToArray();
            return names.Any(String.IsNullOrEmpty)?null:names;
        }
        internal static void Set(Env env,bool high) {
            string exe=GameExe(env);
            if(exe==null) throw new InvalidOperationException("INSTALL_REQUIRED");
            env.SetGpuPreference(exe,WithPreference(env.GpuPreference(exe),high?"2":null));
            var settings=env.LoadSettings();settings.gpu_preference=high?High:Declined;env.SaveSettings(settings);
        }
        // GTAVXR leaves the game: its line in Windows' list goes too, only if the Suite wrote it.
        internal static void Forget(Env env) {
            var settings=env.LoadSettings();
            if(settings.gpu_preference!=High) return;
            string exe=GameExe(env);
            if(exe!=null&&env.SetGpuPreference!=null&&Preferred(env)) env.SetGpuPreference(exe,WithPreference(env.GpuPreference(exe),null));
            settings.gpu_preference=null;env.SaveSettings(settings);
        }
    }
}
