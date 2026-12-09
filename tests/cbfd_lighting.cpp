// Compare the actual interpreter vertex path; LIGHT_IMPL selects a reference file.
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <vector>
#include <chrono>
#include <array>
#include <cstdint>
#define private public
#include "rt64_3ds_dl.h"
#undef private
#ifndef LIGHT_IMPL
#define LIGHT_IMPL "rt64_3ds_dl.cpp"
#endif
#include LIGHT_IMPL
int main(int argc,char** argv) {
 std::vector<uint8_t> ram(16*1024*1024);
 rt64_3ds::Interpreter interpreter(ram.data());auto& s=*interpreter.impl_;
 s.gbi=rt64_3ds::Gbi::F3DEX2CBFD;s.cbfd_advanced_lighting=true;
 s.cbfd_normal_base=0x2000;
 uint32_t random=0x1234;
 auto rng=[&](){random^=random<<13;random^=random>>17;random^=random<<5;return random;};
 auto byte=[&](uint32_t a,uint8_t v){ram[a^3]=v;};
 auto half=[&](uint32_t a,int16_t v){memcpy(ram.data()+(a^2),&v,2);};
 FILE* output=argc>1?fopen(argv[1],"wb"):nullptr;
 for(int batch=0;batch<10000;++batch) {
  s.geometry_mode=rt64_3ds::G_LIGHTING;
  if(batch%2)s.geometry_mode|=rt64_3ds::G_POINT_LIGHTING;
  if(batch%3)s.geometry_mode|=rt64_3ds::G_TEXTURE_GEN;
  if(batch%5==0)s.geometry_mode|=rt64_3ds::G_TEXTURE_GEN_LINEAR;
  if(batch%7==0)s.geometry_mode|=rt64_3ds::G_FOG;
  s.cbfd_num_lights=batch%12;
  for(int l=0;l<12;++l){auto& a=s.cbfd_lights[l];a.r=(rng()%256)/255.f;a.g=(rng()%256)/255.f;a.b=(rng()%256)/255.f;
   if((batch+l)%3==0)a.r=a.g=a.b=0;
   for(int k=0;k<3;++k){a.dir[k]=(int(rng()%255)-127)/127.f;a.pos[k]=int(rng()%1024)-512;}
   a.ca_scaled=(batch+l)%4==0?0.f:float(rng()%256)*2048.f;
  }
  for(int j=0;j<2;++j)for(int k=0;k<3;++k)s.lookat[j][k]=(int(rng()%255)-127)/127.f;
  for(int k=0;k<20;++k)s.cbfd_coord_mod[k]=(int(rng()%64)-32)/16.f;
  for(int row=0;row<4;++row)for(int col=0;col<4;++col){
   s.mv_stack[0].m[row][col]=(row==col?1.f:0.f)+(int(rng()%128)-64)/128.f;
   s.proj.m[row][col]=(row==col?1.f:0.f)+(int(rng()%128)-64)/512.f;
  }
  s.ldir_dirty=true;s.mvp_dirty=true;
  for(int i=0;i<32;++i){uint32_t at=0x1000+i*16;
   for(int k=0;k<3;++k)half(at+k*2,int(rng()%512)-256);
   half(at+6,batch%13==0?-1:0x100|(rng()%256));
   half(at+8,int(rng()%512)-256);half(at+10,int(rng()%512)-256);
   for(int k=0;k<4;++k)byte(at+12+k,rng()%256);
   byte(0x2000+i*2,rng()%256);byte(0x2001+i*2,rng()%256);
  }
  // Repeated loads with cached state, plus a matrix change, exercise invalidation.
  for(int load=0;load<3;++load){
   if(load==2){s.mv_stack[0].m[0][0]=.5f+(rng()%64)/32.f;s.ldir_dirty=true;s.mvp_dirty=true;}
   s.load_vertices(0x1000,32,0);
   if(output)for(int i=0;i<32;++i){const auto& v=s.vtx[i];fwrite(&v,sizeof(v),1,output);}
  }
 }
 if(output)fclose(output);
 puts("Ran 960000 actual CBFD vertices across active/inactive/black lights, point and directional lighting, texgen, fog and cached/mutated matrices");
}
