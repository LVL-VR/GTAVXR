#pragma once
// Stick navigation over the rectangles that are drawn. There is no table of rows and columns to keep in step
// with the layout: whatever is in line with the highlighted target, in the direction pushed, is the next one.
#include "spatial118.h"
namespace gx_spatial118 {
struct GridWalk {
    enum { Most=32, Reach=400 };
    Sheet::Rect at[Most];
    int id[Most];
    unsigned count;
    GridWalk():count(0){}
    void add(int name,const Sheet::Rect& r){if(count<Most&&r.w>0&&r.h>0){at[count]=r;id[count++]=name;}}
    static double off(double p,int lo,int size){return p<lo?lo-p:p>lo+size?p-lo-size:0;}
    static int apart(int a,int aw,int b,int bw){return b>a+aw?b-a-aw:a>b+bw?a-b-bw:0;}
    int find(int name)const{for(unsigned i=0;i<count;++i)if(id[i]==name)return int(i);return -1;}
    // px,py: the line being followed. Index of the next target, or -1 at the edge.
    int next(int k,int dx,int dy,double px,double py)const{
        const Sheet::Rect& c=at[k];int best=-1;double low=1e9;
        for(unsigned i=0;i<count;++i){
            const Sheet::Rect& r=at[i];
            const int gap=dx>0?r.x-c.x-c.w:dx<0?c.x-r.x-r.w:dy>0?r.y-c.y-c.h:c.y-r.y-r.h;
            const int side=dx?apart(c.y,c.h,r.y,r.h):apart(c.x,c.w,r.x,r.w);
            if(int(i)==k||gap<-2||side>Reach)continue;
            const double cost=gap+2*(dx?off(py,r.y,r.h):off(px,r.x,r.w));
            if(cost<low){low=cost;best=int(i);}
        }
        return best;
    }
};
// Remembers the line, so going across a wide target and coming back returns to the same column.
struct GridLine {
    unsigned page;int at;double x,y;
    GridLine():page(0),at(-1),x(0),y(0){}
    int step(const GridWalk& w,unsigned where,int from,int dx,int dy,bool wrap){
        const int k=w.find(from);if(k<0||(!dx&&!dy))return from;
        if(page!=where||at!=from){const Sheet::Rect& r=w.at[k];x=r.x+r.w*.5;y=r.y+r.h*.5;}
        page=where;
        int to=w.next(k,dx,dy,x,y);
        if(to<0&&wrap){
            to=k;
            for(unsigned n=0;n<w.count;++n){const int back=w.next(to,-dx,-dy,x,y);if(back<0)break;to=back;}
            if(to==k)to=-1;
        }
        if(to<0){at=from;return from;}
        const Sheet::Rect& r=w.at[to];
        if(dx)x=r.x+r.w*.5;else y=r.y+r.h*.5;
        return at=w.id[to];
    }
};
}
