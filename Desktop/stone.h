struct V {
 double x=0,y=0,z=0;
 V operator+(V a)const{return {x+a.x,y+a.y,z+a.z};}
 V operator-(V a)const{return {x-a.x,y-a.y,z-a.z};}
 V operator*(double k)const{return {x*k,y*k,z*k};}
 double dot(V a)const{return x*a.x+y*a.y+z*a.z;}
 V cross(V a)const{return {y*a.z-z*a.y,z*a.x-x*a.z,x*a.y-y*a.x};}
 V unit()const{return *this*(1/sqrt(dot(*this)));}
};
struct Stone {
 V q,pos,velocity;
 double w=1,drop=-1,heading=0;
 bool active=false;
 void roll(V d,double r){
   double a=hypot(d.x,d.y)/(2.84*r);
   if(!a)return;
   auto v=V{-d.y,d.x,2.45*d.x+.62*d.y}.unit()*sin(a);
   auto u=q*cos(a)+v*w+v.cross(q);
   w=w*cos(a)-v.dot(q);
   double inv=1/sqrt(w*w+u.dot(u));w*=inv;q=u*inv;
 }
 void draw(cat::Canvas2D& c,double r,double center){
   using cat::RGBA;
   V v[]={{.025,-1.37,0},{.025,1.36,0},{.545,-.12,0},{.035,-.015,.526},{-.545,.105,0},{-.035,.005,-.526}},p[6];
   V light=V{-.68,-.62,1}.unit();
   double floor=0,span=0,peak=-10;
   for(int i=0;i<6;i++){
     auto t=q.cross(v[i])*2;
     v[i]=v[i]+t*w+q.cross(t);
     p[i]=v[i]*(8/(8-v[i].z));p[i].z=0;
     floor=std::max(floor,p[i].y);span=std::max(span,fabs(p[i].x));
   }
   struct Face{V a,b,d,n;double score;};
   Face faces[8];int count=0;
   for(int i=0;i<8;i++){
     int a=i%2,b=2+i/2,d=2+(i/2+1)%4;
     auto n=(v[b]-v[a]).cross(v[d]-v[a]).unit();
     if(n.dot(v[a])<0)n=n*(-1);
     if(n.dot(V{0,0,8}-v[a])<=0)continue;
     double area=fabs((p[b]-p[a]).cross(p[d]-p[a]).z);
     double score=.48*n.dot(light)+.52*sqrt(area)+.26*(p[a].y<0);
     faces[count++]={p[a],p[b],p[d],n,score};peak=std::max(score,peak);
   }
   c.clear();c.save();c.translate(center,center);c.scale(r,r);
   for(int i=1;i<=6;i++){
     c.beginPath();c.ellipse(.08,floor+.04,(span*.81+.24)*i/6.,.025*i,0,0,cat::TAU);
     c.setFillStyle(RGBA::fromHex(0x11241d,18));c.fill();
   }
   auto path=[&](V a,V b,V d){
     c.beginPath();c.moveTo(a.x,a.y);c.lineTo(b.x,b.y);c.lineTo(d.x,d.y);c.closePath();
   };
   auto tri=[&](V a,V b,V d,int rgb,int alpha=255){
     path(a,b,d);c.setFillStyle(RGBA::fromHex(rgb,alpha));c.fill();
   };
   c.setStrokeStyle(RGBA::fromHex(0xeaffef,182));c.setLineWidth(.098);
   for(int i=0;i<count;i++){auto f=faces[i];path(f.a,f.b,f.d);c.stroke();}
   for(int i=0;i<count;i++){
     auto [a,b,d,n,s]=faces[i];auto m=(b+d)*.5,e=b.x>d.x?b:d;
     auto mix=[](V a,V b,double k){return a+(b-a)*k;};
     double power=std::max(0.,1-(peak-s)*4.6);power*=power;
     tri(a,b,d,n.dot(light)>.48?0x263739:0x0b171c);
     tri(mix(a,e,.12),e,mix(a,m,.72),0x61bd95,70+165*std::max(0.,1-fabs(n.x-.72)*2.25));
     tri(mix(a,b,.16),mix(a,m,.68),mix(a,b,.79),0x92a997,42);
     if(power>0){
       tri(a,b,d,0x779e18,255*power);
       tri(mix(a,b,.3),mix(a,d,.3),m,0xb6e942,255*power);
       tri(mix(a,b,.61),b,d,0xddff73,245*power);
       tri(mix(a,d,.5),d,mix(b,d,.1),0xd7fc5d,210*power);
       c.save();path(a,b,d);c.clip();V g=mix(a,m,.78);
       for(int k=8;k>0;k--){c.beginPath();c.arc(g.x,g.y,.044*k,0,cat::TAU);
         c.setFillStyle(RGBA::fromHex(0xffffec,(135-12*k)*power));c.fill();}
       c.restore();
     }
     path(a,b,d);c.setLineWidth(.041);c.setStrokeStyle(RGBA::fromHex(0x080f10));c.stroke();
   }
   c.restore();
 }
};
