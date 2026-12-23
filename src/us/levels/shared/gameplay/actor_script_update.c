#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003326A8: the 60 Hz frame counts (10 for 8, 3 for 2, 0x14 for 0x11, the 0x14/0xA waits passed as is without the 50 Hz rescale (n * 5 + 2) / 6, `order_turn_to_face_us` limit 10 for 8). */

typedef int s128 __attribute__((mode(TI)));
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[148];
    u8 *(*fn)(u8 *);
} ActorClassTable;
typedef void (*Fn_335C70)(u8 *);
typedef struct {
    u8 pad[0x1E];
    u16 flags;
} HitDamageRecord;

/* localdecomp:start func_L01_003320A0 */
#include "vu0.h"

typedef s32 (*VtPred_003326A8)(u8 *);
typedef void (*VtCall_003326A8)(u8 *, s32, s32);
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003326A8;
typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[0x6C - 0x28];
    s32 f6C;
    u8 pad70[0x76 - 0x70];
    s16 f76;
    u8 pad78[0x94 - 0x78];
    s32 f94;
    s16 f98;
    u8 pad9A[0x9E - 0x9A];
    s16 f9E;
} ActorScriptStreamView;
extern u8 *moby_array_base_veldin_us;
extern s32 game_mode_current_us;
extern s32 level_current_us;
extern ActorScriptStreamView sound_stream_state_us;
void actor_script_update(u8 *m)
{
    extern ActorClassTable *class_vtable_get(s32, s32, s32);
    extern s32 actor_script_setup(u8 *);
    extern void controller_apply_pending_order(u8 *);
    extern s32 moby_state_entered(void *);
    extern s32 func_00388398(u8 *);
    extern void moby_set_state(u8 *, s32, s32);
    extern void moby_set_phase(u8 *, u8);
    extern s32 order_start_move(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_update_move(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 controller_update_target(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_start_chase_target(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_update_chase_us(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_start_patrol(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_pick_wander_point(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_update_wander(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_update_patrol(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_update_action_cycle(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_start_chase_moby(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 order_turn_to_face_us(u8 *, u8 *, u8 *, u8 *, s32);
    extern s32 controller_queue_line(u8 *, s32);
    extern s32 controller_line_done(u8 *);
    extern s32 controller_check_conditions(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern void script_node_run_met_link(void *, u8 *, s32);
    extern void script_node_run_unmet_link(void *, u8 *, s32);
    extern s32 func_0037E1D8(s32);
    extern s32 func_0037E208(s32, s32);
    extern s32 moby_phase_entered(u8 *);
    extern void enemy_roster_add(void *, s32);
    extern s32 walker_step_in_place(void *);
    extern void walker_step(u8 *, void *, f32);
    extern void func_0039DAE0(s32, u8 *);
    extern s32 func_0039C710(void);
    extern f32 func_00388800(void *, void *);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_00389468(f32, f32);
    extern void func_003886E8(void *, void *, f32);
    u8 *vt, *p, *work, *cfg;
    /* FAKEMATCH: tgt pinned to $s2 and fp to $s7; with the NTSC-U constants plain C swaps them with the -1 constant ($s3) and $fp */
    register u8 *tgt __asm__("$18");
    register u8 *fp __asm__("$23");
    s32 st, go, s18, s21, s23;
    f32 d, ang;
    V4_003326A8 sp0, sp1;

    if (actor_script_setup(m) != 0) return;
    p = *(u8 **)(m + 0x68);
    vt = (u8 *)class_vtable_get(*(s32 *)(p + 0x40), 4, 0x9C);
    /* FAKEMATCH: idx block-pinned to $a1, the table base to $v1 and the offset to $v0, so the pinned tgt is not used as their temp */
    {
        register s32 idx __asm__("$5") = *(s32 *)(p + 0x50);
        if (idx != -1) tgt = ({ register u8 *b __asm__("$3") = moby_array_base_veldin_us; register s32 o __asm__("$2") = idx << 8; b + o; });
        else tgt = 0;
    }
    work = 0;
    if (tgt != 0) work = ((ActorClassTable *)vt)->fn(tgt);

    if ((s8)p[0x5C] != -1) {
        if (*(u8 *)(*(u8 **)(*(u8 **)(m + 0xB8) + 0x68) + 0x98) != 0) controller_apply_pending_order(m);
    }
    if ((s8)p[0x5C] == -1) {
        fp = *(u8 **)(m + 0xB8);
    } else {
        /* FAKEMATCH: idx2 pinned to $v0 and the table base to $v1, so the pinned fp is not used as their temp */
        register s32 idx2 __asm__("$2") = *(s32 *)(p + 0x4C);
        if (idx2 != -1) fp = ({ register u8 *b __asm__("$3") = moby_array_base_veldin_us; b + (idx2 << 8); });
        else fp = 0;
    }
    cfg = 0;
    if (fp != 0) cfg = *(u8 **)(fp + 0x68);
    if (tgt != 0) {
        if (*(s32 *)(vt + 0x70) != 0 && (*(VtPred_003326A8 *)(vt + 0x70))(tgt) != 0) return;
    }
    if (game_mode_current_us == 2) return;
    if (game_mode_current_us == 6 && level_current_us == 9 && *(s16 *)(tgt + 0xAA) == 0x1AE6 &&
        (u16)(*(u16 *)(m + 0xB2) - 0x3D9) < 2) return;
    go = 1;
    switch (m[0x20]) {
    case 2:
        go = 0;
        if ((s8)p[0x5C] == -1) goto tail;
        controller_apply_pending_order(m);
        goto tail;
    case 4:
        if (moby_state_entered(m) != 0) *(s32 *)(p + 0x6C) = *(s16 *)(cfg + 0x8C);
        go = 0;
        if (func_00388398(p + 0x6C) != 0) moby_set_state(m, 0, -1);
        goto tail;
    case 5:
    case 6:
        if (*(s32 *)(vt + 0x6C) != 0 && (*(VtPred_003326A8 *)(vt + 0x6C))(tgt) != 0 && p[0x5D] == 0) goto tail;
        if (moby_state_entered(m) != 0) order_start_move(m, p, tgt, work, fp, cfg);
        if (m[0xBC] == 0) order_update_move(m, p, tgt, work, fp, cfg, vt);
    chk5c:
        if ((s8)p[0x5C] == -1) goto tail;
    timer:
        if (func_00388398(p + 0x7C) == 0) goto tail;
        goto a88;
    case 7:
        if (*(s32 *)(vt + 0x6C) != 0 && (*(VtPred_003326A8 *)(vt + 0x6C))(tgt) != 0 && p[0x5D] == 0) goto tail;
        s21 = 0;
        if (moby_state_entered(m) != 0) {
            m[0xBC] = 0;
            s21 = 1;
        }
        s18 = controller_update_target(m, p, tgt, work, fp, cfg, vt);
        if (*(s32 *)(work + 0x440) != *(s32 *)(work + 0xC0)) moby_set_phase(m, 0);
        {
            u8 *tobj = *(u8 **)(work + 0xC0);
            if (tobj == 0 || tobj[0x20] == 0xFE || tobj[0x20] == 0xFD) s18 = 0;
        }
        if (s18 == 1) {
            if (m[0xBC] == 0) {
                order_start_chase_target(m, p, tgt, work, fp, cfg);
                moby_set_phase(m, 1);
            } else if (m[0xBC] == 1) {
                order_update_chase_us(m, p, tgt, work, fp, cfg, vt);
                if (func_00388800(tgt + 0x10, work + 0x400) < 5.0f) moby_set_phase(m, 2);
            } else if (m[0xBC] == 2) {
                if (*(s32 *)(vt + 0x40) != 0) {
                    (*(VtCall_003326A8 *)(vt + 0x40))(tgt, 1, 10);
                    if (7.0f < func_00388800(tgt + 0x10, work + 0x400)) moby_set_phase(m, 1);
                }
            }
        } else if (s18 == 2 && m[0xBC] == 1) {
            order_update_chase_us(m, p, tgt, work, fp, cfg, vt);
            if (7.0f < func_00388800(tgt + 0x10, work + 0x400)) moby_set_phase(m, 0);
        } else {
            if (s21 == 0 && p[0x5D] == 0) {
                m[0xBC] = 0;
            } else {
                if (*(s32 *)(vt + 0x8) != 0 && func_0037E1D8(0xF) != 0) {
                    (*(VtCall_003326A8 *)(vt + 0x8))(tgt, 1, 10);
                } else if (*(s32 *)(vt + 0xC) != 0) {
                    (*(VtCall_003326A8 *)(vt + 0xC))(tgt, 1, 10);
                }
                m[0xBC] = 0;
            }
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (s18 != 1) { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
        if (p[0x5D] == 0) goto tail;
        { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
    case 8:
        if (*(s32 *)(vt + 0x6C) != 0 && (*(VtPred_003326A8 *)(vt + 0x6C))(tgt) != 0 && p[0x5D] == 0) goto tail;
        if (moby_state_entered(m) != 0) {
            if (cfg[0x13] == 5) order_pick_wander_point(m, p, tgt, work, fp, cfg);
            else order_start_patrol(m, p, tgt, work, fp, cfg);
            *(s32 *)(p + 0x60) = func_0037E208(0x3C, 0xB4);
        }
        if (m[0xBC] == 0) {
            if (cfg[0x13] == 5) order_update_wander(m, p, tgt, work, fp, cfg, vt);
            else order_update_patrol(m, p, tgt, work, fp, cfg, vt);
            { if ((s8)p[0x5C] != -1) { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } } goto tail; }
        }
        if (m[0xBC] == 1) {
            if (*(s32 *)(vt + 0x8) != 0) (*(VtCall_003326A8 *)(vt + 0x8))(tgt, 0, 0x14);
            walker_step_in_place(tgt);
            if (func_00388398(p + 0x60) == 0) { if ((s8)p[0x5C] != -1) { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } } goto tail; }
            if (p[0x5E] != 0) {
                moby_set_state(m, 8, -1);
                { if ((s8)p[0x5C] != -1) { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } } goto tail; }
            }
            m[0xBC] = 0;
            *(s32 *)(p + 0x60) = func_0037E208(0x3C, 0xB4);
        }
        { if ((s8)p[0x5C] != -1) { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } } goto tail; }
    case 9:
        if (*(s32 *)(vt + 0x6C) != 0 && (*(VtPred_003326A8 *)(vt + 0x6C))(tgt) != 0 && p[0x5D] == 0) goto tail;
        if (moby_state_entered(m) != 0 || p[0x5D] != 0) {
            if (*(s32 *)(vt + 0x8) != 0 && func_0037E1D8(0xF) != 0) {
                (*(VtCall_003326A8 *)(vt + 0x8))(tgt, 1, 10);
            } else if (*(s32 *)(vt + 0xC) != 0) {
                (*(VtCall_003326A8 *)(vt + 0xC))(tgt, 1, 10);
            }
        }
        walker_step_in_place(tgt);
        { if ((s8)p[0x5C] != -1) { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } } goto tail; }
    case 10:
        if (*(s32 *)(vt + 0x6C) != 0 && (*(VtPred_003326A8 *)(vt + 0x6C))(tgt) != 0 && p[0x5D] == 0) goto tail;
        s21 = 1;
        s18 = moby_state_entered(m) != 0 ? s21 : 0;
        s23 = controller_update_target(m, p, tgt, work, fp, cfg, vt);
        if (*(s32 *)(vt + 0x40) != 0 && s23 == s21) {
            (*(VtCall_003326A8 *)(vt + 0x40))(tgt, 1, 10);
        } else if (p[0x5D] != 0 || s18 != 0) {
            if (*(s32 *)(vt + 0x8) != 0 && func_0037E1D8(0xF) != 0) {
                (*(VtCall_003326A8 *)(vt + 0x8))(tgt, 1, 10);
            } else if (*(s32 *)(vt + 0xC) != 0) {
                (*(VtCall_003326A8 *)(vt + 0xC))(tgt, 1, 10);
            }
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (s23 != 1) { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
        if (p[0x5D] == 0) goto tail;
        { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
    case 11:
        if (*(s32 *)(vt + 0x6C) != 0 && (*(VtPred_003326A8 *)(vt + 0x6C))(tgt) != 0 && p[0x5D] == 0) goto tail;
        s21 = 0;
        if (moby_state_entered(m) != 0) {
            m[0xBC] = 0;
            s21 = 1;
        }
        s18 = controller_update_target(m, p, tgt, work, fp, cfg, vt);
        if (s18 == 1) {
            order_update_action_cycle(m, p, tgt, work, cfg, vt);
        } else if (p[0x5D] != 0 || s21 != 0) {
            if (*(s32 *)(vt + 0x8) != 0 && func_0037E1D8(0xF) != 0) {
                (*(VtCall_003326A8 *)(vt + 0x8))(tgt, 1, 10);
            } else if (*(s32 *)(vt + 0xC) != 0) {
                (*(VtCall_003326A8 *)(vt + 0xC))(tgt, 1, 10);
            }
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (s18 != 1) { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
        if (p[0x5D] == 0) goto tail;
        { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
    case 12:
        if (*(s32 *)(vt + 0x6C) != 0 && (*(VtPred_003326A8 *)(vt + 0x6C))(tgt) != 0 && p[0x5D] == 0) goto tail;
        if (moby_state_entered(m) != 0) {
            moby_set_phase(m, 0);
            order_start_chase_moby(m, p, tgt, work, fp, cfg);
        }
        s18 = m[0xBC];
        if (s18 == 0) {
            if (moby_phase_entered(m) != 0 || p[0x5D] != 0) {
                if (*(s32 *)(vt + 0x8) != 0 && func_0037E1D8(0xF) != 0) {
                    (*(VtCall_003326A8 *)(vt + 0x8))(tgt, 1, 10);
                } else if (*(s32 *)(vt + 0xC) != 0) {
                    (*(VtCall_003326A8 *)(vt + 0xC))(tgt, 1, 10);
                }
            }
            order_start_chase_moby(m, p, tgt, work, fp, cfg);
            d = func_00388800(tgt + 0x10, work + 0x400);
            if (7.0f < d) {
                moby_set_phase(m, 2);
            } else {
                ang = func_00388A28(*(f32 *)(work + 0x4A0) - *(f32 *)(tgt + 0x10),
                                    *(f32 *)(work + 0x4A4) - *(f32 *)(tgt + 0x14));
                ang = func_00389468(*(f32 *)(tgt + 0xF8), ang);
                if (1.3089969f < ang) moby_set_phase(m, 1);
            }
        } else if (s18 == 1) {
            if (order_turn_to_face_us(tgt, work, cfg, vt, 10) == 0) moby_set_phase(m, 0);
        } else if (s18 == 2) {
            s21 = order_update_chase_us(m, p, tgt, work, fp, cfg, vt);
            if (func_00388800(tgt + 0x10, work + 0x400) < 5.0f) moby_set_phase(m, 0);
            if (s21 == 1) moby_set_phase(m, 3);
            else if (s21 == 2) moby_set_phase(m, 4);
        } else if (s18 == 3) {
            if (*(s32 *)(vt + 0x44) != 0) (*(VtCall_003326A8 *)(vt + 0x44))(tgt, 1, 10);
            if (moby_phase_entered(m) == 0 && p[0x5D] != 0) moby_set_phase(m, 0);
        } else if (s18 == 4) {
            if (moby_phase_entered(m) != 0 || p[0x5D] != 0) {
                if (*(s32 *)(vt + 0x8) != 0 && func_0037E1D8(0xF) != 0) {
                    (*(VtCall_003326A8 *)(vt + 0x8))(tgt, 1, 10);
                } else if (*(s32 *)(vt + 0xC) != 0) {
                    (*(VtCall_003326A8 *)(vt + 0xC))(tgt, 1, 10);
                }
            }
            if (order_update_chase_us(m, p, tgt, work, fp, cfg, vt) != 2) moby_set_phase(m, 0);
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (p[0x5D] == 0) goto tail;
        { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
    case 15:
        if (*(s32 *)(vt + 0x6C) != 0 && (*(VtPred_003326A8 *)(vt + 0x6C))(tgt) != 0 && p[0x5D] == 0) goto tail;
        s21 = 0;
        s18 = 0x14;
        if (moby_state_entered(m) != 0) {
            m[0xBC] = 0;
            s18 = 0xA;
        }
        if (m[0xBC] == 0) {
            if (order_turn_to_face_us(tgt, work, cfg, vt, s18) == 0) {
                controller_queue_line(m, *(s32 *)(cfg + 0x78));
                m[0xBC] = 1;
            }
        } else if (m[0xBC] == 1) {
            if (*(s32 *)(vt + 0x14) != 0) (*(VtCall_003326A8 *)(vt + 0x14))(tgt, 0, s18);
            walker_step_in_place(tgt);
            if (controller_line_done(m) != 0 || p[0x5D] != 0) {
                s21 = 1;
                m[0xBC] = 2;
                p[0x5D] = s21;
            }
        } else {
            s21 = 1;
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (s21 == 0) goto tail;
        { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
    case 16:
        if (*(s32 *)(vt + 0x6C) != 0 && (*(VtPred_003326A8 *)(vt + 0x6C))(tgt) != 0 && p[0x5D] == 0) goto tail;
        s21 = 0;
        s18 = 0x14;
        if (moby_state_entered(m) != 0) {
            m[0xBC] = 0;
            s18 = 0xA;
        }
        if (m[0xBC] == 0) {
            u8 *cfg2 = *(u8 **)(*(u8 **)(m + 0xB8) + 0x68);
            if (order_turn_to_face_us(tgt, work, cfg2[0x8F] == 0 ? cfg : cfg2, vt, s18) == 0) m[0xBC] = 1;
        } else if (m[0xBC] == 1) {
            if (*(s32 *)(vt + 0x10) != 0) (*(VtCall_003326A8 *)(vt + 0x10))(tgt, 1, s18);
            walker_step_in_place(tgt);
            if (p[0x5D] != 0) {
                s21 = 1;
                m[0xBC] = 2;
            }
        } else {
            s21 = 1;
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (s21 == 0) goto tail;
        { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
    case 17:
        if (*(s32 *)(vt + 0x6C) != 0 && (*(VtPred_003326A8 *)(vt + 0x6C))(tgt) != 0 && p[0x5D] == 0) goto tail;
        s21 = 0;
        go = 0;
        if (moby_state_entered(m) != 0) {
            *(s32 *)(p + 0x6C) = 0;
            m[0xBC] = 0;
        } else if (p[0x78] == 0) {
            m[0xBC] = 2;
        }
        st = m[0xBC];
        if (st == 0) {
            if (*(s32 *)(vt + 0x8) != 0) (*(VtCall_003326A8 *)(vt + 0x8))(tgt, 0, 3);
            if (*(s32 *)(p + 0x6C) != 0) {
                if (func_00388398(p + 0x6C) != 0) m[0xBC] = 1;
            }
            *(V4_003326A8 *)(tgt + 0x10) = *(V4_003326A8 *)(m + 0x10);
            go = 1;
        } else {
        s18 = 1;
        if (st == s18) {
            do { *(s32 *)(work + 0x1C8) |= 1; } while (0);
            if (*(s32 *)(vt + 0x24) != 0) (*(VtCall_003326A8 *)(vt + 0x24))(tgt, 0, 10);
            sp1.x = func_00388960(*(f32 *)(work + 0x484));
            sp1.y = func_00388978(*(f32 *)(work + 0x484));
            sp1.z = 0.0f;
            func_003886E8(&sp0, &sp1, 10.0f);
            vec_add_ab(&sp0, &sp0, tgt + 0x10);
            walker_step(tgt, &sp0, *(f32 *)(work + 0x484));
            d = sp1.x * *(f32 *)(tgt + 0x10) + sp1.y * *(f32 *)(tgt + 0x14);
            if (*(f32 *)(work + 0x480) < d) {
                if (15.0f < *(f32 *)(tgt + 0x18) - *(f32 *)(work + 0x220)) m[0xBC] = 2;
            }
        } else if (st == 2) {
            if (*(s32 *)(vt + 0x48) != 0) (*(VtCall_003326A8 *)(vt + 0x48))(tgt, 1, 3);
            if (p[0x5D] != 0) {
                *(s32 *)(p + 0x6C) = 0;
                m[0xBC] = 3;
            }
        } else if (st == 3) {
            if (*(s32 *)(vt + 0x4C) != 0) (*(VtCall_003326A8 *)(vt + 0x4C))(tgt, 0, 3);
            if (*(s32 *)(p + 0x6C) != 0 && func_00388398(p + 0x6C) != 0) {
                m[0xBC] = 4;
            } else if (*(f32 *)(tgt + 0x18) - *(f32 *)(work + 0x220) < 24.0f) {
                *(s32 *)(p + 0x6C) = func_0037E208(1, 10);
            }
        } else if (st == 4) {
            if (*(s32 *)(vt + 0x50) != 0) (*(VtCall_003326A8 *)(vt + 0x50))(tgt, 1, 3);
            if (p[0x5D] != 0) m[0xBC] = 5;
        } else if (st == 5) {
            if (*(s32 *)(vt + 0x54) != 0) (*(VtCall_003326A8 *)(vt + 0x54))(tgt, 0, 3);
            if (*(f32 *)(tgt + 0x18) - *(f32 *)(work + 0x220) < 0.5f) m[0xBC] = 6;
        } else if (st == 6) {
            if (*(s32 *)(vt + 0x58) != 0) (*(VtCall_003326A8 *)(vt + 0x58))(tgt, 1, 3);
            if (p[0x5D]) s21 = s18;
        }
        }
        if (s21 != 0) script_node_run_met_link(fp, m, 7);
        else script_node_run_unmet_link(fp, m, 7);
        { if ((s8)p[0x5C] != -1) { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } } goto tail; }
    case 18:
        if (*(s32 *)(vt + 0x6C) != 0 && (*(VtPred_003326A8 *)(vt + 0x6C))(tgt) != 0 && p[0x5D] == 0) goto tail;
        if (moby_state_entered(m) != 0) {
            if (*(s32 *)(cfg + 0x64) != -1 || *(s32 *)(cfg + 0x60) != *(s32 *)(cfg + 0x64)) m[0xBC] = 0;
            else m[0xBC] = 1;
        }
        if (m[0xBC] == 0) {
            if (order_turn_to_face_us(tgt, work, cfg, vt, 0xA) == 0) m[0xBC] = 1;
        } else if (m[0xBC] == 1) {
            if (*(s32 *)(vt + 0x44) != 0) (*(VtCall_003326A8 *)(vt + 0x44))(tgt, 1, 10);
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (m[0xBC] != 1) { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
        if (p[0x5D] == 0) goto tail;
        { if (func_00388398(p + 0x7C) != 0) { controller_apply_pending_order(m); go = 0; } goto tail; }
    case 19:
        if (moby_state_entered(m) != 0) (*(VtCall_003326A8 *)(vt + 0x7C))(tgt, 0, 10);
        if ((s8)p[0x5C] == -1) goto tail;
        if (func_00388398(p + 0x7C) == 0) goto tail;
        if (p[0x5D] != 0) goto a88;
        (*(VtCall_003326A8 *)(vt + 0x7C))(tgt, 1, 10);
        goto tail;
    case 20:
        if (moby_state_entered(m) != 0) (*(VtCall_003326A8 *)(vt + 0x80))(tgt, 0, 10);
        if ((s8)p[0x5C] == -1) goto tail;
        if (func_00388398(p + 0x7C) == 0) goto tail;
        if (p[0x5D] != 0) goto a88;
        (*(VtCall_003326A8 *)(vt + 0x80))(tgt, 1, 10);
        goto tail;
    case 21:
        if (moby_state_entered(m) != 0) (*(VtCall_003326A8 *)(vt + 0x84))(tgt, 0, 10);
        if (*(s32 *)(p + 0x40) == 0x1AE6) controller_update_target(m, p, tgt, work, fp, cfg, vt);
        if ((s8)p[0x5C] == -1) goto tail;
        if (func_00388398(p + 0x7C) == 0) goto tail;
        if (p[0x5D] != 0) goto a88;
        (*(VtCall_003326A8 *)(vt + 0x84))(tgt, 1, 10);
        goto tail;
    a88:
        controller_apply_pending_order(m);
        go = 0;
        goto tail;
    case 27:
        if (*(s32 *)(vt + 0x6C) != 0 && (*(VtPred_003326A8 *)(vt + 0x6C))(tgt) != 0 && p[0x5D] == 0) goto tail;
        go = 0;
        if (order_turn_to_face_us(tgt, work, cfg, vt, 10) == 0) script_node_run_met_link(fp, m, 7);
        else script_node_run_unmet_link(fp, m, 7);
        if ((s8)p[0x5C] == -1) goto tail;
        if (func_00388398(p + 0x7C) == 0) goto tail;
        controller_apply_pending_order(m);
        goto tail;
    case 28:
        if (*(s32 *)(vt + 0x6C) != 0 && (*(VtPred_003326A8 *)(vt + 0x6C))(tgt) != 0 && p[0x5D] == 0) goto tail;
        if (moby_state_entered(m) != 0) {
            if (*(s32 *)(cfg + 0x64) != -1) m[0xBC] = 0;
            else if (*(s32 *)(cfg + 0x60) != *(s32 *)(cfg + 0x64)) m[0xBC] = 0;
            else m[0xBC] = 1;
        }
        if (m[0xBC] == 0) {
            if (order_turn_to_face_us(tgt, work, cfg, vt, 0xA) == 0) m[0xBC] = 1;
        } else if (m[0xBC] == 1) {
            if (*(s32 *)(vt + 0x18) != 0) (*(VtCall_003326A8 *)(vt + 0x18))(tgt, 1, 10);
        }
        if ((s8)p[0x5C] == -1) goto tail;
        if (m[0xBC] == 1 && p[0x5D] == 0) goto tail;
        if (func_00388398(p + 0x7C) == 0) goto tail;
        controller_apply_pending_order(m); go = 0;
        goto tail;
    }
tail:
    switch (m[0x95]) {
    case 1:
        if (sound_stream_state_us.f6C == 0 && sound_stream_state_us.f24 == -1 && sound_stream_state_us.f94 == 0) {
            func_0039DAE0(*(s32 *)(p + 0x70) + 0x7D0, m);
        }
        if (sound_stream_state_us.f76 == 0 && sound_stream_state_us.f9E == 3 && sound_stream_state_us.f98 < 0x1B58) {
            func_0039C710();
            m[0x95] = 2;
        }
        break;
    case 2:
        if (sound_stream_state_us.f6C == 0 && sound_stream_state_us.f24 == -1 && sound_stream_state_us.f94 == 0) {
            m[0x95] = 0;
        }
        break;
    }
    if (tgt != 0) {
        if (cfg != 0 && cfg[0x92] != 0) enemy_roster_add(tgt, 1);
    }
    if (go != 0) controller_check_conditions(m, p, tgt, work, fp, cfg, vt);
    if (tgt != 0) *(V4_003326A8 *)(m + 0x10) = *(V4_003326A8 *)(tgt + 0x10);
}
/* localdecomp:end func_L01_003320A0 */
