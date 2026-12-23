#include "common.h"
#include "vu0.h"

/* declared by functions of L14_0035C810.c, which this file was cut from */
extern s32 func_L14_0035CBA0(s32, u8 *);
extern void func_L14_0035CC40(void *, u8 *);
extern void func_L14_0035CD38(void *, u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern u8 *D_L14_001DF71C;

/* localdecomp:start func_L14_0035CBA0 */
extern u8 *D_L14_001DF71C;
__asm__(".extern D_L14_001DF71C, 16");
__asm__(".extern D_L14_001DD6D8, 4");
__asm__(".extern D_L14_001DD6DC, 4");
__asm__(".extern D_L14_001DD6D4, 4");
__asm__(".extern D_L14_001DD6CC, 4");
extern f32 D_L14_001DD6D8;
extern const f32 D_L14_001DD6DC;
extern f32 D_L14_001DD6D4;
extern const f32 D_L14_001DD6CC;
extern void func_003C41A0(f32 *, void *, f32, f32, f32, f32);
/* Eases the second moby's height up from its rest height. Returns 1 once it is fully raised. */
s32 func_L14_0035CBA0(s32 unused, u8 *pvars) {
    u8 *lift = D_L14_001DF71C + (*(s32 *)(pvars + 0x1C) << 8);
    func_003C41A0((f32 *)(pvars + 0x28), pvars + 0x2C, D_L14_001DD6DC, D_L14_001DD6D8, D_L14_001DD6D8, D_L14_001DD6D4);
    *(f32 *)(lift + 0x18) = *(f32 *)(pvars + 0x24) + *(f32 *)(pvars + 0x28);
    if (fabs_asm(D_L14_001DD6DC - *(f32 *)(pvars + 0x28)) < D_L14_001DD6CC) {
        *(f32 *)(lift + 0x18) = *(f32 *)(pvars + 0x24) + D_L14_001DD6DC;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L14_0035CBA0 */

/* localdecomp:start func_L14_0035CC40 */
extern u16 *D_L14_0021CCE0[];
extern u8 *D_L14_001DF71C;
__asm__(".extern D_L14_001DF71C, 16");
extern s32 D_L14_001DF758;
extern void func_L14_00355FE0(u8 *e);
extern void func_L14_0035F9B0(u8 *e);

/* Walks the moby group named at pvar +4 and shows each member of class 0x1699 or 0x16CA. */
void func_L14_0035CC40(void *unused, u8 *pvars) {
    u16 *entry;
    u8 *member;
    if (*(s32 *)(pvars + 4) == -1)
        return;
    entry = D_L14_0021CCE0[*(s32 *)(pvars + 4)];
    while ((*(s32 *)(pvars + 4) & 0xFF) != 0xFF && *(s32 *)(pvars + 4) <= D_L14_001DF758 && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == D_L14_0021CCE0[*(s32 *)(pvars + 4)])) {
        member = D_L14_001DF71C + ((*entry & 0x7FFF) << 8);
        if (member == 0)
            return;
        switch (*(s16 *)(member + 0xAA)) {
        case 0x1699:
            func_L14_00355FE0(member);
            break;
        case 0x16CA:
            func_L14_0035F9B0(member);
            break;
        }
        entry++;
    }
}
/* localdecomp:end func_L14_0035CC40 */

/* localdecomp:start func_L14_0035CD38 */
extern u16 *D_L14_0021CCE0[];
extern u8 *D_L14_001DF71C;
__asm__(".extern D_L14_001DF71C, 16");
extern s32 D_L14_001DF758;
extern void func_L14_00356098(u8 *);
extern void func_L14_0035FA00(u8 *);
/* Walks the moby group named at pvar +4, sends each member of class 0x1699 or 0x16CA its dismiss
   signal, and forgets the group. */
void func_L14_0035CD38(void *unused, u8 *pvars) {
    u16 *entry;
    u8 *member;
    if (*(s32 *)(pvars + 4) == -1)
        return;
    entry = D_L14_0021CCE0[*(s32 *)(pvars + 4)];
    while ((*(s32 *)(pvars + 4) & 0xFF) != 0xFF && *(s32 *)(pvars + 4) <= D_L14_001DF758 && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == D_L14_0021CCE0[*(s32 *)(pvars + 4)])) {
        member = D_L14_001DF71C + ((*entry & 0x7FFF) << 8);
        if (member == 0)
            break;
        switch (*(s16 *)(member + 0xAA)) {
        case 0x1699:
            func_L14_00356098(member);
            break;
        case 0x16CA:
            func_L14_0035FA00(member);
            break;
        }
        entry++;
    }
    *(s32 *)(pvars + 4) = -1;
}
/* localdecomp:end func_L14_0035CD38 */

/* localdecomp:start func_L14_0035CE38 */
void func_L14_0035CF00(u8 *a0);
s32 func_L01_00447490(u8 *a0, s32 a1, s32 a2);
void func_L01_00439880(u8 *a0, u16 *a1, s32 *a2);
void func_L01_004450F0(u8 *a0, s32 a1, s32 a2);

/* Update of a breakable object: records its bangle mask, waits for a hit, then runs its
   destruction. */
void func_L14_0035CE38(u8 *moby) {
    u16 bangle_mask;
    s32 bangle_count;
    s32 state;

    state = moby[0x20];
    switch (state) {
    case 0:
        func_L01_00439880(moby, &bangle_mask, &bangle_count);
        *(u16 *)(moby + 0x7C) = bangle_mask;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_L01_00447490(moby, -1, 0) != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        func_L14_0035CF00(moby);
        break;
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L14_0035CE38 */

/* localdecomp:start func_L14_0035CF00 */
typedef struct {
    vu0_v4 momentum;
    u8 *attacker;
    s32 flags;
    s32 f28;
    f32 damage;
    s32 f30;
} S_35CF00;
extern u8 D_L14_001D66B0;
extern s32 D_L14_001D67B8;
extern void func_L01_00451FE0(void *, s32, u8 *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D4D00(void *, s32, void *, void *, f32);
extern void func_L01_00459C50(s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_L14_0035D088(u8 *, f32, f32);
extern void func_003C2880(void *);
/* Destroys the object: throws debris, deals area damage if it stands upright, counts it towards
   skill point 0x11 (100 destroyed), drops bolts, spawns effects and removes the moby. */
void func_L14_0035CF00(u8 *moby) {
    S_35CF00 damage;
    vu0_v4 center;
    vu0_v4 *center_ptr;
    S_35CF00 *damage_ptr;
    func_L01_00451FE0(moby, 0x7FFF, &D_L14_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    if (*(f32 *)(moby + 0xE8) == 1.0f) {
        center_ptr = &center;
        damage_ptr = &damage;
        damage.damage = 2.0f;
        damage.momentum = *(vu0_v4 *)(moby + 0xC0);
        damage.attacker = moby;
        damage.f30 = 0;
        func_0038CF68(center_ptr, moby + 0xE0, 0.5f);
        *center_ptr = *(vu0_v4 *)(moby + 0x10);
        damage.flags = 0x8000000;
        center.z += 1.1f;
        func_003D4D00(center_ptr, 0x10, moby, damage_ptr, 1.4f);
    }
    D_L14_001D67B8 = D_L14_001D67B8 + 1;
    if (D_L14_001D67B8 >= 100) {
        func_L01_00459C50(0x11);
    }
    func_L01_00451E78(moby, 1, 0.0f);
    func_L14_0035D088(moby, -0.080000006f, -0.20000002f);
    func_003C2880(moby);
}
/* localdecomp:end func_L14_0035CF00 */

/* localdecomp:start func_L14_0035D088 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_35D088;
typedef struct {
    u8 pad[0x80];
    f32 x;
    f32 y;
} S_35D088_a;
typedef struct {
    u8 pad[0x140];
    f32 x;
    f32 y;
} S_35D088_b;
typedef struct {
    u8 pad[0x5C];
    u8 *p5C;
} S_35D088_c;
extern S_35D088_a D_001A4BE0;
extern S_35D088_b D_L14_001E1F80;
extern S_35D088_c D_L14_0021F958;
extern f32 func_0038D160(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
/* Spawns the particles of the destruction: 15 sprites flying out in random horizontal
   directions, and 40 more when the moby stands upright. */
void func_L14_0035D088(u8 *moby, f32 unused_f12, f32 unused_f13) {
    V4_35D088 up;
    V4_35D088 velocity;
    V4_35D088 position;
    f32 camera_bearing;
    f32 speed;
    f32 angle;
    s32 i;
    u32 color;
    s32 life;
    s32 spin;
    u8 *particle;
    s32 i2;
    u32 color2;
    s32 life2;
    f32 angle2;
    up = *(V4_35D088 *)(moby + 0xC0);
    camera_bearing = func_0038D160(D_001A4BE0.x - D_L14_001E1F80.x, D_001A4BE0.y - D_L14_001E1F80.y);
    for (i = 14; i >= 0; i--) {
        color = 0x625D34;
        speed = func_003824E0(0.0050000003539025784f, 0.012000001035630703f);
        angle = func_0038DAB8(camera_bearing, func_L01_00443A18(0.0f, -6.2831855f));
        velocity.x = func_0038D098(angle) * speed;
        velocity.y = func_0038D0B0(angle) * speed;
        velocity.z = 0.0f;
        position.x = *(f32 *)(moby + 0x10) + func_003824E0(-1.0f, 1.0f);
        position.y = *(f32 *)(moby + 0x14) + func_003824E0(-1.0f, 1.0f);
        position.z = *(f32 *)(moby + 0x18) + 0.5f;
        if (func_00382468(4) != 0) {
            color = 0x4F5C8DC0;
        }
        life = (func_00382498(40, 60) * 5 + 2) / 6;
        spin = func_00382498(-1, -3);
        particle = func_L01_004713C8(&position, &velocity, life, color, spin, 0x3F, 0, 63000.004f, 336000.0f, func_003824E0(-0.5f, -3.0f) * 0.00040000002f, 0);
        if (particle != 0) {
            particle[3] = 0x44;
            particle[2] = D_L14_0021F958.p5C[0];
        }
    }
    if (*(f32 *)(moby + 0xE8) == 1.0f) {
        for (i2 = 39; i2 >= 0; i2--) {
            color2 = 0x625D34;
            position.x = *(f32 *)(moby + 0x10) + func_L01_00443A18(0.0f, 0.15f);
            position.y = *(f32 *)(moby + 0x14) + func_L01_00443A18(0.0f, 0.15f);
            position.z = *(f32 *)(moby + 0x18) + 0.2f;
            angle2 = func_0038DAB8(camera_bearing, func_L01_00443A18(0.0f, -6.2831855f));
            velocity.x = func_0038D098(angle2) * 0.12000000476837158f;
            velocity.y = func_0038D0B0(angle2) * 0.12000000476837158f;
            velocity.z = 0.0f;
            if (func_00382468(3) != 0) {
                color2 = 0x4C777C;
            }
            life2 = (func_00382498(50, 70) * 5 + 2) / 6;
            spin = func_00382498(-2, -4);
            particle = func_L01_004713C8(&position, &velocity, life2, color2, spin, 0x40, 0, 63000.004f, 168000.0f, 0.0f, 0);
            if (particle != 0) {
                particle[2] = D_L14_0021F958.p5C[0];
            }
        }
    }
}
/* localdecomp:end func_L14_0035D088 */
