#define _WIN32_WINNT 0x0A00
#define WINVER 0x0A00
#include <cwchar>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include "models.inc"
#include "stone.h"
using std::clamp;
using cat::PI;
constexpr int duration[]={4000,720,440,520,4000,3600,2400,1100,3000,1800,420,420,640,2200,2600,2400,2100,820,2100,1650,680,1050,450,3200,580};
const wchar_t* names[]={L"待机",L"走路",L"奔跑",L"双爪",L"坐下",L"睡觉",L"不满",L"喵呜",L"累趴了",L"开心",L"左爪",L"右爪",L"翻滚",L"晕倒",L"撒娇",L"推源石",L"趴下",L"睡醒",L"舔爪",L"追尾巴",L"蓄力",L"伸懒腰",L"甩头",L"思考",L"吓一跳"};
// Standard uses Native's bounded acceleration and dash equations in model units.
struct Follow {
 int mode=1;
 double velocity=720,dashLimit=0,dashSpeed=0;
 double turnRate()const{
   constexpr double rates[]={14,17,23,32};
   return rates[mode];
 }
 double travel(double x,double dt,bool jump,bool white){
   if(mode==0)return std::min(x,(x>45?(white?495:530):(white?132:139))*dt);
   if(mode==3)return x-std::min(34.,x*exp(-dt/.017));
   if(mode==2)dt*=1.48;
   if(jump){
     dashSpeed=clamp(velocity,220.,900.);
     dashLimit=clamp(x/.32,650.,2600.);
   }
   int n=int(ceil(dt/.006));
   double h=dt/n,remaining=x;
   for(int i=0;i<n;i++){
     double step;
     if(dashLimit>0){
       dashLimit=std::min(2600.,std::max(dashLimit,remaining/.35));
       dashSpeed=std::min({dashSpeed+std::max(dashLimit/.09,3600.)*h,dashLimit,remaining/.065+60.});
       step=dashSpeed*h;
       if(remaining-step<5)dashLimit=0;
     }else{
       double t=clamp((remaining-35)/345.,0.,1.);
       double target=720+1680*t*t*(3-2*t);
       velocity=std::min(target,velocity+6800*h);
       step=std::min(remaining*(1-exp(-h/.028)),velocity*h);
     }
     remaining=std::max(0.,remaining-step);
   }
   return x-remaining;
 }
};
struct Pet {
 Follow follow;
 double pounceAt=-5000;
 bool white=true,down=false,drag=false;
 int act=0,turns=0,sign=0,idles=0;
 double now=0,start=0,end=0,quiet=0,fast=0,running=0,strokes=0,lastPet=-5000;
 double lastMove=-500,lastTurn=-500,shakeX=0,speed=0,dragAt=0,downAt=0,lastJump=-3000;
 double clicks[5]={-5000,-5000,-5000,-5000,-5000};
 V pos,mouse,origin;
 double scale=1,angle=0;
 Stone stone;
 RECT bounds={0,0,1920,1080};
 bool mood()const{return act==6||act==8||act==9;}
 void set(int a){if(act!=a){act=a;start=now;}}
 void play(int a){
   act=a;start=now;end=now+duration[a];quiet=fast=running=strokes=0;
   if(mood()){down=drag=false;stone={};for(auto &t:clicks)t=-5000;}
 }
 void button(unsigned flags,V pt){
   if(mood())return;
   quiet=fast=turns=strokes=0;
   if(flags&RI_MOUSE_LEFT_BUTTON_DOWN){down=true;origin=pt;downAt=now;play(10);}
   if(flags&RI_MOUSE_RIGHT_BUTTON_DOWN)play(11);
   if(flags&RI_MOUSE_MIDDLE_BUTTON_DOWN)play(3);
   if(flags&(RI_MOUSE_WHEEL|RI_MOUSE_HWHEEL)){
     if(act!=12)play(12);else end=now+duration[12];
   }
   if((flags&RI_MOUSE_LEFT_BUTTON_UP)&&down){
     if(drag){stone.drop=now;if(now-lastMove>120)stone.velocity={};}
     else if(now-downAt<650){
       for(int i=0;i<4;i++)clicks[i]=clicks[i+1];
       clicks[4]=now;if(now-clicks[0]<=2000)play(6);
     }
     drag=down=false;
   }
 }
 V limit(V p,double x,double top,double bottom){
   return {clamp(p.x,bounds.left+x,bounds.right-x),clamp(p.y,bounds.top+top,bounds.bottom-bottom)};
 }
 void steer(double a,double dt){double turn=follow.turnRate()*dt*.001;angle+=clamp(remainder(a-angle,2*PI),-turn,turn);}
 void step(V m,double dt,bool wait=false){
   now+=dt;
   auto delta=m-mouse;double len=hypot(delta.x,delta.y),gap=now-lastMove;
   mouse=m;
   double r=18.54*scale;
   speed=speed*exp(-dt/110)+len*9.09;
   if(len){
     lastMove=now;quiet=0;
     if(down&&!drag&&hypot(m.x-origin.x,m.y-origin.y)>6){
       drag=true;dragAt=now;end=0;stone={};stone.active=true;
       for(auto &t:clicks)t=-5000;
     }
     if(!down){
       double head=hypot(m.x-pos.x,m.y-pos.y+(act==8?22:44)*scale);
       if(head<35*scale&&len<45&&speed<500&&gap<340){
         strokes+=len;
         if(mood()&&act!=9&&now-start>160&&strokes>3)play(9);
         else if(!mood()&&strokes>30*scale&&now-lastPet>1700){
           play(now-lastPet<4500?14:9);lastPet=now;
         }
       }else strokes=0;
       if(!mood()&&!end&&head<15*scale&&speed>500&&act==0&&now-lastJump>2800){
         lastJump=now;play(24);
       }
       if(fabs(m.x-shakeX)>65&&fabs(delta.x)>fabs(delta.y)){
         int dir=m.x>shakeX?1:-1;
         if(dir!=sign){turns=now-lastTurn<190?turns+1:1;lastTurn=now;sign=dir;}
         shakeX=m.x;
         if(turns>=6&&!end){play(13);turns=0;}
       }
       if(!end&&(act==5||act==16))play(17);
       if(act==18||act==19||act==21||act==22)end=0;
     }
   }
   if(stone.active&&stone.drop>=0){
     double margin=r*1.52;
     V d=stone.velocity*(dt*.001),next=stone.pos+d;
     stone.pos=limit(next,margin,margin,margin);stone.roll(d,r);
     if(next.x!=stone.pos.x)stone.velocity.x*=-.58;
     if(next.y!=stone.pos.y)stone.velocity.y*=-.58;
     stone.velocity=stone.velocity*exp(-dt*.004);
     if(now-stone.drop>=1250)stone.active=false;
   }
   if(drag){
     if(now-dragAt>=8000){play(8);return;}
     stone.pos=limit(m,r*1.52,r*1.52,r*1.52);
     stone.velocity=stone.velocity*.55+delta*(450/std::max(8.,dt));
     if(len){stone.heading=atan2(delta.x,delta.y/.65);stone.roll(delta,r);}
     steer(stone.heading,dt);
     V goal=stone.pos+V{-50*sin(angle),14-21*cos(angle)}*scale;
     pos=pos+(goal-pos)*(1-exp(-dt*.03));set(15);return;
   }
   V d=limit(m,70*scale,102*scale,34*scale)-pos;
   double dist=hypot(d.x,d.y)/scale,facing=atan2(d.x,d.y/.55);
   if(end&&now>=end){
     end=0;quiet=(act==18||act==19)?2300:0;
     if(act==17&&gap>350&&dist<=21)play(21);
     else set(0);
   }
   if(end&&act==17&&dist>65&&follow.mode>0&&now-start>=180){
     end=0;set(0);
   }
   if(end){
     if(act==10||act==11||act==3||act==20)steer(facing,dt);
     else steer(0,dt);
     return;
   }
   if(wait&&!down){set(23);steer(0,dt);return;}
   if(dist>21)quiet=0;else if(!down)quiet+=dt;
   if(!down&&gap<200&&speed>220&&(dist>21||len>4*scale))fast+=dt;
   else if(dist<=21||gap>320||speed<100)fast=0;
   if(fast>=5000){play(6);return;}
   if(strokes&&now-lastMove<330&&!down){set(0);steer(0,dt);return;}
   if(quiet>=1100){
     steer(0,dt);
     if(quiet>=(idles?22300:12000)){play(idles++%2?19:18);return;}
     set(quiet>=4400?5:quiet>=2300?16:4);return;
   }
   if(dist>21)steer(facing,dt);else if(quiet>350)steer(0,dt);
   int a=dist>65?2:dist>21?1:0;
   // Keep the long wind-up in leisurely mode. Faster modes launch immediately.
   if(follow.mode==0&&a==2&&act==0&&dist>340&&fast<100&&now-start>350&&now-pounceAt>4500){
     pounceAt=now;play(20);return;
   }
   if(a==2)running+=dt;
   if(!a&&running>=750&&quiet>90){play(22);return;}
   if(!a&&quiet>350)running=0;
   if(a){
     bool jump=len>150*scale&&dist>380&&gap>70;
     double step=follow.travel(dist-20,dt*.001,jump,white);
     pos=pos+d*(step/dist);
   }else{
     follow.velocity=720;follow.dashLimit=0;
   }
   set(a);
 }
 void draw(cat::Canvas2D& c,int n){
   double t=(now-start)/duration[act];
   if(act==16&&!end)t=.26+.74*clamp((quiet-2300)/2100,0.,1.);
   else if(end&&act!=12)t=std::min(1.,t);
   else t-=floor(t);
   (white?drawKaltsit:drawM3)(c,act,t,angle,scale,n*.5,n*.63);
 }
};



