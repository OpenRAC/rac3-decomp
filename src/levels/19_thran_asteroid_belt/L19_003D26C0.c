#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_003D26C0 */
extern void func_L19_003D2A40(u8 *, void *);
extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L19_003D2BF8();

/* Update of the shot: moves it by the velocity at the start of its pvars, tests for hits and
   removes it once it has hit or its timer at pvars+0x10 runs out. Registers its draw callback. */
void func_L19_003D26C0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 old_pos;
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
    case 1:
        old_pos = *(vu0_v4 *)(moby + 0x10);
        vec_add_ba(moby + 0x10, pvars, moby + 0x10);
        func_L19_003D2A40(moby, &old_pos);
        if (func_0038CAD0(pvars + 0x10)) {
            moby[0x20] = 2;
        }
        break;
    case 2:
        func_003C2880(moby);
        return;
    }
    func_L01_00404A10(func_L19_003D2BF8, moby);
}
/* localdecomp:end func_L19_003D26C0 */

/* localdecomp:start func_L19_003D2788 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3D2788;
typedef struct { V4_3D2788 dir; s32 x10; s32 x14; s32 x18; f32 x1C; void *x20; s32 x24; } D_3D2788;
typedef struct {
    u8 pad0[0x10]; V4_3D2788 pos; u8 x20; u8 pad21[0xF]; u8 x30; u8 pad31; s16 x32; u8 pad34[0x34];
    D_3D2788 *x68; u8 pad6C[0x54]; V4_3D2788 xC0; V4_3D2788 xD0; V4_3D2788 xE0;
} M_3D2788;
__asm__(".extern D_L19_001DEB50, 4");
__asm__(".extern D_L19_001DEB54, 4");
__asm__(".extern D_L19_001DEB58, 4");
__asm__(".extern D_L19_001DEB5C, 4");
__asm__(".extern D_L19_001DEB60, 4");
__asm__(".extern D_L19_001DEB80, 4");
__asm__(".extern D_L19_001DEBA0, 4");
__asm__(".extern D_L19_001DEBC0, 4");
extern f32 D_L19_001DEB50;
extern f32 D_L19_001DEB54;
extern f32 D_L19_001DEB58;
extern f32 D_L19_001DEB5C;
extern s32 D_L19_001DEB60;
extern s32 D_L19_001DEB64;
extern f32 D_L19_001DEB80;
extern f32 D_L19_001DEBA0;
extern s32 D_L19_001DEBC0;
extern u8 D_L19_001D66F0[8];
extern void func_003C5180(void *, void *, s32);
extern u8 *func_003C24B0(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_00382580(void *, f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_00474078(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_00470C78(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                             void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);

/* Spawns a shot (class 0x1DE0) at pos flying along dir, with its muzzle particles. Stores the
   owner, the damage and a flag that, when zero, halves the push on whatever it hits. Returns the
   moby, or 0. */
M_3D2788 *func_L19_003D2788(void *owner, u8 *pos, V4_3D2788 *dir, f32 damage, s32 full_push) {
    V4_3D2788 up;
    V4_3D2788 forward;
    V4_3D2788 ray_velocity;
    M_3D2788 *shot;
    D_3D2788 *pvars;
    s32 i;

    func_003C5180(pos, &up, 1);
    shot = (M_3D2788 *)func_003C24B0(0x1DE0, 0x30);
    if (shot != 0) {
        pvars = shot->x68;
        pvars->x10 = 0x14D;
        shot->x30 = 0xFF;
        shot->x32 = 0xFF;
        shot->x20 = 0;
        shot->pos = *(V4_3D2788 *)pos;
        pvars->dir = *dir;
        pvars->x1C = damage;
        pvars->x18 = 0;
        pvars->x14 = 0;
        func_0038CF68(&forward, dir, 1.0f);
        shot->xC0 = forward;
        func_0038CE90(&shot->xD0, &shot->xC0, &up);
        func_0038CF68(&shot->xD0, &shot->xD0, 1.0f);
        func_0038CE90(&shot->xE0, &shot->xD0, &shot->xC0);
        shot->xC0.w = shot->xD0.w = shot->xE0.w = 0.0f;
        pvars->x20 = owner;
        pvars->x24 = full_push;
        for (i = 0; i < 10; i++) {
            func_00382580(&ray_velocity, 0.100000009f, 0.200000018f);
            func_L01_00474078(pos, &ray_velocity, (func_00382498(10, 0x19) * 5 + 2) / 6, D_L19_001DEB50, D_L19_001DEB54,
                              D_L19_001DEB58, D_L19_001DEB5C, D_L19_001DEB60, D_L19_001DEB64, 0, 0);
        }
        for (i = 0; i < 4; i++)
            func_L01_0046B458(pos, 0xC, (&D_L19_001DEB80)[i], (&D_L19_001DEBA0)[i], (&D_L19_001DEB60)[i],
                              2, 1, D_L19_001D66F0, 0.0f, 1);
        for (; i < 7; i++)
            func_L01_00470C78(pos, 0x11, (&D_L19_001DEB80)[i], (&D_L19_001DEBA0)[i], (&D_L19_001DEB60)[i], 2, 2,
                              D_L19_001D66F0, 0, (&D_L19_001DEBC0)[i - 4], 6, 1);
    }
    return shot;
}
/* localdecomp:end func_L19_003D2788 */

/* localdecomp:start func_L19_003D2A40 */
typedef struct { u8 p0[0x18]; u8 *f18; } S_3D2A40g;
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446A70(s32, s32, s32, s32, s32, f32);
extern void func_L19_003D2DD8(void *, s32, s32, s32, void *);
extern u8 *D_L19_001E8E58[];
extern S_3D2A40g D_L19_001E8E40;
__asm__(".extern D_L19_001DEBCC, 4");
extern f32 D_L19_001DEBCC;
__asm__(".extern D_L19_001DEBD0, 4");
extern f32 D_L19_001DEBD0;
__asm__(".extern D_L19_001DEBD4, 4");
extern f32 D_L19_001DEBD4;

/* Tests the shot's path from its old position for a hit. A damageable moby of another class than
   the owner gets damage queued; any hit ends the shot with an impact burst, except on a moby
   that cannot be damaged. */
void func_L19_003D2A40(u8 *moby, void *old_pos) {
    u8 *pvars;
    u8 *position;
    s32 line_hit;
    u8 *other;
    u8 *hit_moby;
    f32 push[4];
    position = moby + 0x10;
    pvars = *(u8 **)(moby + 0x68);
    func_L01_004CB320();
    line_hit = func_003D3CB0(old_pos, position, 0, moby, 0);
    if (line_hit != 0) {
        other = D_L19_001E8E58[0];
        if (other != 0 && *(s16 *)(other + 0xAA) == 0x186D && other[0x20] != 2 && other[0x20] != 5) {
            other[0x20] = 4;
        }
    }
    func_L01_004CB358();
    if (line_hit == 0) {
        if (func_L01_003FB640(moby + 0x10, 0, moby, D_L19_001DEBD4) == 0) {
            return;
        }
    }
    hit_moby = D_L19_001E8E40.f18;
    if (hit_moby != 0) {
        other = *(u8 **)(pvars + 0x20);
        if (hit_moby != other && (*(u16 *)(hit_moby + 0x34) & 0x4000) && *(s16 *)(hit_moby + 0xAA) != *(s16 *)(other + 0xAA)) {
            f32 f = D_L19_001DEBCC;
            if (*(s32 *)(pvars + 0x24) == 0) {
                f = f * 0.5f;
            }
            func_0038CF68(push, pvars, f);
            push[2] = D_L19_001DEBD0;
            push[3] = 5627.9248f;
            func_L01_00446A70((s32)D_L19_001E8E40.f18, (s32)moby, 0x10001, (s32)(moby + 0x10), (s32)push, *(f32 *)(pvars + 0x1C));
            func_L19_003D2DD8(moby + 0x10, 0xA, 2, 1, moby);
        }
        if (D_L19_001E8E40.f18 != 0) {
            moby[0x20] = 2;
            return;
        }
    }
    func_L19_003D2DD8(moby + 0x10, 0xF, 5, 0, moby);
    moby[0x20] = 2;
}
/* localdecomp:end func_L19_003D2A40 */

/* localdecomp:start func_L19_003D2BF8 */
typedef int u128_t_3D2BF8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3D2BF8;
__asm__(".extern D_L19_001DEBE8, 4");
__asm__(".extern D_L19_001DEBD8, 4");
__asm__(".extern D_L19_001DEC18, 4");
__asm__(".extern D_L19_001DEC28, 4");
__asm__(".extern D_L19_001DEBF8, 4");
__asm__(".extern D_L19_001DEC08, 4");
extern u32 D_L19_001DEBE8;
extern u32 D_L19_001DEBEC;
extern u32 D_L19_001DEBF0;
extern f32 D_L19_001DEBD8;
extern f32 D_L19_001DEBDC;
extern f32 D_L19_001DEBE0;
extern u32 D_L19_001DEC18;
extern u32 D_L19_001DEC1C;
extern u32 D_L19_001DEC20;
extern s32 D_L19_001DEC28;
extern s32 D_L19_001DEC2C;
extern s32 D_L19_001DEC30;
extern f32 D_L19_001DEBF8;
extern f32 D_L19_001DEBFC;
extern f32 D_L19_001DEC00;
extern f32 D_L19_001DEC08;
typedef struct { f32 a; f32 b; } P_3D2BF8;
__asm__(".extern D_L19_001DEC0C, 16");
extern P_3D2BF8 D_L19_001DEC0C;
extern f32 func_0038CEA8(void *);
extern f32 func_00382538(void);
extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
extern void func_L01_0040A4A0(void *, void *, s32, u32, s32, s32, f32, f32, f32);

/* Draw callback of the shot: three camera-facing quads at random rolls and, once it has flown
   more than one unit, three scrolling trails. */
void func_L19_003D2BF8(u8 *moby) {
    u8 *pvars;
    V4_3D2BF8 offset;

    *(u128_t_3D2BF8 *)&offset = 0;
    pvars = *(u8 **)(moby + 0x68);
    offset.w = 1.0f;
    *(f32 *)(pvars + 0x14) = *(f32 *)(pvars + 0x14) - 0.1f;
    if (*(f32 *)(pvars + 0x14) <= -8.0f)
        *(f32 *)(pvars + 0x14) = *(f32 *)(pvars + 0x14) + 8.0f;
    *(f32 *)(pvars + 0x18) = *(f32 *)(pvars + 0x18) + func_0038CEA8(pvars);
    func_003D9508(moby + 0x10, 0x31, D_L19_001DEBE8, 1, D_L19_001DEBD8, 0.0f, func_00382538());
    func_003D9508(moby + 0x10, 0x31, D_L19_001DEBEC, 0, D_L19_001DEBDC, 0.0f, func_00382538());
    func_003D9508(moby + 0x10, 0x2F, D_L19_001DEBF0, 1, D_L19_001DEBE0, 0.0f, func_00382538());
    if (1.0f < *(f32 *)(pvars + 0x18)) {
        func_L01_0040A4A0(moby, &offset, 1, D_L19_001DEC18, D_L19_001DEC28, 0x17, D_L19_001DEBF8, D_L19_001DEC08, *(f32 *)(pvars + 0x14));
        func_L01_0040A4A0(moby, &offset, 1, D_L19_001DEC1C, D_L19_001DEC2C, 0x17, D_L19_001DEBFC, D_L19_001DEC0C.a, *(f32 *)(pvars + 0x14));
        func_L01_0040A4A0(moby, &offset, 1, D_L19_001DEC20, D_L19_001DEC30, 0x17, D_L19_001DEC00, D_L19_001DEC0C.b, *(f32 *)(pvars + 0x14));
    }
}
/* localdecomp:end func_L19_003D2BF8 */

/* localdecomp:start func_L19_003D2DD8 */
typedef int u128_t_3D2DD8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3D2DD8;
__asm__(".extern D_L19_001DEC38, 4");
__asm__(".extern D_L19_001DEC40, 4");
__asm__(".extern D_L19_001DEC44, 4");
__asm__(".extern D_L19_001DEC48, 4");
__asm__(".extern D_L19_001DEC4C, 4");
__asm__(".extern D_L19_001DEC50, 4");
__asm__(".extern D_L19_001DEC54, 4");
__asm__(".extern D_L19_001DEC58, 4");
extern s32 D_L19_001DEC38;
extern s32 D_L19_001DEC3C;
extern f32 D_L19_001DEC40;
extern f32 D_L19_001DEC44;
extern f32 D_L19_001DEC48;
extern f32 D_L19_001DEC4C;
extern f32 D_L19_001DEC50;
extern f32 D_L19_001DEC54;
extern f32 D_L19_001DEC58;
extern V4_3D2DD8 D_L19_001E2080;
extern V4_3D2DD8 D_001A4EC0;
extern u8 *D_L19_0021EED8[];
extern f32 func_L01_00443A18(f32, f32);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038D890(void *, f32, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern u8 *func_L01_004708C8(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);

/* Impact effect at a point: sparks thrown within 60 degrees of the direction to the camera,
   puffs of dark smoke and two glows. The glows move the caller's point towards the camera as
   they are placed. A non-zero flag picks the lower of two ranges for one glow argument (probably
   its life). The last argument is unused. */
void func_L19_003D2DD8(void *position, s32 smoke_count, s32 spark_count, s32 flag, void *moby) {
    V4_3D2DD8 *point = position;
    V4_3D2DD8 axis;
    V4_3D2DD8 velocity;
    V4_3D2DD8 to_camera;
    V4_3D2DD8 spawn;
    V4_3D2DD8 offset;
    V4_3D2DD8 glow_pos;
    s32 spin;
    s32 k;
    s32 i, j;
    s32 one;
    s32 life;
    f32 size;
    f32 yaw;
    f32 pitch;
    u8 *smoke;
    u8 *smoke_data;
    u8 *glow;

    *(u128_t_3D2DD8 *)&axis = 0;
    axis.z = 1.0f;
    axis.w = 1.0f;
    vec_sub_ab(&to_camera, &D_L19_001E2080, point);
    for (i = 0; i < spark_count; i++) {
        {
            spawn = *point;
            spawn.x += func_L01_00443A18(0.0f, 0.05f);
            spawn.y += func_L01_00443A18(0.0f, 0.05f);
            spawn.z += func_L01_00443A18(0.0f, 0.05f);
            spin = func_00382468(2);
            if (spin == 0)
                spin--;
            func_0038D890(&velocity, func_003824E0(-1.0471976f, 1.0471976f), &to_camera, &axis);
            func_0038CF68(&velocity, &velocity, func_003824E0(D_L19_001DEC40, D_L19_001DEC44) * 0.020000001f);
            velocity.z = func_003824E0(D_L19_001DEC48, D_L19_001DEC4C) * 0.020000001f;
            func_L01_0046B458((u8 *)&spawn, 0x32, func_003824E0(D_L19_001DEC54, D_L19_001DEC58), D_L19_001DEC58,
                              D_L19_001DEC38, 0, spin, &velocity, D_L19_001DEC50 * 1.44f, 0);
        }
    }
    for (j = 0; j < smoke_count; j++) {
        {
            func_0038CE20(&spawn, &D_001A4EC0, -(func_003824E0(0.1f, 1.5f) * 0.020000001f));
            k = (s32)func_L01_00443A18(1.0f, 2.0f);
            size = func_003824E0(0.15f, 0.35f) * 210000.0f;
            offset.x = point->x + func_L01_00443A18(0.0f, 0.1f);
            offset.y = point->y + func_L01_00443A18(0.0f, 0.1f);
            offset.z = point->z + func_L01_00443A18(0.0f, 0.1f);
            smoke = func_L01_004669B0(&offset, 0.0f, 1.0f, 1.01f, size, k, &spawn, 0x7F202020, 0);
            if (smoke != 0) {
                *(s16 *)(smoke + 0xA) = 0x4B;
                smoke_data = smoke + 0x20;
                smoke[0x3] = 0x44;
                smoke[0x9] = 0x44;
                *(f32 *)(smoke_data + 0x1C) = 4.0f;
                *(s32 *)(smoke_data + 0x4) = 3;
                smoke_data[0xA] = 0x30;
                smoke_data[0xB] = smoke[0xA];
            }
        }
    }
    one = 1;
    for (j = 0; j < 2; j++) {
        pitch = func_003824E0(-0.9599311f, -1.3962634f);
        yaw = func_00382538();
        func_00382760(&spawn, func_003824E0(0.0f, 0.5f) * 0.020000001f, yaw, pitch);
        vec_sub_ab(&offset, &D_L19_001E2080, point);
        func_0038CF68(&offset, &offset, 0.3f);
        vec_add_ba(point, point, &offset);
        size = func_003824E0(20000.0f, 75000.0f);
        glow_pos.x = point->x + func_L01_00443A18(0.0f, 0.02f);
        glow_pos.y = point->y + func_L01_00443A18(0.0f, 0.02f);
        glow_pos.z = point->z + func_L01_00443A18(0.01f, 0.05f);
        if (flag)
            glow = func_L01_004708C8(&glow_pos, &spawn, D_L19_001DEC38, D_L19_001DEC3C, size, 0.1f, func_00382498(8, 0x11), 1, 1, -1, one);
        else
            glow = func_L01_004708C8(&glow_pos, &spawn, D_L19_001DEC38, D_L19_001DEC3C, size, 0.1f, func_00382498(0x15, 0x32), 1, 1, -1, one);
        if (glow != 0)
            glow[2] = D_L19_0021EED8[0x16C / 4][1];
    }
}
/* localdecomp:end func_L19_003D2DD8 */
