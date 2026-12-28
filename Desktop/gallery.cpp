#include "pet.h"
#include <gdiplus.h>
using namespace Gdiplus;

// Build after prepare.py. Each column pairs the same clip at the same phase.
struct Shot { int id; double phase, yaw; };
const Shot shots[] = {
 {0,.18,0},{1,.22,.57},{2,.48,.89},{20,.59,.67},{15,.38,.72},
 {10,.36,0},{11,.36,0},{3,.46,0},{12,.72,.38},{13,.73,0},
 {6,.43,0},{9,.35,0},{14,.79,0},{7,.41,0},{24,.48,-.37},
 {23,.52,0},{22,.28,0},{18,.53,0},{19,.71,0},{8,.53,0},
 {4,.35,-.45},{16,.65,.5},{5,.52,-.92},{17,.81,0},{21,.36,.34}
};
void sprite(Graphics& g,cat::Canvas2D& cv,int n,int x,int y,int w,int h){
 int l=n,r=0,t=n,b=0;
 for(int j=0;j<n;j++)for(int i=0;i<n;i++)if((cv.pixels()[j*n+i]>>24)>8){
  l=std::min(l,i);r=std::max(r,i);t=std::min(t,j);b=std::max(b,j);
 }
 if(r<=l||b<=t)return;
 double s=std::min({.56,double(w)/(r-l+1),double(h)/(b-t+1)});
 int a=int((r-l+1)*s),d=int((b-t+1)*s);
 Bitmap image(n,n,n*4,PixelFormat32bppPARGB,(BYTE*)cv.pixels());
 g.DrawImage(&image,Rect(x-a/2,y-d/2,a,d),l,t,r-l+1,b-t+1,UnitPixel);
}
int main(){
 ULONG_PTR token; GdiplusStartupInput init;
 if(GdiplusStartup(&token,&init,nullptr))return 1;
 Bitmap page(2400,1860,PixelFormat32bppPARGB);
 Graphics g(&page);
 g.Clear(Color(0xff101315));
 g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
 g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
 constexpr unsigned lime=0xffceff38,white=0xfff7f8f4;
 auto print=[&](const wchar_t* s,int x,int y,int size,unsigned color,bool cn=false,int align=0){
  Font font(cn?L"Microsoft YaHei":L"Impact",size,cn?FontStyleBold:FontStyleRegular,UnitPixel);
  SolidBrush ink(color); StringFormat f;
  f.SetAlignment(StringAlignment(align));f.SetLineAlignment(StringAlignmentCenter);
  g.DrawString(s,-1,&font,PointF(x,y),&f,&ink);
 };
 print(L"TERRA",36,99,120,white);
 print(L"CATS",351,99,120,lime);
 print(L"动作图鉴",653,106,64,white,true);
 print(L"KAL’TSIT",1920,102,56,white,false,2);
 print(L"×",1986,102,44,lime,true,1);
 print(L"MON3TR",2356,102,56,white,false,2);
 constexpr int n=800;
 cat::Canvas2D c;c.resize(n,n);
 for(int i=0;i<25;i++){
  auto [id,phase,yaw]=shots[i];
  int x=48+i%5*464,y=198+i/5*326;
  SolidBrush bg(Color(id==6||id==9||id==15?0xff343d32:0xff282e31));
  g.FillRectangle(&bg,x,y,448,310);
  for(int k=0;k<2;k++){
   Pet p;p.white=k==0;p.scale=3.6;p.angle=yaw;p.play(id);p.now=duration[id]*phase;
   p.draw(c,n);
   int cx=x+115+218*k;
   sprite(g,c,n,cx-(id==15?15:0),y+127,206,218);
   if(id==15){
    cat::Canvas2D gem;gem.resize(240,240);
    Stone stone;stone.roll({10,1},42);stone.draw(gem,65,120);
    sprite(g,gem,240,cx+60,y+195,59,78);
   }
  }
  wchar_t num[4];swprintf(num,4,L"%02d",i+1);
  print(num,x+18,y+272,29,lime);
  print(id==6?L"不满 / 委屈":names[id],x+224,y+270,36,white,true,1);
 }
 CLSID png{0x557cf406,0x1a04,0x11d3,{0x9a,0x73,0,0,0xf8,0x1e,0xf3,0x2e}};
 return page.Save(L"actions.png",&png,nullptr);
}

