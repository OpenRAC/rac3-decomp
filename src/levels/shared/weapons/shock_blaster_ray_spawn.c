#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/variants/levels/shared/weapons/shock_blaster_ray_spawn.h"

/* declarations of src/levels/shared/L01_00363E68.c that these functions use (the file was cut here) */
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec3_cross(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_365E28;
extern void dir_from_angles(V4_365E28 *v, f32 a, f32 b, f32 c);
typedef int s128 __attribute__((mode(TI)));
extern void vec_scale(s128 *, s128 *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 timer_tick(void *);

/* localdecomp:start func_L01_0036AA60 */
#include "vu0.h"
typedef struct {
    u8 p0[0x10]; s128 pos; u8 state; u8 p21[15];
    u8 opacity; u8 mode; u16 distance; u16 flags; u8 p36[0x32];
    void *data;
} ShockRayMoby;
typedef struct {
    s128 pos; u8 p10[0x10]; s128 velocity; s32 p30;
    s32 arg; s32 time; f32 step; u8 p40[0x10]; s128 target; f32 value;
} ShockRayVars;
/* Spawns a Shock Blaster ray (class 0x1862) ending at `end`, with its tail starting behind
   `muzzle` and creeping along `direction`; it lasts 12 frames. Bursts embers at the far end and
   returns the moby, or 0 if none was free. */
ShockRayMoby *shock_blaster_ray_spawn(s128 *muzzle, s128 *direction, s128 *end, s32 arg, f32 angle) {
    extern ShockRayMoby *moby_spawn(s32, s32);
    extern void vec_set_length(void *, void *, f32);
    extern void shock_blaster_ray_end(void *);
    s128 tail_offset;
    s128 *end_pos;
    ShockRayMoby *ray;
    ShockRayVars *ray_vars;
    ray = moby_spawn(0x1862, 0x80);
    if (ray) {
        ray_vars = ray->data;
        end_pos = &ray->pos;
        ray->opacity = 255;
        ray->state = 0;
        ray->distance = 255;
        ray->mode = 1;
        ray->flags |= 0x41;
        vec_set_length(&ray_vars->velocity, direction, 0.16000001f);
        ray_vars->pos = *muzzle;
        ray->pos = *end;
        vec_set_length(&tail_offset, &ray_vars->velocity, -1.5f);
        vec_add_ab(&ray_vars->target, muzzle, &tail_offset);
        ray_vars->value = angle;
        ray_vars->arg = arg;
        ray_vars->step = 0.083333336f;
        ray_vars->time = 12;
        shock_blaster_ray_end(end_pos);
    }
    return ray;
}

/* localdecomp:end func_L01_0036AA60 */

/* localdecomp:start func_L01_0036AB88 */
#include "vu0.h"
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 *sparkle_textures[];
extern u8 *particle_type_textures[];
/* Update of a Shock Blaster ray: advances its tail, removes the moby when its timer ends or it
   leaves the level bounds, and on the first state spawns sparkles at the end, glows along the
   ray and queues the ribbon drawing. */
void shock_blaster_ray_update(u8 *ray) {
    extern void gravity_direction(void *, void *, s32);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 timer_tick(void *);
    extern void moby_remove(void *);
    extern void vec_set_length(void *, void *, f32);
    extern s32 rand_below(s32);
    extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void shock_blaster_ray_ribbon(u8 *);
    extern void draw_callback_add(void (*)(u8 *), u8 *);
    extern f32 rand_range(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    vu0_v4 samples[3];
    vu0_v4 near_end, point;
    u8 *ray_vars = *(u8 **)(ray + 0x68);
    u8 *particle;
    s32 rotation, count, i;
    f32 t, angle, size;
    samples[0] = *(vu0_v4 *)(ray + 0x10);
    gravity_direction(ray + 0x10, &samples[1], 1);
    samples[2] = *(vu0_v4 *)(ray + 0x10);
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(ray + 0x10, ray + 0x10);
        vec_copy_unless_flag(ray_vars + 0x50, ray_vars + 0x50);
        vec_copy_unless_flag(ray_vars, ray_vars);
    }
    if (ray[0x20] == 0) {
        vec_add_ab(ray_vars + 0x50, ray_vars + 0x50, ray_vars + 0x20);
        if (timer_tick(ray_vars + 0x38)) {
            moby_remove(ray);
            return;
        }
        vec_set_length(&near_end, ray_vars + 0x20, -0.5f);
        vec_add_ba(&near_end, ray + 0x10, &near_end);
        rotation = rand_below(255);
        particle = particle_spawn_flame(&near_end, zero_vector, 2, 0x202080, rotation, 32, 16, 420000.0f, 420000.0f, 0.0f, 2);
        if (particle) particle[2] = *sparkle_textures[0];
        rotation = (rotation + 128) % 255;
        particle = particle_spawn_flame(&near_end, zero_vector, 2, 0x204080, rotation, 32, 16, 420000.0f, 420000.0f, 0.0f, 2);
        if (particle) particle[2] = *sparkle_textures[0];
        draw_callback_add(shock_blaster_ray_ribbon, ray);
        for (i = 1; i >= 0; i--) {
            s32 spin;
            f32 inner_size;
            t = rand_range(0.0f, 1.0f);
            vec3_lerp(&point, ray_vars, &near_end, t);
            spin = rand_below(255);
            angle = -(*(f32 *)(ray_vars + 0x60) * 180.0f / 3.1415927410125732f);
            size = 1.8f - angle * 0.01f * 5.0f;
            count = (s32)(t * 20.0f - angle);
            if (count >= 10) count = 9;
            else if (count <= 1) count = 2;
            point.x += rand_range_signed(0.0f, 0.04f);
            point.y += rand_range_signed(0.0f, 0.04f);
            point.z += rand_range_signed(0.0f, 0.04f);
            inner_size = size * 0.2f * 210000.0f;
            count = (count * 5 + 2) / 6;
            angle = angle * 5.0f * 0.0004000000189989805f;
            { u8 *spark = particle_spawn_flame(&point, ray_vars + 0x20, count, 0xFF1010, spin, 48, 0, size * 210000.0f, inner_size, angle, 2);
            if (spark) spark[2] = *particle_type_textures[91]; }
            size *= 0.5f;
            inner_size = size * 0.2f * 210000.0f;
            { u8 *spark = particle_spawn_flame(&point, ray_vars + 0x20, count, 0x808080, spin, 48, 0, size * 210000.0f, inner_size, angle, 2);
            if (spark) spark[2] = *particle_type_textures[91]; }
        }
    }
    if (*(f32 *)(ray + 0x10) < 2.0f || *(f32 *)(ray + 0x10) > 1021.0f ||
        *(f32 *)(ray + 0x14) < 2.0f || *(f32 *)(ray + 0x14) > 1021.0f ||
        *(f32 *)(ray + 0x18) < 2.0f || *(f32 *)(ray + 0x18) > 1021.0f) moby_remove(ray);
}
/* localdecomp:end func_L01_0036AB88 */

/* localdecomp:start func_L01_0036B078 */
#include "vu0.h"
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) V_0036B078;
typedef struct { V_0036B078 pos[4]; u32 color[4]; float uv[8]; u8 tail[0x20]; } ShockRayQuad;
extern s32 shock_ray_ribbon_texture, shock_ray_inner_texture;
__asm__(".extern D_L01_001DD804, 4");
extern V_0036B078 camera_position;
/* Draws a Shock Blaster ray's ribbons, fading with its remaining time: a scrolling strip in two
   halves narrowing toward the far point, then a second narrower one in another texture. */
void shock_blaster_ray_ribbon(u8 *ray) {
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length_0036B078(void *, void *, float);
    extern void fx_quad_draw(void *, s32, s32);
    ShockRayQuad quad;
    V_0036B078 from_camera, half_span, middle, side, tmp;
    u8 *ray_vars = *(u8 **)(ray+0x68);
    float alpha;
    s32 i;
    if (!ray || ray[0x20] == 0xFE || ray[0x20] == 0xFD || !ray_vars) return;
    alpha = (float)*(s32 *)(ray_vars+0x38) * *(float *)(ray_vars+0x3C);
    fx_quad_setup(&quad,shock_ray_ribbon_texture,0,128);
    quad.color[0] = quad.color[1] = ((s32)(alpha*64.0f)<<24)|0x4080FF;
    quad.color[2] = quad.color[3] = ((s32)(alpha*64.0f)<<24)|0x909090;
    quad.uv[0]=0; quad.uv[1]=0; quad.uv[2]=0; quad.uv[3]=1;
    quad.uv[4]=1; quad.uv[5]=0; quad.uv[6]=1; quad.uv[7]=1;
    for (i=0;i<4;i++) {
        quad.uv[i*2] += *(float *)(ray_vars+0x30);
        if (quad.uv[i*2]>=7.0f) quad.uv[i*2]-=7.0f;
    }
    *(float *)(ray_vars+0x30)+=0.1f;
    if (*(float *)(ray_vars+0x30)>=4.0f) *(float *)(ray_vars+0x30)-=4.0f;
    vec_sub_ab(&from_camera, (V_0036B078 *)(ray+0x10), &camera_position);
    vec_sub_ba(&half_span, (V_0036B078 *)(ray_vars+0x50), (V_0036B078 *)(ray+0x10));
    vec_scale((s128 *)&half_span,(s128 *)&half_span,0.5f);
    vec_add_ba(&middle, (V_0036B078 *)(ray+0x10), &half_span);
    /* The ribbon's width direction is perpendicular to both the view and the ray. */
    vec3_cross(&side,&from_camera,&half_span);
    vec_set_length_0036B078(&side,&side,1.4f);
    vec_add_ba(&(quad.pos[0]), (V_0036B078 *)(ray+0x10), &side);
    vec_sub_ab(&(quad.pos[1]), (V_0036B078 *)(ray+0x10), &side);
    vec_set_length_0036B078(&side,&side,0.6f);
    vec_add_ba(&(quad.pos[2]), &middle, &side);
    vec_sub_ab(&(quad.pos[3]), &middle, &side);
    fx_quad_draw(&quad,0,0);
    quad.color[0]=quad.color[2]; quad.color[1]=quad.color[3];
    quad.color[2]=quad.color[3]=0x804020;
    quad.pos[0]=quad.pos[2]; quad.pos[1]=quad.pos[3];
    vec_add_ba(&(quad.pos[2]), &(quad.pos[2]), &half_span);
    vec_add_ab(&(quad.pos[3]), &(quad.pos[3]), &half_span);
    fx_quad_draw(&quad,0,0);
    fx_quad_setup(&quad,shock_ray_inner_texture,1,128);
    quad.uv[0]=0; quad.uv[1]=0; quad.uv[2]=0; quad.uv[3]=1;
    quad.uv[4]=1; quad.uv[5]=0;
    quad.color[0]=quad.color[1]=((s32)(alpha*64.0f)<<24)|0x40FF;
    quad.uv[6]=1; quad.uv[7]=1;
    quad.color[2]=quad.color[3]=0x40FF;
    vec_set_length_0036B078(&side,&side,0.6f);
    vec_add_ba(&(quad.pos[0]), (V_0036B078 *)(ray+0x10), &side);
    __asm__("lqc2 $vf1,%1\n\tsqc2 $vf1,%0" : "=m"(tmp) : "m"(*(V_0036B078 *)(ray+0x10)) : "vf1");
    vec_sub_ab(&(quad.pos[1]), (V_0036B078 *)(ray+0x10), &side);
    __asm__("lqc2 $vf2, %1\n\tlqc2 $vf1, %2\n\tvadd.xyz $vf1, $vf2, $vf1\n\tsqc2 $vf1, %0" : "=m"(middle) : "m"(tmp), "m"(half_span) : "vf1", "vf2");
    vec_add_ba(&middle, &middle, &half_span);
    vec_add_ab(&(quad.pos[2]), &middle, &side);
    vec_sub_ab(&(quad.pos[3]), &middle, &side);
    fx_quad_draw(&quad,0,0);
}
/* localdecomp:end func_L01_0036B078 */

/* localdecomp:start func_L01_0036B440 */
#include "vu0.h"
extern f32 fast_atan2(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern void particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Where a Shock Blaster ray ends: throws 15 embers from around `end_pos`, within about 80
   degrees of the direction to the camera. */
void shock_blaster_ray_end(V4_365E28 *end_pos) {
    V4_365E28 to_camera, velocity, position;
    f32 view_yaw, speed, pitch, yaw;
    f32 size_scale;
    s32 type, i;

    vec_sub_ab(&to_camera, &camera_position, end_pos);
    view_yaw = fast_atan2(to_camera.x, to_camera.y);
    for (i = 14; i >= 0; i--) {
        speed = rand_range(0.5f, 1.0f);
        type = rand_range_signed(1.0f, 2.0f);
        rand_range(0.05f, 0.2f);
        size_scale = 210000.0f;
        pitch = rand_range(0.0f, 1.3962634f);
        yaw = angle_add(view_yaw, rand_range_signed(0.0f, 1.3962634f));
        dir_from_angles(&velocity, speed * 0.020000001415610313f, yaw, pitch);
        position.x = end_pos->x + rand_range_signed(0.0f, 0.1f);
        position.y = end_pos->y + rand_range_signed(0.0f, 0.1f);
        position.z = end_pos->z + rand_range_signed(0.0f, 0.1f);
        particle_spawn_ember(&position, &velocity, 25, 127, 0x7F7F7F, type,
            rand_range(0.05f, 0.2f) * size_scale, 500.0f, 1.0f, 0.0f, 2.0f);
    }
}
/* localdecomp:end func_L01_0036B440 */
