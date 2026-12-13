// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "Canvas.h"
namespace world {
class Scene:public Canvas {
public:
    bool begin(int w,int h);
    void update(uint32_t dt);
    size_t memoryBytes() const { return sizeof(*this)+2*W*H; }
    void buttons(bool left,bool right);
    void demo() { bot_=true; }
    int score() const { return score_; }
    int lives() const { return lives_; }
    bool valid() const;
private:
    float x_=0,y_=0,vx_=0,vy_=0,flip_[2]{};
    bool down_[2]{},bot_=false;
    int score_=0,lives_=3,lights_[5]{},wait_=0;
    uint32_t carry_=0,tick_=0;
    void serve();
    void step();
    void draw();
    bool bounce(float x,float y,float r,float restitution,float kick);
    void segment(float x,float y,float u,float v,float kick);
    void bar(int x,int y,int u,int v,int r,Color c);
};
}
