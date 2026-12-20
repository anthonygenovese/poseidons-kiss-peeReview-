#include <bits/stdc++.h>
using namespace std;
float D=6; // cell size in mm, overridden by argv[1]
const int W=84,H=90,N=W*H;
const float dt=.0015;
struct P{float x,y,u,v; };
struct Face{float w,s,old; };
Face U[N],V[N];
int type[N];float mass[N];
float L[7],R[7],Z[]={0,40,100,150,210,260,300};
float interp(float *a,float y){for(int i=1;i<7;i++)if(y<Z[i])return a[i-1]+(a[i]-a[i-1])*max(0.f,(y-Z[i-1])/(Z[i]-Z[i-1]));return 216;}
float leftx[H],rightx[H];
inline void splat(Face*F,float x,float y,float&val,bool put){
 int i=x,j=y;float a=x-i,b=y-j;F+=j*W+i;
 float w[]={(1-a)*(1-b),a*(1-b),(1-a)*b,a*b};int idx[]={0,1,W,W+1};
 float sum=0,div=0;
 for(int k=0;k<4;k++){
  Face &f=F[idx[k]];
  if(put){f.w+=w[k];f.s+=val*w[k];}
  else if(f.w>0){sum+=w[k]*(f.s+.91f*(val-f.old));div+=w[k];}
 }
 if(!put&&div>0)val=sum/div;
}
int main(int argc,char**argv){
 if(argc>1){char*end;D=strtof(argv[1],&end);if(end==argv[1])D=6;}
 for(int i=0;i<7;i++){cin>>L[i];}for(auto&x:R)cin>>x;
 float x0,r;cin>>x0>>r;string file="-";if(argc>2)file=argv[2];bool save=file!="-";
ofstream out;if(save)out.open(file,ios::binary);
 vector<P> p;
 for(int j=0;j<H;j++){leftx[j]=-interp(L,(j-1.5)*D);rightx[j]=interp(R,(j-1.5)*D);}
 for(float y=1.5;y<100;y+=3)for(float x=-229.5;x<230;x+=3)if(x>=-interp(L,y)&&x<=interp(R,y))p.push_back({x,y,0,0});
 int n=p.size();if(save)out.write((char*)&n,4);
 float peak=0;int cnt=0;vector<int> wet;float prev=330+r;
 float bottom=r+3;
 for(float z=r+3;z<146;z+=.25){
  bool fits=true;
  for(float dy=-r;dy<r;dy+=.5){
    float half=sqrtf(r*r-dy*dy)+2;
    if(x0-half < -interp(L,z+dy) || x0+half>interp(R,z+dy)){fits=false;break;}}
  if(fits){bottom=z;break;}
 }
 for(int step=0;step<340;step++){
 float t=dt*step,by=330+r-4905*t*t;
 float tc=sqrtf((330+r-bottom-32)/4905),dur=64/(9810*tc);
 if(t>=tc) by=bottom+32*powf(max(0.f,1-(t-tc)/dur),2);
 float bv=(by-prev)/dt;prev=by;
 memcpy(U,0,0); // placeholder replaced below
