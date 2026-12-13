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
    const Color ink=rgb(7,22,32),felt=rgb(10,62,69),teal=rgb(33,162,150);
    const Color brass=rgb(181,113,49),gold=rgb(255,194,81),ivory=rgb(255,238,187);
    const Color cherry=rgb(211,43,51),wine=rgb(87,23,36),slate=rgb(62,94,105);
    const Color stripe=rgb(29,98,97);
    // Screen-printed playfield, pinstripes and brass side trim.
    box(0,0,W,H,ink);
    for(int y=24;y<H;y++) box(6,y,123,1,mix(felt,ink,abs(y-94)));
    auto star=[&](int x,int y,int r,Color c) {
        for(int i=-r;i<=r;i++) {
            int w=(r-abs(i))*(r-abs(i))/(r*2);
            box(x-w,y+i,2*w+1,1,c);
        }
        line(x-r,y,x+r,y,c);
    };
    for(int i=0;i<42;i++)
        star(15+hash(i+1)%105,48+hash(i+23)%143,i%3+1,stripe);
    for(int s:{-1,1}) {
        int edge=67+s*61;
        box(edge-2,26,5,151,brass);
        box(edge-1,26,2,151,ivory);
        line(edge-5*s,55,edge-5*s,172,teal);
        for(int j=0;j<3;j++) {
            int x=67+s*(56-j*3);
            line(x,77,x,102+j*3,stripe);
            line(x,102+j*3,67+s*25,130,stripe);
        }
        for(int j=0;j<12;j++) {
            int y=53+10*j;
            box(65+s*65,y-2,4,5,ink);
            box(66+s*65,y-1,2,3,(j+tick_/19)%4?brass:ivory);
        }
        for(int j=0;j<3;j++) {
            line(67+s*(54-j*4),175,67+s*31,198-j*4,brass);
            line(67+s*(54-j*4),176,67+s*31,199-j*4,gold);
        }
        line(67+s*61,184,67+s*34,211,teal);
        line(67+s*61,187,67+s*34,214,stripe);
    }
    box(5,24,125,2,brass);
    box(6,25,123,1,ivory);
    // The five chase lamps sit in individual brass sockets.
    for(int i=0;i<5;i++) {
        int x=39+i*14,y=39+abs(i-2)*2;
        bool on=(tick_/25)%5==unsigned(i);
        oval(x,y,6,6,ink); oval(x,y,5,5,brass);
        oval(x,y,4,4,on?gold:wine); oval(x,y-1,3,3,on?ivory:cherry);
        dot(x-1,y-2,65535);
    }
    for(auto r:rails) {
        bar(r.x,r.y+2,r.u,r.v+2,4,ink);
        bar(r.x,r.y,r.u,r.v,3,brass);
        bar(r.x,r.y-1,r.u,r.v-1,2,ivory);
        line(r.x,r.y-1,r.u,r.v-1,cherry);
        for(int i:{0,1}) oval(i?r.u:r.x,(i?r.v:r.y)-1,1,1,ink);
    }
    // Raised enamel bumpers with metal rims, inset scoring discs and flash rings.
    for(int i=0;i<5;i++) {
        auto p=posts[i];
        int x=p.x,y=p.y,r=p.r;
        bool lit=lights_[i]>0;
        Color enamel=i==2?teal:cherry;
        oval(x,y+3,r+3,r+3,ink);
        if(lit) for(int j=6;j>0;j--)
            oval(x,y,r+j,r+j,mix(felt,gold,(7-j)*lights_[i]));
        oval(x,y,r+2,r+2,brass);
        oval(x,y-1,r+1,r+1,ivory);
        oval(x,y,r,r,ink);
        oval(x,y,r-1,r-1,lit?gold:enamel);
        oval(x,y-1,r-3,r-3,lit?ivory:mix(enamel,ivory,64));
        oval(x,y,r-4,r-4,lit?ivory:ink);
        if(i<3) text(x-5,y-2,i==2?"250":"100",lit?wine:ivory);
        else star(x,y,3,lit?wine:gold);
        box(x-3,y-r+2,6,1,ivory);
    }
    // Winged star emblem, with a descending row of guide lamps.
    for(int s:{-1,1}) {
        for(int i=0;i<3;i++) {
            int y=141+i*5;
            for(int j=0;j<3;j++) line(67+s*10,y+j,67+s*(28-5*i),y-6+j,i==1?gold:ivory);
        }
        star(67+s*19,164,3,gold);
        star(67+s*13,57,3,ivory);
    }
    oval(67,145,12,12,brass); oval(67,145,11,11,ivory);
    oval(67,145,10,10,cherry);
    star(67,145,8,gold); star(67,145,5,ivory);
    for(int i=0;i<3;i++) {
        int y=163+i*7;
        Color c=tick_/20%3==unsigned(2-i)?ivory:teal;
        for(int j=0;j<3;j++) {
            line(60,y+3+j,67,y+j,c); line(67,y+j,74,y+3+j,c);
        }
    }
    // Tapered ivory flippers with scarlet rubbers.
    for(int i=0;i<2;i++) {
        int pivot=i?99:35,s=i?-1:1,dy=12-int(24*flip_[i]);
        for(int pass=0;pass<3;pass++) for(int j=0;j<=25;j++) {
            int r=6-j/10-pass;
            oval(pivot+s*j,203+dy*j/25+(pass==0?2:0),r,r,pass==0?ink:pass==1?cherry:ivory);
        }
        oval(pivot,203,3,3,brass); oval(pivot,203,2,2,ink); dot(pivot-1,202,65535);
    }
    box(0,223,W,17,ink);
    box(4,225,127,1,brass);
    for(int x:{15,25,109,119}) star(x,232,3,gold);
    text(32,230,"S T A R   C L U B",ivory);
    char score[16];
    snprintf(score,sizeof(score),"%06d",score_%1000000);
    text(8,3,"SCORE",teal);
    text(8,10,score,gold,2);
    text(91,3,"BALLS",teal);
    for(int i=0;i<3;i++) {
        int x=94+i*13;
        oval(x,15,4,4,i<lives_?brass:slate);
        if(i<lives_) oval(x-1,14,3,3,ivory);
    }
    if(!lives_) {
        box(19,102,97,34,gold); box(20,103,95,32,ink);
        text(32,109,"GAME OVER",ivory,2);
        text(43,124,"HOLD A AND B",gold);
    } else if(!wait_) {
        int x=int(x_),y=int(y_);
        oval(x+1,y+2,5,5,ink);
        oval(x,y,4,4,rgb(133,167,197));
        oval(x,y-1,3,3,65535);
        box(x-3,y+1,7,1,slate);
        box(x-1,y+2,3,1,65535);
    }
}
}
