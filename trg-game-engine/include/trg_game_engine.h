#ifndef TRG_GAME_ENGINE_H
#define TRG_GAME_ENGINE_H
#include <stddef.h>
#include <stdint.h>
#if defined(_WIN32) && defined(TRG_GAME_ENGINE_SHARED)
# if defined(TRG_GAME_ENGINE_BUILD)
#  define TRG_GAME_API __declspec(dllexport)
# else
#  define TRG_GAME_API __declspec(dllimport)
# endif
#else
# define TRG_GAME_API
#endif
#ifdef __cplusplus
extern "C" {
#endif
typedef struct trg_vec2 { float x,y; } trg_vec2;
typedef struct trg_vec3 { float x,y,z; } trg_vec3;
typedef struct trg_vec4 { float x,y,z,w; } trg_vec4;
typedef struct trg_quat { float x,y,z,w; } trg_quat;
/* Column-major 4x4 matrix. */
typedef struct trg_mat4 { float m[16]; } trg_mat4;
typedef struct trg_camera3d {
  trg_vec3 position,target,up;
  float vertical_fov_degrees;
  int orthographic;
} trg_camera3d;
typedef struct trg_fixed_clock {
  double fixed_delta,accumulator,max_frame_delta;
  uint32_t max_substeps;
} trg_fixed_clock;
typedef struct trg_engine trg_engine;
typedef struct trg_engine_config {
  trg_vec3 gravity;
  double fixed_hz;
  uint32_t max_substeps,max_bodies,worker_threads;
} trg_engine_config;
typedef enum trg_engine_shape { TRG_ENGINE_BOX=0,TRG_ENGINE_SPHERE=1 } trg_engine_shape;
TRG_GAME_API trg_vec3 trg_vec3_add(trg_vec3 a,trg_vec3 b);
TRG_GAME_API trg_vec3 trg_vec3_sub(trg_vec3 a,trg_vec3 b);
TRG_GAME_API trg_vec3 trg_vec3_scale(trg_vec3 value,float scale);
TRG_GAME_API float trg_vec3_dot(trg_vec3 a,trg_vec3 b);
TRG_GAME_API trg_vec3 trg_vec3_cross(trg_vec3 a,trg_vec3 b);
TRG_GAME_API float trg_vec3_length(trg_vec3 value);
TRG_GAME_API trg_vec3 trg_vec3_normalize(trg_vec3 value);
TRG_GAME_API trg_quat trg_quat_identity(void);
TRG_GAME_API trg_quat trg_quat_from_axis_angle(trg_vec3 axis,float radians);
TRG_GAME_API trg_quat trg_quat_multiply(trg_quat a,trg_quat b);
TRG_GAME_API trg_vec3 trg_quat_rotate_vec3(trg_quat rotation,trg_vec3 value);
TRG_GAME_API trg_mat4 trg_mat4_identity(void);
TRG_GAME_API trg_mat4 trg_mat4_translation(trg_vec3 offset);
TRG_GAME_API trg_mat4 trg_mat4_scale(trg_vec3 scale);
TRG_GAME_API trg_mat4 trg_mat4_from_quat(trg_quat rotation);
TRG_GAME_API trg_mat4 trg_mat4_perspective(float vertical_fov_radians,float aspect,float near_plane,float far_plane);
TRG_GAME_API trg_mat4 trg_mat4_look_at(trg_vec3 eye,trg_vec3 target,trg_vec3 up);
TRG_GAME_API trg_mat4 trg_mat4_multiply(trg_mat4 a,trg_mat4 b);
TRG_GAME_API trg_vec3 trg_mat4_transform_point(trg_mat4 matrix,trg_vec3 point);
TRG_GAME_API int trg_fixed_clock_init(trg_fixed_clock *clock,double hz,uint32_t max_substeps);
TRG_GAME_API uint32_t trg_fixed_clock_advance(trg_fixed_clock *clock,double frame_delta);
TRG_GAME_API double trg_fixed_clock_alpha(const trg_fixed_clock *clock);
TRG_GAME_API trg_engine_config trg_engine_default_config(void);
TRG_GAME_API trg_engine *trg_engine_create(const trg_engine_config *config);
TRG_GAME_API void trg_engine_destroy(trg_engine *engine);
TRG_GAME_API int trg_engine_has_physics(const trg_engine *engine);
TRG_GAME_API int trg_engine_has_renderer(const trg_engine *engine);
TRG_GAME_API uint32_t trg_engine_add_body(trg_engine *engine,trg_engine_shape shape,trg_vec3 position,trg_vec3 dimensions,float mass,int is_static);
TRG_GAME_API int trg_engine_set_velocity(trg_engine *engine,uint32_t body,trg_vec3 velocity);
TRG_GAME_API int trg_engine_get_position(const trg_engine *engine,uint32_t body,trg_vec3 *position);
TRG_GAME_API uint32_t trg_engine_step(trg_engine *engine,double frame_delta);
TRG_GAME_API int trg_engine_open_window(trg_engine *engine,int width,int height,const char *title);
TRG_GAME_API void trg_engine_set_camera(trg_engine *engine,const trg_camera3d *camera);
TRG_GAME_API int trg_engine_load_model(trg_engine *engine,const char *path);
TRG_GAME_API void trg_engine_begin_frame(trg_engine *engine);
TRG_GAME_API void trg_engine_draw_model(trg_engine *engine,int model_id,trg_vec3 position,trg_vec3 axis,float angle_degrees,float scale);
TRG_GAME_API int trg_engine_draw_model_instances(trg_engine *engine,int model_id,const trg_mat4 *transforms,uint32_t instance_count);
TRG_GAME_API void trg_engine_end_frame(trg_engine *engine);
TRG_GAME_API void trg_engine_close_window(trg_engine *engine);
#ifdef __cplusplus
}
#endif
#endif
