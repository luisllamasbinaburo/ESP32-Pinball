// SPDX-License-Identifier: Apache-2.0
#include "Scene.h"
namespace world {
struct Post { int x,y,r; };
static const Post posts[]={{40,72,12},{94,72,12},{67,105,14},{26,131,8},{108,131,8}};
struct Rail { int x,y,u,v; };
static const Rail rails[]={{7,57,32,28},{102,28,127,57},{7,175,35,203},{99,203,127,175},
                           {23,156,40,179},{111,156,94,179}};
bool Scene::begin(int w,int h) {
    if(!init(w,h)) return false;
    bot_=false; score_=0; lives_=3; wait_=0; tick_=carry_=0;
    buttons(false,false);
    serve(); draw();
    return true;
}
void Scene::serve() {
    x_=115; y_=154; vx_=-34-lives_*5; vy_=-298;
    flip_[0]=flip_[1]=0;
    for(auto& f:lights_) f=0;
}
void Scene::buttons(bool left,bool right) {
    bot_=false;
    if(!lives_ && left && right) { lives_=3; score_=0; wait_=0; serve(); }
    down_[0]=left; down_[1]=right;
}
bool Scene::valid() const {
    return x_>=0 && x_<W && y_>=0 && y_<=H+8 && lives_>=0 && lives_<=3;
}
bool Scene::bounce(float x,float y,float r,float restitution,float kick) {
    float dx=x_-x,dy=y_-y,d2=dx*dx+dy*dy;
    if(d2>=r*r || d2<.00001f) return false;
    float d=sqrtf(d2),nx=dx/d,ny=dy/d;
    x_+=nx*(r-d); y_+=ny*(r-d);
    float speed=vx_*nx+vy_*ny;
    if(speed>=0 && kick==0) return false;
    float impulse=bound(-speed*(1+restitution)+kick,0,700);
    vx_+=impulse*nx; vy_+=impulse*ny;
    return speed<0;
}
void Scene::segment(float x,float y,float u,float v,float kick) {
    float dx=u-x,dy=v-y;
    float t=bound(((x_-x)*dx+(y_-y)*dy)/(dx*dx+dy*dy),0,1);
    bounce(x+t*dx,y+t*dy,6,.83f,kick*(.45f+.55f*t));
}
void Scene::step() {
    ++tick_;
    if(!lives_) {
        if(bot_) { lives_=3; score_=0; serve(); }
        return;
    }
    if(wait_>0) { if(!--wait_) serve(); return; }
    for(auto& l:lights_) if(l) --l;
    vy_+=config::Gravity*.005f;
    x_+=vx_*.005f; y_+=vy_*.005f;
    if(x_<11) { x_=11; vx_=fabsf(vx_)*.9f; }
    if(x_>123) { x_=123; vx_=-fabsf(vx_)*.9f; }
    if(y_<32) { y_=32; vy_=fabsf(vy_)*.92f; }
    for(auto r:rails) segment(r.x,r.y,r.u,r.v,0);
    for(int i=0;i<5;i++) {
        auto p=posts[i];
        if(bounce(p.x,p.y,p.r+4,1,lights_[i]?0:55) && !lights_[i]) {
            lights_[i]=34;
            score_+=i==2?250:100;
        }
    }
    for(int i=0;i<2;i++) {
        int pivot=i?99:35,s=i?-1:1;
        bool pressed=bot_?(y_>186 && vy_>0 && (x_-67)*s<5):down_[i];
        float prev=flip_[i];
        flip_[i]=bound(prev+(pressed?.1f:-.065f),0,1);
        segment(pivot,203,pivot+s*25,215-24*flip_[i],flip_[i]>prev?330:0);
    }
    float speed=sqrtf(vx_*vx_+vy_*vy_);
    if(speed>370) { vx_*=370/speed; vy_*=370/speed; }
    if(y_>244) { --lives_; wait_=90; }
}
void Scene::update(uint32_t dt) {
    carry_+=dt>1000?1000:dt;
    while(carry_>=5) { carry_-=5; step(); }
    draw();
}
void Scene::bar(int x,int y,int u,int v,int r,Color c) {
    int n=abs(x-u)+abs(y-v);
    for(int i=0;i<=n;i++) oval(x+(u-x)*i/n,y+(v-y)*i/n,r,r,c);
}
void Scene::draw() {
    Color cyan=rgb(49,245,249),pink=rgb(255,43,146),amber=rgb(255,191,56);
    Color navy=rgb(9,8,35);
    box(0,0,W,H,navy);
    for(int y=26;y<H;y++) box(6,y,123,1,rgb(17+y/9,11,45+y/9));
    for(int x=-220;x<260;x+=18) {
        line(x,26,x+110,239,rgb(62,23,87));
        line(x,26,x-110,239,rgb(62,23,87));
    }
    box(5,24,125,2,pink);
    box(4,25,3,155,cyan); box(128,25,3,155,cyan);
    for(int i=0;i<18;i++) {
        Color c=(i+tick_/20)%4?rgb(82,40,111):amber;
        box(1,32+i*8,2,4,c); box(132,32+i*8,2,4,c);
    }
    for(auto r:rails) {
        bar(r.x,r.y,r.u,r.v,3,rgb(118,19,110));
        bar(r.x,r.y,r.u,r.v,2,pink);
        line(r.x,r.y,r.u,r.v,65535);
    }
    for(int i=0;i<5;i++) {
        auto p=posts[i]; int r=p.r;
        Color c=i==2?pink:i>2?amber:cyan;
        for(int j=6;j>0;j--) oval(p.x,p.y,r+j,r+j,mix(navy,c,(7-j)*(lights_[i]?34:12)));
        oval(p.x,p.y,r,r,lights_[i]?65535:c);
        oval(p.x,p.y,r-2,r-2,navy);
        oval(p.x,p.y,r-4,r-4,lights_[i]?c:mix(navy,c,110));
        if(i<3) text(p.x-5,p.y-2,i==2?"250":"100",65535);
        else oval(p.x,p.y,2,2,65535);
    }
    for(int i=0;i<5;i++) {
        int x=39+i*14;
        oval(x,42,4,4,(tick_/25)%5==unsigned(i)?65535:amber);
    }
    for(int i=0;i<3;i++) {
        int y=146+i*9;
        Color c=tick_/20%3==unsigned(2-i)?cyan:pink;
        line(56,y+5,67,y,c); line(67,y,78,y+5,c);
    }
    for(int i=0;i<2;i++) {
        int pivot=i?99:35,x=pivot+(i?-25:25),y=215-int(24*flip_[i]);
        bar(pivot,203,x,y,4,cyan);
        bar(pivot,203,x,y,2,65535);
        oval(pivot,203,2,2,navy);
    }
    char score[16];
    snprintf(score,sizeof(score),"%06d",score_%1000000);
    text(7,7,score,amber,2);
    for(int i=0;i<3;i++) oval(97+i*12,11,4,4,i<lives_?cyan:rgb(56,40,83));
    if(!lives_) {
        box(20,103,95,32,navy);
        text(32,109,"GAME OVER",pink,2);
        text(39,124,"HOLD A AND B",65535);
    } else if(!wait_) {
        int x=int(x_),y=int(y_);
        oval(x+1,y+2,5,5,navy);
        oval(x,y,4,4,rgb(133,164,203));
        oval(x-1,y-1,3,3,65535);
        dot(x-2,y-2,cyan);
    }
}
}
