#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/30_vidcomic_unnamed/gameplay/vidcomic/vidcomic_turret_boss_pick_idle_aim.h"
#include "vu0.h"

typedef struct { u8 pad0[0x20]; u8 state; u8 pad21[0x43 - 0x21]; u8 anim; u8 pad44[0x68 - 0x44]; void *pvars; } VidcomicTurretMoby;
typedef struct { u8 pad0[0x50]; f32 health; s16 max_health; u8 pad56[0x210 - 0x56]; f32 aim_angle; s32 state; s32 period; u8 pad21c[0x220 - 0x21c]; f32 start_angle; } VidcomicTurret;

/* localdecomp:start func_L30_00349390 */
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
__asm__(".extern D_L30_001DD2F8, 4");
extern s32 vidcomic_turret_boss_idle_frames[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD2D8, 4");
extern f32 vidcomic_turret_boss_idle_weights[] __attribute__((section(".sdata")));

typedef struct { u8 pad0[0x9C]; s32 attacks[8]; s32 watched_attack; } VidcomicTurretBoss;

/* In phases 3 to 5, chooses what the boss's head does between attacks and for how long: a
   weighted random pick of the kind, and for kind 2 one of the running attack slots. */
void vidcomic_turret_boss_pick_idle_aim(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 kind = 0;
    f32 roll;

    if (moby[0x20] >= 3 && moby[0x20] < 6) {
        *(s32 *)(pvars + 0xD0) = vidcomic_turret_boss_idle_frames[moby[0x20] - 3];
        roll = rand_range(0.0f, 1.0f);
        while (vidcomic_turret_boss_idle_weights[kind] < roll) {
            roll -= vidcomic_turret_boss_idle_weights[kind];
            kind++;
        }
        kind++;
        *(s32 *)(pvars + 0xCC) = kind;
        if (kind == 2) {
            ((VidcomicTurretBoss *)pvars)->watched_attack = ((VidcomicTurretBoss *)pvars)->attacks[rand_int(0, moby[0x20] - 3)];
        }
    }
}
/* localdecomp:end func_L30_00349390 */

/* localdecomp:start func_L30_00349470 */
extern void vidcomic_turret_boss_part_position(void *, void *, float *);
extern void vec_set_length(void *, void *, f32);
extern f32 vidcomic_turret_boss_head_angle_scale;
__asm__(".extern D_L30_001DD2F0, 4");

/* Sets the head joint's target angles so that the head points at target. */
void vidcomic_turret_boss_aim_at(u8 *moby, void *target) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 origin[4];
    f32 direction[4];
    f32 scale;

    vidcomic_turret_boss_part_position(moby, 0, origin);
    vec_sub_ab(direction, target, origin);
    vec_set_length(direction, direction, 1.0f);
    scale = vidcomic_turret_boss_head_angle_scale;
    *(f32 *)(pvars + 0x68) = direction[0] * scale;
    *(f32 *)(pvars + 0x64) = direction[2] * (-scale);
}
/* localdecomp:end func_L30_00349470 */

/* localdecomp:start func_L30_003494F0 */
extern void vec_set_length(void *, void *, f32);
extern f32 vidcomic_turret_boss_head_angle_scale;
__asm__(".extern D_L30_001DD2F0, 4");

/* Writes the unit direction the head currently points in, in the x-z plane, to out. */
void vidcomic_turret_boss_aim_direction(u8 *moby, f32 *out) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 scale;

    qzero(out);
    scale = vidcomic_turret_boss_head_angle_scale;
    out[0] = *(f32 *)(pvars + 0x48) / scale;
    out[2] = *(f32 *)(pvars + 0x44) / -scale;
    vec_set_length(out, out, 1.0f);
}
/* localdecomp:end func_L30_003494F0 */

/* localdecomp:start func_L30_00349550 */
__asm__(".extern D_L30_001DD1F0_00349550, 4");
extern s32 vidcomic_turret_boss_attack_frames_00349550[] __attribute__((section(".sdata")));

/* Returns how far the attack in slot has got, from 0 to 1, or 0 outside phases 3 to 5. Slot 0 is
   the head, 1 and 2 the turret pairs, 3 and 4 the bomber droppers. */
f32 vidcomic_turret_boss_attack_progress(u8 *moby, u32 slot) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 duration;

    if (slot >= 5) {
        return 0.0f;
    }
    if (moby[0x20] < 3) {
        return 0.0f;
    }
    if (moby[0x20] >= 6) {
        return 0.0f;
    }
    duration = vidcomic_turret_boss_attack_frames_00349550[moby[0x20] - 3];
    if (slot == 0) {
        return 1.0f - *(s32 *)(pvars + 0xD0) / duration;
    }
    if (slot == 1) {
        return 1.0f - *(s32 *)(pvars + 0x110) / duration;
    }
    if (slot == 2) {
        return 1.0f - *(s32 *)(pvars + 0x120) / duration;
    }
    if (slot == 3) {
        return 1.0f - *(s32 *)(pvars + 0xF0) / duration;
    }
    if (slot == 4) {
        return 1.0f - *(s32 *)(pvars + 0x100) / duration;
    }
    return 0.0f;
}
/* localdecomp:end func_L30_00349550 */

/* localdecomp:start func_L30_00349630 */
typedef int Q_00349630 __attribute__((mode(TI)));
typedef struct { u8 p0[0x10]; Q_00349630 q; u8 p20[0xE0]; } E_00349630;
__asm__(".extern D_L30_001DF71C, 16");
extern u8 *moby_array;
extern void moby_joint_matrix(void *, s32, void *);

/* Writes the position of one of the boss's parts to out: joint 3 for part 0, else the moby of
   one of its turrets or bomber droppers (parts 1 to 4). Writes zero for other values. */
void vidcomic_turret_boss_part_position(void *moby, void *part, float *out) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    Q_00349630 joint_matrix[4];

    if ((u32)part >= 5) {
        qzero(out);
        return;
    }
    switch ((u32)part) {
    case 0:
        moby_joint_matrix(moby, 3, joint_matrix);
        *(Q_00349630 *)out = joint_matrix[3];
        return;
    case 1:
        *(Q_00349630 *)out = ((E_00349630 *)moby_array)[*(s32 *)(pvars + 0x104)].q;
        break;
    case 2:
        *(Q_00349630 *)out = ((E_00349630 *)moby_array)[*(s32 *)(pvars + 0x114)].q;
        break;
    case 3:
        *(Q_00349630 *)out = ((E_00349630 *)moby_array)[*(s32 *)(pvars + 0xE4)].q;
        break;
    case 4:
        *(Q_00349630 *)out = ((E_00349630 *)moby_array)[*(s32 *)(pvars + 0xF4)].q;
        break;
    }
}
/* localdecomp:end func_L30_00349630 */

/* localdecomp:start func_L30_003496D8 */
__asm__(".extern D_001DF71C_sda, 4");
__asm__(".extern D_001DD370_sda, 4");
extern u8 *moby_array_sda;
extern s32 D_001DD370_sda;
extern void moby_colour_pulse_update(void *, void *);
extern u8 *damage_queue_get(u8 *, s32, s32);
extern s32 timer_tick(void *);
extern void moby_hit_flash_start_front(void *, void *);

/* Handles hits on the boss. It ignores them while shielded, briefly after the last hit, and when
   they come from a moby of its turrets' class; otherwise it takes off health (pvars +0xB0) and
   flashes. */
void vidcomic_turret_boss_take_hits(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    u8 *attacker;

    moby_colour_pulse_update(moby, pvars + 0x80);
    hit = damage_queue_get(moby, 0x10000, 0);
    *(u8 *)(moby + 0xA8) = 0xFF;
    if (*(s32 *)(pvars + 0xA8) != 0 || timer_tick(pvars + 0xAC) == 0) {
        hit = 0;
    }
    if (hit == 0) {
        return;
    }
    attacker = *(u8 **)(hit + 0x20);
    if (attacker != 0 && *(s16 *)(attacker + 0xAA) ==
                       *(s16 *)((*(s32 *)(pvars + 0x104) << 8) + (s32)moby_array_sda + 0xAA)) {
        return;
    }
    {
        f32 damage = *(f32 *)(hit + 0x2C);
        *(u8 *)(pvars + 0x87) = 0xFF;
        *(s32 *)(pvars + 0xB0) -= (s32)damage;
    }
    moby_hit_flash_start_front(moby, pvars + 0x80);
    *(s32 *)(pvars + 0xAC) = D_001DD370_sda;
}
/* localdecomp:end func_L30_003496D8 */

/* localdecomp:start func_L30_003497B0 */
typedef struct { u8 pad0[0x34]; u16 mode_flags; u8 pad36[0x98 - 0x36]; s32 collision; u8 pad9C[0x100 - 0x9C]; } E_003497B0;
__asm__(".extern D_L30_001DF71C, 16");
extern u8 *moby_array;
__asm__(".extern D_L30_001DD36C, 4");
extern f32 D_L30_001DD36C;
extern void func_L30_00321070(void *, f32);
extern void vidcomic_turret_setup(void *, f32, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Initializes the boss: clears its attack slots and timers, resets the droppers, puts the four
   turrets into state 4 and hides the moby named by pvars +0x90 (probably an arena barrier). */
void vidcomic_turret_boss_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *part;
    f32 dropper_value;
    s32 i;

    for (i = 2; i >= 0; i--) {
        ((s32 *)(pvars + 0x9C))[i] = -1;
    }
    part = moby_array + (*(s32 *)(pvars + 0xE4) << 8);
    dropper_value = D_L30_001DD36C;
    *(s32 *)(pvars + 0xA8) = 0;
    *(s32 *)(pvars + 0xAC) = 0;
    *(s32 *)(pvars + 0xCC) = 0;
    *(s32 *)(pvars + 0xD0) = 0;
    *(s32 *)(pvars + 0xC4) = 0;
    *(s32 *)(pvars + 0xC8) = 0;
    *(s32 *)(pvars + 0xEC) = 0;
    *(s32 *)(pvars + 0xF0) = 0;
    *(s32 *)(pvars + 0xFC) = 0;
    *(s32 *)(pvars + 0x100) = 0;
    func_L30_00321070(part, dropper_value);
    func_L30_00321070(moby_array + (*(s32 *)(pvars + 0xF4) << 8), D_L30_001DD36C);
    part = moby_array + (*(s32 *)(pvars + 0x104) << 8);
    *(s32 *)(pvars + 0x10C) = 0;
    *(s32 *)(pvars + 0x110) = 0;
    vidcomic_turret_setup(part, -0.77f, 4, 0x3C);
    vidcomic_turret_setup(moby_array + (*(s32 *)(pvars + 0x108) << 8), -0.77f, 4, 0x3C);
    part = moby_array + (*(s32 *)(pvars + 0x114) << 8);
    *(s32 *)(pvars + 0x11C) = 0;
    *(s32 *)(pvars + 0x120) = 0;
    vidcomic_turret_setup(part, -0.77f, 4, 0x3C);
    vidcomic_turret_setup(moby_array + (*(s32 *)(pvars + 0x118) << 8), -0.77f, 4, 0x3C);
    ((E_003497B0 *)moby_array)[*(s32 *)(pvars + 0x90)].mode_flags |= 0x41;
    ((E_003497B0 *)moby_array)[*(s32 *)(pvars + 0x90)].mode_flags &= 0xEFFF;
    ((E_003497B0 *)moby_array)[*(s32 *)(pvars + 0x90)].collision = 0;
    moby_sounds_stop(&((E_003497B0 *)moby_array)[*(s32 *)(pvars + 0x90)], 1);
}
/* localdecomp:end func_L30_003497B0 */

/* localdecomp:start func_L30_00349968 */
/* Returns 1 while the attack in slot is running. With attacks_only non-zero, slot 0 counts only
   for head attack kinds 4 to 6, not the idle aiming. */
s32 vidcomic_turret_boss_attack_busy(u8 *moby, u32 slot, s32 attacks_only) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (slot >= 5) {
        return 0;
    }
    if (slot == 0 && *(s32 *)(pvars + 0xD0) > 0) {
        if (attacks_only != 0 && *(s32 *)(pvars + 0xCC) != 4 && *(s32 *)(pvars + 0xCC) != 5 && *(s32 *)(pvars + 0xCC) != 6) {
            return 0;
        }
        return 1;
    }
    if (slot == 1 && *(s32 *)(pvars + 0x110) > 0) {
        return 1;
    }
    if (slot == 2 && *(s32 *)(pvars + 0x120) > 0) {
        return 1;
    }
    if (slot == 3 && *(s32 *)(pvars + 0xF0) > 0) {
        return 1;
    }
    if (slot == 4 && *(s32 *)(pvars + 0x100) > 0) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L30_00349968 */

/* localdecomp:start func_L30_00349A20 */
extern f32 vidcomic_turret_boss_dropper_weights_phase3[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD278, 8");
extern f32 vidcomic_turret_boss_dropper_weights_phase4[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD288, 8");
extern f32 vidcomic_turret_boss_dropper_weights_phase5[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD298, 8");
extern s32 vidcomic_turret_boss_attack_frames_00349A20[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD1F0_00349A20, 8");
extern f32 rand_range(f32, f32);

/* Starts a bomber dropper attack (slot 3 or 4): picks its kind from the phase's weight table and
   restarts that dropper's timer and drop count. */
void vidcomic_turret_boss_start_dropper_attack(u8 *moby, s32 slot) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 *weights;
    s32 duration;
    s32 kind;
    f32 roll;

    kind = 0;
    if (moby[0x20] == 3) {
        weights = vidcomic_turret_boss_dropper_weights_phase3;
    } else if (moby[0x20] == 4) {
        weights = vidcomic_turret_boss_dropper_weights_phase4;
    } else if (moby[0x20] == 5) {
        weights = vidcomic_turret_boss_dropper_weights_phase5;
    } else {
        return;
    }
    duration = vidcomic_turret_boss_attack_frames_00349A20[moby[0x20] - 3];
    roll = rand_range(0.0f, 1.0f);
    while (weights[kind] < roll) {
        roll -= weights[kind];
        kind++;
    }
    kind++;
    if (slot == 3) {
        *(s32 *)(pvars + 0xEC) = kind;
        *(s32 *)(pvars + 0xF0) = duration;
        *(s32 *)(pvars + 0xE8) = 0;
    } else {
        *(s32 *)(pvars + 0xFC) = kind;
        *(s32 *)(pvars + 0x100) = duration;
        *(s32 *)(pvars + 0xF8) = 0;
    }
}
/* localdecomp:end func_L30_00349A20 */

/* localdecomp:start func_L30_00349B28 */
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
__asm__(".extern D_L30_001DD1F0, 4");
extern s32 vidcomic_turret_boss_attack_frames[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD2A8, 4");
extern f32 vidcomic_turret_boss_head_weights_phase3[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD2B8, 4");
extern f32 vidcomic_turret_boss_head_weights_phase4[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD2C8, 4");
extern f32 vidcomic_turret_boss_head_weights_phase5[] __attribute__((section(".sdata")));
extern s32 vidcomic_turret_boss_head_anim_blend;

/* Starts a head attack: picks kind 4 (sweep, in a random direction), 5 or 6 from the phase's
   weight table and restarts the head's timer. Kind 6 also shields the boss. */
void vidcomic_turret_boss_start_head_attack(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 *weights;
    f32 roll;
    s32 kind = 0;

    if (moby[0x20] == 3) {
        weights = vidcomic_turret_boss_head_weights_phase3;
    } else if (moby[0x20] == 4) {
        weights = vidcomic_turret_boss_head_weights_phase4;
    } else if (moby[0x20] == 5) {
        weights = vidcomic_turret_boss_head_weights_phase5;
    } else {
        return;
    }
    *(s32 *)(pvars + 0xD0) = vidcomic_turret_boss_attack_frames[moby[0x20] - 3];
    roll = rand_range(0.0f, 1.0f);
    while (weights[kind] < roll) {
        roll -= weights[kind];
        kind++;
    }
    kind += 4;
    *(s32 *)(pvars + 0xCC) = kind;
    if (kind == 4) {
        *(s32 *)(pvars + 0xC0) = rand_int(0, 1);
    }
    if (*(s32 *)(pvars + 0xCC) == 6) {
        if (moby[0x43] != 1) {
            moby_anim_blend(moby, 1, 0, (vidcomic_turret_boss_head_anim_blend * 5 + 2) / 6);
        }
        *(s32 *)(pvars + 0xA8) = 1;
    } else {
        if (moby[0x43] != 2) {
            moby_anim_blend(moby, 2, 0, (vidcomic_turret_boss_head_anim_blend * 5 + 2) / 6);
        }
        *(s32 *)(pvars + 0xA8) = 0;
    }
}
/* localdecomp:end func_L30_00349B28 */

/* localdecomp:start func_L30_00349CA8 */
extern f32 rand_range(f32, f32);
extern void vidcomic_turret_setup(void *, f32, s32, s32);
__asm__(".extern D_L30_001DF71C, 16");
extern u8 *moby_array;
__asm__(".extern D_L30_001DD1F0_00349CA8, 4");
extern s32 vidcomic_turret_boss_attack_frames_00349CA8[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD248, 4");
extern f32 vidcomic_turret_boss_turret_weights_phase3[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD258, 4");
extern f32 vidcomic_turret_boss_turret_weights_phase4[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD268, 4");
extern f32 vidcomic_turret_boss_turret_weights_phase5[] __attribute__((section(".sdata")));

/* Starts an attack of a turret pair (slot 1 or 2): picks a kind from the phase's weight table;
   kinds 1 and 2 put both turrets into that turret state with their start angles and start the
   slot's timer. */
void vidcomic_turret_boss_start_turret_attack(u8 *moby, s32 slot) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 *weights;
    f32 roll;
    s32 duration;
    s32 kind = 0;

    if (moby[0x20] == 3) {
        weights = vidcomic_turret_boss_turret_weights_phase3;
    } else if (moby[0x20] == 4) {
        weights = vidcomic_turret_boss_turret_weights_phase4;
    } else if (moby[0x20] == 5) {
        weights = vidcomic_turret_boss_turret_weights_phase5;
    } else {
        return;
    }
    duration = vidcomic_turret_boss_attack_frames_00349CA8[moby[0x20] - 3];
    roll = rand_range(0.0f, 1.0f);
    while (weights[kind] < roll) {
        roll -= weights[kind];
        kind++;
    }
    kind++;
    switch (kind) {
    case 1:
        if (slot == 1) {
            vidcomic_turret_setup(moby_array + (*(s32 *)(pvars + 0x104) << 8), -0.77f, 1, 0x3C);
            vidcomic_turret_setup(moby_array + (*(s32 *)(pvars + 0x108) << 8), -1.54f, 1, 0x3C);
            *(s32 *)(pvars + 0x10C) = kind;
            *(s32 *)(pvars + 0x110) = duration;
        } else {
            vidcomic_turret_setup(moby_array + (*(s32 *)(pvars + 0x114) << 8), -2.31f, 1, 0x3C);
            vidcomic_turret_setup(moby_array + (*(s32 *)(pvars + 0x118) << 8), -1.54f, 1, 0x3C);
            *(s32 *)(pvars + 0x11C) = kind;
            *(s32 *)(pvars + 0x120) = duration;
        }
        break;
    case 3:
    case 4:
        break;
    case 2:
        if (slot == 1) {
            vidcomic_turret_setup(moby_array + (*(s32 *)(pvars + 0x104) << 8), -0.77f, 2, 0x3C);
            vidcomic_turret_setup(moby_array + (*(s32 *)(pvars + 0x108) << 8), -1.54f, 2, 0x3C);
            *(s32 *)(pvars + 0x10C) = kind;
            *(s32 *)(pvars + 0x110) = duration;
        } else {
            vidcomic_turret_setup(moby_array + (*(s32 *)(pvars + 0x114) << 8), -2.31f, 2, 0x3C);
            vidcomic_turret_setup(moby_array + (*(s32 *)(pvars + 0x118) << 8), -1.54f, 2, 0x3C);
            *(s32 *)(pvars + 0x11C) = kind;
            *(s32 *)(pvars + 0x120) = duration;
        }
        break;
    }
}
/* localdecomp:end func_L30_00349CA8 */

/* localdecomp:start func_L30_00349EE8 */
extern s32 vidcomic_turret_boss_attack_busy(u8 *, u32, s32);
extern void vidcomic_turret_boss_start_head_attack(u8 *);
extern void vidcomic_turret_boss_start_turret_attack(u8 *, s32);
extern void vidcomic_turret_boss_start_dropper_attack(u8 *, s32);
extern f32 rand_range(f32, f32);
__asm__(".extern D_L30_001DD200_00349EE8, 4");
extern f32 D_L30_001DD200_00349EE8[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD218, 4");
extern f32 vidcomic_turret_boss_slot_weights_phase4[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD230, 4");
extern f32 vidcomic_turret_boss_slot_weights_phase5[] __attribute__((section(".sdata")));

/* Picks one of the five attack slots that is not busy, weighted by the phase's table, starts its
   attack and returns the slot, or -1 if none can be picked. */
s32 vidcomic_turret_boss_start_random_attack(u8 *moby) {
    f32 *weights;
    f32 total_weight = 0.0f;
    f32 roll;
    s32 slot;
    s32 found;

    if (moby[0x20] == 3) {
        weights = D_L30_001DD200_00349EE8;
    } else if (moby[0x20] == 4) {
        weights = vidcomic_turret_boss_slot_weights_phase4;
    } else if (moby[0x20] == 5) {
        weights = vidcomic_turret_boss_slot_weights_phase5;
    } else {
        return -1;
    }
    for (slot = 0; slot < 5; slot++) {
        if (vidcomic_turret_boss_attack_busy(moby, slot, 1) == 0) {
            total_weight += weights[slot];
        }
    }
    roll = rand_range(0.0f, total_weight);
    found = 0;
    for (slot = 0; !found && slot < 5; slot++) {
        if (vidcomic_turret_boss_attack_busy(moby, slot, 1) == 0) {
            if (roll < weights[slot]) {
                found = 1;
            } else {
                roll -= weights[slot];
            }
        }
    }
    if (!found) {
        return -1;
    }
    slot--;
    if (slot == 0) {
        vidcomic_turret_boss_start_head_attack(moby);
    }
    if ((u32)(slot - 1) < 2) {
        vidcomic_turret_boss_start_turret_attack(moby, slot);
    }
    if ((u32)(slot - 3) < 2) {
        vidcomic_turret_boss_start_dropper_attack(moby, slot);
    }
    return slot;
}
/* localdecomp:end func_L30_00349EE8 */

/* localdecomp:start func_L30_0034A058 */
extern u8 zero_vector;
extern void vidcomic_turret_boss_part_position(void *, void *, float *);
extern void vidcomic_bomber_spawn(float *, u8 *, float, float);
/* Drops a bomber with zero velocity from just above the given boss part. */
void vidcomic_turret_boss_drop_bomber(void *moby, s32 unused, void *part) {
    float position[4];
    vidcomic_turret_boss_part_position(moby, part, position);
    position[2] += 0.5f;
    vidcomic_bomber_spawn(position, &zero_vector, 0.5f, 1.0f);
}
/* localdecomp:end func_L30_0034A058 */

/* localdecomp:start func_L30_0034A0A8 */
__asm__(".extern D_L30_001DF728, 16");
extern u8 *moby_list_first;
__asm__(".extern D_L30_001DEAB0, 4");
extern s32 vidcomic_hero_view_clamp_enabled;

/* Sets the value at +0x10C of the camera controller (class 0x1B55) to 1 or 0, probably a camera
   zone's weight, and turns the clamp that keeps the hero in view off when flag is set, on
   otherwise. */
void vidcomic_turret_boss_set_camera(s32 unused, s32 flag) {
    u8 *other = moby_list_first;
    u8 *camera_pvars = 0;

    if (other != 0) {
        do {
            if (*(s16 *)(other + 0xAA) == 0x1B55) {
                camera_pvars = *(u8 **)(other + 0x68);
            }
            other = *(u8 **)(other + 0x28);
        } while (other != 0);
    }
    if (camera_pvars != 0) {
        if (flag != 0) {
            *(f32 *)(camera_pvars + 0x10C) = 1.0f;
        } else {
            *(s32 *)(camera_pvars + 0x10C) = 0;
        }
    }
    vidcomic_hero_view_clamp_enabled = flag ^ 1;
}
/* localdecomp:end func_L30_0034A0A8 */

LINKER_REMNANT("asm/levels", func_L30_0034A100);

/* localdecomp:start func_L30_0034A108 */
typedef struct { u8 pad0[0x24]; u8 *p24; u8 pad28[0x34 - 0x28]; u16 h34; u8 pad36[0x98 - 0x36]; s32 w98; u8 pad9C[0x100 - 0x9C]; } VidcomicArenaMoby;
typedef struct {
    s32 barrier_a;
    s32 barrier_b;
    u8 pad8[0x10 - 0x8];
    s32 arena_cuboid;
    f32 near_x;
    f32 far_x;
    s32 side;
    u8 pad20[0x24 - 0x20];
    s32 invulnerable;
    s32 shot_frames;
    f32 ground_z;
    s32 turning;
    s32 timer;
} VidcomicLeapingBoss;

__asm__(".extern D_L30_001DF71C, 16");
extern u8 *moby_array;
extern u8 hero_position[];
__asm__(".extern D_L30_001DD3C0, 4");
extern f32 vidcomic_leaping_boss_fire_anim_speed __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3C4, 4");
extern f32 vidcomic_leaping_boss_windup_anim_speed __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3C8, 4");
extern f32 vidcomic_leaping_boss_leap_anim_speed __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3CC, 4");
extern f32 vidcomic_leaping_boss_flinch_anim_speed __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3D0, 4");
extern f32 D_L30_001DD3D0 __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3D4, 4");
extern f32 vidcomic_leaping_boss_idle_anim_speed __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3D8, 4");
extern s32 vidcomic_leaping_boss_burst_frames __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3E4, 4");
extern f32 vidcomic_leaping_boss_leap_start_frame __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3E8, 4");
extern f32 vidcomic_leaping_boss_leap_end_frame __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD3EC, 4");
extern f32 vidcomic_leaping_boss_leap_height __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD400, 4");
extern s32 vidcomic_leaping_boss_intro_frames __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD404, 4");
extern s32 vidcomic_leaping_boss_turn_frames __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD408, 4");
extern s32 vidcomic_leaping_boss_wait_frames __attribute__((section(".sdata")));
extern void moby_sounds_stop(void *, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern s32 timer_tick(void *);
extern f32 moby_anim_frame_number(void *);
extern f32 lerp(f32, f32, f32);
extern void moby_remove(void *);
extern void vidcomic_leaping_boss_set_camera(s32, s32);
extern void vidcomic_leaping_boss_fire(void *);
extern void vidcomic_leaping_boss_contact_damage(void *);
extern void vidcomic_leaping_boss_take_hits(u8 *);

/* Update of a vid-comic boss that fights from two sides of an arena: it waits for the hero to
   enter, shoots, leaps across to the other side and turns round, reacts to hits and is removed
   after its death animation. */
void vidcomic_leaping_boss_update(u8 *moby) {
    VidcomicLeapingBoss *pvars = *(VidcomicLeapingBoss **)(moby + 0x68);
    s32 anim_base;
    f32 frame;
    f32 progress;

    switch (moby[0x20]) {
    case 0:
        pvars->side = 0;
        pvars->shot_frames = 0;
        pvars->timer = 0;
        pvars->invulnerable = 1;
        ((VidcomicArenaMoby *)moby_array)[pvars->barrier_a].h34 |= 0x41;
        ((VidcomicArenaMoby *)moby_array)[pvars->barrier_a].h34 &= 0xEFFF;
        ((VidcomicArenaMoby *)moby_array)[pvars->barrier_a].w98 = 0;
        moby_sounds_stop(&((VidcomicArenaMoby *)moby_array)[pvars->barrier_a], 1);
        ((VidcomicArenaMoby *)moby_array)[pvars->barrier_b].h34 |= 0x41;
        ((VidcomicArenaMoby *)moby_array)[pvars->barrier_b].h34 &= 0xEFFF;
        ((VidcomicArenaMoby *)moby_array)[pvars->barrier_b].w98 = 0;
        moby_sounds_stop(&((VidcomicArenaMoby *)moby_array)[pvars->barrier_b], 1);
        pvars->ground_z = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
        if (moby[0x43] != 1) {
            moby_anim_blend(moby, 1, 0, 0);
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (point_in_cuboid(hero_position, pvars->arena_cuboid, 0) != 0) {
            ((VidcomicArenaMoby *)moby_array)[pvars->barrier_a].h34 &= 0xFFBE;
            ((VidcomicArenaMoby *)moby_array)[pvars->barrier_a].h34 |= *(u16 *)(((VidcomicArenaMoby *)moby_array)[pvars->barrier_a].p24 + 0x44) & 0x1000;
            ((VidcomicArenaMoby *)moby_array)[pvars->barrier_a].w98 = *(s32 *)(((VidcomicArenaMoby *)moby_array)[pvars->barrier_a].p24 + 0x10);
            ((VidcomicArenaMoby *)moby_array)[pvars->barrier_b].h34 &= 0xFFBE;
            ((VidcomicArenaMoby *)moby_array)[pvars->barrier_b].h34 |= *(u16 *)(((VidcomicArenaMoby *)moby_array)[pvars->barrier_b].p24 + 0x44) & 0x1000;
            ((VidcomicArenaMoby *)moby_array)[pvars->barrier_b].w98 = *(s32 *)(((VidcomicArenaMoby *)moby_array)[pvars->barrier_b].p24 + 0x10);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            pvars->timer = vidcomic_leaping_boss_intro_frames;
        }
        vidcomic_leaping_boss_set_camera((s32)moby, 0);
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            pvars->turning = 0;
            pvars->timer = vidcomic_leaping_boss_wait_frames;
            pvars->invulnerable = 0;
            *(f32 *)(moby + 0x48) = vidcomic_leaping_boss_idle_anim_speed;
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 8);
            }
        }
        if (pvars->turning != 0) {
            if (pvars->side == 1) {
                *(f32 *)(moby + 0xF8) = (1.0f - (f32)pvars->timer / (f32)vidcomic_leaping_boss_turn_frames) * 3.1415927f;
            } else {
                *(f32 *)(moby + 0xF8) = (f32)pvars->timer / (f32)vidcomic_leaping_boss_turn_frames * 3.1415927f;
            }
        }
        if (timer_tick(&pvars->timer)) {
            if (pvars->turning == 0) {
                pvars->invulnerable = 1;
                pvars->timer = vidcomic_leaping_boss_turn_frames;
                pvars->turning = 1;
                if (moby[0x43] != 6) {
                    moby_anim_blend(moby, 6, 0, 8);
                }
            } else {
                pvars->turning = 0;
                pvars->side = pvars->side == 0;
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            pvars->invulnerable = 1;
            *(f32 *)(moby + 0x48) = D_L30_001DD3D0;
            if (moby[0x43] != (pvars->side == 1 ? 3 : 2)) {
                moby_anim_blend(moby, pvars->side == 1 ? 3 : 2, 0, 8);
            }
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        anim_base = pvars->side == 1 ? 4 : 0;
        if (moby_state_entered(moby)) {
            if (moby[0x43] != anim_base + 8) {
                moby_anim_blend(moby, anim_base + 8, 0, 8);
            }
            moby[0xBC] = 0;
            *(f32 *)(moby + 0x48) = vidcomic_leaping_boss_windup_anim_speed;
            pvars->shot_frames = 0;
        }
        if (moby[0x60] & 2) {
            if (moby[0xBC] == 0) {
                if (moby[0x43] != anim_base + 10) {
                    moby_anim_blend(moby, anim_base + 10, 0, 2);
                }
                moby[0xBC] = 1;
                *(f32 *)(moby + 0x48) = vidcomic_leaping_boss_fire_anim_speed;
                vidcomic_leaping_boss_fire(moby);
            }
            if (moby[0xBC] == 1) {
                pvars->shot_frames++;
                vidcomic_leaping_boss_fire(moby);
                if (pvars->shot_frames >= vidcomic_leaping_boss_burst_frames) {
                    if (moby[0x43] != anim_base + 11) {
                        moby_anim_blend(moby, anim_base + 11, 0, 2);
                    }
                    moby[0xBC] = 2;
                    *(f32 *)(moby + 0x48) = vidcomic_leaping_boss_windup_anim_speed;
                }
            }
            if (moby[0xBC] == 2) {
                moby_set_state(moby, 6, -1);
            }
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            *(s32 *)(moby + 0x98) = 0;
            if (moby[0x43] != 5) {
                moby_anim_blend(moby, 5, 0, 4);
            }
            *(f32 *)(moby + 0x48) = vidcomic_leaping_boss_leap_anim_speed;
        }
        frame = moby_anim_frame_number(moby);
        if (vidcomic_leaping_boss_leap_start_frame <= frame && frame <= vidcomic_leaping_boss_leap_end_frame) {
            progress = (frame - vidcomic_leaping_boss_leap_start_frame) / (vidcomic_leaping_boss_leap_end_frame - vidcomic_leaping_boss_leap_start_frame);
            if (pvars->side == 1) {
                *(f32 *)(moby + 0x10) = lerp(pvars->near_x, pvars->far_x, progress);
            } else {
                *(f32 *)(moby + 0x10) = lerp(pvars->far_x, pvars->near_x, progress);
            }
            /* Parabolic leap height. */
            *(f32 *)(moby + 0x18) = pvars->ground_z + vidcomic_leaping_boss_leap_height * 4.0f * progress * (1.0f - progress);
        }
        if (vidcomic_leaping_boss_leap_end_frame < frame) {
            pvars->invulnerable = 0;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            *(f32 *)(moby + 0x18) = pvars->ground_z;
            *(f32 *)(moby + 0x10) = pvars->side == 1 ? pvars->far_x : pvars->near_x;
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            if (moby[0x43] != 0x10) {
                moby_anim_blend(moby, 0x10, 0, 8);
            }
            *(f32 *)(moby + 0x48) = vidcomic_leaping_boss_flinch_anim_speed;
            pvars->invulnerable = 1;
        }
        if (moby[0x60] & 2) {
            if (pvars->turning == 0) {
                pvars->timer = 0;
            }
            if (moby[0x43] != 6) {
                moby_anim_blend(moby, 6, 0, 8);
            }
            moby[0x20] = 3;
        }
        break;
    case 8:
        if (moby_state_entered(moby)) {
            if (moby[0x43] != 0x11) {
                moby_anim_blend(moby, 0x11, 0, 8);
            }
        }
        vidcomic_leaping_boss_set_camera((s32)moby, 1);
        if (moby[0x60] & 2) {
            vidcomic_leaping_boss_set_camera((s32)moby, 1);
            ((VidcomicArenaMoby *)moby_array)[pvars->barrier_a].h34 |= 0x41;
            ((VidcomicArenaMoby *)moby_array)[pvars->barrier_a].h34 &= 0xEFFF;
            ((VidcomicArenaMoby *)moby_array)[pvars->barrier_a].w98 = 0;
            moby_sounds_stop(&((VidcomicArenaMoby *)moby_array)[pvars->barrier_a], 1);
            ((VidcomicArenaMoby *)moby_array)[pvars->barrier_b].h34 |= 0x41;
            ((VidcomicArenaMoby *)moby_array)[pvars->barrier_b].h34 &= 0xEFFF;
            ((VidcomicArenaMoby *)moby_array)[pvars->barrier_b].w98 = 0;
            moby_sounds_stop(&((VidcomicArenaMoby *)moby_array)[pvars->barrier_b], 1);
            moby_remove(moby);
            return;
        }
        break;
    }
    if (moby[0x20] != 6) {
        vidcomic_leaping_boss_contact_damage(moby);
    }
    vidcomic_leaping_boss_take_hits(moby);
}
/* localdecomp:end func_L30_0034A108 */

/* localdecomp:start func_L30_0034A968 */
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void ball_damage(void *, s32, void *, void *, f32);
extern f32 vidcomic_leaping_boss_contact_radius;
__asm__(".extern D_L30_001DD3F0, 4");
extern s32 vidcomic_leaping_boss_contact_damage_value;
__asm__(".extern D_L30_001DD3DC, 4");

typedef struct {
    u8 pad0[0x20];
    s32 flags;
    u8 pad24[0xC];
} VidcomicContactDamage;

/* Queues contact damage around the boss, a little above its origin, pushing what it touches
   towards the middle of the arena. */
void vidcomic_leaping_boss_contact_damage(void *moby_ptr) {
    u8 *moby;
    u8 *pvars;
    VidcomicContactDamage damage;
    vu0_v4 push;
    vu0_v4 center;

    moby = moby_ptr;
    pvars = *(u8 **)(moby + 0x68);
    center = *(vu0_v4 *)(moby + 0x10);
    push = *(vu0_v4 *)(moby + 0x10);
    center.z += vidcomic_leaping_boss_contact_radius;
    push.z = *(f32 *)(pvars + 0x2C);
    push.x = (*(f32 *)(pvars + 0x14) + *(f32 *)(pvars + 0x18)) * 0.5f;
    vec_sub_ba(&push, &push, moby + 0x10);
    damage_info_fill(&damage, moby, 1, (f32)vidcomic_leaping_boss_contact_damage_value, &push);
    damage.flags |= 1;
    ball_damage(&center, 0x10, moby, &damage, vidcomic_leaping_boss_contact_radius);
}
/* localdecomp:end func_L30_0034A968 */

/* localdecomp:start func_L30_0034AA20 */
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void moby_joint_matrix(void *, s32, void *);
extern char *vidcomic_shot_spawn(char *object, char *a1, char *a2, s32 a3, s32 a4, float f12);
extern u8 hero_position[];
__asm__(".extern D_L30_001DD3E0, 4");
extern s32 vidcomic_leaping_boss_aimed_fire_health;
__asm__(".extern D_L30_001DD3F4, 4");
extern f32 vidcomic_leaping_boss_shot_spread;
__asm__(".extern D_L30_001DD3F8, 4");
extern f32 vidcomic_leaping_boss_aim_jitter;
__asm__(".extern D_L30_001DD3FC, 4");
extern f32 vidcomic_leaping_boss_shot_speed;

/* Fires the boss's two shots from the joints of the side it faces. While its health is above
   `vidcomic_leaping_boss_aimed_fire_health` they fly level across the arena with some random spread; below that they are
   aimed at the hero and use another color. */
void vidcomic_leaping_boss_fire(void *moby_ptr) {
    u8 *moby = (u8 *)moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 velocity[4] __attribute__((aligned(16)));
    f32 joint_matrix[16] __attribute__((aligned(16)));
    s32 color;

    qzero(velocity);
    if (vidcomic_leaping_boss_aimed_fire_health < *(s32 *)(pvars + 0x20)) {
        velocity[0] = (*(s32 *)(pvars + 0x1C) == 1) ? 1.0f : -1.0f;
        color = 0xFF0000;
        velocity[2] = rand_range(-vidcomic_leaping_boss_shot_spread, vidcomic_leaping_boss_shot_spread);
        vec_set_length(velocity, velocity, vidcomic_leaping_boss_shot_speed);
    } else {
        vec_sub_ba(velocity, hero_position, moby + 0x10);
        color = 0xFF00;
        velocity[0] *= rand_range(1.0f - vidcomic_leaping_boss_aim_jitter, vidcomic_leaping_boss_aim_jitter + 1.0f);
        vec_set_length(velocity, velocity, vidcomic_leaping_boss_shot_speed);
    }
    if (*(s32 *)(pvars + 0x1C) == 1) {
        moby_joint_matrix(moby, 3, joint_matrix);
        vidcomic_shot_spawn((char *)moby, (char *)velocity, (char *)&joint_matrix[12], color, color, 1.0f);
        moby_joint_matrix(moby, 4, joint_matrix);
        vidcomic_shot_spawn((char *)moby, (char *)velocity, (char *)&joint_matrix[12], color, color, 1.0f);
    } else {
        moby_joint_matrix(moby, 1, joint_matrix);
        vidcomic_shot_spawn((char *)moby, (char *)velocity, (char *)&joint_matrix[12], color, color, 1.0f);
        moby_joint_matrix(moby, 2, joint_matrix);
        vidcomic_shot_spawn((char *)moby, (char *)velocity, (char *)&joint_matrix[12], color, color, 1.0f);
    }
}
/* localdecomp:end func_L30_0034AA20 */

/* localdecomp:start func_L30_0034ABF8 */
extern u8 *damage_queue_get(u8 *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 vidcomic_leaping_boss_hit_flag;

/* Handles hits on the boss unless it is invulnerable: takes off health and switches to the
   flinch state (7), or the death state (8) when none is left. Hits from class 0x9DE are ignored. */
void vidcomic_leaping_boss_take_hits(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    u8 *attacker;
    s32 damage;

    vidcomic_leaping_boss_hit_flag = 0.0f;
    hit = damage_queue_get(moby, 0x10000, 0);
    moby[0xA8] = 0xFF;
    if (*(s32 *)(pvars + 0x24) != 0) {
        return;
    }
    if (hit == 0) {
        return;
    }
    attacker = *(u8 **)(hit + 0x20);
    if (attacker != 0) {
        if (*(s16 *)(attacker + 0xAA) == 0x9DE) {
            return;
        }
    }
    damage = *(f32 *)(hit + 0x2C);
    moby[0xA8] = 0xFF;
    *(s32 *)(pvars + 0x20) -= damage;
    vidcomic_leaping_boss_hit_flag = 1.0f;
    if (*(s32 *)(pvars + 0x20) > 0) {
        moby_set_state(moby, 7, -1);
    } else {
        moby_set_state(moby, 8, -1);
    }
}
/* localdecomp:end func_L30_0034ABF8 */

/* localdecomp:start func_L30_0034ACC8 */
__asm__(".extern D_L30_001DF728, 16");
extern u8 *moby_list_first;
__asm__(".extern D_L30_001DEAB0, 4");
extern s32 vidcomic_hero_view_clamp_enabled;

/* Sets the value at +0xEC of the camera controller (class 0x1B55) to 1 or 0, probably a camera
   zone's weight, and turns the clamp that keeps the hero in view off when flag is set, on
   otherwise. */
void vidcomic_leaping_boss_set_camera(s32 unused, s32 flag) {
    u8 *other = moby_list_first;
    u8 *camera_pvars = 0;

    if (other != 0) {
        do {
            if (*(s16 *)(other + 0xAA) == 0x1B55) {
                camera_pvars = *(u8 **)(other + 0x68);
            }
            other = *(u8 **)(other + 0x28);
        } while (other != 0);
    }
    if (camera_pvars != 0) {
        if (flag != 0) {
            *(f32 *)(camera_pvars + 0xEC) = 1.0f;
        } else {
            *(s32 *)(camera_pvars + 0xEC) = 0;
        }
    }
    vidcomic_hero_view_clamp_enabled = flag ^ 1;
}
/* localdecomp:end func_L30_0034ACC8 */

/* localdecomp:start func_L30_0034AD28 */
extern void enemy_select_aim_target(u8 *, s32, s32, s32, f32, f32);
extern s32 vidcomic_shooter_take_hits(u8 *);
extern void mat3_from_euler_vu0(void *, void *);
extern s32 moby_state_entered(u8 *);
extern s32 timer_tick(void *);
extern s32 anim_frame_reached(void *, f32);
extern void moby_sounds_stop(void *, s32);
extern void vidcomic_shooter_face_side(u8 *);
extern void vidcomic_shooter_fire(u8 *);
extern void vidcomic_shooter_init(u8 *);
extern f32 rand_range(f32, f32);
__asm__(".extern D_001DD434, 4");
extern f32 vidcomic_shooter_side_scale;
__asm__(".extern D_L30_001DD40C, 4");
extern f32 vidcomic_shooter_anim_speed;
__asm__(".extern D_L30_001DD410, 4");
extern s32 vidcomic_shooter_anim_blend;
__asm__(".extern D_L30_001DD414, 4");
extern f32 vidcomic_shooter_facing_tolerance;
__asm__(".extern D_L30_001DD41C, 4");
extern f32 D_L30_001DD41C;
__asm__(".extern D_L30_001DD420, 4");
extern f32 D_L30_001DD420;
__asm__(".extern D_L30_001DD428, 4");
extern s32 vidcomic_shooter_stance_windup_frames;
__asm__(".extern D_L30_001DD42C, 4");
extern f32 vidcomic_shooter_stance_fire_frame;
__asm__(".extern D_L30_001DD430, 4");
extern s32 vidcomic_shooter_idle_frames;
__asm__(".extern D_L30_001DD438, 4");
extern s32 vidcomic_shooter_windup_frames;
__asm__(".extern D_L30_001DD43C, 4");
extern f32 vidcomic_shooter_fire_frame;

typedef struct {
    u8 pad0[0x30];
    f32 center_x;
    u8 pad34[0x44 - 0x34];
    s16 h44;
    u8 pad46[0x190 - 0x46];
    s32 timer;
    s32 stance;
    f32 stance_chance;
} VidcomicShooter;

/* Update of a vid-comic shooting enemy: it turns to the side the arena lies on, sometimes
   switches between its two stances, winds up, fires on a set animation frame and recovers. State
   0x42 hides it. */
void vidcomic_shooter_update(u8 *moby) {
    VidcomicShooter *pvars = *(VidcomicShooter **)(moby + 0x68);
    s32 timer_done;
    s32 has_target;
    s32 facing;
    s32 old_stance;
    s32 new_stance;

    enemy_select_aim_target(moby, -1, 0, 0, D_L30_001DD41C, D_L30_001DD420);
    if (vidcomic_shooter_take_hits(moby)) {
        moby_set_state(moby, 0x42, -1);
    }
    *(f32 *)(moby + 0x48) = vidcomic_shooter_anim_speed;
    mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
    vec_set_length(moby + 0xD0, moby + 0xD0, vidcomic_shooter_side_scale);
    switch (moby[0x20]) {
    case 0:
        vidcomic_shooter_init(moby);
        break;
    case 1:
        if (moby_state_entered(moby)) {
            pvars->timer = vidcomic_shooter_idle_frames;
            if (pvars->stance) {
                if (moby[0x43] != 2) {
                    moby_anim_blend(moby, 2, 0, (vidcomic_shooter_anim_blend * 5 + 2) / 6);
                }
            } else if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, (vidcomic_shooter_anim_blend * 5 + 2) / 6);
            }
        }
        vidcomic_shooter_face_side(moby);
        timer_done = timer_tick(&pvars->timer) != 0;
        has_target = pvars->h44 == 1;
        if (*(f32 *)(moby + 0x10) < pvars->center_x) {
            facing = vidcomic_shooter_facing_tolerance > fabs_asm(*(f32 *)(moby + 0xF8));
        } else {
            facing = vidcomic_shooter_facing_tolerance > fabs_asm(3.1415927f - *(f32 *)(moby + 0xF8));
        }
        if (timer_done && has_target && facing) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            old_stance = pvars->stance;
            new_stance = pvars->stance_chance < rand_range(0.0f, 1.0f);
            pvars->stance = new_stance;
            if (new_stance != old_stance) {
                if (new_stance) {
                    if (moby[0x43] != 1) {
                        moby_anim_blend(moby, 1, 0, (vidcomic_shooter_anim_blend * 5 + 2) / 6);
                    }
                } else if (moby[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, (vidcomic_shooter_anim_blend * 5 + 2) / 6);
                }
            } else {
                moby_set_state(moby, 3, -1);
            }
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby)) {
            if (pvars->stance) {
                if (moby[0x43] != 8) {
                    moby_anim_blend(moby, 8, 0, (vidcomic_shooter_anim_blend * 5 + 2) / 6);
                }
            } else if (moby[0x43] != 4) {
                moby_anim_blend(moby, 4, 0, (vidcomic_shooter_anim_blend * 5 + 2) / 6);
            }
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby)) {
            if (pvars->stance) {
                if (moby[0x43] != 9) {
                    moby_anim_blend(moby, 9, 0, (vidcomic_shooter_anim_blend * 5 + 2) / 6);
                }
                pvars->timer = vidcomic_shooter_stance_windup_frames;
            } else {
                if (moby[0x43] != 5) {
                    moby_anim_blend(moby, 5, 0, (vidcomic_shooter_anim_blend * 5 + 2) / 6);
                }
                pvars->timer = vidcomic_shooter_windup_frames;
            }
        }
        if (timer_tick(&pvars->timer)) {
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            if (pvars->stance) {
                if (moby[0x43] != 0xA) {
                    moby_anim_blend(moby, 0xA, 0, (vidcomic_shooter_anim_blend * 5 + 2) / 6);
                }
            } else if (moby[0x43] != 6) {
                moby_anim_blend(moby, 6, 0, (vidcomic_shooter_anim_blend * 5 + 2) / 6);
            }
        }
        if (anim_frame_reached(moby, pvars->stance ? vidcomic_shooter_stance_fire_frame : vidcomic_shooter_fire_frame)) {
            vidcomic_shooter_fire(moby);
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            if (pvars->stance) {
                if (moby[0x43] != 0xB) {
                    moby_anim_blend(moby, 0xB, 0, (vidcomic_shooter_anim_blend * 5 + 2) / 6);
                }
            } else if (moby[0x43] != 7) {
                moby_anim_blend(moby, 7, 0, (vidcomic_shooter_anim_blend * 5 + 2) / 6);
            }
        }
        if (moby[0x60] & 2) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 0x42:
        if (moby_state_entered(moby)) {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
        }
        break;
    }
}
/* localdecomp:end func_L30_0034AD28 */

/* localdecomp:start func_L30_0034B2F0 */
extern void moby_colour_pulse_update(void *, void *);
extern void moby_hit_flash_start_front(void *, void *);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);

/* Handles hits on the shooting enemy. When its health (pvars +0x50) runs out it spawns an
   explosion, plays a sound and returns 1; otherwise it flashes on a hit and returns 0. */
s32 vidcomic_shooter_take_hits(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    f32 damage;
    vu0_v4 position;

    hit = damage_queue_get(moby, 0x10000, 0);
    moby_colour_pulse_update(moby, pvars + 0x180);
    if (hit == 0) {
        return 0;
    }
    damage = *(f32 *)(hit + 0x2C);
    if (0.0f < damage && moby[0x20] != 0x42) {
        *(f32 *)(pvars + 0x50) -= damage;
        moby[0xA8] = 0xFF;
        if (*(f32 *)(pvars + 0x50) <= 0.0f) {
            position = *(vu0_v4 *)(moby + 0x10);
            position.z += *(f32 *)(pvars + 0x60);
            explosion_spawn(&position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_play_sound(1, 0, moby);
            return 1;
        }
        pvars[0x187] = 0xFF;
        moby_hit_flash_start_front(moby, pvars + 0x180);
    }
    return 0;
}
/* localdecomp:end func_L30_0034B2F0 */

/* localdecomp:start func_L30_0034B4A0 */
extern s32 walker_turn_towards(u8 *, f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
__asm__(".extern D_001DD434, 4");
extern f32 vidcomic_shooter_side_scale;

/* Turns the shooter towards the side its center point is on, and scales its matrix's second axis
   by how far round it has turned. */
void vidcomic_shooter_face_side(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 yaw, sine;
    u8 *side_axis;

    if (*(f32 *)(pvars + 0x30) < *(f32 *)(moby + 0x10)) {
        walker_turn_towards(moby, 3.1415927f);
    } else {
        walker_turn_towards(moby, 0.0f);
    }
    side_axis = moby + 0xD0;
    yaw = *(f32 *)(moby + 0xF8);
    sine = fast_sin(yaw);
    vec_set_length(side_axis, side_axis, vidcomic_shooter_side_scale + (1.0f - vidcomic_shooter_side_scale) * fabs_asm(sine));
}
/* localdecomp:end func_L30_0034B4A0 */

/* localdecomp:start func_L30_0034B538 */
extern void moby_point_position(void *, s32, void *);
extern void *vidcomic_enemy_shot_spawn(u8 *, void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern s32 func_0011A264(void *, s32, s32);
__asm__(".extern D_L30_001DD418, 4");
extern f32 vidcomic_shooter_shot_radius;
__asm__(".extern D_L30_001DD424, 4");
extern f32 vidcomic_shooter_stance_muzzle_raise;

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0034B538;

/* Fires the shooter's projectile from joint 0 to the left or right, higher in its second stance.
   If something solid lies just behind the muzzle, the shot starts there with its byte at +0xBC
   set. */
void vidcomic_shooter_fire(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V_0034B538 back;
    V_0034B538 muzzle;
    V_0034B538 direction;
    u8 *shot;

    moby_point_position(moby, 0, &muzzle);
    muzzle.y = *(f32 *)(moby + 0x14);
    if (*(s32 *)(pvars + 0x194)) {
        muzzle.z += vidcomic_shooter_stance_muzzle_raise;
    }
    func_0011A264(&direction, 0, 0x10);
    if (1.5707964f < *(f32 *)(moby + 0xF8)) {
        direction.x = -1.0f;
    } else {
        direction.x = 1.0f;
    }
    shot = vidcomic_enemy_shot_spawn(moby, &muzzle, &direction);
    back = muzzle;
    if (1.5707964f < *(f32 *)(moby + 0xF8)) {
        back.x += vidcomic_shooter_shot_radius * 2.1f;
    } else {
        back.x -= vidcomic_shooter_shot_radius * 2.1f;
    }
    if (coll_sphere_push(&back, 0x10, moby, vidcomic_shooter_shot_radius)) {
        shot[0xBC] = 1;
        *(f32 *)(shot + 0x10) = back.x;
    }
}
/* localdecomp:end func_L30_0034B538 */

/* localdecomp:start func_L30_0034B688 */
extern void moby_set_state(void *, s32, s32);
__asm__(".extern D_L30_001DD440, 4");
__asm__(".extern D_L30_001DD444, 4");
__asm__(".extern D_L30_001DD448, 4");
extern f32 D_L30_001DD440;
extern f32 D_L30_001DD444;
extern f32 D_L30_001DD448;

typedef struct { u8 pad0[0x60]; f32 center_height; u8 pad64[0xA4 - 0x64]; f32 fA4; f32 fA8; f32 fAC; } S_0034B688;

/* Initializes the shooter: its height offset for the explosion, its turning rates from
   per-degree settings, and enters state 1. */
void vidcomic_shooter_init(u8 *moby) {
    S_0034B688 *pvars = *(S_0034B688 **)(moby + 0x68);

    pvars->center_height = 0.75f;
    pvars->fA4 = D_L30_001DD440 * 0.017453292f * (0.024f * (1.0f / 60.0f));
    pvars->fA8 = D_L30_001DD444 * 0.017453292f * (0.024f * (1.0f / 60.0f));
    pvars->fAC = D_L30_001DD448 * 0.017453292f * (1.2f * (1.0f / 60.0f));
    *(u16 *)(moby + 0x34) |= 0x100;
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L30_0034B688 */

/* localdecomp:start func_L30_0034B720 */
extern void vidcomic_turret_take_hits(u8 *);
extern s32 moby_state_entered(u8 *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void vidcomic_turret_track_hero(u8 *);
extern s32 vidcomic_turret_aim_joint(u8 *);
extern void vidcomic_turret_fire(u8 *);
__asm__(".extern D_L30_001DD458, 4");
extern f32 vidcomic_turret_default_turn_step;
__asm__(".extern D_L30_001DD450, 4");
extern f32 vidcomic_turret_recover_delay;
extern s32 frame_counter;
__asm__(".extern D_L30_001DF2C0, 16");

/* Update of one of the boss's turrets: state 1 or 3 fires at a fixed angle, state 2 tracks the
   hero, and state 4 is knocked out, after which it recovers with full health and returns to its
   set state. */
void vidcomic_turret_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 anim = 2;

    vidcomic_turret_take_hits(moby);
    switch (moby[0x20]) {
    case 0:
        *(s32 *)(pvars + 0x228) = 0;
        *(f32 *)(pvars + 0x210) = *(f32 *)(pvars + 0x220);
        *(s32 *)(pvars + 0x218) = (*(s32 *)(pvars + 0x218) * 5 + 2) / 6;
        *(s32 *)(pvars + 0x21C) = (*(s32 *)(pvars + 0x21C) * 5 + 2) / 6;
        if (*(f32 *)(pvars + 0x224) <= 0.0f) {
            *(f32 *)(pvars + 0x224) = vidcomic_turret_default_turn_step;
        }
        if ((u32)(*(s32 *)(pvars + 0x214) - 1) < 0x41) {
            moby_set_state(moby, *(s32 *)(pvars + 0x214), -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) && moby[0x43] != anim) {
            moby_anim_blend(moby, anim, 0, 0);
        }
        vidcomic_turret_track_hero(moby);
        if (vidcomic_turret_aim_joint(moby)) {
            vidcomic_turret_fire(moby);
        }
        break;
    case 1:
    case 3:
        if (moby_state_entered(moby) && moby[0x43] != anim) {
            moby_anim_blend(moby, anim, 0, 0);
        }
        if (vidcomic_turret_aim_joint(moby)) {
            vidcomic_turret_fire(moby);
        }
        break;
    case 4:
        if (moby_state_entered(moby) && moby[0x43] != 4) {
            moby_anim_blend(moby, 4, 0, 0);
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] == 4) {
                moby_anim_blend(moby, 0, 0, 0);
            } else if (moby[0x43] == 0) {
                if ((f32)*(s32 *)(pvars + 0x228) + vidcomic_turret_recover_delay < (f32)frame_counter) {
                    moby_anim_blend(moby, 1, 0, 0);
                }
            } else if (moby[0x43] == 1) {
                *(f32 *)(pvars + 0x50) = (f32)*(s16 *)(pvars + 0x54);
                moby_set_state(moby, *(s32 *)(pvars + 0x214), -1);
            }
        }
        break;
    case 0xFF:
        break;
    }
}
/* localdecomp:end func_L30_0034B720 */

/* localdecomp:start func_L30_0034B980 */
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void joint_layer_drive(f32, f32, void *, void *, s32);
__asm__(".extern D_L30_001DD460, 4");
extern f32 vidcomic_turret_min_aim_sine;
__asm__(".extern D_L30_001DD45C, 4");
extern f32 D_L30_001DD45C;

/* Turns the turret's joint towards its aim angle, falling back to straight left or right when
   the angle is too low. Returns 0 in that case and 1 otherwise. */
s32 vidcomic_turret_aim_joint(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 angle;
    s32 in_arc = 1;
    f32 cosine;

    angle = *(f32 *)(pvars + 0x210) + *(f32 *)(moby + 0xF4);
    if (fast_sin(angle) < vidcomic_turret_min_aim_sine) {
        cosine = fast_cos(angle);
        angle = (cosine < 0.0f) ? 3.1415927f : 0.0f;
        in_arc = 0;
    }
    if (fast_cos(angle) < 0.0f) {
        *(f32 *)(pvars + 0x1F8) = -D_L30_001DD45C;
        *(f32 *)(pvars + 0x1F0) = angle - 3.1415927f;
    } else {
        *(f32 *)(pvars + 0x1F8) = D_L30_001DD45C;
        *(f32 *)(pvars + 0x1F0) = -angle;
    }
    joint_layer_drive(0.0432000011f, 0.432000041f, moby, pvars + 0x190, 1);
    return in_arc;
}
/* localdecomp:end func_L30_0034B980 */

/* localdecomp:start func_L30_0034BA88 */
extern f32 vec_distance(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void moby_joint_matrix(void *, s32, void *);
extern char *vidcomic_shot_spawn(char *object, char *a1, char *a2, s32 a3, s32 a4, float f12);
extern u8 hero_position[];
extern s32 frame_counter;
__asm__(".extern D_L30_001DF2C0, 16");
__asm__(".extern D_L30_001DD44C_0034BA88, 4");
extern s32 D_L30_001DD44C_0034BA88;
__asm__(".extern D_L30_001DD454_0034BA88, 4");
extern f32 D_L30_001DD454_0034BA88;
__asm__(".extern D_L30_001DD464, 4");
extern f32 vidcomic_turret_shot_speed;
__asm__(".extern D_L30_001DD468_0034BA88, 4");
extern s32 D_L30_001DD468_0034BA88;
__asm__(".extern D_L30_001DD46C_0034BA88, 4");
extern s32 D_L30_001DD46C_0034BA88;
__asm__(".extern D_L30_001DD470_0034BA88, 4");
extern s32 D_L30_001DD470_0034BA88;
__asm__(".extern D_L30_001DD474_0034BA88, 4");
extern s32 D_L30_001DD474_0034BA88;

typedef struct {
    u8 pad0[0x64]; u8 damage; u8 pad65[0x210 - 0x65];
    f32 aim_angle; u8 pad214[0x218 - 0x214]; s32 period; s32 phase; u8 pad220[0x228 - 0x220]; s32 last_shot;
} P_0034BA88;

/* While the hero is within range, fires one shot along the aim angle at the start of each of the
   turret's firing periods. */
void vidcomic_turret_fire(u8 *moby) {
    P_0034BA88 *pvars = *(P_0034BA88 **)(moby + 0x68);
    u8 joint_matrix[0x30];
    f32 muzzle[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    s32 now, period_frame;

    if (D_L30_001DD454_0034BA88 < vec_distance(hero_position, moby + 0x10)) {
        return;
    }
    now = frame_counter;
    period_frame = (now + pvars->phase) % pvars->period;
    if (period_frame < D_L30_001DD44C_0034BA88) {
        period_frame = now - period_frame;
        if (pvars->last_shot < period_frame) {
            pvars->last_shot = period_frame;
            moby_joint_matrix(moby, 2, joint_matrix);
            qzero(velocity);
            velocity[0] = fast_cos(pvars->aim_angle) * vidcomic_turret_shot_speed;
            velocity[2] = fast_sin(pvars->aim_angle) * vidcomic_turret_shot_speed;
            if (moby[0x20] == 1) {
                vidcomic_shot_spawn((char *)moby, (char *)velocity, (char *)muzzle, D_L30_001DD468_0034BA88, D_L30_001DD46C_0034BA88, pvars->damage);
            }
            if (moby[0x20] == 2) {
                vidcomic_shot_spawn((char *)moby, (char *)velocity, (char *)muzzle, D_L30_001DD470_0034BA88, D_L30_001DD474_0034BA88, pvars->damage);
            }
        }
    }
}
/* localdecomp:end func_L30_0034BA88 */

/* localdecomp:start func_L30_0034BBC0 */
extern u8 *damage_queue_get(u8 *, s32, s32);
extern void moby_colour_pulse_update(void *, void *);
extern void moby_hit_flash_start_front(void *, void *);
extern void moby_set_state(void *, s32, s32);

/* Handles hits on a turret: flashes it, takes off health (pvars +0x50) and knocks it out (state
   4) when none is left. A knocked-out turret ignores damage. */
void vidcomic_turret_take_hits(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit = damage_queue_get(moby, 0x10000, 0);
    f32 damage;

    moby_colour_pulse_update(moby, pvars + 0x180);
    if (hit == 0) {
        return;
    }
    moby[0xA8] = 0xFF;
    damage = *(f32 *)(hit + 0x2C);
    if (0.0f < damage) {
        if (moby[0x20] == 4) {
            return;
        }
        *(f32 *)(pvars + 0x50) = *(f32 *)(pvars + 0x50) - damage;
        if (*(f32 *)(pvars + 0x50) <= 0.0f) {
            moby_set_state(moby, 4, -1);
        } else {
            pvars[0x187] = 0xFF;
            moby_hit_flash_start_front(moby, pvars + 0x180);
        }
    }
}
/* localdecomp:end func_L30_0034BBC0 */

/* localdecomp:start func_L30_0034BC90 */
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Sets up a turret: restores its health and gives it an aim angle, a state to be in and a firing
   period, switching to the state at once if it is already initialized. */
void vidcomic_turret_setup(void *turret, f32 angle, s32 state, s32 period) {
    VidcomicTurretMoby *moby = (VidcomicTurretMoby *)turret;
    VidcomicTurret *pvars = (VidcomicTurret *)moby->pvars;
    pvars->health = (f32)pvars->max_health;
    pvars->start_angle = pvars->aim_angle = angle;
    pvars->state = state;
    pvars->period = period;
    if (moby->anim != 2) moby_anim_blend(turret, 2, 0, 0);
    if ((u32)(pvars->state - 1) < 0x42 && moby->state) moby_set_state(turret, pvars->state, -1);
}
/* localdecomp:end func_L30_0034BC90 */

/* localdecomp:start func_L30_0034BD28 */
extern u8 hero_position[];
extern f32 fast_atan2(f32, f32);

/* Turns the turret's aim angle in the x-z plane towards the hero by at most its turn step (pvars
   +0x224), going the shorter way round. */
void vidcomic_turret_track_hero(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 offset;
    f32 angle;
    f32 target_angle;
    f32 ccw;
    f32 cw;
    f32 r;

    vec_sub_ab(&offset, hero_position, moby + 0x10);
    angle = *(f32 *)(pvars + 0x210);
    target_angle = fast_atan2(offset.x, offset.z);
    *(f32 *)(pvars + 0x210) = target_angle;
    if (angle < target_angle) {
        cw = angle - target_angle + 6.2831855f;
        ccw = target_angle - angle;
    } else {
        ccw = target_angle - angle + 6.2831855f;
        cw = angle - target_angle;
    }
    if (ccw <= cw) {
        if (*(f32 *)(pvars + 0x224) < ccw) {
            ccw = *(f32 *)(pvars + 0x224);
        }
        r = ccw + angle;
        *(f32 *)(pvars + 0x210) = r;
        if (3.1415927f < r) {
            *(f32 *)(pvars + 0x210) = r - 6.2831855f;
        }
    } else {
        if (*(f32 *)(pvars + 0x224) < cw) {
            cw = *(f32 *)(pvars + 0x224);
        }
        r = angle - cw;
        *(f32 *)(pvars + 0x210) = r;
        if (r < -3.1415927f) {
            *(f32 *)(pvars + 0x210) = r + 6.2831855f;
        }
    }
}
/* localdecomp:end func_L30_0034BD28 */
