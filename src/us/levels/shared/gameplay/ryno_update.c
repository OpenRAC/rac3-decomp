#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00381720 (src/levels/shared/L01_0037EFC8.c), the RY3NO's
 * update at 60 Hz: its frame counts a fifth longer (33 -> 40, 19 -> 23, 12 -> 15, 17 -> 20,
 * 8 -> 10) and the muzzle light's ramp over 15 frames, 3 bright and 12 fading (1/3 and 1/12 for
 * PAL's 1/2 and 1/10 over 12, 2 and 10). The light's colours are declared in the order they are
 * used, c0, c2, c1: declared c0, c1, c2 as in PAL's C, c2 and c1 swap $f20 and $f21 (7 differences).
 * The other notes in the body are PAL's, measured there. */
/* localdecomp:start func_L01_003805B0 */
#include "vu0.h"
#include "structs/weapon.h"
typedef int Q_00381720 __attribute__((mode(TI)));
typedef struct {
    f32 rate;                  /* 0x00 */
    u8 pad_04[0x10 - 0x04];
    u8 *target;                /* 0x10 */
    u8 pad_14[0x1C - 0x14];
    s16 light;                 /* 0x1C */
    s16 glow;                  /* 0x1E */
    s32 w20;                   /* 0x20 */
    s32 sound;                 /* 0x24 */
    f32 spin;                  /* 0x28 */
} RynoVars;
typedef struct {
    f32 f0, f4, f8, fC;
    vu0_v4 pos;
} Slot_00381720;
typedef struct {
    u8 pad_0[0x80];
    vu0_v4 v80;                /* 0x80 */
    u8 pad_90[0xE0 - 0x90];
    vu0_v4 vE0;                /* 0xE0 */
    u8 pad_F0[0x6F0 - 0xF0];
    vu0_v4 v6F0;               /* 0x6F0 */
    u8 pad_700[0xBD8 - 0x700];
    u8 *wBD8;                  /* 0xBD8 */
    u8 pad_BDC[0x1210 - 0xBDC];
    u32 buttons;               /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 w1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *w1430;                 /* 0x1430 */
    u8 pad_1434[0x16B0 - 0x1434];
    s32 mode;                  /* 0x16B0 */
    u8 pad_16B4[0x25C0 - 0x16B4];
    u8 *moby;                  /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 b25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 b25ED;                  /* 0x25ED */
    u8 pad_25EE[0x2874 - 0x25EE];
    s16 h2874;                 /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 wait;                  /* 0x28BC */
} Hero_00381720;
extern Hero_00381720 D_001A4BE0_003805B0;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern vu0_v4 camera_forward_us;
extern vu0_v4 D_L01_001E2A40_003805B0;
extern u8 *D_L01_001EEB00_003805B0[];
extern u8 D_L01_002B3B90_003805B0[];
/* Small data as retail addresses them (docs/build/globals.md), as PAL's file declares them. */
extern vu0_v4 D_L01_001D66B0_003805B0 __attribute__((section(".sdata")));
extern Slot_00381720 D_L01_001F1BC0_003805B0[];
extern u8 D_L01_001DDD20_003805B0[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDD20_003805B0, 8");
extern s32 level_custom_gravity_us;
extern s32 game_mode_current_us;
extern s32 D_L01_001E1F10_003805B0;
extern s32 D_L01_001E1F14_003805B0;
extern struct { u8 pad[0x18]; u8 *moby; } D_L01_001EAA80_003805B0;
/* The pad block behind $gp slot `hero_pad_us` (the file's D_001D52FC_sda names only the 0x1A0 mask):
   one alias for all three reads, as src/levels/03_starship_phoenix/L03_00397698.c does. */
extern struct { u8 pad[0x1A0]; u32 mask; u32 w1A4; } *D_001D52FC_sda_00381720;

static __inline__ struct WeaponRow *row_00381720(void)
{
    return weapon_table_l01_us + item_weapon_rows_us[0x97];
}

void ryno_update_us(u8 *m) {
    extern s32 timer_tick_seconds(void *);
    extern void hero_change_state_us(s32, s32);
    extern s32 fe_func_0038CAD0(void *);
    extern void fe_func_0038CB00(void *);
    extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern void fe_func_0038CBA0(void *, s32);
    extern void ReleaseDeadOrExpiredSlots(void *);
    /* The prototype of the sibling callers L01_0031E788.c, L01_0032C6B8.c, L01_002F7800.c, L01_003BE598.c:
       the 4th and 5th float arguments after the four int ones, so expand_call loads $f15 after $t1, where
       sched2 keeps retail's mov.s $f15, $f13. */
    extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
    extern f32 fe_func_0038CF00(void *, void *);
    extern void target_mark_draw(void *, void *, s32);
    extern f32 fe_func_0038DAB8(f32, f32);
    extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 ammo_get(s32);
    extern void hero_fire_anim_us(s32);
    extern s32 fe_func_003D4D00(void *centre, f32 radius, s32 kinds, void *skip, s32 extra);
    extern f32 *fe_func_00382348(void *);
    extern s32 fe_func_003C4B50(void *);
    extern void ryno_muzzle_smoke_us(void *);
    extern void fe_func_003C3A10(void *, s32, s32, s32);
    extern s32 rumble_start(void *, s32);
    extern void fe_func_0038D000(void *, void *, void *);
    extern void gravity_up(void *, void *);
    extern s32 fe_func_003A52A0(s32, s32, void *);
    extern s32 class_sound_play(s32, s32, void *, s32);
    extern u8 *target_next_unclaimed(void *, void *, s32, s32 *, s32);
    extern void target_claim(void *, void *, s32);
    extern u8 *func_L01_00382E18_003805B0(void *, void *, void *, void *, f32, f32, f32, f32);
    extern u8 *ryno_missile_v2_spawn(void *, void *, f32, f32, f32, f32, void *, void *, void *, s32);
    extern s32 ammo_use(s32, s32);
    extern void rumble_stop(s32, s32);
    extern void hero_fire_stop(void);
    extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
    extern void light_remove(s32);
    extern void draw_callback_add(void *, void *);
    extern void ryno_warp(u8 *a0);
    vu0_v4 aim;
    vu0_v4 from;
    vu0_v4 at;
    u8 *list[32];
    s32 count;
    s32 best;
    s32 found;
    s32 shots;
    RynoVars *v;
    u8 *tgt;
    u8 *o;
    u8 *r;
    f32 *rec;
    f32 *stats;
    Slot_00381720 *slot;
    s32 ok;
    s32 max;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 first;
    u32 t;
    f32 range;
    f32 d;
    f32 hp;
    f32 c0, c2, c1;

    v = *(RynoVars **)(m + 0x68);
    if (m[0x20] == 0) {
        v->glow = 0;
        v->light = -1;
        v->target = 0;
        v->w20 = 0;
        m[0x20] = 1;
        v->sound = -1;
    }
    timer_tick_seconds(v);
    if (D_001A4BE0_003805B0.state == 1) {
        hero_change_state_us(0x1D, 1);
    }
    ok = 1;
    if (D_001A4BE0_003805B0.state == 0x1D) {
        if (fe_func_0038CAD0(&D_001A4BE0_003805B0.wait) == 0) {
            ok = 0;
        }
    } else {
        D_001A4BE0_003805B0.wait = 0x28;
    }
    if (D_001A4BE0_003805B0.w1430 != 0) {
        D_001A4BE0_003805B0.wBD8 = D_001A4BE0_003805B0.w1430;
    }
    t = row_00381720()->level;
    if (t == 3) {
        *(s16 *)(m + 0x7C) = 7;
    }
    if (t == 2) {
        *(s16 *)(m + 0x7C) = 6;
    } else if (t == 1) {
        *(s16 *)(m + 0x7C) = 4;
    }
    if (m[0x42] == m[0x43] && (m[0x60] & 2)) {
        moby_anim_blend_flags(m, 1, 0, 2, 0);
    }
    v->w20 = 0;
    if (D_001A4BE0_003805B0.h2874 != 0) {
        fe_func_0038CE20(&aim, m + 0xD0, -1.0f);
    } else if (D_001A4BE0_003805B0.mode == 1) {
        *(Q_00381720 *)&aim = *(Q_00381720 *)&camera_forward_us;
    } else {
        *(Q_00381720 *)&aim = *(Q_00381720 *)&D_001A4BE0_003805B0.v6F0;
    }
    fe_func_0038CE20(&from, D_001A4BE0_003805B0.moby + 0xE0, 0.75f);
    vec_add_ba(&from, &D_001A4BE0_003805B0.v80, &from);
    count = 0;
    fe_func_0038CBA0(list, 0x80);
    ReleaseDeadOrExpiredSlots(m);
    best = -1;
    range = 48.0f;
    t = row_00381720()->level;
    if (t >= 4) {
        range = 60.0f;
    }
    if (level_custom_gravity_us != 0) {
        range = 20.0f;
    }
    max = 8;
    if (t != 0) {
        max = 0x10;
    }
    if (t >= 4) {
        gun_aim_target(m + 0x10, &aim, 4.712389f, 1.3962634f, range, &count, (s32)list, max, 0, 1.3962634f, 1.2217305f, 1, &best, 1, -1, 0);
        if (max < count) {
            count = max;
        }
    } else {
        gun_aim_target(m + 0x10, &aim, 0.43633232f, 0.43633232f, range, &count, (s32)list, max, 0, 0.78539819f, 0.78539819f, 1, &best, 1, -1, 0);
        if (max < count) {
            count = max;
        }
        i = 0;
        if (count > 0) {
            /* The mark loop as the rac2 twin writes it (UpdateLockOnWeapon, func_L00_003C8A90 in rac2's
               src/levels/shared/L00_003C6298-charge-g8.c). With no copied entry test, combine has
               nothing to merge `i = 0` into, so its REG_EQUAL note reaches local-alloc, whose
               update_equiv_regs doubles i's live length (docs/contributing/LESSONS.md, "Doubled live
               lengths"); global then allocates the list pointer giv before i: $s1 and $s3 as retail. */
            do {
                if (D_001A4BE0_003805B0.w1430 == 0) {
                    d = fe_func_0038CF00(&D_L01_001E2A40_003805B0, list[i] + 0x10) / 150.0f;
                    target_mark_draw(&at, list[i], 0);
                    if (i == 0) {
                        v->spin = fe_func_0038DAB8(v->spin, 0.034906585f);
                    }
                    reticle_marker_add(0, m, 0xFF0FFF0F, &at, 0x26, -1, 4, fabs_asm(0.9f - d * 0.65f), -v->spin, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                }
                i++;
            } while (i < count);
        }
    }
    tgt = 0;
    if (game_mode_current_us == 0) {
        if (v->rate != 0.0f && ammo_get(-1) != 0) {
            goto tail;
        }
        if (D_001A4BE0_003805B0.b25ED != 0) {
            goto tail;
        }
        if (m[0x42] >= 2) {
            goto tail;
        }
        if ((D_001D52FC_sda_00381720->mask & D_001A4BE0_003805B0.buttons) == 0) {
            goto tail;
        }
        if (D_001A4BE0_003805B0.w1220 < 0x17) {
            goto tail;
        }
        if (ok == 0) {
            goto tail;
        }
        if (D_001A4BE0_003805B0.w1430 != 0) {
            D_001A4BE0_003805B0.wBD8 = D_001A4BE0_003805B0.w1430;
        }
        if (ammo_get(-1) != 0) {
            vu0_v4 pos, dir, muzzle, off, side;

            hero_fire_anim_us(-1);
            fe_func_0038CE20(&pos, m + 0xD0, -1.0f);
            vec_add_ab(&pos, &pos, m + 0x10);
            fe_func_0038CE20(&dir, m + 0xC0, 0.275f);
            vec_add_ab(&pos, &pos, &dir);
            n = fe_func_003D4D00(&pos, 1.0f, 1, D_001A4BE0_003805B0.moby, 0);
            if (n != 0) {
                for (j = 0; j < n; j++) {
                    o = D_L01_001EEB00_003805B0[j];
                    rec = fe_func_00382348(o);
                    if (o[0x31] == 0 || *(s16 *)(o + 0x32) <= 0 || o == 0 || o[0x20] == 0xFE || o[0x20] == 0xFD || rec == 0) {
                        continue;
                    }
                    if (!(0.0f < rec[0]) && fe_func_003C4B50(o) == 0) {
                        continue;
                    }
                    if (*(u8 **)(o + 0x24) == 0 || (*(u8 **)(o + 0x24))[0x46] != 5) {
                        tgt = D_L01_001EAA80_003805B0.moby;
                        v->target = tgt;
                        break;
                    }
                }
            }
            v->glow = 15;
            ryno_muzzle_smoke_us(m);
            hp = 0.0f;
            fe_func_003C3A10(m, 2, 0, 0);
            v->sound = rumble_start(D_L01_002B3B90_003805B0, 0);
            shots = 8;
            fe_func_0038D000(&muzzle, D_L01_001DDD20_003805B0, m + 0xC0);
            vec_add_ba(&muzzle, m + 0x10, &muzzle);
            if (row_00381720()->level != 0) {
                shots = 0x10;
            }
            *(Q_00381720 *)&off = *(Q_00381720 *)&D_L01_001D66B0_003805B0;
            if (row_00381720()->level >= 4) {
                fe_func_0038CE20(&off, D_001A4BE0_003805B0.moby + 0xC0, 10.0f);
                gravity_up(&D_001A4BE0_003805B0.v80, &side);
                fe_func_0038CE20(&side, &side, 3.0f);
                vec_add_ba(&off, &D_001A4BE0_003805B0.vE0, &off);
                vec_add_ab(&off, &off, &side);
            }
            if (row_00381720()->level != 0) {
                fe_func_003A52A0(3, 0, m);
                if (row_00381720()->level >= 4) {
                    class_sound_play(1, 0, D_001A4BE0_003805B0.moby, 500);
                }
            } else {
                fe_func_003A52A0(1, 0, m);
            }
            for (k = 0; k < shots; k++) {
                first = row_00381720()->level >= 4 && k == 0;
                if (tgt == 0) {
                    found = 0;
                    tgt = target_next_unclaimed(m, list, count, &found, -1);
                    if (tgt != 0) {
                        if (found != 0) {
                            target_claim(m, tgt, 0x14);
                        }
                    } else {
                        tgt = list[0];
                    }
                }
                if (tgt != 0) {
                    stats = fe_func_00382348(tgt);
                    if (stats != 0) {
                        hp = stats[4];
                    }
                }
                if (row_00381720()->level >= 4) {
                    D_001A4BE0_003805B0.wBD8 = 0;
                    tgt = 0;
                }
                if (D_001A4BE0_003805B0.wBD8 != 0) {
                    if (row_00381720()->level != 0) {
                        r = ryno_missile_v2_spawn(m, &muzzle, hp, 2.0f, 5.0f, 0.6f, D_001A4BE0_003805B0.wBD8, &D_L01_001D66B0_003805B0, &off, first);
                    } else {
                        r = func_L01_00382E18_003805B0(m, &muzzle, D_001A4BE0_003805B0.wBD8, &D_L01_001D66B0_003805B0, hp, 2.0f, 5.0f, 0.6f);
                    }
                } else if (row_00381720()->level != 0) {
                    r = ryno_missile_v2_spawn(m, &muzzle, hp, 2.0f, 5.0f, 0.6f, tgt, &D_L01_001D66B0_003805B0, &off, first);
                } else {
                    r = func_L01_00382E18_003805B0(m, &muzzle, tgt, &D_L01_001D66B0_003805B0, hp, 2.0f, 5.0f, 0.6f);
                }
                if (r != 0) {
                    *(u8 **)(r + 0xB8) = m;
                }
                tgt = 0;
            }
            /* Identical arms: retail reads the weapon level here and never uses it, the dead load jump2's
               cross-jump leaves (docs/wiki/Matching-Patterns.md, "A dead test whose arms do the same
               thing": case 22 of func_003B4218 in src/boot_elf/text/3B4218.c, NTSC-U func_003AE8A8; rac2
               src/pal/levels/shared/L00_002B2230-own.c). Only the store is in the arms: the call and the
               flag follow unconditionally, as in the rac2 twin (weapon_spend_ammo(-1, 1); fire_held = 1),
               so sched2 schedules them in the join block, after the store as retail. */
            if (row_00381720()->level != 0) {
                D_L01_001E1F14_003805B0 = 10;
            } else {
                D_L01_001E1F14_003805B0 = 10;
            }
            ammo_use(-1, 1);
            D_L01_001E1F10_003805B0 = 1;
        } else if ((D_001D52FC_sda_00381720->w1A4 & D_001A4BE0_003805B0.buttons) != 0 || D_L01_001E1F10_003805B0 == 1) {
            fe_func_003A52A0(2, 0, m);
            D_L01_001E1F10_003805B0 = 0;
        }
        if (((D_001D52FC_sda_00381720->mask & D_001A4BE0_003805B0.buttons) == 0 || D_001A4BE0_003805B0.b25E9 == 0) && v->sound >= 0) {
            rumble_stop(v->sound, 0);
            v->sound = -1;
            hero_fire_stop();
        }
        if (row_00381720()->level == 0) {
            v->rate = 1.0f / row_00381720()->shots_per_second;
        } else {
            v->rate = 1.0f / row_00381720()->shots_per_second * 1.3f;
        }
    }
tail:
    if (m[0x42] == m[0x43] && (m[0x60] & 2)) {
        moby_anim_blend_flags(m, 1, 0, 2, 0);
    }
    if (m[0x42] != 2 && v->glow > 0) {
        vu0_v4 spot, flash, ofs;

        if (v->glow > 12) {
            f32 x = (f32)(15 - v->glow);
            c0 = x * 0.33333334f;
            c2 = x * 0.8f * 0.33333334f;
            c1 = x * 0.5f * 0.33333334f;
        } else {
            f32 x = (f32)v->glow;
            c2 = x * 0.8f * 0.083333336f;
            c0 = x * 0.083333336f;
            c1 = x * 0.5f * 0.083333336f;
        }
        /* The muzzle point in each arm, as the rac2 twin writes it (UpdateLockOnWeapon, rac2's
           src/levels/shared/L00_003C6298-charge-g8.c): jump2 cross-jumps the three tails after sched2,
           so retail calls fe_func_0038D000 once here; written once after the if/else it gives 111 diff. */
        if (D_001A4BE0_003805B0.h2874 != 0) {
            fe_func_0038CE20(&flash, m + 0xD0, -1.0f);
            fe_func_0038D000(&spot, D_L01_001DDD20_003805B0, m + 0xC0);
            vec_add_ba(&spot, m + 0x10, &spot);
        } else if (D_001A4BE0_003805B0.mode == 1) {
            *(Q_00381720 *)&flash = *(Q_00381720 *)&camera_forward_us;
            fe_func_0038D000(&spot, D_L01_001DDD20_003805B0, m + 0xC0);
            vec_add_ba(&spot, m + 0x10, &spot);
        } else {
            *(Q_00381720 *)&flash = *(Q_00381720 *)&D_001A4BE0_003805B0.v6F0;
            fe_func_0038D000(&spot, D_L01_001DDD20_003805B0, m + 0xC0);
            vec_add_ba(&spot, m + 0x10, &spot);
        }
        vec_add_ab(&spot, &spot, &flash);
        fe_func_0038CE20(&ofs, D_001A4BE0_003805B0.moby + 0xE0, 0.3f);
        vec_add_ab(&spot, &spot, &ofs);
        if (v->light == -1) {
            v->light = light_add_floats(&spot, 8.0f, 0.0f, c0, c2, c1);
        } else {
            slot = &D_L01_001F1BC0_003805B0[v->light];
            *(Q_00381720 *)&slot->pos = *(Q_00381720 *)&spot;
            slot->pos.w = 8.0f;
            slot->f0 = c0;
            slot->f4 = c2;
            slot->f8 = c1;
        }
        fe_func_0038CB00(&v->glow);
    } else if (v->light != -1) {
        light_remove(v->light);
        v->light = -1;
        v->glow = 0;
    }
    if (fe_func_0038CAD0(&D_L01_001E1F14_003805B0) == 0) {
        draw_callback_add(ryno_warp, m);
    }
}
/* localdecomp:end func_L01_003805B0 */
