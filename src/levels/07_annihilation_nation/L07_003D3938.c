#include "common.h"

/* localdecomp:start func_L07_003D3938 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003D3938;
typedef struct {
    u8 p0[0x10];
    V4_003D3938 pos;
    u8 state;
    u8 p21[3];
    u8 *cls;
    u8 p28[8];
    u8 p30[4];
    u16 flags;
    u8 p36[0x32];
    u8 *vars;
    u8 p6C[0x2C];
    s32 w98;
    u8 p9C[0xE];
    s16 oclass;
    u8 pAC[0xC];
    u8 *owner;
    u8 pBC[4];
    u8 mtx[0x30];
    f32 rot[4];
} M_003D3938;
typedef struct {
    V4_003D3938 v;
    u8 *owner;
    s32 w14;
    u8 b18;
    u8 b19;
    s16 h1A;
    f32 f1C;
    s32 w20;
    f32 f24;
    u8 p28[8];
} S_003D3938;

extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0044C280(void *, void *, void *, s32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_L07_003D4330_003D3938(void *, void *);
extern void func_003C2880(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_003A4FF8(u8 *, s32, s32, s32, s32);
extern void func_L01_00404808(void (*)(void *), void *);
extern void func_L07_003D48D0_003D3938(void *);
extern s32 func_L01_004561B8(void *);
extern void func_L01_004CB320(void);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern void func_L01_004CB358(void);
extern s32 func_L01_003FB640(void *, s32, f32, void *);
extern s32 func_003D4D00(void *, s32, f32, void *, void *);
extern void func_L01_00456230(void *, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_0038D308(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L06_00359A88(void *, void *);
extern s32 func_00382468(s32);
extern s16 D_L07_001DE7C0;
extern s16 D_L07_001DE7C2;
extern u8 D_L07_001D9AE0[];
extern u8 *D_L07_001E8C18[];
extern s32 D_L07_001ECC80[];
extern u8 D_001A4BE0[];

/* Update for a lobbed mortar shell. It flies up (state 1), hides (2), marks a landing spot on
   the ground (3, 4), falls back onto it and explodes (5 to 7); shells with kind bit 2 (value 4)
   explode at the end of the first flight instead. */
void func_L07_003D3938(M_003D3938 *moby) {
    u8 *pvars = moby->vars;
    V4_003D3938 next_position;
    S_003D3938 damage;
    V4_003D3938 direction;
    f32 scale;
    f32 gravity;
    s32 hit;
    s32 hit_count;
    s32 i;
    void *owner;
    u8 *other;

    switch (moby->state) {
    case 1:
        if (func_L01_004561B8(moby) && (pvars[0xC] & 4)) {
            *(s32 *)pvars = (*(s32 *)pvars >> 2) + func_00382468(*(s32 *)pvars - (*(s32 *)pvars >> 2));
        }
        scale = (f32)*(s32 *)pvars / 100.0f;
        *(f32 *)((u8 *)moby + 0x2C) = *(f32 *)(moby->cls + 0x24) * 1.25f * scale;
        *(s16 *)(pvars + 0x38) = (f32)D_L07_001DE7C0 * scale;
        *(s16 *)(pvars + 0x3A) = (f32)D_L07_001DE7C2 * scale;
        func_0038CF68(&direction, pvars + 0x10, 1.0f);
        func_L01_0044C280(&direction, &direction, D_L07_001D9AE0, 1, 0.0096f);
        func_0038CF68(pvars + 0x10, &direction, func_0038CEA8(pvars + 0x10));
        moby->rot[2] = func_0038D160(*(f32 *)(pvars + 0x10), *(f32 *)(pvars + 0x14));
        moby->rot[1] = -func_0038D160(func_0038CED8(pvars + 0x10), *(f32 *)(pvars + 0x18));
        vec_add_ba(&next_position, &moby->pos, pvars + 0x10);
        moby->rot[0] = func_0038DAB8(moby->rot[0], 0.11170108f);
        func_0038D308(moby->mtx, moby->rot);
        moby->pos = next_position;
        func_L06_00359A88(moby, pvars);
        if (func_0038CAD0(pvars)) {
            if (pvars[0xC] & 4) {
                func_L01_004450F0(moby, 6, -1);
                return;
            }
            func_L01_004450F0(moby, 2, -1);
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            moby->w98 = 0;
            func_L01_004AA7E8(moby, 1);
            if (pvars[0xC] & 2) {
                *(s32 *)pvars = 200;
            } else {
                *(s32 *)pvars = 8;
            }
        }
        break;
    case 2:
        if (func_0038CAD0(pvars)) {
            func_L01_004450F0(moby, 3, -1);
            if (func_L07_003D4330_003D3938(moby, pvars) == 0) {
                func_003C2880(moby);
                return;
            }
            *(s32 *)pvars = 50;
            func_003A4FF8(*(u8 **)(moby->cls + 0x28) + 0x20, 0, 0, (s32)(pvars + 0x20), 0x400);
        }
        break;
    case 3:
        func_L01_00404808(func_L07_003D48D0_003D3938, moby);
        if (func_0038CAD0(pvars)) {
            func_L01_004450F0(moby, 4, -1);
            *(s32 *)pvars = 4;
        }
        break;
    case 4:
        func_L01_00404808(func_L07_003D48D0_003D3938, moby);
        if (func_0038CAD0(pvars)) {
            u8 *moby_class;
            u8 *velocity = pvars + 0x10;
            func_L01_004450F0(moby, 5, -1);
            moby->flags &= ~0x41;
            moby_class = moby->cls;
            moby->flags |= *(u16 *)(moby_class + 0x44) & 0x1000;
            moby->w98 = *(s32 *)(moby_class + 0x10);
            qzero(velocity);
            *(f32 *)(pvars + 0x18) = -*(f32 *)(pvars + 0x8);
            moby->rot[2] = func_0038D160(*(f32 *)(pvars + 0x10), *(f32 *)(pvars + 0x14));
            moby->rot[1] = -func_0038D160(func_0038CED8(velocity), *(f32 *)(pvars + 0x18));
            func_0038D308(moby->mtx, moby->rot);
            *(vu0_q *)&moby->pos = *(vu0_q *)(pvars + 0x20);
            moby->pos.z += 20.0f;
            *(s32 *)pvars = 200;
        }
        break;
    case 5:
        func_L01_00404808(func_L07_003D48D0_003D3938, moby);
        scale = *(f32 *)((u8 *)moby + 0x2C) / *(f32 *)(moby->cls + 0x24) + 0.037499998f;
        if (1.25f < scale) {
            scale = 1.25f;
        }
        *(f32 *)((u8 *)moby + 0x2C) = *(f32 *)(moby->cls + 0x24) * scale;
        scale = scale * 0.8f;
        gravity = 0.004f;
        *(s16 *)(pvars + 0x38) = (f32)D_L07_001DE7C0 * scale;
        *(s16 *)(pvars + 0x3A) = (f32)D_L07_001DE7C2 * scale;
        vec_add_ba(&next_position, &moby->pos, pvars + 0x10);
        *(f32 *)(pvars + 0x18) -= gravity;
        damage.w14 = 0x10001;
        qzero(&damage.v);
        damage.w20 = 0;
        damage.owner = moby->owner;
        damage.f1C = *(f32 *)(pvars + 0x4);
        damage.f24 = *(f32 *)(pvars + 0x4);
        damage.h1A = moby->oclass;
        vec_sub_ab(&damage.v, &moby->pos, moby->owner + 0x10);
        damage.v.z = 0.0f;
        func_0038CF68(&damage.v, &damage.v, 2.0000002f);
        damage.b18 = 3;
        damage.v.w = 5627.925f;
        damage.w20 |= 1;
        owner = moby->owner;
        func_L01_004CB320();
        hit = func_003D3CB0(&moby->pos, &next_position, 0, (s32)owner, (s32)&damage);
        if (hit) {
            other = D_L07_001E8C18[0];
            if (other != 0 && *(s16 *)(other + 0xAA) == 0x186D && other[0x20] != 2 && other[0x20] != 5) {
                other[0x20] = 4;
            }
        }
        func_L01_004CB358();
        if (hit || func_L01_003FB640(&moby->pos, 1, 0.2f, moby->owner) ||
            func_0038CAD0(pvars)) {
            hit_count = func_003D4D00(&moby->pos, 0, 1.5f, moby->owner, &damage);
            for (i = 0; i < hit_count; i++) {
                s32 *hit_list = D_L07_001ECC80;
                u8 *hero = D_001A4BE0;
                if (hit_list[i] == *(s32 *)(hero + 0x25C0)) {
                    func_L01_00456230(moby->owner, 1);
                }
            }
            func_003A52A0(0, 0, moby);
            func_L01_003303B8(&moby->pos, 0, 0, 6, 6, 3, 0, 0, 0.75f, 0.0f, 0.0f, 2.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            moby->w98 = 0;
            func_L01_004AA7E8(moby, 1);
            func_L01_004450F0(moby, 7, -1);
            return;
        }
        moby->pos = next_position;
        func_L06_00359A88(moby, pvars);
        break;
    case 6:
        func_003A52A0(0, 0, moby);
        moby->flags = (moby->flags | 0x41) & ~0x1000;
        moby->w98 = 0;
        func_L01_004AA7E8(moby, 1);
        func_L01_003303B8(&moby->pos, 0, 0, 6, 6, 3, 0, 0, 0.75f, 0.0f, 0.0f, 2.0f,
                          0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_L01_004450F0(moby, 7, -1);
        return;
    case 7:
        if (func_L01_004561B8(moby)) {
            *(s32 *)pvars = 50;
        }
        if (func_0038CAD0(pvars)) {
            func_003C2880(moby);
        }
        break;
    }
}
/* localdecomp:end func_L07_003D3938 */

/* localdecomp:start func_L07_003D41D8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003D41D8;
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_0044A7D0(u8 *);
extern f32 func_0038CEA8(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_00382538(void);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_0038D308(void *, void *);
extern void func_0038CC88(void *, void *, s32);
extern void func_003C7C38(void *);
extern u32 D_L07_001DE7B8[2];
__asm__(".extern D_L07_001DE7B8, 8");

/* Spawns a mortar shell (class 0x1C81) for owner at pos, launched with velocity dir. kind holds
   its behavior bits and speed is the fall-back speed kept for later. Returns the new moby, or 0
   if none could be spawned. */
u8 *func_L07_003D41D8(void *owner, V4_003D41D8 *pos, f32 *dir, u8 kind, f32 speed) {
    u8 *moby = func_003C24B0(0x1C81, 0x80);
    u8 *pvars;

    if (moby != 0) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        *(void **)(moby + 0xB8) = owner;
        moby[0x20] = 0;
        pvars = *(u8 **)(moby + 0x68);
        func_L01_0044A7D0(moby);
        *(V4_003D41D8 *)(moby + 0x10) = *pos;
        *(V4_003D41D8 *)(pvars + 0x10) = *(V4_003D41D8 *)dir;
        *(f32 *)(pvars + 0x8) = func_0038CEA8(dir);
        *(f32 *)(pvars + 0x4) = speed;
        pvars[0xC] = kind;
        func_L01_004450F0(moby, 1, -1);
        *(s32 *)pvars = 0x53;
        *(u16 *)(moby + 0x34) |= 0x100;
        *(f32 *)(moby + 0xF0) = func_00382538();
        *(f32 *)(moby + 0xF8) = func_0038D160(dir[0], dir[1]);
        *(f32 *)(moby + 0xF4) = -func_0038D160(func_0038CED8(dir), dir[2]);
        func_0038D308(moby + 0xC0, moby + 0xF0);
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
        func_0038CC88(pvars + 0x30, D_L07_001DE7B8, 0x10);
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L07_003D41D8 */

/* localdecomp:start func_L07_003D4330 */
#include "vu0.h"
typedef struct { u8 pad[0xC]; vu0_v4 *owner; } Link_003D4330;
typedef struct { u8 pad[0x68]; Link_003D4330 *link; } State_003D4330;
typedef struct { u8 pad[0xB8]; State_003D4330 *state; } Obj_003D4330;
typedef struct { u8 pad[0xC]; u8 flags; u8 padD[0x13]; vu0_v4 pos; } Out_003D4330;
extern vu0_v4 D_L07_001E8C20;
extern f32 func_L01_0040E570(void *, void *);
extern f32 func_L04_00455AF8(void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_00382538(void);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
/* Picks the point where a mortar shell will come down and stores it in the shell's pvars: the
   arena center if flag bit 0 is set and the spot is usable, otherwise up to 8 random points near
   the target (or around the center) that are more than 2 units from the shooter. Returns 1 when
   a point was stored, else 0. */
s32 func_L07_003D4330(Obj_003D4330 *moby, Out_003D4330 *out) {
    vu0_v4 pos, delta, best, offset;
    vu0_v4 *origin;
    u8 *target;
    s32 i;
    f32 height;
    origin = moby->state->link->owner;
    if (out->flags & 1) {
        pos = *origin;
        if (func_L01_0040E570((u8 *)moby->state + 0x10, &pos) > 4.0f) {
            pos.z += 0.5f;
            if (func_L04_00455AF8(&pos) >= origin->z + 64.0f) {
                pos.z = func_003C3D30(&pos, 0, 0, 0.0f);
                out->pos = pos;
                out->pos.z += 0.1f;
                return 1;
            }
        }
    }
    best.z = -1.0f;
    i = 0; do {
        target = *(u8 **)((u8 *)origin + 0x10);
        if (target) {
            f32 distance, angle;
            func_0038CF68(&offset, target + 0xC0, -4.0f);
            distance = func_003824E0(0.0f, 15.0f);
            angle = func_0038DAB8(*(f32 *)(target + 0xF8), func_003824E0(-0.7853981853f, 0.7853981853f));
            pos.x = func_0038D098(angle) * distance;
            pos.y = func_0038D0B0(angle) * distance;
            pos.z = 0.0f;
            vec_add_ba(&pos, &offset, &pos);
            vec_add_ab(&pos, origin, &pos);
        } else {
            f32 angle = func_00382538();
            pos.x = func_0038D098(angle) * 5.0f;
            pos.y = func_0038D0B0(angle) * 5.0f;
            pos.z = 0.0f;
            vec_add_ab(&pos, &pos, origin);
        }
        if (func_L01_0040E570((u8 *)moby->state + 0x10, &pos) < 4.0f) continue;
        if (func_003D3CB0(origin, &pos, 2, 0, 0)) {
            vec_sub_ab(&delta, &pos, origin);
            func_0038CF68(&pos, &delta, -0.8f);
            vec_add_ab(&pos, &pos, &D_L07_001E8C20);
        }
        height = func_003C3D30(&pos, 0, 0, 0.0f);
        pos.z = height;
        if (origin->z - height > 2.5f && best.z < height) best = pos;
        out->pos = pos;
        out->pos.z += 0.1f;
        return 1;
    } while (++i < 8);
    if (best.z >= 0.0f) {
        out->pos = best;
        out->pos.z += 0.1f;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_003D4330 */
