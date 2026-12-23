#include "common.h"

typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x47]; void *w68; } M_3D5548;
typedef struct {
    void (*fn0)(void *);
} Iface;
typedef struct {
    char pad0[0x30];
    int timer;
    char pad34[0x3E - 0x34];
    unsigned char b62;
    char pad3F[0x40 - 0x3F];
    float f64;
} Vars;
typedef struct {
    char pad0[0x30];
    unsigned char b48;
    char pad31[0x32 - 0x31];
    short h50;
} Obj;

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L12_003D4B18 */
#include "vu0.h"

extern f32 D_L12_001DEF50;
__asm__(".extern D_L12_001DEF50, 4");
extern f32 D_L12_001DEF54;
__asm__(".extern D_L12_001DEF54, 4");
extern f32 D_L12_001DEF58;
__asm__(".extern D_L12_001DEF58, 4");
extern f32 D_L12_001DEF5C;
__asm__(".extern D_L12_001DEF5C, 4");
extern f32 D_L12_001DEF60;
__asm__(".extern D_L12_001DEF60, 4");
extern f32 D_L12_001DEF64;
__asm__(".extern D_L12_001DEF64, 4");
extern f32 D_L12_001DEF68;
__asm__(".extern D_L12_001DEF68, 4");
extern f32 D_L12_001DEF70;
__asm__(".extern D_L12_001DEF70, 4");
extern f32 D_L12_001DEF84;
__asm__(".extern D_L12_001DEF84, 4");
extern f32 D_L12_001DEF90;
__asm__(".extern D_L12_001DEF90, 4");
extern u8 D_001A30B0[];
typedef struct {
    u8 pad_0000[0x19E0];
    u8 *target;
} Hero_003D4B18;
extern Hero_003D4B18 D_001A4BE0;
extern u8 D_L12_001E2780[];
extern u8 *D_L12_001EA758[];
extern u8 *D_L12_001EE7C0[];

extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L12_003D63D8(u8 *, u8 *);
extern void func_L12_003D5A50(u8 *, u8 *);
extern void func_L12_003D5570(u8 *, u8 *);
extern void func_L12_003D5210(u8 *, u8 *, void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_003FB640(f32, void *, s32, u8 *);
extern s32 func_0038CAD0(void *);
extern s32 func_003D4D00(void *, s32, f32, void *, s32);
extern void func_L01_00446978(void *, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);
extern s32 func_L01_00470150(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);

/* Tests the line from one point to another against the world with the moby lists included; a
   class 0x186D moby that is hit and not in state 2 or 5 is put into state 4. Returns the
   collision result. */
static __inline__ s32 hit_003D4B18(u8 *start, vu0_v4 *end, u8 *ignore) {
    s32 hit;
    u8 *hit_moby;

    func_L01_004CB320();
    hit = func_003D3CB0(start, end, 0, ignore, 0);
    if (hit != 0) {
        hit_moby = D_L12_001EA758[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D) {
            if (hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
                hit_moby[0x20] = 4;
            }
        }
    }
    func_L01_004CB358();
    return hit;
}

/* Per-frame update of a homing rocket: adjusts its speed toward the value for its state, steers
   it, and explodes it when it hits the world, is damaged or runs out of time, queuing damage on
   everything within the blast radius. */
void func_L12_003D4B18(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 next_pos;
    vu0_v4 ahead;
    u8 damage[0x30];
    vu0_v4 trail_offset;
    f32 speed_goal;
    f32 speed;
    f32 new_speed;
    s32 id;
    s32 id2;
    s32 hit_count;
    s32 i;
    s32 hit;
    u8 *e;
    u8 *e2;
    u8 *ride;

    if (moby[0x20] == 4) {
        id = *(s32 *)(pvars + 0x3C);
        if (id != -1) {
            e = D_001A30B0 + (id << 7);
            if (*(u8 **)(e + 0xDC) == moby && e[0xD0] != 0) {
                func_003A4F28(id);
            }
        }
        *(s32 *)(pvars + 0x3C) = -1;
        func_L12_003D63D8(moby, pvars);
        return;
    }
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L12_001E2780, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
    if (func_L01_00447490(moby, 0x10000, 0) != 0) {
        moby[0xA8] = 0xFF;
        func_L12_003D5A50(moby, pvars);
        return;
    }
    id2 = *(s32 *)(pvars + 0x3C);
    if (id2 == -1 || (e2 = D_001A30B0 + (id2 << 7), *(u8 **)(e2 + 0xDC) != moby) || e2[0xD0] == 0) {
        *(s32 *)(pvars + 0x3C) = func_003A52A0(0, 4, moby);
    }
    if (moby[0x20] == 2) {
        speed_goal = D_L12_001DEF84;
    } else if (moby[0x20] == 3) {
        speed_goal = D_L12_001DEF90;
    } else {
        speed_goal = D_L12_001DEF50;
    }
    speed = *(f32 *)(pvars + 0x38);
    if (speed < speed_goal) {
        new_speed = speed + D_L12_001DEF54;
        *(f32 *)(pvars + 0x38) = new_speed;
        if (speed_goal < new_speed) {
            *(f32 *)(pvars + 0x38) = speed_goal;
        }
    } else if (speed_goal < speed) {
        new_speed = speed - D_L12_001DEF58;
        *(f32 *)(pvars + 0x38) = new_speed;
        if (new_speed < speed_goal) {
            *(f32 *)(pvars + 0x38) = speed_goal;
        }
    }
    if (*(u16 *)(moby + 0xB2) & 1) {
        *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), D_L12_001DEF70);
    } else {
        *(f32 *)(moby + 0xF0) = func_0038DB00(*(f32 *)(moby + 0xF0), D_L12_001DEF70);
    }
    func_L12_003D5570(moby, pvars);
    vec_add_ba(&next_pos, moby + 0x10, pvars);
    ride = D_001A4BE0.target;
    if (ride != 0 && *(s16 *)(ride + 0xAA) == 0x107E) {
        func_0038CF68(&ahead, moby + 0xC0, D_L12_001DEF5C * 0.25f);
    } else {
        func_0038CF68(&ahead, moby + 0xC0, D_L12_001DEF5C);
    }
    vec_add_ab(&ahead, &ahead, &next_pos);
    func_L01_00446760(damage, *(u8 **)(moby + 0xB8), 1, *(f32 *)(pvars + 0x20), pvars);
    *(u16 *)(damage + 0x1A) = *(u16 *)(moby + 0xAA);
    damage[0x18] = 3;
    *(s32 *)(moby + 0x98) = 0;
    hit = hit_003D4B18(moby + 0x10, &ahead, *(u8 **)(moby + 0xB8));
    if (hit != 0 ||
        ((u32)(moby[0x20] - 2) >= 2 && func_L01_003FB640(D_L12_001DEF5C, &ahead, 1, *(u8 **)(moby + 0xB8)) != 0) ||
        func_0038CAD0(pvars + 0x24) != 0) {
        hit_count = func_003D4D00(&next_pos, 0x11, D_L12_001DEF60, *(u8 **)(moby + 0xB8), 0);
        for (i = 0; i < hit_count; i++) {
            ride = D_001A4BE0.target;
            if ((ride != 0 && *(s16 *)(ride + 0xAA) == 0x107E) ||
                !(D_L12_001DEF64 < fabs_asm(*(f32 *)(D_L12_001EE7C0[i] + 0x18) - next_pos.z + D_L12_001DEF68))) {
                func_L01_00446978(D_L12_001EE7C0[i], damage);
            }
        }
        ride = D_001A4BE0.target;
        if (ride != 0 && *(s16 *)(ride + 0xAA) == 0x107E) {
            func_L01_003303B8(moby + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.625f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_003C2880(moby);
        } else {
            func_L12_003D5A50(moby, pvars);
        }
        return;
    }
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    if (*(s32 *)(pvars + 0x2C) == 0) {
        qzero(&trail_offset);
        trail_offset.x = -1.2f;
        *(s32 *)(pvars + 0x2C) = func_L01_00470150(&trail_offset, moby, 0x7F20407F, -1, 1, -1, 0, *(s16 *)(moby + 0x32),
                                               315000.0f, 0.6f, 1.0f, 0, 0);
    }
    func_L12_003D5210(moby, pvars, &next_pos);
    *(vu0_q *)(moby + 0x10) = *(vu0_q *)&next_pos;
}
/* localdecomp:end func_L12_003D4B18 */
