#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L03_003C81D0 */
typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;
    u8 pad90[0x98 - 0x90];
    f32 f98;
    u8 pad9C[0x238 - 0x9C];
    s32 f238;
    u8 pad23C[0x360 - 0x23C];
    s32 f360;
    u8 pad364[0x1228 - 0x364];
    s32 f1228;
    u8 pad122C[0x1318 - 0x122C];
    s32 f1318;
    u8 pad131C[0x25C0 - 0x131C];
    u8 *moby;
    s32 state;
    u8 pad25C8[0x25E4 - 0x25C8];
    u8 body_kind;
    u8 pad25E5[0x25F8 - 0x25E5];
    s32 f25F8;
    u8 pad25FC[0x2604 - 0x25FC];
    s32 f2604;
    u8 pad2608[0x288C - 0x2608];
    s16 f288C;
    u8 pad288E[0x2920 - 0x288E];
} Hero_003C81D0;
extern Hero_003C81D0 D_001A4BE0_003C81D0;
extern u8 *D_001D52FC;
extern u8 D_001A30B0[];
extern u8 D_001425C0[];
extern s32 D_001427F0[];
extern s16 D_001426A0[];
extern s32 D_L03_002428C0[];
extern s32 D_L03_002E52F0[];
extern f32 D_L03_001DEEA0[] __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DEEA0, 4");
typedef struct {
    u8 pad0[0x8A];
    u16 max;
    u8 pad8C[0xF0 - 0x8C];
} __attribute__((aligned(16))) R_003C81D0;
extern R_003C81D0 D_L03_002C49C0[];
typedef struct {
    s32 list[4];
    s32 timer;
    s32 f14;
    u8 f18[4];
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
} M_003C81D0;

extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_005003D0(s32, s32);
extern s32 func_0038CAD0(void *);
extern f32 func_L01_0040E570(void *, void *);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern f32 func_L01_004C93D8(void);
extern void func_L01_004C94B0(void);
extern s32 func_L01_004561B8(void *);
extern void func_L03_003C8900(void);
extern void func_L03_003C8918(u8 *m);
extern void func_0038D000(void *, void *, void *);
extern void func_L01_00511A40(void *, s32, f32);
extern s32 func_L01_00511A98(void);
extern void func_L01_00504E38(s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_00381CB0(void);
extern s32 func_L01_005147A8(s32);
extern void func_L01_00425978(s32);
extern void func_003A0EC0(s32, s32, s32, s32, s32);
extern void func_L02_003C5DC0(s32);
extern void func_L01_003EC9E0(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern void func_L01_00451DB8(void *, void *, s32, s32, f32);

/* Updates a station the hero can use: a prompt (text 0x8BB) near it, then he is walked into
   place, the worn skin is removed and screen 5 (page 3) opens. Picking one of the four entries
   switches on the linked effect for that entry and plays a spray of sparks; otherwise the skin
   is restored. Pressing the button while he holds Shield Charger points also turns them back
   into one round of item 0x16. */
void func_L03_003C81D0(u8 *moby) {
    M_003C81D0 *pvars = *(M_003C81D0 **)(moby + 0x68);
    s32 walk_status;
    s32 t;
    u8 *slot;
    s32 sound_slot;
    f32 hero_yaw;

    switch (moby[0x20]) {
    case 0:
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.65f;
        *(f32 *)(moby + 0x48) = 0.5f;
        pvars->timer = 0;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (pvars->f14 != 0 && D_001A4BE0_003C81D0.state != 0x74) {
            pvars->f14 = 0;
            func_L01_005003D0(0, 0);
            D_001A4BE0_003C81D0.f25F8 = pvars->f1C;
            D_001A4BE0_003C81D0.f2604 = pvars->f20;
        }
        if (D_001A4BE0_003C81D0.body_kind == 0 && D_001A4BE0_003C81D0.f288C == 0 && func_0038CAD0(&pvars->timer) &&
            D_L03_002E52F0[0] == 0 && D_L03_002E52F0[9] == -1 &&
            func_L01_0040E570(moby + 0x10, &D_001A4BE0_003C81D0.pos) < 1.5f && D_001A4BE0_003C81D0.f360 != 0) {
            hero_yaw = D_001A4BE0_003C81D0.f98;
            if (-1.5707964f < hero_yaw && hero_yaw < 1.5707964f) {
                func_L01_00452560(0, 1, 0x8BB, 1, 0, 0, 0);
                if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
                    if (func_L01_004C93D8() != 0.0f) {
                        R_003C81D0 t;
                        func_L01_004C94B0();
                        D_001427F0[0x16]++;
                        t = D_L03_002C49C0[D_001425C0[0x16]];
                        if (t.max < D_001427F0[0x16]) {
                            D_001427F0[0x16] = t.max;
                        }
                    }
                    func_L01_004450F0(moby, 3, -1);
                }
            }
        }
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            *(vu0_v4 *)(&D_001A4BE0_003C81D0.pos) = *(vu0_v4 *)(moby + 0x10);
            D_001A4BE0_003C81D0.pos.z += 0.2f;
            func_L01_005003D0(0x74, 1);
            pvars->timer = 0x2A;
        }
        ((void (*)(u8 *))func_L03_003C8900)(moby);
        if (func_0038CAD0(&pvars->timer)) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        D_001A4BE0_003C81D0.f238 = 0x25;
        if (func_L01_004561B8(moby)) {
            vu0_v4 goal;
            pvars->f1C = D_001A4BE0_003C81D0.f1228;
            pvars->f20 = D_001A4BE0_003C81D0.f1318;
            func_0038D000(&goal, D_L03_001DEEA0, moby + 0xC0);
            vec_add_ab(&goal, &goal, moby + 0x10);
            func_L01_00511A40(&goal, 0, *(f32 *)(moby + 0xF8));
        }
        walk_status = func_L01_00511A98();
        if (walk_status == 2 && D_001A4BE0_003C81D0.moby[0x42] == D_001A4BE0_003C81D0.moby[0x43]) {
            D_001A4BE0_003C81D0.f2604 = walk_status;
            D_001A4BE0_003C81D0.f25F8 = 1;
            func_L01_004450F0(moby, 4, -1);
            break;
        }
        if ((*(u16 *)(moby + 0x96))++ >= 0xFB) {
            func_L01_00504E38(0);
            D_001A4BE0_003C81D0.f25F8 = pvars->f1C;
            D_001A4BE0_003C81D0.f2604 = pvars->f20;
            func_L01_004450F0(moby, 1, -1);
        } else if (walk_status == 0) {
            D_001A4BE0_003C81D0.f25F8 = pvars->f1C;
            D_001A4BE0_003C81D0.f2604 = pvars->f20;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            func_L01_005003D0(0x74, 1);
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 0);
            }
            moby[0xBC] = 0;
        }
        ((void (*)(u8 *))func_L03_003C8900)(moby);
        if (moby[0x60] & 2) {
            if (moby[0x43] != 2) {
                func_003C3A10(moby, 2, 0, 0);
            }
            pvars->f28 = func_00381CB0();
            func_L01_005147A8(0);
            if (func_00381CB0() != pvars->f28) {
                func_L01_00425978(D_001426A0[0]);
            }
            ((s32 (*)(s32, s32, s32, s32, s32))func_003A0EC0)(5, 1, 3, 0, 0);
            moby[0xBC] = 1;
        } else if ((t = moby[0xBC]) == 1) {
            func_L01_005003D0(0x74, 1);
            if (D_L03_002428C0[0x768 / 4] != 0) {
                func_L02_003C5DC0(pvars->list[D_L03_002428C0[0x768 / 4] - 1]);
                func_L01_003EC9E0(pvars->list[D_L03_002428C0[0x768 / 4] - 1]);
                D_L03_002428C0[0x768 / 4] = 0;
                pvars->f14 = t;
                if (pvars->f24 == -1 || *(u8 **)((slot = D_001A30B0 + (pvars->f24 << 7)) + 0xDC) != moby || slot[0xD0] == 0) {
                    pvars->f24 = func_003A52A0(4, 4, moby);
                }
                func_003A52A0(5, 0, moby);
                func_L01_004450F0(moby, 5, -1);
            } else {
                if (moby[0x43] != 3) {
                    func_003C3A10(moby, 3, 0, 0);
                }
                pvars->f14 = 0;
                if (func_00381CB0() != pvars->f28) {
                    func_L01_005147A8(pvars->f28);
                    func_L01_00425978(D_001426A0[0]);
                }
                func_L01_004450F0(moby, 6, -1);
            }
        }
        break;
    case 5:
        if (func_L01_004561B8(moby)) {
            func_L01_00425978(D_001426A0[0]);
            pvars->timer = 0xB7;
        }
        ((void (*)(u8 *))func_L03_003C8900)(moby);
        func_L03_003C8918(moby);
        if (func_0038CAD0(&pvars->timer)) {
            sound_slot = pvars->f24;
            if (sound_slot != -1 && *(u8 **)((slot = D_001A30B0 + (sound_slot << 7)) + 0xDC) == moby && slot[0xD0] != 0) {
                func_003A4F28(sound_slot);
            }
            pvars->f24 = -1;
            if (moby[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 0);
            }
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    case 6:
        ((void (*)(u8 *))func_L03_003C8900)(moby);
        if (moby[0x60] & 2) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 0);
            }
            pvars->timer = pvars->f14 ? 200 : 100;
            if (pvars->f14 == 0) {
                func_L01_005003D0(0, 0);
                D_001A4BE0_003C81D0.f25F8 = pvars->f1C;
                D_001A4BE0_003C81D0.f2604 = pvars->f20;
            }
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    if (moby[0x31] != 0) {
        func_L01_00451DB8(moby, pvars->f18, 0x7FA0A0A0, 0x7F505050, 0.16755162f);
    }
}
/* localdecomp:end func_L03_003C81D0 */

/* localdecomp:start func_L03_003C8900 */
extern u8 D_001A4BE0[];
/* Writes 2 to the hero's word at +0x238 and halfword at +0x222; the station calls it every frame
   while it holds him. */
void func_L03_003C8900(void) {
    u8 *p = D_001A4BE0;
    s32 v = 2;
    *(s32 *)(p + 568) = v;
    *(s16 *)(p + 546) = v;
}
/* localdecomp:end func_L03_003C8900 */

/* localdecomp:start func_L03_003C8918 */
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_00382580(void *, f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L03_00458A70(void *, void *, f32, s32, s32, s32);
extern s32 D_L03_001DF4C0;

/* Emits rising particles from a ring of radius 1.05 around the moby, filling a quarter of its 16
   points each frame. */
void func_L03_003C8918(u8 *moby) {
    s32 i;
    f32 angle;
    f32 size;
    s32 life;
    vu0_v4 pos;
    vu0_v4 velocity;

    for (i = 0; i < 16; i++) {
        angle = 0.0f;
        if ((D_L03_001DF4C0 & 3) != (i & 3)) {
            continue;
        }
        angle = func_0038DAB8(angle, (f32)i * 6.2831855f * 0.0625f);
        pos.x = func_0038D098(angle) * 1.05f;
        pos.y = func_0038D0B0(angle) * 1.05f;
        *(s32 *)&pos.z = 0;
        vec_add_ab(&pos, moby + 0x10, &pos);
        func_00382580(&velocity, 0.004f, 0.008f);
        velocity.z += func_003824E0(0.026f, 0.032f);
        size = func_003824E0(0.1f, 0.25f);
        life = (func_00382498(15, 30) * 5 + 2) / 6;
        func_L03_00458A70(&pos, &velocity, size, life, func_00382498(-8, 8), 0x60FFFFFF);
    }
}
/* localdecomp:end func_L03_003C8918 */

/* localdecomp:start func_L03_003C8AC0 */
extern u8 D_001A4BE0[];
extern u8 *D_001D52FC;
extern s32 D_L03_002428C0_003C8AC0[];
extern f32 D_L03_001DEED0_003C8AC0;
extern f32 D_L03_001DEED4_003C8AC0;
extern f32 D_L03_001DEED8_003C8AC0;
extern void func_L01_00450DE8_003C8AC0(void *, void *, f32, f32, f32);
extern f32 func_L01_0040E570_003C8AC0(void *, void *);
extern void func_L01_00452560_003C8AC0(s32, s32, s32, s32, s32, s32, s32);
extern void func_003A0EC0(s32, s32, s32, s32, s32);
extern void func_L01_004450F0_003C8AC0(void *, s32, s32);
extern s32 func_L01_004561B8_003C8AC0(void *);
extern s32 func_0038CAD0(void *);
extern void func_L01_00443B88_003C8AC0(void *, f32, f32);
extern f32 func_0038CED8(void *);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L03_00458A70_003C8AC0(void *, void *, f32, s32, s32, s32);
extern void func_L01_00451DB8_003C8AC0(void *, void *, s32, s32, f32);
extern void func_L03_003C8F78_003C8AC0(u8 *o);

/* Updates a second usable station: near it a prompt (text 0x8BC) opens screen 5 (page 2). When
   that screen signals back, it sprays drifting colored particles around itself, 30 on the first
   frame and then 5 a frame until its 100-frame timer runs out. */
void func_L03_003C8AC0(u8 *moby) {
    u8 *pvars;
    vu0_v4 p;
    vu0_v4 velocity;
    vu0_v4 prompt_pos;
    s32 count;
    s32 i;
    f32 len;
    f32 x;
    f32 y;
    f32 hero_yaw;
    s32 color;
    s32 blue;
    s32 green;
    s32 life;
    f32 size;

    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        func_L01_004450F0_003C8AC0(moby, 1, -1);
        break;
    case 1:
        func_L01_00450DE8_003C8AC0(moby, &prompt_pos, D_L03_001DEED0_003C8AC0, D_L03_001DEED4_003C8AC0, D_L03_001DEED8_003C8AC0);
        if (D_001A4BE0[0x25E4] == 0 && *(s16 *)(D_001A4BE0 + 0x288C) == 0 &&
            func_L01_0040E570_003C8AC0(&prompt_pos, D_001A4BE0 + 0x80) < 1.44f && *(s32 *)(D_001A4BE0 + 0x360) != 0) {
            hero_yaw = *(f32 *)(D_001A4BE0 + 0x98);
            if (-3.1415927f < hero_yaw && hero_yaw < 0.0f) {
                func_L01_00452560_003C8AC0(0, 1, 0x8BC, 1, 0, 0, 0);
                if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
                    func_003A0EC0(5, 1, 2, 0, 0);
                }
            }
        }
        if (D_L03_002428C0_003C8AC0[0x76C / 4] != 0) {
            D_L03_002428C0_003C8AC0[0x76C / 4] = 0;
            func_L01_004450F0_003C8AC0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8_003C8AC0(moby)) {
            count = 30;
            *(s32 *)pvars = 100;
        } else {
            count = 5;
            if (func_0038CAD0(pvars)) {
                func_L01_004450F0_003C8AC0(moby, 1, -1);
            }
        }
        for (i = 0; i < count; i++) {
            func_L01_00443B88_003C8AC0(&velocity, 0.020000001f, 0.040000002f);
            len = func_0038CED8(&velocity);
            if (func_00382468(2)) {
                p.x = func_003824E0(-3.0f, 3.0f) + func_003824E0(0.3f, 1.0f) * velocity.x / len + 2.4f;
                p.y = func_003824E0(0.3f, 1.0f) * velocity.y / len + -1.4f;
            } else {
                p.x = func_003824E0(0.3f, 1.0f) * velocity.x / len + 2.4f;
                x = func_003824E0(-0.5f, 3.0f);
                y = func_003824E0(-0.5f, 4.0f);
                p.y = x + y + func_003824E0(0.3f, 1.0f) * velocity.y / len;
            }
            p.z = func_003824E0(0.5f, 3.0f);
            vec_add_ba(&p, &p, moby + 0x10);
            blue = func_00382468(0x7F);
            green = func_00382468(0x7F);
            color = func_0038DBD8(0x7F000000 | (blue << 16) | (green << 8) | func_00382468(0x7F), 0x7FB0B0B0, 0.8f);
            size = func_003824E0(1.2f, 2.4f);
            life = (func_00382498(30, 80) * 5 + 2) / 6;
            func_L03_00458A70_003C8AC0(&p, &velocity, size, life, func_00382498(-4, 4), color);
        }
        break;
    }
    if (moby[0x31] != 0) {
        func_L01_00451DB8_003C8AC0(moby, pvars + 4, 0x7FA0A0A0, 0x7F505050, 0.16755162f);
    }
    func_L03_003C8F78_003C8AC0(moby);
}
/* localdecomp:end func_L03_003C8AC0 */

/* localdecomp:start func_L03_003C8F78 */
#include "vu0.h"

extern s32 func_0038CAD0(void *);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CDF8(void *, void *, void *, f32);
extern s32 func_00382468(s32);
extern void func_L01_0046C470_003C8F78(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern f32 D_L03_001DEEB0_003C8F78[] __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DEEB0_003C8F78, 4");
extern f32 D_L03_001DEEC0_003C8F78[] __attribute__((section(".sdata")));
__asm__(".extern D_L03_001DEEC0_003C8F78, 4");
extern u8 D_L03_001D66B0_003C8F78[] __attribute__((section(".sdata")));

typedef struct { u8 pad[8]; f32 vel[2]; f32 pos[2]; s32 tm[2]; } M_3C8F78_003C8F78;

/* Drives two glints that each travel along the line between two fixed points, the second offset
   in y, restarting at random intervals with a random speed. */
void func_L03_003C8F78(u8 *moby) {
    M_3C8F78_003C8F78 *pvars = *(M_3C8F78_003C8F78 **)(moby + 0x68);
    s32 i;
    f32 progress;
    f32 size;
    vu0_v4 pos;

    for (i = 0; i < 2; i++) {
        if (func_0038CAD0(&pvars->tm[i])) {
            pvars->tm[i] = func_00382498(0xA7, 0x14D);
            pvars->pos[i] = 0.0f;
            pvars->vel[i] = func_003824E0(0.020000001f, 0.060000002f);
        }
        progress = pvars->pos[i] += pvars->vel[i];
        if (progress > 0.0f && progress <= 1.0f) {
            func_0038CDF8(&pos, D_L03_001DEEB0_003C8F78, D_L03_001DEEC0_003C8F78, progress);
            pos.y += (f32)i * 0.3f;
            size = func_003824E0(0.3f, 0.7f);
            func_L01_0046C470_003C8F78(&pos, D_L03_001D66B0_003C8F78, 0x4010A090, size, 2, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
}
/* localdecomp:end func_L03_003C8F78 */
