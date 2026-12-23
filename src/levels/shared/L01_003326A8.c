#include "common.h"

typedef int s128 __attribute__((mode(TI)));
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[148];
    u8 *(*fn)(u8 *);
} Vt00335B98;
typedef void (*Fn_335C70)(u8 *);
typedef struct {
    u8 pad[0x1E];
    u16 flags;
} Obj_003378A0;

/* localdecomp:start func_L01_003326A8 */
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
} S_1CCFD0_003326A8;
extern u8 *D_L01_001E001C;
extern s32 D_L01_001D6694;
extern s32 D_001D545C;
extern S_1CCFD0_003326A8 D_001CCFD0;
/* Update of a controller moby that drives another moby (the actor) through scripted behaviors,
   one per state, using the actor class's callback table. It switches to a queued behavior when
   told to, checks the handler's triggers, plays queued voice lines and keeps itself at the
   actor's position. */
void func_L01_003326A8(u8 *moby)
{
    extern Vt00335B98 *func_L01_0043B568(s32, s32, s32);
    extern s32 func_L01_00333D80(u8 *);
    extern void func_L01_00333F18(u8 *);
    extern s32 func_L01_004561B8(void *);
    extern s32 func_0038CAD0(u8 *);
    extern void func_L01_004450F0(u8 *, s32, s32);
    extern void func_L01_00445188(u8 *, u8);
    extern s32 func_L01_00335150(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 func_L01_00335670(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 func_L01_00334250(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 func_L01_003352B8(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 func_L01_003357C8(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 func_L01_00335338(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 func_L01_00335418(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 func_L01_00335AD0(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 func_L01_00335950(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 func_L01_00335D60(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 func_L01_003355B8(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern s32 func_L01_00335C58(u8 *, u8 *, u8 *, u8 *, s32);
    extern s32 func_L01_00335EC0(u8 *, s32);
    extern s32 func_L01_00335EF8(u8 *);
    extern s32 func_L01_00334868(u8 *, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
    extern void func_L01_0032A0C8(void *, u8 *, s32);
    extern void func_L01_0032A118(void *, u8 *, s32);
    extern s32 func_00382468(s32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_L01_00456208(u8 *);
    extern void func_L01_00456BD0(void *, s32);
    extern s32 func_L01_0045A9F0(void *);
    extern void func_L01_0045A898(u8 *, void *, f32);
    extern void func_003A2B68(s32, u8 *);
    extern s32 func_003A1798(void);
    extern f32 func_0038CF38(void *, void *);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DBA0(f32, f32);
    extern void func_0038CE20(void *, void *, f32);
    u8 *class_table, *vars, *actor, *actor_data, *handler, *settings;
    s32 st, check_triggers, s18, s21, s23, actor_index;
    f32 distance, angle;
    V4_003326A8 goal, heading;

    if (func_L01_00333D80(moby) != 0) return;
    vars = *(u8 **)(moby + 0x68);
    class_table = (u8 *)func_L01_0043B568(*(s32 *)(vars + 0x40), 4, 0x9C);
    actor_index = *(s32 *)(vars + 0x50);
    if (actor_index != -1) actor = D_L01_001E001C + (actor_index << 8);
    else actor = 0;
    actor_data = 0;
    if (actor != 0) actor_data = ((Vt00335B98 *)class_table)->fn(actor);

    /* pvars +0x5C is the queued behavior (-1 for none) and +0x7C the delay before it takes over. */
    if ((s8)vars[0x5C] != -1) {
        if (*(u8 *)(*(u8 **)(*(u8 **)(moby + 0xB8) + 0x68) + 0x98) != 0) func_L01_00333F18(moby);
    }
    if ((s8)vars[0x5C] == -1) {
        handler = *(u8 **)(moby + 0xB8);
    } else {
        s32 handler_index = *(s32 *)(vars + 0x4C);
        if (handler_index != -1) handler = D_L01_001E001C + (handler_index << 8);
        else handler = 0;
    }
    settings = 0;
    if (handler != 0) settings = *(u8 **)(handler + 0x68);
    if (actor != 0) {
        if (*(s32 *)(class_table + 0x70) != 0 && (*(VtPred_003326A8 *)(class_table + 0x70))(actor) != 0) return;
    }
    if (D_L01_001D6694 == 2) return;
    if (D_L01_001D6694 == 6 && D_001D545C == 9 && *(s16 *)(actor + 0xAA) == 0x1AE6 &&
        (u16)(*(u16 *)(moby + 0xB2) - 0x3D9) < 2) return;
    check_triggers = 1;
    switch (moby[0x20]) {
    case 2:
        check_triggers = 0;
        if ((s8)vars[0x5C] == -1) goto tail;
        func_L01_00333F18(moby);
        goto tail;
    case 4:
        if (func_L01_004561B8(moby) != 0) *(s32 *)(vars + 0x6C) = *(s16 *)(settings + 0x8C);
        check_triggers = 0;
        if (func_0038CAD0(vars + 0x6C) != 0) func_L01_004450F0(moby, 0, -1);
        goto tail;
    case 5:
    case 6:
        if (*(s32 *)(class_table + 0x6C) != 0 && (*(VtPred_003326A8 *)(class_table + 0x6C))(actor) != 0 && vars[0x5D] == 0) goto tail;
        if (func_L01_004561B8(moby) != 0) func_L01_00335150(moby, vars, actor, actor_data, handler, settings);
        if (moby[0xBC] == 0) func_L01_00335670(moby, vars, actor, actor_data, handler, settings, class_table);
    chk5c:
        if ((s8)vars[0x5C] == -1) goto tail;
    timer:
        if (func_0038CAD0(vars + 0x7C) == 0) goto tail;
        goto a88;
    case 7:
        if (*(s32 *)(class_table + 0x6C) != 0 && (*(VtPred_003326A8 *)(class_table + 0x6C))(actor) != 0 && vars[0x5D] == 0) goto tail;
        s21 = 0;
        if (func_L01_004561B8(moby) != 0) {
            moby[0xBC] = 0;
            s21 = 1;
        }
        s18 = func_L01_00334250(moby, vars, actor, actor_data, handler, settings, class_table);
        if (*(s32 *)(actor_data + 0x440) != *(s32 *)(actor_data + 0xC0)) func_L01_00445188(moby, 0);
        {
            u8 *tobj = *(u8 **)(actor_data + 0xC0);
            if (tobj == 0 || tobj[0x20] == 0xFE || tobj[0x20] == 0xFD) s18 = 0;
        }
        if (s18 == 1) {
            if (moby[0xBC] == 0) {
                func_L01_003352B8(moby, vars, actor, actor_data, handler, settings);
                func_L01_00445188(moby, 1);
            } else if (moby[0xBC] == 1) {
                func_L01_003357C8(moby, vars, actor, actor_data, handler, settings, class_table);
                if (func_0038CF38(actor + 0x10, actor_data + 0x400) < 5.0f) func_L01_00445188(moby, 2);
            } else if (moby[0xBC] == 2) {
                if (*(s32 *)(class_table + 0x40) != 0) {
                    (*(VtCall_003326A8 *)(class_table + 0x40))(actor, 1, 8);
                    if (7.0f < func_0038CF38(actor + 0x10, actor_data + 0x400)) func_L01_00445188(moby, 1);
                }
            }
        } else if (s18 == 2 && moby[0xBC] == 1) {
            func_L01_003357C8(moby, vars, actor, actor_data, handler, settings, class_table);
            if (7.0f < func_0038CF38(actor + 0x10, actor_data + 0x400)) func_L01_00445188(moby, 0);
        } else {
            if (s21 == 0 && vars[0x5D] == 0) {
                moby[0xBC] = 0;
            } else {
                if (*(s32 *)(class_table + 0x8) != 0 && func_00382468(0xF) != 0) {
                    (*(VtCall_003326A8 *)(class_table + 0x8))(actor, 1, 8);
                } else if (*(s32 *)(class_table + 0xC) != 0) {
                    (*(VtCall_003326A8 *)(class_table + 0xC))(actor, 1, 8);
                }
                moby[0xBC] = 0;
            }
        }
        if ((s8)vars[0x5C] == -1) goto tail;
        if (s18 != 1) { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } goto tail; }
        if (vars[0x5D] == 0) goto tail;
        { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } goto tail; }
    case 8:
        if (*(s32 *)(class_table + 0x6C) != 0 && (*(VtPred_003326A8 *)(class_table + 0x6C))(actor) != 0 && vars[0x5D] == 0) goto tail;
        if (func_L01_004561B8(moby) != 0) {
            if (settings[0x13] == 5) func_L01_00335418(moby, vars, actor, actor_data, handler, settings);
            else func_L01_00335338(moby, vars, actor, actor_data, handler, settings);
            *(s32 *)(vars + 0x60) = func_00382498(0x3C, 0xB4);
        }
        if (moby[0xBC] == 0) {
            if (settings[0x13] == 5) func_L01_00335AD0(moby, vars, actor, actor_data, handler, settings, class_table);
            else func_L01_00335950(moby, vars, actor, actor_data, handler, settings, class_table);
            { if ((s8)vars[0x5C] != -1) { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } } goto tail; }
        }
        if (moby[0xBC] == 1) {
            if (*(s32 *)(class_table + 0x8) != 0) (*(VtCall_003326A8 *)(class_table + 0x8))(actor, 0, 0x11);
            func_L01_0045A9F0(actor);
            if (func_0038CAD0(vars + 0x60) == 0) { if ((s8)vars[0x5C] != -1) { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } } goto tail; }
            if (vars[0x5E] != 0) {
                func_L01_004450F0(moby, 8, -1);
                { if ((s8)vars[0x5C] != -1) { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } } goto tail; }
            }
            moby[0xBC] = 0;
            *(s32 *)(vars + 0x60) = func_00382498(0x3C, 0xB4);
        }
        { if ((s8)vars[0x5C] != -1) { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } } goto tail; }
    case 9:
        if (*(s32 *)(class_table + 0x6C) != 0 && (*(VtPred_003326A8 *)(class_table + 0x6C))(actor) != 0 && vars[0x5D] == 0) goto tail;
        if (func_L01_004561B8(moby) != 0 || vars[0x5D] != 0) {
            if (*(s32 *)(class_table + 0x8) != 0 && func_00382468(0xF) != 0) {
                (*(VtCall_003326A8 *)(class_table + 0x8))(actor, 1, 8);
            } else if (*(s32 *)(class_table + 0xC) != 0) {
                (*(VtCall_003326A8 *)(class_table + 0xC))(actor, 1, 8);
            }
        }
        func_L01_0045A9F0(actor);
        { if ((s8)vars[0x5C] != -1) { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } } goto tail; }
    case 10:
        if (*(s32 *)(class_table + 0x6C) != 0 && (*(VtPred_003326A8 *)(class_table + 0x6C))(actor) != 0 && vars[0x5D] == 0) goto tail;
        s21 = 1;
        s18 = func_L01_004561B8(moby) != 0 ? s21 : 0;
        s23 = func_L01_00334250(moby, vars, actor, actor_data, handler, settings, class_table);
        if (*(s32 *)(class_table + 0x40) != 0 && s23 == s21) {
            (*(VtCall_003326A8 *)(class_table + 0x40))(actor, 1, 8);
        } else if (vars[0x5D] != 0 || s18 != 0) {
            if (*(s32 *)(class_table + 0x8) != 0 && func_00382468(0xF) != 0) {
                (*(VtCall_003326A8 *)(class_table + 0x8))(actor, 1, 8);
            } else if (*(s32 *)(class_table + 0xC) != 0) {
                (*(VtCall_003326A8 *)(class_table + 0xC))(actor, 1, 8);
            }
        }
        if ((s8)vars[0x5C] == -1) goto tail;
        if (s23 != 1) { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } goto tail; }
        if (vars[0x5D] == 0) goto tail;
        { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } goto tail; }
    case 11:
        if (*(s32 *)(class_table + 0x6C) != 0 && (*(VtPred_003326A8 *)(class_table + 0x6C))(actor) != 0 && vars[0x5D] == 0) goto tail;
        s21 = 0;
        if (func_L01_004561B8(moby) != 0) {
            moby[0xBC] = 0;
            s21 = 1;
        }
        s18 = func_L01_00334250(moby, vars, actor, actor_data, handler, settings, class_table);
        if (s18 == 1) {
            func_L01_00335D60(moby, vars, actor, actor_data, settings, class_table);
        } else if (vars[0x5D] != 0 || s21 != 0) {
            if (*(s32 *)(class_table + 0x8) != 0 && func_00382468(0xF) != 0) {
                (*(VtCall_003326A8 *)(class_table + 0x8))(actor, 1, 8);
            } else if (*(s32 *)(class_table + 0xC) != 0) {
                (*(VtCall_003326A8 *)(class_table + 0xC))(actor, 1, 8);
            }
        }
        if ((s8)vars[0x5C] == -1) goto tail;
        if (s18 != 1) { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } goto tail; }
        if (vars[0x5D] == 0) goto tail;
        { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } goto tail; }
    case 12:
        if (*(s32 *)(class_table + 0x6C) != 0 && (*(VtPred_003326A8 *)(class_table + 0x6C))(actor) != 0 && vars[0x5D] == 0) goto tail;
        if (func_L01_004561B8(moby) != 0) {
            func_L01_00445188(moby, 0);
            func_L01_003355B8(moby, vars, actor, actor_data, handler, settings);
        }
        s18 = moby[0xBC];
        if (s18 == 0) {
            if (func_L01_00456208(moby) != 0 || vars[0x5D] != 0) {
                if (*(s32 *)(class_table + 0x8) != 0 && func_00382468(0xF) != 0) {
                    (*(VtCall_003326A8 *)(class_table + 0x8))(actor, 1, 8);
                } else if (*(s32 *)(class_table + 0xC) != 0) {
                    (*(VtCall_003326A8 *)(class_table + 0xC))(actor, 1, 8);
                }
            }
            func_L01_003355B8(moby, vars, actor, actor_data, handler, settings);
            distance = func_0038CF38(actor + 0x10, actor_data + 0x400);
            if (7.0f < distance) {
                func_L01_00445188(moby, 2);
            } else {
                angle = func_0038D160(*(f32 *)(actor_data + 0x4A0) - *(f32 *)(actor + 0x10),
                                    *(f32 *)(actor_data + 0x4A4) - *(f32 *)(actor + 0x14));
                angle = func_0038DBA0(*(f32 *)(actor + 0xF8), angle);
                if (1.3089969f < angle) func_L01_00445188(moby, 1);
            }
        } else if (s18 == 1) {
            if (func_L01_00335C58(actor, actor_data, settings, class_table, 8) == 0) func_L01_00445188(moby, 0);
        } else if (s18 == 2) {
            s21 = func_L01_003357C8(moby, vars, actor, actor_data, handler, settings, class_table);
            if (func_0038CF38(actor + 0x10, actor_data + 0x400) < 5.0f) func_L01_00445188(moby, 0);
            if (s21 == 1) func_L01_00445188(moby, 3);
            else if (s21 == 2) func_L01_00445188(moby, 4);
        } else if (s18 == 3) {
            if (*(s32 *)(class_table + 0x44) != 0) (*(VtCall_003326A8 *)(class_table + 0x44))(actor, 1, 8);
            if (func_L01_00456208(moby) == 0 && vars[0x5D] != 0) func_L01_00445188(moby, 0);
        } else if (s18 == 4) {
            if (func_L01_00456208(moby) != 0 || vars[0x5D] != 0) {
                if (*(s32 *)(class_table + 0x8) != 0 && func_00382468(0xF) != 0) {
                    (*(VtCall_003326A8 *)(class_table + 0x8))(actor, 1, 8);
                } else if (*(s32 *)(class_table + 0xC) != 0) {
                    (*(VtCall_003326A8 *)(class_table + 0xC))(actor, 1, 8);
                }
            }
            if (func_L01_003357C8(moby, vars, actor, actor_data, handler, settings, class_table) != 2) func_L01_00445188(moby, 0);
        }
        if ((s8)vars[0x5C] == -1) goto tail;
        if (vars[0x5D] == 0) goto tail;
        { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } goto tail; }
    case 15:
        if (*(s32 *)(class_table + 0x6C) != 0 && (*(VtPred_003326A8 *)(class_table + 0x6C))(actor) != 0 && vars[0x5D] == 0) goto tail;
        s21 = 0;
        s18 = 0x14;
        if (func_L01_004561B8(moby) != 0) {
            moby[0xBC] = 0;
            s18 = 0xA;
        }
        if (moby[0xBC] == 0) {
            if (func_L01_00335C58(actor, actor_data, settings, class_table, s18) == 0) {
                func_L01_00335EC0(moby, *(s32 *)(settings + 0x78));
                moby[0xBC] = 1;
            }
        } else if (moby[0xBC] == 1) {
            if (*(s32 *)(class_table + 0x14) != 0) (*(VtCall_003326A8 *)(class_table + 0x14))(actor, 0, (s18 * 5 + 2) / 6);
            func_L01_0045A9F0(actor);
            if (func_L01_00335EF8(moby) != 0 || vars[0x5D] != 0) {
                s21 = 1;
                moby[0xBC] = 2;
                vars[0x5D] = s21;
            }
        } else {
            s21 = 1;
        }
        if ((s8)vars[0x5C] == -1) goto tail;
        if (s21 == 0) goto tail;
        { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } goto tail; }
    case 16:
        if (*(s32 *)(class_table + 0x6C) != 0 && (*(VtPred_003326A8 *)(class_table + 0x6C))(actor) != 0 && vars[0x5D] == 0) goto tail;
        s21 = 0;
        s18 = 0x14;
        if (func_L01_004561B8(moby) != 0) {
            moby[0xBC] = 0;
            s18 = 0xA;
        }
        if (moby[0xBC] == 0) {
            u8 *cfg2 = *(u8 **)(*(u8 **)(moby + 0xB8) + 0x68);
            if (func_L01_00335C58(actor, actor_data, cfg2[0x8F] == 0 ? settings : cfg2, class_table, s18) == 0) moby[0xBC] = 1;
        } else if (moby[0xBC] == 1) {
            if (*(s32 *)(class_table + 0x10) != 0) (*(VtCall_003326A8 *)(class_table + 0x10))(actor, 1, (s18 * 5 + 2) / 6);
            func_L01_0045A9F0(actor);
            if (vars[0x5D] != 0) {
                s21 = 1;
                moby[0xBC] = 2;
            }
        } else {
            s21 = 1;
        }
        if ((s8)vars[0x5C] == -1) goto tail;
        if (s21 == 0) goto tail;
        { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } goto tail; }
    case 17:
        if (*(s32 *)(class_table + 0x6C) != 0 && (*(VtPred_003326A8 *)(class_table + 0x6C))(actor) != 0 && vars[0x5D] == 0) goto tail;
        s21 = 0;
        check_triggers = 0;
        if (func_L01_004561B8(moby) != 0) {
            *(s32 *)(vars + 0x6C) = 0;
            moby[0xBC] = 0;
        } else if (vars[0x78] == 0) {
            moby[0xBC] = 2;
        }
        st = moby[0xBC];
        if (st == 0) {
            if (*(s32 *)(class_table + 0x8) != 0) (*(VtCall_003326A8 *)(class_table + 0x8))(actor, 0, 2);
            if (*(s32 *)(vars + 0x6C) != 0) {
                if (func_0038CAD0(vars + 0x6C) != 0) moby[0xBC] = 1;
            }
            *(V4_003326A8 *)(actor + 0x10) = *(V4_003326A8 *)(moby + 0x10);
            check_triggers = 1;
        } else {
        s18 = 1;
        if (st == s18) {
            do { *(s32 *)(actor_data + 0x1C8) |= 1; } while (0);
            if (*(s32 *)(class_table + 0x24) != 0) (*(VtCall_003326A8 *)(class_table + 0x24))(actor, 0, 8);
            heading.x = func_0038D098(*(f32 *)(actor_data + 0x484));
            heading.y = func_0038D0B0(*(f32 *)(actor_data + 0x484));
            heading.z = 0.0f;
            func_0038CE20(&goal, &heading, 10.0f);
            vec_add_ab(&goal, &goal, actor + 0x10);
            func_L01_0045A898(actor, &goal, *(f32 *)(actor_data + 0x484));
            distance = heading.x * *(f32 *)(actor + 0x10) + heading.y * *(f32 *)(actor + 0x14);
            if (*(f32 *)(actor_data + 0x480) < distance) {
                if (15.0f < *(f32 *)(actor + 0x18) - *(f32 *)(actor_data + 0x220)) moby[0xBC] = 2;
            }
        } else if (st == 2) {
            if (*(s32 *)(class_table + 0x48) != 0) (*(VtCall_003326A8 *)(class_table + 0x48))(actor, 1, 2);
            if (vars[0x5D] != 0) {
                *(s32 *)(vars + 0x6C) = 0;
                moby[0xBC] = 3;
            }
        } else if (st == 3) {
            if (*(s32 *)(class_table + 0x4C) != 0) (*(VtCall_003326A8 *)(class_table + 0x4C))(actor, 0, 2);
            if (*(s32 *)(vars + 0x6C) != 0 && func_0038CAD0(vars + 0x6C) != 0) {
                moby[0xBC] = 4;
            } else if (*(f32 *)(actor + 0x18) - *(f32 *)(actor_data + 0x220) < 24.0f) {
                *(s32 *)(vars + 0x6C) = func_00382498(1, 10);
            }
        } else if (st == 4) {
            if (*(s32 *)(class_table + 0x50) != 0) (*(VtCall_003326A8 *)(class_table + 0x50))(actor, 1, 2);
            if (vars[0x5D] != 0) moby[0xBC] = 5;
        } else if (st == 5) {
            if (*(s32 *)(class_table + 0x54) != 0) (*(VtCall_003326A8 *)(class_table + 0x54))(actor, 0, 2);
            if (*(f32 *)(actor + 0x18) - *(f32 *)(actor_data + 0x220) < 0.5f) moby[0xBC] = 6;
        } else if (st == 6) {
            if (*(s32 *)(class_table + 0x58) != 0) (*(VtCall_003326A8 *)(class_table + 0x58))(actor, 1, 2);
            if (vars[0x5D]) s21 = s18;
        }
        }
        if (s21 != 0) func_L01_0032A0C8(handler, moby, 7);
        else func_L01_0032A118(handler, moby, 7);
        { if ((s8)vars[0x5C] != -1) { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } } goto tail; }
    case 18:
        if (*(s32 *)(class_table + 0x6C) != 0 && (*(VtPred_003326A8 *)(class_table + 0x6C))(actor) != 0 && vars[0x5D] == 0) goto tail;
        if (func_L01_004561B8(moby) != 0) {
            if (*(s32 *)(settings + 0x64) != -1 || *(s32 *)(settings + 0x60) != *(s32 *)(settings + 0x64)) moby[0xBC] = 0;
            else moby[0xBC] = 1;
        }
        if (moby[0xBC] == 0) {
            if (func_L01_00335C58(actor, actor_data, settings, class_table, 0xA) == 0) moby[0xBC] = 1;
        } else if (moby[0xBC] == 1) {
            if (*(s32 *)(class_table + 0x44) != 0) (*(VtCall_003326A8 *)(class_table + 0x44))(actor, 1, 8);
        }
        if ((s8)vars[0x5C] == -1) goto tail;
        if (moby[0xBC] != 1) { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } goto tail; }
        if (vars[0x5D] == 0) goto tail;
        { if (func_0038CAD0(vars + 0x7C) != 0) { func_L01_00333F18(moby); check_triggers = 0; } goto tail; }
    case 19:
        if (func_L01_004561B8(moby) != 0) (*(VtCall_003326A8 *)(class_table + 0x7C))(actor, 0, 8);
        if ((s8)vars[0x5C] == -1) goto tail;
        if (func_0038CAD0(vars + 0x7C) == 0) goto tail;
        if (vars[0x5D] != 0) goto a88;
        (*(VtCall_003326A8 *)(class_table + 0x7C))(actor, 1, 8);
        goto tail;
    case 20:
        if (func_L01_004561B8(moby) != 0) (*(VtCall_003326A8 *)(class_table + 0x80))(actor, 0, 8);
        if ((s8)vars[0x5C] == -1) goto tail;
        if (func_0038CAD0(vars + 0x7C) == 0) goto tail;
        if (vars[0x5D] != 0) goto a88;
        (*(VtCall_003326A8 *)(class_table + 0x80))(actor, 1, 8);
        goto tail;
    case 21:
        if (func_L01_004561B8(moby) != 0) (*(VtCall_003326A8 *)(class_table + 0x84))(actor, 0, 8);
        if (*(s32 *)(vars + 0x40) == 0x1AE6) func_L01_00334250(moby, vars, actor, actor_data, handler, settings, class_table);
        if ((s8)vars[0x5C] == -1) goto tail;
        if (func_0038CAD0(vars + 0x7C) == 0) goto tail;
        if (vars[0x5D] != 0) goto a88;
        (*(VtCall_003326A8 *)(class_table + 0x84))(actor, 1, 8);
        goto tail;
    a88:
        func_L01_00333F18(moby);
        check_triggers = 0;
        goto tail;
    case 27:
        if (*(s32 *)(class_table + 0x6C) != 0 && (*(VtPred_003326A8 *)(class_table + 0x6C))(actor) != 0 && vars[0x5D] == 0) goto tail;
        check_triggers = 0;
        if (func_L01_00335C58(actor, actor_data, settings, class_table, 8) == 0) func_L01_0032A0C8(handler, moby, 7);
        else func_L01_0032A118(handler, moby, 7);
        if ((s8)vars[0x5C] == -1) goto tail;
        if (func_0038CAD0(vars + 0x7C) == 0) goto tail;
        func_L01_00333F18(moby);
        goto tail;
    case 28:
        if (*(s32 *)(class_table + 0x6C) != 0 && (*(VtPred_003326A8 *)(class_table + 0x6C))(actor) != 0 && vars[0x5D] == 0) goto tail;
        if (func_L01_004561B8(moby) != 0) {
            if (*(s32 *)(settings + 0x64) != -1) moby[0xBC] = 0;
            else if (*(s32 *)(settings + 0x60) != *(s32 *)(settings + 0x64)) moby[0xBC] = 0;
            else moby[0xBC] = 1;
        }
        if (moby[0xBC] == 0) {
            if (func_L01_00335C58(actor, actor_data, settings, class_table, 0xA) == 0) moby[0xBC] = 1;
        } else if (moby[0xBC] == 1) {
            if (*(s32 *)(class_table + 0x18) != 0) (*(VtCall_003326A8 *)(class_table + 0x18))(actor, 1, 8);
        }
        if ((s8)vars[0x5C] == -1) goto tail;
        if (moby[0xBC] == 1 && vars[0x5D] == 0) goto tail;
        if (func_0038CAD0(vars + 0x7C) == 0) goto tail;
        func_L01_00333F18(moby); check_triggers = 0;
        goto tail;
    }
tail:
    /* +0x95 tracks the queued voice line: 1 waiting to start, 2 playing. */
    switch (moby[0x95]) {
    case 1:
        if (D_001CCFD0.f6C == 0 && D_001CCFD0.f24 == -1 && D_001CCFD0.f94 == 0) {
            func_003A2B68(*(s32 *)(vars + 0x70) + 0x7D0, moby);
        }
        if (D_001CCFD0.f76 == 0 && D_001CCFD0.f9E == 3 && D_001CCFD0.f98 < 0x1B58) {
            func_003A1798();
            moby[0x95] = 2;
        }
        break;
    case 2:
        if (D_001CCFD0.f6C == 0 && D_001CCFD0.f24 == -1 && D_001CCFD0.f94 == 0) {
            moby[0x95] = 0;
        }
        break;
    }
    if (actor != 0) {
        if (settings != 0 && settings[0x92] != 0) func_L01_00456BD0(actor, 1);
    }
    if (check_triggers != 0) func_L01_00334868(moby, vars, actor, actor_data, handler, settings, class_table);
    if (actor != 0) *(V4_003326A8 *)(moby + 0x10) = *(V4_003326A8 *)(actor + 0x10);
}
/* localdecomp:end func_L01_003326A8 */

/* localdecomp:start func_L01_00333D80 */
extern u8 *D_L01_001E001C;
/* Sets up a controller moby over its first two states: clears its variables, then spawns its
   actor and links it to the handler moby. Returns 1 while setting up and 0 once done. */
s32 func_L01_00333D80(u8 *moby)
{
    extern void func_L01_003362B0(u8 *,s32);
    extern void func_L01_004450F0(u8 *,s32,s32);
    extern Vt00335B98 *func_L01_0043B568(s32,s32,s32);
    extern void func_L01_00329F00(u8 *,u8 *);
    u8 *vars;
    u8 *class_table;
    u8 *actor;
    u8 *handler;
    if (moby[0x20]==0) {
        u8 *init;
        init=*(u8 **)(moby+0x68);
        *(u8 **)(init+0x2C)=init+0x30;
        *(s32 *)(init+0x50)=-1;
        *(s32 *)(init+0x60)=0;
        *(s32 *)(init+0x64)=0;
        *(s32 *)(init+0x68)=0;
        *(s32 *)(init+0x54)=0;
        *(s32 *)(init+0x58)=0;
        ((s8 *)init)[0x5C]=-1;
        init[0x5D]=0;
        init[0x5E]=0;
        init[0x5F]=0;
        if (*(s32 *)(init+0x30)>0) {
            *(s32 *)(init+0x30)=-1;
            init[0x3E]=3;
            func_L01_003362B0(moby,0);
        } else {
            func_L01_004450F0(moby,1,-1);
        }
        return 1;
    } else if (moby[0x20]==1) {
        u8 *base;
        vars=*(u8 **)(moby+0x68);
        class_table=(u8 *)func_L01_0043B568(*(s32 *)(vars+0x40),4,156);
        *(u8 **)(moby+0xB8)=D_L01_001E001C+(*(s32 *)(vars+0x44)<<8);
        actor=(*(u8 *(**)(u8 *))class_table)(moby);
        base=D_L01_001E001C;
        *(s32 *)(vars+0x50)=(actor-base)>>8;
        func_L01_00329F00(base+(*(s32 *)(vars+0x44)<<8),moby);
        *(s32 *)(vars+0x4C)=-1;
        handler=*(u8 **)(moby+0xB8);
        if (handler!=0 && actor!=0) {
            u8 *settings=*(u8 **)(handler+0x68);
            if (settings[0x90]!=0 && *(void (**)(u8 *))(class_table+0x90)!=0) {
                (*(void (**)(u8 *))(class_table+0x90))(actor);
            }
            *(u16 *)(vars+0x7A)=*(u16 *)((*(u8 *(**)(u8 *))(class_table+0x94))(actor)+0x34);
        }
        func_L01_004450F0(moby,2,-1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00333D80 */
