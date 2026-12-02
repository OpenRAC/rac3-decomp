/* func_L01_0031E968 (homing shot update). PAL near miss, w11h (2026-12-02): 21 diff at all 34 places
 * (check.py, the file's flag line; 572 words = retail), from 572.
 * What fixed it:
 * - Frame: retail's homing vectors (0x120-0x170) and the damage record (0x120) share slots. gcc 2.95
 *   frees+combines a block's temp slots only when the block is the last statement of its parent block;
 *   so the vectors sit in a scoped block that is the last statement of `if (res > 0) {}` (with
 *   func_003A52A0(0,0,obj) inside it). An inline helper also frees them but its `normal` param became
 *   a callee-saved pseudo (worse).
 * - Separate counters for the homing loop (count/k/idx) and the damage loop (n/i); move radius and
 *   damage range are separate variables.
 * - `dot = func_0038CE68(b, normal);` as its own statement (nested call kept c's address in $s0, and
 *   it tipped vars/immune allocation: vars now $s5, immune $s6 like retail).
 * - One `if (func_0038CB00(&vars->timer) || (res > 0 && (r == 1 || r == 2))) hit = 1;` arm;
 *   `if (vars->big != 0) 0xA6 else 0x13`; `if (--vars->delay < 0) vars->delay = 0;`.
 * - Explosion: one call with plain D_L01_001DAFEC; scale = 0.6 / 1.2, then
 *   `if (alt && big) scale = 1.0f`. Retail's gp-relative copy of the load sits in a delay slot (reorg
 *   copied it from the call block, same as func_L01_0031DB70); no alias needed.
 * - Move field order start, end, options, velocity, hit, mode, ... (greedy order search).
 * - Level-local D_L01_001DC8C8 (the options record differs per level).
 * Left (21): (1) the 12-byte options copy: retail lui $v1 / ldl $v0, here lui $v0 / ldl $v1 (the block
 *   move's scratch regs vs the %hi pseudo); (2) factor0 chain: retail chain in $f1 and 1.2/1.5 in $f0,
 *   here the reverse (local-alloc priority: the chain qty outranks the 1.2 constant; source order,
 *   operand order, a factor temp and return types of the callees made no change); (3) sched2 puts
 *   `ori 0x8ef7` before `ori 0x7fff` (luid order of the split constant loads).
 */
#include "common.h"

/* localdecomp:start func_L01_0031E968 */
#include "vu0.h"
typedef int Q_0031E968 __attribute__((mode(TI)));
typedef struct { s32 w[3]; } Opt_0031E968;
typedef struct {
    Q_0031E968 start, end, velocity;
    u8 *hit;
    Opt_0031E968 *options;
    s32 mode;
    f32 radius, factor0, factor1;
    s32 flags, unknown;
    s32 out90, out94;
    s32 field98;
    s32 pad9C;
} Move_0031E968;
typedef struct {
    f32 dir[4];
    u8 *owner;
    u32 kind;
    u8 type, flag;
    u16 klass;
    f32 power;
    s32 enabled;
} Dmg_0031E968;
extern Opt_0031E968 D_L01_001DC8C8[];
typedef struct {
    Q_0031E968 velocity;
    f32 spin[4];
    s16 timer;
    s16 delay;
    s32 big;
    s32 effect;
    s32 alt;
} Vars_0031E968;
extern u8 *D_L01_001EEA80[];
extern f32 D_L01_001DC8A0, D_L01_001DC8AC, D_L01_001DC8B0, D_L01_001DC8BC, D_L01_001DC8C0;
__asm__(".extern D_L01_001DC8A0, 4");
__asm__(".extern D_L01_001DC8AC, 4");
__asm__(".extern D_L01_001DC8B0, 4");
__asm__(".extern D_L01_001DC8BC, 4");
__asm__(".extern D_L01_001DC8C0, 4");
void func_L01_0031E968(u8 *obj) {
    extern void func_003C5180(u8 *, f32 *, s32);
    extern s32 func_L01_004CB2D8(void);
    extern void func_L01_004CAB30(u8 *, u8 *);
    extern void func_L01_004C8688(s32, void *, s32);
    extern void func_L01_004C7D40(u8 *, void *, f32);
    extern s32 func_L01_004C7E70(Move_0031E968 *, s32);
    extern s32 func_L01_004CB018(s32);
    extern void func_0038D850(void *, void *, void *);
    extern s32 func_003D4D00(void *, s32, void *, void *, f32);
    extern s32 func_003C4B50(void *);
    extern f32 *func_00382348(void *);
    extern f32 func_0038CF00(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_0038CE68(void *, void *);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(f32 *, s32, f32);
    extern void func_0038CE90(float *, float *, float *);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern void func_003C4840(f32 *, u8 *, f32);
    extern s32 func_003A52A0(s32, s32, u8 *);
    extern s32 func_0038CB00(void *);
    extern void func_L01_0031B090(void *, s32, s32);
    extern void func_L01_004C8668(s32);
    extern void func_003C2880(Moby_0031BEF0 *);
    extern void func_L01_004471A8(u8 *, f32);
    f32 normal[4] __attribute__((aligned(16)));
    f32 old[4] __attribute__((aligned(16)));
    Vars_0031E968 *vars = *(Vars_0031E968 **)(obj + 0x68);
    f32 scale;

    func_003C5180(obj + 0x10, normal, 1);
    if (func_L01_004CB2D8()) {
        func_L01_004CAB30(obj + 0x10, obj + 0x10);
    }
    switch (obj[0x20]) {
    case 0: {
        Opt_0031E968 opt;
        Move_0031E968 move;
        s32 res, r, hit, n, i;
        f32 radius;
        f32 range;
        *(Q_0031E968 *)old = *(Q_0031E968 *)(obj + 0x10);
        vec_add_ab(obj + 0x10, obj + 0x10, &vars->velocity);
        func_L01_004C8688(vars->effect, &vars->velocity, 0);
        func_L01_004C7D40(obj + 0x10, &vars->velocity, 0.0058400002f);
        opt = D_L01_001DC8C8[0];
        radius = D_L01_001DC8AC;
        if (vars->big != 0) {
            radius = D_L01_001DC8BC;
        }
        move.start = *(Q_0031E968 *)old;
        move.end = *(Q_0031E968 *)(obj + 0x10);
        move.options = &opt;
        move.velocity = vars->velocity;
        move.hit = obj;
        move.mode = 3;
        move.radius = radius;
        move.factor0 = (D_L01_001DC8A0 - 1.0f) * 1.2f + 1.0f;
        move.factor1 = 1.5f;
        move.flags = 0;
        move.unknown = 0;
        move.field98 = 0;
        res = func_L01_004C7E70(&move, -1);
        r = func_L01_004CB018(move.out94);
        *(Q_0031E968 *)(obj + 0x10) = move.end;
        vars->velocity = move.velocity;
        func_0038D850(obj + 0xC0, obj + 0xC0, vars->spin);
        func_0038D850(obj + 0xD0, obj + 0xD0, vars->spin);
        func_0038D850(obj + 0xE0, obj + 0xE0, vars->spin);
        if (res > 0) {
            s32 count, k, idx;
            f32 ang;
            {
                f32 v[4] __attribute__((aligned(16)));
                f32 q[4] __attribute__((aligned(16)));
                f32 a[4] __attribute__((aligned(16)));
                f32 b[4] __attribute__((aligned(16)));
                f32 c[4] __attribute__((aligned(16)));
                f32 e[4] __attribute__((aligned(16)));
                count = func_003D4D00(obj + 0x10, 1, D_001A71A0[0], 0, 7.0f);
                idx = -1;
                if (count != 0) {
                    f32 best = 10000.0f;
                    for (k = 0; k < count; k++) {
                        u8 *o = D_L01_001EEA80[k];
                        f32 *hp;
                        f32 d;
                        if (o[0x31] == 0) continue;
                        if (func_003C4B50(o) != 0) continue;
                        hp = func_00382348(o);
                        if (hp == 0) continue;
                        if (*hp <= 0.0f) continue;
                        if (o == 0) continue;
                        if (*(u8 **)(o + 0x24) == 0) continue;
                        if ((*(u8 **)(o + 0x24))[0x46] != 5) continue;
                        d = func_0038CF00(o + 0x10, obj + 0x10);
                        if (d < best) {
                            best = d;
                            idx = k;
                        }
                    }
                    if (idx >= 0) {
                        u8 *o = D_L01_001EEA80[idx];
                        f32 *hp = func_00382348(o);
                        f32 speed;
                        *(Q_0031E968 *)v = *(Q_0031E968 *)(o + 0x10);
                        if (D_L01_001D673C[0] != 0) {
                            func_0038CE20(q, o + 0xE0, hp[4]);
                            vec_add_ab(v, v, q);
                        } else {
                            v[2] += hp[4];
                        }
                        func_0038CE20(q, normal, func_0038CE68(normal, &vars->velocity));
                        vec_sub_ab(a, &vars->velocity, q);
                        speed = func_0038CEA8(a);
                        if (speed != 0.0f) {
                            f32 dot;
                            vec_sub_ab(b, v, obj + 0x10);
                            dot = func_0038CE68(b, normal);
                            func_0038CE20(c, normal, dot);
                            vec_sub_ab(e, b, c);
                            if (speed < 0.080000006f) speed = 0.080000006f;
                            func_0038CF68(e, (s32)e, speed);
                            vec_add_ab(&vars->velocity, e, q);
                        }
                    }
                }
                *(Q_0031E968 *)v = vars->velocity;
                v[2] = 0.0f;
                func_0038CE90(v, v, normal);
                func_0038CF68(v, (s32)v, 1.0f);
                ang = func_L01_00443A18(0.0f, 0.5235988f);
                if (fabs_asm(ang) < 0.00001f) {
                    func_003C4840(q, (u8 *)normal, ang);
                    func_0038D850(v, v, q);
                }
                func_003C4840(vars->spin, (u8 *)v, func_003824E0(0.06283185631036758f, 0.12566371262073517f));
                func_003A52A0(0, 0, obj);
            }
        }
        {
            Dmg_0031E968 dmg;
            dmg.owner = obj;
            dmg.kind = 0x01030000;
            dmg.power = (D_L01_002C5600 + D_001425C0[0x13])->f6C;
            if (vars->alt != 0) {
                dmg.power = (D_L01_002C5600 + D_001425C0[0x3F])->f6C * 0.1f;
            }
            hit = 0;
            dmg.enabled = 1;
            *(Q_0031E968 *)dmg.dir = vars->velocity;
            range = 2.0f;
            func_0038CF68(dmg.dir, (s32)dmg.dir, 1.0f);
            dmg.type = 3;
            dmg.dir[3] = 5627.9248046875f;
            dmg.flag = 1;
            dmg.klass = *(u16 *)(obj + 0xAA);
            if (vars->big != 0) {
                range = 7.0f;
            }
            if (func_0038CB00(&vars->timer) || (res > 0 && (r == 1 || r == 2))) {
                hit = 1;
            } else if (vars->delay == 0) {
                n = func_003D4D00(obj + 0x10, 1, D_001A71A0[0], 0, range);
                for (i = 0; i < n; i++) {
                    u8 *o = D_L01_001EEA80[i];
                    f32 *hp = func_00382348(o);
                    s32 immune = func_003C4B50(o);
                    if (immune == 0) {
                        if (hp == 0) continue;
                        if (!(0.0f < *hp)) continue;
                        if (*(s16 *)((u8 *)hp + 6) != 0) continue;
                    }
                    if (vars->alt == 0 && o != 0) {
                        s32 k = *(s16 *)(o + 0xAA);
                        if (k == 0x19DF || k == 0x19F1 || k == 0x1BC5 || k == 0x1A18 || k == 0x1A1C ||
                            k == 0x1A1F || k == 0x1A13 || k == 0x1666 || k == 0x1AFD || k == 0x1A0A ||
                            k == 0x16CB || k == 0x1BD9) {
                            dmg.power *= 0.5f;
                        }
                    }
                    func_L01_00446978((T_31DB28 *)o, (H_31DB28 *)&dmg);
                    hit = 1;
                    if (immune == 0) {
                        if (vars->big != 0) {
                            func_L01_0031B090(o, 0xA6, *(s32 *)(obj + 0xB8));
                        } else {
                            func_L01_0031B090(o, 0x13, *(s32 *)(obj + 0xB8));
                        }
                    }
                    break;
                }
            } else {
                if (--vars->delay < 0) {
                    vars->delay = 0;
                }
            }
        }
        if (hit) {
            func_003A52A0(1, 0, obj);
            scale = 0.6f;
            if (vars->big != 0) scale = 1.2f;
            if (vars->alt != 0 && vars->big != 0) scale = 1.0f;
            func_L01_003303B8(scale, obj + 0x10, 0, 6, 5, 6, 8, 10, 0,
                0, 0, 0, 0, 0, 0, 0,
                D_L01_001DAFEC,
                0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0,
                0.0f, 0.0f, 0.0f);
            func_L01_004C8668(vars->effect);
            func_003C2880((Moby_0031BEF0 *)obj);
            return;
        }
        break;
    }
    case 2:
        func_L01_004C8668(vars->effect);
        func_003C2880((Moby_0031BEF0 *)obj);
        return;
    }
    scale = D_L01_001DC8B0;
    if (vars->big != 0) {
        scale = D_L01_001DC8C0;
    }
    if (D_L01_001D673C[0] == 0 && D_L01_001D6740[0] == 0) {
        func_L01_004471A8(obj, scale);
    }
}
/* localdecomp:end func_L01_0031E968 */
