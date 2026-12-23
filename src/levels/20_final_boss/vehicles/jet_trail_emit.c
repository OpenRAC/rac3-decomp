#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_003F53A8 */
#include "vu0.h"

typedef struct {
    s16 h30;
    s16 h32;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    s32 i44;
    s32 i48;
    s32 n4C;
} JetTrailParams;

extern vu0_q jet_trail_prev_position __attribute__((section(".sdata")));
__asm__(".extern D_L20_001DF500, 8");
extern f32 jet_trail_restart_marker __attribute__((section(".sdata")));
extern JetTrailParams jet_trail_params;
typedef struct { u8 pad[0x188]; u8 *p188; } JetTrailTextureLists;
extern JetTrailTextureLists final_boss_particle_texture_lists;
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void draw_callback2_add(void *, void *);
extern void scene_moby_exhaust_glow_draw(void);

/* Emits spinning sprite particles from the moby's first joint, spread along the path from last
   frame's emission point to this one, as a jet or exhaust trail. When arg1 is non-zero it also
   registers a second draw callback for the moby. */
void jet_trail_emit(u8 *moby, s32 add_draw, f32 scale) {
    vu0_v4 start_local;
    vu0_v4 zero_local;
    vu0_v4 dir_local;
    JetTrailParams params;
    vu0_v4 dir;
    vu0_v4 point;
    vu0_v4 emit_pos;
    vu0_v4 g;
    vu0_v4 joint_mtx[4];
    u8 *particle;
    s32 i;

    if (moby == 0) {
        return;
    }
    if (jet_trail_restart_marker == 9999.0f) {
        jet_trail_prev_position = *(vu0_q *)(moby + 0x10);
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
        particle = particle_spawn_spinning_sprite(&point, &dir, rand_int(params.h32, params.h30), 0, params.i44, params.i48,
                              (s32)(scale * (params.f34 + rand_range(0.0f, 0.1f)) * 210000.0f),
                              (s32)(scale * params.f38 * 210000.0f), 0.0f, 1);
        if (particle != 0) {
            particle[9] = 0xF2;
            particle[2] = final_boss_particle_texture_lists.p188[4];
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
void path_flyer_update(u8 *moby) {
    extern void walker_set_params(void *,f32,f32,f32,f32);
    extern void moby_set_state(void *,s32,s32);
    extern void moby_sounds_stop(void *,s32);
    extern void jet_trail_emit(u8 *,s32,f32);
    extern void vec_set_length(void *,void *,f32);
    extern void walker_step_facing_point(void *,void *);
    extern f32 vec_distance_xy(void *,void *);
    extern f32 fast_atan2(f32,f32);
    extern void walker_turn_towards(void *,f32);
    extern f32 vec3_dot(void *,void *);
    vu0_v4 ahead;
    vu0_v4 velocity;
    u8 *pvars=*(u8 **)(moby+0x68);
    u8 *path;
    u8 *moby_class;
    u8 *node;
    f32 roll_limit, target_roll;
    if(moby[0x20]==0) {
        *(s32 *)(pvars+0x70)=0;
        *(f32 *)(pvars+0x74)=0.5f;
        *(f32 *)(pvars+0x78)=0.5f;
        *(f32 *)(pvars+0x7C)=1.0f;
        *(f32 *)(pvars+0x80)=0.7853981852531433f;
        *(f32 *)(pvars+0xA0)=0.3490658402442932f;
        *(f32 *)(pvars+0x9C)=0.003920000046491623f;
        walker_set_params(moby,0.01600000075995922f,1.2f,0.0025132743176072836f,0.06283185631036758f);
        *(u32 *)(pvars+0xA8)|=0x15;
        moby[0x30]=255;
        *(s16 *)(moby+0x32)=500;
        moby_set_state(moby,1,-1);
    }
    if(final_boss_defeated==0) {
        *(s32 *)(moby+0x98)=0;
        *(u16 *)(moby+0x34)=(*(u16 *)(moby+0x34)|0x41)&~0x1000;
        moby_sounds_stop(moby,1);
        return;
    }
    *(u16 *)(moby+0x34)&=~0x41;
    moby_class=*(u8 **)(moby+0x24);
    *(u16 *)(moby+0x34)|=*(u16 *)(moby_class+0x44)&0x1000;
    *(s32 *)(moby+0x98)=*(s32 *)(moby_class+0x10);
    if(moby[0x20]==1) {
        jet_trail_emit(moby,1,1.0f);
        path=map_path_table[*(s32 *)(pvars+0x240)];
        vec_set_length(&ahead,moby+0xC0,17.0f);
        vec_add_ab(&ahead,&ahead,moby+0x10);
        walker_step_facing_point(moby,&ahead);
        if(vec_distance_xy(moby+0x10,path+((*(s32 *)(pvars+0x244)<<4)+0x10))<7.0f) {
            ++*(s32 *)(pvars+0x244);
            if(*(s32 *)(pvars+0x244)>=*(s32 *)path) *(s32 *)(pvars+0x244)=0;
        }
        node=path+(*(s32 *)(pvars+0x244)<<4);
        walker_turn_towards(moby,fast_atan2(*(f32 *)(node+0x10)-*(f32 *)(moby+0x10),*(f32 *)(node+0x14)-*(f32 *)(moby+0x14)));
        roll_limit=D_001DF4F0_sda*0.01745329238474369f;
        *(vu0_q *)&velocity=*(vu0_q *)(pvars+0x110);
        if(vec3_dot(&velocity,moby+0xD0)/0.6f<1.0f) target_roll=roll_limit*(vec3_dot(&velocity,moby+0xD0)/0.6f);
        else target_roll=roll_limit;
        *(f32 *)(moby+0xF0)=*(f32 *)(moby+0xF0)*(1.0f-D_001DF4F8_sda)+target_roll*D_001DF4F8_sda;
    }
}
/* localdecomp:end func_L20_003F5688 */
