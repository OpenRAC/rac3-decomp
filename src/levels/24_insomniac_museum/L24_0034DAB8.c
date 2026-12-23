#include "common.h"

/* localdecomp:start func_L24_0034DAB8 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0034DAB8;
typedef struct {
    V4_0034DAB8 v;
    u8 pad[0x18 - 0x10];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad2[0x30 - 0x1C];
} Hit_0034DAB8;
typedef struct {
    V4_0034DAB8 velocity;
    s32 owner;
    f32 damage;
    u8 pad18[0x24 - 0x18];
    s32 age;
    u8 pad28[4];
    s32 damage_type;
} Vars_0034DAB8;
typedef struct { u8 pad[0x18]; s32 f18; s32 f1C; u8 f20[1]; } Flags_0034DAB8;

extern Flags_0034DAB8 D_L24_001E8F40;
extern void func_L01_00446780(void *, f32, void *, s32, f32, f32, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00457638(void *, void *, f32, f32, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D4D00(void *, s32, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382468(s32);
extern void func_L01_00451E78(void *, s32, f32);
extern s32 func_L01_00443FB0(void *, s32 *);
extern void func_L01_0030F288(void *, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_0044AF78(void *, void *, s32, f32, f32, f32, s32, s32, s32, f32, s32, s32, f32, f32, f32, s32, s32, s32, s32);
extern void func_003C4C18(void *, f32);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);
extern s32 func_0038DBD8(s32, s32, f32);

/* Update of a thrown object. State 0 flies it under gravity until it hits something or 240
   frames pass, then damages the area; state 1 bursts it, with debris, pickups or sparks
   depending on its class, and removes it. */
void func_L24_0034DAB8(u8 *moby) {
    Vars_0034DAB8 *pvars = *(Vars_0034DAB8 **)(moby + 0x68);
    V4_0034DAB8 point;
    union {
        Hit_0034DAB8 h;
        struct { V4_0034DAB8 d, b; } s;
    } u;
    V4_0034DAB8 push;
    Hit_0034DAB8 damage;
    s32 ammo_kind;
    s32 i;
    s32 j;
    s16 moby_class;
    f32 fa, fb, fc, fd;
    s32 cnt;
    s32 pickup_count;

    pvars->age++;
    if (pvars->age > 0xF0) {
        func_L01_00446780(moby, 0.6f, moby + 0x10, pvars->damage_type, pvars->damage, 0.0f, 0, 1, 0);
        func_L01_004450F0(moby, 1, -1);
    }

    switch (moby[0x20]) {
    case 0:
        point.x = 0.0f;
        point.y = 0.0f;
        point.z = 0.5f;
        func_L01_00457638(moby, &point, 0.174532935f, 0.209439516f, 0.251327425f);
        vec_add_ba(&point, moby + 0x10, &pvars->velocity);
        pvars->velocity.z -= pvars->velocity.w;
        func_L01_00446760(&u.h, moby, pvars->damage_type, pvars->damage, pvars);
        u.h.h1A = *(u16 *)(moby + 0xAA);
        if (func_003D3CB0(moby + 0x10, &point, 0, moby, &u.h) != 0 ||
            func_L01_003FB640(moby + 0x10, 0, moby, 0.4f) != 0) {
            if (D_L24_001E8F40.f18 != 0) {
                if (D_L24_001E8F40.f18 == pvars->owner) {
                    goto fail;
                }
                *(vu0_q *)&push = *(vu0_q *)&pvars->velocity;
                func_0038CE20(&push, &push, 2.0f);
                push.w = 5627.9248f;
                func_L01_00446760(&damage, moby, pvars->damage_type, pvars->damage, &push);
                damage.b18 = 0;
                damage.b19 = 1;
                damage.h1A = *(u16 *)(moby + 0xAA);
                func_003D4D00(D_L24_001E8F40.f20, 0, moby, &damage, 0.4f);
                func_L01_004450F0(moby, 1, -1);
                return;
            } else {
                *(vu0_q *)&push = *(vu0_q *)&pvars->velocity;
                func_0038CE20(&push, &push, 3.0f);
                push.w = 5627.9248f;
                func_L01_00446760(&damage, moby, pvars->damage_type, pvars->damage, &push);
                damage.b18 = 0;
                damage.b19 = 1;
                damage.h1A = *(u16 *)(moby + 0xAA);
                func_003D4D00(D_L24_001E8F40.f20, 0, moby, &damage, 0.6f);
                func_L01_004450F0(moby, 1, -1);
                return;
            }
        }
fail:
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)&point;
        break;
    case 1:
        moby_class = *(s16 *)(moby + 0xAA);
        if (moby_class == 0x1F4 || moby_class == 0x15AF) {
            func_0038CF68(&point, pvars, -0.200000018f);
            fa = 3.0f;
            fb = 6.0f;
            fc = -1.0f;
            fd = 1.0f;
            func_L01_00451E78(moby, func_00382468(3), 0.0f);
            cnt = 3;
            func_L01_00451FE0(moby, 0x25, &point, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            func_0038CF68(&point, pvars, 0.200000018f);
            func_L01_00451FE0(moby, 0x25, &point, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            func_003A52A0(0, 0, moby);
        } else if (moby_class == 0x1FF) {
            func_0038CF68(&point, pvars, -0.200000018f);
            func_L01_00443FB0(moby, &ammo_kind);
            pickup_count = func_L01_00443FB0(moby, &ammo_kind);
            for (i = 0; i < pickup_count; i++) {
                func_L01_0030F288(moby + 0x10, ammo_kind, -1, 0);
            }
            fa = 3.0f;
            fb = 6.0f;
            fc = -1.0f;
            fd = 1.0f;
            cnt = 3;
            func_L01_00451FE0(moby, 0x25, &point, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            func_0038CF68(&point, pvars, 0.200000018f);
            func_L01_00451FE0(moby, 0x25, &point, fa, fb, fa, fb, 0xFF, fc, fc, 0xB4, 0, 0, 0x23, fd, fd, 0, cnt);
            func_003A52A0(0, 0, moby);
        } else {
            func_L01_0044AF78(moby, pvars, 0, 0.0f, 0.0f, 2.0f, 4, 0, 0, 1.0f, -1, 0, 9.0f, 1.0f, 0.0f, 0, -1, 1, 0x1010001);
            for (i = 0; i < 20; i++) {
                f32 ang, r, z;
                V4_0034DAB8 *pp = &point;
                *(vu0_q *)pp = *(vu0_q *)(moby + 0x10);
                func_003C4C18(pp, 0.25f);
                point.z += 0.25f;
                ang = func_00382538();
                r = func_003824E0(1.0f, 8.0f);
                z = func_003824E0(2.0f, 6.0f);
                r *= 0.0200000014f;
                func_0038CE20(&u.s.d, pvars, func_003824E0(0.0f, 0.0f) * 0.0200000014f);
                u.s.d.x += func_0038D098(ang) * r;
                u.s.d.y += func_0038D0B0(ang) * r;
                u.s.d.z += z * 0.0200000014f;
                u.s.b = u.s.d;
                u.s.b.z -= 0.2f;
                for (j = 0; j < 10; j++) {
                    f32 s;
                    s32 c1, c2;
                    s = func_003824E0(0.5f, 1.5f);
                    u.s.d.w = s * 0.125f;
                    u.s.b.w = s * 0.0649999976f;
                    func_003C4C18(&point, 0.125f);
                    func_003C4C18(&u.s.b, 0.0100000007f);
                    c1 = func_0038DBD8(0x8000EEEE, 0x8000FF90, func_003824E0(0.0f, 1.0f));
                    c2 = func_0038DBD8(0xFFEE, 0xFFEE, func_003824E0(0.0f, 1.0f));
                    func_L01_00463378(&point, &u.s.d, &u.s.b, c1, c2, 8, 0x19,
                                      (s32)((func_003824E0(5.0f, 25.0f) * 5.0f + 2.0f) / 6.0f), -1);
                }
            }
        }
        func_003C2880(moby);
        break;
    }
}
/* localdecomp:end func_L24_0034DAB8 */
