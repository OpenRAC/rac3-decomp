#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "structs/final_boss_records.h"
#include "structs/globals_enemies.h"
#include "structs/vehicles_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L20_003F53A8 */
#include "vu0.h"


extern vu0_q jet_trail_prev_position __attribute__((section(".sdata")));
__asm__(".extern D_L20_001DF500, 8");
extern f32 jet_trail_restart_marker __attribute__((section(".sdata")));
extern ExhaustPuffParams jet_trail_params;
extern struct FinalBossParticleTextureLists final_boss_particle_texture_lists;
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void draw_callback2_add(void *, void *);
extern void scene_moby_exhaust_glow_draw(void);

/* Emits spinning sprite particles from the moby's first joint, spread along the path from last
   frame's emission point to this one, as a jet or exhaust trail. When arg1 is non-zero it also
   registers a second draw callback for the moby. */
void jet_trail_emit(struct Moby *moby, s32 add_draw, f32 scale) {
    vu0_v4 start_local;
    vu0_v4 zero_local;
    vu0_v4 dir_local;
    ExhaustPuffParams params;
    vu0_v4 dir;
    vu0_v4 point;
    vu0_v4 emit_pos;
    vu0_v4 g;
    vu0_v4 joint_mtx[4];
    struct Particle *particle;
    s32 i;

    if (moby == 0) {
        return;
    }
    if (jet_trail_restart_marker == 9999.0f) {
        jet_trail_prev_position = *(vu0_q *)&moby->position;
        jet_trail_restart_marker = 0.0f;
    }
    *(vu0_q *)&start_local = 0;
    start_local.y = -2.0f;
    *(vu0_q *)&dir_local = 0;
    dir_local.y = 1.0f;
    *(vu0_q *)&zero_local = 0;
    params = jet_trail_params;
    moby_joint_matrix(moby, 0, joint_mtx);
    vec4_transform(&g, &start_local, joint_mtx);
    vec_add_ab(&emit_pos, &g, &joint_mtx[3]);
    vec4_transform(&g, &zero_local, joint_mtx);
    qzero(&dir);
    vec4_transform(&dir, &dir_local, joint_mtx);
    vec_set_length(&dir, &dir, rand_range(params.f40, params.f3C));
    for (i = 0; i < params.n4C; i++) {
        math_lerp_vec4(&point, &jet_trail_prev_position, &emit_pos, (f32)i / (f32)params.n4C);
        particle = particle_spawn_spinning_sprite(&point, &dir, rand_int(params.h32, params.h30), 0, params.start_color, params.end_color,
                              (s32)(scale * (params.f34 + rand_range(0.0f, 0.1f)) * 210000.0f),
                              (s32)(scale * params.f38 * 210000.0f), 0.0f, 1);
        if (particle != 0) {
            particle->draw_range = 0xF2;
            particle->texture = final_boss_particle_texture_lists.unk_188[4];
        }
    }
    jet_trail_prev_position = *(vu0_q *)&emit_pos;
    if (add_draw != 0) {
        draw_callback2_add(scene_moby_exhaust_glow_draw, moby);
    }
}
/* localdecomp:end func_L20_003F53A8 */

/* localdecomp:start func_L20_003F5688 */
#include "vu0.h"
extern s32 final_boss_defeated;
extern u8 *map_path_table[];
extern f32 D_001DF4F0_sda;
extern f32 D_001DF4F8_sda;
__asm__(".extern D_001DF4F0_sda, 4");
__asm__(".extern D_001DF4F8_sda, 4");
/* Update for a flying craft that patrols a looping path with a jet trail, steering to the next
   node and banking into turns. It is hidden while the level flag `final_boss_defeated` is clear. */
void path_flyer_update(struct Moby *moby) {
    extern void walker_set_params(void *,f32,f32,f32,f32);
    extern void moby_set_state(void *,s32,s32);
    extern void moby_sounds_stop(void *,s32);
    extern void jet_trail_emit(struct Moby *,s32,f32);
    extern void vec_set_length(void *,void *,f32);
    extern void walker_step_facing_point(void *,void *);
    extern f32 vec_distance_xy(void *,void *);
    extern f32 fast_atan2(f32,f32);
    extern void walker_turn_towards(void *,f32);
    extern f32 vec3_dot(void *,void *);
    vu0_v4 ahead;
    vu0_v4 velocity;
    struct PathFlyerVars *pvars=moby->pvar;
    u8 *path;
    struct MobyClass *moby_class;
    struct PathFlyerNode *node;
    f32 roll_limit, target_roll;
    if(moby->state==0) {
        pvars->unk_70=0;
        pvars->clearance=0.5f;
        pvars->step_up=0.5f;
        pvars->step_down=1.0f;
        pvars->max_slope=0.7853981852531433f;
        pvars->turn_limit=0.3490658402442932f;
        pvars->gravity=0.003920000046491623f;
        walker_set_params(moby,0.01600000075995922f,1.2f,0.0025132743176072836f,0.06283185631036758f);
        pvars->walker_flags|=0x15;
        moby->update_dist=255;
        moby->draw_dist=500;
        moby_set_state(moby,1,-1);
    }
    if(final_boss_defeated==0) {
        moby->collision=0;
        moby->mode_flags=(moby->mode_flags|0x41)&~0x1000;
        moby_sounds_stop(moby,1);
        return;
    }
    moby->mode_flags&=~0x41;
    moby_class=moby->pclass;
    moby->mode_flags|=moby_class->mode_flags&0x1000;
    moby->collision=moby_class->collision;
    if(moby->state==1) {
        jet_trail_emit(moby,1,1.0f);
        path=map_path_table[pvars->map_path_index];
        vec_set_length(&ahead,moby->matrix,17.0f);
        vec_add_ab(&ahead,&ahead,&moby->position);
        walker_step_facing_point(moby,&ahead);
        if(vec_distance_xy(&moby->position,path+((pvars->counter<<4)+0x10))<7.0f) {
            ++pvars->counter;
            if(pvars->counter>=*(s32 *)path) pvars->counter=0;
        }
        node=(struct PathFlyerNode *)(path+(pvars->counter<<4));
        walker_turn_towards(moby,fast_atan2(node->unk_10-moby->position.x,node->unk_14-moby->position.y));
        roll_limit=D_001DF4F0_sda*0.01745329238474369f;
        velocity=pvars->velocity;
        if(vec3_dot(&velocity,&moby->matrix[1])/0.6f<1.0f) target_roll=roll_limit*(vec3_dot(&velocity,&moby->matrix[1])/0.6f);
        else target_roll=roll_limit;
        moby->rotation.x=moby->rotation.x*(1.0f-D_001DF4F8_sda)+target_roll*D_001DF4F8_sda;
    }
}
/* localdecomp:end func_L20_003F5688 */
