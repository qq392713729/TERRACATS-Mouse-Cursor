#include "pet.h"
#include <gdiplus.h>
#include <cassert>
#include <cstdio>
int main(){
 for(bool white:{true,false}){
  Pet p;p.white=white;p.pos=p.mouse={500,400};
  auto tick=[&](int n){while(n--)p.step(p.mouse,20);};
  auto click=[&](){p.button(1,p.mouse);p.button(2,p.mouse);};
  for(int i=0;i<4;i++){click();tick(6);assert(!p.mood());}
  click();assert(p.act==6);tick(10);
  p.step({500,356},20);tick(12);p.step({506,356},20);assert(p.act==9);tick(95);
  p.button(RI_MOUSE_WHEEL,p.mouse);assert(p.act==12);tick(35);
  p.button(1,p.mouse);p.step({540,370},20);assert(p.act==15&&p.stone.active);
  p.button(2,p.mouse);tick(65);assert(!p.stone.active);
  p.button(1,p.mouse);p.step({570,370},20);tick(400);assert(p.act==8);
  tick(390);assert(p.act==5);p.step({610,370},20);assert(p.act==17);
  Pet a;a.pos=a.mouse={600,500};
  for(int i=0;i<260;i++)a.step({600+360*cos(.09*i),500+250*sin(.09*i)},20);
  assert(a.act==6);
 }
 puts("mood, pet, wheel, drag, inertia, tired, sleep, wake and pursuit PASS");
 ULONG_PTR token;Gdiplus::GdiplusStartupInput init;Gdiplus::GdiplusStartup(&token,&init,nullptr);
 CLSID png{0x557cf406,0x1a04,0x11d3,{0x9a,0x73,0,0,0xf8,0x1e,0xf3,0x2e}};
 int n=228;std::vector<unsigned> pixels(8*n*n,0xffbbcdc6);
 cat::Canvas2D c;c.resize(n,n);
 int actions[]={0,2,9,15};Pet p;
 for(int i=0;i<8;i++){
   std::fill_n(c.pixels(),n*n,0u);p.white=i<4;p.angle=i%4==1?PI/4:0;
   p.play(actions[i%4]);p.now+=duration[p.act]*.36;p.draw(c,n);
   if(i%4==3){
     cat::Canvas2D g;g.resize(66,66);Stone s;s.roll({10,1},18.54);s.draw(g,18.54,33);
     for(int j=0;j<66*66;j++)if(g.pixels()[j]>>31)c.pixels()[(j/66+124)*n+81+j%66]=g.pixels()[j];
   }
   for(int j=0;j<n*n;j++){
     unsigned u=c.pixels()[j],a=255-(u>>24);
     pixels[(i/4*n+j/n)*4*n+i%4*n+j%n]=0xff000000|((u&0xffffff)+((187*a/255)<<16)+((205*a/255)<<8)+198*a/255);
   }
 }
 Gdiplus::Bitmap b(n*4,n*2,n*16,PixelFormat32bppPARGB,(BYTE*)pixels.data());
 return b.Save(L"desktop.png",&png,nullptr);
}

