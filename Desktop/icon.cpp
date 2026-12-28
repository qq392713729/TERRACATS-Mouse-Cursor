#include "models.inc"
#include <cstdio>
int main(){
 using namespace cat;
 auto f=fopen("cats.ico","wb");
 auto word=[&](unsigned short n){fwrite(&n,2,1,f);};
 auto num=[&](unsigned n){fwrite(&n,4,1,f);};
 int sizes[]={16,20,24,32,48,64};
 word(0);word(1);word(6);
 unsigned off=6+16*6;
 for(int n:sizes){
   word((n%256)*257);word(0);word(1);word(32);
   int len=40+n*n*4+((n+31)/32)*4*n;
   num(len);num(off);off+=len;
 }
 for(int n:sizes){
   Canvas2D cv;cv.resize(n,n);
   drawKaltsit(cv,0,.12,0,n/79.,n*.50,n*1.13);
   num(40);num(n);num(2*n);word(1);word(32);
   for(int i=0;i<6;i++)num(0);
   for(int j=n*n-n;j>=0;j-=n)for(int i=0;i<n;i++){
     unsigned p=cv.pixels()[j+i],a=p>>24;
     if(a)for(int b=0;b<24;b+=8)p=(p&~(255u<<b))|((((p>>b)&255)*255/a)<<b);
     num(p);
   }
   for(int i=0;i<((n+31)/32)*n;i++)num(0);
 }
 fclose(f);
}

