#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_network.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/shared_vehicles_records.h"

/* declared by functions of L40_003F4638.c, which this file was cut from */
extern u8 mp_game_cameras[];

/* localdecomp:start func_L40_003F52E0 */
#include "vu0.h"
extern f32 vec_length(void *v);
extern void vec_set_length(void *, void *, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern s32 vec3_within_ten(f32 *v);
extern vu0_v4 coll_probe_result_point_l40;

/*
 * One frame of the Shock Droid's hover movement: slows its velocity (pVar +0x2B0) by 0.0024 (at
 * most 0.16 a frame), moves it, bobs the height with a sine of the phase +0x234 (amplitude +0x238,
 * plus +0x230 over rough ground), stores the clamped (+-0.06) vertical speed in +0x2B8, and pushes
 * it out of a blocking wall found with a probe at 0.8 above.
 * @param moby the droid.
 */
void shock_droid_hover_step(struct Moby *moby) {
    struct ShockDroidNetVars *vars = moby->pvar;
    vu0_v4 probe;
    f32 speed;
    f32 vertical_step;

    speed = vec_length(&vars->unk_2B0) - 0.0024f;
    if (speed > 0.160000011f) {
        speed = 0.160000011f;
    } else if (speed < 0.0f) {
        speed = 0.0f;
    }
    vec_set_length(&vars->unk_2B0, &vars->unk_2B0, speed);
    vec_add_ba(&moby->position, &moby->position, &vars->unk_2B0);
    vars->angle = angle_add(vars->angle, vars->angle2);
    vertical_step = vars->unk_1F0.z + vars->unk_238 * fast_sin(vars->angle);
    if (vars->unk_246 != 0) {
        vertical_step += vars->unk_230;
    }
    vertical_step -= moby->position.z;
    if (vertical_step > 0.0600000024f) {
        vertical_step = 0.0600000024f;
    } else if (vertical_step < -0.0600000024f) {
        vertical_step = -0.0600000024f;
    }
    vars->unk_2B0.z = vertical_step;
    probe = moby->position;
    probe.z += 0.8f;
    if (coll_sphere_push(&probe, 0, moby, 0.8f) != 0) {
        vec_sub_ba(&probe, &coll_probe_result_point_l40, &moby->position);
        if (vec3_within_ten(&probe.x) != 0) {
            if (probe.z > 0.0600000024f) {
                probe.z = 0.0600000024f;
            } else if (probe.z < -0.0600000024f) {
                probe.z = -0.0600000024f;
            }
            vec_add_ab(&moby->position, &moby->position, &probe);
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

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ short unk_04;
} ShockDroidHoverStepHealth;

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u8 *unk_14;
    /* 0x18 */ u8 pad_18[0x4];
    /* 0x1C */ void *unk_1C;
} ShockDroidHoverStepAttackerGuber;

typedef struct {
    /* 0x00 */ u8 pad_00[0xAA];
    /* 0xAA */ short oclass;
} ShockDroidHoverStepState;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ void *unk_04;
} ShockDroidHoverStepRoot;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ void *unk_1C;
} ShockDroidHoverStepAttackerGuberUnk14;


/*
 * Applies the hits queued on a unit moby (damage_queue_get, mask 0x10000, or 1 with any_hit): a
 * same-team shooter is ignored (guber interface slot 0x1C), the damage taken (`moby_hit_damage`)
 * is taken off the health at pVar[0] and the hit flash is set. A unit at 0 health for 200 frames,
 * or killed (its guber kind set and state not the dying one), is destroyed (net_msg_send_destroy
 * with uid). Plays the hurt animation (3 or 4) when a big hit lands. Records the attacker's moby
 * index at params +0x70.
 * @param moby the unit
 * @param params class parameter block
 * @param uid the unit's UID
 * @param any_hit non-zero to take every kind of hit
 * @return 0.
 */
int unit_take_damage(struct Moby *moby,struct UnitTakeParams *params,void *uid,int unused,int any_hit) {
 struct ShockDroidNetVars *vars=moby->pvar;
 struct GuberRecord *guber=moby->guber;
 u8 *health=vars->health;
 u8 *hit_block=vars->hit_block;
 struct Moby *hit;
 float damage;
 moby_colour_pulse_update(moby);
 if (vars->unk_30<=0.0f) (vars->counter)++;
 if (vars->counter>200) net_msg_send_destroy(uid);
 if(any_hit) hit=(struct Moby *)damage_queue_get(moby,1,0); else hit=(struct Moby *)damage_queue_get(moby,65536,0);
 if(!timer_tick_short(health+6)) hit=0;
 if(hit) {
  u8 *attacker=*(u8 **)&hit->state;
  if(attacker && guber) {
   struct Moby *root=attacker;
   ShockDroidHoverStepAttackerGuber *attacker_guber;
   while(root->parent) root=root->parent;
   attacker_guber=((u8 *(*)(void *))((ShockDroidHoverStepRoot *)moby_class_interface(root))->unk_04)(root);
   if(attacker_guber && ((int (*)(void *,int))((ShockDroidHoverStepAttackerGuberUnk14 *)attacker_guber->unk_14)->unk_1C)(attacker_guber,guber->team_code)) {hit=0; moby->hit=255;}
  }
  if(hit) {
   vars->pulse.to[0]=128; moby_hit_flash_start_front(moby,&vars->pulse);
   { float hit_damage=hit->scale;
   if(params->unk_A8!=0.0f) {
    if(*(u8 **)&hit->state && moby->oclass==((ShockDroidHoverStepState *)(*(u8 **)&hit->state))->oclass) hit->scale=hit_damage*params->unk_A8;
   }
   }
  }
 }
 damage=moby_hit_damage(moby,hit); moby->hit=255;
 *(float *)health-=damage;
 if(vars->unk_30<=0.0f && moby_guber_kind(moby) && moby->state!=params->unk_10) net_msg_send_destroy(uid);
 else if(hit && vars->unk_30*0.01f<damage && moby->cur_seq!=4) moby_anim_blend(moby,4,0,8);
 if(hit_block) moby_bangles_break_by_health(moby,hit_block,health);
 if(damage==0.0f) {
  if((moby->prev_seq==4 || moby->cur_seq==4) && (moby->anim_flags&2)) {
   if(moby->state==4) {if(moby->cur_seq!=3) {moby_anim_blend(moby,3,0,8);}}
   else if(moby->cur_seq!=2) {moby_anim_blend(moby,2,0,8);}
  }
  return 0;
 }
 {
  int timeout;
  params->unk_70=-1;
  if(hit && *(u8 **)&hit->state) params->unk_70=(*(u8 **)&hit->state-moby_array)>>8;
  timeout=300;
  if(((ShockDroidHoverStepHealth *)health)->unk_04*params->unk_58<=0.0f) timeout=90;
  if(params->unk_77 || abs_asm(frame_counter-params->unk_44)>(timeout*5+2)/6) return 0;
 }
 return 0;
}
/* localdecomp:end func_L40_003F54B8 */

/* localdecomp:start func_L40_003F5880 */
#include "vu0.h"
typedef struct {
    vu0_v4 m[4];
    s32 unk_40, unk_44, unk_48, unk_4C;
    f32 uv[4][2];
    long unk_70, tex0, unk_80, unk_88;
} ShockDroidGlowQuad;
__asm__(".extern D_L40_00241118, 16");
extern s32 mp_local_player_index_l40;
__asm__(".extern D_L40_00246F14, 4");
__asm__(".extern D_L40_00246F18, 4");
__asm__(".extern D_L40_00246F20, 8");
extern f32 shock_droid_glow_camera_offset;
extern f32 shock_droid_glow_size;
extern vu0_v4 shock_droid_glow_corners[4] __attribute__((section(".sdata")));
extern long texture_tex0_get(s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, void *, s32);

/*
 * Draw callback for the Shock Droid's glow: builds a camera-facing quad (texture 0xB) at the
 * droid's light point (pVar +0x250) pushed towards the local camera and drawn with the moby's
 * colour (+0x78, alpha 0x40).
 * @param moby the droid.
 */
void shock_droid_draw_sprite(struct Moby *moby) {
    ShockDroidGlowQuad quad;
    vu0_v4 up;
    vu0_v4 basis[4];
    vu0_v4 toward_camera;
    struct ShockDroidDrawSpriteVars *vars;
    s32 i;
    s32 color;

    *(vu0_q *)&up = 0;
    vars = moby->pvar;
    up.z = 1.0f;
    up.w = 1.0f;
    quad.tex0 = texture_tex0_get(0xB);
    quad.unk_88 = 0x8000000048L;
    quad.unk_80 = 0xFF9000000260L;
    quad.unk_70 = 5;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    basis[3] = vars->unk_250;
    vec_sub_ba(&basis[0], mp_game_cameras + mp_local_player_index_l40 * 0x460, &basis[3]);
    vec_set_length(&basis[0], &basis[0], 1.0f);
    vec3_cross(&basis[1], &basis[0], &up);
    vec_set_length(&basis[1], &basis[1], 1.0f);
    vec3_cross(&basis[2], &basis[1], &basis[0]);
    vec_scale(&toward_camera, &basis[0], shock_droid_glow_camera_offset);
    color = (moby->glow_color & 0xFFFFFF) | 0x40000000;
    vec_add_ab(&basis[3], &basis[3], &toward_camera);
    quad.unk_4C = color;
    quad.unk_48 = color;
    quad.unk_44 = color;
    quad.unk_40 = color;
    for (i = 0; i < 4; i++) {
        vec_scale(&quad.m[i], &shock_droid_glow_corners[i], shock_droid_glow_size);
        vec4_transform(&quad.m[i], &quad.m[i], basis);
    }
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L40_003F5880 */
