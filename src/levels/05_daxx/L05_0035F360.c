#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L05_0035F360 */
typedef struct { u8 pad[0x90]; f32 spin_speeds[4]; s32 min_duration[4]; s32 max_duration[4]; } Q_0035F360;
extern u8 *D_001DFB9C_sda;
__asm__(".extern D_001DFB9C_sda, 4");
extern s32 func_0038CB00(void *);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_0013D3E0(void);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_00447490(void *, s32, s32);
extern f32 func_L01_004474E8(void *, s32);
extern void func_003C4A40(void *, void *);
extern void func_003C4C18(f32 *, f32);
extern void func_L01_0044BB30(void *, void *, s32, f32, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_003C2880(void *);
extern void func_L01_0044ABD0(void *, void *);

/* Update of a breakable spinning moby. It copies the X rotation of the moby at pvars+0x80, or
   without one turns at a random one of four speeds and directions for a random time. Hits take
   health (pvars+0x30); at zero, or when the moby at pvars+0x84 is gone or no longer has the
   needed mode bits, it blows up and is removed. */
void func_L05_0035F360(u8 *moby) {
    u8 *pvars;
    u8 *other;
    Q_0035F360 *spin_table;
    s32 link_id;
    s32 leader_id;
    s32 hit;
    s32 destroyed;
    s32 choice;
    s32 choice_offset;
    s32 duration;
    f32 value;
    f32 hit_damage;
    f32 velocity[4];
    f32 *velocity_ptr;

    pvars = *(u8 **)(moby + 0x68);
    spin_table = (Q_0035F360 *)pvars;
    if (moby[0x20] == 0) {
        link_id = *(s32 *)(pvars + 0x84);
        if (link_id != -1) {
            other = D_001DFB9C_sda + (link_id << 8);
            if (other == 0 || other[0x20] == 0xFE || other[0x20] == 0xFD || *(u16 *)(other + 0x7C) == 0 || *(s16 *)(pvars + 0x8E) == 0) {
                *(s32 *)(pvars + 0x84) = -1;
            }
        }
        *(u16 *)(moby + 0x7C) = *(u16 *)(moby + 0x7C) | 1;
    }

    leader_id = *(s32 *)(pvars + 0x80);
    if (leader_id == -1 || (other = (u8 *)((leader_id << 8) + (s32)D_001DFB9C_sda), other[0x20] == 0xFE) || other[0x20] == 0xFD) {
        *(s32 *)(pvars + 0x80) = -1;
        if (moby[0x20] == 0 || func_0038CB00(pvars + 0x8C) != 0) {
            choice = func_00382498(0, 3);
            choice_offset = choice << 2;
            value = spin_table->spin_speeds[choice] * 0.017453292f * 0.020000001f;
            *(f32 *)(pvars + 0x88) = value;
            if (func_0013D3E0() & 1) {
                *(f32 *)(pvars + 0x88) = -*(f32 *)(pvars + 0x88);
            }
            duration = func_00382498(spin_table->min_duration[choice], spin_table->max_duration[choice]);
            *(s16 *)(pvars + 0x8C) = (duration * 5 + 2) / 6;
            func_L01_004450F0(moby, 1, -1);
        }
        *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), *(f32 *)(pvars + 0x88));
    } else {
        *(f32 *)(moby + 0xF0) = *(f32 *)(other + 0xF0);
    }

    func_L01_004450F0(moby, 1, -1);
    destroyed = 0;
    hit = func_L01_00447490(moby, -1, 0);
    hit_damage = func_L01_004474E8(moby, hit);
    if (hit != 0 && hit_damage != 0.0f) {
        *(f32 *)(moby + 0xF4) = func_003824E0(-0.05235988f, 0.05235988f);
        func_003C4A40(moby, pvars + 0x70);
        value = *(f32 *)(pvars + 0x30) - hit_damage;
        *(f32 *)(pvars + 0x30) = value;
        if (value <= 0.0f) {
            *(f32 *)(pvars + 0x30) = 0.0f;
            destroyed = 1;
        }
    }

    link_id = *(s32 *)(pvars + 0x84);
    if (link_id != -1) {
        other = D_001DFB9C_sda + (link_id << 8);
        if (other == 0 || other[0x20] == 0xFE || other[0x20] == 0xFD || (*(u16 *)(other + 0x7C) & *(s16 *)(pvars + 0x8E)) == 0) {
            destroyed = 1;
            *(s32 *)(pvars + 0x84) = -1;
        }
    }

    if (destroyed != 0) {
        velocity_ptr = velocity;
        qzero(velocity_ptr);
        func_003C4C18(velocity_ptr, 0.040000003f);
        func_L01_0044BB30(moby, moby + 0x10, -1, 0.5f, 13.0f);
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 1, velocity_ptr, 255, 180, 0, 0, 35, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        func_003C2880(moby);
    } else {
        func_L01_0044ABD0(moby, pvars + 0x70);
        moby[0xA8] = 0xFF;
    }
}
/* localdecomp:end func_L05_0035F360 */

/* localdecomp:start func_L05_0035F6E0 */
typedef int u128_35F6E0 __attribute__((mode(TI)));
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern u8 D_001BBC40[];
extern u8 D_001C5290[];
extern u8 D_001A4C60[];
extern u8 *D_001A4F3C;
__asm__(".extern D_001A4F3C, 16");
extern u8 *D_L05_002208AC __attribute__((section(".data")));
extern s32 *D_L05_0021ED80[];
extern f32 D_L05_002F4170[];
extern s32 func_L05_00360070(u8 *, s32);
extern void func_L05_003601F0(u8 *);
extern u8 *func_L05_003602D0(u8 *, void *);
extern void func_L05_00360730();
extern void func_L05_00360448(u8 *);
extern void func_L01_00404A10(void *, void *);
extern void func_L01_00456C98(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);
extern void func_003A4F28(s32);
extern s32 func_00382380(u8 *, s32, s32);
extern f32 func_0038CF00(void *, void *);
extern void func_L03_004657D0(s32, s32, void *, void *, s32, f32);
extern s32 func_L01_004561B8(void *);
extern void func_003CA4A0(void *, s32, s32 *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382468(s32);
extern f32 func_0038D160(f32, f32);
extern u8 *func_L01_00470150(void *, void *, s32, s32, s32, f32, f32, s32, s32, s32, f32, s32, s32);
extern int func_L01_0041A4F0(void);
extern u8 *func_L05_00362148(u8 *, vu0_v4 *, vu0_v4 *, s32, s32, u8, f32);
extern void func_L01_004AA7E8(void *, s32);

static __inline__ s32 *nodes_0035F6E0(u8 *s) {
    return (s32 *)(s + 0x80);
}

/* Update of an enemy that teleports in and fires sweeping shots while moving along the spline at
   pvars+0x54. Passing the trigger steps counted by pvars+0xC8 moves it from waiting to shooting;
   after its last stage it teleports out and is removed. Once the level's progress flag for it is
   set it is removed at once. */
void func_L05_0035F6E0(u8 *moby) {
    vu0_v4 muzzle;
    vu0_v4 bone_matrix[4];
    vu0_v4 particle_pos;
    vu0_v4 aim;
    s32 bone;
    u8 *pvars;
    u8 *target;
    s32 *spline_data;
    s32 i;
    s32 j;
    s32 k;
    s32 deaths;
    s32 fire_rate;
    f32 x;
    f32 damage;

    pvars = *(u8 **)(moby + 0x68);
    if (D_001BBC40[moby[0xB0] + D_001D545C * 16] & 0x80) {
        func_003C2880(moby);
        return;
    }
    /* pvars+0xC9 latches which of the five trigger steps the hero has passed. */
    if (pvars[0xC9] != 31) {
        for (i = 0; i < 5; i++) {
            if (!((pvars[0xC9] >> i) & 1)) {
                if (func_L05_00360070(moby, i)) {
                    pvars[0xC9] |= 1 << i;
                }
            }
        }
    }
    func_L01_00456C98(moby, 100.0f, 100.0f, 1.0f, -1, 0, 0, 0, 0, 1, 0, 0, 0);
    if (*(s32 *)(pvars + 0xD0) == -1) {
        if ((moby[0x34] ^ 1) & 1) {
            *(s32 *)(pvars + 0xD0) = func_L01_004AAC98(0, 4, moby, 0x1666);
        }
    } else if (*(u16 *)(moby + 0x34) & 1) {
        func_003A4F28(*(s32 *)(pvars + 0xD0));
        *(s32 *)(pvars + 0xD0) = -1;
    }
    for (j = 0; j < 4; j++) {
        if (func_00382380(D_001A4C60, nodes_0035F6E0(pvars)[j], 0)) {
            pvars[0xCB] |= 1 << j;
        }
    }
    switch (moby[0x20]) {
    case 0:
        k = -1;
        if (*(u16 *)(moby + 0x34) & 2) {
            return;
        }
        if (*(s32 *)(pvars + 0x54) != k && *D_L05_0021ED80[*(s32 *)(pvars + 0x54)] >= 2) {
            u8 *n = (u8 *)D_L05_0021ED80[*(s32 *)(pvars + 0x54)];
            x = func_0038CF00(n + 0x10, n + 0x20);
            *(f32 *)(pvars + 0xA4) = 0.0f;
            *(f32 *)(pvars + 0xA8) = *(f32 *)(pvars + 0xA0) * 0.020000001f / x;
            func_L03_004657D0(*(s32 *)(pvars + 0x54), 0, moby + 0x10, moby + 0xF0, 0, *(f32 *)(pvars + 0xA4));
        } else {
            *(f32 *)(pvars + 0xA8) = *(f32 *)(pvars + 0xA0) * 1.2f / 60.0f;
        }
        func_L01_004450F0(moby, 1, -1);
        *(f32 *)(pvars + 0xB0) = 1.0f;
        *(f32 *)(pvars + 0xB4) = -0.4f;
        *(f32 *)(pvars + 0xB8) = -1.0f;
        *(s16 *)(pvars + 0xBC) = 60;
        pvars[0xCB] = 0;
        moby[0xBC] = 0;
        pvars[0xC9] = 0;
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.5f;
        *(s16 *)(moby + 0x32) = 128;
        pvars[0xCD] = 0;
        *(u16 *)(moby + 0x34) &= 0xBFFF;
        *(s32 *)(pvars + 0xD0) = -1;
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
        break;
    case 1:
        if (D_001A4F3C != 0 && *(s16 *)(D_001A4F3C + 0xAA) == 0x1626) {
            break;
        }
        if ((pvars[0xC9] >> (s8)pvars[0xC8]) & 1) {
            pvars[0xC8]++;
            *(f32 *)(moby + 0xF8) = func_0038D160(*(f32 *)(pvars + 0x30) - *(f32 *)(moby + 0x10),
                                                 *(f32 *)(pvars + 0x34) - *(f32 *)(moby + 0x14));
            *(f32 *)(pvars + 0xA4) = 0.0f;
            *(s16 *)(pvars + 0xBE) = 50;
            pvars[0xCE] = 2;
            *(s32 *)(pvars + 0xD0) = func_L01_004AAC98(0, 4, moby, 0x1666);
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            func_L01_004AAC98(2, 0, moby, 0x1666);
        }
        if (func_0038CB00(pvars + 0xBE)) {
            func_L01_004450F0(moby, 3, -1);
        } else {
            func_L01_00404A10(func_L05_00360448, moby);
        }
        break;
    case 3:
        func_L05_003601F0(moby);
        if ((pvars[0xC9] >> (s8)pvars[0xC8]) & 1) {
            pvars[0xC8]++;
            *(s16 *)(pvars + 0xBE) = 50;
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 4:
        func_L05_003601F0(moby);
        func_0038CB00(pvars + 0xBE);
        if (*(s16 *)(pvars + 0xBE) >= 6) {
            break;
        }
        x = *(f32 *)(moby + 0x2C);
        x *= 0.0009765625f;
        bone = pvars[0xCD];
        func_003CA4A0(moby, 1, &bone, bone_matrix);
        func_0038CE20(&muzzle, &bone_matrix[3], x);
        *(u128_35F6E0 *)&particle_pos = *(u128_35F6E0 *)&muzzle;
        x = 3 - *(s16 *)(pvars + 0xBE) / 2;
        x *= 0.8f;
        x += 1.5f;
        x *= func_003824E0(0.9f, 1.1f);
        func_003C4C18((f32 *)&particle_pos, 0.3f);
        {
            u8 *f = func_L01_00470150(&particle_pos, moby, 0x30204080, -1, 0, x * 210000.0f, 0.0f, 10, 0, -1,
                                      0.92f, func_00382468(2) ? 0xD0 : 0x30, 0);
            if (f != 0) {
                f[2] = *D_L05_002208AC;
            }
        }
        if (*(s16 *)(pvars + 0xBE) != 0) {
            break;
        }
        func_0038D000(&muzzle, &muzzle, moby + 0xC0);
        vec_add_ab(&muzzle, &muzzle, moby + 0x10);
        vec_sub_ab(&aim, moby + 0x10, pvars + 0x30);
        func_0038CE90(&aim, &aim, moby + 0xE0);
        func_0038CF68(&aim, &aim, *(f32 *)(pvars + 0xB0) * 4.0f);
        vec_add_ba(&aim, pvars + 0x30, &aim);
        func_003C4C18((f32 *)&aim, 0.5f);
        target = func_L05_003602D0(moby, &aim);
        if (target != 0) {
            *(f32 *)(pvars + 0xB8) = aim.z = *(f32 *)(target + 0x18) + 0.2f;
        } else if (*(f32 *)(pvars + 0xB8) > 0.0f) {
            aim.z = *(f32 *)(pvars + 0xB8);
        }
        damage = 12.0f;
        if (func_L01_0041A4F0()) {
            damage = D_L05_002F4170[D_001D545C_sda] * damage;
        }
        func_L05_00362148(moby, &muzzle, &aim, (s32)target, 60, 0, damage);
        func_L01_004AAC98(1, 0, moby, 0x1666);
        *(f32 *)(pvars + 0xB0) += *(f32 *)(pvars + 0xB4);
        if (*(f32 *)(pvars + 0xB0) > 1.0f) {
            *(f32 *)(pvars + 0xB0) = 1.0f;
            *(f32 *)(pvars + 0xB4) = -*(f32 *)(pvars + 0xB4);
        } else if (*(f32 *)(pvars + 0xB0) < -1.0f) {
            *(f32 *)(pvars + 0xB0) = -1.0f;
            *(f32 *)(pvars + 0xB4) = -*(f32 *)(pvars + 0xB4);
        }
        if ((pvars[0xCB] >> ((s8)pvars[0xC8] - 2)) & 1) {
            s32 n = ((s8)pvars[0xC8] - 1) * 4;
            if (*(s32 *)((u8 *)nodes_0035F6E0(pvars) + n) >= 0) {
                func_L01_004450F0(moby, 3, -1);
            } else {
                *(s16 *)(pvars + 0xBE) = 50;
                pvars[0xCE] = 1;
                func_L01_004450F0(moby, 8, -1);
            }
            break;
        }
        pvars[0xCD] ^= 1;
        /* More deaths in the level's first area lengthen the time between shots. The tests for
           11 and 26 can never be reached, since 6 or more is caught first. */
        deaths = *(s32 *)(D_001C5290 + D_001D545C * 64);
        fire_rate = 100;
        if (deaths >= 6) {
            fire_rate = 75;
        } else if (deaths >= 11) {
            fire_rate = 50;
        } else if (deaths >= 26) {
            fire_rate = 25;
        } else if (deaths >= 2) {
            fire_rate = 95 - (deaths - 2) * 10;
        }
        pvars[0xCC] = 1;
        *(s16 *)(pvars + 0xBE) = ((6000 / fire_rate) * 5 + 2) / 6;
        break;
    case 5:
    case 6:
    case 7:
        break;
    case 8:
        if (func_L01_004561B8(moby)) {
            func_L01_004AAC98(2, 0, moby, 0x1666);
        }
        if (func_0038CB00(pvars + 0xBE)) {
            if (*(s32 *)(pvars + 0xD0) != -1) {
                func_003A4F28(*(s32 *)(pvars + 0xD0));
            }
            func_003C2880(moby);
            return;
        }
        func_L01_00404A10(func_L05_00360448, moby);
        break;
    }
    if (moby[0x20] >= 3 && moby[0x20] <= 6 && *(s32 *)(pvars + 0x54) != -1) {
        f32 end;
        k = *(s32 *)(pvars + 0x54);
        *(f32 *)(pvars + 0xA4) += *(f32 *)(pvars + 0xA8);
        end = (f32)(*D_L05_0021ED80[k] - 1);
        if (*(f32 *)(pvars + 0xA4) < end) {
            func_L03_004657D0(k, 0, moby + 0x10, &muzzle, 0, *(f32 *)(pvars + 0xA4));
        } else {
            *(f32 *)(pvars + 0xA4) = end;
            spline_data = D_L05_0021ED80[k];
            *(u128_35F6E0 *)(moby + 0x10) = ((u128_35F6E0 *)spline_data)[*spline_data];
        }
    }
    if ((moby[0x34] ^ 1) & 1) {
        func_L05_00360730(moby);
    }
}
/* localdecomp:end func_L05_0035F6E0 */

/* localdecomp:start func_L05_00360070 */
typedef struct {
    u8 pad0[0x58];
    s32 step_cuboids[5];
    s32 step_mobys[5];
    u8 pad80[0x4A];
    u8 attached_mask;
} S_360070;
typedef struct {
    u8 p0[0x35C];
    s32 a35C;
    s32 a360;
    u8 p1[0x6F0];
    s32 aA54;
    u8 p2[0x1B74];
    s32 a25CC;
} B_360070;

extern B_360070 D_001A4BE0;
__asm__(".extern D_001A4BE0, 16");
extern u8 D_001A4C60[];
extern u8 *D_L05_001DFB9C;
__asm__(".extern D_L05_001DFB9C, 16");
extern s32 func_00382380(u8 *, s32, s32);

/* Returns whether the hero has passed trigger step a1 of the moby: he is in the step's cuboid,
   he has left the step's moby after being attached to it in state type 0xE, or it is his ground
   moby. A step with neither a cuboid nor a moby counts as passed. */
s32 func_L05_00360070(u8 *moby, s32 step) {
    S_360070 *pvars = *(S_360070 **)(moby + 0x68);
    s32 passed;
    if (pvars->step_mobys[step] == -1 && pvars->step_cuboids[step] == -1) {
        return 1;
    }
    passed = 0;
    if (((pvars->attached_mask >> step) & 1) == 0) {
        if (pvars->step_mobys[step] != -1 && D_001A4BE0.aA54 == (s32)D_L05_001DFB9C + (pvars->step_mobys[step] << 8)
            && D_001A4BE0.a25CC == 0xE) {
            pvars->attached_mask |= 1 << step;
        } else if (pvars->step_cuboids[step] != -1 && func_00382380(D_001A4C60, pvars->step_cuboids[step], 0)) {
            passed = 1;
        } else if (D_001A4BE0.a360 != 0) {
            passed = D_001A4BE0.a35C == (s32)D_L05_001DFB9C + (pvars->step_mobys[step] << 8);
        }
    } else if (D_001A4BE0.aA54 != (s32)D_L05_001DFB9C + (pvars->step_mobys[step] << 8)
               || D_001A4BE0.a25CC != 0xE) {
        passed = 1;
    }
    return passed;
}
/* localdecomp:end func_L05_00360070 */

/* localdecomp:start func_L05_003601F0 */
extern void func_L01_00448890(u8 *a0, u8 *a1, f32 f12, f32 f13, f32 f14, f32 f15, s32 a2);
extern f32 func_0038D160(f32, f32);

/* Sets the moby to half its class scale and turns its yaw smoothly towards the point at
   pvars+0x30. */
void func_L05_003601F0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 target_yaw;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.5f;
    target_yaw = func_0038D160(*(f32 *)(pvars + 0x30) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x34) - *(f32 *)(moby + 0x14));
    {
        f32 turn_rate = 2.0943953132e-4f;
        func_L01_00448890(moby + 0xF8, pvars + 0xAC, target_yaw, turn_rate, turn_rate, 0.02792526968f, 0);
    }
}
/* localdecomp:end func_L05_003601F0 */

/* localdecomp:start func_L05_00360280 */
/* Returns 1 for a moby of class 0x1684, or of class 0x15F7 whose pvars+0x70 is not -1; otherwise
   0, also for a null pointer. These are preferred as aim points. */
s32 func_L05_00360280(u8 *moby) {
    s32 class_id;
    s32 result;
    if (moby == 0) {
        return 0;
    }
    class_id = *(s16 *)(moby + 0xAA);
    if (class_id == 0x1684) {
        return 1;
    }
    result = 0;
    if (class_id == 0x15F7) {
        u8 *pvars = *(u8 **)(moby + 0x68);
        s32 x = *(s32 *)(pvars + 0x70);
        s32 m = -1;
        if (x != m) {
            return 1;
        }
    }
    return result;
}
/* localdecomp:end func_L05_00360280 */

/* localdecomp:start func_L05_003602D0 */
extern u16 *D_L05_0021DAE0[];
extern u8 *D_L05_001DFB9C;
__asm__(".extern D_L05_001DFB9C, 16");
extern s32 D_L05_001DFBD8;
extern s32 func_L01_00456250(u8 *);
extern f32 func_L01_0040E570(u8 *, void *);
extern s32 func_L05_00360280(u8 *);
/* Searches the moby group at pvars+0x50 for something to aim at near the point. A preferred
   class within 8 units across is returned at once and the point is moved onto it; otherwise
   returns the last member within 2.2 units, or 0. */
u8 *func_L05_003602D0(u8 *moby, void *point) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u16 *member = D_L05_0021DAE0[*(s32 *)(pvars + 0x50)];
    u8 *best = 0;
    s32 group;
    u8 *other;
    f32 dist_sq;
    while (1) {
        group = *(s32 *)(pvars + 0x50);
        if ((group & 0xFF) == 0xFF) break;
        if (D_L05_001DFBD8 < group) break;
        if (member == 0) break;
        if (!((s16)member[-1] >= 0 || member == D_L05_0021DAE0[group])) break;
        other = D_L05_001DFB9C + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other[0x20] != 0xFE) {
            if (other[0x20] == 0xFD) {
                member++;
                continue;
            }
            if (func_L01_00456250(other) != 0) {
                member++;
                continue;
            }
            dist_sq = func_L01_0040E570(other + 0x10, point);
            if (func_L05_00360280(other) != 0 && dist_sq < 64.0f) {
                *(u128_t *)point = *(u128_t *)(other + 0x10);
                return other;
            }
            if (dist_sq < 4.84f) {
                best = other;
            }
        }
        member++;
    }
    return best;
}
/* localdecomp:end func_L05_003602D0 */

/* localdecomp:start func_L05_00360448 */
extern vu0_v4 D_L05_001E2700;
extern f32 func_0038D098(f32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_0040C3C0(void *, s32, s32, s32, s32, s32, s32, f32, f32);

/* Draw callback for the teleport flash: a spinning quad facing the camera that swells and fades
   with the timer at pvars+0xBE. At the midpoint it shows the moby and restores its collision
   (pvars+0xCE = 2), or hides it and stops its sounds (1). */
void func_L05_00360448(u8 *moby) {
    vu0_v4 quad[4];
    vu0_v4 offset;
    u8 *pvars;
    f32 brightness;
    f32 size;
    s32 half_time;
    s32 alpha;
    s32 color;

    pvars = *(u8 **)(moby + 0x68);
    brightness = 1.0f - __builtin_fabsf(1.0f - (f32)(*(s16 *)(pvars + 0xBE) - 1) * 2.0f / (f32)(*(s16 *)(pvars + 0xBC) - 2));
    if (brightness < 0.0f) {
        return;
    }
    brightness = (1.0f - func_0038D098(brightness * 3.1415927f)) * 0.5f;
    half_time = (f32)(*(s16 *)(pvars + 0xBC) - 2) * 0.5f;
    size = brightness * 0.6f;
    if (pvars[0xCE] != 0 && half_time >= *(s16 *)(pvars + 0xBE)) {
        if (pvars[0xCE] == 2) {
            *(u16 *)(moby + 0x34) &= 0xFFBE;
            *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        } else {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
        }
        pvars[0xCE] = 0;
    }
    vec_sub_ab(&quad[0], &D_L05_001E2700, moby + 0x10);
    func_0038CF68(&quad[0], &quad[0], *(f32 *)(moby + 0x2C) * 15.5f + 2.0f);
    func_0038CF68(&quad[2], moby + 0xE0, *(f32 *)(moby + 0x2C) * 12.0f + 2.0f);
    func_0038CE90(&quad[1], &quad[2], &quad[0]);
    func_0038CF68(&quad[1], &quad[1], *(f32 *)(moby + 0x2C) * 26.0f + 2.0f);
    func_0038CF68(&offset, &quad[2], -1.8f);
    vec_add_ba(&quad[3], moby + 0x10, &offset);
    func_0038CE20(&quad[0], &quad[0], 0.5f);
    vec_add_ab(&quad[3], &quad[3], &quad[0]);
    *(f32 *)(pvars + 0xC0) = func_0038DAB8(*(f32 *)(pvars + 0xC0), 0.05585054f);
    if (brightness < 0.05f) {
        alpha = (u8)(s32)(brightness * 20.0f * 127.0f);
    } else {
        alpha = 0x7F;
    }
    color = (alpha << 24) | 0x808080;
    func_L01_0040C3C0(quad, 0x40, color, color, color, 0x4D, -1, size, *(f32 *)(pvars + 0xC0));
}
/* localdecomp:end func_L05_00360448 */

/* localdecomp:start func_L05_00360730 */
extern int abs(int);
typedef struct {
    char pad0[0x10];
    vu0_v4 pos;
    char pad20[0xC];
    f32 f2C;
    char pad30[0x90];
    char mat[0x38];
    f32 fF8;
} S_360730;

__asm__(".extern D_L05_001DD840, 8");
__asm__(".extern D_L05_001DD850, 8");
__asm__(".extern D_L05_001DD860, 8");
__asm__(".extern D_L05_001DD870, 8");
extern f32 D_L05_001DD840[2];
extern f32 D_L05_001DD850[2];
extern f32 D_L05_001DD860[2];
extern f32 D_L05_001DD870[2];
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_L05_00360868(u8 *, f32, f32);

/* Spawns the moby's thruster flames from five points across its back, mirrored left and right,
   each with its own size. */
void func_L05_00360730(S_360730 *moby) {
    s32 i = 0;
    vu0_v4 point;
    vu0_v4 offset;
    do {
        s32 table_index = 2 - abs(2 - i);
        *(vu0_q *)&offset = 0;
        offset.x = D_L05_001DD840[table_index];
        offset.y = D_L05_001DD850[table_index];
        offset.z = D_L05_001DD860[table_index];
        point = offset;
        if (i >= 3) {
            point.y = -point.y;
        }
        func_0038CE20(&point, &point, moby->f2C);
        func_0038D000(&point, &point, moby->mat);
        vec_add_ba(&point, &moby->pos, &point);
        func_L05_00360868((u8 *)&point, func_0038DAB8(moby->fF8, 3.1415927f), D_L05_001DD870[table_index]);
        i++;
    } while (i < 5);
}
/* localdecomp:end func_L05_00360730 */

/* localdecomp:start func_L05_00360868 */
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_00382468(s32);
extern void func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Spawns 4 to 8 orange flame particles at the point, thrown within 30 degrees of the yaw, scaled
   by size. */
void func_L05_00360868(u8 *pos, f32 yaw, f32 size) {
    f32 velocity[4];
    s32 left;
    s32 lifetime;
    s32 spin_sign;
    f32 speed;
    f32 yaw_jitter;
    f32 flame_yaw;
    f32 pitch;
    f32 flame_size;

    s32 count;
    count = func_00382498(4, 8);
    if (count > 0) {
        left = count;
        do {
            left--;
            speed = func_003824E0(15.0f, 20.0f) * 0.020000001f;
            yaw_jitter = func_003824E0(-0.52359879f, 0.52359879f);
            flame_yaw = func_0038DAB8(yaw, yaw_jitter);
            pitch = func_003824E0(-0.52359879f, 0.52359879f);
            func_00382760(velocity, speed, flame_yaw, pitch);
            flame_size = func_003824E0(2.5f, 3.0f) * size;
            lifetime = func_00382498(4, 10);
            spin_sign = func_00382468(2) != 0 ? 1 : -1;
            func_L01_0046FB40(pos, velocity, lifetime, 0x204080, spin_sign, 110, 32, 0, flame_size * 210000.0f, flame_size * 0.75f * 210000.0f, 0.0f);
        } while (left != 0);
    }
}
/* localdecomp:end func_L05_00360868 */
