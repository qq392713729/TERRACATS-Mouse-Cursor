#include "cat_rig.h"
#include "cat_clips.h"

#include <windows.h>
#include <gdiplus.h>
#include <cstdio>
using namespace cat;
static CatRig rig;
int main(int argc,char** argv){
 Gdiplus::GdiplusStartupInput init; ULONG_PTR token;
 if(Gdiplus::GdiplusStartup(&token,&init,nullptr))return 1;
 CLSID png{0x557cf406,0x1a04,0x11d3,{0x9a,0x73,0,0,0xf8,0x1e,0xf3,0x2e}};
 Canvas2D cv; constexpr int w=400,h=368;
 cv.resize(w,h); CatRig::DrawOpts o;o.scale=2.32;o.x=200;o.y=264;
 int ids[]={0,1,2,10,3,6,0,14,0,0,8,9,15,11,12,13,5,7,19,20,16,17,18,4,0};
 for(int k=0;k<25;k++){
  const int dirs=k<3?16:(k<8||k==10||k==11||k==15||k==20?8:1);
  for(int d=0;d<dirs;d++){
   if(argc>1 && (d>=8 || (k!=0&&d!=0)))continue;
   if(argc>2 && k<atoi(argv[2]))continue;
   o.fx=k!=7;rig.annoyed=k==6||k==8;
   auto id=ClipId(ids[k]); auto& clips=CatClips::instance();
   o.scale=k<10?2.32:(k==13||k==14||k==19?1.65:1.98);
   int N=k==1||k==2||k==3||k==10||k==11||k==20||k==24?16:
         k==13||k==14||k==19?64:32;
   std::vector<uint32_t> sheet(w*h*N);
   for(int i=0;i<N;i++){
     double t=double(i)/(clips.meta(id).loop?N:N-1),yaw=d>=8?(d-7.5)*PI/4:d*PI/4;
     auto pose=k==15?clips.evalStretchAt(t,17):clips.eval(id,t,yaw);
     pose.root.yaw+=yaw;
     if(k==10||k==11||k==15||k==20||k==21||k==22||k==17){
       pose.tail.lift*=.46; pose.tail.side+=.88; pose.tail.curlUp*=.63;
     }
     if(k==15){
       auto walk=clips.eval(ClipId::Walk,t*3-floor(t*3));
       pose.legBL=walk.legBL;pose.legBR=walk.legBR;
       pose.legBL.z-=4;pose.legBR.z-=4;
     }
     if(k==24){
       double hop=sin(PI*t);
       pose.root.y+=hop*12;pose.eyes.open=1+.28*hop;
       pose.earL.splay+=hop*.45;pose.earR.splay+=hop*.45;
       pose.tail.side+=1;pose.tail.lift*=.5;
     }
     if(k==1||k==2){pose.tail.side+=.75;pose.tail.lift*=.67;}
     if(k==0||k==6||k==7||k==3){pose.tail.lift*=.46;pose.tail.side+=.89;pose.tail.curlUp*=.65;} if(k==5)pose.fx.phase=t;
     if(k==6){pose.head.roll-=.13;pose.earL.splay+=.32;pose.earR.splay+=.32;pose.eyes.open=1;}
     if(k==8){
       // Settle onto the front paws, then keep looking up.
       double a=std::min(1.,t*5); a=a*a*(3-2*a);
       pose.chest.y=pose.chest.y*(1-a)+(10+sin(t*TAU*3))*a;
       pose.pelvis.y+=a*(10-pose.pelvis.y);
       pose.head.y+=a*(29+sin(t*TAU*3)-pose.head.y);
       pose.head.pitch-=a*.13; pose.head.z+=3*a;
       pose.legFL.x+=6*a;pose.legFR.x-=6*a;
       pose.legFL.z+=21*a;pose.legFR.z+=21*a;
       pose.tail.side+=a*1.45;pose.tail.lift*=1-.88*a;
       pose.earL.splay+=.36*a;pose.earR.splay+=.36*a;
       pose.eyes.open=1;
     }
     if(k==9){
       double bounce=sin(2*PI*t);
       pose.eyes.happy=1;pose.head.roll=.12*bounce;
       pose.root.y+=1.7*bounce*bounce;pose.tail.side+=1+.5*bounce;
       pose.tail.lift*=.38;pose.tail.curlUp*=.55;
       pose.fx.hearts=1;pose.fx.phase=t;
     }
     cv.clear();rig.draw(cv,pose,o);
     for(int y=0;y<h;y++)memcpy(sheet.data()+((i/4*h+y)*4*w+i%4*w),cv.pixels()+y*w,w*4);
   }
   Gdiplus::Bitmap img(w*4,h*N/4,w*16,PixelFormat32bppPARGB,(BYTE*)sheet.data());
   wchar_t name[80];swprintf(name,80,L"frames/%d-%d.png",k,d);
   if(img.Save(name,&png,nullptr)!=Gdiplus::Ok)return 2;
 }
 }
 Gdiplus::GdiplusShutdown(token);
}




