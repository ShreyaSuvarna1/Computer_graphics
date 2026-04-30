/*
 * Plant Life Cycle Animation - OpenGL/GLUT
 * 15 Scenes | Press ENTER to advance, R to restart, ESC to quit
 */

#ifdef _WIN32
#include <windows.h>
#include <GL/glut.h>
#else
#include <GL/glut.h>
#endif

#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

int   currentScene = 0;
float animTime     = 0.0f;
const int TOTAL_SCENES = 20;

/* ── Helpers ───────────────────────────────────────────────── */
void col3(float r,float g,float b){glColor3f(r,g,b);}
void col4(float r,float g,float b,float a){glColor4f(r,g,b,a);}

void fillCircle(float cx,float cy,float r,int s){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx,cy);
    for(int i=0;i<=s;i++){float a=2*M_PI*i/s;glVertex2f(cx+r*cosf(a),cy+r*sinf(a));}
    glEnd();
}
void fillEllipse(float cx,float cy,float rx,float ry,int s){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx,cy);
    for(int i=0;i<=s;i++){float a=2*M_PI*i/s;glVertex2f(cx+rx*cosf(a),cy+ry*sinf(a));}
    glEnd();
}
void fillRect(float x,float y,float w,float h){
    glBegin(GL_QUADS);
    glVertex2f(x,y);glVertex2f(x+w,y);glVertex2f(x+w,y+h);glVertex2f(x,y+h);
    glEnd();
}
void drawStem(float x0,float y0,float x1,float y1,float t){
    float dx=x1-x0,dy=y1-y0,len=sqrtf(dx*dx+dy*dy)+0.0001f;
    float nx=-dy/len*t,ny=dx/len*t;
    glBegin(GL_QUADS);
    glVertex2f(x0-nx,y0-ny);glVertex2f(x0+nx,y0+ny);
    glVertex2f(x1+nx,y1+ny);glVertex2f(x1-nx,y1-ny);
    glEnd();
}
void drawLeaf(float cx,float cy,float lx,float ly,float size){
    float base=atan2f(ly,lx);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx,cy);
    for(int i=0;i<=20;i++){
        float a=base-M_PI/4.0f+(M_PI/2.0f)*i/20.0f;
        glVertex2f(cx+size*cosf(a),cy+size*sinf(a));
    }
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(cx,cy);
    glVertex2f(cx+size*cosf(base-M_PI/4),cy+size*sinf(base-M_PI/4));
    glVertex2f(cx+size*1.6f*cosf(base),cy+size*1.6f*sinf(base));
    glVertex2f(cx,cy);
    glVertex2f(cx+size*cosf(base+M_PI/4),cy+size*sinf(base+M_PI/4));
    glVertex2f(cx+size*1.6f*cosf(base),cy+size*1.6f*sinf(base));
    glEnd();
}
void drawPetal(float cx,float cy,float angle,float len,float w,float r,float g,float b){
    col3(r,g,b);
    float ax=cosf(angle),ay=sinf(angle);
    float px=-ay*w,py=ax*w;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx+ax*len,cy+ay*len);
    for(int i=0;i<=20;i++){
        float f=(float)i/20.0f;
        glVertex2f(cx+ax*len*f+px*sinf(M_PI*f),cy+ay*len*f+py*sinf(M_PI*f));
    }
    glEnd();
}
void drawSky(float r1,float g1,float b1,float r2,float g2,float b2){
    glBegin(GL_QUADS);
    glColor3f(r2,g2,b2);glVertex2f(-1,-1);glVertex2f(1,-1);
    glColor3f(r1,g1,b1);glVertex2f(1,1);glVertex2f(-1,1);
    glEnd();
}
void drawCloud(float cx,float cy,float s){
    col3(1,1,1);
    fillCircle(cx,cy,s*0.5f,20);
    fillCircle(cx-s*0.4f,cy-s*0.1f,s*0.35f,20);
    fillCircle(cx+s*0.4f,cy-s*0.1f,s*0.35f,20);
    fillCircle(cx+s*0.2f,cy+s*0.1f,s*0.30f,20);
}
void drawSun(float cx,float cy,float r,float t){
    col3(1.0f,0.95f,0.3f);
    fillCircle(cx,cy,r,40);
    for(int i=0;i<12;i++){
        float a=2*M_PI*i/12+t;
        float x1=cx+r*1.2f*cosf(a),y1=cy+r*1.2f*sinf(a);
        float x2=cx+r*1.6f*cosf(a),y2=cy+r*1.6f*sinf(a);
        glLineWidth(2);glBegin(GL_LINES);glVertex2f(x1,y1);glVertex2f(x2,y2);glEnd();glLineWidth(1);
    }
}
void drawRain(float t){
    col3(0.5f,0.7f,1.0f);
    for(int i=0;i<20;i++){
        float x=-0.9f+i*0.09f;
        float y=fmodf(0.8f-i*0.13f-t*1.5f,1.8f)-0.9f;
        glLineWidth(1);
        glBegin(GL_LINES);glVertex2f(x,y);glVertex2f(x-0.01f,y-0.06f);glEnd();
    }
}
void drawGround(float r,float g,float b){
    col3(r,g,b);fillRect(-1,-1,2,0.52f);
}
void drawText(float x,float y,const char*s,float r,float g,float b){
    col3(r,g,b);glRasterPos2f(x,y);
    for(;*s;s++)glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,*s);
}
void drawSmallText(float x,float y,const char*s,float r,float g,float b){
    col3(r,g,b);glRasterPos2f(x,y);
    for(;*s;s++)glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12,*s);
}
void drawHUD(const char*title,const char*desc){
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    col4(0,0,0,0.6f);fillRect(-1,-1,2,0.26f);
    glDisable(GL_BLEND);
    drawText(-0.95f,-0.80f,title,1.0f,1.0f,0.3f);
    drawText(-0.95f,-0.90f,desc,0.9f,0.9f,0.9f);
    char hint[80];
    sprintf(hint,"Scene %d/%d  |  ENTER=next  R=restart  ESC=quit",currentScene+1,TOTAL_SCENES);
    drawSmallText(-0.95f,-0.98f,hint,0.6f,0.9f,1.0f);
}

/* ═══════════════ 15 SCENES ════════════════════════════════ */

void scene0(){
    float t=animTime;
    drawSky(0.55f,0.75f,0.95f,0.82f,0.92f,1.0f);
    drawGround(0.38f,0.26f,0.12f);
    col3(0.28f,0.18f,0.08f);
    for(int i=-4;i<=4;i++){float x=i*0.22f;drawStem(x,-0.54f,x+0.06f,-0.78f,0.004f);}
    if(t>0.4f){float a=(t-0.4f)/0.6f;col3(0.7f*a,0.5f*a,0.2f*a);fillEllipse(0,-0.52f,0.05f,0.03f,30);}
    drawCloud(-0.6f,0.75f,0.15f);drawCloud(0.5f,0.85f,0.12f);
    drawHUD("Scene 1: Barren Earth","A parched, cracked land waits in silence. A lone seed falls onto dry soil.");
}

void scene1(){
    float t=animTime;
    drawSky(0.50f,0.72f,0.92f,0.78f,0.90f,1.0f);
    col3(0.25f,0.15f,0.07f);fillRect(-1,-1,2,0.52f);
    col3(0.35f,0.24f,0.12f);fillRect(-1,-0.52f,2,0.03f);
    float sy=-0.52f-t*0.18f;
    col3(0.70f,0.50f,0.20f);fillEllipse(0,sy,0.05f,0.03f,30);
    for(int i=0;i<8;i++){
        float a=2*M_PI*i/8;float rr=0.09f+t*0.05f;
        col3(0.4f,0.6f,0.9f);fillCircle(cosf(a)*rr,sy+sinf(a)*rr*0.4f,0.010f,12);
    }
    drawHUD("Scene 2: Seed Buried in Soil","The seed is pressed into moist earth. Water seeps in, waking the embryo inside.");
}

void scene2(){
    float t=animTime;
    drawSky(0.48f,0.70f,0.90f,0.75f,0.88f,1.0f);
    col3(0.22f,0.14f,0.06f);fillRect(-1,-1,2,0.52f);
    col3(0.32f,0.22f,0.10f);fillRect(-1,-0.52f,2,0.03f);
    col3(0.70f,0.50f,0.20f);fillEllipse(0,-0.70f,0.05f,0.03f,30);
    float rl=t*0.28f;
    col3(0.88f,0.82f,0.65f);drawStem(0,-0.73f,0,-0.73f-rl,0.008f);
    if(t>0.5f){float f=(t-0.5f)/0.5f;
        for(int i=1;i<=4;i++){float ry=-0.73f-rl*i/4.0f;
            drawStem(0,ry,0.05f*f,ry-0.03f,0.004f);drawStem(0,ry,-0.05f*f,ry-0.03f,0.004f);}
    }
    drawHUD("Scene 3: Radicle Emerges","The seed coat splits. A white radicle pushes downward, seeking water and anchor.");
}

void scene3(){
    float t=animTime;
    drawSky(0.50f,0.73f,0.91f,0.77f,0.89f,1.0f);
    col3(0.23f,0.14f,0.06f);fillRect(-1,-1,2,0.52f);
    col3(0.32f,0.22f,0.10f);fillRect(-1,-0.52f,2,0.03f);
    col3(0.88f,0.82f,0.65f);drawStem(0,-0.70f,0,-1.0f,0.010f);
    for(int i=0;i<4;i++){float ry=-0.75f-i*0.06f;float rx=(i%2==0)?0.06f:-0.06f;
        drawStem(0,ry,rx,ry-0.05f,0.005f);}
    col3(0.68f,0.48f,0.18f);fillEllipse(0,-0.70f,0.05f,0.03f,30);
    float archH=t*0.32f;
    col3(0.55f,0.75f,0.30f);
    glLineWidth(4);glBegin(GL_LINE_STRIP);
    for(int i=0;i<=20;i++){float f=i/20.0f;
        glVertex2f(sinf(f*M_PI)*0.07f,-0.52f+f*archH);}
    glEnd();glLineWidth(1);
    drawHUD("Scene 4: Hypocotyl Arches Upward","The shoot bends into a protective hook, pushing up through the dark soil.");
}

void scene4(){
    float t=animTime;
    drawSky(0.45f,0.75f,0.92f,0.80f,0.92f,1.0f);
    drawGround(0.28f,0.50f,0.16f);
    float sh=0.10f+t*0.20f;
    col3(0.42f,0.65f,0.24f);drawStem(0,-0.50f,0,-0.50f+sh,0.014f);
    float ang=0.4f+t*0.6f;
    col3(0.52f,0.72f,0.28f);
    drawLeaf(0,-0.50f+sh,cosf(M_PI/2+ang),sinf(M_PI/2+ang),0.08f);
    drawLeaf(0,-0.50f+sh,cosf(M_PI/2-ang),sinf(M_PI/2-ang),0.08f);
    drawSun(0.75f,0.80f,0.08f,animTime*0.5f);
    drawHUD("Scene 5: Seedling Breaks Ground","Two cotyledons unfurl above soil. The first green! Photosynthesis begins.");
}

void scene5(){
    float t=animTime;
    drawSky(0.42f,0.73f,0.90f,0.78f,0.90f,1.0f);
    drawGround(0.26f,0.48f,0.15f);
    float sh=0.30f+t*0.15f;
    col3(0.38f,0.62f,0.20f);drawStem(0,-0.50f,0,-0.50f+sh,0.017f);
    float fade=1.0f-t*0.35f;
    col3(0.52f*fade,0.72f*fade,0.28f*fade);
    drawLeaf(0,-0.50f+0.28f,-0.9f,0.5f,0.09f);drawLeaf(0,-0.50f+0.28f,0.9f,0.5f,0.09f);
    col3(0.22f,0.58f,0.16f);
    float ls=t*0.11f;
    drawLeaf(0,-0.50f+sh,-0.7f,0.9f,ls);drawLeaf(0,-0.50f+sh,0.7f,0.9f,ls);
    drawSun(0.75f,0.80f,0.09f,animTime*0.5f);
    drawHUD("Scene 6: First True Leaves Appear","Real leaves emerge above cotyledons, producing food through photosynthesis.");
}

void scene6(){
    float t=animTime;
    drawSky(0.40f,0.70f,0.88f,0.76f,0.88f,1.0f);
    col3(0.24f,0.15f,0.07f);fillRect(-1,-1,2,0.52f);
    col3(0.26f,0.48f,0.14f);fillRect(-1,-0.52f,2,0.04f);
    float sh=0.50f+t*0.10f;
    col3(0.20f,0.52f,0.12f);drawStem(0,-0.50f,0,-0.50f+sh,0.020f);
    col3(0.22f,0.58f,0.16f);
    drawLeaf(0,-0.50f+0.18f,-1.0f,0.3f,0.12f);drawLeaf(0,-0.50f+0.18f,1.0f,0.3f,0.12f);
    drawLeaf(0,-0.50f+0.36f,-0.8f,0.8f,0.10f);drawLeaf(0,-0.50f+0.36f,0.8f,0.8f,0.10f);
    drawLeaf(0,-0.50f+sh,0.0f,1.0f,0.08f);
    col3(0.75f,0.65f,0.45f);
    for(int i=0;i<7;i++){float a=M_PI+(float)i/6.0f*M_PI;float rl=(0.12f+i*0.05f)*t;
        drawStem(0,-0.72f,rl*cosf(a),-0.72f+rl*sinf(a)*0.5f,0.006f);}
    drawHUD("Scene 7: Root Network Expands","Underground roots branch wide, absorbing water and minerals from the soil.");
}

void scene7(){
    float t=animTime;
    drawSky(0.28f,0.62f,0.98f,0.70f,0.88f,1.0f);
    drawGround(0.22f,0.46f,0.12f);
    float sh=0.60f+t*0.20f;
    col3(0.18f,0.50f,0.10f);drawStem(0,-0.50f,0,-0.50f+sh,0.024f);
    col3(0.20f,0.55f,0.14f);
    drawLeaf(0,-0.50f+0.15f,-1.0f,0.2f,0.13f);drawLeaf(0,-0.50f+0.15f,1.0f,0.2f,0.13f);
    drawLeaf(0,-0.50f+0.32f,-0.9f,0.6f,0.12f);drawLeaf(0,-0.50f+0.32f,0.9f,0.6f,0.12f);
    drawLeaf(0,-0.50f+0.50f,-0.7f,0.9f,0.11f);drawLeaf(0,-0.50f+0.50f,0.7f,0.9f,0.11f);
    drawLeaf(0,-0.50f+sh,0.0f,1.0f,0.09f);
    drawSun(0.70f,0.75f,0.10f,animTime*0.4f);
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    col4(1.0f,0.95f,0.5f,0.07f);
    for(int i=-2;i<=2;i++){float bx=0.70f+i*0.05f;
        glBegin(GL_TRIANGLES);
        glVertex2f(bx,0.75f);glVertex2f(bx+0.04f,0.75f);glVertex2f(bx+i*0.15f,-0.50f);
        glEnd();}
    glDisable(GL_BLEND);
    drawHUD("Scene 8: Rapid Vegetative Growth","Fueled by sunlight and minerals, the plant shoots taller every day.");
}

void scene8(){
    float t=animTime;
    drawSky(0.40f,0.48f,0.60f,0.60f,0.68f,0.80f);
    drawGround(0.22f,0.46f,0.12f);
    col3(0.18f,0.50f,0.10f);drawStem(0,-0.50f,0,-0.50f+0.70f,0.024f);
    col3(0.20f,0.55f,0.14f);
    drawLeaf(0,-0.35f,-1.0f,0.2f,0.13f);drawLeaf(0,-0.35f,1.0f,0.2f,0.13f);
    drawLeaf(0,-0.18f,-0.8f,0.7f,0.12f);drawLeaf(0,-0.18f,0.8f,0.7f,0.12f);
    drawLeaf(0,0.00f,-0.7f,0.9f,0.11f);drawLeaf(0,0.00f,0.7f,0.9f,0.11f);
    drawLeaf(0,0.20f,0.0f,1.0f,0.09f);
    col3(0.50f,0.55f,0.65f);
    fillEllipse(-0.1f,0.80f,0.35f,0.12f,30);fillEllipse(0.15f,0.85f,0.28f,0.10f,30);fillEllipse(-0.3f,0.78f,0.20f,0.09f,30);
    drawRain(t);
    col3(0.4f,0.55f,0.75f);fillEllipse(0,-0.52f,0.15f+t*0.05f,0.02f,20);
    drawHUD("Scene 9: Rain Nourishes the Plant","Raindrops soak into soil, dissolving minerals and carrying them to roots.");
}

void scene9(){
    float t=animTime;
    drawSky(0.30f,0.65f,0.95f,0.72f,0.88f,1.0f);
    drawGround(0.20f,0.44f,0.10f);
    col3(0.18f,0.50f,0.10f);drawStem(0,-0.50f,0,-0.50f+0.80f,0.025f);
    col3(0.20f,0.55f,0.14f);
    drawLeaf(0,-0.35f,-1.0f,0.2f,0.14f);drawLeaf(0,-0.35f,1.0f,0.2f,0.14f);
    drawLeaf(0,-0.15f,-0.8f,0.7f,0.13f);drawLeaf(0,-0.15f,0.8f,0.7f,0.13f);
    float budSize=0.02f+t*0.05f;
    col3(0.15f,0.45f,0.08f);fillEllipse(0,-0.50f+0.80f,budSize*0.6f,budSize,30);
    col3(0.12f,0.40f,0.06f);
    for(int i=0;i<5;i++){float a=M_PI/2+2*M_PI*i/5;
        drawLeaf(0,-0.50f+0.80f,cosf(a),sinf(a),budSize*0.8f);}
    drawSun(0.72f,0.78f,0.09f,animTime*0.4f);
    drawHUD("Scene 10: Flower Bud Forms","The plant matures. A tight green bud swells at the tip, full of promise.");
}

void scene10(){
    float t=animTime;
    drawSky(0.25f,0.60f,0.95f,0.68f,0.85f,1.0f);
    drawGround(0.18f,0.42f,0.10f);
    col3(0.18f,0.50f,0.10f);drawStem(0,-0.50f,0,-0.50f+0.80f,0.025f);
    col3(0.20f,0.55f,0.14f);
    drawLeaf(0,-0.35f,-1.0f,0.2f,0.14f);drawLeaf(0,-0.35f,1.0f,0.2f,0.14f);
    drawLeaf(0,-0.15f,-0.8f,0.7f,0.13f);drawLeaf(0,-0.15f,0.8f,0.7f,0.13f);
    float spread=t*0.12f;
    float tipY=-0.50f+0.80f;
    for(int i=0;i<8;i++){float a=2*M_PI*i/8+M_PI/2;
        drawPetal(0,tipY,a,spread,spread*0.4f,0.98f,0.35f,0.55f);}
    col3(1.0f,0.88f,0.20f);fillCircle(0,tipY,0.025f+t*0.015f,30);
    drawSun(0.72f,0.78f,0.09f,animTime*0.4f);
    drawCloud(-0.65f,0.75f,0.13f);
    drawHUD("Scene 11: Flower Blooms","Petals unfurl to reveal a beautiful flower, attracting pollinators.");
}

void scene11(){
    float t=animTime;
    drawSky(0.22f,0.58f,0.93f,0.66f,0.83f,1.0f);
    drawGround(0.18f,0.42f,0.10f);
    col3(0.18f,0.50f,0.10f);drawStem(0,-0.50f,0,-0.50f+0.80f,0.025f);
    col3(0.20f,0.55f,0.14f);
    drawLeaf(0,-0.35f,-1.0f,0.2f,0.14f);drawLeaf(0,-0.35f,1.0f,0.2f,0.14f);
    drawLeaf(0,-0.15f,-0.8f,0.7f,0.13f);drawLeaf(0,-0.15f,0.8f,0.7f,0.13f);
    float tipY=-0.50f+0.80f;
    for(int i=0;i<8;i++){float a=2*M_PI*i/8+M_PI/2;
        drawPetal(0,tipY,a,0.12f,0.048f,0.98f,0.35f,0.55f);}
    col3(1.0f,0.88f,0.20f);fillCircle(0,tipY,0.040f,30);
    /* bee */
    float bx=-0.7f+t*0.72f,by=tipY+0.05f+sinf(t*10)*0.05f;
    col3(1.0f,0.80f,0.0f);fillEllipse(bx,by,0.05f,0.03f,20);
    col3(0.1f,0.1f,0.1f);
    for(int i=0;i<3;i++){fillRect(bx-0.03f+i*0.022f,by-0.005f,0.014f,0.030f);}
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    col4(0.8f,0.9f,1.0f,0.7f);
    fillEllipse(bx-0.01f,by+0.025f,0.04f,0.015f,20);
    fillEllipse(bx+0.01f,by+0.025f,0.04f,0.015f,20);
    glDisable(GL_BLEND);
    col3(1.0f,0.95f,0.3f);
    for(int i=0;i<6;i++){float px2=bx+(float)i*0.04f-0.1f,py2=by-0.04f+sinf(i+t*5)*0.03f;
        fillCircle(px2,py2,0.006f,8);}
    drawHUD("Scene 12: Pollination","A bee dusted with pollen visits the flower. Fertilisation is triggered.");
}

void scene12(){
    float t=animTime;
    drawSky(0.28f,0.62f,0.88f,0.70f,0.84f,1.0f);
    drawGround(0.18f,0.42f,0.10f);
    col3(0.18f,0.50f,0.10f);drawStem(0,-0.50f,0,-0.50f+0.80f,0.025f);
    col3(0.20f,0.55f,0.14f);
    drawLeaf(0,-0.35f,-1.0f,0.2f,0.14f);drawLeaf(0,-0.35f,1.0f,0.2f,0.14f);
    drawLeaf(0,-0.15f,-0.8f,0.7f,0.13f);drawLeaf(0,-0.15f,0.8f,0.7f,0.13f);
    float tipY=-0.50f+0.80f;
    float fade=1.0f-t;
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    for(int i=0;i<8;i++){col4(0.98f,0.35f,0.55f,fade);
        float a=2*M_PI*i/8+M_PI/2;
        drawPetal(0,tipY-t*0.2f,a,0.12f,0.048f,0.98f,0.35f,0.55f);}
    glDisable(GL_BLEND);
    float fr=t*0.09f;
    col3(0.85f,0.30f,0.15f);fillEllipse(0,tipY,fr,fr*1.2f,30);
    col3(0.12f,0.40f,0.06f);drawStem(0,tipY+fr*1.2f,0,tipY+fr*1.5f,0.008f);
    drawHUD("Scene 13: Fruit Begins to Form","Petals fall away. The fertilised ovary swells into a young green fruit.");
}

void scene13(){
    float t=animTime;
    drawSky(0.30f,0.55f,0.80f,0.65f,0.80f,0.95f);
    drawGround(0.18f,0.42f,0.10f);
    col3(0.18f,0.50f,0.10f);drawStem(0,-0.50f,0,-0.50f+0.80f,0.025f);
    col3(0.20f,0.55f,0.14f);
    drawLeaf(0,-0.35f,-1.0f,0.2f,0.14f);drawLeaf(0,-0.35f,1.0f,0.2f,0.14f);
    drawLeaf(0,-0.15f,-0.8f,0.7f,0.13f);drawLeaf(0,-0.15f,0.8f,0.7f,0.13f);
    float tipY=-0.50f+0.80f;
    float rr=0.09f+t*0.03f;
    float fr=0.50f+t*0.50f,fg=0.20f+t*0.05f,fb=0.05f;
    col3(fr,fg,fb);fillEllipse(0,tipY,rr,rr*1.2f,40);
    col3(0.60f,0.20f,0.08f);
    for(int i=0;i<5;i++){float a=2*M_PI*i/5;
        fillEllipse(cosf(a)*rr*0.45f,tipY+sinf(a)*rr*0.55f,0.012f,0.018f,12);}
    col3(0.10f,0.38f,0.05f);drawStem(0,tipY+rr*1.2f,0,tipY+rr*1.5f,0.008f);
    drawSun(0.72f,0.78f,0.09f,animTime*0.3f);
    drawHUD("Scene 14: Fruit Ripens with Seeds","The fruit turns red and sweet, sheltering seeds ready to travel the world.");
}

void scene14(){
    float t=animTime;
    drawSky(0.35f,0.58f,0.82f,0.72f,0.84f,0.98f);
    drawGround(0.18f,0.42f,0.10f);
    col3(0.18f,0.50f,0.10f);drawStem(0,-0.50f,0,-0.50f+0.80f,0.025f);
    col3(0.20f,0.55f,0.14f);
    drawLeaf(0,-0.35f,-1.0f,0.2f,0.14f);drawLeaf(0,-0.35f,1.0f,0.2f,0.14f);
    drawLeaf(0,-0.15f,-0.8f,0.7f,0.13f);drawLeaf(0,-0.15f,0.8f,0.7f,0.13f);
    for(int i=0;i<6;i++){
        float ox=(float)(i-3)*0.25f;
        float sx=ox+t*(float)(i-2)*0.30f;
        float sy=-0.50f+0.80f+t*0.55f+sinf(t*4+i)*0.08f;
        col3(0.65f,0.45f,0.18f);fillEllipse(sx,sy,0.018f,0.012f,12);
        col3(0.85f,0.82f,0.75f);drawStem(sx,sy+0.012f,sx,sy+0.055f,0.002f);
        glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        col4(0.90f,0.88f,0.78f,0.85f);fillEllipse(sx,sy+0.055f,0.038f,0.018f,20);
        glDisable(GL_BLEND);
    }
    if(t>0.6f){float f=(t-0.6f)/0.4f;(void)f;
        col3(0.65f,0.45f,0.18f);fillEllipse(-0.75f,-0.52f,0.018f,0.012f,12);}
    drawSun(0.72f,0.78f,0.09f,animTime*0.3f);
    drawCloud(-0.55f,0.78f,0.14f);
    drawHUD("Scene 15: Seeds Disperse - Life Cycle Restarts!",
            "Wind carries seeds far away. Each may grow a new plant. The cycle begins again.");
}
/* ───────────── NEW SCENES ───────────── */

void scene15(){  // Scene 16
    float t = animTime;
    drawSky(0.6f,0.8f,1.0f,0.9f,0.95f,1.0f);
    drawGround(0.35f,0.55f,0.20f);

    // Falling seed
    float sy = 0.8f - t * 1.3f;
    col3(0.65f,0.45f,0.18f);
    fillEllipse(0, sy, 0.02f, 0.012f, 12);

    drawCloud(-0.5f,0.8f,0.12f);
    drawCloud(0.5f,0.85f,0.10f);

    drawHUD("Scene 16: Seed Travels",
            "A dispersed seed drifts through air and prepares to land.");
}

void scene16(){  // Scene 17
    float t = animTime;
    drawSky(0.55f,0.75f,0.95f,0.85f,0.92f,1.0f);
    drawGround(0.30f,0.50f,0.18f);

    // Seed settling
    col3(0.65f,0.45f,0.18f);
    fillEllipse(0,-0.52f,0.03f,0.02f,20);

    // slight water effect
    for(int i=0;i<5;i++){
        col3(0.4f,0.6f,0.9f);
        fillCircle(-0.1f+i*0.05f,-0.45f+t*0.02f,0.01f,10);
    }

    drawHUD("Scene 17: Seed Settles",
            "The seed rests in fertile soil, absorbing moisture again.");
}

void scene17(){  // Scene 18
    float t = animTime;
    drawSky(0.50f,0.72f,0.92f,0.80f,0.90f,1.0f);
    drawGround(0.28f,0.48f,0.16f);

    // Multiple sprouts
    for(int i=-2;i<=2;i++){
        float x = i * 0.2f;
        float h = t * 0.2f;

        col3(0.3f,0.6f,0.2f);
        drawStem(x,-0.50f,x,-0.50f+h,0.01f);

        drawLeaf(x,-0.50f+h,0.5f,1.0f,0.05f);
    }

    drawSun(0.7f,0.8f,0.08f,animTime);

    drawHUD("Scene 18: New Life Begins",
            "Many seeds sprout, creating a thriving plant community.");
}

void scene18(){  // Scene 19
    float t = animTime;
    drawSky(0.45f,0.70f,0.90f,0.78f,0.88f,1.0f);
    drawGround(0.30f,0.55f,0.20f);

    // Full garden
    for(int i=-3;i<=3;i++){
        float x = i * 0.25f;

        col3(0.2f,0.55f,0.15f);
        drawStem(x,-0.50f,x,-0.10f,0.02f);

        for(int j=0;j<6;j++){
            float a = 2*M_PI*j/6;
            drawPetal(x,-0.10f,a,0.08f,0.03f,0.9f,0.3f+0.1f*j,0.5f);
        }

        col3(1.0f,0.9f,0.2f);
        fillCircle(x,-0.10f,0.02f,20);
    }

    drawHUD("Scene 19: Garden Flourishes",
            "Plants grow together, forming a vibrant ecosystem.");
}

void scene19(){  // Scene 20
    float t = animTime;

    // Fade effect
    col3(0,0,0);
    fillRect(-1,-1,2,2);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

    col4(1,1,1,t);
    drawText(-0.4f,0.1f,"The Cycle of Life Continues...",1,1,1);

    col4(0.8f,0.9f,1.0f,t);
    drawText(-0.3f,-0.1f,"Press R to Restart",1,1,1);

    glDisable(GL_BLEND);
}
typedef void(*SceneFn)(void);
SceneFn scenes[20]={
    scene0,scene1,scene2,scene3,scene4,
    scene5,scene6,scene7,scene8,scene9,
    scene10,scene11,scene12,scene13,scene14,
    scene15,scene16,scene17,scene18,scene19
};

void display(){
    glClear(GL_COLOR_BUFFER_BIT);
    scenes[currentScene]();
    glutSwapBuffers();
}
void timer(int v){(void)v;
    animTime+=0.005f;if(animTime>1.0f)animTime=1.0f;
    glutPostRedisplay();glutTimerFunc(16,timer,0);
}
void keyboard(unsigned char key,int x,int y){(void)x;(void)y;
    if(key==13){currentScene=(currentScene+1)%TOTAL_SCENES;animTime=0.0f;}
    if(key=='r'||key=='R'){currentScene=0;animTime=0.0f;}
    if(key==27)exit(0);
    glutPostRedisplay();
}
void reshape(int w,int h){
    if(h==0)h=1;
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);glLoadIdentity();
    float asp=(float)w/h;
    if(asp>=1)glOrtho(-asp,asp,-1,1,-1,1);
    else       glOrtho(-1,1,-1/asp,1/asp,-1,1);
    glMatrixMode(GL_MODELVIEW);glLoadIdentity();
}
int main(int argc,char**argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);
    glutInitWindowSize(900,600);
    glutCreateWindow("Plant Life Cycle  |  ENTER=next  R=restart  ESC=quit");
    glClearColor(0,0,0,1);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT,GL_NICEST);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16,timer,0);
    printf("ENTER=next scene | R=restart | ESC=quit\n");
    glutMainLoop();
    return 0;
}