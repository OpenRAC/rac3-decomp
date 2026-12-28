#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/florana.h"
#include "structs/enemy.h"
#include "structs/moby.h"

#include "structs/shared_gameplay_records.h"
#include "vu0.h"
typedef struct FloranaEnemyVarsLocal FloranaEnemyVars;
struct FloranaEnemyVarsLocal {
    /* 0x000 */ u8  pad0[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ u8 unk_70[0x8];
    /* 0x060 */ u8  pad60[0x10];
    /* 0x070 */ struct WalkerRecord walker;
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ struct TargetInfo target_info;
    /* 0x240 */ u8 unk_240[0x90];
    /* 0x2D0 */ s32  unk_2D0;
    /* 0x2D4 */ u8  pad2D4[2];
    /* 0x2D6 */ s16  unk_2D6;
    /* 0x2D8 */ s32  unk_2D8;
    /* 0x2DC */ s32  unk_2DC;
    /* 0x2E0 */ struct Moby * unk_2E0;
    /* 0x2E4 */ u8  pad2E4[0x958 - 0x2E4];
    /* 0x958 */ f32  unk_958;
    /* 0x95C */ u8  pad95C[0x9D8 - 0x95C];
    /* 0x9D8 */ f32  unk_9D8;
    /* 0x9DC */ u8  pad9DC[0x9F0 - 0x9DC];
    /* 0x9F0 */ vu0_v4  unk_9F0;
    /* 0xA00 */ vu0_v4  unk_A00;
    /* 0xA10 */ vu0_v4  unk_A10;
    /* 0xA20 */ s32  unk_A20;
    /* 0xA24 */ u8  unk_A24[8];
    /* 0xA2C */ s32  unk_A2C;
    /* 0xA30 */ s32  unk_A30;
    /* 0xA34 */ u8  padA34[4];
    /* 0xA38 */ s32  unk_A38;
    /* 0xA3C */ f32  unk_A3C;
    /* 0xA40 */ u8  padA40[4];
    /* 0xA44 */ s32  unk_A44;
    /* 0xA48 */ s32  unk_A48;
    /* 0xA4C */ s32  unk_A4C;
    /* 0xA50 */ s32  unk_A50;
    /* 0xA54 */ s32  unk_A54;
    /* 0xA58 */ s32  unk_A58;
    /* 0xA5C */ s32  unk_A5C;
    /* 0xA60 */ s32  unk_A60;
    /* 0xA64 */ s32  unk_A64;
    /* 0xA68 */ s32  unk_A68;
    /* 0xA6C */ u8  padA6C[4];
    /* 0xA70 */ s32  unk_A70;
    /* 0xA74 */ s32  unk_A74;
    /* 0xA78 */ s32  unk_A78;
    /* 0xA7C */ u8  padA7C[4];
    /* 0xA80 */ struct NavGoal nav_goal;
    /* 0xB00 */ s32  unk_B00;
    /* 0xB04 */ s32  unk_B04;
    /* 0xB08 */ s32  unk_B08;
    /* 0xB0C */ s32  unk_B0C;
    /* 0xB10 */ u8  padB10[4];
    /* 0xB14 */ u8 * unk_B14;
    /* 0xB18 */ s32  unk_B18;
    /* 0xB1C */ s32  unk_B1C;
    /* 0xB20 */ u8  padB20[4];
    /* 0xB24 */ s32  unk_B24;
};
extern struct Moby *moby_array_base_l02_us;
extern f32 D_L02_001DCFB0_0034B348;
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_sounds_stop(void *, s32);
s32 florana_enemy_init_us(void *);
void moby_attach_to_joint(void *, void *, s32, s32);

/* localdecomp:start func_L02_0034B348 */

extern void *moby_spawn_us(s32, s32);
extern void moby_follow_parent(void *, void *);
extern u8 coll_hit_point_florana_us[];
__asm__(".extern D_L02_001E80E0, 16");
__asm__(".extern D_L02_001DCFB0_0034B348, 4");

/* Sets up the level 2 enemy: hit and walker parameters, its held moby of class 0x175C, a starting
   state from its path or flags, and optionally snaps it to the ground. Always returns 0. */
s32 florana_enemy_init_us(void *arg) {
    struct Moby *o = arg;
    struct FloranaEnemyVars *p = o->pvar;
    vu0_v4 v;
    f32 a;

    if (rand_below_us(2) != 0) o->mode_flags |= 0x8000;
    if (p->moby_index != -1) {
        p->linked_moby = (u8 *)moby_array_base_l02_us + (p->moby_index << 8);
        ((struct Moby *)p->linked_moby)->mode_flags |= 0x41;
        ((struct Moby *)p->linked_moby)->mode_flags &= 0xEFFF;
        ((struct Moby *)p->linked_moby)->collision = 0;
        moby_sounds_stop(p->linked_moby, 1);
    }
    p->ignore_hero_state = o->position;
    p->state = 0x1E;
    p->behavior = 3;
    p->light_hit_sequence = 0x18;
    p->heavy_hit_sequence = 0x18;
    p->death_sequence = 0x1A;
    p->death_stop_frame = 9;
    a = 1.0f;
    p->probe_range = 0.5f;
    p->probe_offset = 0.75f;
    p->repel = 0.15f;
    p->light_hit_key = 2;
    p->finish_frame = 0x16;
    p->unk_1CC = 8;
    p->death_end_frame = 0x10;
    p->unk_1CD = 0x10;
    p->hit_speed = 0.25f;
    p->hit_acceleration = 0.0069444445f;
    p->hit_fall_acceleration = 0.009722223f;
    p->damping = 0.00055555557f;
    p->walker_radius = 0.6f;
    p->clearance = 0.25f;
    p->step_up = 0.4f;
    p->stop_distance = 0.1f;
    p->max_slope = DEG_TO_RAD(85.0f);
    p->turn_limit = DEG_TO_RAD(20.0f);
    p->gravity = 0.0027222224f;
    p->unk_B8 = &p->layer_970;
    p->unk_BC = &p->layer_8F0;
    p->hit_up_speed = NTSC_FRAME_TIME;
    p->heavy_hit_key = 0;
    p->death_key = 0;
    p->step_down = a;
    p->boundary_path = p->unk_B20;
    walker_set_params(o, 0.011111111f, D_L02_001DCFB0_0034B348 * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    p->damage.look_distance = 0x14;
    p->damage.look_height = 0xE;
    o->bangles = 1 << rand_below_us(3);
    if (p->damage.max_health == 0) {
        p->damage.max_health = 4;
        p->damage.health = 4.0f;
    }
    p->damage.aim_height = a;
    p->damage.hit_sound = 1;
    p->damage.suckable = 0;
    p->damage.life_state = 1;
    p->part = moby_spawn_us(0x175C, 0x80);
    moby_follow_parent(&p->part->bsphere, o);
    p->part->parent = o;
    moby_attach_to_joint(o, &p->part->bsphere, 0, 0);
    p->part->draw_dist = o->draw_dist;
    moby_set_state(o, 4, 0);
    if (o->cur_seq != 5) moby_anim_blend_us(o, 5, rand_int_us(0, 10), 0);
    if (p->unk_A30 != -1) {
        p->unk_A34 = 1;
        if (p->home_cuboid_index == -1) p->unk_A78 = 0;
    }
    if (p->unk_A34 != 0) {
        s32 r;
        moby_set_state(o, 1, -1);
        r = rand_int_us(1, 4) * 3;
        if (o->cur_seq != 0x1C) moby_anim_blend_us(o, 0x1C, r, rand_int_us(0, 10));
    }
    if (p->unk_A54 != -1) {
        moby_set_state(o, 5, -1);
        if (o->cur_seq != 5) moby_anim_blend_us(o, 5, rand_int_us(0, 10), 0);
    }
    if (p->unk_A60 != 0) {
        if (o->cur_seq != 0xD) moby_anim_blend_us(o, 0xD, 0, 0);
        moby_set_state(o, 0x17, -1);
        vec_set_length_us(&v, &o->matrix[2], -1.0f);
        vec_add_ab(&v, &v, &o->position);
        if (coll_line_us(&o->position, &v, 0, o, 0) != 0) o->position = *(vu0_v4 *)coll_hit_point_florana_us;
    }
    if (p->unk_A58 != 0) {
        o->mode_flags = (o->mode_flags | 0x41) & 0xEFFF;
        o->collision = 0;
        moby_sounds_stop(o, 1);
        moby_set_state(o, 0x1A, -1);
    }
    return 0;
}
/* localdecomp:end func_L02_0034B348 */
