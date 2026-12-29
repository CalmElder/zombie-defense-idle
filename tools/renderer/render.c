#include "scenes.h"
typedef hit (*scene)(v3);
typedef struct { const char *n; scene f; int var; float w,h,ax,ay; float pitch,yaw; float scale; v3 pc; int snow; } spec; // w,h,ax,ay in logical px; scale: world unit per logical px
static spec S; static int SSN=2; static float PX; // px per logical (hi-res)
static v3 vd, vr, vu; static v3 Ldir;
static hit mapw(v3 p){ return S.f(ry(p,-G_yaw)); }
static float mapd(v3 p){ return mapw(p).d; }
static v3 nrm(v3 p){ const float e=.05f; float d1=mapd(V(p.x+e,p.y-e,p.z-e)),d2=mapd(V(p.x-e,p.y-e,p.z+e)),d3=mapd(V(p.x-e,p.y+e,p.z-e)),d4=mapd(V(p.x+e,p.y+e,p.z+e)); return norm(V(d1-d2-d3+d4,-d1-d2+d3+d4,-d1+d2-d3+d4)); }
static v3 C(int r,int g,int b){ return V(powf(r/255.f,2.2f),powf(g/255.f,2.2f),powf(b/255.f,2.2f)); }
static float shadow(v3 o, v3 d){ float t=.6f,r=1; for(int i=0;i<40&&t<90;i++){ float h=mapd(add(o,mul(d,t))); if(h<.02f) return 0; r=mn(r,7*h/t); t+=cl(h,.25f,4); } return ss(0,1,r); }
static float ao(v3 p, v3 n){ float o=0,s=1; for(int i=1;i<=5;i++){ float h=.5f*i*i*.55f+.2f; float d=mapd(add(p,mul(n,h))); o+=mx(0,h-d)*s/h; s*=.72f; } return cl(1-.42f*o,0,1); }
// material colour in building space; may bend the normal
static v3 albedo(int m, v3 p, v3 *n, float *spec, float *emit){
  v3 a=V(fabsf(n->x),fabsf(n->y),fabsf(n->z)); float u,v; if(a.y>a.x&&a.y>a.z){u=p.x;v=p.z;} else if(a.x>a.z){u=p.z;v=p.y;} else {u=p.x;v=p.y;}
  if(S.f==sc_zed){ p=zbody(p); u=p.x+p.z*.4f; v=p.y; }
  float f=fbm(mul(p,.28f)), g=fbm(mul(p,1.3f)), drip=fbm(V(u*.9f,v*.09f,3.3f)); v3 c=C(128,128,128); *spec=0; *emit=0; v3 q;
  switch(m){
    case PLANK: case PLANKD: { float w=2.7f; float i=floorf(v/w), fr=fract(v/w); float gr=fbm(V(u*.16f,v*2.2f+i*9,i)); c=mix3(C(98,78,54),C(142,116,82),.25f+.75f*h1((int)i,3,7)*.6f+gr*.4f); c=mix3(c,C(92,98,78),.35f*ss(.45f,.8f,f)); c=mul(c,.62f+.55f*gr); float gap=ss(.0f,.09f,fr)*ss(1.f,.91f,fr); c=mul(c,.28f+.72f*gap); float nail=(fabsf(fract(u/11.f)-.5f)<.05f&&fabsf(fr-.5f)<.14f)?.4f:1; c=mul(c,nail); if(m==PLANKD) c=mul(c,.62f); break; }
    case CORR: case CORRG: { c=mix3(C(126,122,112),C(154,150,138),g); float r=ss(.42f,.62f,f*.6f+drip*.45f); c=mix3(c,mix3(C(120,66,34),C(154,92,46),g),r); c=mix3(c,C(74,46,30),.55f*ss(.6f,.75f,f)); float seam=ss(.02f,.05f,fabsf(fract(p.x/13.f)-.5f)); c=mul(c,.62f+.38f*seam); *spec=.18f*(1-r); if(m==CORRG) c=mix3(c,C(84,98,70),.5f); break; }
    case CONC: { c=mix3(C(132,126,112),C(164,157,140),g*.6f+f*.4f); c=mul(c,.78f+.34f*drip); float ck=fabsf(fbm(mul(p,.21f))-.5f); c=mul(c,.5f+.5f*ss(.0f,.014f,ck)); float pan=mn(ss(0,.03f,fabsf(fract(u/16.f+.5f)-.5f)),ss(0,.04f,fabsf(fract(v/11.f+.5f)-.5f))); c=mul(c,.8f+.2f*pan); c=mix3(c,C(86,92,62),.45f*ss(.52f,.72f,f)*ss(12,1,p.y)); break; }
    case BRICK: { float bh=2.2f,bw=4.6f; float j=floorf(v/bh); float uu=u/bw+(((int)j)&1?.5f:0); float i=floorf(uu); float fx=fract(uu),fy=fract(v/bh); float mor=ss(0,.07f,fx)*ss(1,.93f,fx)*ss(0,.13f,fy)*ss(1,.87f,fy); float k=h1((int)i,(int)j,5); c=mix3(C(112,58,42),C(158,92,66),k); if(k>.86f) c=C(92,60,52); c=mul(c,.75f+.4f*g); float pl=ss(.5f,.56f,f+.02f*sinf(p.y)); c=mix3(mix3(C(142,132,116),c,mor),mul(C(170,158,136),.8f+.3f*g),pl); c=mix3(c,C(34,30,28),.75f*ss(.5f,.72f,fbm(mul(p,.11f))+.012f*(p.y-14))); if(a.y>.8f) c=mul(c,1.12f); break; }
    case STONE: { float bh=4.4f,bw=7.f; c=mix3(C(98,98,96),C(142,142,134),g*.5f+f*.5f); float j=floorf(v/bh); float uu=u/bw+(((int)j)&1?.5f:0); float mor=ss(0,.05f,fract(uu))*ss(1,.95f,fract(uu))*ss(0,.08f,fract(v/bh))*ss(1,.92f,fract(v/bh)); c=mul(c,.7f+.3f*mor); c=mix3(c,C(78,94,56),.6f*ss(.48f,.66f,f)*(.4f+.6f*a.y)); c=mul(c,.8f+.3f*drip); break; }
    case SNOW: c=mix3(C(150,170,196),C(206,218,230),ss(.25f,.75f,g*.45f+.55f*f)); break;
    case BAG: { float w1=sinf(u*7.f)*sinf(v*7.f); c=mix3(C(150,128,86),C(186,162,114),f); c=mul(c,.9f+.08f*w1+.2f*(g-.5f)); c=mix3(c,C(96,82,56),.5f*ss(.5f,.7f,f)); break; }
    case WOOD: case BARK: { float gr=fbm(V(p.x*.4f,p.y*.4f,p.z*.4f)); float r=fbm(V(p.x*2.4f,p.y*.5f,p.z*2.4f)); c=mix3(C(84,62,42),C(132,102,68),gr*.5f+r*.5f); if(m==BARK){ c=mix3(C(58,48,40),C(104,88,70),r); } c=mul(c,.75f+.4f*r); break; }
    case METAL: case STEEL: { c=mix3(C(74,80,84),C(116,122,124),g*.5f+drip*.5f); c=mix3(c,C(118,70,38),.8f*ss(.52f,.68f,f*.55f+drip*.5f)); *spec=.45f; break; }
    case RUST: { c=mix3(C(92,50,28),C(152,88,44),g); c=mix3(c,C(66,42,32),ss(.5f,.7f,f)); *spec=.08f; break; }
    case PAINT: { c=mul(S.pc,.72f+.45f*(.5f*g+.5f*drip)); float r=ss(.5f,.6f,f*.55f+drip*.5f); c=mix3(c,mix3(C(96,52,30),C(142,80,44),g),r); *spec=.16f*(1-r); break; }
    case RED: c=mul(C(162,46,36),.7f+.5f*g); c=mix3(c,C(94,52,32),ss(.52f,.66f,f)); *spec=.25f; break;
    case BLUE: c=mul(C(46,84,124),.7f+.5f*g); c=mix3(c,C(100,58,34),ss(.52f,.66f,f)); *spec=.25f; break;
    case OLIVE: c=mul(C(88,96,60),.7f+.5f*g); c=mix3(c,C(104,66,38),.8f*ss(.55f,.68f,f)); *spec=.12f; break;
    case YELLOW: c=mul(C(206,160,46),.75f+.4f*g); break;
    case STRIPE: { float s=fract((p.x+p.y+p.z)/6.f); c=s<.5f?C(212,166,44):C(34,32,30); c=mul(c,.6f+.5f*g); c=mix3(c,C(104,66,38),.7f*ss(.56f,.68f,f)); break; }
    case LIT: { c=C(255,206,110); *emit=1.0f; c=mul(c,.8f+.3f*g); break; }
    case GLASS: c=mix3(C(38,52,62),C(96,122,132),ss(.45f,.75f,f+p.y*.006f)); *spec=.6f; break;
    case DARK: c=C(20,17,15); break;
    case CHAR: c=mix3(C(28,25,24),C(66,58,52),g); break;
    case LEAF: c=mix3(C(44,66,30),C(104,126,54),g*.7f+.3f*f); break;
    case MOSS: c=mix3(C(84,98,58),C(134,142,84),g); break;
    case GRASSM: c=mix3(C(62,84,36),C(116,132,58),g*.6f+f*.4f); c=mix3(c,C(92,72,46),ss(.56f,.7f,f)); break;
    case PINE: c=mix3(C(26,52,42),C(66,98,70),g); c=mix3(c,C(206,219,232),ss(.35f,.62f,n->y+.45f*(f-.5f))); break;
    case THATCH: { float s=fbm(V(p.x*2.6f,p.y*.3f+p.z*.3f,1)); c=mix3(C(104,86,48),C(168,142,84),s); c=mul(c,.7f+.5f*g); c=mix3(c,C(74,84,46),.5f*ss(.52f,.7f,f)); break; }
    case RUBBER: c=mul(C(44,42,42),.7f+.7f*g); break;
    case DIRT: c=mix3(C(74,58,42),C(116,92,64),g); break;
    case WATER: { float w=.5f+.5f*sinf(p.x*.5f+p.z*.8f+4*f); c=mix3(C(30,44,40),C(74,98,84),.25f*w+.55f*ss(.4f,.7f,f)); *spec=.8f; break; }
    case BONE: c=mul(C(206,196,166),.72f+.36f*g); break;
    case CANVAS: { c=mix3(C(124,112,72),C(164,148,98),f); float k=fbm(mul(p,.17f)); c=mix3(c,C(86,86,54),ss(.5f,.54f,k)); c=mix3(c,C(110,84,54),ss(.6f,.64f,k)); break; }
    case REED: c=mix3(C(104,112,52),C(168,164,88),cl(p.y/18,0,1)); c=mul(c,.8f+.4f*g); break;
    case PAPER: c=mul(C(214,204,176),.8f+.25f*g); { float zed=1; if(p.y<20&&fabsf(fract((p.x+10)/20.f)-.5f)*20<4&&p.y<17&&p.y>8) zed=.55f; c=mul(c,zed);} break;
    case FIRE: c=C(255,150,50); *emit=1; break;
    case ZSKIN: { c=mul(Z.skin,.62f+.62f*g); c=mix3(c,mul(Z.skin,.46f),.75f*ss(.5f,.66f,fbm(mul(p,.55f)))); float w=fbm(add(mul(p,.42f),V(Zt*3.1f,5,1))); if(!(Z.acc&(A_VISOR|A_EMBER|A_ICE))) c=mix3(c,C(112,34,26),.85f*ss(.6f,.66f,w)); if(Z.acc&A_EMBER){ float k=fabsf(fbm(mul(p,.5f))-.5f); c=mul(C(52,44,42),.6f+.7f*g); if(k<.013f){ c=Z.glow; *emit=1; } } if(Z.acc&A_TWOHEAD){ float k=fabsf(fract((p.x+.6f*p.y)/9.f)-.5f); if(k<.035f&&fract(p.y/1.7f)<.6f) c=C(44,30,28); } *spec=.08f; break; }
    case ZSHIRT: { c=mul(Z.shirt,.6f+.6f*g); c=mix3(c,mul(Z.shirt,.38f),.7f*ss(.5f,.7f,f*.5f+drip*.5f)); float w=fbm(add(mul(p,.34f/Z.s*1.2f),V(Zt*1.7f,2,7))); if(!(Z.acc&(A_VISOR|A_EMBER|A_CRACK))) c=mix3(c,C(92,24,18),.8f*ss(.57f,.64f,w)); if(Z.acc&A_CRACK){ float k=fabsf(fbm(mul(p,.36f))-.5f); if(k<.03f&&p.y>5){ c=Z.glow; *emit=1; } } if(Z.acc&A_EMBER){ float k=fabsf(fbm(mul(p,.42f))-.5f); if(k<.009f){ c=Z.glow; *emit=1; } } break; }
    case ZTROU: c=mul(Z.trou,.6f+.6f*g); c=mix3(c,C(66,52,36),.7f*ss(7,1,p.y)*ss(.3f,.6f,f)); break;
    case ZSHOE: c=mul(C(58,46,38),.6f+.7f*g); break;
    case ZHAIR: { float w=.5f+.5f*sinf(p.x*7+p.y*2+4*f); c=mul(Z.hair,.6f+.6f*w); break; }
    case ZEYE: c=Z.acc&(A_CRACK|A_EMBER|A_SAC|A_ANT|A_SPIKE|A_HAT)?Z.glow:C(238,232,190); *emit=.95f; break;
    case ZMAW: c=C(48,12,12); break;
    case ZTOOTH: c=mul(C(204,194,152),.8f+.3f*g); break;
    case ZX1: c=mul(Z.x1,.58f+.66f*g); c=mix3(c,(Z.acc&(A_PLATE))?C(112,66,38):mul(Z.x1,.4f),.7f*ss(.5f,.68f,f*.5f+drip*.5f)); *spec=(Z.acc&A_PLATE)?.35f:.1f; break;
    case ZX2: c=mul(C(74,72,68),.6f+.6f*g); *spec=.25f; break;
    case ZGLOW: c=mul(Z.glow,.75f+.35f*g); *emit=.9f; *spec=.3f; break;
    case ZICE: c=mix3(C(150,200,222),C(228,246,252),g); *spec=.7f; break;
    case CAMO: { float k=fbm(mul(p,.42f)), k2=fbm(add(mul(p,.5f),V(9,4,2))); c=C(106,104,64); if(k>.53f) c=C(72,78,46); if(k2>.57f) c=C(134,122,80); if(k<.38f) c=C(58,56,38); c=mul(c,.78f+.4f*g); break; }
    case FACE: c=mul(C(214,158,120),.92f+.16f*g); break;
    case SCARF: c=mul(C(150,40,32),.8f+.4f*g); break;
    case GLOVE: c=mul(C(92,66,44),.8f+.4f*g); break;
    case LEATHER: c=mul(C(92,64,42),.72f+.5f*g); break;
    case TREAD: c=mul(C(46,43,42),.8f+.5f*g); break;
    case LENS: c=mix3(C(120,90,40),C(236,196,110),ss(-1,1,n->y)); *spec=.8f; break;
    case PLATEM: c=mul(C(104,106,104),.7f+.5f*g); c=mix3(c,C(118,70,40),.7f*ss(.54f,.68f,f*.6f+drip*.45f)); *spec=.4f; break;
    case WIREM: c=mix3(C(150,152,150),C(196,196,190),g); c=mix3(c,C(142,84,48),.85f*ss(.50f,.60f,f)); *spec=.4f; break;
    case BLADE: c=mix3(C(176,184,190),C(232,238,242),g); *spec=.9f; break;
    case CERAM: c=mul(C(226,222,208),.85f+.2f*g); *spec=.5f; break;
    case COPPER: c=mul(C(206,130,66),.85f+.3f*g); *spec=.4f; break;
    case SIGNM: { v3 z=sub(p,V(8.4f,6.6f,2.2f)); c=C(226,178,44); if(fabsf(z.x)>1.65f||fabsf(z.y)>1.35f) c=C(28,26,24); float bx=z.x+.55f*z.y; if(fabsf(bx-(z.y>0?-.35f:.35f))<.36f&&fabsf(z.y)<1.05f) c=C(28,26,24); if(fabsf(z.y)<.2f&&fabsf(z.x)<.75f) c=C(28,26,24); break; }
    case TAIL: c=C(214,52,36); *emit=.8f; break;
    default: c=C(120,110,96); }
  if(S.snow && m!=LIT&&m!=DARK&&m!=SNOW&&m!=GLASS&&m!=WATER){ float k=ss(.55f,.85f,n->y+.3f*(f-.5f)); if(S.f==sc_bunker&&p.y>10){ k*=p.y<17?.1f:.12f+.88f*ss(.47f,.60f,fbm(mul(p,.11f))+.012f*(mx(fabsf(p.x)-26,0)+mx(fabsf(p.z)-30,0))); } // trampled roof
    c=mix3(c,mul(C(204,217,230),.86f+.2f*g),k); }
  // moss and grime near the ground, sun-bleached tops
  if(m!=LIT&&m!=FIRE&&!S.snow&&S.f!=sc_zed) c=mul(c,.74f+.26f*ss(0,7,p.y));
  (void)q; return c; }
typedef struct { float t; int id; v3 n; v3 col; float a; } px;
static px *B; static int HW,HH;
static void trace(int ix,int iy){ px *o=&B[iy*HW+ix]; float sx=((ix+.5f)/PX-S.ax)*S.scale, sy=(S.ay-(iy+.5f)/PX)*S.scale;
  v3 ro=add(add(mul(vr,sx),mul(vu,sy)),mul(vd,-120)); float t=0; hit h; int got=0; float tg = ro.y/(-vd.y); // ground
  for(int i=0;i<150;i++){ h=mapw(add(ro,mul(vd,t))); if(h.d<.012f){got=1;break;} t+=h.d*.9f; if(t>tg+1||t>300) break; }
  o->id=-1; o->a=0; o->t=1e6; o->col=V(0,0,0); o->n=V(0,0,0);
  if(got&&t<=tg+.8f){ v3 p=add(ro,mul(vd,t)); v3 n=nrm(p); v3 pl=ry(p,-G_yaw), nl=ry(n,-G_yaw); if(S.f==sc_wall) pl.x-=100*floorf(pl.x/100+.5f); float sp,em; v3 a=albedo(h.m,pl,&nl,&sp,&em);
    float dif=mx(0,dot(n,Ldir)); float sh=dif>0?shadow(add(p,mul(n,.12f)),Ldir):0; float o1=ao(p,n);
    float key=dif*sh; key=mix(key, .15f+.85f*(ss(.02f,.16f,key)*.45f+ss(.34f,.52f,key)*.55f)*mx(.25f,key*1.25f), .55f); // a little toon in the falloff
    v3 sun=V(1.30f,1.12f,.86f), sky=V(.36f,.42f,.52f), bou=V(.24f,.19f,.13f); if(S.snow){ sky=V(.50f,.58f,.70f); }
    v3 L=add(add(mul(sun,key*1.5f),mul(sky,(.55f+.45f*n.y)*o1)),mul(bou,(.5f-.5f*n.y)*o1)); L=add(L,mul(V(.16f,.17f,.2f),o1*mx(0,n.z)));
    v3 hv=norm(add(Ldir,mul(vd,-1))); float spc=powf(mx(0,dot(n,hv)),24)*sp*sh; float rim=powf(1-mx(0,-dot(n,vd)),3)*.12f*o1;
    v3 c=V(a.x*L.x,a.y*L.y,a.z*L.z); c=add(c,V(spc+rim*.8f,spc*.95f+rim*.9f,spc*.85f+rim)); if(em>0) c=mul(a,1.05f);
    o->col=c; o->a=1; o->id=h.m; o->n=n; o->t=t;
  } else if(S.f==sc_zed||S.f==sc_moto||S.f==sc_bike) { o->a=0; } else { // shadow catcher
    v3 p=add(ro,mul(vd,tg)); float s=shadow(add(p,V(0,.05f,0)),Ldir); float o1=0,k=1; for(int i=1;i<=5;i++){ float hh=.7f*i*i*.6f; o1+=mx(0,hh-mapd(add(p,V(0,hh,0))))/hh*k; k*=.7f; } float occ=cl(.36f*o1,0,.75f); float al=1-(1-.46f*(1-s))*(1-occ*.8f);
    o->col=V(.012f,.010f,.012f); o->a=al*.92f; o->id=-1; o->t=1e6; }
}
static void *work(void *q){ int k=(int)(long)q; for(int y=k;y<HH;y+=2) for(int x=0;x<HW;x++) trace(x,y); return 0; }
static int obj(int x,int y){ if(x<0||y<0||x>=HW||y>=HH) return 0; return B[y*HW+x].id>=0; }
int main(int argc,char**argv){
  // name var w h ax ay pitch yaw scale r g b snow out px
  static struct { const char*n; scene f; } all[]={ {"crown",sc_crown},{"house",sc_house},{"post",sc_post},{"sandbags",sc_sandbags},{"crate",sc_crate},{"cabin",sc_cabin},{"pine",sc_pine},{"fence",sc_fence},{"container",sc_container},{"barrels",sc_barrels},{"ruin",sc_ruin},{"rubble",sc_rubble},{"car",sc_car},{"tombs",sc_tombs},{"tomb1",sc_tomb1},{"crypt",sc_crypt},{"deadtree",sc_deadtree},{"stilt",sc_stilt},{"reeds",sc_reeds},{"cypress",sc_cypress},{"pool",sc_pool},{"bunker",sc_bunker},
    {"scrap",sc_scrap},{"barr",sc_barr},{"plates",sc_plates},{"boxes",sc_boxes},{"fuel",sc_fuel},{"range",sc_range},{"gener",sc_gener},{"fire",sc_fire},{"pole",sc_pole},{"gate",sc_gate},{"rockA",sc_rockA},{"tuft",sc_tuft},{"fern",sc_fern},{"bones",sc_bones},{"tyre",sc_tyre},{"stump",sc_stump},{"hedge",sc_hedge},{"wreckpole",sc_wreckpole},{"wall",sc_wall},{"zed",sc_zed},{"moto",sc_moto},{"bike",sc_bike},{"wire",sc_wire},{0,0} };
  if(argc<16){ fprintf(stderr,"args\n"); return 1; }
  for(int i=0;all[i].n;i++) if(!strcmp(all[i].n,argv[1])) S.f=all[i].f; if(!S.f){ fprintf(stderr,"no scene %s\n",argv[1]); return 1; }
  VAR=atoi(argv[2]); S.w=atof(argv[3]); S.h=atof(argv[4]); S.ax=atof(argv[5]); S.ay=atof(argv[6]); S.pitch=atof(argv[7])*PI/180; G_yaw=atof(argv[8])*PI/180; S.scale=atof(argv[9]); S.pc=C(atoi(argv[10]),atoi(argv[11]),atoi(argv[12])); S.snow=atoi(argv[13]); float outpx=atof(argv[15]); float inkk=argc>16?atof(argv[16]):1;
  if(S.f==sc_zed) zed_init(VAR); { v3 g=ry(V(BSEAT_X,0,BSEAT_Z+5.0f),G_yaw); Bgz=g.z; }
  PX=outpx*SSN; int OW=(int)(S.w*outpx+.5f), OH=(int)(S.h*outpx+.5f); HW=OW*SSN; HH=OH*SSN; B=calloc(HW*HH,sizeof(px));
  vd=V(0,-sinf(S.pitch),-cosf(S.pitch)); vr=V(1,0,0); vu=V(0,cosf(S.pitch),-sinf(S.pitch)); Ldir=norm(V(-.62f,.86f,.46f));
  pthread_t t[2]; for(long k=0;k<2;k++) pthread_create(&t[k],0,work,(void*)k); for(int k=0;k<2;k++) pthread_join(t[k],0);
  // ink: thick on the silhouette, thinner on creases and between parts
  float *ink=calloc(HW*HH,4); float rs=PX*.62f*inkk, rc=PX*.26f*mx(.6f,inkk); int R=(int)ceilf(rs);
  for(int y=0;y<HH;y++) for(int x=0;x<HW;x++){ px*o=&B[y*HW+x]; float k=0;
    for(int j=-R;j<=R;j++) for(int i=-R;i<=R;i++){ float d=sqrtf(i*i+j*j); if(d>rs+.5f) continue; int X=x+i,Y=y+j; if(X<0||Y<0||X>=HW||Y>=HH) continue; px*q=&B[Y*HW+X]; int a=o->id>=0,b=q->id>=0;
      if(a!=b){ float e=cl(rs+.5f-d,0,1); if(e>k) k=e; } else if(a&&d<=rc+.5f){ float dt=fabsf(q->t-o->t); float ob=mx(.18f,-dot(o->n,vd)); float jump=dt/(d/PX*S.scale+.01f)*ob; float e=0; if(jump>3.2f&&dt>1.1f) e=.95f; else if(q->id!=o->id) e=.62f; else if(dot(q->n,o->n)<.62f) e=.42f; e*=cl(rc+.5f-d,0,1); if(e>k) k=e; } }
    ink[y*HW+x]=k; }
  unsigned char *out=malloc(OW*OH*4);
  for(int y=0;y<OH;y++) for(int x=0;x<OW;x++){ float r=0,g=0,b=0,a=0; for(int j=0;j<SSN;j++) for(int i=0;i<SSN;i++){ int id=(y*SSN+j)*HW+x*SSN+i; px*o=&B[id]; float k=ink[id]; float al=o->a; v3 c=o->col; al=mx(al,k*.96f); if(k>0){ float m=o->id>=0?k:1; c=mix3(c,V(.0085f,.0065f,.0055f),m); } r+=c.x*al; g+=c.y*al; b+=c.z*al; a+=al; }
    float n=SSN*SSN; if(a>0){ r/=a; g/=a; b/=a; } a/=n; r=r/(1+.18f*r)*1.08f; g=g/(1+.18f*g)*1.08f; b=b/(1+.18f*b)*1.08f; unsigned char*q=&out[(y*OW+x)*4]; q[0]=cl(powf(r,1/2.2f)*255,0,255); q[1]=cl(powf(g,1/2.2f)*255,0,255); q[2]=cl(powf(b,1/2.2f)*255,0,255); q[3]=cl(a*255,0,255); }
  FILE*f=fopen(argv[14],"wb"); fwrite(&OW,4,1,f); fwrite(&OH,4,1,f); fwrite(out,1,OW*OH*4,f); fclose(f); return 0; }
