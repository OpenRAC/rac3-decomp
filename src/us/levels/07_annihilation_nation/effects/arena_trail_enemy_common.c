#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/effects_types.h"

/*
 * NTSC-U version of `arena_trail_enemy_common` in
 * src/levels/07_annihilation_nation/effects/arena_trail_enemy_init.c. Constants changed from PAL
 * to NTSC-U: 0.432 -> 0.3; 0.0144 -> 0.01; 0.0432 -> 0.03.
 */
/* localdecomp:start func_L07_003AACA8 */
#include "vu0.h"


extern u8 D_L07_001D66B0_003AACA8[] __attribute__((section(".sdata")));
extern u8 D_L07_001E1EC0_003AACA8[];

/* Per-frame upkeep of the trail enemy: handles hits and explodes it when its health is gone,
   turns the torso towards the target, rolls the lower joint, turns the head to watch its look
   target and applies contact damage. */
void arena_trail_enemy_common_us(ArenaTrailEnemyMoby *a) {
    extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
    extern void arena_record_damage(s32, f32, f32);
    extern void arena_group_attack_order_release(void *);
    extern s32 func_L01_0032FE90_003AACA8(f32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                                 s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
    extern void enemy_group_kill(void *);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
    extern void arena_enemy_targeting_update(void *);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 angle_sub_us(f32, f32);
    extern f32 angle_wrap_us(f32);
    extern f32 vec_distance_xy_us(void *, void *);
    extern void moby_point_position_us(void *, s32, void *);
    extern void joint_layer_drive(void *, void *, s32, f32, f32);
    extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
    extern f32 vec_distance_squared(void *, void *);
    extern void moby_ground_probe(void *);
    extern void ball_damage_pushed(void *, void *, s32, f32, f32, f32, s32, s32, s32);
    ArenaTrailEnemyCommonArenaTrailEnemyVars *s;
    ArenaTrailEnemyPoint v;
    f32 f;
    f32 d;

    s = a->pvars;
    if (a->state == 1) {
        return;
    }
    f = s->health_after;
    if (enemy_take_hit_us(a, s->unk_70, 0, 0, 0) != 0) {
        arena_record_damage(s->controller, f, s->health_after);
        s->unk_188 = s->unk_188 & ~0x10;
        arena_group_attack_order_release(a);
    }
    if (s->health_after <= 0.0f) {
        v.q = a->radius.q;
        v.f[2] = v.f[2] + s->unk_40;
        func_L01_0032FE90_003AACA8(v.f, 0, 10, 5, 4, 10, 15, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                          0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                          0x280000FF, 0x3064FF, 0);
        crate_debris_spawn_us(a, 0x7FFF, D_L07_001D66B0_003AACA8, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        enemy_group_kill(a);
        moby_play_sound_us(8, 0, a);
        return;
    }
    if (s->unk_228 == 1) {
        qzero(&v);
        damage_queue_add(a, a, 0x10000, &v, &v, (f32)s->damage);
    } else if (s->unk_5E != 0 || s->unk_60 != 0 || s->unk_3E == 2) {
        enemy_group_kill(a);
        return;
    }
    arena_enemy_targeting_update(a);
    if ((s->unk_188 & 0x10) != 0) {
        d = fast_atan2_us(s->unk_130 - a->radius.f[0], s->unk_134 - a->radius.f[1]);
        d = angle_sub_us(d, a->angle);
        s->angle = d;
        if (d > DEG_TO_RAD(90.0f)) {
            s->angle = DEG_TO_RAD(90.0f);
        } else if (d < -DEG_TO_RAD(90.0f)) {
            s->angle = -DEG_TO_RAD(90.0f);
        }
    } else {
        s->angle = 0.0f;
    }
    joint_layer_drive(a, s->layer, 2, 0.00999999978f, 0.300000012f);
    s->unk_344 = s->unk_56C;
    joint_layer_drive(a, s->layer2, 3, 0.0299999993f, 0.300000012f);
    if (s->unk_144 == 1) {
        moby_point_position_us(a, 4, &v);
        d = fast_atan2_us(s->unk_140->unk_10 - v.f[0], s->unk_140->unk_14 - v.f[1]);
        d = angle_wrap_us(d - s->unk_2A8 - a->angle);
        s->angle3 = d;
        if (d > DEG_TO_RAD(45.0f)) {
            s->angle3 = DEG_TO_RAD(45.0f);
        } else if (d < -DEG_TO_RAD(45.0f)) {
            s->angle3 = -DEG_TO_RAD(45.0f);
        }
        d = fast_atan2_us(vec_distance_xy_us(&v, &s->unk_140->unk_10), s->unk_140->unk_18 - v.f[2]);
        d = -d;
        s->angle2 = d;
        if (d > (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
            s->angle2 = DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME;
        } else if (d < -(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
            s->angle2 = -(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME);
        }
    }
    joint_layer_drive(a, s->layer3, 4, 0.0299999993f, 0.300000012f);
    joint_layer_scale_by_flag(a, 5, s->node, 2.5f);
    if (a->in_view != 0 && vec_distance_squared(D_L07_001E1EC0_003AACA8, &a->radius) < 576.0f) {
        moby_ground_probe(a);
        a->shadow_range = 0x16;
    }
    ball_damage_pushed(a, &a->radius, 0x8000000, 1.6f, 1.0f, 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_003AACA8 */
