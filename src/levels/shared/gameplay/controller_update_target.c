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

/* declared by earlier blocks of L01_003326A8.c, which this file was cut from */
extern u8 *D_L01_001E001C;


/* localdecomp:start func_L01_00334188 */
extern u8 D_0014275B[];
extern s32 D_001D545C;
extern f32 D_L01_001DAA30;
extern f32 D_L01_001DAA38;
extern f32 D_L01_002F1510[];
extern f32 D_L01_002F16F0[];

/* Scales two order fields for the current level, capping the second at 255. A first value of -1
   leaves both copies of that field unchanged, and level 7 has alternate multipliers. */
void func_L01_00334188(u8 *orders, u8 *actor_data) {
    s32 scaled_byte;
    s32 scaled;
    s32 level = D_001D545C;

    if (*(s8 *)(orders + 0x8e) != -1) {
        scaled = (s32)((f32)*(s8 *)(orders + 0x8e) *
                  (level == 7 && D_0014275B[0] ? D_L01_001DAA30 : D_L01_002F1510[level]));
        *(s16 *)(actor_data + 0x34) = scaled;
        *(f32 *)(actor_data + 0x30) = *(s8 *)(orders + 0x8e);
    }
    level = D_001D545C;
    scaled_byte = (s32)(*(f32 *)(orders + 0x80) *
              (level == 7 && D_0014275B[0] ? D_L01_001DAA38 : D_L01_002F16F0[level]));
    if (scaled_byte > 255)
        scaled_byte = 255;
    actor_data[0x44] = scaled_byte;
}
/* localdecomp:end func_L01_00334188 */

/* localdecomp:start func_L01_00334250 */

extern void func_L01_00456C98(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_0038CAD0(u8 *);
extern s32 func_00382498(s32, s32);

/* Updates the actor's target search, with the orders' first area and radius while the alert
   timer (vars +0x64) is zero and the second pair otherwise. Returns 1 when a target is found
   (restarting the timer), 2 while the timer still runs without one, else 0. */
s32 func_L01_00334250(u8 *controller, u8 *vars, u8 *actor, u8 *actor_data, s32 orders_moby, u8 *orders) {
    if (*(s32 *)(vars + 100) == 0) {
        func_L01_00456C98(actor, *(s32 *)(orders + 80), 0, 0, 1, 1, 3, 0, orders[156] != 0, 0, *(f32 *)(orders + 84), 10.0f, 1.0f);
    } else {
        func_L01_00456C98(actor, *(s32 *)(orders + 88), 0, 0, 1, 1, 3, 0, orders[156] != 0, 0, *(f32 *)(orders + 92), 10.0f, 1.0f);
    }
    if (*(s16 *)(actor_data + 196) != 1) {
        return func_0038CAD0(vars + 100) ? 0 : 2;
    }
    *(s32 *)(vars + 100) = func_00382498(300, 480);
    *(s128 *)(actor_data + 1184) = *(s128 *)(actor_data + 176);
    return 1;
}
/* localdecomp:end func_L01_00334250 */

/* localdecomp:start func_L01_00334358 */
#include "vu0.h"
/* PROVISIONAL, VU0 j-constraint form: the two hitdelta sequences interleave an addiu with the VU0 ops. */
typedef struct {
    u8 p0[0x198]; f32 height; u8 p19c[0x3f0-0x19c];
    vu0_v4 waypoint, goal, spare, best;
    u8 p1c0[4]; f32 best_distance; u8 p1c8[8]; s32 goal_moby;
} State_0035CC10;
typedef struct { u8 p0[0x10]; vu0_v4 pos; u8 p20[0x48]; State_0035CC10 *state; } Moby_0035CC10;
typedef struct { u8 p0[0x18]; s32 handle; u8 p1c[4]; vu0_v4 pos; } Hit_0035CC10;
extern Hit_0035CC10 D_L01_001EAA00;
typedef struct { u8 p0[0xD0]; vu0_v4 pos; u8 pE0[0x25C0-0xE0]; s32 handle; } Hero_0035CC10;
extern Hero_0035CC10 D_001A4BE0_00334358;
extern vu0_v4 D_L01_001EAA20;
/* Picks the point the actor should walk to (data +0x3F0) to reach its goal (+0x400). If the line
   to the goal is blocked by something else, it sweeps 10 to 100 degrees to both sides and takes
   the first clear point at the goal's distance, at least min_length away; meanwhile it remembers
   in +0x420 the far hit point of a blocked line. */
void func_L01_00334358(Moby_0035CC10 *actor, State_0035CC10 *actor_data, f32 min_length) {
    extern void *func_00382348(s32);
    extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038CED8(void *);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038CF38(void *, void *);

    vu0_v4 from, to, test, delta, hitdelta;
    u8 *goal_record;
    f32 swing_deg, heading, length, swing_rad, distance, hit_to_goal;
    *(vu0_q *)&actor_data->waypoint = *(vu0_q *)&actor_data->goal;
    *(vu0_q *)&from = *(vu0_q *)&actor->pos;
    *(vu0_q *)&to = *(vu0_q *)&actor_data->goal;
    from.z += actor_data->height;
    to.z += actor_data->height;
    goal_record = func_00382348(actor_data->goal_moby);
    if (actor_data->goal_moby == D_001A4BE0_00334358.handle) {
        *(vu0_q *)&to = *(vu0_q *)&D_001A4BE0_00334358.pos;
    } else if (goal_record) {
        to.z += *(f32 *)(goal_record + 0x10);
    }
    if (!func_003D3CB0(&from, &to, 0x10, actor, 0)) return;
    if (D_L01_001EAA00.handle && D_L01_001EAA00.handle == actor_data->goal_moby) return;
    for (swing_deg = 10.0f; swing_deg <= 100.0f; swing_deg += 10.0f) {
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(delta) : "m"(to), "m"(from) : "vf1", "vf2");
        heading = func_0038D160(delta.x, delta.y);
        length = func_0038CED8(&delta);
        if (length < min_length) length = min_length;
        swing_rad = (swing_deg * 0.017453292f);
        test.x = func_0038D098(func_0038DAB8(swing_rad, heading)) * length;
        test.y = func_0038D0B0(func_0038DAB8(swing_rad, heading)) * length;
        test.z = 0.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(test) : "m"(from), "m"(test) : "vf1", "vf2");
        if (test.x < 0.0f) test.x = 0.5f;
        if (test.y < 0.0f) test.y = 0.5f;
        if (test.z < 0.0f) test.z = 0.5f;
        if (!func_003D3CB0(&from, &test, 0x10, actor, 0)) {
            *(vu0_q *)&actor_data->waypoint = *(vu0_q *)&test;
            return;
        }
        if (D_L01_001EAA00.handle && D_L01_001EAA00.handle == actor_data->goal_moby)
            *(vu0_q *)&actor_data->waypoint = *(vu0_q *)&test;
        {
            vu0_q hq1, hq2, hqr;
            __asm__("lqc2 %0, %1" : "=j"(hq1) : "m"(actor->pos));
            __asm__("lqc2 %0, %1" : "=j"(hq2) : "m"(D_L01_001EAA20));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(hqr) : "j"(hq1), "j"(hq2));
            __asm__("sqc2 %1, %0" : "=m"(hitdelta) : "j"(hqr));
        }
        distance = func_0038CED8(&hitdelta);
        if (actor_data->best_distance < distance && swing_deg < 60.0f) {
            hit_to_goal = func_0038CF38(&D_L01_001EAA20, &actor_data->goal);
            if (hit_to_goal < func_0038CF38(&actor_data->best, &actor_data->goal)) {
                actor_data->best_distance = distance;
                *(vu0_q *)&actor_data->best = *(vu0_q *)&D_L01_001EAA20;
            }
        }
        swing_rad = -(swing_deg * 0.017453292f);
        test.x = func_0038D098(func_0038DAB8(swing_rad, heading)) * length;
        test.y = func_0038D0B0(func_0038DAB8(swing_rad, heading)) * length;
        test.z = 0.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(test) : "m"(from), "m"(test) : "vf1", "vf2");
        if (test.x < 0.0f) test.x = 0.5f;
        if (test.y < 0.0f) test.y = 0.5f;
        if (test.z < 0.0f) test.z = 0.5f;
        if (!func_003D3CB0(&from, &test, 0x10, actor, 0)) {
            *(vu0_q *)&actor_data->waypoint = *(vu0_q *)&test;
            return;
        }
        if (D_L01_001EAA00.handle && D_L01_001EAA00.handle == actor_data->goal_moby)
            *(vu0_q *)&actor_data->waypoint = *(vu0_q *)&test;
        {
            vu0_q hq1, hq2, hqr;
            __asm__("lqc2 %0, %1" : "=j"(hq1) : "m"(actor->pos));
            __asm__("lqc2 %0, %1" : "=j"(hq2) : "m"(D_L01_001EAA20));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(hqr) : "j"(hq1), "j"(hq2));
            __asm__("sqc2 %1, %0" : "=m"(hitdelta) : "j"(hqr));
        }
        distance = func_0038CED8(&hitdelta);
        if (actor_data->best_distance < distance && swing_deg < 60.0f) {
            actor_data->best_distance = distance;
            *(vu0_q *)&actor_data->best = *(vu0_q *)&D_L01_001EAA20;
        }
    }
}
/* localdecomp:end func_L01_00334358 */

/* localdecomp:start func_L01_003347C0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_3347C0;

extern s32 func_003D3CB0(void *from, void *to, s32 mask, void *skip, s32 t0);
extern void *D_L01_001EAA18[];

/* Checks the direct way to the goal (data +0x400) from just above the actor's position, both
   raised by data +0x198. When nothing is in the way, or only the goal moby (+0x440), the
   waypoint (+0x3F0) and +0x410 take the goal. */
void func_L01_003347C0(u8 *actor, u8 *actor_data)
{
    Vec_3347C0 from;
    Vec_3347C0 to;

    from = *(Vec_3347C0 *)(actor + 0x10);
    to = *(Vec_3347C0 *)(actor_data + 0x400);
    from.z = from.z + 0.1f + *(f32 *)(actor_data + 0x198);
    to.z = to.z + *(f32 *)(actor_data + 0x198);
    if (func_003D3CB0(&from, &to, 16, actor, 0) == 0 ||
        (D_L01_001EAA18[0] != 0 && D_L01_001EAA18[0] == *(void **)(actor_data + 0x440))) {
        *(u128_t *)(actor_data + 0x3F0) = *(u128_t *)(actor_data + 0x400);
        *(u128_t *)(actor_data + 0x410) = *(u128_t *)(actor_data + 0x400);
    }
}
/* localdecomp:end func_L01_003347C0 */

LINKER_REMNANT("asm/levels", func_L01_00334860);

/* localdecomp:start func_L01_00334868 */
extern f32 func_0038CF38(void *, void *);
extern u8 *D_L01_001E0100;
extern u16 *D_L01_0021DE20[];
extern s32 D_L01_001E0058;
extern u8 *D_001A71A0[];
extern u8 *D_L01_001DFC48;
extern s32 D_L01_001D6774;
extern u8 *D_L01_001EFFE8[];
extern s32 D_L01_001F01E8[];
extern u32 D_00142BA0[];
extern u8 D_001BBC40[][16];
extern void func_L01_0032A0C8(u8 *, u8 *, s32);
extern void func_L01_0032A118(u8 *, u8 *, s32);
extern s32 func_L01_00456500(void *, s32);
extern void func_L01_00456270(s32);
extern s32 func_L01_00456B40(u8 *, u8 *, f32, f32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern s32 func_L01_00456250(u8 *);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_00333F18(u8 *);

/* Evaluates the orders' conditions (bytes at orders +0x30 to +0x3B) and signals the linked mobys
   for each as met or not met: reference point reached, targets in an area or radius, class
   predicate, arrival, group wiped out, action finished, trigger, flags and visibility. Then
   applies a pending order; returns 1 without checking anything while one is already pending. */
s32 func_L01_00334868(u8 *controller, u8 *vars, u8 *actor, u8 *actor_data, u8 *orders_moby, u8 *orders, u8 *actor_vtable)
{
    s8 *conds;
    s32 hit;
    u8 *reference;
    u8 *target;

    if (*(s8 *)(vars + 0x5C) != -1) {
        return 1;
    }
    conds = (s8 *)(orders + 0x30);
    if (conds[0] != 0) {
        hit = 0;
        if (*(s32 *)(orders + 0x4C) == -1) {
            if (*(s32 *)(orders + 0x48) != -1) {
                reference = D_L01_001E001C + (*(s32 *)(orders + 0x48) << 8);
            } else {
                reference = D_001A71A0[0];
            }
            if (*(s32 *)(orders + 0x40) != -1) {
                hit = func_L01_00456500(reference + 0x10, *(s32 *)(orders + 0x40)) != 0;
            } else if (0.0f < *(f32 *)(orders + 0x44)) {
                if (func_0038CF38(actor + 0x10, reference + 0x10) < *(f32 *)(orders + 0x44)) {
                    hit = 1;
                }
            }
        } else {
            u16 *p = D_L01_0021DE20[*(s32 *)(orders + 0x4C)];
            while ((*(s32 *)(orders + 0x4C) & 0xFF) != 0xFF && *(s32 *)(orders + 0x4C) <= D_L01_001E0058 && p != 0 &&
                   ((s16)p[-1] >= 0 || p == D_L01_0021DE20[*(s32 *)(orders + 0x4C)])) {
                reference = D_L01_001E001C + ((p[0] & 0x7FFF) << 8);
                if (reference == 0) {
                    break;
                }
                if (*(s32 *)(orders + 0x40) != -1 && func_L01_00456500(reference + 0x10, *(s32 *)(orders + 0x40)) != 0) {
                    break;
                }
                if (0.0f < *(f32 *)(orders + 0x44) && func_0038CF38(actor + 0x10, reference + 0x10) < *(f32 *)(orders + 0x44)) {
                    break;
                }
                p++;
            }
        }
        if (hit) {
            func_L01_0032A0C8(orders_moby, controller, 0);
        } else {
            func_L01_0032A118(orders_moby, controller, 0);
        }
    }
    if (conds[1] != 0) {
        target = 0;
        if (*(s32 *)(orders + 0x50) != -1) {
            u8 *e;
            s32 n;
            s32 j;
            func_L01_00456270(*(s32 *)(orders + 0x50));
            e = D_L01_001DFC48 + *(s32 *)(orders + 0x50) * 0xE0;
            n = e[4];
            for (j = 0; j < n; j++, e += 8) {
                if (e[5] == 3 && *(u8 **)e != 0 && (*(u8 **)e)[0x20] != 0xFE && (*(u8 **)e)[0x20] != 0xFD) {
                    target = *(u8 **)e;
                    break;
                }
            }
        } else if (0.0f < *(f32 *)(orders + 0x54)) {
            s32 i;
            for (i = 0; i < D_L01_001D6774; i++) {
                target = D_L01_001EFFE8[i];
                if (D_L01_001F01E8[i] == 3 && func_L01_00456B40(target, actor + 0x10, *(f32 *)(orders + 0x54), 10.0f) &&
                    target != 0 && target[0x20] != 0xFE && target[0x20] != 0xFD) {
                    break;
                }
                target = 0;
            }
        }
        if (target) {
            func_L01_0032A0C8(orders_moby, controller, 1);
        } else {
            func_L01_0032A118(orders_moby, controller, 1);
        }
    }
    if (conds[2] != 0) {
        target = 0;
        if (*(s32 *)(orders + 0x58) != -1) {
            u8 *e;
            s32 n;
            s32 j;
            func_L01_00456270(*(s32 *)(orders + 0x58));
            e = D_L01_001DFC48 + *(s32 *)(orders + 0x58) * 0xE0;
            n = e[4];
            for (j = 0; j < n; j++, e += 8) {
                if (e[5] == 3 && *(u8 **)e != 0 && (*(u8 **)e)[0x20] != 0xFE && (*(u8 **)e)[0x20] != 0xFD) {
                    target = *(u8 **)e;
                    break;
                }
            }
        } else if (0.0f < *(f32 *)(orders + 0x5C)) {
            s32 i;
            for (i = 0; i < D_L01_001D6774; i++) {
                target = D_L01_001EFFE8[i];
                if (D_L01_001F01E8[i] == 3 && func_L01_00456B40(target, actor + 0x10, *(f32 *)(orders + 0x5C), 10.0f) &&
                    target != 0 && target[0x20] != 0xFE && target[0x20] != 0xFD) {
                    break;
                }
                target = 0;
            }
        }
        if (target) {
            func_L01_0032A0C8(orders_moby, controller, 2);
        } else {
            func_L01_0032A118(orders_moby, controller, 2);
        }
    }
    if (conds[3] != 0) {
        s32 (*fn)(u8 *) = *(s32 (**)(u8 *))(actor_vtable + 0x6C);
        if (fn != 0 && fn(actor) != 0) {
            func_L01_0032A0C8(orders_moby, controller, 3);
        } else {
            func_L01_0032A118(orders_moby, controller, 3);
        }
    }
    if (conds[4] != 0) {
        s32 arrived = 0;
        if (*(s32 *)(orders + 0x64) != -1 && orders[0x10] != 2 && orders[0x11] != 2) {
            if (func_0038CF38(actor + 0x10, D_L01_001E0100 + (*(s32 *)(orders + 0x64) << 7) + 0x30) < 2.0f) {
                arrived = 1;
            }
        } else if (*(s32 *)(orders + 0x60) != -1 && orders[0x10] != 2 && orders[0x11] != 2) {
            if (func_0038CF38(actor + 0x10, D_L01_001E001C + (*(s32 *)(orders + 0x60) << 8) + 0x10) < 5.0f) {
                arrived = 1;
            }
        } else if (*(s32 *)(orders + 0x6C) != -1 && orders[0x99] == 0) {
            arrived = vars[0x5E] != 0;
        }
        if (arrived) {
            func_L01_0032A0C8(orders_moby, controller, 4);
        } else {
            func_L01_0032A118(orders_moby, controller, 4);
        }
    }
    if (conds[5] != 0) {
        if (*(s32 *)(orders + 0x68) != -1 && func_L01_00445AD0(*(s32 *)(orders + 0x68), -1, 0) == 0) {
            func_L01_0032A0C8(orders_moby, controller, 5);
        } else {
            func_L01_0032A118(orders_moby, controller, 5);
        }
    }
    if (conds[7] != 0) {
        if (vars[0x5D] != 0) {
            func_L01_0032A0C8(orders_moby, controller, 7);
        } else {
            func_L01_0032A118(orders_moby, controller, 7);
        }
    }
    if (conds[8] != 0) {
        s32 triggered = 0;
        if (*(s32 *)(orders + 0x60) != -1) {
            triggered = func_L01_00456250(D_L01_001E001C + (*(s32 *)(orders + 0x60) << 8)) != 0;
        } else if (*(s32 *)(orders + 0x48) != -1) {
            triggered = func_L01_00456250(D_L01_001E001C + (*(s32 *)(orders + 0x48) << 8)) != 0;
        }
        if (triggered) {
            func_L01_0032A0C8(orders_moby, controller, 8);
        } else {
            func_L01_0032A118(orders_moby, controller, 8);
        }
    }
    if (conds[9] != 0 && *(s32 *)(orders + 0x60) != -1) {
        s32 (**v)(u8 *) = (s32 (**)(u8 *))func_L01_0043B568(0xF6E, 0, 4);
        u32 id;
        if (v != 0 && (id = (*v)(D_L01_001E001C + (*(s32 *)(orders + 0x60) << 8)),
                       D_00142BA0[id >> 2] & (1 << (id & 0x1F)))) {
            func_L01_0032A0C8(orders_moby, controller, 9);
        } else {
            func_L01_0032A118(orders_moby, controller, 9);
        }
    }
    if (conds[10] != 0 && *(s32 *)(orders + 0x74) != -1) {
        if (D_001BBC40[D_001D545C][*(s32 *)(orders + 0x74)] & 0x80) {
            func_L01_0032A0C8(orders_moby, controller, 10);
        } else {
            func_L01_0032A118(orders_moby, controller, 10);
        }
    }
    if (conds[11] != 0) {
        if (actor[0x31] != 0) {
            func_L01_0032A0C8(orders_moby, controller, 11);
        } else {
            func_L01_0032A118(orders_moby, controller, 11);
        }
    }
    if (controller[0x20] == 0x19) {
        if (func_L01_004561B8(controller) == 0) {
            func_L01_0032A0C8(orders_moby, controller, 7);
        } else {
            func_L01_0032A118(orders_moby, controller, 7);
        }
        if (*(s8 *)(vars + 0x5C) != -1) {
            func_L01_00333F18(controller);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00334868 */

/* localdecomp:start func_L01_00335150 */

extern s32 *D_L01_0021F6C0[];
extern u8 *D_L01_001E0100;
extern u8 *D_L01_001E001C;
extern f32 func_0038CF38(void *, void *);
extern void func_L01_0045C150(void *, void *, s32, s32);
extern void func_L01_004591B8(void *, void *, void *);
extern void func_L01_00459188(void *, void *, void *);

/* Starts the orders' movement: points the actor's walker along the path at orders +0x6C towards
   whichever end is farther, and unless orders +0x10/+0x11 is 2 sets the navigation goal to the
   orders' cuboid (+0x64) or moby (+0x60). Clears the controller's sub-state and returns 0. */
s32 func_L01_00335150(u8 *controller, s32 vars, u8 *actor, u8 *actor_data, s32 orders_moby, u8 *orders)
{
    s32 *path;
    f32 first_dist;
    u128_t point;

    if (*(s32 *)(orders + 108) != -1 && orders[153] == 0) {
        path = D_L01_0021F6C0[*(s32 *)(orders + 108)];
        first_dist = func_0038CF38(actor + 16, path + 4);
        if (func_0038CF38(actor + 16, path + path[0] * 4) < first_dist) {
            func_L01_0045C150(actor, path, 0, 0);
        } else {
            func_L01_0045C150(actor, path, path[0] - 1, 0);
        }
    }
    if (orders[16] != 2 && orders[17] != 2) {
        if (*(s32 *)(orders + 100) != -1) {
            point = *(u128_t *)(&D_L01_001E0100[*(s32 *)(orders + 100) << 7] + 48);
            func_L01_004591B8(actor, &point, actor_data + 1008);
        } else if (*(s32 *)(orders + 96) != -1) {
            func_L01_00459188(actor, D_L01_001E001C + *(s32 *)(orders + 96) * 256, actor_data + 1008);
        }
    }
    controller[188] = 0;
    return 0;
}
/* localdecomp:end func_L01_00335150 */

/* localdecomp:start func_L01_003352B8 */

extern void func_L01_00334358(void *, void *, f32);

/* Starts chasing the actor's current target (data +0xC0): makes it the goal moby, copies its
   position to the goal and waypoint fields, picks a waypoint and remembers where the actor
   started. */
s32 func_L01_003352B8(void *controller, u8 *vars, u8 *actor, u8 *actor_data) {
    u8 *target = *(u8 **)(actor_data + 0xC0);

    *(u8 **)(actor_data + 0x440) = target;
    *(u128_t *)(actor_data + 0x400) = *(u128_t *)(target + 0x10);
    *(u128_t *)(actor_data + 0x3F0) = *(u128_t *)(target + 0x10);
    *(u128_t *)(actor_data + 0x410) = *(u128_t *)(target + 0x10);
    func_L01_00334358(actor, actor_data, 12.0f);
    *(u128_t *)(vars + 0x80) = *(u128_t *)(actor + 0x10);
    *(u128_t *)(actor_data + 0x4A0) = *(u128_t *)(actor_data + 0x400);
    return 0;
}
/* localdecomp:end func_L01_003352B8 */

/* localdecomp:start func_L01_00335338 */
extern s32 *D_L01_0021F6C0[];
extern f32 func_0038CF38(void *, void *);
extern void func_L01_0045C150(void *, void *, s32, s32);

/* Starts a patrol: points the actor's walker along the orders' path (if any) towards whichever
   end is farther, and clears the controller's sub-state and the path-done flag (vars +0x5E).
   Returns 0. */
s32 func_L01_00335338(u8 *controller, u8 *vars, u8 *actor, s32 actor_data, s32 orders_moby, u8 *orders) {
    s32 path_index = *(s32 *)(orders + 108);
    if (path_index != -1) {
        s32 *path = D_L01_0021F6C0[path_index];
        f32 first_dist = func_0038CF38(actor + 16, path + 4);
        if (func_0038CF38(actor + 16, path + path[0] * 4) < first_dist) {
            func_L01_0045C150(actor, path, 0, 0);
        } else {
            func_L01_0045C150(actor, path, path[0] - 1, 0);
        }
    }
    controller[188] = 0;
    vars[94] = 0;
    return 0;
}
/* localdecomp:end func_L01_00335338 */
