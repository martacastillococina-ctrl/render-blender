// Ambulancia que llega, frena y clava la suspension; mas dos medicos que salen corriendo.
#pragma once
#include "city.hpp"

struct Ruta{ // posicion sobre el recorrido segun el tiempo
 static constexpr float D=11.f,T=2.05f;
 static float falta(float t){float u=sat(1-t/T);return D*u*u;}
 static float vel(float t){return t<T?2*D/T*sat(1-t/T):0;}
 static float giro(float d){return .44f+.86f*S(.3f,9.5f,d);}
 static Axis eje(float t){
  float d=falta(t);V o{-1.0f,0,7.5f};
  const int N=60;
  for(int i=0;i<N;i++){float g=giro(d*(i+.5f)/N);o-=V(sinf(g),0,-cosf(g))*(d/N);}
  float g=giro(d);V f{sinf(g),0,-cosf(g)},z=-f;
  return {o,cross(Y,z),Y,z};
 }
};
struct Car:Set{
 float t,v;V head,forward,heads[2],faro[2],fc[2];Axis base;
 static float destello(float t,int k){
  float p=fr(t/.84f+.12f+.5f*k);
  return S(0,.05f,p)*(1-S(.40f,.52f,p))*(.8f+.2f*cosf(p*TAU*5));
 }
 Car(Frame &r,float t):Set(r),t(t){
  configure();
  v=Ruta::vel(t);base=Ruta::eje(t);a=base;
  // Cabeceo: baja la trompa al frenar y rebota al quedar quieta
  float q=max(0.f,t-Ruta::T);
  float pitch=.034f*S(0,.5f,t)*(t<Ruta::T?1.f:expf(-4.2f*q)*cosf(q*11.f));
  float roll=.022f*S(10.f,2.f,Ruta::falta(t))*(t<Ruta::T?1.f:expf(-4.f*q)*cosf(q*9.f));
  V x=a.x,y=a.y,z=a.z;
  a.y=norm(y-z*pitch+x*roll);a.z=norm(z+y*pitch);a.x=norm(cross(a.y,a.z));
  a.o+=Y*(.006f*sinf(t*31)*sat(v/6));
  forward=-a.z;head=a.p(0,.86f,-2.86f);
  for(int k=0;k<2;k++){
   heads[k]=a.p((k?1:-1)*.72f,.86f,-2.88f);
   faro[k]=a.p((k?1:-1)*.5f,2.86f,-.62f);
   fc[k]=(k?V(.03,.17,1):cherry)*destello(t,k);
   lamps.push_back({faro[k],fc[k]*7.f,.55f});
  }
 }
 static float techo(float z){
  static const float P[][2]={{-2.8f,.99f},{-2.62f,1.09f},{-1.96f,1.23f},{-1.17f,2.08f},{-.95f,2.22f},{-.72f,2.56f},{-.5f,2.66f},{2.7f,2.66f},{2.81f,2.6f}};
  for(int i=0;i<8;i++)if(z<=P[i+1][0])return mix(P[i][1],P[i+1][1],sat((z-P[i][0])/(P[i+1][0]-P[i][0])));
  return 2.6f;
 }
 V forma(float u,float vv)const{
  float cap=.05f,k=1,z;
  if(vv<cap){k=vv/cap;z=-2.80f-.07f*(1-k*k);}else z=mix(-2.80f,2.80f,(vv-cap)/(1-cap));
  float w=1.02f-.13f*sq(1-S(-2.85f,-2.1f,z)),yb=.36f,h=(techo(z)-yb)*.5f,rho=min(.15f,h*.45f);
  // Recorre el perimetro del rectangulo
  float L=4*(w+h),q=fr(u)*L,x,y;
  if(q<2*w){x=q-w;y=h;}else if(q<2*w+2*h){x=w;y=h-(q-2*w);}else if(q<4*w+2*h){x=w-(q-2*w-2*h);y=-h;}else{x=-w;y=-h+(q-4*w-2*h);}
  V core{clamp(x,-(w-rho),w-rho),clamp(y,-(h-rho),h-rho),0};
  V d=V(x,y,0)-core;V p=core+norm(d)*rho;
  p*=k;p.y+=yb+h;p.x*=1-.055f*S(1.2f,2.6f,p.y);p.z=z;return p;
 }
 V vidrio(V p,V n,float x,float y){
  V m=refl(norm(p-r.eye),n);
  float s1=m.x*3.1f+m.y*.6f;
  V c=mix(V(.012,.03,.042),V(.05,.09,.11),bump((m.y-.25f)*3));
  c+=(amber*.16f+blue*.10f)*bump((fr(s1*1.3f)-.5f)*9)*S(.0f,.5f,m.y);
  // Tablero encendido y dos personas adentro
  float calor=.055f*S(.75f,.0f,y);
  c+=V(.6f,.85f,1.f)*calor;
  for(int k:{-1,1}){
   float dx=x-.43f*k,cab=1-S(.115f,.14f,hypotf(dx,(y-.62f)*.78f)),hom=(1-S(.24f,.28f,fabsf(dx)))*(1-S(.45f,.50f,y+2.2f*dx*dx));
   c=mix(c,V(.008,.009,.011),.93f*max(cab,hom));
  }
  return c+light(p,n,V(.002f),1.3f)*.55f;
 }
 void render(){
  const V blanco{.62,.66,.68},metal{.12,.13,.135},rojo{.62,.012,.010},lima{.48,.70,.02};
  // Ruedas, sobre el eje sin cabeceo
  Axis cuerpo=a;a=base;
  float rueda=(Ruta::D-Ruta::falta(t))/.36f;
  for(float z:{-1.80f,1.62f})for(int q:{-1,1}){
   V c{q*.90f,.36f,z};
   r.tube(a.p(c-X*.12f),a.p(c+X*.12f),.36f,.36f,[&](V p,V n,float){return light(p,n,V(.012f),.35f);},30);
   V cara=c+X*(q*.122f);
   r.mesh(30,1,[&](float u,float vv){V p=a.p(cara+V(0,cosf(u*TAU),sinf(u*TAU))*(.36f*vv));return r.pt(p,light(p,a.x*q,V(.014f),.2f));});
   r.mesh(30,1,[&](float u,float vv){V p=a.p(cara+V(q*.012f,cosf(u*TAU)*.23f*vv,sinf(u*TAU)*.23f*vv));return r.pt(p,light(p,a.x*q,metal*2.2f,.9f));});
   for(int k=0;k<6;k++){float g=k*TAU/6-rueda;orb(cara+V(q*.03f,.135f*cosf(g),.135f*sinf(g)),{.02f,.042f,.042f},ink*2,9);}
   orb(cara+X*(q*.02f),{.035f,.055f,.055f},metal*1.4f,12);
  }
  a=cuerpo;
  box({0,.44f,0},{1.7f,.2f,5.2f},ink*2);
  // Carroceria con la pintura calculada punto por punto
  r.mesh(1000,760,[&](float u,float vv){
   V q=forma(u,vv);
   V du=forma(u+.0006f,vv)-forma(u-.0006f,vv),dv=forma(u,min(1.f,vv+.0012f))-forma(u,max(0.f,vv-.0012f));
   V n=norm(cross(du,dv));V centro{0,1.35f,clamp(q.z,-2.2f,2.4f)};
   if(dot(n,q-centro)<0)n=-n;
   V p=a.p(q),N=norm(a.d(n));
   V col=blanco;float gloss=1.f;
   bool lado=fabsf(n.x)>.7f;
   if(lado){
    if(q.y>.60f&&q.y<.98f){int k=int(floorf((q.z+4)/.46f))+(q.y>.79f);col=k&1?rojo:lima;}
    if(q.y>1.04f&&q.y<1.11f)col=rojo;
    float ini=mix(-1.72f,-1.12f,sat((q.y-1.30f)/.74f));
    if(q.y>1.30f&&q.y<2.0f&&q.z>ini&&q.z<-.36f)return r.pt(p,vidrio(p,N,9,.9f));
    if(q.y>1.26f&&q.y<2.04f&&q.z>ini-.07f&&q.z<-.31f)col=V(.02f);
    for(float z:{-1.80f,1.62f})if(hypotf(q.z-z,q.y-.36f)<.45f)return r.pt(p,ink*2);
   }else if(n.y>.2f&&q.z>-1.93f&&q.z<-1.19f){
    if(fabsf(q.x)<.80f)return r.pt(p,vidrio(p,N,q.x,(q.z+1.93f)/.74f));
    if(fabsf(q.x)<.86f)col=V(.02f);
   }else if(q.z<-2.70f){
    if(q.y<.66f){col=V(.03f);gloss=.4f;}
    else if(q.y>.72f&&q.y<.95f&&fabsf(q.x)<.50f){col=V(.012f);gloss=.5f;}
   }else if(n.y>.5f&&q.z<-1.98f&&fabsf(q.x)<.09f*1)col=blanco;
   if(q.y<.52f){col=V(.025f);gloss=.3f;}
   // Barro y agua abajo
   col*=mix(.55f,1.f,S(.4f,1.25f,q.y+.12f*n2(q.z*5,q.y*3)));
   return r.pt(p,light(p,N,col,gloss));
  });
  // Frente: parrilla, faros, patente, paragolpes
  for(int i=0;i<4;i++)block({0,.745f+.055f*i,-2.875f},{.98f,.018f,.03f},metal*2,.9f);
  block({0,.535f,-2.86f},{1.72f,.17f,.16f},V(.05f),.5f);
  box({0,.55f,-2.95f},{.46f,.12f,.02f},V(.42f,.44f,.45f));
  for(int k=0;k<2;k++){
   float q=k?1:-1;
   orb({q*.715f,.86f,-2.80f},{.185f,.115f,.075f},ink*4,18);
   orb({q*.70f,.86f,-2.835f},{.115f,.085f,.06f},V(1,.93,.80)*26,18);
   box({q*.72f,.735f,-2.86f},{.30f,.022f,.03f},snow*5);
   orb({q*.36f,.985f,-2.80f},{.06f,.035f,.04f},(k?V(.05,.2,1):cherry)*(.1f+15*destello(t+.21f,k)),12);
   rod({q*.97f,1.36f,-1.52f},{q*1.16f,1.42f,-1.56f},.025f,ink*3);
   block({q*1.21f,1.50f,-1.57f},{.17f,.36f,.12f},V(.05f),.8f);
  }
  // Limpiaparabrisas
  auto parab=[&](float x,float s1){return V(x,mix(1.262f,2.06f,s1)+.03f,mix(-1.93f,-1.19f,s1)-.03f);};
  float w=.5f+.5f*sinf(t*7.5f);
  for(float x0:{-.62f,.08f}){float g=mix(.10f,1.45f,w);rod(parab(x0,.02f),parab(x0+.62f*cosf(g),.02f+.70f*sinf(g)),.012f,ink*2);}
  // Barra de luces
  block({0,2.70f,-.62f},{1.66f,.07f,.34f},V(.02f),.4f);
  for(int k=0;k<2;k++){
   float q=k?1:-1,on=destello(t,k);V c=k?V(.03,.17,1):cherry;
   orb({q*.50f,2.79f,-.62f},{.34f,.105f,.16f},c*(.10f+26*on),22);
   orb({q*.50f,2.79f,-.62f},{.30f,.06f,.166f},c*(.10f+20*on)+V(1.2f*on),18);
  }
  box({0,2.78f,-.62f},{.26f,.12f,.24f},V(.25f,.27f,.28f));
  // Costado: rotulo, latido y puertas
  for(int q:{-1,1}){
   Axis g=a;
   a={g.p(q*1.0f,0,1.18f),g.z*q,g.y,-g.x*q};
   plano=true;word("AMBULANCIA",{0,1.96f,-.012f},.30f,rojo*.55f);
   float P[][2]={{-1.35f,0},{-.55f,0},{-.45f,.06f},{-.35f,0},{-.26f,-.05f},{-.14f,.27f},{-.02f,-.16f},{.07f,0},{.22f,0},{.32f,.08f},{.42f,0},{1.35f,0}};
   for(int i=0;i<11;i++)wire({P[i][0],1.46f+P[i][1],-.035f},{P[i+1][0],1.46f+P[i+1][1],-.035f},.017f,rojo*.55f);
   plano=false;a=g;
   for(float z:{-.27f,.02f})rod({q*1.012f,.62f,z},{q*.975f,2.3f,z},.006f,ink*2);
   box({q*1.03f,1.18f,-.42f},{.03f,.035f,.16f},V(.03f));
   for(int i=0;i<3;i++)box({q*.985f,2.42f,.1f+i*1.1f},{.03f,.07f,.16f},(i&1?V(.05,.2,1):cherry)*(.12f+9*destello(t+.1f,i&1)));
  }
 }
 // Medicos corriendo hacia la ambulancia
 void medicos(){
  Axis g=a;
  for(int k=0;k<2;k++){
   float tt=max(0.f,t-.45f-.22f*k),d=min(3.1f*tt*min(1.f,tt*1.6f),9.f);
   V ini=k?V(3.5f,.02f,20.6f):V(1.9f,.02f,20.2f),fin=k?V(3.75f,.02f,12.2f):V(2.95f,.02f,10.4f);
   V f=norm(fin-ini);V lat=norm(cross(Y,f));
   a={ini+f*d,lat,Y,f};
   float ph=d*2.35f+k*1.7f,m=sat(tt*2);
   V ropa=k?V(.05,.30,.34):V(.09,.42,.40),piel{.42,.24,.15};
   auto L=[&](V p,V q,float r0,float r1,V c){r.tube(a.p(p),a.p(q),r0,r1,[&](V w,V n,float){return light(w,n,c,.1f);},12);};
   auto B=[&](V p,V e,V c){r.ball(a.p(p),a.x*e.x,a.y*e.y,a.z*e.z,[&](V w,V n){return light(w,n,c,.1f);},16,12);};
   float bob=.045f*fabsf(sinf(ph))*m;
   V cad{0,.93f+bob,0},pecho{0,1.40f+bob,.10f*m};
   for(int q:{-1,1}){
    float s1=sinf(ph)*q*m,muslo=.75f*s1+.12f*m,rod_=max(0.f,-cosf(ph)*q)*1.25f*m+.12f;
    V c=cad+V(q*.10f,0,0),ro=c+V(0,-cosf(muslo),sinf(muslo))*.44f,pie=ro+V(0,-cosf(muslo-rod_),sinf(muslo-rod_))*.44f;
    L(c,ro,.088f,.062f,ropa);B(ro,{.064f,.064f,.064f},ropa);L(ro,pie,.062f,.045f,ropa);
    B(pie+V(0,-.015f,.055f),{.05f,.045f,.125f},V(.5f,.52f,.54f));
    float br=-.8f*s1;V h=pecho+V(q*.205f,.05f,0),co=h+V(q*.04f,-cosf(br),sinf(br))*.29f,ma=co+V(-q*.05f,-cosf(br+1.35f*m+.15f),sinf(br+1.35f*m+.15f))*.26f;
    B(h,{.075f,.075f,.075f},ropa);L(h,co,.06f,.046f,ropa);B(co,{.046f,.046f,.046f},piel);L(co,ma,.042f,.032f,piel);B(ma,{.045f,.05f,.04f},piel);
   }
   B(cad,{.155f,.13f,.115f},ropa);L(cad,pecho,.142f,.172f,ropa);B(pecho+Y*.02f,{.185f,.12f,.12f},ropa);
   B(pecho+V(0,.18f,.02f),{.055f,.09f,.055f},piel);B(pecho+V(0,.325f,.04f),{.092f,.125f,.108f},piel);
   B(pecho+V(0,.375f,.015f),{.10f,.095f,.112f},k?V(.05,.022,.012):V(.012f));
  }
  a=g;
 }
};
