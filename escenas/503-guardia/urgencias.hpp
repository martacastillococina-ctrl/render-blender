// Entrada de urgencias de noche. Adaptado del estudio 126c de cpp-3d-styles (MIT, Peter Gostev).
#pragma once
#include "city.hpp"

void Set::street(){
 configure();
 RNG dice{418};
 a={};
 for(int i=0;i<24;i++){
  float z=dice(74,152),x=dice(-37,37),h=dice(20,81),w=dice(8,18);
  V base=V(.008,.022,.034)*dice(.25,1.26);
  box({x,h/2,z},{w,h,6},base);
  for(float j=1.3f;j<h;j+=3.46f)for(float m=x-w*.5f+.75f;m<x+w*.5f;m+=1.46f){
   V win=dice()<.29?mix(amber,snow,dice())*dice(.14f,.89f):base*dice(.14f,2.84f);
   box({m,j+1.65f,z-3.152f},{1.1f,1.61f,.2f},win*.76f);
  }
 }
 const float F=22;                       // plano de la fachada
 const V wall=V(.030,.043,.055),cool{.62,.93,1};
 // Pisos de internacion
 box({0,12.1f,F+2},{46,14.2f,4},wall*.55f);
 for(int k=0;k<4;k++){
  float y=5.15f+3.45f*k;
  box({0,y,F-.12f},{46,.34f,.5f},wall*1.7f);
  box({0,y+.2f,F-.2f},{46,.05f,.6f},wall*2.6f);
  for(int i=-9;i<=9;i++){
   float x=i*2.3f;
   box({x+1.15f,y+1.75f,F-.09f},{.36f,3.15f,.28f},wall*1.15f);
   bool lit=dice()<.36f;
   V tint=mix(V(1,.74,.42),cool,dice()<.6f?1.f:.1f);
   V glass=lit?tint*dice(.22f,.95f):V(.006,.016,.024)*dice(.4f,1.6f);
   box({x,y+1.8f,F-.02f},{1.84f,2.1f,.05f},glass);
   if(lit){
    float stop=dice(.2f,1.5f);
    box({x,y+2.85f-stop*.5f,F-.06f},{1.84f,stop,.03f},glass*.42f);
    for(float o=0;o<stop;o+=.1f)wire({x-.92f,y+2.85f-o,F-.09f},{x+.92f,y+2.85f-o,F-.09f},.009f,glass*.12f);
    if(dice()<.2f){                    // alguien mirando por la ventana
     float px=x+dice(-.5f,.5f);
     orb({px,y+1.1f,F-.1f},{.29f,.62f,.04f},ink*3);orb({px,y+1.78f,F-.1f},{.13f,.17f,.04f},ink*3);
    }
   }
   box({x,y+1.8f,F-.1f},{.06f,2.1f,.08f},wall*.7f);
   box({x,y+.72f,F-.15f},{1.95f,.09f,.3f},wall*2.1f);
  }
 }
 // Planta baja: paredes a los lados y hall vidriado
 for(int q:{-1,1}){
  box({q*14.4f,2.5f,F+2},{17.4f,5.1f,4},wall*.8f);
  for(int i=0;i<5;i++){
   float x=q*(7.4f+i*2.6f);
   box({x,2.4f,F-.05f},{1.7f,1.5f,.1f},dice()<.5f?cool*dice(.2f,.6f):wall*.3f);
   box({x,2.4f,F-.11f},{.06f,1.5f,.06f},wall*.6f);
  }
  for(float x=6;x<23;x+=.62f)orb({q*x,.36f,F-.75f},{.46f,dice(.42f,.62f),.4f},V(.006,.02,.011)*dice(.6f,1.8f),8);
 }
 box({0,2.4f,F+5.4f},{11.6f,4.9f,.2f},cool*.62f);
 box({0,.02f,F+2.7f},{11.6f,.04f,5.4f},cool*.34f);
 box({0,4.8f,F+2.7f},{11.6f,.1f,5.4f},cool*.7f);
 for(int q:{-1,1})box({q*5.6f,2.4f,F+2.9f},{.1f,4.9f,5.4f},cool*.45f);
 for(int i=0;i<3;i++)for(int k=-2;k<=2;k++)box({k*2.1f,4.72f,F+.9f+i*1.7f},{1.3f,.05f,.5f},cool*4.2f);
 box({-2.9f,.62f,F+3.8f},{3.4f,1.2f,.7f},V(.16,.24,.26));box({-2.9f,1.25f,F+3.75f},{3.6f,.07f,.9f},cool*.8f);
 orb({-3.3f,1.6f,F+4.1f},{.24f,.42f,.16f},V(.03,.08,.09));orb({-3.3f,2.08f,F+4.1f},{.13f,.17f,.14f},ink*4);
 box({3.3f,1.3f,F+5.2f},{1.9f,2.5f,.1f},V(.10,.17,.19));box({3.3f,1.3f,F+5.1f},{.05f,2.5f,.05f},ink*2);
 box({3.3f,2.95f,F+5.2f},{1.2f,.32f,.1f},V(.03,1.2f,.42f));
 for(int i=-4;i<=4;i++)if(abs(i)!=0)box({i*1.42f,2.35f,F},{.09f,4.7f,.14f},wall*1.3f);
 box({0,3.05f,F},{11.5f,.14f,.16f},wall*1.4f);box({0,.09f,F},{11.5f,.18f,.16f},wall*1.2f);
 // Marquesina iluminada por debajo
 box({0,4.62f,19.4f},{12.8f,.52f,5.0f},wall*1.3f);
 box({0,4.34f,19.4f},{12.5f,.03f,4.8f},cool*.30f);
 for(int i=-3;i<=3;i++)for(int k=0;k<3;k++)box({i*1.7f,4.31f,17.8f+k*1.55f},{1.05f,.04f,.24f},cool*7.f);
 box({0,4.62f,16.86f},{12.8f,.40f,.07f},V(.35,.012,.01));
 box({0,4.39f,16.83f},{12.8f,.045f,.06f},cherry*4.5f);box({0,4.86f,16.83f},{12.8f,.045f,.06f},cherry*4.5f);
 for(int q:{-1,1})for(float z:{17.3f,21.f}){
  rod({q*5.9f,.05f,z},{q*5.9f,4.4f,z},.17f,wall*2.4f,14);
  rod({q*5.9f,.5f,z},{q*5.9f,.75f,z},.178f,V(.6,.42,.03),14);
 }
 // Letrero
 for(int i=-4;i<=4;i++)rod({i*1.1f,4.9f,17.15f},{i*1.1f,5.3f,17.15f},.035f,ink*4);
 box({0,6.62f,17.2f},{10.9f,3.4f,.16f},V(.020,.006,.007));
 for(int q:{-1,1})box({0,6.62f+q*1.66f,17.1f},{10.9f,.04f,.05f},cherry*2.2f);
 word("URGENCIAS",{0,7.38f,17.02f},1.18f,cherry*7.5f+V(.5f,.32f,.3f));
 // Vereda y bolardos
 box({0,.07f,20.2f},{13.6f,.14f,3.6f},wall*2.2f);
 box({0,.08f,18.36f},{13.6f,.16f,.12f},V(.5,.36,.03)*.5f);
 for(int i=-4;i<=4;i++)if(abs(i)>1){
  rod({i*1.35f,0,17.9f},{i*1.35f,.95f,17.9f},.075f,wall*2.2f,10);
  rod({i*1.35f,.72f,17.9f},{i*1.35f,.86f,17.9f},.08f,amber*.7f,10);
 }
 // Cordon derecho, poste de luz y cartel de hospital
 for(float z=6.2f;z<17;z+=.81f){
  box({5.0f,.08f,z},{.2f,.17f,.79f},V(.05,.075,.085)*dice(.6f,1.3f));
  box({6.4f,.07f,z},{2.6f,.14f,.79f},V(.022,.032,.038)*dice(.6f,1.3f));
 }
 V pole{.022,.034,.04};
 rod({5.3f,.1f,12.2f},{5.3f,7.1f,12.2f},.08f,pole,12);rod({5.3f,7.05f,12.2f},{3.9f,7.3f,12.2f},.045f,pole);
 box({3.75f,7.3f,12.2f},{.95f,.13f,.34f},ink*3);orb({3.75f,7.22f,12.2f},{.4f,.07f,.15f},amber*10);
 box({4.55f,3.35f,12.1f},{1.24f,1.24f,.1f},V(.02,.16,.62));
 box({4.55f,3.35f,12.03f},{1.12f,1.12f,.04f},V(.03,.24,.95));
 {V w=snow*2.4f;box({4.29f,3.35f,11.98f},{.15f,.74f,.03f},w);box({4.81f,3.35f,11.98f},{.15f,.74f,.03f},w);box({4.55f,3.35f,11.98f},{.4f,.14f,.03f},w);}
 rod({5.3f,3.75f,12.2f},{5.1f,3.75f,12.2f},.03f,pole);rod({5.3f,2.95f,12.2f},{5.1f,2.95f,12.2f},.03f,pole);
}
