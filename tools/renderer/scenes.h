#include "sdf.h"
enum { GROUND, PLANK, PLANKD, CORR, CORRG, CONC, BRICK, STONE, SNOW, BAG, WOOD, METAL, RUST, PAINT, LIT, GLASS, DARK, LEAF, PINE, THATCH, RUBBER, RED, DIRT, WATER, BONE, CANVAS, STRIPE, FIRE, BARK, STEEL, OLIVE, BLUE, GRASSM, CHAR, YELLOW, REED, MOSS, PAPER , ZSKIN, ZSHIRT, ZTROU, ZSHOE, ZHAIR, ZEYE, ZMAW, ZX1, ZX2, ZGLOW, ZICE, ZTOOTH, CAMO, FACE, SCARF, GLOVE, LEATHER, TREAD, LENS, PLATEM, TAIL, WIREM, BLADE, CERAM, SIGNM, COPPER };
static int VAR = 0; static float G_yaw = 0; static v3 PCOL;      // variant, yaw, PAINT colour
#define T(px,py,pz) V(p.x-(px),p.y-(py),p.z-(pz))
// ---------- helpers built on the toolkit
static float wallhole(v3 p, float d, float hx, float hy, float hz, float hw, float hh, float hd){ return mx(d, -box(T(hx,hy,hz), hw, hh, hd)); }
static float rock(v3 p, float r, float s){ float n=fbm(add(mul(p,1.6f/r),V(s*7.3f,s*3.1f,s))); return (len(V(p.x,p.y*1.35f,p.z))-r*(.72f+.55f*n))*.6f; }
static void crate(hit *h, v3 p, float s){ if(box(p,s+1,s+1,s+1)>4){ U(h,box(p,s,s,s),WOOD); return; }
  float d=rbox(p,s,s,s,.3f); float in=box(p,s-.9f,s-.9f,s-.9f); // frame
  float e=s*.72f; float px=mx(fabsf(p.y)-e,fabsf(p.z)-e), py=mx(fabsf(p.x)-e,fabsf(p.z)-e), pz=mx(fabsf(p.x)-e,fabsf(p.y)-e); float cut=mn(px,mn(py,pz));
  U(h,mx(d,-cut),PLANKD); U(h,in,PLANK); 
  float dg=fabsf((p.x+p.y)*.7071f)-1.0f; if(fabsf(p.z)>s-1.2f) U(h,mx(mx(dg,box(p,s-.2f,s-.2f,s-.25f)),-(fabsf(p.z)-(s-1.f))),PLANKD); }
static void barrel(hit *h, v3 p, float r, float hh, int m){ float d=cyl(p,r,hh)-.2f; float rib=mn(fabsf(p.y-hh*.35f),fabsf(p.y+hh*.35f)); d-=.45f*(1-ss(0,.9f,rib)); d-=.35f*(1-ss(0,.7f,fabsf(fabsf(p.y)-hh)));
  float top=cyl(T(0,hh+.2f,0),r-.8f,.6f); U(h,mx(d,-top),m); U(h,cyl(T(r*.45f,hh-.1f,0),.8f,.35f),STEEL); }
static float grassclump(v3 p, float r, float hgt, int n, int seed){ float b=1e9; if(len(V(p.x,mx(p.y-hgt*.5f,0),p.z))>r+hgt) return len(V(p.x,mx(p.y-hgt*.5f,0),p.z))-r-hgt*.6f;
  for(int i=0;i<n;i++){ float a=h1(i,seed,1)*6.28f, q=sqrtf(h1(i,seed,2))*r, l=hgt*(.6f+.5f*h1(i,seed,3)), t=(h1(i,seed,4)-.5f)*.9f; v3 A=V(cosf(a)*q,0,sinf(a)*q), B=add(A,V(t*l*.5f+cosf(a)*l*.25f,l,sinf(a)*l*.2f)); b=mn(b,cap2(p,A,B,.55f,.12f)); } return b; }
// ---------- scenes: p in building space, y up, z toward the viewer after yaw
static hit sc_house(v3 p){ hit h={1e9,0}; // jungle hut: plank walls, rusty corrugated roof, porch
  float L=25,Wd=15; 
  U(&h,rbox(T(0,1.2f,0),L+2,1.6f,Wd+2,.4f),CONC);
  float w=mx(box(T(0,12,0),L,10.5f,Wd),-box(T(0,12,0),L-1.6f,12,Wd-1.6f)); w=mn(w,mx(gable(p,L,Wd,21,33),-gable(T(0,-1.5f,0),L-1.6f,Wd-1.f,18,32)));
  w=wallhole(p,w,-11,13,Wd,5,4.2f,3); w=wallhole(p,w,9,9.5f,Wd,4.6f,7.8f,3); w=wallhole(p,w,L,14,2,3,4,4.5f); U(&h,w,PLANK);
  U(&h,mn(mx(box(T(-11,13,Wd+.2f),6,5.2f,.7f),-box(T(-11,13,Wd),4.8f,4,3)),box(T(-11,13,Wd-.3f),.45f,4.3f,.45f)),PLANKD);
  U(&h,mx(box(T(9,9.6f,Wd+.2f),5.7f,8.8f,.7f),-box(T(9,9,Wd),4.5f,7.9f,3)),PLANKD);
  if(VAR==0) U(&h,box(ry(T(4.6f,9.3f,Wd+.6f),1.0f),0+4.4f,7.6f,.5f),PLANKD); else U(&h,box(T(9,9.3f,Wd-.6f),4.4f,7.6f,.4f),PLANKD);
  U(&h,box(T(0,12,0),L-2,9.5f,Wd-2.2f),DARK);
  float cr=.5f*sinf(p.x*2.1f); U(&h,(roof(p,L+3.5f,Wd+5.5f,17.5f,34.5f,.9f)-cr*.5f)*.75f,CORR);
  U(&h,cap(p,V(-L-3.5f,35,0),V(L+3.5f,35,0),1.1f),RUST);
  if(VAR==0){ U(&h,box(T(-5,18.8f+0,Wd+8),10,.5f,4.4f),PLANKD); U(&h,mn(cap(p,V(-14,0,Wd+11),V(-14,18,Wd+11),.8f),cap(p,V(4,0,Wd+11),V(4,18,Wd+11),.8f)),WOOD); hit c={1e9,0}; crate(&c,T(-18,4,Wd+6),4); U(&h,c.d,c.m); }
  else { barrel(&h,T(-19,6,Wd+5),4,5.6f,OLIVE); barrel(&h,T(-11,5.4f,Wd+7),3.8f,5.2f,RUST); }
  U(&h,cyl(T(16,37,-5),1.7f,5),RUST); U(&h,cyl(T(16,42.6f,-5),2.7f,.6f),RUST);
  return h; }
static hit sc_post(v3 p){ hit h={1e9,0}; // desert guard post: mud-brick box, sandbag parapet, canvas awning, antenna
  float L=19,Wd=15; float w=rbox(T(0,9,0),L,10,Wd,1.6f); w-=.7f*fbm(mul(p,.35f)); w=wallhole(p,w,-6,9.5f,Wd,6.5f,2.2f,5); w=wallhole(p,w,10,7,Wd,3.8f,7.2f,5); w=wallhole(p,w,L,10,0,5,2.2f,5);
  w=mx(w,-box(T(0,21,0),L-2.5f,4,Wd-2.5f)); U(&h,w*.8f,CONC); U(&h,box(T(0,9,0),L-2.6f,8,Wd-2.6f),DARK);
  U(&h,bags(T(0,18.6f,Wd-1.5f),L-1,2,7,3,2.3f),BAG); U(&h,bags(ry(T(L-1.5f,18.6f,0),PI/2),Wd-2,2,7,3,2.3f),BAG); U(&h,bags(ry(T(-L+1.5f,18.6f,0),PI/2),Wd-2,2,7,3,2.3f),BAG);
  float sag=.035f*(p.x*p.x)*.25f+ .3f*sinf(p.x*.6f+p.z*.4f); v3 q=rx(T(-1,32.f-sag*.6f,0),.18f); U(&h,box(q,L-3,.4f,Wd+1)*.7f,CANVAS);
  for(int i=0;i<4;i++){ float sx=(i&1)?L-5:-L+3, sz=(i&2)?Wd-1:-Wd+1; U(&h,cap(p,V(sx,18,sz),V(sx,31.5f-(sz>0?-2.5f:2.5f)*-1.f,sz),.6f),WOOD); }
  U(&h,cap2(p,V(L-4,18,-Wd+3),V(L-3,52,-Wd+3),.55f,.2f),STEEL); U(&h,cap(p,V(L-7.5f,44,-Wd+3),V(L+.6f,45,-Wd+3),.25f),STEEL);
  U(&h,bags(T(-3,0,Wd+7),13,2,7,3,2.4f),BAG); barrel(&h,T(L+6,5,Wd-5),3.8f,5,RUST); return h; }
static hit sc_sandbags(v3 p){ hit h={1e9,0}; float bend=.0022f*p.x*p.x; v3 q=T(0,0,-3+bend*1.2f); q.z=p.z+bend-3; U(&h,bags(q,37,4,8.4f,3.5f,3.1f),BAG); if(VAR){ U(&h,cap(p,V(20,10,2),V(35,17,6),.6f),STEEL); }
  U(&h,rock(T(-39,0,3),2.4f,1),STONE); return h; }
static hit sc_crate(v3 p){ hit h={1e9,0}; crate(&h,ry(T(-3,7,-2),.25f),7); crate(&h,ry(T(9.5f,4.8f,5),-.35f),4.8f); v3 q=ry(T(-4,18.2f,-2),-.2f); U(&h,rbox(q,5.6f,3.4f,4.2f,.5f),OLIVE); U(&h,box(q,5.9f,.5f,4.4f),DARK); return h; }
static hit sc_cabin(v3 p){ hit h={1e9,0}; // log cabin under snow
  float L=24,Wd=14; float y=p.y; float lg=fabsf(fract(y/3.6f)-.5f)*3.6f; 
  float w=mx(box(T(0,10,0),L,10,Wd),-box(T(0,10,0),L-2,12,Wd-2)); w-=.8f*sqrtf(mx(0,1-(1.8f-lg)*(1.8f-lg)/3.24f))-.4f; w=mn(w,mx(gable(p,L-.6f,Wd,19,33),-gable(T(0,-2,0),L-2,Wd,16,32)));
  w=wallhole(p,w,-10,11,Wd,4.6f,4,4); w=wallhole(p,w,8,8.4f,Wd,4,7.6f,4); w=wallhole(p,w,L,11.5f,0,4,3.6f,4); U(&h,w*.8f,WOOD);
  U(&h,box(T(-10,11,Wd-1.6f),4.6f,4,.3f),VAR==0?LIT:GLASS); U(&h,box(T(L-1.6f,11.5f,0),.3f,3.6f,4),VAR==0?LIT:GLASS);
  U(&h,mn(box(T(-10,11,Wd),.4f,4,.8f),box(T(-10,11,Wd),4.6f,.4f,.8f)),PLANKD); U(&h,mx(box(T(-10,11,Wd+.4f),5.8f,5.2f,.8f),-box(T(-10,11,Wd),4.6f,4,4)),PLANKD);
  U(&h,box(T(8,8.4f,Wd-1),4,7.6f,.4f),PLANKD); U(&h,box(T(0,10,0),L-2.4f,9,Wd-2.4f),DARK);
  for(int i=0;i<6;i++) for(int s=-1;s<=1;s+=2){ U(&h,cylz(T(s*(L-.5f),2+i*3.6f,0),1.7f,Wd+2.6f),WOOD); }
  float sn=1.7f+1.5f*fbm(mul(p,.16f)); float rf=roof(p,L+3.5f,Wd+5,17.5f,34.5f,.8f); U(&h,rf,PLANKD); float rs=roof(T(0,1.7f,0),L+3.2f,Wd+4.6f,17.8f,34.6f,sn*.75f)-.7f; U(&h,rs*.8f,SNOW);
  U(&h,box(T(13,33,-6),3.2f,9,3.2f)-.3f,BRICK); U(&h,ell(T(13,42.4f,-6),4,1.7f,4),SNOW);
  U(&h,smin(ell(T(-14,0,Wd+4),14,3.2f,5),ell(T(18,0,Wd+2),10,2.4f,5),3)*.8f,SNOW);
  // wood pile
  for(int i=0;i<5;i++) for(int j=0;j<3-(i>3);j++) U(&h,cylz(T(-20+i*2.6f+(j&1)*1.2f,4.6f+j*2.2f,Wd+4.6f),1.2f,2.6f),BARK);
  return h; }
static hit sc_pine(v3 p){ hit h={1e9,0}; U(&h,cap2(p,V(0,0,0),V(0,12,0),2,1.4f),BARK); float a=atan2f(p.z,p.x), r=sqrtf(p.x*p.x+p.z*p.z);
  for(int i=0;i<4;i++){ float y0=6+i*7.6f, R=14.5f-i*3.2f, H=13-i*.8f; float k=(p.y-y0)/H; float rr=R*(1-k)*(.86f+.14f*sinf(a*(9-i)+i*1.7f)); float d=(r-rr)*.62f; d=mx(d,mx(y0-p.y+1.5f*sinf(a*(9-i)+i)*.6f,p.y-y0-H)); d-=.9f*fbm(mul(p,.7f))-.45f; U(&h,d*.7f,PINE); }
  U(&h,ell(T(0,0,1),12,1.8f,9)*.8f,SNOW); return h; }
static hit sc_fence(v3 p){ hit h={1e9,0}; for(int i=0;i<6;i++){ float x=-35+i*14, t=(h1(i,3,1)-.5f)*.35f; if(i==4&&VAR==0) { U(&h,cap(p,V(x,0,0),V(x+2,5,1),1.4f),WOOD); continue; } v3 A=V(x,0,0),B=V(x+t*8,13+h1(i,1,1)*2,t*4); U(&h,cap(p,A,B,1.4f),WOOD); U(&h,ell(sub(p,B),2.2f,1.4f,2.2f),SNOW); }
  U(&h,rbox(rz(T(-14,9.5f,1.3f),.05f),23,1.3f,.6f,.2f),PLANK); U(&h,rbox(rz(T(-13,4.8f,1.3f),-.04f),23,1.3f,.6f,.2f),PLANK); U(&h,rbox(rz(T(27,8.2f,1.4f),-.12f),9,1.3f,.6f,.2f),PLANK); U(&h,rbox(rz(T(15,3.f,2.6f),.5f),8,1.2f,.6f,.2f),PLANK);
  U(&h,rbox(rz(T(-14,11.2f,1.2f),.05f),22,.7f,1,.6f),SNOW); return h; }
static hit sc_container(v3 p){ hit h={1e9,0}; float L=30,Wd=12; float c=.7f*(fabsf(fract(p.x*.24f)-.5f)*4-1); c=cl(c,-.6f,.6f); float cz=cl(.7f*(fabsf(fract(p.z*.3f)-.5f)*4-1),-.6f,.6f);
  float d=box(T(0,13.4f,0),L-1.2f,11.6f,Wd-1.2f); float side=fabsf(p.z)>Wd-3?c:fabsf(p.x)>L-3?0:c*.6f; U(&h,(d-side*.7f)*.8f,PAINT);
  float fr=1e9; for(int i=0;i<4;i++){ float sx=(i&1)?L-1:-L+1, sz=(i&2)?Wd-1:-Wd+1; fr=mn(fr,box(T(sx,13.4f,sz),1.4f,12.6f,1.4f)); }
  for(int k=0;k<2;k++) for(int s=-1;s<=1;s+=2){ fr=mn(fr,box(T(0,k?25.4f:1.7f,s*(Wd-1)),L,1.3f,1.2f)); fr=mn(fr,box(T(s*(L-1),k?25.4f:1.7f,0),1.2f,1.3f,Wd)); } U(&h,fr,PAINT);
  // door end (+x)
  for(int i=0;i<4;i++) U(&h,cap(p,V(L+.6f,2.5f,-8+i*5.3f),V(L+.6f,24,-8+i*5.3f),.5f),STEEL); U(&h,box(T(L+.1f,13,0),.7f,10,.35f),DARK); U(&h,box(T(L+1,12,-3),.4f,.7f,3),STEEL); U(&h,box(T(L+1,12,5),.4f,.7f,3),STEEL);
  if(VAR==1){ hit q={1e9,0}; crate(&q,ry(T(-12,31.5f,1),.3f),5); U(&h,q.d,q.m); } if(VAR==2){ v3 q=T(8,26.8f,0); U(&h,rbox(q,12,1.6f,8,1.2f)-.6f*fbm(mul(p,.4f)),CANVAS); }
  return h; }
static hit sc_barrels(v3 p){ hit h={1e9,0}; barrel(&h,T(-6,6.2f,-4),4.6f,6,RED); barrel(&h,T(5,6.2f,-5),4.6f,6,BLUE); barrel(&h,T(-1,6.2f,5),4.6f,6,RUST); v3 q=T(11,4.8f,6); q=ry(q,.7f); q=V(q.y,q.x,q.z); barrel(&h,q,4.6f,6,OLIVE); return h; }
static hit sc_ruin(v3 p){ hit h={1e9,0}; // shelled brick house
  float L=26,Wd=17; float n=fbm(mul(p,.16f)); float prof= VAR==0? 27-10*ss(-6,16,p.x)+7*sinf(p.x*.24f+1) : 25-9*ss(6,-18,p.x)+6*sinf(p.x*.21f+2.4f); prof+=10*(n-.5f)+ (p.z<0?7:0)+4*floorf(fract(p.x*.13f)*2)*.6f;
  float w=mx(box(T(0,20,0),L,20,Wd),-box(T(0,20,0),L-2.6f,30,Wd-2.6f)); w=mx(w,(p.y-prof)*.7f);
  w=wallhole(p,w,-14,12,Wd,4,5,5); w=wallhole(p,w,-2,12,Wd,4,5,5); w=wallhole(p,w,13,8,Wd,4.6f,9,5); w=wallhole(p,w,-10,14,-Wd,4,5,5); w=wallhole(p,w,8,14,-Wd,4,5,5); w=wallhole(p,w,L,12,0,5,5,4.5f);
  w=mx(w,-(len(T(VAR?-24:25,17,Wd-1))-8.5f-2.5f*n)); U(&h,w*.75f,BRICK);
  U(&h,mn(box(T(-14,17.6f,Wd+.1f),5.4f,.9f,1.6f),mn(box(T(-14,6.4f,Wd+.4f),5,.8f,1.8f),box(T(13,17.6f,Wd),6,.9f,1.6f)))*.9f,CONC);
  U(&h,box(T(0,.6f,0),L-2,.9f,Wd-2),CHAR);
  // fallen rafters
  U(&h,mn(cap(p,V(-20,1,-8),V(4,25,-14),.9f),mn(cap(p,V(18,1,4),V(2,20,-13),.9f),cap(p,V(-6,1,10),V(-19,22,-8),.9f))),CHAR);
  U(&h,rbox(rx(rz(T(2,6,2),.25f),.5f),10,.4f,6,.2f)-.25f*sinf(p.x*2),RUST);
  for(int i=0;i<9;i++){ float x=-26+h1(i,VAR,1)*54, z=Wd+2+h1(i,VAR,2)*7, r=1.5f+h1(i,VAR,3)*2.4f; U(&h,rock(T(x,0,z),r,i),i%3?BRICK:CONC); }
  for(int i=0;i<5;i++){ float x=-16+h1(i,VAR,5)*32, z=-6+h1(i,VAR,6)*14; U(&h,rock(T(x,1,z),2.6f+2*h1(i,VAR,7),i+9),BRICK); }
  return h; }
static hit sc_rubble(v3 p){ hit h={1e9,0}; float hp=ell(p,24,7.5f,9); hp-=2.4f*fbm(mul(p,.3f))-1.1f; U(&h,hp*.55f,BRICK);
  for(int i=0;i<13;i++){ float a=h1(i,VAR,11)*6.28f,q=sqrtf(h1(i,VAR,12)); v3 c=V(cosf(a)*q*25,2.5f*(1-q)+1,sinf(a)*q*9); v3 r=ry(rx(sub(p,c),h1(i,2,3)*3),h1(i,3,4)*3); U(&h,rbox(r,1.6f+h1(i,4,4)*3.4f,1.1f+h1(i,5,5),1.4f+h1(i,6,6)*2,.3f),i%3==0?CONC:BRICK); }
  U(&h,mn(cap(p,V(-6,2,-2),V(3,17,-4),.5f),mn(cap(p,V(3,17,-4),V(7,15,-3),.5f),cap(p,V(8,2,1),V(13,13,0),.45f))),RUST); U(&h,cap(p,V(-20,3,3),V(-4,9,-3),1.1f),CHAR); return h; }
static hit sc_car(v3 p){ hit h={1e9,0}; // burnt-out saloon
  float b=rbox(T(0,6,0),24,3.6f,9.4f,2.4f); b=mx(b,-(sqrtf((p.x+14)*(p.x+14)+(p.y-3.2f)*(p.y-3.2f))-4.6f)*(fabsf(p.z)>6?1:-9)); b=mx(b,-(sqrtf((p.x-14)*(p.x-14)+(p.y-3.2f)*(p.y-3.2f))-4.6f)*(fabsf(p.z)>6?1:-9)); b-=.5f*fbm(mul(p,.3f))-.25f; 
  v3 c=T(2,11.8f,0); float k=1-cl((p.y-9)/7,0,1)*.3f; float cab=rbox(V(c.x/k,c.y,c.z/(k*.4f+.6f)),13,4.4f,8.2f,2)*.7f; float cabin=mx(cab,-box(T(2,12.2f,0),14*k-2.6f,2.7f,20)); cabin=mx(cabin,-box(T(2,12.2f,0),30,2.6f,6.4f)); cabin=mx(cabin,-box(T(2,10.5f,0),10,3.2f,6.6f));
  U(&h,mn(b,cabin)*.8f,PAINT); U(&h,box(T(2,9.3f,0),11,.8f,7),CHAR); for(int i=0;i<4;i++){ float sx=(i&1)?14:-14,sz=(i&2)?8:-8; if(i==2&&VAR==0) continue; U(&h,cylz(T(sx,3.3f,sz),3.7f,1.7f)-.2f,RUBBER); U(&h,cylz(T(sx,3.3f,sz*1.12f),1.8f,1.2f),RUST); }
  U(&h,box(T(-24.4f,5.4f,0),.8f,1.1f,9),STEEL); U(&h,box(T(24.4f,5.4f,0),.8f,1.1f,9),STEEL); U(&h,cylx(T(-24.2f,7.6f,6.4f),1.3f,.7f),GLASS); U(&h,cylx(T(-24.2f,7.6f,-6.4f),1.3f,.7f),GLASS);
  U(&h,rbox(rz(T(-15,10.4f,0),.42f),8,.35f,8.4f,.3f),PAINT); return h; }
static float stone1(v3 p, int k){ float d; if(k%3==0){ d=box(T(0,6,0),4.2f,6,1.4f); float t=sqrtf(p.x*p.x+(p.y-11)*(p.y-11))-4.2f; d=mn(d,mx(t,fabsf(p.z)-1.4f)); } else if(k%3==1){ d=mn(box(T(0,8,0),1.4f,8,1.3f),box(T(0,11,0),4.4f,1.5f,1.3f)); } else { d=box(T(0,5.5f,0),3.8f,5.5f,1.5f); d=mx(d,(p.y-9.5f+p.x*.5f+1.5f*fbm(p))*.8f); } return d-.3f-.35f*(fbm(mul(p,.8f))-.5f); }
static hit sc_tombs(v3 p){ hit h={1e9,0}; for(int i=0;i<5;i++){ float x=-30+i*15; float t=(h1(i,VAR,1)-.5f)*.3f; v3 q=rz(T(x,0,(h1(i,VAR,2)-.5f)*6),t); q=rx(q,(h1(i,VAR,3)-.5f)*.25f); U(&h,stone1(q,i+VAR)*.85f,STONE); U(&h,ell(T(x,0,(h1(i,VAR,2)-.5f)*6+5),5.4f,1.8f,5.4f)*.8f,DIRT); } return h; }
static hit sc_tomb1(v3 p){ hit h={1e9,0}; v3 q=rz(T(-4,0,-1),.07f); U(&h,stone1(mul(q,.8f),0)*1.05f,STONE); q=rz(T(9,0,3),-.12f); U(&h,stone1(q,1)*.85f,STONE); U(&h,ell(T(-3,0,7),7,2,5)*.8f,DIRT); return h; }
static hit sc_crypt(v3 p){ hit h={1e9,0}; float L=17,Wd=20; U(&h,rbox(T(0,1.4f,0),L+4,1.8f,Wd+4,.4f),STONE); U(&h,rbox(T(0,.7f,Wd+5),9,.9f,3.4f,.3f),STONE);
  float w=box(T(0,13,0),L,12,Wd); w=wallhole(p,w,0,10,Wd,5,9.5f,6); w=mx(w,-mx(sqrtf(p.x*p.x+(p.y-19)*(p.y-19))-5,Wd-6-p.z)); w=wallhole(p,w,L,16,0,3,4,3); U(&h,w,STONE);
  v3 q=ry(p,PI/2); U(&h,gable(q,Wd+2,L+3,24.5f,36),STONE); U(&h,mx(gable(q,Wd+3,L+4.5f,26,37.4f),-gable(q,Wd+9,L+3,24,36))*.9f,STONE);
  for(int s=-1;s<=1;s+=2) for(int k=0;k<2;k++) U(&h,cyl(T(s*(k?13:8.2f),13,Wd+1.8f),1.5f,11),STONE); U(&h,box(T(0,25,Wd+1.6f),L+2,1.6f,2.4f),STONE);
  U(&h,box(T(0,10,Wd-4),5,9.5f,.4f),DARK); for(int i=-2;i<=2;i++) U(&h,cap(p,V(i*2,1,Wd-2),V(i*2,22,Wd-2),.35f),RUST);
  U(&h,mn(box(T(0,43,Wd-1),.9f,5.5f,.9f),box(T(0,44.6f,Wd-1),3.2f,.9f,.9f)),STONE); return h; }
static float tree(v3 p, int lv, float l, float r, int seed){ float d=cap2(p,V(0,0,0),V(0,l,0),r,r*.66f); if(lv<=0) return d; int n=lv>2?3:2; if(len(T(0,l,0))>l*2.4f+2 && d>4) return mn(d,len(T(0,l*1.2f,0))-l*1.9f);
  for(int i=0;i<n;i++){ float a=i*6.28f/n+h1(seed,i,1)*1.6f, t=.45f+.5f*h1(seed,i,2), y=l*(.62f+.36f*h1(seed,i,3)); v3 q=T(0,y,0); q=ry(q,a); q=rz(q,t); d=mn(d,tree(q,lv-1,l*(.62f+.14f*h1(seed,i,4)),r*.6f,seed*7+i+1)); } return d; }
static hit sc_deadtree(v3 p){ hit h={1e9,0}; v3 q=p; q.x+=1.4f*sinf(p.y*.16f); U(&h,tree(q,4,17,3.2f,VAR?5:3)*.8f,BARK); for(int i=0;i<5;i++){ float a=i*1.256f+.4f; U(&h,cap2(p,V(0,2,0),V(cosf(a)*9,-.6f,sinf(a)*8),2.2f,.7f),BARK); } return h; }
static hit sc_stilt(v3 p){ hit h={1e9,0}; float L=23,Wd=14,B=11; for(int i=0;i<6;i++){ float x=-20+(i%3)*20, z=i<3?Wd-1:-Wd+1; U(&h,cap(p,V(x*1.06f,-1,z*1.08f),V(x,B+1,z),1.3f),WOOD); } U(&h,mn(cap(p,V(-20,1,Wd-1),V(0,B,Wd-1),.7f),cap(p,V(20,1,Wd-1),V(0,B,Wd-1),.7f)),WOOD);
  U(&h,box(T(0,B+.8f,2),L+3,.9f,Wd+5),PLANKD); float w=mx(box(T(0,B+9,0),L-2,8.6f,Wd-1),-box(T(0,B+9,0),L-3.4f,12,Wd-2.4f)); w=wallhole(p,w,-10,B+10,Wd,4,3.6f,4); w=wallhole(p,w,7,B+8,Wd,3.8f,7,4); w=wallhole(p,w,L,B+10,0,5,3.4f,3.6f); w=mn(w,mx(gable(p,L-2,Wd-1,B+17,B+27),-gable(T(0,-1.6f,0),L-3.6f,Wd-1,B+14,B+26.4f))); U(&h,w,PLANK); U(&h,box(T(0,B+9,0),L-4,8,Wd-3),DARK);
  float th=roof(p,L+2.5f,Wd+4.5f,B+14.5f,B+29,1.7f)-.9f*fbm(V(p.x*1.3f,p.y*.25f,p.z*.25f)); U(&h,th*.7f,THATCH);
  for(int i=0;i<5;i++) U(&h,cap(p,V(-L-2+i*11.6f,B+1,Wd+6.4f),V(-L-2+i*11.6f,B+6.4f,Wd+6.4f),.55f),WOOD); U(&h,cap(p,V(-L-2,B+6.2f,Wd+6.4f),V(1,B+6.2f,Wd+6.4f),.6f),WOOD); U(&h,cap(p,V(12,B+6.2f,Wd+6.4f),V(L+2,B+6.2f,Wd+6.4f),.6f),WOOD);
  U(&h,mn(cap(p,V(3.6f,-1,Wd+13),V(4.4f,B+1,Wd+7),.6f),cap(p,V(9.6f,-1,Wd+13),V(9,B+1,Wd+7),.6f)),WOOD); for(int i=0;i<4;i++) U(&h,cap(p,V(3.6f,1.5f+i*2.7f,Wd+12-i*1.4f),V(9.6f,1.5f+i*2.7f,Wd+12-i*1.4f),.45f),WOOD);
  if(VAR==1){ barrel(&h,T(-18,B+6,Wd+2.6f),3.2f,4.4f,OLIVE); } else U(&h,mx(len(mul(T(17,B+4.6f,Wd+2),1))-3.4f,-(p.y-B-7)),THATCH); return h; }
static hit sc_reeds(v3 p){ hit h={1e9,0}; for(int i=0;i<30;i++){ float x=-29+h1(i,VAR,1)*58, z=(h1(i,VAR,2)-.5f)*11, l=11+h1(i,VAR,3)*11, t=(h1(i,VAR,4)-.5f)*7; v3 A=V(x,0,z),B=V(x+t,l,z+t*.3f); float d=cap2(p,A,B,.6f,.22f); U(&h,d,REED); if(i%3==0) U(&h,cap(p,add(A,mul(sub(B,A),.78f)),add(A,mul(sub(B,A),.98f)),1.15f),BARK); } return h; }
static hit sc_cypress(v3 p){ hit h={1e9,0}; float a=atan2f(p.z,p.x); float r=sqrtf(p.x*p.x+p.z*p.z); float fl=7.5f*expf(-p.y*.16f)*(1+.35f*sinf(a*6)); U(&h,mx((r-3-fl)*.55f,p.y-26),BARK); v3 q=p; U(&h,mn(cap2(q,V(0,22,0),V(-9,34,3),1.6f,.7f),cap2(q,V(0,20,0),V(10,32,-2),1.6f,.7f)),BARK);
  float c=smin(ell(T(0,38,0),13,7,10),smin(ell(T(-10,34,4),9,5.5f,8),ell(T(11,33,-1),9,5.4f,8),3),3); c-=2.6f*fbm(mul(p,.5f))-1.3f; U(&h,c*.55f,LEAF); for(int i=0;i<9;i++){ float x=-15+i*3.8f; U(&h,cap2(p,V(x,33,5+h1(i,1,1)*3),V(x+.6f,33-6-h1(i,2,1)*9,6+h1(i,1,1)*3),.9f,.25f),MOSS); } return h; }
static hit sc_pool(v3 p){ hit h={1e9,0}; float n=3*(fbm(mul(V(p.x,0,p.z),.12f))-.5f); float r=len(V(p.x/36,0,p.z/17))+n*.05f; float rim=len(V((r-1)*17,p.y,0))-2.1f-.6f*fbm(mul(p,.6f)); U(&h,rim*.6f,DIRT); if(r<1) U(&h,p.y-.35f-.12f*sinf(p.x*.5f+p.z*.9f),WATER);
  for(int i=0;i<5;i++){ float x=-20+h1(i,4,1)*40,z=-7+h1(i,4,2)*13; v3 q=T(x,.7f,z); float d=mx(cyl(q,2.6f,.25f),-mx(fabsf(q.z)-.4f,-q.x)); U(&h,d,LEAF); } U(&h,grassclump(T(-32,0,-5),4,12,9,3),REED); U(&h,grassclump(T(30,0,6),4,10,8,5),REED); U(&h,cap2(p,V(6,0,-9),V(21,5,-3),1.5f,.8f),BARK); return h; }
// ---------- the bunker. VAR = tier 0..3. Local x: long side (screen x), door on the +x end
// the bunker, second design: a wide roof with one nest for you and six fighting positions around it.
// VAR = tier; VAR+10 = only the near halves of the sandbag rings (used as a mask, so men stand IN them)
#define BL 40.f
#define BD 45.f
#define BH 18.f
static const float NEST[7][3]={{-7,1,12.4f},{27,-32,8.7f},{26,29,8.7f},{0,-34,8.7f},{29,-2,8.7f},{-27,30,8.7f},{-27,-32,8.7f}};
static float bagring(v3 p,float R,int rows,float bw,float bh,float bd){ float r=sqrtf(p.x*p.x+p.z*p.z); float d=1e9; { float hy=rows*bh*.5f, far=mx(fabsf(r-R)-3.4f,fabsf(p.y-hy)-hy-.6f); if(far>1.6f) return far; } int n=(int)(2*PI*R/bw+.5f); float th=atan2f(p.z,p.x);
  for(int k=0;k<rows;k++){ float o=(k&1)?.5f:0; float u=th/(2*PI)*n+o; float id=floorf(u); float lx=(u-id-.5f)*(2*PI*R/n); int ii=((int)id%n+n)%n; float j=h1(ii,k,(int)(R*10)); v3 q=V(lx,p.y-(k+.5f)*bh*.92f,(r-R)+(k*.35f)); q=rz(q,(j-.5f)*.16f); float hx=PI*R/n-.12f; d=mn(d,rbox(q,hx,bh*.5f+.1f*j,bd*(.92f+.16f*j),1.25f)-.12f); }
  return d*.8f; }
static hit sc_bunker(v3 p){ hit h={1e9,0}; int t=VAR%10, mask=VAR>=10; { float bb=box(T(-3,14,1.5f),47,14.5f,50); if(t>=2) bb=mn(bb,mn(box(T(-34,BH+20,-41),7,18,3),box(T(-33,BH+9,14),9,9,9))); if(bb>9) { h.d=bb; h.m=CONC; return h; } }
  if(p.y>BH-7&&p.y<BH+16)
  for(int i=0;i<7;i++){ v3 q=T(NEST[i][0],BH-.5f,NEST[i][1]); float b=bagring(q,NEST[i][2],2,6.6f,3.5f,2.5f); if(mask){ v3 w=ry(q,G_yaw); b=mx(b,-w.z); } U(&h,b,BAG); }
  if(mask){ if(h.d>1e8f){ h.d=mx(1.f,fabsf(p.y-BH-4)-9); } return h; }
  float n=fbm(mul(p,.12f));
  float b=t==0? rbox(T(0,BH/2,0),BL,BH/2,BD,2.4f): rbox(T(0,BH/2,0),BL,BH/2,BD,1.6f);
  if(t>0) b=mx(b,(fabsf(p.x)+fabsf(p.z)-(BL+BD-8))*.7071f);
  // a low lip round the edge
  float in=t==0?1e9f:mx(box(T(0,BH+1.4f,0),BL-.4f,1.9f,BD-.4f),-box(T(0,BH+1.4f,0),BL-3.6f,4,BD-3.6f)); if(t>0){ in=mx(in,(fabsf(p.x)+fabsf(p.z)-(BL+BD-8.4f))*.7071f); }
  for(int i=0;i<7;i++){ v3 q=T(NEST[i][0],BH,NEST[i][1]); float r=NEST[i][2]-1.2f; b=mx(b,-(mx(sqrtf(q.x*q.x+q.z*q.z)-r,fabsf(q.y)-6.2f))); U(&h,mx(sqrtf(q.x*q.x+q.z*q.z)-r-.4f,fabsf(q.y+6.6f)-.5f),t==0?PLANKD:DIRT); }
  b=wallhole(p,b,BL,7,6,3.2f,6.6f,6.4f); b=wallhole(p,b,-14,11,BD,9,1.6f,3.5f); b=wallhole(p,b,14,11,BD,9,1.6f,3.5f); b=wallhole(p,b,BL,12,-20,3.5f,1.6f,7);
  U(&h,(b-(t==0?.7f:.25f)*n)*.85f,t==0?PLANK:CONC); if(t>0) U(&h,(in-.2f*n)*.85f,t>=2?STEEL:CONC);
  for(int k=-1;k<2;k+=2) U(&h,box(T(k*14,11,BD-3.4f),9,1.6f,.3f),DARK); U(&h,box(T(BL-3.4f,12,-20),.3f,1.6f,7),DARK);
  // door toward the road
  U(&h,rbox(T(BL-1.6f,6.8f,6),.9f,6.4f,6.2f,.3f),t==0?PLANKD:STEEL); U(&h,mx(box(T(BL+.2f,7.2f,6),1.1f,8,7.8f),-box(T(BL,6.6f,6),4,6.7f,6.3f)),t<2?WOOD:STRIPE);
  // bags along the foot of the front wall
  U(&h,bags(T(0,-.4f,BD+3.2f),t==0?37:33,2,8.4f,3.5f,3.0f),BAG);
  if(t==0){ // timber and earth
    for(int i=0;i<3;i++) U(&h,cylx(T(0,2.6f+i*5.0f,BD+.2f),2.3f,BL-1),WOOD); for(int i=-3;i<=3;i++) U(&h,cap(p,V(i*12,0,BD+1.7f),V(i*12,BH+1.2f,BD+1.7f),1.25f),WOOD);
    for(int i=0;i<2;i++) U(&h,cylz(T(BL+.2f,3+i*5.4f,-24),2.2f,18),WOOD);
    for(int s=-1;s<2;s+=2) U(&h,cylz(T(s*(BL-1.2f),BH+.7f,0),1.5f,BD-1),WOOD); U(&h,cylx(T(0,BH+.7f,-BD+1.2f),1.5f,BL-1),WOOD); U(&h,cylx(T(0,BH+.7f,BD-1.2f),1.5f,BL-1),WOOD);
    U(&h,ell(T(-BL-1,0,-4),9,12,34)*.8f,GRASSM); { v3 q=ry(T(-31,BH+2.6f,-1),.3f); U(&h,rbox(q,4.4f,2.8f,3.4f,.4f),OLIVE); U(&h,box(q,4.6f,.4f,3.6f),DARK); } U(&h,rbox(ry(T(0,BH+1.8f,32),-.2f),4.6f,2.0f,3.2f,.4f),PLANKD); }
  if(t>=1){ U(&h,ell(T(-BL-2,0,-6),7,9,30)*.8f,GRASSM); U(&h,cyl(T(-31,BH+.9f,3),4.2f,1.4f),STEEL); U(&h,cyl(T(-31,BH+2.4f,3),3.2f,.5f),RUST); { v3 q=ry(T(0,BH+2.4f,33),-.15f); U(&h,rbox(q,4.8f,2.4f,3.0f,.4f),OLIVE); U(&h,box(q,5.0f,.4f,3.2f),DARK); } U(&h,cap(p,V(-14,BH+1.2f,-39),V(-14,BH+5.5f,-39),1.5f),STEEL); }
  if(t>=2){ // plates bolted to the walls, a mast, a dish by the hatch
    for(int i=0;i<5;i++){ float x=-30+i*15; int lo=i==1||i==3; U(&h,rbox(T(x,lo?4.2f:8.6f,BD+.8f),i==2?4.4f:6.4f,lo?4:7.6f,.6f,.2f),STEEL); }
    U(&h,cap2(p,V(-34,BH,-41),V(-34,BH+34,-41),.85f,.35f),STEEL); U(&h,mn(cap(p,V(-39,BH+26,-41),V(-29,BH+26,-41),.38f),cap(p,V(-37.5f,BH+30,-41),V(-30.5f,BH+30,-41),.32f)),STEEL);
    v3 q=T(-32,BH+8,14); v3 ax=norm(V(.62f,.50f,.62f)); float pr=dot(q,ax); float rr=len(sub(q,mul(ax,pr))); U(&h,mx(fabsf(pr-.09f*rr*rr)-.45f,rr-5.2f)*.55f,CONC); U(&h,cap(p,V(-33,BH,13),V(-33,BH+8,13),.8f),STEEL); U(&h,cap(q,V(0,0,0),mul(ax,5),.3f),STEEL); }
  if(t>=3){ // gun shields on the outward side of every position, lamps, warning stripes
    static const float SH[7]={9,-.35f,.55f,-1.45f,0,2.2f,-2.2f}; for(int i=1;i<7;i++){ v3 q=T(NEST[i][0],BH+3.9f,NEST[i][1]); q=ry(q,SH[i]); float r=sqrtf(q.x*q.x+q.z*q.z); float d=mx(fabsf(r-NEST[i][2]-3.0f)-.45f,mx(fabsf(q.y)-4.3f,fabsf(atan2f(q.z,q.x))*10-6.6f)); d=mx(d,-box(V(q.x-NEST[i][2]-3,q.y-1.8f,q.z),2,.8f,2.6f)); if(i==2||i==5) d=mx(d,q.y-2.0f); U(&h,d*.8f,STEEL); }
    U(&h,box(T(0,BH+1.2f,BD+.2f),BL-9,1.5f,.4f),STRIPE);
    for(int s=0;s<2;s++){ v3 q=T(s?11:-12,BH+7,39); U(&h,cap(q,V(0,-7,0),V(0,0,0),.9f),STEEL); v3 r=rx(q,.3f); U(&h,cylz(r,3.5f,2.4f),STEEL); U(&h,cylz(V(r.x,r.y,r.z-2.2f),2.9f,.4f),LIT); } }
  return h; }
// ---------- yard props
static hit sc_scrap(v3 p){ hit h={1e9,0}; float s=VAR==0?.55f:VAR==1?.8f:1.05f; float R=20*s; float hp=ell(p,R,9*s,R*.62f); hp-=2.6f*fbm(mul(p,.35f))-1.2f; U(&h,hp*.55f,RUST); int n=VAR==0?9:VAR==1?15:22;
  for(int i=0;i<n;i++){ float a=h1(i,3,11)*6.28f,q=sqrtf(h1(i,3,12)); v3 c=V(cosf(a)*q*R,7*s*(1-q*q)+1,sinf(a)*q*R*.6f); v3 r=rx(ry(sub(p,c),h1(i,3,3)*6),h1(i,3,4)*2-1); int k=i%6; float d=k==0?rbox(r,5*s+1,.4f,3.4f,.2f):k==1?cylx(r,1.1f,5.5f*s+1):k==2?mx(cyl(r,3.2f,1),-cyl(r,1.8f,2)):k==3?rbox(r,2.6f,1.8f,2,.3f):k==4?cap(r,V(-5*s,0,0),V(5*s,0,0),.6f):rbox(r,4*s,.4f,4*s,.2f)-.2f*sinf(r.x*2.4f); U(&h,d,k==2?RUBBER:k==3?OLIVE:k==4?STEEL:k==5?CORR:RUST); }
  if(VAR==2){ v3 q=rz(ry(T(-9,6,8),.5f),.3f); U(&h,rbox(q,6.4f,2.6f,3.6f,1)*.9f,PAINT); } return h; }
static hit sc_plates(v3 p){ hit h={1e9,0}; int n=VAR==0?2:VAR==1?5:9; U(&h,mn(box(T(-6,.9f,0),1.2f,.9f,6),box(T(6,.9f,0),1.2f,.9f,6)),WOOD); for(int i=0;i<n;i++){ v3 q=ry(T((h1(i,1,1)-.5f)*1.6f,2.5f+i*1.35f,(h1(i,1,2)-.5f)*1.4f),(h1(i,1,3)-.5f)*.16f); U(&h,rbox(q,10.5f,.55f,6.4f,.15f),STEEL); } return h; }
static hit sc_boxes(v3 p){ hit h={1e9,0}; int n=VAR==0?1:VAR==1?3:5; float P[5][4]={{-6,4,0,.1f},{5,4,2,-.25f},{-3,11.4f,0,.35f},{14,4,-4,.2f},{6,11.4f,0,-.1f}}; for(int i=0;i<n;i++){ v3 q=ry(T(P[i][0],P[i][1],P[i][2]),P[i][3]); U(&h,rbox(q,5,3.7f,4,.4f),i%2?OLIVE:PLANK); U(&h,box(q,5.2f,.5f,4.2f),i%2?DARK:PLANKD); U(&h,mn(box(T(0,0,0),0,0,0)+99,box(V(q.x,q.y-1.4f,q.z-4),1.2f,.5f,.5f)),STEEL); } return h; }
static hit sc_fuel(v3 p){ hit h={1e9,0}; barrel(&h,T(-9,6.2f,-3),4.4f,6,OLIVE); barrel(&h,T(0,6.2f,-5),4.4f,6,RED); for(int i=0;i<3;i++){ v3 q=ry(T(-6+i*6.6f,4,6),.1f*i); U(&h,rbox(q,2.6f,3.8f,1.4f,.4f),i==1?RED:OLIVE); U(&h,mx(box(V(q.x,q.y-4.4f,q.z),2,.8f,.5f),-box(V(q.x,q.y-4.2f,q.z),1.3f,.5f,2)),i==1?RED:OLIVE); } hit c={1e9,0}; crate(&c,ry(T(11,4,-3),.2f),4); U(&h,c.d,c.m); return h; }
static hit sc_range(v3 p){ hit h={1e9,0}; // shooting range: bench with sandbags in front, paper zombies behind
  for(int i=0;i<3;i++){ float x=-20+i*20,z=-14-(i&1)*4; U(&h,cap(p,V(x,0,z),V(x,20,z),.8f),WOOD); v3 q=T(x,14,z+1.4f); float d=mx(box(q,5,7,.3f),-0.f+box(q,5,7,.3f)); float head=mx(sqrtf(q.x*q.x+(q.y-9)*(q.y-9))-3.4f,fabsf(q.z)-.3f); U(&h,mn(d,head),PAPER); U(&h,mx(sqrtf(q.x*q.x+(q.y-1)*(q.y-1))-2,fabsf(q.z)-.5f),RED); }
  U(&h,bags(T(0,-.3f,-23),30,3,8.4f,3.5f,3),BAG); U(&h,box(T(0,8,14),22,.7f,4.4f),PLANK); for(int s=-1;s<=1;s+=2) for(int k=-1;k<=1;k+=2) U(&h,cap(p,V(s*20,0,14+k*3.6f),V(s*20,8,14+k*3),.8f),WOOD); U(&h,rbox(T(-10,10,14),4,1.6f,2.6f,1.2f),BAG); U(&h,rbox(T(12,10,14),3,1.4f,2.2f,.3f),OLIVE);
  U(&h,mn(cap(p,V(-13,11.8f,15),V(-1,12.4f,12),.55f),rbox(ry(T(-14,11.4f,15.4f),.2f),2.6f,.8f,.7f,.3f)),STEEL); return h; }
static hit sc_gener(v3 p){ hit h={1e9,0}; U(&h,box(T(0,1.4f,0),12,.8f,6.4f),STEEL); U(&h,rbox(T(-3,7,0),7.4f,5,5,.8f),OLIVE); for(int i=0;i<4;i++) U(&h,box(T(-8+i*2.6f,7.4f,5.1f),.7f,3,.3f),DARK); U(&h,cylx(T(8,6.4f,0),3.8f,3.6f),STEEL); U(&h,cap(p,V(-7,12,-2),V(-7,18,-2),.9f),RUST); U(&h,rbox(T(1.5f,9.4f,5.2f),2,1.6f,.4f,.2f),LIT); U(&h,rbox(T(2,13,0),4,1.4f,3,.4f),RED); return h; }
static hit sc_fire(v3 p){ hit h={1e9,0}; for(int i=0;i<8;i++){ float a=i*.785f; U(&h,rock(T(cosf(a)*6.4f,0,sinf(a)*5.4f),1.9f,i),STONE); } for(int i=0;i<4;i++){ float a=i*.8f+.3f; U(&h,cap(p,V(cosf(a)*5,.8f,sinf(a)*4.4f),V(-cosf(a)*1.4f,3.6f,-sinf(a)),1),CHAR); } U(&h,cylx(T(-15,2.2f,5),2.2f,5.4f),BARK); U(&h,cylz(T(15,2.2f,3),2.2f,5),BARK); return h; }
static hit sc_pole(v3 p){ hit h={1e9,0}; U(&h,cap(p,V(0,0,0),V(0,46,0),1.2f),WOOD); U(&h,box(T(0,41,0),9,.9f,.9f),WOOD); for(int s=-1;s<=1;s++) U(&h,cyl(T(s*7.4f,43,0),.8f,1.2f),GLASS); U(&h,rbox(T(0,28,1.6f),2.4f,3.6f,1.2f,.4f),OLIVE); return h; }
static hit sc_gate(v3 p){ hit h={1e9,0}; for(int i=0;i<4;i++) U(&h,cap(p,V(-36+i*24,0,0),V(-36+i*24,20,0),1),STEEL); U(&h,mn(cap(p,V(-36,19,0),V(36,19,0),.4f),cap(p,V(-36,2,0),V(36,2,0),.4f)),STEEL); float c=mn(fabsf(fract((p.x+p.y)*.2f)-.5f),fabsf(fract((p.x-p.y)*.2f)-.5f))*3.5f; U(&h,mx(len(V(c,p.z,0))-.24f,box(T(0,10.5f,0),36,8.6f,.6f)),STEEL); return h; }
// ---------- small ground things
static hit sc_rockA(v3 p){ hit h={1e9,0}; U(&h,rock(T(-3,0,0),5.4f,2),STONE); U(&h,rock(T(5,0,2),3,5),STONE); U(&h,rock(T(1,0,5),1.8f,8),STONE); return h; }
static hit sc_tuft(v3 p){ hit h={1e9,0}; U(&h,grassclump(p,VAR==2?5:4,VAR==2?6:9,VAR==1?14:16,3+VAR),VAR==0?GRASSM:VAR==1?REED:MOSS); return h; }
static hit sc_fern(v3 p){ hit h={1e9,0}; for(int i=0;i<9;i++){ float a=i*.7f+.2f, l=8+h1(i,1,1)*3; v3 q=ry(p,a); float t=cl(q.x/l,0,1); float y=5.5f*sinf(t*2.4f); float w=2.6f*sinf(cl(t*1.05f,0,1)*PI)*(.6f+.4f*fabsf(sinf(q.x*3.f))); float d=mx(mx(fabsf(q.y-y)-.25f,fabsf(q.z)-w),mx(-q.x,q.x-l)); U(&h,d*.5f,LEAF); } return h; }
static hit sc_bones(v3 p){ hit h={1e9,0}; if(VAR==0){ float sk=ell(T(0,3.2f,0),3.4f,3.2f,3.9f); sk=mx(sk,-(len(T(-1.3f,3,3.4f))-1.05f)); sk=mx(sk,-(len(T(1.3f,3,3.4f))-1.05f)); U(&h,sk,BONE); U(&h,box(T(0,.9f,2),1.8f,.9f,1.3f)-.4f,BONE); U(&h,mn(len(T(-1.3f,3,2.7f))-1.f,len(T(1.3f,3,2.7f))-1.f),DARK); }
  for(int i=0;i<(VAR?6:3);i++){ float x=-10+h1(i,VAR,1)*20,z=-4+h1(i,VAR,2)*9,a=h1(i,VAR,3)*3; v3 q=ry(T(x,.8f,z),a); float d=cap(q,V(-3,0,0),V(3,0,0),.6f); d=mn(d,mn(len(sub(q,V(-3.2f,0,.6f)))-1,len(sub(q,V(3.2f,0,-.6f)))-1)); U(&h,d,BONE); } if(VAR) for(int i=0;i<5;i++){ v3 q=T(-6+i*2.6f,0,0); float d=len(V(sqrtf(q.y*q.y+q.z*q.z*.6f)-4.4f,q.x,0))-.55f; U(&h,mx(d,-p.y),BONE);} return h; }
static hit sc_tyre(v3 p){ hit h={1e9,0}; v3 q=T(0,2,0); float d=len(V(sqrtf(q.x*q.x+q.z*q.z)-5,q.y,0))-2; U(&h,d,RUBBER); if(VAR){ v3 r=rz(rx(T(9,5,1),1.2f),.3f); U(&h,len(V(sqrtf(r.x*r.x+r.z*r.z)-5,r.y,0))-2,RUBBER);} return h; }
static hit sc_stump(v3 p){ hit h={1e9,0}; float a=atan2f(p.z,p.x),r=sqrtf(p.x*p.x+p.z*p.z); float d=mx((r-5-4*expf(-p.y*.5f)*(1+.4f*sinf(a*5)))*.6f,p.y-5-.8f*sinf(a*3)); U(&h,d,BARK); U(&h,mx(r-4.4f,fabsf(p.y-5.1f)-.5f),PLANK); return h; }
static hit sc_hedge(v3 p){ hit h={1e9,0}; for(int k=0;k<3;k++){ float a=k*1.05f+.3f; v3 u=norm(V(cosf(a),1.05f,sinf(a))); v3 A=add(V(0,6,0),mul(u,-8.6f)),B=add(V(0,6,0),mul(u,8.6f)); U(&h,cap(p,A,B,1.15f),RUST); } return h; }
static hit sc_wreckpole(v3 p){ hit h={1e9,0}; U(&h,cap(p,V(0,0,0),V(3,24,0),1.1f),WOOD); U(&h,rbox(rz(T(3,20,.8f),.25f),8,4,.5f,.3f),STRIPE); return h; }

// ---------- perimeter walls, periodic every 100 units in x. VAR = theme
static hit sc_wall(v3 p){ hit h={1e9,0}; float P=100; float X=p.x-P*floorf(p.x/P+.5f); p.x=X; 
#define EACH(st,cnt) for(int k=-1;k<=(cnt);k++){ float cx=-50+(k+.5f)*(st); int id=((k%(cnt))+(cnt))%(cnt);
  switch(VAR){
  case 0: { EACH(100.f/14,14) float j=h1(id,1,1); v3 q=rz(T(cx,0,(j-.5f)*1.2f),(j-.5f)*.08f); float hh=17+5*h1(id,2,1); float r=sqrtf(q.x*q.x+q.z*q.z); float d=mx(r-3.5f+mx(0,(q.y-hh+3))*.9f,q.y-hh); U(&h,d*.7f,BARK); } U(&h,box(T(0,12,2.8f),60,1.3f,1),PLANKD); U(&h,box(T(0,5,2.8f),60,1.3f,1),PLANKD); { v3 q=T(18,-.3f,8); U(&h,bags(q,20,2,8.4f,3.5f,3),BAG);} break; }
  case 1: { float n=fbm(V(X*.2f+7,p.y*.2f,3)); float top=17+2.5f*sinf(X*2*PI/P)+2*sinf(X*6*PI/P+1)+ (fabsf(X-24)<9?-6*(1-fabsf(X-24)/9):0); float d=box(T(0,8,0),70,12,3.6f); d=mx(d,(p.y-top)*.8f)-.8f*n; d=mx(d,-box(T(-22,11,0),2,3.4f,9)); d=mx(d,-box(T(4,11,0),2,3.4f,9)); U(&h,d*.8f,CONC); EACH(50,2) U(&h,rbox(T(cx,10,0),4.4f,12.5f,5,1),CONC); } for(int i=0;i<5;i++) U(&h,rock(T(-40+i*19,0,6+2*h1(i,1,5)),1.6f+1.8f*h1(i,2,5),i),STONE); break; }
  case 2: { EACH(100.f/9,9) for(int r=0;r<4;r++){ float o=(r&1)?5.5f:0; v3 q=T(cx+o,2.6f+r*4.6f,(h1(id,r,2)-.5f)*1.2f); U(&h,(rbox(q,5.4f,2.4f,3.8f,1.3f)-.5f*vn(mul(p,.9f)))*.85f,STONE); } } U(&h,rbox(T(0,19.8f,0),70,1.5f+.5f*sinf(X*4*PI/P),4.6f,1.4f)*.8f,SNOW); U(&h,ell(T(-20,0,6),20,3,5),SNOW); U(&h,ell(T(26,0,6),15,2.2f,5),SNOW); break; }
  case 3: { EACH(25,4) float j=h1(id,3,3); v3 q=ry(T(cx,0,2),(j-.5f)*.12f); float w=mix(4.6f,1.8f,ss(2,7,q.y)); float d=mx(mx(fabsf(q.z)-w,fabsf(q.x)-11.6f),mx(-q.y,q.y-11)); U(&h,d*.7f,id==1?STRIPE:CONC); } EACH(33.333f,3) U(&h,cap(p,V(cx,0,-4),V(cx,26,-4),.9f),STEEL); } { float c=mn(fabsf(fract((X+p.y)*.2f)-.5f),fabsf(fract((X-p.y)*.2f)-.5f))*3.5f; U(&h,mx(len(V(c,p.z+4,0))-.2f,fabsf(p.y-14)-11),STEEL); } U(&h,cap(p,V(-60,25,-4),V(60,25,-4),.4f),STEEL); break; }
  case 4: { float n=fbm(V(X*.18f+3,p.y*.18f,1)); float top=16+3*sinf(X*2*PI/P+2)-7*ss(7,0,fabsf(X+18))-4*ss(5,0,fabsf(X-31)); float d=mx(box(T(0,8,0),70,14,3.4f),(p.y-top-3*(n-.5f))*.8f); U(&h,d*.8f,BRICK); for(int i=0;i<3;i++) U(&h,cap(p,V(-21+i*3,4,0),V(-20+i*2.4f,17-i*2,1),.4f),RUST); for(int i=0;i<9;i++) U(&h,rock(T(-44+i*10.6f+4*h1(i,1,9),0,6+3*h1(i,2,9)),1.4f+2*h1(i,3,9),i),i%3?BRICK:CONC); break; }
  case 5: { U(&h,rbox(T(0,3.4f,0),70,3.6f,3.4f,.6f),STONE); EACH(50,2) U(&h,rbox(T(cx,10,0),4,11.5f,4,.6f),STONE); U(&h,rbox(T(cx,22,0),5,1.2f,5,.4f),STONE); U(&h,len(T(cx,25.4f,0))-2.6f,STONE); } EACH(100.f/18,18) if(id==5||id==13) continue; v3 q=rz(T(cx,6,0),(h1(id,4,4)-.5f)*.1f); U(&h,cyl(V(q.x,q.y-6,q.z),.55f,7),STEEL); U(&h,cap2(q,V(0,13,0),V(0,16.4f,0),1.2f,.1f),STEEL); } U(&h,box(T(0,17,0),60,.6f,.6f),STEEL); break; }
  default: { EACH(100.f/15,15) float hh=13+6*h1(id,1,6); v3 q=rz(T(cx,0,0),(h1(id,2,6)-.5f)*.1f); U(&h,rbox(T(cx,0,0),3.1f,hh,1,.3f),PLANK); (void)q; } U(&h,box(T(0,11,1.9f),60,1.2f,.8f),PLANKD); U(&h,box(T(0,4,1.9f),60,1.2f,.8f),PLANKD); U(&h,grassclump(T(-30,0,6),6,11,10,4),REED); U(&h,grassclump(T(20,0,6),5,10,9,8),REED); break; } }
  return h; }

// ---------- the dead: one parametric body, posed by walk frame. VAR = type*10 + frame, NF frames a cycle
#define NF 6
typedef struct { float s, girth, belly, head, hunch, arm, stride, leg; v3 skin, shirt, trou, hair, x1, x2, glow; int hairy, acc; } zed;
static v3 RGB(int r,int g,int b){ return V(powf(r/255.f,2.2f),powf(g/255.f,2.2f),powf(b/255.f,2.2f)); }
static zed Z; static float Zph; static int Zt;
enum { A_HELM=1, A_SHIELD=2, A_ANT=4, A_TANK=8, A_COAT=16, A_ICE=32, A_CRACK=64, A_PLATE=128, A_HAT=256, A_EGGS=512, A_TWOHEAD=1024, A_VISOR=2048, A_SAC=4096, A_STRAP=8192, A_SPIKE=16384, A_LONGHAIR=32768, A_SCREAM=65536, A_CROUCH=131072, A_EMBER=262144, A_VEST=524288, A_SPADE=1048576, A_KING=2097152 };
static void zed_init(int var){ int t=var/10; Zt=t; Zph=(var%10)*2*PI/NF;
  zed w={1,1,0,1,.20f,1,1,1, RGB(128,140,88),RGB(112,84,58),RGB(70,78,92),RGB(58,42,30),RGB(120,120,110),RGB(90,90,90),RGB(200,255,120),1,0}; Z=w;
  switch(t){
    case 0: break;
    case 1: Z.girth=.84f; Z.hunch=.52f; Z.stride=1.75f; Z.shirt=RGB(142,48,40); Z.trou=RGB(66,62,58); Z.skin=RGB(138,146,96); Z.leg=1.06f; Z.hairy=0; break;
    case 2: Z.s=1.62f; Z.girth=1.55f; Z.belly=.35f; Z.head=.72f; Z.hunch=.24f; Z.shirt=RGB(128,140,88); Z.x1=RGB(58,80,118); Z.trou=RGB(58,80,118); Z.acc=A_STRAP; Z.hairy=0; Z.stride=.8f; break;
    case 3: Z.shirt=RGB(134,150,140); Z.skin=RGB(152,164,70); Z.glow=RGB(190,240,60); Z.acc=A_SAC; Z.hairy=0; break;
    case 4: Z.s=1.06f; Z.girth=1.05f; Z.belly=1.25f; Z.shirt=RGB(178,84,40); Z.skin=RGB(160,120,74); Z.glow=RGB(255,170,50); Z.acc=A_CRACK; Z.hairy=0; Z.trou=RGB(70,60,52); break;
    case 5: Z.girth=.78f; Z.skin=RGB(158,142,172); Z.shirt=RGB(74,64,86); Z.trou=RGB(74,64,86); Z.hair=RGB(26,22,28); Z.acc=A_LONGHAIR|A_SCREAM|A_COAT; Z.arm=.45f; Z.hunch=.06f; break;
    case 6: Z.shirt=RGB(88,96,62); Z.trou=RGB(80,84,60); Z.x1=RGB(92,100,64); Z.acc=A_HELM|A_VEST; break;
    case 7: Z.s=1.22f; Z.girth=1.35f; Z.belly=1.7f; Z.head=.86f; Z.skin=RGB(146,160,112); Z.shirt=RGB(176,170,150); Z.trou=RGB(96,82,62); Z.stride=.7f; Z.hunch=.05f; Z.hairy=0; break;
    case 8: Z.shirt=RGB(196,198,184); Z.trou=RGB(110,130,126); Z.glow=RGB(110,255,140); Z.acc=A_COAT|A_TANK; Z.x1=RGB(70,150,90); Z.hair=RGB(90,86,80); break;
    case 9: Z.s=1.08f; Z.girth=1.18f; Z.shirt=RGB(48,56,76); Z.trou=RGB(40,46,60); Z.x1=RGB(40,48,68); Z.acc=A_HELM|A_VEST|A_SHIELD; break;
    case 10: Z.s=1.08f; Z.girth=1.18f; Z.shirt=RGB(48,56,76); Z.trou=RGB(40,46,60); Z.x1=RGB(40,48,68); Z.acc=A_HELM|A_VEST; break;
    case 11: Z.girth=.8f; Z.hunch=1.02f; Z.skin=RGB(120,124,112); Z.shirt=RGB(120,124,112); Z.trou=RGB(66,54,46); Z.stride=1.5f; Z.arm=-.6f; Z.acc=A_CROUCH; Z.hairy=0; break;
    case 12: Z.s=1.72f; Z.girth=1.75f; Z.head=.66f; Z.hunch=.30f; Z.skin=RGB(112,128,92); Z.shirt=RGB(112,128,92); Z.trou=RGB(72,64,54); Z.x1=RGB(112,112,110); Z.acc=A_PLATE; Z.hairy=0; Z.stride=.75f; break;
    case 13: Z.skin=RGB(48,42,40); Z.shirt=RGB(40,34,32); Z.trou=RGB(36,32,32); Z.glow=RGB(255,120,30); Z.acc=A_EMBER; Z.hairy=0; break;
    case 14: Z.skin=RGB(128,168,186); Z.shirt=RGB(84,110,138); Z.trou=RGB(70,88,112); Z.hair=RGB(214,232,240); Z.acc=A_ICE; Z.glow=RGB(200,240,255); break;
    case 15: Z.shirt=RGB(70,74,62); Z.trou=RGB(58,58,54); Z.glow=RGB(255,60,60); Z.x1=RGB(60,64,60); Z.acc=A_ANT|A_VEST; break;
    case 16: Z.s=1.16f; Z.girth=1.25f; Z.skin=RGB(200,164,50); Z.shirt=RGB(206,168,48); Z.trou=RGB(196,158,46); Z.x1=RGB(110,120,110); Z.acc=A_VISOR|A_TANK; Z.glow=RGB(150,220,120); Z.hairy=0; break;
    case 17: Z.s=2.35f; Z.girth=1.7f; Z.belly=.5f; Z.head=.74f; Z.hunch=.34f; Z.skin=RGB(138,120,112); Z.shirt=RGB(138,120,112); Z.trou=RGB(74,58,50); Z.acc=A_TWOHEAD; Z.hairy=0; Z.stride=.7f; break;
    case 18: Z.s=2.1f; Z.girth=1.2f; Z.belly=2.2f; Z.head=.8f; Z.skin=RGB(166,150,96); Z.shirt=RGB(166,150,96); Z.trou=RGB(110,84,60); Z.glow=RGB(255,200,80); Z.acc=A_EGGS|A_LONGHAIR; Z.hair=RGB(50,38,30); Z.stride=.6f; Z.hunch=.02f; break;
    case 19: Z.s=2.3f; Z.girth=.95f; Z.head=.86f; Z.hunch=.18f; Z.skin=RGB(138,150,126); Z.shirt=RGB(52,48,52); Z.trou=RGB(44,40,44); Z.x1=RGB(38,34,38); Z.glow=RGB(120,255,150); Z.acc=A_COAT|A_HAT|A_SPADE; Z.stride=.8f; Z.leg=1.12f; break;
    case 21: Z.s=3.05f; Z.girth=1.95f; Z.belly=.25f; Z.head=.66f; Z.hunch=.36f; Z.skin=RGB(58,44,40); Z.shirt=RGB(58,44,40); Z.trou=RGB(46,38,36); Z.x1=RGB(104,100,96); Z.x2=RGB(206,196,166); Z.glow=RGB(255,110,24); Z.acc=A_EMBER|A_TWOHEAD*0|A_KING|A_CRACK*0; Z.hairy=0; Z.stride=.66f; Z.arm=.62f; break;
    default: Z.s=2.3f; Z.girth=1.75f; Z.head=.8f; Z.hunch=.16f; Z.shirt=RGB(96,98,100); Z.trou=RGB(70,66,64); Z.x1=RGB(116,116,116); Z.glow=RGB(255,80,40); Z.acc=A_PLATE|A_HELM|A_SPIKE|A_VEST; Z.stride=.7f; break; } }
// a point in the leaning body's own frame, so stains stay put while it walks
static v3 zbody(v3 p){ float bob=fabsf(cosf(Zph))*.7f, hipY=(8.2f*Z.leg)-(Z.acc&A_CROUCH?2.4f:0)-.5f+bob*.6f, sw=sinf(Zph); v3 q=sub(mul(p,1/Z.s),V(0,hipY,0)); if(q.y>.3f){ q=rz(q,-sw*.085f); q=rx(q,Z.hunch); q=ry(q,sw*.12f); } return V(q.x,q.y+8,q.z); }
static hit sc_zed(v3 p){ hit h={1e9,0}; float s=Z.s; p=mul(p,1/s); float ph=Zph, g=Z.girth; int A=Z.acc;
  float bob=fabsf(cosf(ph))*.7f; float hipY=(8.2f*Z.leg)-(A&A_CROUCH?2.4f:0)-.5f+bob*.6f; float sw=sinf(ph);
  // legs: the left steps, the right drags
  for(int k=0;k<2;k++){ float sd=k?1:-1; float f=k?-sw*.72f:sw, lift=k?.35f*mx(0,-cosf(ph)):1.7f*mx(0,cosf(ph)); v3 hp=V(sd*2.0f*mix(1,g,.6f),hipY,0), ft=V(sd*2.4f*mix(1,g,.6f),1.0f+lift,f*3.0f*Z.stride); v3 kn=mul(add(hp,ft),.5f); kn.z+=1.3f+(A&A_CROUCH?2.6f:0); kn.x+=sd*.3f;
    float r1=1.85f*mix(1,g,.65f), r2=1.45f*mix(1,g,.5f); float d=mn(cap2(p,hp,kn,r1,r2*1.05f),cap2(p,kn,V(ft.x,ft.y+1.0f,ft.z),r2*1.05f,r2*.95f)); int bare=(k&&p.y<4.6f+.8f*sinf(p.x*5+p.z*4)&&!(A&(A_VISOR|A_VEST))); U(&h,d*.85f,bare?ZSKIN:ZTROU); U(&h,ell(sub(p,V(ft.x,ft.y-.1f,ft.z+.8f)),1.45f*mix(1,g,.4f),1.1f,2.3f),bare?ZSKIN:ZSHOE); }
  // upper body leans over the hips and rolls with the step
  v3 q=sub(p,V(0,hipY,0)); q=rz(q,-sw*.085f); q=rx(q,Z.hunch); q=ry(q,sw*.12f);
  float tw=3.5f*g, td=2.7f*mix(1,g,.8f); float tor=ell(sub(q,V(0,4.0f,0)),tw,5.4f,td); tor=smin(tor,ell(sub(q,V(0,6.4f,-.2f)),tw*1.12f,2.6f,td*.98f),1.2f); tor=smin(tor,ell(sub(q,V(0,.6f,0)),tw*.86f,2.2f,td*.95f),1.0f);
  if(Z.belly>0) tor=smin(tor,ell(sub(q,V(0,2.4f,1.2f+.9f*Z.belly)),2.6f+1.6f*Z.belly,2.7f+1.35f*Z.belly,2.0f+1.5f*Z.belly),1.6f);
  int tm=ZSHIRT; float rag=.35f*vn(mul(q,1.1f)); if(!(A&(A_COAT|A_VISOR|A_VEST|A_STRAP))&&q.y<.5f+1.6f*vn(V(q.x*1.6f,3,q.z*1.6f))&&Z.belly<1.f) tm=ZTROU; if(Z.belly>=1.f&&!(A&A_CRACK)&&q.y<3.4f+.9f*sinf(q.x*2.1f)&&q.y>-.4f) tm=ZSKIN; if((A&A_STRAP)&&q.y<3.2f) tm=ZX1;
  U(&h,(tor-rag*.5f)*.8f,tm);
  if(A&A_STRAP) for(int k=-1;k<2;k+=2){ float d=mx(fabsf(tor-.25f)-.28f,fabsf(q.x-k*tw*.48f)-.75f); U(&h,mx(d,2.6f-q.y)*.8f,ZX1); }
  if(A&A_COAT){ float r=sqrtf(q.x*q.x*.8f/(g*g)+q.z*q.z*1.25f); float y=q.y; float sk=mx(r-(4.4f-.36f*(y+5)+(.45f*sinf(atan2f(q.z,q.x)*5+ph)))*1.0f, mx(y-1.5f,-5.6f+1.2f*vn(V(q.x*.9f,1,q.z*.9f))-y)); U(&h,(fabsf(sk+.25f)-.3f)*.55f,ZSHIRT); }
  if(A&A_VEST){ float d=mx(tor-.75f,mx(q.y-8.0f,1.6f-q.y)); d=mx(d,-(fabsf(q.x)>tw*.9f?1:-1)); U(&h,d*.8f,ZX1); for(int k=-1;k<2;k++) U(&h,rbox(sub(q,V(k*1.9f*g,3.1f,td+.9f)),.8f*g,.95f,.5f,.25f),ZX1); }
  if(A&A_PLATE){ for(int k=-1;k<2;k+=2){ v3 z=sub(q,V(k*tw*1.25f,8.0f,-.1f)); z=rz(z,k*.55f); float d=mx(fabsf(ell(z,3.0f*mix(1,g,.4f),2.5f,3.0f))-.35f,-z.y-.2f); U(&h,d*.7f,ZX1); if(A&A_SPIKE) for(int j=-1;j<2;j++) U(&h,cap2(z,V(j*1.4f,1.8f,0),V(j*2.0f,4.6f,0),.55f,.05f),ZX2); } U(&h,rbox(sub(q,V(.6f*g,4.6f,td*.96f)),1.9f*g,2.0f,.55f,.3f),ZX1); }
  // arms
  for(int k=0;k<2;k++){ float sd=k?1:-1; float up=Z.arm; v3 sh=V(sd*tw*1.14f,7.1f,0), el, ha; float o=(k?-sw:sw)*.9f;
    if(A&A_CROUCH){ el=V(sd*(tw+2.4f),2.2f,4.4f+o); ha=V(sd*(tw+1.4f),-3.6f+mx(0,o),8.6f+o*2.6f); v3 r=ha; (void)r; }
    else if(Zt==1){ el=V(sd*(tw+1.6f),4.0f,-1.6f+o*2.2f); ha=V(sd*(tw+1.4f),3.0f,3.0f+o*3.2f); }
    else if(A&A_SCREAM){ el=V(sd*(tw+2.2f),4.8f,1.6f); ha=V(sd*(tw+2.6f),7.6f+.5f*o,4.2f); }
    else if((A&A_SHIELD)&&k==0){ el=V(sd*(tw+.6f),4.6f,3.4f); ha=V(sd*1.6f,5.2f,6.6f); }
    else { el=V(sd*(tw+1.1f),5.9f-(k?1.0f:0)+.3f*o,3.4f*up); ha=V(sd*(tw*.72f),6.9f-(k?2.3f:0)+.9f*o,7.6f*up); }
    float r1=1.45f*mix(1,g,.75f), r2=1.12f*mix(1,g,.6f); float d1=cap2(q,sh,el,r1*1.12f,r1), d2=cap2(q,el,ha,r1*.98f,r2*.86f); float cut=dot(sub(q,el),norm(sub(ha,el))); int slv=!(A&(A_STRAP|A_PLATE|A_CROUCH|A_TWOHEAD|A_EGGS))||(A&A_SPIKE); int cov=(A&(A_VISOR|A_COAT|A_VEST))!=0;
    U(&h,(d1-(slv?.22f:0))*.85f,slv?ZSHIRT:ZSKIN); U(&h,(d2-((cov||(slv&&k))&&cut<3.0f?.22f:0))*.85f,(cov&&cut<3.4f)||(slv&&cut<(k?2.0f:.4f)+.7f*sinf(q.x*6))?ZSHIRT:ZSKIN);
    U(&h,ell(sub(q,ha),r2*1.15f,r2*.95f,r2*1.25f),ZSKIN); v3 dr=norm(sub(ha,el)); for(int j=-1;j<2;j++){ v3 a=add(ha,V(j*r2*.62f,.1f,.4f)); v3 b=add(a,add(mul(dr,r2*1.55f),V(j*.25f,-.75f-.2f*j,.1f))); U(&h,cap2(q,a,b,r2*.42f,r2*.24f),ZSKIN); } }
  if(A&A_TWOHEAD){ v3 a=V(tw*1.15f,5.0f,1.2f),b=V(tw*1.7f,3.0f,4.8f),c=V(tw*1.2f,1.8f,8.4f); U(&h,mn(cap2(q,a,b,1.7f,1.4f),cap2(q,b,c,1.4f,.9f))*.85f,ZSKIN); U(&h,ell(sub(q,c),1.3f,1.1f,1.4f),ZSKIN); }
  // head
  for(int hd=0;hd<((A&A_TWOHEAD)?2:1);hd++){ float hr=Z.head*(hd?.78f:1); v3 c=V(hd?-tw*1.02f:(A&A_TWOHEAD?1.0f:0),11.2f-(hd?1.3f:0)-(1-Z.head)*2.6f,1.5f); if(A&A_CROUCH) c=V(0,9.6f,3.0f); U(&h,cap(q,V(c.x*.8f,7.6f,.3f),c,1.6f*mix(1,g,.5f)),ZSKIN);
    v3 e=mul(sub(q,c),1/hr); e=rz(e,.13f+.07f*sw+(hd?-.35f:0)); e=rx(e,-Z.hunch*.75f-((A&A_SCREAM)?.35f:0)); float hs=hr;
    if(A&A_VISOR){ U(&h,ell(e,4.6f,4.8f,4.6f)*hs*.9f,ZSHIRT); float f=mx(ell(sub(e,V(0,.3f,.9f)),3.7f,3.0f,4.3f),-(e.z-1.4f)); U(&h,f*hs*.8f,ZGLOW); U(&h,cylz(sub(e,V(0,-2.9f,4.2f)),1.1f,.9f)*hs,ZX1); continue; }
    float sk=ell(e,3.75f,4.15f,3.85f); sk=smin(sk,ell(sub(e,V(0,-2.3f,1.0f)),2.5f,2.3f,2.6f),1.1f); // skull and jaw
    sk=mx(sk,-(ell(sub(e,V(-1.55f,.45f,3.7f)),1.18f,1.0f,1.1f))); sk=mx(sk,-(ell(sub(e,V(1.55f,.45f,3.7f)),1.18f,1.0f,1.1f)));
    float mo=(A&A_SCREAM)?1.9f:1.0f; float maw=ell(sub(e,V(.1f,-2.4f-.3f*mo,3.4f)),1.55f,.75f*mo+.25f,1.5f); sk=mx(sk,-maw); U(&h,sk*hs*.85f,ZSKIN); U(&h,ell(sub(e,V(.1f,-2.4f-.3f*mo,2.6f)),1.8f,.9f*mo+.2f,1.2f)*hs,ZMAW);
    for(int k=-1;k<2;k++) U(&h,rbox(sub(e,V(.1f+k*.75f,-1.75f+(.05f*k),3.55f)),.28f,.36f,.2f,.08f)*hs,ZTOOTH);
    U(&h,(len(sub(e,V(-1.55f,.45f,2.95f)))-.72f)*hs,ZEYE); U(&h,(len(sub(e,V(1.55f,.45f,2.95f)))-.86f)*hs,ZEYE); U(&h,cap2(e,V(0,.2f,3.6f),V(0,-.8f,4.15f),.35f,.5f)*hs,ZSKIN); for(int k=-1;k<2;k+=2) U(&h,ell(sub(e,V(k*3.7f,-.1f,-.1f)),.55f,1.05f,.8f)*hs,ZSKIN);
    if(Z.hairy&&!(A&(A_HELM|A_HAT))&&!hd){ float n=vn(mul(e,1.3f)); float hh=mx(ell(sub(e,V(0,.35f,-.4f)),4.15f,4.35f,4.15f)-.55f*n, -(e.y-((A&A_LONGHAIR)?1.5f:2.5f)+.45f*e.z-1.2f*n)); if(A&A_LONGHAIR) hh=mn(hh,mx(ell(sub(e,V(0,-2.0f,-1.0f)),4.3f+.5f*n,7.2f,3.4f),mx(e.z-1.6f,mx(e.y-2,-7.5f+2*n-e.y)))); else hh=mx(hh,-(vn(V(e.x*.7f+4,e.y*.7f,e.z*.7f))-.36f)*3); U(&h,hh*hs*.6f,ZHAIR); }
    if(A&A_HELM){ float d=mx(ell(sub(e,V(0,.9f,-.1f)),4.75f,4.3f,4.9f),-(e.y-.9f-.12f*e.z)); d=mn(d,mx(ell(sub(e,V(0,.9f,.2f)),5.5f,1.2f,5.7f),fabsf(e.y-1.0f-.12f*e.z)-.35f)); U(&h,d*hs*.8f,ZX1); U(&h,mx(fabsf(ell(e,4.0f,4.4f,4.1f))-.2f,mx(fabsf(e.z-.6f)-.3f,e.y-1))*hs,ZX2); if(A&A_SPIKE){ float m=mx(ell(sub(e,V(0,-1.3f,.9f)),3.9f,3.2f,4.0f),-(e.z-1.6f)); for(int k=-2;k<3;k++) m=mx(m,-(rbox(sub(e,V(k*1.1f,-1.8f,5)),.26f,1.3f,2,.1f))); U(&h,m*hs*.8f,ZX1);} }
    if(A&A_HAT){ U(&h,cyl(sub(e,V(0,2.3f,0)),6.6f,.32f)*hs,ZX1); U(&h,cyl(sub(e,V(0,5.0f,0)),3.9f-.12f*(e.y-2.3f),2.8f)*hs*.9f,ZX1); U(&h,cyl(sub(e,V(0,2.95f,0)),4.05f,.5f)*hs,ZX2); } }
  if(A&A_SAC){ U(&h,ell(sub(q,V(0,8.9f,3.4f)),2.3f+.15f*sw,1.9f,1.9f),ZGLOW); U(&h,cap2(q,V(.2f,8.0f,6.0f),V(.2f,6.0f+.5f*sw,6.3f),.45f,.15f),ZGLOW); }
  if(A&A_TANK){ for(int k=-1;k<2;k+=2) U(&h,cap(q,V(k*1.7f,3.0f,-td-1.7f),V(k*1.7f,8.2f,-td-1.7f),1.55f),k<0?ZX1:ZGLOW); U(&h,cap(q,V(-1.7f,9.6f,-td-1.7f),V(1.7f,9.6f,-td-1.7f),.45f),ZX2); }
  if(A&A_ANT){ U(&h,rbox(sub(q,V(0,6.0f,-td-1.9f)),2.9f,3.6f,1.6f,.4f),ZX1); U(&h,cap(q,V(-1.8f,9,-td-2),V(-3.0f,20.5f,-td-2.6f),.26f),ZX2); U(&h,cap(q,V(1.6f,9,-td-2),V(2.4f,15.5f,-td-2.4f),.24f),ZX2); U(&h,len(sub(q,V(-3.0f,20.8f,-td-2.6f)))-.95f,ZGLOW); for(int k=0;k<3;k++) U(&h,cap(q,V(-2.4f-1.5f+k*.1f,15.5f+k*1.6f,-td-2.4f),V(-2.4f+1.4f+k*.1f,15.5f+k*1.6f,-td-2.4f),.2f),ZX2); }
  if(A&A_ICE) for(int i=0;i<9;i++){ float a=i*2.4f; v3 b=V(cosf(a)*(tw*.9f)*(i%2?1:.6f),6.6f+2.2f*h1(i,1,3),sinf(a)*td-.6f); v3 d=norm(V(cosf(a)*.6f,1.0f,sinf(a)*.4f-.35f)); U(&h,cap2(q,b,add(b,mul(d,2.4f+2.6f*h1(i,2,3))),.85f,.05f)*.8f,ZICE); }
  if(A&A_EGGS) for(int i=0;i<11;i++){ float a=i*1.35f; float yy=.2f+4.4f*h1(i,1,8); v3 b=V(cosf(a)*(2.6f+1.4f*Z.belly),yy,1.2f+.9f*Z.belly+sinf(a)*(1.6f+1.4f*Z.belly)); U(&h,(len(sub(q,b))-(1.0f+.7f*h1(i,2,8)))*.9f,ZGLOW); }
  if(A&A_SHIELD){ v3 z=sub(q,V(-.6f,3.6f,8.6f)); z=ry(z,-.12f); float b=rbox(V(z.x,z.y,z.z+.06f*z.x*z.x*.35f),5.0f,8.6f,.5f,.4f); U(&h,b*.8f,fabsf(z.y-3.6f)<1.5f&&fabsf(z.x)<3.2f?GLASS:(fabsf(z.y)<1.1f?ZTOOTH:ZX1)); }
  if(A&A_SPADE){ v3 a=V(-tw*.8f-.6f,13.5f,4.0f),b=V(-tw*.8f-.2f,-7.0f,8.4f); U(&h,cap(q,a,b,.42f),WOOD); v3 z=sub(q,b); U(&h,rbox(rx(z,-.2f),1.9f,2.6f,.35f,.3f),STEEL); U(&h,cap(q,add(a,V(-1.3f,0,0)),add(a,V(1.3f,0,0)),.45f),WOOD); v3 l=V(tw+1.6f,1.2f,6.6f); U(&h,cyl(sub(q,l),1.15f,1.4f),ZGLOW); U(&h,cyl(sub(q,add(l,V(0,1.8f,0))),1.35f,.35f),ZX2); U(&h,cyl(sub(q,add(l,V(0,-1.7f,0))),1.35f,.3f),ZX2); }
  if(A&A_KING){
    for(int i=0;i<7;i++){ float y=9.6f-1.5f*i, L=(i<2?4.2f:i<4?5.0f:3.4f); for(int k=-1;k<2;k+=2){ v3 b=V(k*(1.3f+.35f*i),y,-td*.8f); v3 d=norm(V(k*(.55f+.05f*i),.62f-.12f*i,-1.0f)); v3 m=add(b,mul(d,L*.6f)); U(&h,mn(cap2(q,b,m,1.05f,.7f),cap2(q,m,add(m,mul(norm(V(d.x*.7f,d.y+.75f,d.z*.6f)),L*.6f)),.7f,.05f))*.8f,ZTOOTH); } }
    for(int k=-1;k<2;k+=2) for(int j=0;j<3;j++){ v3 b=V(k*(tw*1.06f+.5f*j),8.6f-1.0f*j,-.6f+.9f*j); U(&h,cap2(q,b,add(b,V(k*(3.0f+.4f*j),3.9f-1.5f*j,-.8f)),1.15f,.06f)*.8f,ZTOOTH); }
    U(&h,ell(sub(q,V(.2f,5.6f,td*.93f)),2.5f+.12f*sinf(Zph*2),2.1f,.9f),ZGLOW); for(int k=-1;k<2;k++){ v3 a=V(-3.1f,5.6f+k*1.35f,td+.25f),b=V(3.3f,5.4f+k*1.55f,td+.25f),m=V(.1f,5.6f+k*1.5f,td+1.15f); U(&h,mn(cap(q,a,m,.42f),cap(q,m,b,.42f)),ZTOOTH); }
    for(int i=0;i<13;i++){ float t=i/12.f; v3 c=V(mix(-tw*1.02f,tw*.92f,t),mix(8.2f,1.0f,t)-1.0f*sinf(t*PI),td*(.55f+.75f*sinf(t*PI))+.5f); float d=(i&1)?mx(fabsf(len(V((q.x-c.x)*.75f,q.y-c.y,0))-.8f)-.26f,fabsf(q.z-c.z)-.3f):mx(fabsf(len(V(0,q.y-c.y,q.z-c.z))-.75f)-.26f,fabsf(q.x-c.x)-.35f); U(&h,d*.8f,ZX1); }
    // the right arm is a club of fused bone and rebar
    { float sw2=sinf(ph); v3 a=V(tw*1.14f,7.1f,0),b=V(tw+2.6f,4.6f+.3f*sw2,3.2f),c=V(tw+1.8f,1.2f+.9f*sw2,8.2f); U(&h,smin(cap2(q,a,b,2.7f,2.5f),cap2(q,b,c,2.5f,3.3f),1.0f)*.85f,ZSKIN); for(int i=0;i<7;i++){ float f=i*.9f; v3 o=add(c,V(cosf(f)*2.2f,sinf(f)*2.2f,.6f*(i%3))); U(&h,cap2(q,o,add(o,V(cosf(f)*2.4f,sinf(f)*2.4f,1.2f)),.8f,.06f)*.8f,i%2?ZTOOTH:ZX1); } }
    { float hr=Z.head; v3 c=V(0,11.2f-(1-Z.head)*2.6f,1.5f); v3 e=mul(sub(q,c),1/hr); e=rz(e,.13f+.07f*sw); e=rx(e,-Z.hunch*.75f); for(int i=0;i<9;i++){ float a=i*2*PI/9; float L=4.4f+2.2f*h1(i,3,21); v3 b=V(cosf(a)*3.7f,2.1f,sinf(a)*3.7f), t=V(cosf(a+.12f)*(4.6f+h1(i,4,21)),2.1f+L,sinf(a+.12f)*(4.4f+h1(i,4,21))); U(&h,cap2(e,b,t,.62f,.22f)*hr*.85f,ZX1); } U(&h,mx(fabsf(len(V(e.x,0,e.z))-4.0f)-.35f,fabsf(e.y-2.2f)-.75f)*hr*.8f,ZX1); for(int k=-1;k<2;k+=2){ v3 b=V(k*2.0f,-3.0f,3.0f); U(&h,cap2(e,b,V(k*3.3f,-.6f,5.4f),.62f,.08f)*hr,ZTOOTH); } } }
  h.d*=s; return h; }

// ---------- his crown on a post, in the base
static hit sc_crown(v3 p){ hit h={1e9,0}; Z.x1=RGB(104,100,96); Z.acc=A_EMBER; Z.glow=RGB(255,110,24); Z.s=1;
  U(&h,rbox(sub(p,V(0,9,0)),1.15f,10,1.15f,.3f),WOOD); U(&h,rbox(rz(sub(p,V(0,15.5f,.2f)),.06f),5.6f,.95f,.8f,.25f),PLANK);
  for(int i=0;i<9;i++){ float a=i*.698f; float r=3.6f+1.6f*h1(i,2,40); U(&h,ell(sub(p,V(cosf(a)*r,.9f,sinf(a)*r)),1.9f+h1(i,3,40),1.3f+.8f*h1(i,4,40),1.7f),STONE); }
  for(int k=-1;k<2;k+=2){ v3 b=V(k*3.4f,1.2f,2.6f); U(&h,cap2(p,b,V(k*6.6f,4.8f,3.6f),1.05f,.6f)*.9f,ZTOOTH); U(&h,cap2(p,V(k*6.6f,4.8f,3.6f),V(k*6.9f,9.2f,3.0f),.6f,.05f)*.9f,ZTOOTH); }
  v3 e=sub(p,V(.2f,20.2f,0)); e=rz(e,.16f); e=rx(e,.10f);
  U(&h,mx(fabsf(len(V(e.x,0,e.z))-4.6f)-.42f,fabsf(e.y)-1.0f)*.8f,STEEL); for(int i=0;i<9;i++){ float a=i*2*PI/9; float L=4.8f+2.6f*h1(i,3,21); v3 b=V(cosf(a)*4.4f,.4f,sinf(a)*4.4f), t=V(cosf(a+.12f)*(5.5f+h1(i,4,21)),L,sinf(a+.12f)*(5.3f+h1(i,4,21))); U(&h,cap2(e,b,t,.72f,.24f)*.85f,STEEL); }
  for(int i=0;i<12;i++){ float t=i/11.f; v3 c=V(mix(-5.0f,5.0f,t),14.4f-3.4f*sinf(t*PI),1.4f); float d=(i&1)?mx(fabsf(len(V((p.x-c.x)*.75f,p.y-c.y,0))-.7f)-.24f,fabsf(p.z-c.z)-.28f):mx(fabsf(len(V(0,p.y-c.y,p.z-c.z))-.66f)-.24f,fabsf(p.x-c.x)-.33f); U(&h,d*.8f,PLATEM); }
  return h; }

// ---------- patrol bike: rider and gunner, driving along +x. VAR = plating (0/1)
static float wheel(v3 p, float r){ float d=sqrtf(p.x*p.x+p.y*p.y)-r; return len(V(d,p.z*.9f,0))-.95f; }
static void man(hit*h, v3 p, int gun){ // sitting, facing +x
  U(h,ell(sub(p,V(0,4.6f,0)),2.5f,3.9f,2.9f),OLIVE); U(h,len(sub(p,V(.7f,9.9f,0)))-2.45f,ZSKIN); { v3 e=sub(p,V(.4f,10.5f,0)); U(h,mx(ell(e,3.0f,2.7f,3.0f),-(e.y+.2f)),OLIVE); U(h,mx(ell(e,3.5f,.8f,3.4f),fabsf(e.y)-.35f),OLIVE);} U(h,mx(fabsf(ell(sub(p,V(1.4f,10.0f,0)),1.9f,.8f,2.2f))-.25f,-(p.x-1.2f)),GLASS);
  for(int k=-1;k<2;k+=2){ v3 a=V(.4f,7.2f,k*2.7f), b=gun?V(3.2f,5.6f,k*2.4f):V(3.0f,5.2f,k*3.3f), c=gun?V(5.6f,6.4f,k*.9f):V(6.2f,5.6f,k*2.6f); U(h,mn(cap(p,a,b,1.05f),cap(p,b,c,.9f)),OLIVE); U(h,len(sub(p,c))-1.0f,ZSKIN); if(!gun){ v3 q=V(1.6f,1.6f,k*2.2f), r=V(5.2f,1.2f,k*2.6f), t=V(4.0f,-3.6f,k*2.6f); U(h,mn(cap(p,q,r,1.4f),cap(p,r,t,1.15f)),DIRT); U(h,ell(sub(p,add(t,V(.7f,-.4f,0))),1.7f,.8f,.9f),RUBBER);} } }
static hit sc_moto(v3 p){ hit h={1e9,0}; Z.skin=RGB(206,160,126); Z.acc=A_VISOR; Z.s=1; v3 q=p;
  for(int k=0;k<2;k++){ v3 w=sub(q,V(k?9.4f:-8.8f,4.6f,0)); U(&h,wheel(w,3.7f),RUBBER); U(&h,cylz(w,1.1f,1.2f),STEEL); for(int j=0;j<4;j++){ float a=j*PI/4; v3 d=V(cosf(a)*3.2f,sinf(a)*3.2f,0); U(&h,cap(w,mul(d,-1),d,.16f),STEEL);} U(&h,mx(fabsf(len(V(w.x,w.y,0))-5.0f)-.25f,mx(fabsf(w.z)-1.4f,-(w.y-.8f))),OLIVE); }
  U(&h,rbox(sub(q,V(.2f,5.0f,0)),3.6f,2.3f,1.9f,.6f),STEEL); U(&h,cyl(sub(q,V(1.2f,7.0f,1.9f)),1.2f,1.2f),STEEL); U(&h,cap2(q,V(-3.6f,9.4f,0),V(4.4f,10.0f,0),1.9f,2.3f),OLIVE); U(&h,ell(sub(q,V(-5.2f,9.6f,0)),2.9f,1.0f,2.1f),RUBBER); U(&h,cap(q,V(8.9f,4.6f,1.3f),V(5.6f,12.6f,1.0f),.42f),STEEL); U(&h,cap(q,V(8.9f,4.6f,-1.3f),V(5.6f,12.6f,-1.0f),.42f),STEEL); U(&h,cap(q,V(5.0f,13.0f,-3.4f),V(5.0f,13.0f,3.4f),.35f),RUBBER); U(&h,len(sub(q,V(8.0f,11.2f,0)))-1.45f,STEEL); U(&h,len(sub(q,V(8.9f,11.1f,0)))-1.05f,LIT); U(&h,cap(q,V(-2,3.0f,2.0f),V(-11,3.4f,2.2f),.55f),RUST);
  man(&h,sub(q,V(-3.6f,9.4f,0)),0);
  // sidecar on the far side
  { v3 s=sub(q,V(1.2f,0,-8.6f)); U(&h,wheel(sub(s,V(-2.6f,3.6f,-4.4f)),2.8f),RUBBER); U(&h,cylz(sub(s,V(-2.6f,3.6f,-4.4f)),.9f,1.2f),STEEL); float tub=ell(sub(s,V(.6f,5.6f,0)),9.0f,3.9f,3.9f); float in=ell(sub(s,V(-1.2f,8.8f,0)),4.6f,3.6f,3.0f); U(&h,mx(tub,mx(-in,s.y-8.4f)),OLIVE); U(&h,cap(q,V(-3,3.4f,-1),V(-3,3.8f,-7),.5f),STEEL); U(&h,cap(q,V(4,4.4f,-1),V(4,4.6f,-6.5f),.5f),STEEL); man(&h,sub(s,V(-2.0f,5.6f,0)),1);
    if(VAR){ U(&h,rbox(rz(sub(s,V(8.2f,8.6f,0)),.35f),.4f,3.4f,4.0f,.2f),METAL); U(&h,rbox(sub(s,V(1.0f,6.2f,4.2f)),5.0f,1.9f,.35f,.2f),METAL); } U(&h,rbox(sub(s,V(-8.2f,7.4f,0)),1.6f,1.6f,2.4f,.4f),CANVAS); }
  return h; }

// ---------- patrol bike with a sidecar, driving along +x, sidecar on the driver's left (-z).
// VAR: 1 = plating, bits 1-2 = wheel turn, bit 3 = only what stands nearer than the gunner. Pivot between the wheels.
#define BSEAT_X (-1.0f)
#define BSEAT_Z (-10.2f)
static float Bspin; static float Bgz; static int Bfront;
static void bwheel(hit*h, v3 w, float R, float ph){
  float r=sqrtf(w.x*w.x+w.y*w.y); if(fabsf(w.z)>3||r>R+3){ U(h,mx(fabsf(w.z)-1.2f,r-R-.6f),TREAD); return; }
  float a=atan2f(w.y,w.x)+ph; float kn=.22f*ss(.30f,.62f,fabsf(fract(a*14/(2*PI)+(w.z>0?.25f:0))-.5f)*2);
  float t=len(V(r-(R-1.05f),w.z*.92f,0))-1.12f-kn*ss(R-1.4f,R-.6f,r); U(h,t*.85f,TREAD);
  U(h,len(V(r-(R-2.25f),w.z*.8f,0))-.38f,STEEL); U(h,cylz(w,.95f,1.05f),STEEL); U(h,cylz(w,.55f,1.5f),DARK);
  if(r<R-1.6f) for(int j=0;j<4;j++){ float b=j*PI/4-ph; v3 d=V(cosf(b)*(R-2.2f),sinf(b)*(R-2.2f),0); U(h,cap(w,mul(d,-1),d,.17f),STEEL); } }
static void fender(hit*h, v3 w, float R, float wd, float a0, float a1){ // a sheet over the tyre from angle a0 to a1
  float r=sqrtf(w.x*w.x+w.y*w.y), a=atan2f(w.y,w.x); float d=mx(fabsf(r-(R+.75f)-.05f*w.z*w.z*-.6f)-.24f,fabsf(w.z)-wd); float c=(a0+a1)*.5f, hw=(a1-a0)*.5f; float da=(fabsf(a-c)-hw)*R; U(h,mx(d,da)*.8f,OLIVE); }
static void rider(hit*h, v3 p){ // sits astride, hands on the bar. p: hip point
  if(len(sub(p,V(1,5,0)))>15){ U(h,len(sub(p,V(1,5,0)))-13,CAMO); return; }
  v3 q=rz(p,.13f); // leans into the wind
  float tor=ell(sub(q,V(0,3.9f,0)),2.7f,4.1f,3.2f); tor=smin(tor,ell(sub(q,V(.1f,6.0f,0)),2.6f,1.9f,3.7f),1.0f); U(h,tor*.9f,CAMO);
  U(h,mx(fabsf(tor-.12f)-.22f,fabsf(q.y-1.5f)-.55f)*.8f,LEATHER); U(h,mx(fabsf(tor-.1f)-.2f,fabsf(q.z*.8f+q.y*.62f-3.2f)-.45f)*.8f,LEATHER);
  U(h,rbox(sub(q,V(-3.2f,4.6f,0)),1.25f,2.3f,2.1f,.6f),CANVAS); U(h,cap(q,V(-3.3f,7.3f,-2),V(-3.3f,7.3f,2),.85f),OLIVE);
  // head: big, like the rest of the squad
  v3 e=rz(sub(q,V(.7f,11.0f,0)),-.42f); float hd=ell(e,3.0f,3.25f,2.9f); hd=smin(hd,ell(sub(e,V(.9f,-1.9f,0)),2.2f,1.5f,2.0f),.7f); U(h,hd,FACE); U(h,ell(sub(e,V(3.15f,-.75f,0)),.75f,.8f,.62f),FACE); U(h,cap(e,V(-.4f,-2.6f,0),V(-.9f,-4.6f,0),1.5f),FACE);
  for(int k=-1;k<2;k+=2) U(h,ell(sub(e,V(-.1f,-.7f,k*2.85f)),.75f,1.0f,.45f),FACE);
  { float hl=mx(ell(sub(e,V(-.2f,.7f,0)),4.0f,3.75f,3.8f),-(e.y-.95f+.16f*e.x*-1)); hl=mn(hl,mx(ell(sub(e,V(.1f,1.1f,0)),4.55f,1.5f,4.2f),fabsf(e.y-1.0f-.16f*e.x)-.28f)); U(h,hl*.85f,CAMO); U(h,mx(fabsf(ell(sub(e,V(-.2f,.7f,0)),4.0f,3.75f,3.8f)-.12f)-.16f,fabsf(e.y-2.0f-.16f*e.x)-.40f)*.8f,LEATHER); }
  for(int k=-1;k<2;k+=2){ v3 g=sub(e,V(2.75f,.12f,k*1.15f)); U(h,ell(g,.62f,.95f,1.1f),LEATHER); U(h,ell(sub(g,V(.32f,0,0)),.5f,.66f,.78f),LENS); } U(h,mx(fabsf(hd-.12f)-.18f,fabsf(e.y-.12f)-.36f)*.8f,LEATHER); U(h,cap(e,V(2.95f,-2.15f,-.75f),V(2.95f,-2.15f,.75f),.24f),ZMAW);
  // scarf, its tail in the wind
  U(h,(len(V(sqrtf((q.x-.2f)*(q.x-.2f)+q.z*q.z)-2.0f,(q.y-7.9f)*1.1f,0))-.8f)*.9f,SCARF); { float w=.55f*sinf(q.x*1.1f+Bspin*6); U(h,rbox(sub(q,V(-4.6f,8.4f+w*.6f+.12f*(q.x+4),1.2f+w)),2.8f,.75f,.28f,.2f)*.75f,SCARF); }
  for(int k=-1;k<2;k+=2){ v3 a=V(.5f,8.0f,k*3.4f), b=V(4.4f,5.9f,k*4.9f), c=V(8.4f,5.7f,k*4.0f); U(h,ell(sub(p,a),1.75f,1.7f,1.6f),CAMO); U(h,mn(cap2(p,a,b,1.5f,1.3f),cap2(p,b,V(7.4f,5.75f,k*4.2f),1.3f,1.05f)),CAMO); U(h,cap2(p,V(6.6f,5.8f,k*4.4f),V(7.5f,5.75f,k*4.2f),1.25f,1.3f),GLOVE); U(h,ell(sub(p,c),1.25f,1.15f,1.35f),GLOVE);
    v3 q1=V(.4f,.4f,k*2.0f), r=V(5.6f,-.4f,k*3.3f), t=V(3.4f,-5.6f,k*3.5f); U(h,mn(cap2(p,q1,r,2.0f,1.6f),cap2(p,r,t,1.55f,1.2f)),CAMO); U(h,cap2(p,V(4.1f,-4.1f,k*3.45f),V(3.3f,-6.0f,k*3.5f),1.4f,1.3f),LEATHER); U(h,mx(ell(sub(p,V(4.2f,-6.8f,k*3.5f)),2.3f,1.15f,1.15f),-(p.y+7.6f)),LEATHER); } }
static hit sc_bike(v3 p0){ hit h={1e9,0}; int war=(VAR>>4)&1, pl=(VAR&1)&&!war; Bspin=((VAR>>1)&3)*(PI/12); Bfront=(VAR>>3)&1; float ph=Bspin;
  v3 q=V(p0.x,p0.y,p0.z-5.0f); // pivot halfway between bike and sidecar
  { float b=box(sub(q,V(war?1.5f:-.5f,11,-6)),war?20:18,13,13); if(b>6){ h.d=b-1; return h; } }
  float R=4.5f;
  bwheel(&h,sub(q,V(-9.4f,R,0)),R,ph); 
  // front end: fork, turned bar, fender, headlamp
  bwheel(&h,sub(q,V(10.2f,R,0)),R,ph); fender(&h,sub(q,V(10.2f,R,0)),R,1.55f,.35f,2.75f); fender(&h,sub(q,V(-9.4f,R,0)),R,1.75f,.25f,2.95f);
  for(int k=-1;k<2;k+=2){ U(&h,cap(q,V(10.2f,4.5f,k*1.7f),V(6.4f,13.0f,k*1.5f),.5f),STEEL); U(&h,cap(q,V(9.2f,6.8f,k*1.7f),V(7.8f,9.9f,k*1.6f),.85f),OLIVE); }
  U(&h,cap(q,V(5.6f,14.6f,-3.6f),V(5.9f,14.3f,3.6f),.4f),STEEL); U(&h,cap(q,V(5.0f,14.7f,-5.4f),V(5.6f,14.6f,-3.4f),.5f),RUBBER); U(&h,cap(q,V(5.0f,14.7f,5.4f),V(5.6f,14.6f,3.4f),.5f),RUBBER);
  U(&h,cap2(q,V(6.8f,12.2f,0),V(8.8f,12.0f,0),1.5f,1.95f),OLIVE); U(&h,cylx(sub(q,V(9.6f,11.95f,0)),1.9f,.55f),STEEL); U(&h,cylx(sub(q,V(10.0f,11.95f,0)),1.45f,.5f),LIT);
  // frame, flat twin, tank, seats, pipes
  U(&h,cap(q,V(6.2f,11.8f,0),V(3.2f,3.0f,0),.6f),OLIVE); U(&h,cap(q,V(3.2f,3.0f,0),V(-5.0f,3.2f,0),.6f),OLIVE); U(&h,cap(q,V(-9.4f,4.5f,1.9f),V(-3.4f,9.8f,1.4f),.5f),OLIVE); U(&h,cap(q,V(-9.4f,4.5f,-1.9f),V(-3.4f,9.8f,-1.4f),.5f),OLIVE);
  U(&h,rbox(sub(q,V(.6f,5.0f,0)),3.4f,2.5f,2.0f,.7f),STEEL); for(int k=-1;k<2;k+=2){ v3 c=sub(q,V(1.9f,5.2f,k*3.6f)); float fin=.28f*(fract(c.z*1.15f)<.5f?1:0); U(&h,(cylz(c,1.75f,1.7f)-fin*.6f)*.75f,METAL); U(&h,cylz(sub(c,V(0,0,k*2.0f)),1.4f,.35f),STEEL); }
  { float t=ell(sub(q,V(2.0f,10.7f,0)),5.0f,2.35f,2.5f); t=mx(t,-(q.y-8.9f)); U(&h,t*.9f,OLIVE); U(&h,ell(sub(q,V(1.0f,10.4f,2.3f)),2.2f,1.1f,.45f),RUBBER); U(&h,ell(sub(q,V(1.0f,10.4f,-2.3f)),2.2f,1.1f,.45f),RUBBER); U(&h,cyl(sub(q,V(3.0f,13.0f,0)),.7f,.3f),STEEL); }
  U(&h,ell(sub(q,V(-4.4f,10.0f,0)),2.9f,.95f,2.3f),LEATHER); U(&h,cap(q,V(-6.0f,8.8f,0),V(-4,9.4f,0),.6f),STEEL);
  U(&h,rbox(sub(q,V(-9.6f,10.7f,0)),2.6f,.35f,1.9f,.2f),STEEL); U(&h,cap(q,V(-9.8f,12.0f,-1.7f),V(-9.8f,12.0f,1.7f),1.25f),CANVAS); U(&h,mx(fabsf(cap(q,V(-9.8f,12.0f,-1.7f),V(-9.8f,12.0f,1.7f),1.3f)-.1f)-.18f,fabsf(fabsf(q.z)-1.0f)-.3f),LEATHER);
  U(&h,rbox(sub(q,V(-7.6f,7.0f,3.0f)),2.1f,1.9f,.95f,.5f),LEATHER); U(&h,rbox(sub(q,V(-7.6f,7.9f,3.5f)),2.2f,.9f,.6f,.3f),LEATHER);
  U(&h,mn(cap(q,V(3.8f,4.6f,3.2f),V(1.0f,2.4f,2.7f),.55f),cap2(q,V(1.0f,2.4f,2.7f),V(-12.6f,3.6f,2.9f),.62f,.95f)),STEEL); U(&h,rbox(sub(q,V(-14.0f,7.6f,0)),.25f,1.3f,1.5f,.1f),BONE); U(&h,len(sub(q,V(-13.7f,9.4f,0)))-.75f,TAIL);
  rider(&h,sub(q,V(-3.9f,10.6f,0)));
  // sidecar
  { v3 s=sub(q,V(0,0,BSEAT_Z)); bwheel(&h,sub(s,V(-2.4f,3.9f,-5.6f)),3.9f,ph); fender(&h,sub(s,V(-2.4f,3.9f,-5.6f)),3.9f,1.65f,.05f,3.1f);
    v3 b=sub(s,V(.4f,6.2f,0)); float nose=1-.42f*ss(2,11,b.x)-.18f*ss(-5,-10,b.x); float tub=rbox(V(b.x,b.y-(b.x>3?-.0f:0),b.z/nose),9.6f,3.3f,4.5f,2.6f)*.72f; tub=mx(tub,-(b.y+3.1f-.32f*mx(0,b.x-3))); float in=ell(V(b.x+1.5f,b.y-3.4f,b.z),5.0f,4.6f,3.75f); U(&h,mx(tub,-in),OLIVE);
    float rim=len(V(ell(V(b.x+1.5f,0,b.z),4.95f,1,3.7f),b.y-3.15f,0))-.42f; U(&h,rim*.9f,LEATHER); U(&h,mx(ell(V(b.x+1.5f,b.y-3.4f,b.z),4.7f,4.3f,3.5f),b.y+1.2f),DARK);
    U(&h,cap(q,V(-3.4f,3.6f,-1),V(-3.4f,3.9f,-13.5f),.55f),STEEL); U(&h,cap(q,V(4.8f,4.0f,-1),V(4.8f,4.4f,-7.0f),.55f),STEEL); U(&h,cap(q,V(-6.0f,9.0f,-1),V(-6.0f,7.6f,-6.6f),.45f),STEEL);
    { v3 w=sub(s,V(-11.0f,7.4f,0)); float r=sqrtf(w.y*w.y+w.z*w.z); U(&h,len(V(r-2.9f,w.x,0))-1.15f,TREAD); U(&h,cylx(w,2.0f,.4f),OLIVE); U(&h,cylx(w,.7f,.9f),STEEL); }
    U(&h,rbox(sub(s,V(4.6f,10.2f,0)),2.0f,1.0f,1.7f,.25f),CANVAS); U(&h,mx(fabsf(rbox(sub(s,V(4.6f,10.2f,0)),2.0f,1.0f,1.7f,.25f)-.05f)-.14f,fabsf(s.x-4.6f)-.35f),LEATHER);
    { v3 j=sub(s,V(-6.9f,8.6f,-4.7f)); U(&h,rbox(j,1.7f,2.2f,.85f,.35f),RED); U(&h,mx(fabsf(rbox(j,1.7f,2.2f,.85f,.35f)-.05f)-.12f,fabsf(j.y)-.3f),LEATHER); }
    U(&h,len(V(s.x-9.9f,s.y-7.6f,s.z))-.85f,LIT);
    if(pl){ { v3 g=rz(sub(s,V(8.0f,10.6f,0)),.32f); float d=rbox(g,.38f,3.2f,4.4f,.25f); U(&h,d,PLATEM); for(int j=-1;j<2;j+=2) for(int k=-1;k<2;k+=2) U(&h,len(sub(g,V(.45f,j*2.3f,k*3.4f)))-.42f,STEEL); }
      U(&h,rbox(sub(s,V(-1.0f,6.9f,5.1f)),5.4f,2.3f,.35f,.2f),PLATEM); U(&h,rbox(sub(s,V(3.2f,6.9f,-5.0f)),2.6f,2.3f,.35f,.2f),PLATEM);
      for(int k=-1;k<2;k+=2){ v3 g=sub(q,V(5.4f,6.8f,k*4.6f)); g=ry(g,k*.35f); U(&h,rbox(rz(g,.18f),.32f,3.2f,1.7f,.2f),PLATEM); } } }
  if(war){ // stage IV: a ram in front of wheel and sidecar, a high shield with a slit, plates bolted all round
    v3 s=sub(q,V(0,0,BSEAT_Z));
    for(int k=-1;k<2;k+=2){ v3 g=sub(q,V(16.7f,3.5f,-5.4f+k*4.7f)); g=ry(g,-k*.30f); v3 u=rz(g,-.22f); float d=rbox(u,.45f,2.9f,5.1f,.2f); U(&h,d*.9f,RUST); U(&h,rbox(sub(u,V(.1f,2.7f,0)),.75f,.42f,5.1f,.15f),PLATEM); U(&h,rbox(sub(u,V(.1f,-2.6f,0)),.8f,.45f,5.1f,.15f),STEEL);
      for(int j=-1;j<2;j+=2) U(&h,len(sub(u,V(.5f,.2f,j*2.9f)))-.5f,STEEL); }
    U(&h,cap2(q,V(17.6f,3.0f,-5.4f),V(20.6f,2.4f,-5.4f),1.25f,.45f),STEEL); U(&h,cap2(q,V(16.2f,3.0f,2.6f),V(18.9f,2.4f,3.2f),1.15f,.45f),STEEL); U(&h,cap2(q,V(16.2f,3.0f,-13.4f),V(18.9f,2.4f,-14.0f),1.15f,.45f),STEEL);
    U(&h,cap(q,V(15.8f,3.4f,-1.8f),V(5.0f,4.2f,-1.8f),.6f),STEEL); U(&h,cap(q,V(15.8f,3.4f,-10.2f),V(8.0f,4.6f,-10.2f),.6f),STEEL);
    { v3 g=rz(sub(s,V(8.2f,11.6f,0)),.30f); float d=rbox(g,.42f,4.4f,4.9f,.25f); d=mx(d,-box(sub(g,V(0,1.7f,0)),2,.65f,2.6f)); d=mx(d,(fabsf(g.z)+g.y*.75f-6.9f)*.8f); U(&h,d,OLIVE); for(int j=-1;j<2;j+=2) for(int k=-1;k<2;k+=2) U(&h,len(sub(g,V(.5f,j*2.6f-.6f,k*3.7f)))-.45f,STEEL); U(&h,rbox(sub(g,V(.45f,-2.4f,1.6f)),.2f,1.4f,2.0f,.1f),RUST); }
    { float d=rbox(sub(s,V(-1.2f,6.6f,5.2f)),6.2f,2.8f,.38f,.2f); U(&h,d,PLATEM); U(&h,rbox(sub(s,V(-5.0f,6.8f,5.6f)),1.8f,2.2f,.25f,.1f),RUST); for(int i=0;i<4;i++) for(int j=-1;j<2;j+=2) U(&h,len(sub(s,V(-6.4f+i*3.5f,6.6f+j*2.1f,5.7f)))-.36f,STEEL); }
    { float d=rbox(sub(s,V(4.4f,6.6f,-5.0f)),3.6f,2.7f,.38f,.2f); U(&h,d,PLATEM); for(int i=0;i<3;i++) for(int j=-1;j<2;j+=2) U(&h,len(sub(s,V(1.9f+i*2.5f,6.6f+j*2.0f,-5.5f)))-.36f,STEEL); U(&h,rbox(sub(s,V(-8.6f,7.0f,-3.6f)),1.7f,2.0f,1.3f,.3f),OLIVE); }
    for(int k=-1;k<2;k+=2){ v3 g=sub(q,V(5.6f,7.0f,k*4.7f)); g=ry(g,k*.35f); v3 u=rz(g,.18f); U(&h,rbox(u,.36f,3.9f,2.0f,.2f),k>0?RUST:PLATEM); U(&h,len(sub(u,V(.5f,2.7f,0)))-.4f,STEEL); U(&h,len(sub(u,V(.5f,-2.7f,0)))-.4f,STEEL); }
    U(&h,rbox(sub(q,V(-11.6f,8.2f,3.6f)),1.9f,2.3f,.9f,.35f),OLIVE); U(&h,mx(fabsf(rbox(sub(q,V(-11.6f,8.2f,3.6f)),1.9f,2.3f,.9f,.35f)-.05f)-.13f,fabsf(q.y-8.2f)-.3f),LEATHER); }
  if(Bfront){ v3 w=ry(p0,G_yaw); h.d=mx(h.d,Bgz-w.z); }
  return h; }

// ---------- a coil of wire across the road, along x (yaw 90 for the other way). VAR: 0 barbed, 1 razor, 2 live
static float coil(v3 p, float R, float pitch, float th, float hand, float ph, float L, float barb, float *bl){
  float r=sqrtf(p.y*p.y+p.z*p.z); float ends=fabsf(p.x)-L; if(fabsf(r-R)>1.6f||ends>1.5f) return mx(fabsf(r-R)-1.0f,ends*.8f);
  float a=atan2f(p.y,p.z)*hand/(2*PI)+ph; float n=roundf(p.x/pitch-a); float dx=(p.x-pitch*(a+n))*.93f; float wob=.35f*sinf(n*2.4f+a*5); float d=sqrtf((r-R-wob)*(r-R-wob)+dx*dx)-th;
  float ar=fract((a+n)*barb); float s=fabsf(ar-.5f)*2; // 1 at a barb
  if(bl){ float w=ss(.70f,.92f,s); float b=sqrtf((r-R-wob)*(r-R-wob)*.35f+dx*dx)-th-.42f*w; *bl=(w>.05f?b:1e3f); } else d-=.34f*ss(.86f,.97f,s);
  return mx(d,ends)*.55f; }
static void xpost(hit*h, v3 p, int m, float s){ U(h,cap(p,V(-.4f,-.4f,-3.6f*s),V(.4f,8.4f*s,3.4f*s),.62f),m); U(h,cap(p,V(.4f,-.4f,3.6f*s),V(-.4f,8.4f*s,-3.4f*s),.62f),m); }
static hit sc_wire(v3 p){ hit h={1e9,0}; float L=17.5f; { float b=box(sub(p,V(0,5,0)),L+4,7,6); if(b>4){ h.d=b-1; return h; } }
  float R=3.5f; v3 c=sub(p,V(0,R+.25f,0)); float b1=1e3,b2=1e3; float *q1=VAR>=1?&b1:0,*q2=VAR>=1?&b2:0;
  float d=mn(coil(c,R,2.7f,.17f,1,0,L,5.31f,q1),coil(c,R*.96f,3.1f,.17f,-1,.37f,L,4.77f,q2)); U(&h,d,VAR>=1?STEEL:WIREM); if(VAR>=1) U(&h,mn(b1,b2)*.5f,BLADE);
  if(VAR==0){ xpost(&h,sub(p,V(-L+.6f,0,0)),WOOD,1); xpost(&h,sub(p,V(L-.6f,0,0)),WOOD,1); U(&h,cap(p,V(-L,4.0f,0),V(L,4.0f,0),.42f),WOOD); }
  else { for(int k=-1;k<2;k++){ v3 g=sub(p,V(k*(L-.8f),0,0)); if(k==0&&VAR==1){ xpost(&h,g,RUST,.92f); continue; } if(VAR==1){ xpost(&h,g,RUST,1); U(&h,cap(g,V(-3.0f,1.4f,0),V(3.0f,6.4f,0),.55f),RUST); }
      else { U(&h,cap(g,V(0,-.4f,0),V(0,11.0f,0),.62f),WOOD); for(int j=0;j<3;j++){ v3 z=sub(g,V(0,3.6f+j*3.0f,.95f)); U(&h,mn(ell(z,.85f,.62f,.85f),ell(sub(z,V(0,-.6f,.1f)),1.05f,.4f,1.0f)),CERAM); } } }
    if(VAR==2){ for(int j=0;j<3;j++){ float y=3.6f+j*3.0f; float sag=.7f*(1-ss(0,8.4f,fabsf(fabsf(p.x)-8.4f)))*1.0f; U(&h,cap(V(p.x,p.y+sag,p.z),V(-L,y,1.6f),V(L,y,1.6f),.2f)*.8f,COPPER); }
      v3 z=sub(p,V(8.4f,6.6f,2.2f)); U(&h,rbox(z,2.0f,1.7f,.18f,.15f),SIGNM); } }
  return h; }

// ---------- a barricade across the road, along x, its face toward +z. VAR = grade*10 + damage (0 whole, 1 dented, 2 battered, 3 wreck); 100 = spikes only
typedef struct { float x, w, h; int m; float roll; } bpan;
static const bpan BP[3][5]={
  {{-14.6f,4.7f,12.2f,CORR,.035f},{-6.3f,4.2f,14.6f,PLATEM,-.045f},{1.6f,4.6f,11.4f,PLANK,.02f},{9.2f,3.9f,15.2f,RUST,-.03f},{15.9f,3.6f,11.2f,RED,.06f}},
  {{-14.3f,4.9f,13.6f,PLATEM,.0f},{-4.8f,4.7f,14.6f,PLATEM,.012f},{4.8f,4.7f,14.4f,PLATEM,-.01f},{14.3f,4.9f,13.6f,PLATEM,.0f},{0,0,0,0,0}},
  {{-14.2f,5.0f,16.2f,PLATEM,.0f},{-4.8f,4.75f,17.2f,PLATEM,.0f},{4.8f,4.75f,17.2f,PLATEM,.0f},{14.2f,5.0f,16.2f,PLATEM,.0f},{0,0,0,0,0}}};
static hit sc_barr(v3 p){ hit h={1e9,0};
  { float b=box(sub(p,V(0,8,0)),24,13,15); if(b>5){ h.d=b-1; return h; } }
  if(VAR>=100){ for(int i=0;i<7;i++){ float x=-16.2f+i*5.4f+(h1(i,3,1)-.5f)*1.4f, y=(i&1)?9.6f:5.6f, l=7.4f+h1(i,5,2)*1.8f; v3 a=V(x,y,.6f), e=V(x+(h1(i,7,7)-.5f)*3.4f,VAR==101?y-.6f+h1(i,1,9)*1.2f:y+6.4f+h1(i,1,9)*1.8f,VAR==101?l+1.6f:l); U(&h,cap2(p,a,e,1.15f,.16f)*.9f,STEEL); U(&h,cylz(sub(p,V(x,y,1.3f)),1.35f,.3f),RUST); }
    U(&h,cap(p,V(-18,5.0f,1.0f),V(18,5.0f,1.0f),.5f),STEEL); return h; }
  int g=VAR/10, dm=VAR%10; int n=g==0?5:4; float th=g==2?.95f:.42f;
  if(dm==3){ // torn down: sheets on the ground, bent props, spilled bags
    for(int i=0;i<n;i++){ bpan b=BP[g][i]; float a=(h1(i,2,g)-.5f)*1.7f; v3 q=sub(p,V(b.x*.92f+(h1(i,4,1)-.5f)*4,1.0f+h1(i,6,1)*1.5f,(h1(i,8,3)-.5f)*13)); q=ry(q,a); q=rx(q,(h1(i,9,2)-.5f)*.36f); q=rz(q,(h1(i,3,8)-.5f)*.4f);
      q.y+=.9f*sinf(q.x*.5f+i)*.5f; float s=rbox(q,b.w,th,b.h*.42f,.2f); U(&h,s*.8f,b.m); }
    for(int k=-1;k<2;k++) U(&h,cap(p,V(k*12-2,.6f,-5.5f),V(k*11+3,4.2f+k,1.5f),.8f),g?STEEL:WOOD);
    { v3 q=sub(p,V(-9,0,6)); q=ry(q,.5f); U(&h,bags(q,5,1,5.0f,2.7f,2.4f),BAG); } { v3 q=sub(p,V(12,0,5)); q=ry(q,-.4f); U(&h,bags(q,5.5f,1,5.0f,2.7f,2.4f),BAG); }
    return h; }
  for(int i=0;i<n;i++){ bpan b=BP[g][i]; float r1=h1(i,11,g),r2=h1(i,12,g),r3=h1(i,13,g); float H=b.h, roll=b.roll+dm*.075f*(r1-.5f)*2, lean=.10f+dm*(.03f+.10f*r2), sink=0;
    if(dm==2&&i==1){ H*=.56f; roll+=.13f; } if(dm==2&&i==n-2){ lean+=.30f; roll-=.12f; sink=.5f; }
    v3 q=sub(p,V(b.x,-sink,(i&1)?.55f:-.1f)); q=rx(q,lean); q=rz(q,roll); q.y-=H*.5f;
    if(dm) q.z+=dm*.55f*(fbm(mul(V(q.x+i*9,q.y,0),.34f))-.5f)*2;
    float d=rbox(q,b.w,H*.5f,th,.18f);
    if(dm==2) d=mx(d,-(q.y-(-H*.5f+H)+1.2f+1.5f*fbm(V(q.x*.9f+i*5,1,2))*1.0f)*-1<0?d:d);
    if(dm){ for(int j=0;j<dm*2;j++){ float hx=(h1(i,j,21)-.5f)*b.w*1.4f, hy=(h1(i,j,22)-.5f)*H*.8f; d=mx(d,-(len(V(q.x-hx,(q.y-hy),0))-(.55f+.5f*h1(i,j,23)*dm))); } }
    U(&h,d*.8f,b.m);
    if(g>=1){ // rivets, and a welded strap over each joint
      float ry1=fabsf(fabsf(q.y)-H*.5f+1.3f), xk=q.x-roundf(q.x/2.6f)*2.6f; if(fabsf(q.x)<b.w-.6f) U(&h,len(V(xk,ry1,q.z-th))-.36f,STEEL); }
    if(g==1&&i<4){ v3 s=V(q.x,q.y-H*.5f+3.3f,q.z-th-.1f); if(!(dm==2&&i==1)) U(&h,rbox(s,b.w-.15f,1.15f,.16f,.1f),STRIPE); }
    if(g==2){ U(&h,rbox(V(q.x,q.y-H*.5f,q.z),b.w,.75f,1.5f,.25f),STEEL); if(i==1||i==2){ if(!(dm==2&&i==1)) U(&h,mx(rbox(V(q.x,q.y-3.2f,q.z-th),2.2f,.9f,.7f,.2f),-rbox(V(q.x,q.y-3.2f,q.z-th),1.6f,.38f,2,.05f)),STEEL); } }
  }
  // what holds it up from behind
  for(int k=-1;k<2;k++){ if(dm==2&&k==0) continue; float x=k*11.5f+(g?0:k*1.2f); U(&h,cap(p,V(x,10.5f,-1.4f),V(x+(dm?1.6f*(h1(k+2,1,1)-.5f):0),.3f,-8.4f),g==0?.95f:.75f),g==0?WOOD:STEEL); U(&h,cap(p,V(x,.7f,-1.2f),V(x,.5f,-8.8f),g==0?.9f:.7f),g==0?WOOD:STEEL); }
  U(&h,cap(p,V(-18,8.6f,-1.6f),V(18,8.4f,-1.6f),g==0?.8f:.7f),g==0?WOOD:STEEL);
  if(g<2){ v3 q=sub(p,V(dm==2?1.4f:0,0,3.6f)); U(&h,bags(q,g==0?13.5f:19,1,5.4f,3.0f,2.5f),BAG); if(g==0){ v3 r=sub(p,V(-13,0,-9.2f)); r=ry(r,.12f); U(&h,bags(r,5.5f,1,5.2f,2.8f,2.3f),BAG); } }
  else { float f=mx(0,(p.y-1.6f)); v3 q=sub(p,V(0,2.0f,2.4f)); float d=rbox(V(q.x,q.y,q.z+f*.35f),19.2f,2.6f,2.9f,.5f)*.85f; if(dm) d=mx(d,-(len(sub(p,V(-6.5f,4.4f,5.2f)))-1.5f*dm)); if(dm==2) d=mx(d,-(len(sub(p,V(9.5f,4.6f,5.0f)))-2.6f)); U(&h,d,CONC);
    for(int k=-1;k<2;k+=2){ v3 c=sub(p,V(k*17.6f,6.4f,-4.6f)); v3 a=V(6.2f,5.8f,4.0f), b=V(-6.2f,5.8f,2.0f), e=V(0,5.4f,-6.4f); U(&h,rbox(c,1,1,1,.2f),STEEL); U(&h,mn(cap(c,mul(a,-1),a,.85f),mn(cap(c,mul(b,-1),b,.85f),cap(c,mul(e,-1),e,.85f))),RUST); } }
  return h; }
