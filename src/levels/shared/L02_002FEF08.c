#include "common.h"

/* localdecomp:start func_L02_002FEF08 */
#include "vu0.h"
typedef struct { s32 id, unused, flags, state, repeat, event, area, count, timer, message; } P_002FEF08;
typedef struct {
 u8 pad0[0x10]; vu0_v4 pos; u8 state, pad21[15]; u8 distance, pad31[0x37];
 P_002FEF08 *p; u8 pad6c[0x44]; u8 area, padb1; s16 index; u8 padb4[8];
 u8 initialized, padbd[0x33]; vu0_v4 rot;
} M_002FEF08;
typedef struct { u8 pad0[0x38]; s32 a,b; } E_002FEF08;
typedef struct {
 s32 active; u8 pad4[12]; vu0_v4 pos,rot; s32 a,b,c;
 u8 d,e,f,g,h,i; u8 pad42[2]; f32 j,k,l,m; s32 mode; E_002FEF08 *ptr; s32 n;
 u8 pad60[0x404]; u8 bits[0x800]; s32 o,p;
} Save_002FEF08;
typedef struct { u8 pad0[0x25c0]; E_002FEF08 *ptr; u8 pad25c4[0x20]; u8 mode; u8 pad25e5[0x295]; s16 n; } Hero_002FEF08;
typedef struct { u8 pad0[0x40]; u8 a,b,c; u8 pad43[0x71]; s32 n; } Anim_002FEF08;
extern s32 D_L02_001DE4C0;
extern s32 D_001D545C_sda;
extern s32 D_001D545C;
extern u8 D_001BBC40[];
extern u8 D_001BBE90[];
extern u8 D_001A71C4[];
extern u32 D_001A71AC[];
extern s32 D_001A71A4[];
extern u8 D_001A4C60[];
extern Save_002FEF08 D_L02_00234840;
extern u8 D_L02_002348A0[];
extern u8 D_L02_00233C30[];
extern Save_002FEF08 D_L02_00233BD0;
extern Hero_002FEF08 D_001A4BE0;
extern Anim_002FEF08 D_001A30B0;
extern s16 D_001CCFD0[];
extern s32 D_L02_001F1580[];
extern u8 D_L02_001DE364,D_L02_001DE365,D_L02_001DE366;
extern f32 D_L02_001DE368,D_L02_001DE36C,D_L02_001DE370,D_L02_001DE374;
extern s32 D_001D4CF0;
extern M_002FEF08 *D_L02_001DC310;
__asm__(".extern D_L02_001DE4C0, 16");
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_L02_001DE364, 16");
__asm__(".extern D_L02_001DE365, 16");
__asm__(".extern D_L02_001DE366, 16");
__asm__(".extern D_L02_001DE368, 16");
__asm__(".extern D_L02_001DE36C, 16");
__asm__(".extern D_L02_001DE370, 16");
__asm__(".extern D_L02_001DE374, 16");
__asm__(".extern D_001D4CF0, 16");
__asm__(".extern D_L02_001DC310, 4");
extern void func_L01_003EE650(s32);
extern s32 func_0038CAD0(s32 *);
extern s32 func_00382380(void *,s32,s32);
extern s32 func_L01_004BA800(void);
extern void func_L01_0043B510(s32);
extern f32 func_003C3D30(void *,s32,s32,f32);
extern void func_L01_004A3610(void *,void *);
extern void func_0038CC88(void *,void *,s32);
extern void func_0039EC28(s32,s32);
extern void func_L01_00451F60(s32,s32,s32);
/* Update of a checkpoint moby: once its conditions hold and the hero is in its trigger cuboid,
   saves a checkpoint just above the ground at the moby, with its rotation. It re-arms after the
   hero leaves only if set to repeat. */
void func_L02_002FEF08(M_002FEF08 *moby) {
    P_002FEF08 *pvars = moby->p;
    vu0_v4 spot;
    s32 i;
    s32 collected_bits;
    s32 level_index;
    s32 area_offset;
    u8 *src;
    u8 *count_byte;
    s32 entry;

    if (moby->distance < 32) {
        moby->distance = 32;
    }
    if (!D_L02_001DE4C0 && pvars->event != -1) {
        func_L01_003EE650(pvars->event);
    }
    if (pvars->flags & 8) {
        return;
    }
    if (!moby->initialized) {
        moby->initialized = 1;
        pvars->count = 0;
        pvars->timer = 0;
        return;
    }
    if (pvars->area != -1 && !(D_001BBC40[pvars->area + (D_001D545C_sda << 4)] & 0x80)) {
        return;
    }
    if ((pvars->flags & 2) && D_001A71C4[0] != 1) {
        return;
    }
    if ((pvars->flags & 4) && D_001A71C4[0] != 3 && D_001A71C4[0] != 0) {
        return;
    }
    if ((pvars->flags & 16) && D_001A71AC[0] >= 2 && D_001A71AC[0] != 9) {
        return;
    }
    if ((pvars->flags & 32) && D_001A71A4[0] == 49) {
        return;
    }
    if (pvars->state == 2 && func_0038CAD0(&pvars->timer)) {
        pvars->state = 0;
    }
    if (!func_00382380(D_001A4C60, pvars->id, 0) && !D_L02_00234840.bits[moby->index]) {
        collected_bits = D_001BBE90[(moby->index >> 1) + (D_001D545C_sda << 10)];
        if (moby->index & 1) {
            if ((collected_bits >> 4) & 7) {
                goto check;
            }
            goto inactive;
        } else if (!(collected_bits & 7)) {
            goto inactive;
        }
    }
check:
    if (!func_L01_004BA800()) {
        if (!pvars->state || (pvars->repeat && !pvars->timer)) {
            pvars->state = 1;
            func_L01_0043B510(moby->area);
            *(vu0_q *)&spot = *(vu0_q *)&moby->pos;
            spot.z = func_003C3D30(&spot, 0, 0, 0.5f);
            if (fabs_asm(moby->pos.z - spot.z) > 2.0f) {
                spot.z = moby->pos.z;
            }
            if (D_001D545C != 24) {
                func_L01_004A3610(&spot, &moby->rot);
            } else {
                if (D_001A4BE0.mode == 4) {
                    return;
                }
                func_0038CC88(D_L02_002348A0, D_L02_00233C30, 0x404);
                level_index = D_001D545C;
                area_offset = (level_index << 4) - 2;
                src = &D_L02_00233C30[0x404];
                for (i = 0; i < 0x7ff; i++, src++) {
                    entry = *src;
                    if ((u8)entry != 0 && ((u8)entry == 1 || (D_001BBC40[(u8)entry + area_offset] & 0x80))) {
                        (D_L02_002348A0 + 0x404)[i] = entry;
                        if (i & 1) {
                            u8 *n = &D_001BBE90[(i >> 1) + (level_index << 10)];
                            u8 v = *n;

                            if (((v >> 4) & 7) != 7) {
                                *n = v + 16;
                            }
                        } else {
                            u8 *n = &D_001BBE90[(i >> 1) + (level_index << 10)];
                            u8 v = *n;

                            if ((v & 7) != 7) {
                                *n = v + 1;
                            }
                        }
                    }
                }
                D_L02_00234840.active = 1;
                *(vu0_q *)&D_L02_00234840.pos = *(vu0_q *)&spot;
                *(vu0_q *)&D_L02_00234840.rot = *(vu0_q *)&moby->rot;
                D_L02_00234840.a = D_001A4BE0.ptr->a;
                D_L02_00234840.b = D_001A4BE0.ptr->b;
                D_L02_00234840.mode = D_001A4BE0.mode;
                D_L02_00234840.ptr = D_001A4BE0.ptr;
                D_L02_00234840.n = D_001A4BE0.n;
                D_L02_00234840.c = D_001A30B0.n;
                D_L02_00234840.d = D_001A30B0.a;
                D_L02_00234840.e = D_001A30B0.b;
                D_L02_00234840.f = D_001A30B0.c;
                D_L02_00234840.o = D_001CCFD0[0x24];
                D_L02_00234840.p = D_L02_001F1580[0];
                D_L02_00234840.g = D_L02_001DE364;
                D_L02_00234840.h = D_L02_001DE365;
                D_L02_00234840.i = D_L02_001DE366;
                D_L02_00234840.j = D_L02_001DE368;
                D_L02_00234840.k = D_L02_001DE36C;
                D_L02_00234840.l = D_L02_001DE370;
                D_L02_00234840.m = D_L02_001DE374;
                func_0039EC28(0, D_001D4CF0);
            }
            D_L02_00233BD0.bits[moby->index] = 0;
            D_L02_00234840.bits[moby->index] = 0;
            count_byte = &D_001BBE90[(moby->index >> 1) + (D_001D545C << 10)];
            {
                s32 c = *count_byte;
                s32 v = c & 0xf8;

                if (moby->index & 1) {
                    v = c & 0x8f;
                }
                *count_byte = v;
            }
            if (pvars->message && D_L02_001DC310 != moby) {
                func_L01_00451F60(0x25a, 90, 0);
                D_L02_001DC310 = moby;
            }
            pvars->timer = 750;
        }
    } else {
inactive:
        if (pvars->state) {
            pvars->state = 2;
        }
    }
    if (!moby->state && (D_001BBC40[moby->area + (D_001D545C << 4)] & 0x80)) {
        moby->state = 1;
    }
}
/* localdecomp:end func_L02_002FEF08 */
