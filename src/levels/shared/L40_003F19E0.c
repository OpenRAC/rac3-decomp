#include "common.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x29C];
    s32 field_29C;
    u8 pad2A0[0x5C];
    s32 count;
    s32 field_300;
    s32 field_304;
    u8 pad308[8];
    Moby *items[1];
} Vars;
typedef struct {
    u8 pad0[0x354];
    s32 field_354;
    u8 pad358[8];
    Vec4 pos;
} VarsB;
struct Moby {
    u8 pad0[0x10];
    Vec4 pos;
    u8 field_20;
    u8 pad21[0x47];
    void *pVar;
};
typedef int u128_3F1460 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4_003F1538;

/* declared by functions of L40_003EFDE0.c, which this file was cut from */
extern void func_L40_003F19F8(Moby *);
extern u8 *func_L39_0066B870(s32 a0);
extern u8 *func_L39_0066B8A8(u8 *a0, s32 *a1);

/* localdecomp:start func_L40_003F19E0 */
/* vec4_copy_discard: Empty hook: copies the vector into a local and returns. Callers pass the new destination of a squad bot, probably for a debug or marker call the shipped game compiled away.
 * @param a the vector.
 */
void func_L40_003F19E0(Vec4_003F1538 *pos) {
    Vec4_003F1538 copy = *pos;
}
/* localdecomp:end func_L40_003F19E0 */

/* localdecomp:start func_L40_003F19F8 */
extern u8 *func_L39_0066B870(s32 a0);
extern u8 *func_L39_0066B8A8(u8 *a0, s32 *a1);
extern void func_L39_00557EF0(Moby *, s32);

/* squad_promote_next_leader: Called when a squad leader ends: the first other member of the group that is not dead or hidden (states 0xFE, 0xFD) becomes the leader.
 * @param self the old leader moby.
 */
void func_L40_003F19F8(Moby *old_leader) {
    u8 *pvar = old_leader->pVar;
    u8 *group_iter;
    u8 *entry;
    Moby *member;
    s32 i;

    if (*(s32 *)(pvar + 0x2AC) == 0xFF) {
        return;
    }
    group_iter = func_L39_0066B870(*(s32 *)(pvar + 0x2AC));
    for (i = 0; (entry = func_L39_0066B8A8(group_iter, &i)) != 0 && (member = *(Moby **)(entry + 0x1C)) != 0; i++) {
        if (member == old_leader || member == 0) {
            continue;
        }
        if (member->field_20 == 0xFE) {
            continue;
        }
        if (member->field_20 == 0xFD) {
            continue;
        }
        *(s32 *)((u8 *)member->pVar + 0x264) = 0x539;
        func_L39_00557EF0(member, 1);
        return;
    }
}
/* localdecomp:end func_L40_003F19F8 */

/* localdecomp:start func_L40_003F1AD0 */
#include "vu0.h"
typedef struct { f32 f0; s16 h4; u8 pad6[0x1A]; } P_3F1AD0;
typedef struct {
    P_3F1AD0 *p0;
    u8 pad4[0x1C];
    u8 *w20;
    u8 pad24[0xC];
    f32 f30;
    u8 pad34[0x12C];
    u8 b160[7];
    u8 b167;
    u8 pad168[0x154];
    s32 w2BC;
    s32 w2C0;
} S_3F1AD0;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x47];
    S_3F1AD0 *p68;
    u8 pad6C[0x3E];
    s16 hAA;
} O_3F1AD0;
typedef struct {
    u8 pad0[0x10];
    u8 b10;
    u8 pad11[0x33];
    s32 w44;
    u8 b48;
    u8 pad49[0xF];
    f32 f58;
    u8 pad5C[0x14];
    s16 h70;
    u8 pad72[5];
    u8 b77;
    u8 pad78[0x30];
    f32 fA8;
} B_3F1AD0;
typedef struct {
    u8 pad0[0x20];
    u8 *w20;
    u8 pad24[8];
    f32 f2C;
} T_3F1AD0;
typedef struct { u8 pad0[0x1C]; s32 (*fn1C)(void *, s32); } Cls_3F1AD0;
typedef struct { u8 pad0[0x14]; Cls_3F1AD0 *p14; } Res_3F1AD0;
typedef struct { u8 pad0[4]; Res_3F1AD0 *(*fn4)(void *); } Rtti_3F1AD0;

extern u8 *D_L40_0024845C;
extern s32 D_L40_0024112C;
__asm__(".extern D_L40_0024845C, 4");
__asm__(".extern D_L40_0024112C, 16");
extern void func_L01_0044ABD0(void *);
extern void func_L39_0066C470(void *);
extern T_3F1AD0 *func_L01_00447490(void *, s32, s32);
extern s32 func_0038CB00(void *);
extern Rtti_3F1AD0 *func_L39_005C1018(void *);
extern void func_003C4A40(void *, void *);
extern f32 func_L01_004474E8(void *, void *);
extern s32 func_L40_0053F018(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00455E18(void *, void *, void *);

/* unit_take_damage_common: Shared hit handling for a network unit, called each frame by squad_bot_pre_update.
 * It runs the colour pulse, counts frames at 0 health (past 200 the destroy message goes out), takes the queued hit (damage_queue_get, mask 0x10000, or 1 when flag is set),
 * drops hits from the unit's own team (the owner check at +0x2C0 and the class interface's slot 0x1C), flashes the unit, applies the damage and its health loss,
 * switches to the death state of the class data (b) or to state 0x16 for a heavy hit, and records the attacker's moby index (b +0x70).
 * @param a the unit moby.
 * @param b the class data (state to die in, health factors).
 * @param c the unit's guber UID.
 * @param unused not used.
 * @param d 1 to read the smaller damage mask.
 * @return always 0.
 */
s32 func_L40_003F1AD0(O_3F1AD0 *unit, B_3F1AD0 *cls, void *uid, s32 unused, s32 flag) {
    S_3F1AD0 *pvar;
    P_3F1AD0 *health;
    u8 *w20;
    T_3F1AD0 *hit;
    u8 *obj;
    f32 damage;
    f32 f2;
    Res_3F1AD0 *r;

    pvar = unit->p68;
    health = pvar->p0;
    w20 = pvar->w20;
    func_L01_0044ABD0(unit);
    if (pvar->f30 <= 0.0f) {
        pvar->w2BC = pvar->w2BC + 1;
    }
    if (pvar->w2BC >= 0xC9 && unit->b20 != 0x1C) {
        func_L39_0066C470(uid);
    }
    if (flag != 0) {
        hit = func_L01_00447490(unit, 1, 0);
    } else {
        hit = func_L01_00447490(unit, 0x10000, 0);
    }
    if (func_0038CB00((u8 *)health + 6) == 0) {
        hit = 0;
    }
    if (hit != 0) {
        obj = hit->w20;
        if (obj != 0 && *(s16 *)(obj + 0xAA) == 0x1849 && *(u8 **)(obj + 0x68) != 0) {
            if (*(s32 *)(*(u8 **)(obj + 0x68) + 0x2C) == pvar->w2C0) {
                hit = 0;
            }
        }
    }
    if (hit != 0) {
        obj = hit->w20;
        if (obj != 0) {
            u8 *q = obj;
            while (*(u8 **)(q + 0xB8) != 0) {
                q = *(u8 **)(q + 0xB8);
            }
            r = func_L39_005C1018(q)->fn4(q);
            if (r != 0) {
                if (r->p14->fn1C(r, pvar->w2C0) != 0) {
                    hit = 0;
                    *(u8 *)((u8 *)unit + 0xA8) = 0xFF;
                }
            }
        }
        if (hit != 0) {
            pvar->b167 = 0xC8;
            func_003C4A40(unit, pvar->b160);
            f2 = hit->f2C;
            if (cls->fA8 != 0.0f) {
                if (hit->w20 == 0 || unit->hAA != *(s16 *)(hit->w20 + 0xAA)) {
                    goto after;
                }
                hit->f2C = f2 * cls->fA8;
            }
        }
    }
after:
    damage = func_L01_004474E8(unit, hit);
    *(u8 *)((u8 *)unit + 0xA8) = 0xFF;
    health->f0 = health->f0 - damage;
    if (pvar->f30 <= 0.0f) {
        if (func_L40_0053F018(unit) != 0 && unit->b20 != cls->b10) {
            func_L01_004450F0(unit, cls->b10, cls->b48);
            goto tail;
        }
    }
    if (hit != 0) {
        if (pvar->f30 * 0.01f < damage && unit->b20 != 0x16) {
            func_L01_004450F0(unit, 0x16, -1);
        }
    }
tail:
    if (w20 != 0) {
        func_L01_00455E18(unit, (void *)w20, health);
    }
    if (damage != 0.0f) {
        cls->h70 = -1;
        if (hit != 0 && hit->w20 != 0) {
            cls->h70 = (hit->w20 - D_L40_0024845C) >> 8;
        }
        {
            s32 x;
            if ((f32)health->h4 * cls->f58 <= 0.0f) {
                x = 0x5A;
            } else {
                x = 0x12C;
            }
            if (cls->b77 || (x * 5 + 2) / 6 < abs_asm(D_L40_0024112C - cls->w44)) return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L40_003F1AD0 */
