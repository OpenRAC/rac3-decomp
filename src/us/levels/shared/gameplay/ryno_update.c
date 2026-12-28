#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `ryno_update` in src/levels/shared/gameplay/qwack_update.c, the RY3NO's update
 * at 60 Hz: its frame counts a fifth longer (33 -> 40, 19 -> 23, 12 -> 15, 17 -> 20, 8 -> 10) and
 * the muzzle light's ramp over 15 frames, 3 bright and 12 fading (1/3 and 1/12 for PAL's 1/2 and
 * 1/10 over 12, 2 and 10).
 */
/* localdecomp:start func_L01_003805B0 */
#include "vu0.h"
#include "structs/weapon.h"
extern RynoUpdateHero D_001A4BE0_003805B0;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern vu0_v4 camera_forward_us;
extern vu0_v4 D_L01_001E2A40_003805B0;
extern u8 *D_L01_001EEB00_003805B0[];
extern u8 D_L01_002B3B90_003805B0[];
/* Small data as retail addresses them (docs/build/globals.md), as PAL's file declares them. */
extern vu0_v4 D_L01_001D66B0_003805B0 __attribute__((section(".sdata")));
extern struct LightSlots D_L01_001F1BC0_003805B0[];
extern u8 D_L01_001DDD20_003805B0[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDD20_003805B0, 8");
extern s32 level_custom_gravity_us;
extern s32 game_mode_current_us;
extern s32 D_L01_001E1F10_003805B0;
extern s32 D_L01_001E1F14_003805B0;
extern struct { u8 pad[0x18]; u8 *moby; } D_L01_001EAA80_003805B0;
/* The pad block behind $gp slot `hero_pad_us` (the file's D_001D52FC_sda names only the 0x1A0 mask):
   one alias for all three reads, as src/levels/03_starship_phoenix/gameplay/vidcomic/vidcomic_console_update.c does. */
extern struct { u8 pad[0x1A0]; u32 mask; u32 w1A4; } *D_001D52FC_sda_00381720;

/* Returns the current weapon table row of item 0x97, the RY3NO. */
static __inline__ struct WeaponRow *row_00381720(void)
{
    return weapon_table_l01_us + item_weapon_rows_us[0x97];
}

/* Update for the RY3NO: marks the targets in front of the hero, fires a volley of 8 or 16
   missiles (by weapon level) when the fire button allows it, and handles the muzzle flash light,
   rumble and firing sounds. */
void ryno_update_us(struct Moby *m) {
    extern s32 timer_tick_seconds(void *);
    extern void hero_change_state_us(s32, s32);
    extern s32 fe_func_0038CAD0(void *);
    extern void timer_tick_short_us(void *);
    extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern void zero_qwords_us(void *, s32);
    extern void ReleaseDeadOrExpiredSlots(void *);
    /* The prototype of the sibling callers L01_0031E788.c, L01_0032C6B8.c, L01_002F7800.c, L01_003BE598.c:
       the 4th and 5th float arguments after the four int ones, so expand_call loads $f15 after $t1, where
       sched2 keeps retail's mov.s $f15, $f13. */
    extern u8 *gun_aim_target(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
    extern f32 vec_distance_us(void *, void *);
    extern void target_mark_draw(void *, void *, s32);
    extern f32 angle_add_us(f32, f32);
    extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 ammo_get(s32);
    extern void hero_fire_anim_us(s32);
    extern s32 ball_damage_us(void *centre, f32 radius, s32 kinds, void *skip, s32 extra);
    extern f32 *moby_damage_record_us(void *);
    extern s32 moby_is_class_500_to_540_us(void *);
    extern void ryno_muzzle_smoke_us(void *);
    extern void moby_anim_blend_us(void *, s32, s32, s32);
    extern s32 rumble_start(void *, s32);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern void gravity_up(void *, void *);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern s32 class_sound_play(s32, s32, void *, s32);
    extern u8 *target_next_unclaimed(void *, void *, s32, s32 *, s32);
    extern void target_claim(void *, void *, s32);
    extern u8 *func_L01_00382E18_003805B0(void *, void *, void *, void *, f32, f32, f32, f32);
    extern u8 *ryno_missile_v2_spawn_us(void *, void *, f32, f32, f32, f32, void *, void *, void *, s32);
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
    struct RynoVars *v;
    u8 *tgt;
    struct Moby *o;
    struct Moby *r;
    struct DamageRecord *rec;
    struct DamageRecord *stats;
    struct LightSlots *slot;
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

    v = m->pvar;
    if (m->state == 0) {
        v->glow = 0;
        v->light = -1;
        v->target = 0;
        v->unk_20 = 0;
        m->state = 1;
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
    if (D_001A4BE0_003805B0.lockon_target != 0) {
        D_001A4BE0_003805B0.aimed_target = D_001A4BE0_003805B0.lockon_target;
    }
    t = row_00381720()->level;
    if (t == 3) {
        m->bangles = 7;
    }
    if (t == 2) {
        m->bangles = 6;
    } else if (t == 1) {
        m->bangles = 4;
    }
    if (m->prev_seq == m->cur_seq && (m->anim_flags & 2)) {
        moby_anim_blend_flags(m, 1, 0, 2, 0);
    }
    v->unk_20 = 0;
    if (D_001A4BE0_003805B0.gun_points_up != 0) {
        fe_func_0038CE20(&aim, &m->matrix[1], -1.0f);
    } else if (D_001A4BE0_003805B0.mode == 1) {
        aim = camera_forward_us;
    } else {
        aim = D_001A4BE0_003805B0.unk_6F0;
    }
    fe_func_0038CE20(&from, D_001A4BE0_003805B0.moby + 0xE0, 0.75f);
    vec_add_ba(&from, &D_001A4BE0_003805B0.position, &from);
    count = 0;
    zero_qwords_us(list, 0x80);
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
        gun_aim_target(&m->position, &aim, DEG_TO_RAD(270.0f), DEG_TO_RAD(80.0f), range, &count, (s32)list, max, 0, DEG_TO_RAD(80.0f), DEG_TO_RAD(70.0f), 1, &best, 1, -1, 0);
        if (max < count) {
            count = max;
        }
    } else {
        gun_aim_target(&m->position, &aim, DEG_TO_RAD(25.0f), DEG_TO_RAD(25.0f), range, &count, (s32)list, max, 0, DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f), 1, &best, 1, -1, 0);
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
                if (D_001A4BE0_003805B0.lockon_target == 0) {
                    d = vec_distance_us(&D_L01_001E2A40_003805B0, list[i] + 0x10) / 150.0f;
                    target_mark_draw(&at, list[i], 0);
                    if (i == 0) {
                        v->spin = angle_add_us(v->spin, DEG_TO_RAD(2.0f));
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
        if (D_001A4BE0_003805B0.no_firing != 0) {
            goto tail;
        }
        if (m->prev_seq >= 2) {
            goto tail;
        }
        if ((D_001D52FC_sda_00381720->mask & D_001A4BE0_003805B0.buttons) == 0) {
            goto tail;
        }
        if (D_001A4BE0_003805B0.unk_1220 < 0x17) {
            goto tail;
        }
        if (ok == 0) {
            goto tail;
        }
        if (D_001A4BE0_003805B0.lockon_target != 0) {
            D_001A4BE0_003805B0.aimed_target = D_001A4BE0_003805B0.lockon_target;
        }
        if (ammo_get(-1) != 0) {
            vu0_v4 pos, dir, muzzle, off, side;

            hero_fire_anim_us(-1);
            fe_func_0038CE20(&pos, &m->matrix[1], -1.0f);
            vec_add_ab(&pos, &pos, &m->position);
            fe_func_0038CE20(&dir, m->matrix, 0.275f);
            vec_add_ab(&pos, &pos, &dir);
            n = ball_damage_us(&pos, 1.0f, 1, D_001A4BE0_003805B0.moby, 0);
            if (n != 0) {
                for (j = 0; j < n; j++) {
                    o = D_L01_001EEB00_003805B0[j];
                    rec = moby_damage_record_us(o);
                    if (o->in_view == 0 || o->draw_dist <= 0 || o == 0 || o->state == 0xFE || o->state == 0xFD || rec == 0) {
                        continue;
                    }
#ifdef VERSION_KR
                    if ((0.0f < rec->health) == 0 && moby_is_class_500_to_540_us(o) == 0) {
#else
                    if (!(0.0f < rec->health) && moby_is_class_500_to_540_us(o) == 0) {
#endif
                        continue;
                    }
                    if (o->pclass == 0 || o->pclass->kind != 5) {
                        tgt = D_L01_001EAA80_003805B0.moby;
                        v->target = tgt;
                        break;
                    }
                }
            }
            v->glow = 15;
            ryno_muzzle_smoke_us(m);
            hp = 0.0f;
            moby_anim_blend_us(m, 2, 0, 0);
            v->sound = rumble_start(D_L01_002B3B90_003805B0, 0);
            shots = 8;
            vec_rotate_by_matrix_us(&muzzle, D_L01_001DDD20_003805B0, m->matrix);
            vec_add_ba(&muzzle, &m->position, &muzzle);
            if (row_00381720()->level != 0) {
                shots = 0x10;
            }
            off = D_L01_001D66B0_003805B0;
            if (row_00381720()->level >= 4) {
                fe_func_0038CE20(&off, D_001A4BE0_003805B0.moby + 0xC0, 10.0f);
                gravity_up(&D_001A4BE0_003805B0.position, &side);
                fe_func_0038CE20(&side, &side, 3.0f);
                vec_add_ba(&off, &D_001A4BE0_003805B0.pickup_point, &off);
                vec_add_ab(&off, &off, &side);
            }
            if (row_00381720()->level != 0) {
                moby_play_sound_us(3, 0, m);
                if (row_00381720()->level >= 4) {
                    class_sound_play(1, 0, D_001A4BE0_003805B0.moby, 500);
                }
            } else {
                moby_play_sound_us(1, 0, m);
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
                    stats = moby_damage_record_us(tgt);
                    if (stats != 0) {
                        hp = stats->aim_height;
                    }
                }
                if (row_00381720()->level >= 4) {
                    D_001A4BE0_003805B0.aimed_target = 0;
                    tgt = 0;
                }
                if (D_001A4BE0_003805B0.aimed_target != 0) {
                    if (row_00381720()->level != 0) {
                        r = ryno_missile_v2_spawn_us(m, &muzzle, hp, 2.0f, 5.0f, 0.6f, D_001A4BE0_003805B0.aimed_target, &D_L01_001D66B0_003805B0, &off, first);
                    } else {
                        r = func_L01_00382E18_003805B0(m, &muzzle, D_001A4BE0_003805B0.aimed_target, &D_L01_001D66B0_003805B0, hp, 2.0f, 5.0f, 0.6f);
                    }
                } else if (row_00381720()->level != 0) {
                    r = ryno_missile_v2_spawn_us(m, &muzzle, hp, 2.0f, 5.0f, 0.6f, tgt, &D_L01_001D66B0_003805B0, &off, first);
                } else {
                    r = func_L01_00382E18_003805B0(m, &muzzle, tgt, &D_L01_001D66B0_003805B0, hp, 2.0f, 5.0f, 0.6f);
                }
                if (r != 0) {
                    r->parent = m;
                }
                tgt = 0;
            }
            /* Identical arms: retail reads the weapon level here and never uses it, the dead load jump2's
               cross-jump leaves (docs/wiki/Matching-Patterns.md, "A dead test whose arms do the same
               thing": case 22 of func_003B4218 in src/boot_elf/text/3B4218.c, NTSC-U `card_message_handle_input_us`; rac2
               src/pal/levels/shared/L00_002B2230-own.c). Only the store is in the arms: the call and the
               flag follow unconditionally, as in the rac2 twin (weapon_spend_ammo(-1, 1); fire_held = 1),
               so sched2 schedules them in the join block, after the store as retail. */
            /* BUG: both branches do the same. */
            if (row_00381720()->level != 0) {
                D_L01_001E1F14_003805B0 = 10;
            } else {
                D_L01_001E1F14_003805B0 = 10;
            }
            ammo_use(-1, 1);
            D_L01_001E1F10_003805B0 = 1;
        } else if ((D_001D52FC_sda_00381720->w1A4 & D_001A4BE0_003805B0.buttons) != 0 || D_L01_001E1F10_003805B0 == 1) {
            moby_play_sound_us(2, 0, m);
            D_L01_001E1F10_003805B0 = 0;
        }
        if (((D_001D52FC_sda_00381720->mask & D_001A4BE0_003805B0.buttons) == 0 || D_001A4BE0_003805B0.firing == 0) && v->sound >= 0) {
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
    if (m->prev_seq == m->cur_seq && (m->anim_flags & 2)) {
        moby_anim_blend_flags(m, 1, 0, 2, 0);
    }
    if (m->prev_seq != 2 && v->glow > 0) {
        vu0_v4 spot, flash, ofs;

        if (v->glow > 12) {
            f32 x = (f32)(15 - v->glow);
            c0 = x * 0.33333334f;
            c2 = x * 0.8f * 0.33333334f;
            c1 = x * 0.5f * 0.33333334f;
        } else {
            f32 x = (f32)v->glow;
#ifdef VERSION_KR
            c0 = x * 0.083333336f;
            c2 = x * 0.8f * 0.083333336f;
#else
            c2 = x * 0.8f * 0.083333336f;
            c0 = x * 0.083333336f;
#endif
            c1 = x * 0.5f * 0.083333336f;
        }
        /* The muzzle point in each arm, as the rac2 twin writes it (UpdateLockOnWeapon, rac2's
           src/levels/shared/L00_003C6298-charge-g8.c): jump2 cross-jumps the three tails after sched2,
           so retail calls vec_rotate_by_matrix_us once here; written once after the if/else it gives 111 diff. */
        if (D_001A4BE0_003805B0.gun_points_up != 0) {
            fe_func_0038CE20(&flash, &m->matrix[1], -1.0f);
            vec_rotate_by_matrix_us(&spot, D_L01_001DDD20_003805B0, m->matrix);
            vec_add_ba(&spot, &m->position, &spot);
        } else if (D_001A4BE0_003805B0.mode == 1) {
            flash = camera_forward_us;
            vec_rotate_by_matrix_us(&spot, D_L01_001DDD20_003805B0, m->matrix);
            vec_add_ba(&spot, &m->position, &spot);
        } else {
            flash = D_001A4BE0_003805B0.unk_6F0;
            vec_rotate_by_matrix_us(&spot, D_L01_001DDD20_003805B0, m->matrix);
            vec_add_ba(&spot, &m->position, &spot);
        }
        vec_add_ab(&spot, &spot, &flash);
        fe_func_0038CE20(&ofs, D_001A4BE0_003805B0.moby + 0xE0, 0.3f);
        vec_add_ab(&spot, &spot, &ofs);
        if (v->light == -1) {
            v->light = light_add_floats(&spot, 8.0f, 0.0f, c0, c2, c1);
        } else {
            slot = &D_L01_001F1BC0_003805B0[v->light];
            *(vu0_v4 *)&slot->pos = spot;
            slot->w = 8.0f;
            slot->red = c0;
            slot->green = c2;
            slot->blue = c1;
        }
        timer_tick_short_us(&v->glow);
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
