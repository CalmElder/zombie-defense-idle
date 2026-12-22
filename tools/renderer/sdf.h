// tiny sdf toolkit
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
typedef struct { float x, y, z; } v3;
typedef struct { float d; int m; } hit;
#define PI 3.14159265f
static inline v3 V(float x, float y, float z){ v3 r = {x,y,z}; return r; }
static inline v3 add(v3 a, v3 b){ return V(a.x+b.x,a.y+b.y,a.z+b.z); }
static inline v3 sub(v3 a, v3 b){ return V(a.x-b.x,a.y-b.y,a.z-b.z); }
static inline v3 mul(v3 a, float s){ return V(a.x*s,a.y*s,a.z*s); }
static inline float dot(v3 a, v3 b){ return a.x*b.x+a.y*b.y+a.z*b.z; }
static inline float len(v3 a){ return sqrtf(dot(a,a)); }
static inline v3 norm(v3 a){ return mul(a, 1.f/(len(a)+1e-9f)); }
static inline float mn(float a, float b){ return a<b?a:b; }
static inline float mx(float a, float b){ return a>b?a:b; }
static inline float cl(float v, float a, float b){ return v<a?a:v>b?b:v; }
static inline float mix(float a, float b, float t){ return a+(b-a)*t; }
static inline v3 mix3(v3 a, v3 b, float t){ return V(mix(a.x,b.x,t),mix(a.y,b.y,t),mix(a.z,b.z,t)); }
static inline float ss(float a, float b, float x){ x=cl((x-a)/(b-a),0,1); return x*x*(3-2*x); }
static inline float fract(float x){ return x-floorf(x); }
static inline v3 ry(v3 p, float a){ float c=cosf(a),s=sinf(a); return V(c*p.x+s*p.z,p.y,-s*p.x+c*p.z); }
static inline v3 rx(v3 p, float a){ float c=cosf(a),s=sinf(a); return V(p.x,c*p.y-s*p.z,s*p.y+c*p.z); }
static inline v3 rz(v3 p, float a){ float c=cosf(a),s=sinf(a); return V(c*p.x-s*p.y,s*p.x+c*p.y,p.z); }
// noise
static inline float h1(int x,int y,int z){ unsigned h=((unsigned)x*374761393u+(unsigned)y*668265263u+(unsigned)z*2147483647u)^0x5bd1e995u; h=(h^(h>>13))*1274126177u; h^=h>>16; return (h&0xffffff)/16777215.f; }
static inline float vn(v3 p){ int i=floorf(p.x),j=floorf(p.y),k=floorf(p.z); float fx=p.x-i,fy=p.y-j,fz=p.z-k; fx=fx*fx*(3-2*fx);fy=fy*fy*(3-2*fy);fz=fz*fz*(3-2*fz);
  float a=mix(mix(h1(i,j,k),h1(i+1,j,k),fx),mix(h1(i,j+1,k),h1(i+1,j+1,k),fx),fy), b=mix(mix(h1(i,j,k+1),h1(i+1,j,k+1),fx),mix(h1(i,j+1,k+1),h1(i+1,j+1,k+1),fx),fy); return mix(a,b,fz); }
static inline float fbm(v3 p){ float s=0,a=.5f; for(int i=0;i<4;i++){ s+=a*vn(p); p=add(mul(p,2.03f),V(17.1f,3.7f,9.2f)); a*=.5f; } return s/.9375f; }
// primitives (centre at origin)
static inline float box(v3 p, float a, float b, float c){ v3 q=V(fabsf(p.x)-a,fabsf(p.y)-b,fabsf(p.z)-c); return len(V(mx(q.x,0),mx(q.y,0),mx(q.z,0)))+mn(mx(q.x,mx(q.y,q.z)),0); }
static inline float rbox(v3 p, float a, float b, float c, float r){ return box(p,a-r,b-r,c-r)-r; }
static inline float cyl(v3 p, float r, float h){ float dx=sqrtf(p.x*p.x+p.z*p.z)-r, dy=fabsf(p.y)-h; return mn(mx(dx,dy),0)+sqrtf(mx(dx,0)*mx(dx,0)+mx(dy,0)*mx(dy,0)); }
static inline float cylz(v3 p, float r, float h){ return cyl(V(p.x,p.z,p.y),r,h); }
static inline float cylx(v3 p, float r, float h){ return cyl(V(p.y,p.x,p.z),r,h); }
static inline float cap(v3 p, v3 a, v3 b, float r){ v3 pa=sub(p,a),ba=sub(b,a); float h=cl(dot(pa,ba)/dot(ba,ba),0,1); return len(sub(pa,mul(ba,h)))-r; }
static inline float cap2(v3 p, v3 a, v3 b, float r1, float r2){ v3 pa=sub(p,a),ba=sub(b,a); float h=cl(dot(pa,ba)/dot(ba,ba),0,1); return len(sub(pa,mul(ba,h)))-mix(r1,r2,h); }
static inline float ell(v3 p, float a, float b, float c){ float k0=len(V(p.x/a,p.y/b,p.z/c)), k1=len(V(p.x/(a*a),p.y/(b*b),p.z/(c*c))); return k0*(k0-1.f)/(k1+1e-6f); }
static inline float smin(float a,float b,float k){ float h=cl(.5f+.5f*(b-a)/k,0,1); return mix(b,a,h)-k*h*(1-h); }
// beam between two points with a square-ish section
static inline float beam(v3 p, v3 a, v3 b, float r){ return cap(p,a,b,r); }
static inline void U(hit *h, float d, int m){ if (d<h->d){ h->d=d; h->m=m; } }
// a pitched roof slab: ridge along x at height y1, eaves at z=+-w and height y0, half length l, thickness t
static inline float roof(v3 p, float l, float w, float y0, float y1, float t){ float s=sqrtf((y1-y0)*(y1-y0)+w*w); float ny=w/s, nz=(y1-y0)/s; float d=(p.y-y1)*ny+fabsf(p.z)*nz; // plane distance
  float along=(fabsf(p.z)*ny-(p.y-y1)*nz); return mx(mx(fabsf(d)-t, fabsf(p.x)-l), along-s); }
// solid prism under the roof
static inline float gable(v3 p, float l, float w, float y0, float y1){ float s=sqrtf((y1-y0)*(y1-y0)+w*w); float ny=w/s, nz=(y1-y0)/s; float d=(p.y-y1)*ny+fabsf(p.z)*nz; return mx(mx(d,fabsf(p.x)-l),y0-p.y); }
// row of sandbags along x: rows high, half length L, in depth z
static inline float bags(v3 p, float L, int rows, float bw, float bh, float bd){
  float best=1e9; int r=cl(floorf(p.y/bh),0,rows-1);
  for(int k=r-1;k<=r+1;k++){ if(k<0||k>=rows) continue; float off=(k&1)?.5f:0; float Lk=L-(k*.5f)*bw*.5f; float ix=roundf(p.x/bw-off)+off; float lim=floorf(Lk/bw-.5f)+off; ix=cl(ix,-lim-(off>0?1:0)*0,lim);
    for(int j=-1;j<=1;j++){ float cx=ix+j; if(fabsf(cx)*bw>Lk) continue; float jit=h1((int)(cx*2+100),k,7)-.5f; v3 q=V(p.x-cx*bw,p.y-(k+.5f)*bh,p.z-jit*bd*.35f); q=ry(q,jit*.25f); float d=rbox(q,bw*.52f,bh*.56f,bd,bh*.48f); best=mn(best,d*.85f); } }
  return best; }
