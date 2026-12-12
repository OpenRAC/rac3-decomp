/* NTSC-U counterpart of func_L01_00452FB0 in src/levels/shared/L01_00451A68.c.
 * python3 tools/check.py --version us --native nonmatching/levels/func_U_L01_0044FCD0.c func_L01_0044FCD0
 *
 * The 90 and 300 frame timeouts are used directly. With native names only
 * five instructions differ. The copy of state + 0x58 takes $f3 and the
 * remaining health takes $f4, the reverse of retail. The local allocation
 * dump gives the first value 2 references over 33 instructions and the
 * second 3 over 50. A short timeout and an explicit threshold as in
 * func_L40_0048A620 both leave that order unchanged.
 */
#include "common.h"

/* localdecomp:start func_L01_0044FCD0 */
#include "vu0.h"
extern void func_U_L01_0044FB80(u8 *, u8 *);
extern s32 func_L01_0044FC50(s32, u8 *);
typedef struct {
    u8 pad0;
    u8 active;
    u8 pad2[0x4E];
    f32 scale;
    u8 pad54[0x9C];
} Weapon_0044FCD0;

extern u8 D_001425C0[];
extern Weapon_0044FCD0 D_L01_002C5640[];
extern u8 D_001A4C60[];
extern s32 D_L01_001DFBC0_0044FCD0;
__asm__(".extern D_L01_001DFBC0_0044FCD0, 16");
extern u8 *D_L01_001E009C __attribute__((section(".sdata")));
extern void func_L01_004479A8(void *, void *);
extern u8 *func_L01_00444358(void *, s32, s32);
extern s32 fe_func_0038CB00(void *);
extern s32 fe_func_0038CAD0(void *);
extern f32 func_L01_004443B0(void *, void *);
extern void func_L01_00452B20(void *, void *, void *);
extern void func_L01_004568F8(void *, s32, f32);
extern f32 func_L01_0044DE78(void *, void *, s32);
extern void func_L01_0044DDC8(void *, void *, void *, s32, f32);
extern void fe_func_0038CE20(void *, void *, f32);
extern s32 fe_func_003C56E0(void *, void *, void *, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_L01_00451078(void *, void *);
extern void fe_func_003C4A40(void *, void *);

#define F(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define I(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define P(p, o) (*(u8 **)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define UH(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define U(p, o) (*(u8 *)((u8 *)(p) + (o)))

s32 func_L01_0044FCD0(u8 *object, u8 *state, s32 special, s32 flag, s32 delayed)
{
    f32 vector[4] __attribute__((aligned(16)));
    u8 *health, *callback, *hit;
    f32 original, damage;
    s32 result = 0;
    s32 timeout;
    s32 fatal;
    s32 apply;

    if (!(UH(object, 0x34) & 0x20))
        return 0;
    health = P(P(object, 0x68), 0);
    callback = P(P(object, 0x68), 0x20);
    if (!state || !health)
        return 0;
    func_L01_004479A8(object, state);
    func_U_L01_0044FB80(object, state);
    original = 0.0f;
    hit = func_L01_00444358(object, flag ? 1 : 0x10000, 0);
    if (!fe_func_0038CB00(health + 6))
        hit = 0;
    fe_func_0038CAD0(state + 0xBC);
    fatal = 0;
    if (hit) {
        original = F(hit, 0x2C);
        if (U(hit, 0x28) == 0xA)
            fatal = 1;
        if (fatal && H(object, 0xAA) == 0x1B39 && F(health, 0) <= 0.0f)
            fatal = 0;
        if (F(state, 0xA8) != 0.0f && P(hit, 0x20) && H(object, 0xAA) == H(P(hit, 0x20), 0xAA))
            F(hit, 0x2C) *= F(state, 0xA8);
        if (special)
            F(hit, 0x2C) *= F(state, 0xAC);
    }
    damage = func_L01_004443B0(object, hit);
    U(object, 0xA8) = 255;
    if (func_L01_0044FC50((s32)object, state) || F(object, 0x18) < F(state, 0x40)) {
        damage = F(health, 0);
        hit = 0;
    }
    if (!fatal)
        F(health, 0) -= damage;
    if ((D_L01_002C5640 + D_001425C0[0x37])->active && hit) {
        u8 *attacker = P(hit, 0x20);
        if (attacker && (UH(attacker, 0x34) & 0x20) && P(attacker, 0x68)) {
            u8 *other = P(P(attacker, 0x68), 0);
            if (other && U(other, 0x2F) && F(health, 0) <= H(health, 4) * 0.75f)
                U(health, 0x2F) = 1;
        }
    }
    if (callback)
        func_L01_00452B20(object, callback, health);
    if (damage == 0.0f)
        return 0;
    func_L01_004568F8(object, U(health, 0x17), damage);
    H(state, 0x70) = -1;
    if (hit && P(hit, 0x20))
        H(state, 0x70) = (P(hit, 0x20) - D_L01_001E009C) >> 8;
    {
        f32 threshold = H(health, 4) * F(state, 0x58);
        timeout = 300;
        if (threshold <= damage * (D_L01_002C5640 + D_001425C0[U(health, 0x17)])->scale)
            timeout = 90;
        if (!U(state, 0x77)) {
            s32 elapsed = abs_asm(D_L01_001DFBC0_0044FCD0 - I(state, 0x44));
            if (elapsed > timeout && damage < threshold)
                damage = threshold;
        }
    }
    if (fatal) {
        result = 3;
    } else {
        if (F(health, 0) <= 0.0f)
            result = 4;
        else if (damage >= H(health, 4) * F(state, 0x5C))
            result = 3;
        else if (damage >= H(health, 4) * F(state, 0x58))
            result = 2;
        else if (damage != 0.0f && !U(state, 0x77) && hit && P(hit, 0x20) && H(P(hit, 0x20), 0xAA) == 0x47)
            result = 2;
        else if (original != 0.0f)
            result = 1;
        if (F(health, 0) <= 0.0f && H(object, 0xAA) == 0x19DB)
            result = 5;
        if (hit && P(hit, 0x20) && H(P(hit, 0x20), 0xAA) == 0x1843 && !I(state, 0xB8)) {
            if (F(health, 0) <= 0.0f)
                result = 4;
            else
                result = 2;
        }
        if (special && (u32)(result - 1) <= 2)
            result = 6;
    }
    if (result >= 2 && hit && U(health, 0x17) == 9) {
        damage = func_L01_0044DE78(object, hit + 0x10, 0);
        vec_sub_ab(hit + 0x10, object + 0x10, D_001A4C60);
        func_L01_0044DDC8(object, hit + 0x10, hit + 0x10, 0, damage);
    }
    if (!result || (UH(state, 0x38) & 3))
        return 0;
    if (U(object, 0x95) == U(state, 0x48) && result < 4) {
        if (U(state, 0x75))
            return 0;
        if (U(state, 0x1A) < 2)
            return 0;
    }
    if (hit && (I(hit, 0x30) & 1)) {
        *(vu0_q *)vector = *(vu0_q *)(hit + 0x10);
    } else {
        fe_func_0038CE20(vector, object + 0xC0, -1.0f);
        vector[2] = 1.0f;
        vector[3] = 5627.925f;
    }
    apply = 1;
    if (I(state, 0xB4) & 1) {
        if ((U(state, 0x10) == 255 || U(object, 0x20) == U(state, 0x10)) &&
            (U(state, 0x48) == 255 || U(object, 0x95) == U(state, 0x48))) {
            if (result != 4)
                apply = 0;
        }
    }
    if ((I(state, 0xBC) || delayed) && !(F(health, 0) <= 0.0f))
        goto rejected;
    if (apply) {
        if (fe_func_003C56E0(object, state, vector, result, -1)) {
            I(state, 0x44) = D_L01_001DFBC0_0044FCD0;
            if (U(state, 0x48) != 255 && U(state, 0x48) != 0) {
                func_L01_00441FB8(object, U(state, 0x10), U(state, 0x48));
            } else if (U(state, 0x10) != 255 && U(state, 0x10) != 0) {
                func_L01_00441FB8(object, U(state, 0x10), -1);
            }
            U(state, 0x1A) = 0;
            func_L01_00451078(object, state);
        }
    } else {
    rejected:
        U(state, 7) = 255;
        fe_func_003C4A40(object, state);
    }
    return result;
}
#undef F
#undef I
#undef P
#undef H
#undef UH
#undef U
/* localdecomp:end func_L01_0044FCD0 */
