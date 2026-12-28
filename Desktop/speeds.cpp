#include "pet.h"
#include <cassert>
#include <cstdio>
int main(){setbuf(stdout,nullptr);
 for(int length:{60,1000,3000}){
   for(int i=0;i<4;i++){
     int worst=0;
     for(bool white:{true,false})for(double scale:{.74,1.,1.75})for(int dt:{16,22,32,50}){
       Pet p;p.white=white;p.scale=scale;p.bounds={-1200,-600,7000,1800};
       p.pos=p.mouse={-500,200};p.follow.mode=i;
       for(int j=0;j<500/dt;j++)p.step(p.mouse,dt);
       V dest=p.mouse+V{length*scale,0};int ms=0;
       while(dest.x-p.pos.x>21*scale){
         double before=p.pos.x;p.step(dest,dt);ms+=dt;
         assert(p.pos.x>=before&&p.pos.x<dest.x&&ms<9000);
         assert(p.act!=4&&p.act!=5&&p.act!=16);
       }
       if(white&&scale==1&&dt==22)printf("%d units mode %d: %d ms\n",length,i,ms);
       worst=std::max(worst,ms);
       for(int j=0;j<1900/dt;j++)p.step(dest,dt);
       if(p.act!=4)printf("failed %d %d %d %g %g %d\n",i,length,dt,p.quiet,p.pos.x,p.act);assert(p.act==4);
     }
   }
 }
 for(int i=0;i<4;i++){
   Pet a;a.follow.mode=i;a.pos=a.mouse={600,500};
   for(int j=0;j<260;j++)a.step({600+360*cos(.09*j),500+250*sin(.09*j)},20);
   assert(a.act==6);
 }
 puts("PASS");
}

