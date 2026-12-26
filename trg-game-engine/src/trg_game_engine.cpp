#include "trg_game_engine.h"
#include <algorithm>
#include <cmath>
#include <memory>
#include <new>
#include <thread>
#include <limits>
#include <mutex>
#include <vector>
#include <unordered_map>
#if defined(TRG_ENGINE_HAS_JOLT)
#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/Collision/BroadPhase/BroadPhaseLayer.h>
#include <Jolt/Physics/Collision/ObjectLayer.h>
#include <Jolt/Physics/Collision/ObjectVsBroadPhaseLayerFilter.h>
#include <Jolt/Physics/Collision/ObjectLayerPairFilter.h>
#include <Jolt/Physics/Body/BodyInterface.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#endif
#if defined(TRG_ENGINE_HAS_RAYLIB)
#include <raylib.h>
#endif

namespace {
constexpr float kEpsilon=1.0e-8f;
float quat_dot(trg_quat a,trg_quat b){return a.x*b.x+a.y*b.y+a.z*b.z+a.w*b.w;}
trg_quat quat_normalize(trg_quat q){
  const float n=std::sqrt(quat_dot(q,q));
  if(n<=kEpsilon)return {0,0,0,1};
  return {q.x/n,q.y/n,q.z/n,q.w/n};
}
#if defined(TRG_ENGINE_HAS_JOLT)
namespace Layers {
static constexpr JPH::ObjectLayer NonMoving=0,Moving=1;
static constexpr JPH::uint Count=2;
static constexpr JPH::BroadPhaseLayer NonMovingBroad(0),MovingBroad(1);
class BroadPhase final:public JPH::BroadPhaseLayerInterface {
public:
  JPH::uint GetNumBroadPhaseLayers()const override{return Count;}
  JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer layer)const override{
    return layer==NonMoving?NonMovingBroad:MovingBroad;
  }
#if defined(JPH_EXTERNAL_PROFILE) || defined(JPH_PROFILE_ENABLED)
  const char *GetBroadPhaseLayerName(JPH::BroadPhaseLayer layer)const override{
    return layer==NonMovingBroad?"NON_MOVING":"MOVING";
  }
#endif
};
class ObjectVsBroadPhase final:public JPH::ObjectVsBroadPhaseLayerFilter {
public:
  bool ShouldCollide(JPH::ObjectLayer layer,JPH::BroadPhaseLayer broad)const override{
    return layer==Moving || broad==MovingBroad;
  }
};
class ObjectPair final:public JPH::ObjectLayerPairFilter {
public:
  bool ShouldCollide(JPH::ObjectLayer a,JPH::ObjectLayer b)const override{
    return a==Moving || b==Moving;
  }
};
}
#endif
}
struct trg_engine {
  struct FallbackBody {
    trg_engine_shape shape=TRG_ENGINE_BOX;
    trg_vec3 position{},velocity{},half_extent{};
    float inverse_mass=0.0f;
    bool is_static=false;
  };
  trg_fixed_clock clock{};
  trg_vec3 gravity{0,-9.81f,0};
  uint32_t next_body_id=1;
  std::unordered_map<uint32_t,FallbackBody> fallback_bodies;
#if defined(TRG_ENGINE_HAS_JOLT)
  std::unique_ptr<JPH::TempAllocatorImpl> temp_allocator;
  std::unique_ptr<JPH::JobSystemThreadPool> job_system;
  Layers::BroadPhase broad_phase;
  Layers::ObjectVsBroadPhase object_vs_broad_phase;
  Layers::ObjectPair object_pair;
  std::unordered_map<uint32_t,JPH::BodyID> bodies;
  JPH::PhysicsSystem physics;
#endif
#if defined(TRG_ENGINE_HAS_RAYLIB)
  std::unordered_map<int,Model> models;
  int next_model_id=1;
  trg_camera3d camera{{0,5,10},{0,0,0},{0,1,0},45.0f,0};
  bool window_open=false;
#endif
};
extern "C" {
trg_vec3 trg_vec3_add(trg_vec3 a,trg_vec3 b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
trg_vec3 trg_vec3_sub(trg_vec3 a,trg_vec3 b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
trg_vec3 trg_vec3_scale(trg_vec3 v,float s){return {v.x*s,v.y*s,v.z*s};}
float trg_vec3_dot(trg_vec3 a,trg_vec3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
trg_vec3 trg_vec3_cross(trg_vec3 a,trg_vec3 b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
float trg_vec3_length(trg_vec3 v){return std::sqrt(trg_vec3_dot(v,v));}
trg_vec3 trg_vec3_normalize(trg_vec3 v){float n=trg_vec3_length(v);return n>kEpsilon?trg_vec3_scale(v,1.0f/n):trg_vec3{0,0,0};}
trg_quat trg_quat_identity(void){return {0,0,0,1};}
trg_quat trg_quat_from_axis_angle(trg_vec3 axis,float radians){
  axis=trg_vec3_normalize(axis);
  if(trg_vec3_length(axis)<=kEpsilon)return trg_quat_identity();
  const float half=radians*0.5f,s=std::sin(half);
  return quat_normalize({axis.x*s,axis.y*s,axis.z*s,std::cos(half)});
}
trg_quat trg_quat_multiply(trg_quat a,trg_quat b){
  return quat_normalize({
    a.w*b.x+a.x*b.w+a.y*b.z-a.z*b.y,
    a.w*b.y-a.x*b.z+a.y*b.w+a.z*b.x,
    a.w*b.z+a.x*b.y-a.y*b.x+a.z*b.w,
    a.w*b.w-a.x*b.x-a.y*b.y-a.z*b.z});
}
trg_vec3 trg_quat_rotate_vec3(trg_quat q,trg_vec3 v){
  q=quat_normalize(q);trg_vec3 u{q.x,q.y,q.z};
  trg_vec3 uv=trg_vec3_cross(u,v),uuv=trg_vec3_cross(u,uv);
  return trg_vec3_add(v,trg_vec3_add(trg_vec3_scale(uv,2*q.w),trg_vec3_scale(uuv,2)));
}
trg_mat4 trg_mat4_identity(void){
  trg_mat4 r{};r.m[0]=r.m[5]=r.m[10]=r.m[15]=1;return r;
}
trg_mat4 trg_mat4_translation(trg_vec3 v){
  trg_mat4 r=trg_mat4_identity();r.m[12]=v.x;r.m[13]=v.y;r.m[14]=v.z;return r;
}
trg_mat4 trg_mat4_scale(trg_vec3 v){
  trg_mat4 r{};r.m[0]=v.x;r.m[5]=v.y;r.m[10]=v.z;r.m[15]=1;return r;
}
trg_mat4 trg_mat4_from_quat(trg_quat q){
  q=quat_normalize(q);const float xx=q.x*q.x,yy=q.y*q.y,zz=q.z*q.z;
  const float xy=q.x*q.y,xz=q.x*q.z,yz=q.y*q.z,wx=q.w*q.x,wy=q.w*q.y,wz=q.w*q.z;
  trg_mat4 r=trg_mat4_identity();
  r.m[0]=1-2*(yy+zz);r.m[1]=2*(xy+wz);r.m[2]=2*(xz-wy);
  r.m[4]=2*(xy-wz);r.m[5]=1-2*(xx+zz);r.m[6]=2*(yz+wx);
  r.m[8]=2*(xz+wy);r.m[9]=2*(yz-wx);r.m[10]=1-2*(xx+yy);return r;
}
trg_mat4 trg_mat4_perspective(float fov,float aspect,float near_plane,float far_plane){
  trg_mat4 r{};if(!std::isfinite(fov)||!std::isfinite(aspect)||!std::isfinite(near_plane)||!std::isfinite(far_plane)||fov<=0||fov>=3.14159265f||aspect<=0||near_plane<=0||far_plane<=near_plane)return r;
  const float f=1.0f/std::tan(fov*0.5f);r.m[0]=f/aspect;r.m[5]=f;
  r.m[10]=(far_plane+near_plane)/(near_plane-far_plane);r.m[11]=-1;
  r.m[14]=(2*far_plane*near_plane)/(near_plane-far_plane);return r;
}
trg_mat4 trg_mat4_look_at(trg_vec3 eye,trg_vec3 target,trg_vec3 up){
  const trg_vec3 forward=trg_vec3_normalize(trg_vec3_sub(target,eye));
  const trg_vec3 side=trg_vec3_normalize(trg_vec3_cross(forward,up));
  const trg_vec3 corrected_up=trg_vec3_cross(side,forward);
  trg_mat4 r=trg_mat4_identity();
  r.m[0]=side.x;r.m[4]=side.y;r.m[8]=side.z;
  r.m[1]=corrected_up.x;r.m[5]=corrected_up.y;r.m[9]=corrected_up.z;
  r.m[2]=-forward.x;r.m[6]=-forward.y;r.m[10]=-forward.z;
  r.m[12]=-trg_vec3_dot(side,eye);r.m[13]=-trg_vec3_dot(corrected_up,eye);r.m[14]=trg_vec3_dot(forward,eye);return r;
}
trg_mat4 trg_mat4_multiply(trg_mat4 a,trg_mat4 b){
  trg_mat4 r{};
  for(int c=0;c<4;++c)for(int row=0;row<4;++row)for(int k=0;k<4;++k)
    r.m[c*4+row]+=a.m[k*4+row]*b.m[c*4+k];
  return r;
}
trg_vec3 trg_mat4_transform_point(trg_mat4 m,trg_vec3 p){
  float x=m.m[0]*p.x+m.m[4]*p.y+m.m[8]*p.z+m.m[12];
  float y=m.m[1]*p.x+m.m[5]*p.y+m.m[9]*p.z+m.m[13];
  float z=m.m[2]*p.x+m.m[6]*p.y+m.m[10]*p.z+m.m[14];
  float w=m.m[3]*p.x+m.m[7]*p.y+m.m[11]*p.z+m.m[15];
  if(std::abs(w)>kEpsilon&&std::abs(w-1)>kEpsilon)return {x/w,y/w,z/w};
  return {x,y,z};
}
int trg_fixed_clock_init(trg_fixed_clock *c,double hz,uint32_t cap){
  if(!c||!std::isfinite(hz)||hz<=0||hz>1000||cap==0)return 0;
  c->fixed_delta=1.0/hz;c->accumulator=0;c->max_frame_delta=0.25;c->max_substeps=cap;return 1;
}
uint32_t trg_fixed_clock_advance(trg_fixed_clock *c,double dt){
  if(!c||c->fixed_delta<=0||!std::isfinite(dt)||dt<0)return 0;
  c->accumulator+=std::min(dt,c->max_frame_delta);
  const double cap=c->fixed_delta*c->max_substeps;
  c->accumulator=std::min(c->accumulator,cap);
  uint32_t steps=0;
  while(c->accumulator+1e-12>=c->fixed_delta&&steps<c->max_substeps){
    c->accumulator-=c->fixed_delta;++steps;
  }
  return steps;
}
double trg_fixed_clock_alpha(const trg_fixed_clock *c){
  return !c||c->fixed_delta<=0?0:std::clamp(c->accumulator/c->fixed_delta,0.0,1.0);
}
trg_engine_config trg_engine_default_config(void){return {{0,-9.81f,0},60.0,8,65536,0};}
trg_engine *trg_engine_create(const trg_engine_config *input){
  trg_engine_config c=input?*input:trg_engine_default_config();
  std::unique_ptr<trg_engine> e(new(std::nothrow) trg_engine());
  if(!e)return nullptr;
  if(!trg_fixed_clock_init(&e->clock,c.fixed_hz>0?c.fixed_hz:60.0,c.max_substeps?c.max_substeps:8))return nullptr;
  e->gravity=c.gravity;
#if defined(TRG_ENGINE_HAS_JOLT)
  static std::once_flag jolt_once;
  std::call_once(jolt_once,[]{
    JPH::RegisterDefaultAllocator();JPH::Factory::sInstance=new JPH::Factory();JPH::RegisterTypes();
  });
  e->temp_allocator.reset(new(std::nothrow) JPH::TempAllocatorImpl(16*1024*1024));
  const unsigned hw=std::thread::hardware_concurrency();
  const int workers=static_cast<int>(c.worker_threads?c.worker_threads:(hw>1?hw-1:1));
  e->job_system.reset(new(std::nothrow) JPH::JobSystemThreadPool(JPH::cMaxPhysicsJobs,JPH::cMaxPhysicsBarriers,workers));
  if(!e->temp_allocator||!e->job_system)return nullptr;
  e->physics.Init(std::max<uint32_t>(c.max_bodies,1024),0,65536,65536,
    e->broad_phase,e->object_vs_broad_phase,e->object_pair);
  e->physics.SetGravity(JPH::Vec3(c.gravity.x,c.gravity.y,c.gravity.z));
#endif
  return e.release();
}
void trg_engine_destroy(trg_engine *e){
  if(!e)return;
#if defined(TRG_ENGINE_HAS_RAYLIB)
  for(auto &m:e->models)if(IsModelValid(m.second))UnloadModel(m.second);
  if(e->window_open)CloseWindow();
#endif
  delete e;
}
int trg_engine_has_physics(const trg_engine *){
#if defined(TRG_ENGINE_HAS_JOLT)
  return 1;
#else
  return 0;
#endif
}
int trg_engine_has_renderer(const trg_engine *){
#if defined(TRG_ENGINE_HAS_RAYLIB)
  return 1;
#else
  return 0;
#endif
}
uint32_t trg_engine_add_body(trg_engine *e,trg_engine_shape shape,trg_vec3 p,trg_vec3 d,float mass,int is_static){
#if defined(TRG_ENGINE_HAS_JOLT)
  if(!e||!std::isfinite(mass)||mass<0)return 0;
  JPH::ShapeRefC s;
  if(shape==TRG_ENGINE_BOX){
    if(d.x<=0||d.y<=0||d.z<=0)return 0;
    s=new JPH::BoxShape(JPH::Vec3(d.x*0.5f,d.y*0.5f,d.z*0.5f));
  }else if(shape==TRG_ENGINE_SPHERE){
    if(d.x<=0)return 0;s=new JPH::SphereShape(d.x);
  }else return 0;
  const auto layer=is_static?Layers::NonMoving:Layers::Moving;
  const auto motion=is_static?JPH::EMotionType::Static:JPH::EMotionType::Dynamic;
  JPH::BodyCreationSettings settings(s,JPH::RVec3(p.x,p.y,p.z),JPH::Quat::sIdentity(),motion,layer);
  if(!is_static){
    if(mass<=0.0f)return 0;
    settings.mOverrideMassProperties=JPH::EOverrideMassProperties::CalculateInertia;
    settings.mMassPropertiesOverride.mMass=mass;
  }
  auto &bi=e->physics.GetBodyInterface();JPH::Body *body=bi.CreateBody(settings);
  if(!body)return 0;
  JPH::BodyID native=body->GetID();
  bi.AddBody(native,is_static?JPH::EActivation::DontActivate:JPH::EActivation::Activate);
  const uint32_t id=e->next_body_id++;e->bodies.emplace(id,native);return id;
#else
  if(!e||!std::isfinite(p.x)||!std::isfinite(p.y)||!std::isfinite(p.z)||
     !std::isfinite(d.x)||!std::isfinite(d.y)||!std::isfinite(d.z)||
     !std::isfinite(mass)||mass<0)return 0;
  if(shape!=TRG_ENGINE_BOX&&shape!=TRG_ENGINE_SPHERE)return 0;
  if(d.x<=0||(shape==TRG_ENGINE_BOX&&(d.y<=0||d.z<=0))||(!is_static&&mass<=0))return 0;
  trg_engine::FallbackBody body{};
  body.shape=shape;body.position=p;body.half_extent=shape==TRG_ENGINE_BOX?
    trg_vec3{d.x*.5f,d.y*.5f,d.z*.5f}:trg_vec3{d.x,d.x,d.x};
  body.inverse_mass=is_static?0.0f:1.0f/mass;body.is_static=is_static;
  const uint32_t id=e->next_body_id++;
  e->fallback_bodies.emplace(id,body);return id;
#endif
}
int trg_engine_set_velocity(trg_engine *e,uint32_t id,trg_vec3 v){
#if defined(TRG_ENGINE_HAS_JOLT)
  if(!e)return 0;auto i=e->bodies.find(id);if(i==e->bodies.end())return 0;
  e->physics.GetBodyInterface().SetLinearVelocity(i->second,JPH::Vec3(v.x,v.y,v.z));return 1;
#else
  if(!e||!std::isfinite(v.x)||!std::isfinite(v.y)||!std::isfinite(v.z))return 0;
  auto i=e->fallback_bodies.find(id);if(i==e->fallback_bodies.end()||i->second.is_static)return 0;
  i->second.velocity=v;return 1;
#endif
}
int trg_engine_get_position(const trg_engine *e,uint32_t id,trg_vec3 *p){
#if defined(TRG_ENGINE_HAS_JOLT)
  if(!e||!p)return 0;auto i=e->bodies.find(id);if(i==e->bodies.end())return 0;
  auto v=e->physics.GetBodyInterface().GetPosition(i->second);
  *p={static_cast<float>(v.GetX()),static_cast<float>(v.GetY()),static_cast<float>(v.GetZ())};return 1;
#else
  if(!e||!p)return 0;auto i=e->fallback_bodies.find(id);if(i==e->fallback_bodies.end())return 0;
  *p=i->second.position;return 1;
#endif
}
uint32_t trg_engine_step(trg_engine *e,double dt){
  if(!e)return 0;uint32_t steps=trg_fixed_clock_advance(&e->clock,dt);
#if defined(TRG_ENGINE_HAS_JOLT)
  for(uint32_t i=0;i<steps;++i)e->physics.Update(static_cast<float>(e->clock.fixed_delta),1,*e->temp_allocator,*e->job_system);
#else
  const float h=static_cast<float>(e->clock.fixed_delta);
  for(uint32_t step=0;step<steps;++step){
    for(auto &entry:e->fallback_bodies){
      auto &b=entry.second;if(b.is_static)continue;
      b.velocity=trg_vec3_add(b.velocity,trg_vec3_scale(e->gravity,h));
      b.position=trg_vec3_add(b.position,trg_vec3_scale(b.velocity,h));
    }
    // Bounded, deterministic AABB contact fallback. Jolt remains the high-fidelity
    // option; this path keeps basic rigid-body simulations usable without dependencies.
    for(auto a=e->fallback_bodies.begin();a!=e->fallback_bodies.end();++a){
      auto b=a;++b;
      for(;b!=e->fallback_bodies.end();++b){
        auto &x=a->second;auto &y=b->second;
        if(x.inverse_mass+y.inverse_mass<=0)continue;
        const trg_vec3 delta=trg_vec3_sub(y.position,x.position);
        const float px=x.half_extent.x+y.half_extent.x-std::abs(delta.x);
        const float py=x.half_extent.y+y.half_extent.y-std::abs(delta.y);
        const float pz=x.half_extent.z+y.half_extent.z-std::abs(delta.z);
        if(px<=0||py<=0||pz<=0)continue;
        int axis=0;float penetration=px;
        if(py<penetration){axis=1;penetration=py;}
        if(pz<penetration){axis=2;penetration=pz;}
        const float inv=x.inverse_mass+y.inverse_mass;
        const float sign=(axis==0?delta.x:(axis==1?delta.y:delta.z))>=0?1.0f:-1.0f;
        trg_vec3 normal{axis==0?sign:0,axis==1?sign:0,axis==2?sign:0};
        const trg_vec3 correction=trg_vec3_scale(normal,penetration*0.8f/inv);
        x.position=trg_vec3_sub(x.position,trg_vec3_scale(correction,x.inverse_mass));
        y.position=trg_vec3_add(y.position,trg_vec3_scale(correction,y.inverse_mass));
        const float relative=trg_vec3_dot(trg_vec3_sub(y.velocity,x.velocity),normal);
        if(relative<0){
          const float impulse=-(1.05f*relative)/inv;
          x.velocity=trg_vec3_sub(x.velocity,trg_vec3_scale(normal,impulse*x.inverse_mass));
          y.velocity=trg_vec3_add(y.velocity,trg_vec3_scale(normal,impulse*y.inverse_mass));
        }
      }
    }
  }
#endif
  return steps;
}
int trg_engine_open_window(trg_engine *e,int w,int h,const char *title){
#if defined(TRG_ENGINE_HAS_RAYLIB)
  if(!e||w<=0||h<=0||e->window_open)return 0;
  SetConfigFlags(FLAG_MSAA_4X_HINT|FLAG_WINDOW_RESIZABLE);
  InitWindow(w,h,title&&*title?title:"TRG Game");e->window_open=IsWindowReady();return e->window_open?1:0;
#else
  (void)e;(void)w;(void)h;(void)title;return 0;
#endif
}
void trg_engine_set_camera(trg_engine *e,const trg_camera3d *c){
#if defined(TRG_ENGINE_HAS_RAYLIB)
  if(e&&c)e->camera=*c;
#else
  (void)e;(void)c;
#endif
}
int trg_engine_load_model(trg_engine *e,const char *path){
#if defined(TRG_ENGINE_HAS_RAYLIB)
  if(!e||!e->window_open||!path||!*path)return 0;
  Model m=LoadModel(path);if(!IsModelValid(m))return 0;
  int id=e->next_model_id++;e->models.emplace(id,m);return id;
#else
  (void)e;(void)path;return 0;
#endif
}
void trg_engine_begin_frame(trg_engine *e){
#if defined(TRG_ENGINE_HAS_RAYLIB)
  if(!e||!e->window_open)return;
  BeginDrawing();ClearBackground(RAYWHITE);
  Camera3D c{};c.position={e->camera.position.x,e->camera.position.y,e->camera.position.z};
  c.target={e->camera.target.x,e->camera.target.y,e->camera.target.z};
  c.up={e->camera.up.x,e->camera.up.y,e->camera.up.z};
  c.fovy=e->camera.vertical_fov_degrees;c.projection=e->camera.orthographic?CAMERA_ORTHOGRAPHIC:CAMERA_PERSPECTIVE;
  BeginMode3D(c);
#else
  (void)e;
#endif
}
void trg_engine_draw_model(trg_engine *e,int id,trg_vec3 p,trg_vec3 axis,float angle,float scale){
#if defined(TRG_ENGINE_HAS_RAYLIB)
  if(!e||!e->window_open)return;auto i=e->models.find(id);if(i==e->models.end())return;
  DrawModelEx(i->second,{p.x,p.y,p.z},{axis.x,axis.y,axis.z},angle,{scale,scale,scale},WHITE);
#else
  (void)e;(void)id;(void)p;(void)axis;(void)angle;(void)scale;
#endif
}
int trg_engine_draw_model_instances(trg_engine *e,int id,const trg_mat4 *transforms,uint32_t count){
#if defined(TRG_ENGINE_HAS_RAYLIB)
  if(!e||!e->window_open||!transforms||count==0||count>static_cast<uint32_t>(std::numeric_limits<int>::max()))return 0;
  auto found=e->models.find(id);if(found==e->models.end())return 0;
  std::vector<Matrix> native;native.reserve(count);
  for(uint32_t i=0;i<count;++i){
    const float *v=transforms[i].m;Matrix m{};
    m.m0=v[0];m.m1=v[1];m.m2=v[2];m.m3=v[3];
    m.m4=v[4];m.m5=v[5];m.m6=v[6];m.m7=v[7];
    m.m8=v[8];m.m9=v[9];m.m10=v[10];m.m11=v[11];
    m.m12=v[12];m.m13=v[13];m.m14=v[14];m.m15=v[15];native.push_back(m);
  }
  Model &model=found->second;
  for(int mesh=0;mesh<model.meshCount;++mesh){
    const int material=model.meshMaterial[mesh];
    if(material>=0&&material<model.materialCount)
      DrawMeshInstanced(model.meshes[mesh],model.materials[material],native.data(),static_cast<int>(native.size()));
  }
  return 1;
#else
  (void)e;(void)id;(void)transforms;(void)count;return 0;
#endif
}
void trg_engine_end_frame(trg_engine *e){
#if defined(TRG_ENGINE_HAS_RAYLIB)
  if(e&&e->window_open){EndMode3D();EndDrawing();}
#else
  (void)e;
#endif
}
void trg_engine_close_window(trg_engine *e){
#if defined(TRG_ENGINE_HAS_RAYLIB)
  if(e&&e->window_open){CloseWindow();e->window_open=false;}
#else
  (void)e;
#endif
}
}
