#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_weapon_fire.h"

typedef struct VidcomicHeroWeaponView {
    u8 pad0[0x1B04];
    s32 x1B04;
    u8 pad1[0x1B24 - 0x1B08];
    u8 *x1B24;
    u8 pad2[0x25C0 - 0x1B28];
    u8 *x25C0;
} VidcomicHeroWeaponView;

typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} VidcomicHeroStateView;

extern VidcomicHeroStateView hero;
extern u8 *moby_spawn(s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void hero_change_state_vidcomic(s32, s32);

typedef struct {
    u8 pad0[0x43];
    u8 b43;
} VidcomicRecoilBody;
typedef struct {
    u8 pad0[0xC08];
    s32 w_C08;
    u8 pad1[0x1AC0 - 0xC0C];
    s32 w_1AC0;
    u8 pad2[0x25C0 - 0x1AC4];
    VidcomicRecoilBody *p_25C0;
    s32 w_25C4;
    u8 pad3[0x25CC - 0x25C8];
    s32 w_25CC;
    u8 pad4[0x25E9 - 0x25D0];
    u8 b_25E9;
    u8 pad5[0x25EB - 0x25EA];
    u8 b_25EB;
} VidcomicHeroRecoilView;

/* declared by functions of L30_004E5158.c, which this file was cut from */
extern void vidcomic_swap_hero_costume(s32);
extern void moby_remove(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void vidcomic_weapon_fire(s32);
typedef struct {
    u8 pad0[0x40];
    f32 f40;
    f32 f44;
} VidcomicCollNormalView;
extern VidcomicCollNormalView coll_result;

/* localdecomp:start func_L30_004E6AD0 */
typedef struct VidcomicHeroFireView {
    u8 pad0[0x1B04];
    s32 x1B04;
    u8 pad1[0x1B10 - 0x1B08];
    void *x1B10;
    u8 pad2[0x1B24 - 0x1B14];
    u8 *x1B24;
    u8 pad3[0x25C0 - 0x1B28];
    u8 *x25C0;
    s32 x25C4;
    u8 pad4[0x25E9 - 0x25C8];
    u8 x25E9;
    u8 pad5;
    u8 x25EB;
} VidcomicHeroFireView;

typedef struct VidcomicMuzzlePoint {
    f32 v[4];
} VidcomicMuzzlePoint;

extern f32 vidcomic_aim_angle(void);
extern void vidcomic_muzzle_point(VidcomicMuzzlePoint *, f32);
extern void hero_anim_layer_play(s32, s32, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void class_sound_play(s32, s32, u8 *, s32);
extern void vidcomic_missile_spawn(VidcomicMuzzlePoint *, f32);
extern void vidcomic_bomb_spawn(VidcomicMuzzlePoint *, f32);
extern void vidcomic_fireball_spawn(VidcomicMuzzlePoint *, f32);
extern void *vidcomic_flamethrower_spawn(void *);

/* Fires the vid-comic hero's weapon: marks him as firing, starts the firing animation for his
   state, animates the held moby and creates the shot for the current weapon type. */
void vidcomic_weapon_fire(s32 held) {
    VidcomicMuzzlePoint muzzle;
    f32 aim_angle;
    u8 *weapon;

    ((VidcomicHeroFireView *)&hero)->x25E9 = 1;
    ((VidcomicHeroFireView *)&hero)->x25EB = held;
    aim_angle = vidcomic_aim_angle();
    vidcomic_muzzle_point(&muzzle, aim_angle);
    if (((VidcomicHeroFireView *)&hero)->x25C4 == 0x9A) {
        hero_anim_set(((VidcomicHeroFireView *)&hero)->x1B04 == 4 ? 0x3F : 0xF, 0, 3.0f);
    } else if (((VidcomicHeroFireView *)&hero)->x25C4 == 0xA3) {
        s32 sequence;

        sequence = ((VidcomicHeroFireView *)&hero)->x1B04 == 4 ? 0x17 : 0x19;

        if (((VidcomicHeroFireView *)&hero)->x25C0[0x43] != 0x10) {
            s32 frame_offset = ((VidcomicHeroFireView *)&hero)->x1B04 == 4;
            if (((VidcomicHeroFireView *)&hero)->x25C0[0x43] % 3 == 2) {
                frame_offset = 2;
                if (((VidcomicHeroFireView *)&hero)->x1B04 == 4) {
                    frame_offset = 0;
                }
            }
            if (((VidcomicHeroFireView *)&hero)->x25C0[0x43] % 3 == 0) {
                frame_offset = 1;
                if (((VidcomicHeroFireView *)&hero)->x1B04 == 4) {
                    frame_offset = 2;
                }
            }
            sequence = ((VidcomicHeroFireView *)&hero)->x25C0[0x43] + frame_offset;
        }
        hero_anim_set(sequence, 0, 3.0f);
    } else if (((VidcomicHeroFireView *)&hero)->x1B04 != 4) {
        hero_anim_layer_play(1, 0x3E, 0, 0);
    }
    weapon = ((VidcomicHeroFireView *)&hero)->x1B24;
    if (weapon != 0 && !((*(u8 **)(weapon + 0x24))[0xC] < 2) && weapon[0x43] != 1) {
        moby_anim_blend(weapon, 1, 0, 4);
    }
    switch (((VidcomicHeroFireView *)&hero)->x1B04) {
    case 0:
        break;
    case 2:
        moby_play_sound(0x1F, 0, ((VidcomicHeroFireView *)&hero)->x25C0);
        vidcomic_missile_spawn(&muzzle, aim_angle);
        break;
    case 3:
        class_sound_play(0, 0, ((VidcomicHeroFireView *)&hero)->x1B24, 0x1C7D);
        vidcomic_bomb_spawn(&muzzle, aim_angle);
        break;
    case 4:
        if (((VidcomicHeroFireView *)&hero)->x1B10 == 0) {
            ((VidcomicHeroFireView *)&hero)->x1B10 = vidcomic_flamethrower_spawn(((VidcomicHeroFireView *)&hero)->x25C0);
        }
        break;
    case 1:
    case 5:
        moby_play_sound(0, 0, ((VidcomicHeroFireView *)&hero)->x25C0);
        vidcomic_fireball_spawn(&muzzle, aim_angle);
        break;
    }
}
/* localdecomp:end func_L30_004E6AD0 */

LINKER_REMNANT("asm/levels", func_L30_004E6D00);

/* localdecomp:start func_L30_004E6D08 */
/* Ends the vid-comic hero's firing pose: once the animation ends (and the shot is not
   hold-to-fire) it steps a recoil sequence back to its aiming one and clears the firing flag,
   which is also cleared when no object is at hero +0x1AC0 and his state type is not idle. */
void vidcomic_end_firing(void) {
    if (((*(VidcomicHeroRecoilView *)&hero).w_C08 & 2) != 0 && (*(VidcomicHeroRecoilView *)&hero).b_25EB == 0) {
        s32 sequence = (*(VidcomicHeroRecoilView *)&hero).p_25C0->b43;
        if (sequence == 19 || sequence == 22 || sequence == 25 || sequence == 28 || sequence == 31) {
            hero_anim_set((*(VidcomicHeroRecoilView *)&hero).p_25C0->b43 - 2, 0, 3.0f);
        }
        (*(VidcomicHeroRecoilView *)&hero).b_25E9 = 0;
    }
    if ((*(VidcomicHeroRecoilView *)&hero).w_25CC != 0) {
        if ((*(VidcomicHeroRecoilView *)&hero).w_1AC0 == 0) {
            (*(VidcomicHeroRecoilView *)&hero).b_25E9 = 0;
        }
    }
}
/* localdecomp:end func_L30_004E6D08 */

/* localdecomp:start func_L30_004E6DC8 */
/* Returns the armed version of a hero animation sequence when a weapon moby is held (0x2C to
   0x30, 7 to 0x2F, 1 to 0x31 or 0x3F), else the sequence unchanged. */
s32 vidcomic_armed_sequence(s32 sequence) {
    u8 *base = (u8 *)&hero;
    s32 armed;
    if (*(u8 **)(base + 0x1B24) != 0) {
        armed = 1;
    } else {
        armed = 0;
    }
    switch (sequence) {
    case 0x2C:
        if (armed) {
            return 0x30;
        }
        break;
    case 7:
        if (armed) {
            return 0x2F;
        }
        break;
    case 1:
        if (armed) {
            return *(s32 *)(base + 0x1B10) == 0 ? 0x31 : 0x3F;
        }
        break;
    }
    return sequence;
}
/* localdecomp:end func_L30_004E6DC8 */

/* localdecomp:start func_L30_004E6E50 */
/* Starts the vid-comic hero's melee swing: plays sequence 0x3A (restarting partway through if
   already playing), flags the swing, sets attack row 0, changes to state 0x9C unless walking and
   sets the landing lockout. */
void vidcomic_start_swing(void) {
    u8 *base = (u8 *)&hero;
    u8 *body = *(u8 **)(base + 0x25C0);
    s32 start_key = 0xE;
    s32 blend_ticks = 2;
    s32 state_type;

    if (body[0x43] == 0x3A) {
        start_key = 0xB;
        blend_ticks = 4;
    }
    hero_anim_set(0x3A, start_key, (f32)blend_ticks);
    state_type = *(s32 *)(base + 0x25CC);
    *(s16 *)(base + 0x1B3C) = 1;
    *(s16 *)(base + 0xBDC) = 0;
    if (state_type != 2) {
        hero_change_state_vidcomic(0x9C, 0);
    }
    *(s16 *)(base + 0x1E0) = 0x11;
}
/* localdecomp:end func_L30_004E6E50 */

/* localdecomp:start func_L30_004E6ED8 */
typedef int Q_004E6ED8 __attribute__((mode(TI)));

typedef struct VidcomicMeleePush {
    f32 x, y, z, w;
} __attribute__((aligned(16))) VidcomicMeleePush;

typedef struct VidcomicHeroMeleeView {
    u8 pad0[0xC08];
    s32 xC08;
    s32 xC0C;
    u8 pad1[0xC18 - 0xC10];
    f32 xC18;
    u8 pad2[0x1AE4 - 0xC1C];
    f32 x1AE4;
    u8 pad3[0x1B3C - 0x1AE8];
    s16 x1B3C;
    u8 pad4[0x25C0 - 0x1B3E];
    u8 *x25C0;
    u8 pad5[0x25CC - 0x25C4];
    s32 x25CC;
} VidcomicHeroMeleeView;

extern f32 vidcomic_melee_sound_frame;
__asm__(".extern D_L30_001DBFD4, 4");
extern void vec_scale(void *, void *, f32);
extern s32 anim_frame_crossed(f32);
extern s32 hero_play_sound(s32, s32);
extern void vidcomic_ball_damage(void *, void *, s32, s32, s32, s32, f32, f32);
extern s32 vidcomic_armed_sequence(s32);

/* Per-frame update of the melee swing begun with sequence 0x3A: plays its cue sound, damages
   between animation frames 11 and 19, chains into the follow-up sequences and clears the swing
   flag once the sequence has changed. */
void vidcomic_swing_update(void) {
    VidcomicMeleePush push_dir;

    if (((VidcomicHeroMeleeView *)&hero)->x1B3C == 0) {
        return;
    }
    *(Q_004E6ED8 *)&push_dir = 0;
    push_dir.x = 1.0f;
    push_dir.w = 1.0f;
    if (*(u16 *)(((VidcomicHeroMeleeView *)&hero)->x25C0 + 0x34) & 0x8000) {
        vec_scale(&push_dir, &push_dir, -1.0f);
    }
    if (anim_frame_crossed(vidcomic_melee_sound_frame) != 0) {
        hero_play_sound(7, 0);
    }
    if (((VidcomicHeroMeleeView *)&hero)->xC0C == 0 && 11.0f < ((VidcomicHeroMeleeView *)&hero)->xC18
        && ((VidcomicHeroMeleeView *)&hero)->xC18 < 19.0f) {
        vidcomic_ball_damage(((VidcomicHeroMeleeView *)&hero)->x25C0, &push_dir, 0, 0, 0, 0, ((VidcomicHeroMeleeView *)&hero)->x1AE4, 0.75f);
    }
    if (((VidcomicHeroMeleeView *)&hero)->x25CC == 2 && ((VidcomicHeroMeleeView *)&hero)->x25C0[0x43] == 0x3A
        && 27.5f <= ((VidcomicHeroMeleeView *)&hero)->xC18 && ((VidcomicHeroMeleeView *)&hero)->xC0C == 0) {
        hero_anim_set(0x2D, 0, 6.0f);
    }
    if (((VidcomicHeroMeleeView *)&hero)->x25CC == 0 && ((VidcomicHeroMeleeView *)&hero)->x25C0[0x43] == 0x3A
        && (((VidcomicHeroMeleeView *)&hero)->xC08 & 2)) {
        hero_anim_set(vidcomic_armed_sequence(1), 0, 4.0f);
    }
    if (((VidcomicHeroMeleeView *)&hero)->x25C0[0x43] != 0x3A) {
        ((VidcomicHeroMeleeView *)&hero)->x1B3C = 0;
    }
}
/* localdecomp:end func_L30_004E6ED8 */

/* localdecomp:start func_L30_004E70A8 */
typedef struct {
    u8 pad0[0x18];
    u8 *x18;
} VidcomicRayHitView;
typedef struct {
    u8 pad0[0x1DC];
    s16 h1DC;
    u8 pad1[0x25C0 - 0x1DE];
    u8 *p25C0;
} VidcomicHitHeroView;

extern u8 *coll_hit_mobys_vidcomic[];
extern s32 vidcomic_melee_window_active(void);
extern f32 vec3_dot(void *, void *);
extern void damage_queue(void *, void *);

/* Queues a damage record on each of n target mobys (the last ray-hit moby when n is below 2).
   For the hero's own moby, the hit is skipped while his melee window is active and the source is
   ahead of him, unless the record has flag 0x20000. Returns 1 if the hero was hit and his timer
   at +0x1DC is clear. */
s32 vidcomic_damage_targets(u8 *source, u8 *damage, s32 unused, s32 count) {
    f32 to_source[4] __attribute__((aligned(16)));
    s32 hero_hit = 0;
    s32 i;
    u8 *target;

    for (i = 0; i < count; i++) {
        if (count >= 2) {
            target = coll_hit_mobys_vidcomic[i];
        } else {
            target = ((VidcomicRayHitView *)&coll_result)->x18;
        }
        if (target == ((VidcomicHitHeroView *)&hero)->p25C0) {
            __asm__ __volatile__(
                "lqc2 $vf2, 0x10(%1)\n"
                "lqc2 $vf1, 0x10(%2)\n"
                "vsub.xyz $vf1, $vf1, $vf2\n"
                "sqc2 $vf1, 0(%0)\n"
                : : "r"(to_source), "r"(target), "r"(source) : "memory");
            if (!vidcomic_melee_window_active() || vec3_dot(((VidcomicHitHeroView *)&hero)->p25C0 + 0xC0, to_source) < 0.0f
                || (*(s32 *)(damage + 0x14) & 0x20000)) {
                damage_queue(target, damage);
                if (((VidcomicHitHeroView *)&hero)->h1DC == 0) {
                    hero_hit = 1;
                }
            }
        } else if (target != 0) {
            damage_queue(target, damage);
        }
    }
    return hero_hit;
}
/* localdecomp:end func_L30_004E70A8 */

/* localdecomp:start func_L30_004E71F0 */
typedef int Q_004E71F0 __attribute__((mode(TI)));

typedef struct E_004E71F0 {
    s32 x0;
    u8 pad[0xC];
} E_004E71F0;

typedef struct VidcomicHeroCostumeView {
    u8 pad0[0x80];
    Q_004E71F0 x80;
    Q_004E71F0 x90;
    u8 pad1[0x1AB0 - 0xA0];
    E_004E71F0 x1AB0[3];
    u8 pad2[0x1AFC - 0x1AE0];
    s32 x1AFC;
    u8 pad3[0x25C0 - 0x1B00];
    u8 *x25C0;
} VidcomicHeroCostumeView;

typedef struct VidcomicCostumeSaveFlags {
    u8 pad[0x77];
    u8 x77;
} VidcomicCostumeSaveFlags;

extern VidcomicCostumeSaveFlags player_bolts;
__asm__(".extern D_00142660_004E71F0, 16");
extern void moby_remove(void *);
extern s32 moby_get_colour_packed(void *);
extern void moby_set_colour_packed(void *, s32);

/* Replaces the hero's body moby with one of class 0x1EF9 (when a0 is set) or 0x1363, keeping
   position, lighting and animation state, and sets or clears the matching save flag. */
void vidcomic_swap_hero_costume(s32 alternate) {
    u8 sequences[2];
    u8 frames[2];
    u8 *moby;
    s32 i;
    s32 class_id = alternate != 0 ? 0x1EF9 : 0x1363;

    sequences[0] = ((VidcomicHeroCostumeView *)&hero)->x25C0[0x42];
    sequences[1] = ((VidcomicHeroCostumeView *)&hero)->x25C0[0x43];
    frames[0] = ((VidcomicHeroCostumeView *)&hero)->x25C0[0x40];
    frames[1] = ((VidcomicHeroCostumeView *)&hero)->x25C0[0x41];
    if (alternate != 0) {
        player_bolts.x77 |= 0x80;
    } else {
        player_bolts.x77 &= 0x7F;
    }
    moby = moby_spawn(class_id, 0x80);
    if (moby == 0) {
        return;
    }
    *(s16 *)(moby + 0x32) = 0xFF;
    *(Q_004E71F0 *)(moby + 0x10) = ((Q_004E71F0 *)((u8 *)&hero + 0x80))[0];
    *(Q_004E71F0 *)(moby + 0xF0) = ((Q_004E71F0 *)((u8 *)&hero + 0x80))[1];
    *(long *)(moby + 0x38) = *(long *)(((VidcomicHeroCostumeView *)&hero)->x25C0 + 0x38);
    moby_remove(((VidcomicHeroCostumeView *)&hero)->x25C0);
    ((VidcomicHeroCostumeView *)&hero)->x25C0 = moby;
    *(s32 *)(moby + 0x64) = 0;
    *(u16 *)(((VidcomicHeroCostumeView *)&hero)->x25C0 + 0x34) |= 2;
    *(f32 *)(((VidcomicHeroCostumeView *)&hero)->x25C0 + 0x2C) *= 0.83f;
    if (*(s16 *)(((VidcomicHeroCostumeView *)&hero)->x25C0 + 0xAA) == 0x1EF9) {
        ((VidcomicHeroCostumeView *)&hero)->x1AFC = moby_get_colour_packed(((VidcomicHeroCostumeView *)&hero)->x25C0);
        moby_set_colour_packed(((VidcomicHeroCostumeView *)&hero)->x25C0, 0x606060);
    } else {
        moby_set_colour_packed(((VidcomicHeroCostumeView *)&hero)->x25C0, ((VidcomicHeroCostumeView *)&hero)->x1AFC);
    }
    ((VidcomicHeroCostumeView *)&hero)->x25C0[0x42] = sequences[0];
    ((VidcomicHeroCostumeView *)&hero)->x25C0[0x43] = sequences[1];
    ((VidcomicHeroCostumeView *)&hero)->x25C0[0x40] = frames[0];
    ((VidcomicHeroCostumeView *)&hero)->x25C0[0x41] = frames[1];
    for (i = 2; i >= 0; i--) {
        ((VidcomicHeroCostumeView *)&hero)->x1AB0[i].x0 = 0;
    }
}
/* localdecomp:end func_L30_004E71F0 */
