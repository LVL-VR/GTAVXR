using System;
using System.IO;
using System.Linq;
using System.Text;
using System.Windows;
using System.Windows.Controls;
using System.Text.RegularExpressions;

namespace GtavxrSuite {
    internal static class Support116 {
        // Generate a small editable text report from typed fields only. Files are never attached.
        static string RuntimeName(string name){
            string s=(name??"").ToLowerInvariant();
            foreach(string id in new[]{"virtualdesktopxr","steamvr","oculus","meta quest","windows mixed reality","pimax","varjo","vive","vdxr"})
                if(s.Contains(id))return id;
            return "unknown";
        }
        internal static string Format(SessionRecord last, ResolutionReport resolution){
            if(last==null)return L.S("support.none");
            var t=new StringBuilder("GTAVXR / local session\r\n");
            t.AppendLine("Version = "+(Regex.IsMatch(last.version??"","\\Agtavxr-[0-9]{1,3}-[0-9]{1,3}-[0-9]{1,3}\\z")?last.version:"custom"));
            if(last.game!=null&&SafeFs.IsHash(last.game.sha256??""))t.AppendLine("Game SHA256 = "+last.game.sha256);
            if(last.components!=null)foreach(var c in last.components)
                if(c!=null&&c.kind=="gtavxr_bridge"&&SafeFs.IsHash(c.sha256??"")){t.AppendLine("Bridge SHA256 = "+c.sha256);break;}
            t.AppendLine("Close = "+(last.exit_hang=="forced-by-user"?"forced by user":last.close_requested?"requested by user":
                last.exit_file_seen?"game exit marker":last.ended_utc==null?"unconfirmed":"ended without exit marker"));
            if(last.exit_code.HasValue)t.AppendLine("Exit code = "+last.exit_code.Value);
            if(last.headset_problem!=null&&Array.IndexOf(HeadsetReport.Known,last.headset_problem)>=0){
                // Only fixed words and numbers of ours: never a path or a name.
                string detail=last.headset_detail??"";
                var known=Regex.Match(detail,last.headset_problem==HeadsetReport.Black?"\\A[a-z_]+( [a-z_]+=[-0-9a-fx.]+)*":"\\A[A-Za-z0-9_:=-]{1,60}( game=[0-9A-F:]{9} headset=[0-9A-F:]{9} high=[a-z]{1,8})?(?![\\\\/.])");
                t.AppendLine("Headset = "+last.headset_problem+(last.headset_started?" after a good image":"")+(known.Success?" / "+known.Value:""));
            }
            if(last.omitted_reasons!=null&&last.omitted_reasons.Count>0)
                t.AppendLine("Mods left out = "+last.omitted_reasons.Count+" ("+String.Join(", ",last.omitted_reasons.Values.SelectMany(row=>row.Split(new[]{" · "},StringSplitOptions.None))
                    .Where(part=>Regex.IsMatch(part,"\\A(MOD|HOST|SCRIPT|ASI)_[A-Z0-9_]+\\z")).Distinct())+")");
            if(last.nvidia_shadows_replaced)t.AppendLine("NVIDIA PCSS replaced = yes");
            t.AppendLine("Runtime = "+RuntimeName(resolution==null?last.runtime_name:resolution.Runtime));
            if(resolution==null)t.AppendLine("Resolution = unavailable");
            else if(resolution.Transition!=0)t.AppendLine("Resolution = transition");
            else {
                t.AppendLine("Recommended = "+resolution.RecommendedWidth+" x "+resolution.RecommendedHeight);
                t.AppendLine("Per eye = "+resolution.OutputWidth+" x "+resolution.OutputHeight);
                t.AppendLine("Internal = "+resolution.InternalWidth+" x "+resolution.InternalHeight);
                t.AppendLine("SR = "+resolution.SR+" / NR = "+resolution.NR);
                t.AppendLine("Reason = "+resolution.ReasonText());
            }
            return t.ToString();
        }
        internal static string Read(Env env){
            SessionRecord last=null;string dir=null;
            foreach(string d in Directory.EnumerateDirectories(env.Dir("sessions"))){
                try {
                    string path=SafeFs.Under(d,"session.json");SafeFs.NoLinks(path);
                    if(!File.Exists(path)||new FileInfo(path).Length>4*1024*1024)continue;
                    var r=Json.Read<SessionRecord>(path);
                    if(r!=null&&r.schema=="gtavxr-suite2-session-v1"&&r.id==Path.GetFileName(d)&&
                       (last==null||String.CompareOrdinal(r.started_utc,last.started_utc)>0)){dir=d;last=r;}
                }catch(Exception){continue;}
            }
            ResolutionReport resolution=null;
            if(last!=null&&last.game!=null)try{
                string path=SafeFs.Under(dir,"native/effective-resolution.ini");SafeFs.NoLinks(path);
                using(var f=new FileStream(path,FileMode.Open,FileAccess.Read,FileShare.ReadWrite|FileShare.Delete)){
                    var buf=new byte[8193];int used=0,n;
                    while(used<buf.Length&&(n=f.Read(buf,used,buf.Length-used))>0)used+=n;
                    if(used<buf.Length)resolution=ResolutionReport.Parse(Encoding.UTF8.GetString(buf,0,used).TrimStart('\uFEFF'),last,DateTime.UtcNow);
                }
            }catch(Exception){resolution=null;}
            return Format(last,resolution);
        }
        internal static void Review(Window owner,Env env){
            var preview=new TextBox{AcceptsReturn=true,TextWrapping=TextWrapping.Wrap,VerticalScrollBarVisibility=ScrollBarVisibility.Auto,Padding=new Thickness(12),FontSize=15,IsReadOnly=false};
            var w=new Window{Owner=owner,Title=L.S("support.last"),Width=690,Height=540,MinWidth=420,MinHeight=270,WindowStartupLocation=WindowStartupLocation.CenterOwner};
            var grid=new DockPanel{Margin=new Thickness(14)};
            var note=new TextBlock{Text=L.S("support.hint"),Margin=new Thickness(0,0,0,10)};
            DockPanel.SetDock(note,Dock.Top);grid.Children.Add(note);
            var save=new Button{Content=L.S("support.save"),Padding=new Thickness(10),Margin=new Thickness(0,10,0,0),IsEnabled=false};
            save.Click+=(a,b)=>{
                var d=new Microsoft.Win32.SaveFileDialog{FileName="GTAVXR-report.txt",DefaultExt=".txt",Filter="Text|*.txt",OverwritePrompt=true};
                if(d.ShowDialog(w)!=true)return;
                try{File.WriteAllText(d.FileName,preview.Text,new UTF8Encoding(false));w.Close();}
                catch(Exception){MessageBox.Show(w,L.S("support.failed"));}
            };
            DockPanel.SetDock(save,Dock.Bottom);grid.Children.Add(save);grid.Children.Add(preview);w.Content=grid;
            preview.IsReadOnly=true;
            System.Threading.Tasks.Task.Run(()=>Read(env)).ContinueWith(task=>{
                if(task.IsFaulted){var ignored=task.Exception;}
                if(!w.IsVisible)return;
                preview.Text=task.Status==System.Threading.Tasks.TaskStatus.RanToCompletion?task.Result:L.S("support.none");
                preview.IsReadOnly=false;save.IsEnabled=preview.Text!=L.S("support.none");
            },System.Threading.Tasks.TaskScheduler.FromCurrentSynchronizationContext());
            w.ShowDialog();
        }
    }
}
