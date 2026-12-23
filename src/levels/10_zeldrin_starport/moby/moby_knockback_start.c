#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L10_003B9570 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9570;

typedef struct {
    s32 id;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e;
    f32 f;
    f32 g;
} KnockbackMotion;

extern s32 level_custom_gravity_annihilation;
__asm__(".extern D_001D673C, 4");

extern s32 moby_pick_reaction_sequence(void *, s32, void *, void *, void *, void *, void *, void *, void *, void *, void *);
extern void armed_walker_anim_blend(void *, s32, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern f32 vec_moby_space_z(void *, void *, s32);
extern void gravity_direction(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void set_vector_length_xy(void *, void *, f32);
extern void vec_pack_scaled_bytes(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 vec_length_xy(void *);
extern void vec_scale(void *, void *, f32);
extern void fe_func_003C6368(void *, void *, void *, f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);

/* Starts a knockback reaction of the given grade: picks an animation and its speeds (class data,
   or the fallbacks in knock), starts the hit flash and computes the launch velocity and facing
   from direction. Returns 1 if a reaction started. */
s32 moby_knockback_start(u8 *moby, u8 *knock, u8 *direction, s32 grade) {
    V4_3B9570 work[4];
    KnockbackMotion motion;
    s32 started;
    f32 f20;
    f32 f21;

    motion.c = *(f32 *)(knock + 0x24);
    motion.d = *(f32 *)(knock + 0x28);
    motion.a = *(f32 *)(knock + 0x1C);
    motion.b = *(f32 *)(knock + 0x20);
    started = 1;
    motion.g = *(f32 *)(knock + 0x2C);
    switch (grade) {
    default:
    case 1:
        knock[7] = 0xFF;
        break;
    case 2:
        knock[7] = 0xFF;
        if (moby[0x95] != 5) {
            if (moby_pick_reaction_sequence(moby, 0, &motion.id, &motion.a, &motion.b, &motion.c, &motion.d, &motion.e, &motion.f, &motion.g, &work[0]) != 0) {
                armed_walker_anim_blend(moby, motion.id, 3, 2);
            } else if (moby_pick_reaction_sequence(moby, 1, &motion.id, &motion.a, &motion.b, &motion.c, &motion.d, &motion.e, &motion.f, &motion.g, &work[0]) != 0) {
            } else if (knock[0x11] != 0xFF) {
                motion.a = motion.a * 0.5f;
                motion.b = motion.b * 0.5f;
                motion.e = (f32) * (s8 *)(knock + 0x6C);
                motion.f = (f32) * (s8 *)(knock + 0x6D);
                armed_walker_anim_blend(moby, knock[0x11], 3, 2);
            } else {
                started = 0;
            }
        } else {
            started = 0;
        }
        break;
    case 3:
        knock[7] = 0xFF;
        if (moby[0x95] != 5) {
            if (moby_pick_reaction_sequence(moby, 1, &motion.id, &motion.a, &motion.b, &motion.c, &motion.d, &motion.e, &motion.f, &motion.g, &work[0]) != 0) {
                armed_walker_anim_blend(moby, motion.id, 0, 2);
            } else if (moby_pick_reaction_sequence(moby, 0, &motion.id, &motion.a, &motion.b, &motion.c, &motion.d, &motion.e, &motion.f, &motion.g, &work[0]) != 0) {
                armed_walker_anim_blend(moby, motion.id, 3, 2);
            } else if (knock[0x12] != 0xFF) {
                motion.a = motion.a * 0.75f;
                motion.b = motion.b * 0.75f;
                motion.e = (f32) * (s8 *)(knock + 0x6E);
                motion.f = (f32) * (s8 *)(knock + 0x6F);
                armed_walker_anim_blend(moby, knock[0x12], 3, 2);
            } else {
                started = 0;
            }
        } else {
            started = 0;
        }
        break;
    case 6:
        knock[7] = 0xFF;
        if (moby[0x95] != 5 && moby_pick_reaction_sequence(moby, 5, &motion.id, &motion.a, &motion.b, &motion.c, &motion.d, &motion.e, &motion.f, &motion.g, &work[0]) != 0) {
            armed_walker_anim_blend(moby, motion.id, 0, 2);
        } else {
            started = 0;
        }
        break;
    case 4:
        *(u16 *)(knock + 0x38) |= 1;
        knock[7] = 0xFF;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) &= 0xEFFF;
        if (moby[0x95] != 5) {
            if (moby_pick_reaction_sequence(moby, 3, &motion.id, &motion.a, &motion.b, &motion.c, &motion.d, &motion.e, &motion.f, &motion.g, &work[0]) != 0) {
                armed_walker_anim_blend(moby, motion.id, 3, 2);
            } else if (knock[0x16] != 0xFF) {
                motion.e = (f32) * (s8 *)(knock + 0x72);
                motion.f = (f32) * (s8 *)(knock + 0x73);
                armed_walker_anim_blend(moby, knock[0x16], 3, 2);
            } else {
                started = 0;
            }
        } else {
            started = 0;
        }
        break;
    case 5:
        *(u16 *)(knock + 0x38) |= 2;
        knock[7] = 0xFF;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) &= 0xEFFF;
        if (moby[0x95] != 5) {
            if (moby_pick_reaction_sequence(moby, 4, &motion.id, &motion.a, &motion.b, &motion.c, &motion.d, &motion.e, &motion.f, &motion.g, &work[0]) != 0) {
                armed_walker_anim_blend(moby, motion.id, 0, 2);
            } else if (knock[0x17] != 0xFF) {
                motion.a = motion.a * 1.5f;
                motion.b = motion.b * 1.5f;
                motion.e = (f32) * (s8 *)(knock + 0x72);
                motion.f = (f32) * (s8 *)(knock + 0x73);
                armed_walker_anim_blend(moby, knock[0x17], 0, 2);
            } else {
                started = 0;
            }
        } else {
            started = 0;
        }
        *(f32 *)(knock + 0x90) = 0.12566371f;
        *(f32 *)(knock + 0x94) = 0.50265485f;
        break;
    }
    moby_hit_flash_start_front(moby, knock);
    if (grade != 1 && started != 0) {
    if (level_custom_gravity_annihilation != 0) {
        f21 = 1.0f;
        f20 = vec_moby_space_z(moby, direction, 0);
        if (f20 < f21) {
            f20 = f21;
        }
        gravity_direction(moby + 0x10, &work[1], 0);
        vec_set_length(&work[3], direction, -1.0f);
        vec_pack_scaled_bytes(&work[3], knock + 0x64);
        {
            f32 d = vec3_dot(&work[1], direction);
            vec_set_length(&work[2], &work[1], d);
        }
        vec_sub_ab(direction, direction, &work[2]);
        if (vec_length(direction) < f21) {
            vec_set_length(direction, direction, f21);
        }
        vec_scale(knock + 0x80, direction, motion.a);
        vec_set_length(&work[2], &work[1], -motion.b * f20);
        vec_add_ab(knock + 0x80, knock + 0x80, &work[2]);
    } else {
        fe_func_003C6368(moby, direction, direction, 5.0f, 0.7853982f, 4.0f);
        f20 = 1.0f;
        if (vec_length_xy(direction) < f20) {
            set_vector_length_xy(direction, direction, f20);
        }
        if (*(f32 *)(direction + 8) < f20) {
            *(f32 *)(direction + 8) = f20;
        }
        *(f32 *)(knock + 0x80) = *(f32 *)direction * motion.a;
        *(f32 *)(knock + 0x84) = *(f32 *)(direction + 4) * motion.a;
        *(f32 *)(knock + 0x88) = *(f32 *)(direction + 8) * motion.b;
        *(f32 *)(knock + 0x64) = angle_add(fast_atan2(*(f32 *)direction, *(f32 *)(direction + 4)), 3.14159f);
    }
    if (knock[0x76] != 0 && grade < 4) {
        *(f32 *)(knock + 0x4C) = 0.0f;
        *(f32 *)(knock + 0x50) = 0.0f;
        *(f32 *)(knock + 0x54) = -1.0f;
        *(f32 *)(knock + 0x60) = -1.0f;
    } else {
        *(f32 *)(knock + 0x54) = motion.e;
        *(f32 *)(knock + 0x60) = motion.f;
        *(f32 *)(knock + 0x4C) = motion.c;
        *(f32 *)(knock + 0x50) = motion.d;
        *(f32 *)(knock + 0x2C) = motion.g;
    }
    return 1;
    }
    return 0;
}

/* localdecomp:end func_L10_003B9570 */

/* localdecomp:start func_L10_003B9D28 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9D28;
extern void moby_point_position(void *, s32, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_line_hit_moby[];

/* Returns 1 if the line from the weapon moby to the target point is clear, or what it hits is
   the target itself. */
s32 armed_walker_has_line_of_fire(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3B9D28 muzzle;
    V4_3B9D28 target_point;
    s32 hit_moby;
    s32 r;

    moby_point_position(*(void **)(pvars + 0x2DC), 0, &muzzle);
    target_point = *(V4_3B9D28 *)(pvars + 0x220);
    if (coll_line(&muzzle, &target_point, 0x10, moby, 0) == 0) {
        return 1;
    }
    hit_moby = coll_line_hit_moby[0];
    if (hit_moby != 0 && hit_moby == *(s32 *)(pvars + 0x230)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L10_003B9D28 */

/* localdecomp:start func_L10_003B9DB0 */
typedef int u128_t_3B9DB0 __attribute__((mode(TI)));
typedef struct PickupL10Vars {
    u8 pad0[0x10];
    f32 f10;
    s16 f14;
} PickupL10Vars;
typedef struct PickupL10Moby {
    u8 pad0[0x20];
    u8 f20;
    u8 pad1[0x3];
    u8 *f24;
    u8 pad2[0x4];
    f32 f2C;
    u8 pad3[0x1];
    u8 f31;
    u8 pad4[0x2];
    u16 f34;
    u8 pad5[0xC];
    u8 f42;
    u8 f43;
    u8 pad6[0x1C];
    u8 f60;
    u8 pad7[0x7];
    PickupL10Vars *f68;
    u8 pad8[0x8C];
    f32 fF8;
} PickupL10Moby;
typedef struct T_3B9DB0 { s16 f0; s16 f2; s32 f4; } T_3B9DB0;
extern u8 hero[];
extern u8 hero_position[];
extern u8 sound_stream_state[];
extern u8 wrench_pickup_long_range[];
extern T_3B9DB0 D_L10_001DF034;
extern f32 pickup_l10_scale;
extern s32 D_L10_001DEC5C;
__asm__(".extern D_L10_001DE780, 4");
__asm__(".extern D_L10_001DF034, 16");

void sparkle_burst_at_moby(void *);
void moby_hero_scene_start(void *);
void hero_orbit_camera_update(void *);
s32 stream_voice_play_preloaded(void);
void item_give(s32);
void hero_teleport(void *, void *, s32, s32);
void camera_end_current(s32, s32);
s32 autosave_request(s32, s32);
void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
void message_show(s32, s32, s32);
void moby_remove(void *);
void hero_anim_set(s32, s32, f32);
s32 moby_state_entered(void *);
s32 timer_tick_short(void *);
s32 help_show(s32, s32);
f32 angle_add(f32, f32);
f32 dist2_xy(void *, void *);

/* Update for a collectable: it spins in place until the hero comes within 5 units, then follows
   the hero while it is collected, gives items 0x1A and 7, saves the game and finally shows a
   help message and removes itself. */
void item_l10_pickup_update(void *moby_ptr) {
    PickupL10Moby *moby = moby_ptr;
    PickupL10Vars *pvars;
    u8 *stream;
    u8 *hero_block;

    pvars = moby->f68;
    if (moby->f20 == 0) {
        if (wrench_pickup_long_range[0] != 0) {
            moby_remove(moby);
            return;
        }
        moby->f2C = *(f32 *)(moby->f24 + 0x24) * pickup_l10_scale;
        *(u128_t_3B9DB0 *)pvars = *(u128_t_3B9DB0 *)((u8 *)moby + 0x10);
        pvars->f10 = moby->fF8;
        moby_set_state(moby, 1, -1);
    }

    switch (moby->f20) {
    case 1:
        moby->fF8 = angle_add(moby->fF8, 0.090757132f);
        sparkle_burst_at_moby(moby);
        if (dist2_xy(hero_position, (u8 *)moby + 0x10) < 25.0f) {
            moby_hero_scene_start(moby);
        }
        break;
    case 2:
        stream = sound_stream_state;
        if (*(s16 *)(stream + 0x76) == 0) {
            if (*(s16 *)(stream + 0x9E) == 3 && *(s16 *)(stream + 0x98) < 0x1B58) {
                if (moby_state_entered(moby)) {
                    stream_voice_play_preloaded();
                }
            }
        }
        hero_block = hero;
        *(s16 *)(hero_block + 0x1DC) = 3;
        D_L10_001DF034.f4 = 1;
        hero_orbit_camera_update(moby);
        *(u128_t_3B9DB0 *)((u8 *)moby + 0x10) = *(u128_t_3B9DB0 *)(hero_block + 0x80);
        *(u128_t_3B9DB0 *)((u8 *)moby + 0xF0) = *(u128_t_3B9DB0 *)(hero_block + 0x90);
        if (*(u32 *)(hero_block + 0xC08) & 2) {
            hero_anim_set(0, 0, 25.0f);
        }
        if (moby->f42 == 1 && (moby->f60 & 2)) {
            if (moby->f43 != 0) {
                moby_anim_blend((u8 *)moby, 0, 0, 0);
            }
            moby->f31 = 0;
            moby->f34 = moby->f34 | 1;
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        if (timer_tick_short((u8 *)pvars + 0x14) != 0) {
            item_give(0x1A);
            item_give(7);
            D_L10_001DEC5C = 0;
            hero_teleport(hero_position, hero_position + 0x10, 0, 0);
            camera_end_current(0, 0);
            autosave_request(0, -1);
            pvars->f14 = 0x32;
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            message_show(0x1B82, 0x64, 0);
        }
        if (timer_tick_short((u8 *)pvars + 0x14) != 0 && help_show(0x1426, 0x114) != 0) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L10_003B9DB0 */
