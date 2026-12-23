#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L33_00350818 */
typedef struct {
    u8 pad0[0x14];
    u8 damage;
    u8 pad15[0x3B];
    vu0_v4 position;
    vu0_v4 velocity;
    u8 pad70[8];
    s32 timer;
    u8 pad7C[4];
    vu0_v4 target_position;
    f32 target_yaw;
    s32 turn_speed;
    s32 trigger_moby_index;
    s32 jump_cuboid;
    s32 wake_cuboid;
    u8 padA4[8];
    s32 alt_wake_cuboid;
    s32 ledge_cooldown;
    f32 accel;
    f32 max_speed;
    f32 turn_accel;
    f32 max_turn_speed;
} Vars_00350818;

typedef struct {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x30];
    u16 mode_bits;
} Ref_00350818;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[2];
    u8 f23;
    Ref_00350818 *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0xC];
    u8 f42;
    u8 f43;
    u8 pad44[4];
    f32 f48;
    u8 pad4C[0x14];
    u8 flags;
    u8 pad61[7];
    Vars_00350818 *vars;
    u8 pad6C[0x2A];
    u16 f96;
    s32 f98;
    u8 pad9C[0xE];
    s16 oclass;
    u8 padAC[0x4C];
    f32 yaw;
} Moby_00350818;

typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;
    u8 pad90[0x25C0 - 0x90];
    Moby_00350818 *p25C0;
} Hero_00350818;

typedef struct {
    vu0_v4 pos;
    u8 pad10[0x2540 - 0x10];
    Moby_00350818 *p2540;
} HeroPos_00350818;

extern Hero_00350818 D_001A4BE0;
extern HeroPos_00350818 D_001A4C60;
extern u8 *D_001DFC00;
extern u8 *D_001DFB1C;
extern u8 *D_L33_001DFC00;
__asm__(".extern D_L33_001DFC00, 4");
extern u8 *D_L33_001DFB1C;
__asm__(".extern D_L33_001DFB1C, 4");
extern u8 D_L33_001E1858[] __attribute__((section(".sdata")));
extern u8 D_L33_001E1898[] __attribute__((section(".sdata")));
extern u8 D_L33_001E18B8[] __attribute__((section(".sdata")));
extern vu0_v4 D_L33_001E9620;

extern f32 D_L33_001DD888[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD888, 4");
extern f32 D_L33_001DD8A8[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD8A8, 4");
extern f32 D_L33_001DD8B8[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD8B8, 4");
extern f32 D_L33_001DD8C8[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD8C8, 4");
extern f32 D_L33_001DD8D8[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD8D8, 4");
extern f32 D_L33_001DD900[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD900, 4");
extern f32 D_L33_001DD938[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD938, 4");
extern f32 D_L33_001DD948[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD948, 4");
extern f32 D_L33_001DD998[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD998, 4");
extern f32 D_L33_001DD9E0[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DD9E0, 4");
extern f32 D_L33_001DDA10[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDA10, 4");
extern f32 D_L33_001DDA50[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDA50, 4");
extern f32 D_L33_001DDAC0[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDAC0, 4");
extern s32 D_L33_001DDAD0[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDAD0, 4");
extern f32 D_L33_001DDAF8[] __attribute__((section(".sdata")));
__asm__(".extern D_L33_001DDAF8, 4");

extern u8 D_L33_001DCFDC;
__asm__(".extern D_L33_001DCFDC, 1");
extern s32 D_L33_001DD85C;
__asm__(".extern D_L33_001DD85C, 4");
extern f32 D_L33_001DD8E4;
__asm__(".extern D_L33_001DD8E4, 4");
extern f32 D_L33_001DD968;
__asm__(".extern D_L33_001DD968, 4");
extern f32 D_L33_001DD970;
__asm__(".extern D_L33_001DD970, 4");
extern f32 D_L33_001DD974;
__asm__(".extern D_L33_001DD974, 4");
extern f32 D_L33_001DD978;
__asm__(".extern D_L33_001DD978, 4");
extern f32 D_L33_001DD97C;
__asm__(".extern D_L33_001DD97C, 4");
extern f32 D_L33_001DD980;
__asm__(".extern D_L33_001DD980, 4");
extern f32 D_L33_001DD9A4;
__asm__(".extern D_L33_001DD9A4, 4");
extern s32 D_L33_001DD9A8;
__asm__(".extern D_L33_001DD9A8, 4");
extern f32 D_L33_001DDA3C;
__asm__(".extern D_L33_001DDA3C, 4");
extern f32 D_L33_001DDA74;
__asm__(".extern D_L33_001DDA74, 4");
extern f32 D_L33_001DDA78;
__asm__(".extern D_L33_001DDA78, 4");
extern f32 D_L33_001DDA7C;
__asm__(".extern D_L33_001DDA7C, 4");
extern f32 D_L33_001DDA80;
__asm__(".extern D_L33_001DDA80, 4");
extern f32 D_L33_001DDA88;
__asm__(".extern D_L33_001DDA88, 4");
extern f32 D_L33_001DDAAC;
__asm__(".extern D_L33_001DDAAC, 4");
extern f32 D_L33_001DDAEC;
__asm__(".extern D_L33_001DDAEC, 4");
extern f32 D_L33_001DDAF0;
__asm__(".extern D_L33_001DDAF0, 4");
extern f32 D_L33_001DDB38;
__asm__(".extern D_L33_001DDB38, 4");
extern f32 D_L33_001DDB40;
__asm__(".extern D_L33_001DDB40, 4");
extern s32 D_L33_001DDB48;
__asm__(".extern D_L33_001DDB48, 4");
extern f32 D_L33_001DDB70;
__asm__(".extern D_L33_001DDB70, 4");
extern f32 D_L33_001DDB74;
__asm__(".extern D_L33_001DDB74, 4");
extern s32 D_L33_001DDC90;
__asm__(".extern D_L33_001DDC90, 4");

extern s32 func_L31_00346798(void *, f32, f32, f32);
extern void func_L31_00346B10(void *, void *, f32, f32, f32, f32, f32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_L30_0034C8A8(void *, void *);
extern void func_L30_0034CB68(void *, void *, s32, s32, s32, s32, f32, f32);
extern void func_L30_0034CDC0(f32, f32 *, f32 *, f32 *, f32 *);
extern s32 func_L30_0034D8D8(void *, f32);
extern s32 func_L32_00349630(void *, void *, f32, f32, f32, f32, f32, f32, f32);
extern void func_L03_0034B248(void *, void *);
extern s32 func_L33_00352760(s32, s32, s32);
extern f32 func_L33_003527C0(void *);
extern void func_L33_00352908(void *);
extern void func_L33_00352A08(void *);
extern s32 func_L33_00352E08(void *, s32, s32, s32);
extern void func_L33_00352ED0(void *, s32);
extern void func_L33_003532D8(void *);
s32 func_L33_003534E0(u8 *);
extern void func_L33_00353800(void *, void *, s32, s32, s32, s32, s32);
extern s32 func_L01_004561B8(void *);
extern f32 func_L01_004395E0(void *);
extern void func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern void func_L01_00456230(void *, s32);
extern s32 func_L01_00456250(void *);
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_0038CAD0(void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DB48(f32);
extern void func_003C2880(void *);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_003C4098(void *, void *, void *, f32);
extern s32 func_003A52A0(s32, s32, void *);

/* Update for the vid-comic splitting blob in its three sizes (classes 0x1761 large, 0x1760,
   0x175F small; probably the comic's amoeboids): waits to be woken, emerges or drops in,
   wanders, chases and hops at the hero, takes hits, and on death splits into two of the next
   size down. */
void func_L33_00350818(Moby_00350818 *moby) {
    vu0_v4 gravity;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    f32 top;
    Vars_00350818 *pvars = moby->vars;
    s32 size_index = 0x1761 - moby->oclass;
    s32 facing = func_L31_00346798(moby, D_L33_001DD97C, D_L33_001DD980, D_L33_001DD978) != 0;
    s32 hero_level;
    s32 hero_near;
    s32 hero_in_zone;
    s32 faces_left;
    s32 is_small;
    s32 landed;
    s32 child_size_index;
    f32 anim_frame;
    f32 yaw_gap;
    f32 speed_limit;
    f32 move_speed;
    f32 yaw_diff;
    f32 max_turn;
    f32 turn_accel;
    f32 walk_anim_speed;
    f32 facing_factor;
    f32 chase_speed;
    f32 chase_accel;
    f32 jump_x;
    f32 jump_y;
    Moby_00350818 *hero_moby;

    hero_level = 0;
    if (D_001A4BE0.pos.z < D_L33_001DD8E4 + moby->pos.z) {
        if (moby->pos.z - D_L33_001DD8E4 < D_001A4BE0.pos.z) {
            hero_level = 1;
        }
    }
    hero_near = fabs_asm(D_001A4BE0.pos.x - moby->pos.x) < D_L33_001DD8D8[size_index];
    hero_in_zone = 0;
    if (pvars->wake_cuboid == -1 || func_00382380(&D_001A4BE0.pos, pvars->wake_cuboid, 0) != 0) {
        hero_in_zone = pvars->ledge_cooldown == 0;
    }
    yaw_gap = fabs_asm(func_0038DB00(D_L33_001DD97C, moby->yaw));
    faces_left = 1;
    if (!(yaw_gap < fabs_asm(func_0038DB00(D_L33_001DD980, moby->yaw)))) {
        faces_left = 0;
    }
    anim_frame = func_L01_004395E0(moby);
    qzero(&gravity);
    gravity.z = D_L33_001DD998[size_index];
    is_small = moby->oclass == 0x175F;

    if (moby->state == 0) {
        func_L33_003532D8(moby);
        if (pvars->jump_cuboid != -1) {
            func_L33_00352ED0(moby, 15);
        } else {
            func_L33_00352ED0(moby, 5);
        }
    }
    func_L33_00352A08(moby);

    switch (moby->state) {
    case 1:
        if (func_L01_004561B8(moby)) {
            pvars->target_position = D_001A4C60.pos;
            pvars->velocity.x = 0.0f;
            moby->f96 = 0;
        }
        landed = func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f,
                                0.0f, 0.0f, D_L33_001DD968, 1, 1, 1, 0);
        if (D_L33_001DD8A8[size_index] <= anim_frame && anim_frame <= D_L33_001DD8B8[size_index]) {
            func_L30_0034CB68(moby, &pvars->velocity, 1, 1, 0, 0, pvars->damage, D_L33_001DD8C8[size_index]);
        }
        if (++moby->f96 <= 20) {
            break;
        }
        if (!(moby->flags & 2) && !(D_L33_001DD888[size_index] <= anim_frame)) {
            break;
        }
        if (!landed) {
            func_L33_00352ED0(moby, 3);
        } else if (facing && hero_near && hero_level) {
            func_L33_00352ED0(moby, 1);
        } else if (!func_00382498(0, 1)) {
            func_L33_00352ED0(moby, 13);
        } else if (hero_in_zone && hero_level) {
            if (facing) {
                func_L33_00352ED0(moby, 12);
            } else {
                pvars->target_position = D_001A4C60.pos;
                func_L33_00352ED0(moby, 14);
            }
        } else {
            func_L33_00352ED0(moby, 5);
        }
        break;
    /* Burst: fades for a while, then spawns two smaller blobs thrown left and right (none for
       the smallest). */
    case 0x42:
        if (func_L01_004561B8(moby)) {
            pvars->timer = D_L33_001DDAD0[size_index];
            D_L33_001DD85C += 3 - size_index;
        }
        if (!func_0038CAD0(&pvars->timer)) {
            func_L30_0034C8A8(D_L33_001E1858, moby);
            func_L30_0034C8A8(D_L33_001E1898, moby);
            moby->f23 = (f32)pvars->timer * 128.0f / (f32)D_L33_001DDAD0[size_index];
            func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, 0.0f,
                              0.0f, D_L33_001DD900[size_index], 1, 1, 1, 0);
            break;
        }
        v10.z = D_L33_001DDB38;
        v10.x = D_L33_001DD998[size_index] * 5.0f / (2.0f * D_L33_001DDB38);
        child_size_index = moby->oclass == 0x1761 ? 1 : 2;
        if (D_001A4BE0.pos.x < moby->pos.x) {
            v10.x = -v10.x;
        }
        if (moby->oclass != 0x175F) {
            if (moby->oclass == 0x1760) {
                func_003A52A0(6, 0, moby);
            } else {
                func_003A52A0(7, 0, moby);
            }
            v10.x *= func_003824E0(0.8f, 1.2f);
            func_L33_00353800(&moby->pos, &v10, child_size_index, -1, -1, -1, 1);
            v10.x *= func_003824E0(0.4f, 0.6f);
            func_L33_00353800(&moby->pos, &v10, child_size_index, -1, -1, -1, 1);
        }
        qzero(&pvars->velocity);
        func_L33_00352760(0, moby->oclass, 0);
        func_003C2880(moby);
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            pvars->timer = D_L33_001DDAD0[size_index];
            func_003A52A0(is_small + 5, 0, moby);
            func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, 0.0f,
                              0.0f, D_L33_001DD900[size_index], 1, 1, 1, 1);
        }
        if (moby->f42 == moby->f43) {
            func_L32_00349630(moby, &moby->pos, D_L33_001DDAF8[size_index], pvars->velocity.z, D_L33_001DD998[size_index], D_L33_001DD948[size_index],
                              D_L33_001DD938[size_index], 0.0f, -1.0f);
        } else {
            moby->f48 = 1.0f;
        }
        if (!func_0038CAD0(&pvars->timer)) {
            func_L30_0034C8A8(D_L33_001E1858, moby);
            func_L30_0034C8A8(D_L33_001E1898, moby);
        }
        landed = func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, 0.0f,
                                0.0f, D_L33_001DD900[size_index], 1, 1, 1, 1);
        if ((moby->flags & 2) || (size_index == 2 && pvars->velocity.z <= 0.0f && D_L33_001DD948[size_index] <= anim_frame) ||
            (size_index < 2 && pvars->velocity.z <= 0.0f && D_L33_001DD948[size_index] <= anim_frame && landed)) {
            func_L33_00352ED0(moby, 0x42);
        }
        break;
    case 3:
        if (func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, 100.0f,
                              0.0f, D_L33_001DD968, 1, 1, 1, 0)) {
            func_L33_00352ED0(moby, 11);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            pvars->timer = D_L33_001DDAD0[size_index];
            func_003A52A0(is_small + 3, 0, moby);
            func_003A52A0(is_small | 4, 0, moby);
            func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, 0.0f,
                              0.0f, D_L33_001DD9E0[size_index], 1, 1, 1, 0);
        }
        if (!func_0038CAD0(&pvars->timer)) {
            func_L30_0034C8A8(D_L33_001E1858, moby);
        }
        landed = func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, 0.0f,
                                0.0f, D_L33_001DD9E0[size_index], 1, 1, 1, 0);
        if (!(moby->flags & 2) && !(D_L33_001DDA10[size_index] < anim_frame && moby->f42 == moby->f43)) {
            break;
        }
        if (!landed) {
            func_L33_00352ED0(moby, 3);
        } else if (facing && hero_near && hero_level) {
            func_L33_00352ED0(moby, 1);
        } else if (!hero_in_zone) {
            func_L33_00352ED0(moby, 5);
        } else if (!hero_level) {
            func_L33_00352ED0(moby, 6);
        } else if (facing) {
            func_L33_00352ED0(moby, 12);
        } else {
            pvars->target_position = D_001A4C60.pos;
            func_L33_00352ED0(moby, 14);
        }
        break;
    case 5:
        if (!func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, 0.0f,
                               D_L33_001DDB40, pvars->accel, 1, 1, 1, 0)) {
            func_L33_00352ED0(moby, 3);
        } else if (facing && hero_near && hero_level) {
            func_L33_00352ED0(moby, 1);
        } else if (hero_in_zone && hero_level) {
            if (facing) {
                func_L33_00352ED0(moby, 12);
            } else {
                pvars->target_position = D_001A4C60.pos;
                func_L33_00352ED0(moby, 14);
            }
        } else if (moby->flags & 2) {
            pvars->target_position = moby->pos;
            pvars->target_position.x += func_L33_003534E0((u8 *)moby) ? 4.0f : -4.0f;
            func_L33_00352ED0(moby, 14);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            func_L33_00352908(moby);
            pvars->timer = 0;
        }
        v10 = pvars->target_position;
        v10.x = func_L33_003527C0(moby);
        func_L31_00346B10(moby, &pvars->velocity, v10.x, D_L33_001DD970, pvars->max_speed, pvars->accel, pvars->accel);
        landed = func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, pvars->max_speed,
                                D_L33_001DDB40, 0.0f, 1, 1, 1, 0);
        {
            f32 spd = D_L33_001DDA3C * func_0038CEA8(&pvars->velocity) / D_L33_001DDAC0[size_index];
            moby->f48 = spd;
            if (spd > 5.0f) {
                moby->f48 = 5.0f;
            } else if (spd < 0.5f) {
                moby->f48 = 0.5f;
            }
        }
        if (func_0038CAD0(&pvars->timer)) {
            if (!D_L33_001DCFDC) {
                func_L03_0034B248(D_L33_001E18B8, moby);
            }
            pvars->timer = D_L33_001DDC90;
        }
        if (!landed) {
            func_L33_00352ED0(moby, 3);
        } else if (facing && hero_near && hero_level) {
            func_L33_00352ED0(moby, 1);
        } else if (hero_in_zone && hero_level) {
            if (facing) {
                func_L33_00352ED0(moby, 12);
            } else {
                pvars->target_position = D_001A4C60.pos;
                func_L33_00352ED0(moby, 14);
            }
        } else if (func_0038CF00(&pvars->target_position, &moby->pos) < D_L33_001DD970 || func_L33_00352E08(moby, faces_left, facing, 0)) {
            func_L33_00352ED0(moby, 5);
        }
        break;
    case 7:
        if (func_L01_004561B8(moby)) {
            qzero(&pvars->velocity);
        }
        if (D_L33_001DDAF0 < anim_frame && anim_frame < D_L33_001DDAEC) {
            v10 = pvars->position;
            v20 = *(vu0_v4 *)(D_L33_001DFC00 + pvars->jump_cuboid * 128 + 0x30);
            func_003C4098(&moby->pos, &v10, &v20, (anim_frame - D_L33_001DDAF0) / (D_L33_001DDAEC - D_L33_001DDAF0));
            if (D_L33_001DDAF0 + D_L33_001DDAEC < 2.0f * anim_frame && pvars->trigger_moby_index != -1) {
                func_L01_00456230(D_L33_001DFB1C + pvars->trigger_moby_index * 256, 1);
            }
        } else if (D_L33_001DDAEC < anim_frame) {
            func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, 0.0f,
                              D_L33_001DDB40, 0.0f, 1, 1, 1, 0);
        }
        if (moby->flags & 2) {
            pvars->target_position = D_001A4C60.pos;
            func_L33_00352ED0(moby, 14);
        }
        break;
    case 8:
        if (func_L01_004561B8(moby)) {
            func_L30_0034CDC0(1.0f, 0, 0, 0, &top);
            v20 = moby->pos;
            v30 = moby->pos;
            jump_y = D_001A4BE0.pos.y;
            jump_x = *(f32 *)(D_001DFC00 + pvars->jump_cuboid * 128 + 0x30);
            v30.x = jump_x;
            v30.y = jump_y;
            v20.y = jump_y;
            v20.x = jump_x;
            v20.z = top;
            if (!func_003D3CB0(&v20, &v30, 2, 0, 0)) {
                func_L33_00352ED0(moby, 0x42);
                break;
            }
            top = D_L33_001E9620.z + D_L33_001DDA88;
            qzero(&pvars->velocity);
            pvars->velocity.z = sqrt_asm(fabs_asm(2.0f * D_L33_001DD9A4 * (top - moby->pos.z)));
            moby->f96 = sqrt_asm(fabs_asm((top - moby->pos.z) * 2.0f / D_L33_001DD9A4));
            pvars->timer = moby->f96;
            pvars->velocity.x = (*(f32 *)(D_001DFC00 + pvars->jump_cuboid * 128 + 0x30) - pvars->position.x) / moby->f96;
            pvars->turn_speed = 0;
            moby->yaw = func_0038DB48(moby->pos.x < D_001A4BE0.p25C0->pos.x ? D_L33_001DD980 : D_L33_001DD97C);
        }
        {
            s32 cnt = moby->f96 - 1;
            if (cnt < 0) {
                cnt = 0;
            }
            moby->f96 = cnt;
        }
        moby->pos.y = func_003C4088(pvars->position.y, D_001A4BE0.pos.y, 1.0f - (f32)moby->f96 / (f32)pvars->timer);
        if (pvars->velocity.z < 0.0f) {
            moby->f98 = moby->f24->collision;
        }
        func_L32_00349630(moby, &moby->pos, D_L33_001DDAF8[size_index], pvars->velocity.z, D_L33_001DD9A4, D_L33_001DDA78, D_L33_001DDA7C,
                          0.0f, -1.0f);
        qzero(&v10);
        v10.z = D_L33_001DD9A4;
        if (D_L33_001DDA7C <= anim_frame) {
            pvars->target_yaw = moby->pos.x < D_001A4BE0.pos.x ? D_L33_001DD980 : D_L33_001DD97C;
            if (D_L33_001DD978 < fabs_asm(func_0038DB00(pvars->target_yaw, moby->yaw))) {
                {
                    f32 q2 = pvars->turn_accel * D_L33_001DDB70;
                    f32 r2 = pvars->max_turn_speed * D_L33_001DDB70;
                    func_L01_00448890(&moby->yaw, &pvars->turn_speed, pvars->target_yaw == 0.0f ? -1 : 1, pvars->target_yaw, q2, q2, r2);
                }
            }
            move_speed = 0.0f;
        } else {
            move_speed = 100.0f;
        }
        func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &v10, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, move_speed,
                          D_L33_001DDB40, 0.0f, 1, 1, 1, 0);
        if (D_L33_001DDA80 <= anim_frame || (moby->flags & 2)) {
            pvars->target_position = D_001A4C60.pos;
            func_L33_00352ED0(moby, 14);
        }
        break;
    case 9:
        func_L01_004561B8(moby);
        if (func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, pvars->max_speed,
                              D_L33_001DDB40, 0.0f, 1, 1, 1, 0)) {
            func_L33_00352ED0(moby, 10);
        }
        break;
    case 10:
    case 11:
        if (func_L01_004561B8(moby)) {
            pvars->turn_speed = 0;
        }
        landed = func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, 0.0f,
                                D_L33_001DDB40, 0.0f, 1, 1, 1, 0);
        {
            f32 tgt;
            if (moby->pos.x < D_001A4BE0.pos.x) {
                tgt = D_L33_001DD980;
            } else {
                tgt = D_L33_001DD97C;
            }
            pvars->target_yaw = tgt;
        }
        if (D_L33_001DD978 < fabs_asm(func_0038DB00(pvars->target_yaw, moby->yaw))) {
            {
                f32 q2 = pvars->turn_accel * D_L33_001DDB70;
                f32 r2 = pvars->max_turn_speed * D_L33_001DDB70;
                func_L01_00448890(&moby->yaw, &pvars->turn_speed, pvars->target_yaw == 0.0f ? -1 : 1, pvars->target_yaw, q2, q2, r2);
            }
        }
        if (!landed) {
            func_L33_00352ED0(moby, 3);
        }
        if ((moby->flags & 2) || (moby->state == 11 && D_L33_001DDA50[size_index] <= anim_frame) ||
            (moby->state == 10 && D_L33_001DDA74 <= anim_frame)) {
            if (facing && hero_near && hero_level) {
                func_L33_00352ED0(moby, 1);
            } else if (hero_in_zone && hero_level) {
                if (facing) {
                    func_L33_00352ED0(moby, 12);
                } else {
                    pvars->target_position = D_001A4C60.pos;
                    func_L33_00352ED0(moby, 14);
                }
            } else {
                func_L33_00352ED0(moby, 5);
            }
        }
        break;
    case 12:
        if (func_L01_004561B8(moby)) {
            pvars->timer = 0;
        }
        pvars->target_position = D_001A4C60.pos;
        v10 = pvars->target_position;
        v10.x = func_L33_003527C0(moby);
        hero_moby = D_001A4C60.p2540;
        chase_speed = pvars->max_speed;
        chase_accel = pvars->accel;
        if ((hero_moby->yaw < 1.5707964f && moby->pos.x < hero_moby->pos.x) || (1.5707964f <= hero_moby->yaw && hero_moby->pos.x < moby->pos.x)) {
            chase_speed *= D_L33_001DDAAC;
            chase_accel *= D_L33_001DDAAC;
        }
        func_L31_00346B10(moby, &pvars->velocity, v10.x, D_L33_001DD970, chase_speed, chase_accel, chase_accel);
        landed = func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, chase_speed,
                                D_L33_001DDB40, 0.0f, 1, 1, 1, 0);
        if (func_0038CEA8(&pvars->velocity) < D_L33_001DD974 && fabs_asm(v10.x - moby->pos.x) < D_L33_001DDAF8[size_index]) {
            if (!(moby->f43 == 1 || moby->f43 == 2 || moby->f43 == 9) || (moby->flags & 2)) {
                if (!func_00382498(0, 2)) {
                    if (moby->f43 != 1) {
                        func_003C3A10(moby, 1, func_003824E0(0.0f, 4.0f), D_L33_001DDB48);
                    }
                } else if (!func_00382498(0, 1)) {
                    if (moby->f43 != 2) {
                        func_003C3A10(moby, 2, func_003824E0(0.0f, 4.0f), D_L33_001DDB48);
                    }
                } else {
                    if (moby->f43 != 9) {
                        func_003C3A10(moby, 9, func_003824E0(0.0f, 4.0f), D_L33_001DDB48);
                    }
                }
                moby->f48 = 1.0f;
            }
        } else {
            f32 spd;
            if (moby->f43 != 3) {
                func_003C3A10(moby, 3, 0, (D_L33_001DDB48 * 5 + 2) / 6);
            }
            spd = D_L33_001DDA3C * func_0038CEA8(&pvars->velocity) / D_L33_001DDAC0[size_index];
            moby->f48 = spd;
            if (spd > 5.0f) {
                moby->f48 = 5.0f;
            } else if (spd < 0.5f) {
                moby->f48 = 0.5f;
            }
        }
        if (func_0038CAD0(&pvars->timer)) {
            if (!D_L33_001DCFDC) {
                func_L03_0034B248(D_L33_001E18B8, moby);
            }
            pvars->timer = D_L33_001DDC90;
        }
        if (func_L33_00352E08(moby, faces_left, facing, 1)) {
            pvars->ledge_cooldown = D_L33_001DD9A8;
        }
        if (!landed) {
            func_L33_00352ED0(moby, 3);
        } else if (facing && hero_near && hero_level) {
            func_L33_00352ED0(moby, 1);
        } else if (!hero_in_zone || (hero_near && !hero_level)) {
            func_L33_00352ED0(moby, 5);
        } else if (!facing) {
            func_L33_00352ED0(moby, 14);
        }
        break;
    case 13:
        if (!func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, 0.0f,
                               D_L33_001DDB40, 0.0f, 1, 1, 1, 0)) {
            func_L33_00352ED0(moby, 3);
        } else if (facing && hero_near && hero_level) {
            func_L33_00352ED0(moby, 1);
        } else if (moby->flags & 2) {
            if (hero_in_zone && hero_level) {
                if (facing) {
                    func_L33_00352ED0(moby, 12);
                } else {
                    pvars->target_position = D_001A4C60.pos;
                    func_L33_00352ED0(moby, 14);
                }
            } else {
                func_L33_00352ED0(moby, 5);
            }
        }
        break;
    case 14:
        if (func_L01_004561B8(moby)) {
            pvars->target_yaw = moby->pos.x < pvars->target_position.x ? D_L33_001DD980 : D_L33_001DD97C;
            pvars->velocity.x = 0.0f;
            pvars->turn_speed = 0;
        }
        yaw_diff = func_0038DB00(pvars->target_yaw, moby->yaw);
        max_turn = pvars->max_turn_speed;
        if (hero_near) {
            max_turn *= D_L33_001DDB70;
        }
        turn_accel = pvars->turn_accel;
        if (hero_near) {
            turn_accel *= D_L33_001DDB70;
        }
        if (D_L33_001DD978 < fabs_asm(yaw_diff)) {
            func_L01_00448890(&moby->yaw, &pvars->turn_speed, pvars->target_yaw == 0.0f ? -1 : 1, pvars->target_yaw, turn_accel, turn_accel, max_turn);
            if (yaw_diff > 2.0943952f) {
                yaw_diff = 2.0943952f;
            } else if (yaw_diff < -2.0943952f) {
                yaw_diff = -2.0943952f;
            }
            walk_anim_speed = func_0038CEA8(&pvars->velocity) / D_L33_001DDAC0[size_index];
            facing_factor = func_0038D098(func_0038DB48(yaw_diff));
            if (facing_factor < 0.0f) {
                facing_factor = 0.0f;
            }
            moby->f48 = func_003C4088(walk_anim_speed, D_L33_001DDB70, fabs_asm(yaw_diff) / 2.0943952f);
            speed_limit = pvars->max_speed * fabs_asm(facing_factor);
            if (func_L33_00352E08(moby, faces_left, facing, 0)) {
                speed_limit = 0.0f;
            }
            v10 = pvars->target_position;
            v10.x = func_L33_003527C0(moby);
            func_L31_00346B10(moby, &pvars->velocity, v10.x, D_L33_001DD8D8[size_index], pvars->max_speed, pvars->accel, pvars->accel);
            if (speed_limit < pvars->velocity.x) {
                pvars->velocity.x = speed_limit;
            } else if (pvars->velocity.x < -speed_limit) {
                pvars->velocity.x = -speed_limit;
            }
            if (!func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, speed_limit,
                                   D_L33_001DDB40, pvars->accel, 1, 1, 1, 0)) {
                func_L33_00352ED0(moby, 3);
            }
        } else if (facing && hero_near && hero_level) {
            func_L33_00352ED0(moby, 1);
        } else if (func_003824E0(0.0f, 1.0f) < D_L33_001DDB74) {
            func_L33_00352ED0(moby, 13);
        } else if (hero_in_zone && hero_level) {
            if (facing) {
                func_L33_00352ED0(moby, 12);
            } else {
                pvars->target_position = D_001A4C60.pos;
                func_L33_00352ED0(moby, 14);
            }
        } else if (!hero_in_zone) {
            func_L33_00352ED0(moby, 5);
        } else {
            func_L33_00352ED0(moby, 6);
        }
        break;
    /* Dormant: once triggered or the hero enters the wake cuboid, restores collision and enters
       according to its size. */
    case 15:
        if (!func_L30_0034D1E8(moby, &moby->pos, &pvars->velocity, &gravity, D_L33_001DDAF8[size_index], D_L33_001DDAF8[size_index], 100.0f, pvars->max_speed,
                               D_L33_001DDB40, 0.0f, 0, 0, 0, 0)) {
            moby->f98 = 0;
            moby->f34 = (moby->f34 | 0x41) & ~0x1000;
            func_L01_004AA7E8(moby, 1);
        }
        if (func_L01_00456250(moby) || (pvars->alt_wake_cuboid != -1 && func_00382380(&D_001A4C60, pvars->alt_wake_cuboid, 0)) ||
            (pvars->alt_wake_cuboid == -1 && pvars->wake_cuboid != -1 && func_00382380(&D_001A4C60, pvars->wake_cuboid, 0)) ||
            (pvars->alt_wake_cuboid == -1 && pvars->wake_cuboid == -1 && func_L30_0034D8D8(&D_001A4C60, 1.5f))) {
            Ref_00350818 *ref;
            moby->f34 &= 0xFFBE;
            ref = moby->f24;
            moby->f34 |= ref->mode_bits & 0x1000;
            moby->f98 = ref->collision;
            if (moby->oclass == 0x1761) {
                if (pvars->trigger_moby_index != -1) {
                    func_L33_00352ED0(moby, 7);
                } else {
                    func_L33_00352ED0(moby, 3);
                }
            } else if (moby->oclass == 0x1760) {
                func_L33_00352ED0(moby, 8);
            } else {
                if (moby->pos.x < D_001A4BE0.p25C0->pos.x) {
                    moby->yaw = func_0038DB48(D_L33_001DD980);
                } else {
                    moby->yaw = func_0038DB48(D_L33_001DD97C);
                }
                func_L01_00456230(D_001DFB1C + pvars->trigger_moby_index * 256, 1);
                func_L33_00352ED0(moby, 9);
            }
        }
        break;
    }
}
/* localdecomp:end func_L33_00350818 */
