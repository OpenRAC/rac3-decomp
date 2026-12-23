#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* declared by functions of L40_003F4638.c, which this file was cut from */
extern u8 mp_game_cameras[];

/* localdecomp:start func_L40_003F52E0 */
#include "vu0.h"
extern f32 vec_length(void *v);
extern void vec_set_length(void *, void *, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern s32 vec3_within_ten(f32 *v);
extern vu0_v4 coll_probe_result_point_l40;

/* shock_droid_hover_step: one frame of the Shock Droid's hover movement: slows its velocity (pVar +0x2B0) by 0.0024 (at most 0.16 a frame), moves it, bobs the height with a sine of the phase +0x234
 * (amplitude +0x238, plus +0x230 over rough ground), stores the clamped (+-0.06) vertical speed in +0x2B8, and pushes it out of a blocking wall found with a probe at 0.8 above.
 * @param moby the droid */
void shock_droid_hover_step(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 probe;
    f32 speed;
    f32 vertical_step;

    speed = vec_length(vars + 0x2B0) - 0.0024f;
    if (speed > 0.160000011f) {
        speed = 0.160000011f;
    } else if (speed < 0.0f) {
        speed = 0.0f;
    }
    vec_set_length(vars + 0x2B0, vars + 0x2B0, speed);
    vec_add_ba(moby + 0x10, moby + 0x10, vars + 0x2B0);
    *(f32 *)(vars + 0x234) = angle_add(*(f32 *)(vars + 0x234), *(f32 *)(vars + 0x23C));
    vertical_step = *(f32 *)(vars + 0x1F8) + *(f32 *)(vars + 0x238) * fast_sin(*(f32 *)(vars + 0x234));
    if (*(s16 *)(vars + 0x246) != 0) {
        vertical_step += *(f32 *)(vars + 0x230);
    }
    vertical_step -= *(f32 *)(moby + 0x18);
    if (vertical_step > 0.0600000024f) {
        vertical_step = 0.0600000024f;
    } else if (vertical_step < -0.0600000024f) {
        vertical_step = -0.0600000024f;
    }
    *(f32 *)(vars + 0x2B8) = vertical_step;
    probe = *(vu0_v4 *)(moby + 0x10);
    probe.z += 0.8f;
    if (coll_sphere_push(&probe, 0, moby, 0.8f) != 0) {
        vec_sub_ba(&probe, &coll_probe_result_point_l40, moby + 0x10);
        if (vec3_within_ten(&probe.x) != 0) {
            if (probe.z > 0.0600000024f) {
                probe.z = 0.0600000024f;
            } else if (probe.z < -0.0600000024f) {
                probe.z = -0.0600000024f;
            }
            vec_add_ab(moby + 0x10, moby + 0x10, &probe);
        }
    }
}
/* localdecomp:end func_L40_003F52E0 */

/* localdecomp:start func_L40_003F54B8 */
#include "vu0.h"
extern void moby_colour_pulse_update(void *);
extern void net_msg_send_destroy(void *);
extern u8 *damage_queue_get(void *, int, int);
extern int timer_tick_short(void *);
extern u8 *moby_class_interface(void *);
extern void moby_hit_flash_start_front(void *, void *);
extern float moby_hit_damage(void *,void *);
extern int moby_guber_kind(void *);
extern void moby_anim_blend(void *,int,int,int);
extern void moby_bangles_break_by_health(void *,void *,void *);
extern u8 *moby_array __attribute__((section(".sdata")));
extern int frame_counter;
/* unit_take_damage: applies the hits queued on a unit moby (damage_queue_get, mask 0x10000, or 1 with any_hit): a same-team shooter is ignored (guber interface slot 0x1C), the damage taken
 * (`moby_hit_damage`) is taken off the health at pVar[0] and the hit flash is set (+0x137). A unit at 0 health for 200 frames, or killed (its guber kind set and state not the dying one),
 * is destroyed (net_msg_send_destroy with uid). Plays the hurt animation (3 or 4) when a big hit lands. Records the attacker's moby index at params +0x70.
 * @param moby the unit
 * @param params class parameter block
 * @param uid the unit's UID
 * @param any_hit non-zero to take every kind of hit
 * @return 0 */
int unit_take_damage(u8 *moby,u8 *params,void *uid,int unused,int any_hit) {
 u8 *vars=*(u8 **)(moby+0x68), *guber=*(u8 **)(moby+0x90), *health=*(u8 **)vars, *hit_block=*(u8 **)(vars+0x20), *hit;
 float damage;
 moby_colour_pulse_update(moby);
 if (*(float *)(vars+0x30)<=0.0f) (*(int *)(vars+0x2e4))++;
 if (*(int *)(vars+0x2e4)>200) net_msg_send_destroy(uid);
 if(any_hit) hit=damage_queue_get(moby,1,0); else hit=damage_queue_get(moby,65536,0);
 if(!timer_tick_short(health+6)) hit=0;
 if(hit) {
  u8 *attacker=*(u8 **)(hit+0x20);
  if(attacker && guber) {
   u8 *root=attacker, *attacker_guber;
   while(*(u8 **)(root+0xb8)) root=*(u8 **)(root+0xb8);
   attacker_guber=((u8 *(*)(void *))*(void **)(moby_class_interface(root)+4))(root);
   if(attacker_guber && ((int (*)(void *,int))*(void **)(*(u8 **)(attacker_guber+0x14)+0x1c))(attacker_guber,*(int *)(guber+0x18))) {hit=0; moby[0xa8]=255;}
  }
  if(hit) {
   vars[0x137]=128; moby_hit_flash_start_front(moby,vars+0x130);
   { float hit_damage=*(float *)(hit+0x2c);
   if(*(float *)(params+0xa8)!=0.0f) {
    if(*(u8 **)(hit+0x20) && *(short *)(moby+0xaa)==*(short *)(*(u8 **)(hit+0x20)+0xaa)) *(float *)(hit+0x2c)=hit_damage**(float *)(params+0xa8);
   }
   }
  }
 }
 damage=moby_hit_damage(moby,hit); moby[0xa8]=255;
 *(float *)health-=damage;
 if(*(float *)(vars+0x30)<=0.0f && moby_guber_kind(moby) && moby[0x20]!=params[0x10]) net_msg_send_destroy(uid);
 else if(hit && *(float *)(vars+0x30)*0.01f<damage && moby[0x43]!=4) moby_anim_blend(moby,4,0,8);
 if(hit_block) moby_bangles_break_by_health(moby,hit_block,health);
 if(damage==0.0f) {
  if((moby[0x42]==4 || moby[0x43]==4) && (moby[0x60]&2)) {
   if(moby[0x20]==4) {if(moby[0x43]!=3) {moby_anim_blend(moby,3,0,8);}}
   else if(moby[0x43]!=2) {moby_anim_blend(moby,2,0,8);}
  }
  return 0;
 }
 {
  int timeout;
  *(short *)(params+0x70)=-1;
  if(hit && *(u8 **)(hit+0x20)) *(short *)(params+0x70)=(*(u8 **)(hit+0x20)-moby_array)>>8;
  timeout=300;
  if(*(short *)(health+4)**(float *)(params+0x58)<=0.0f) timeout=90;
  if(params[0x77] || abs_asm(frame_counter-*(int *)(params+0x44))>(timeout*5+2)/6) return 0;
 }
 return 0;
}
/* localdecomp:end func_L40_003F54B8 */

/* localdecomp:start func_L40_003F5880 */
#include "vu0.h"
typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} ShockDroidGlowQuad;
__asm__(".extern D_L40_00241118, 16");
extern s32 mp_local_player_index_l40;
extern u8 mp_game_cameras[];
__asm__(".extern D_L40_00246F14, 4");
__asm__(".extern D_L40_00246F18, 4");
__asm__(".extern D_L40_00246F20, 8");
extern f32 shock_droid_glow_camera_offset;
extern f32 shock_droid_glow_size;
extern vu0_v4 shock_droid_glow_corners[4] __attribute__((section(".sdata")));
extern long texture_tex0_get(s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, void *, s32);

/* shock_droid_draw_sprite: draw callback for the Shock Droid's glow: builds a camera-facing quad (texture 0xB) at the droid's light point (pVar +0x250) pushed towards the local camera and drawn with the moby's colour (+0x78, alpha 0x40).
 * @param moby the droid */
void shock_droid_draw_sprite(u8 *moby) {
    ShockDroidGlowQuad quad;
    vu0_v4 up;
    vu0_v4 basis[4];
    vu0_v4 toward_camera;
    u8 *vars;
    s32 i;
    s32 color;

    *(vu0_q *)&up = 0;
    vars = *(u8 **)(moby + 0x68);
    up.z = 1.0f;
    up.w = 1.0f;
    quad.x78 = texture_tex0_get(0xB);
    quad.x88 = 0x8000000048L;
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 5;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    basis[3] = *(vu0_v4 *)(vars + 0x250);
    vec_sub_ba(&basis[0], mp_game_cameras + mp_local_player_index_l40 * 0x460, &basis[3]);
    vec_set_length(&basis[0], &basis[0], 1.0f);
    vec3_cross(&basis[1], &basis[0], &up);
    vec_set_length(&basis[1], &basis[1], 1.0f);
    vec3_cross(&basis[2], &basis[1], &basis[0]);
    vec_scale(&toward_camera, &basis[0], shock_droid_glow_camera_offset);
    color = (*(u32 *)(moby + 0x78) & 0xFFFFFF) | 0x40000000;
    vec_add_ab(&basis[3], &basis[3], &toward_camera);
    quad.c4C = color;
    quad.c48 = color;
    quad.c44 = color;
    quad.c40 = color;
    for (i = 0; i < 4; i++) {
        vec_scale(&quad.m[i], &shock_droid_glow_corners[i], shock_droid_glow_size);
        vec4_transform(&quad.m[i], &quad.m[i], basis);
    }
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L40_003F5880 */
