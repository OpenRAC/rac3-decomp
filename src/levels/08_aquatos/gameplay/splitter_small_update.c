#include "common.h"
#include "vu0.h"

typedef int Q __attribute__((mode(TI)));

/* localdecomp:start func_L08_0039F5E0 */
extern s32 D_001D6694;
extern s32 D_001D545C;
extern u8 *D_L08_001DF21C;
extern s32 D_L08_001F1FC0[];
extern s32 D_001A71A0[];
extern u8 D_001A4BE0[];

extern s32 func_L08_003A0888(u8 *);
extern void func_L01_004AA7E8(u8 *, s32);
extern s32 func_L01_004561E0(u8 *);
extern s32 func_L01_004561B8(u8 *);
extern s16 func_00382498(s32, s32);
extern s32 func_L01_00456250();
extern s32 func_0038CB00(void *);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L08_003A0D40(u8 *);
extern void func_L08_003A1188(u8 *);
extern void func_L08_003A15A8(u8 *);
extern void func_L08_003A0D90(u8 *);
extern void func_L08_003A0F48(u8 *);
extern void func_003C2880(u8 *);
extern f32 func_003C3D30(f32, void *, s32, s32);
extern void func_003C41A0(void *, f32, f32, f32, f32, void *);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L01_00456500(void *, s32);
extern void func_L01_0045BD78(f32, f32, f32, f32, u8 *);
extern void func_0038CF68(f32, void *, void *);
extern void func_L01_0045D218(u8 *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_L01_0045A898(f32, u8 *, void *);
extern void func_L01_00448890(void *, f32, f32, f32, f32, void *, s32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_L01_004395E0(u8 *);
extern void func_L01_0045AA30(u8 *, void *);
extern void func_L01_0045A748(u8 *, void *);
extern void func_L01_004468C8(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L08_0042CC70(f32, u8 *, void *, s32, s32, s32);
extern s32 func_L08_0042CDA8(u8 *, void *);

/* Field access through a struct member, as the original's structs give: gcc 2.95's alias
 * analysis (MEM_IN_STRUCT_P against a fixed scalar) lets the scheduler move global loads
 * above these stores, as retail does. */
#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S32(p, o) (((struct { u8 _p[o]; s32 v; } *)(p))->v)
#define F32(p, o) (((struct { u8 _p[o]; f32 v; } *)(p))->v)

/* Makes a hidden moby visible and solid again, taking its flag 0x1000 and collision from its
   class. */
static inline void restore_flags(u8 *moby) {
    u8 *moby_class = *(u8 **)(moby + 0x24);
    U16(moby, 0x34) &= ~0x41;
    U16(moby, 0x34) |= U16(moby_class, 0x44) & 0x1000;
    S32(moby, 0x98) = S32(moby_class, 0x10);
}

/* Update of the small splitting enemy. The sub-state picks the behavior (waiting, asleep until
   triggered, noticing the player, hit reaction) and the state runs it: idle, wander, chase,
   attack, and death. It can also be flung in an arc when it appears, and is removed if it leaves
   the level bounds; on death it bursts without splitting. */
void func_L08_0039F5E0(u8 *moby) {
    vu0_v4 v;
    vu0_v4 offset;
    vu0_v4 step;
    vu0_v4 leap_dir;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *trigger_moby;
    s32 shape_group;
    s32 point_ok;
    f32 angle, radius, frame, launch_yaw, yaw_to_moby;
    u8 *yaw_ptr;
    f32 *goal_z;
    u8 *hero;

    if (func_L08_003A0888(moby) != 0) goto kill;

    if (D_001D6694 == 2) {
        if ((U8(moby, 0x34) ^ 1) & 1) {
            S32(moby, 0x98) = 0;
            U16(moby, 0x34) = (U16(moby, 0x34) | 0x41) & ~0x1000;
            func_L01_004AA7E8(moby, 1);
            S32(pvars, 0x250) = 1;
        }
        return;
    }

    if (S32(pvars, 0x250) != 0) {
        restore_flags(moby);
        S32(pvars, 0x250) = 0;
    }

    switch (U8(moby, 0x95)) {
    case 0:
        if (func_L01_004561E0(moby) != 0 && S16(pvars, 0x196) == 0) {
            S16(pvars, 0x196) = (func_00382498(0, 100) * 5 + 2) / 6;
        }
        if (D_001D545C == 8 && S32(pvars, 0x1C0) != -1) {
            func_L01_00456250(D_L08_001DF21C + (S32(pvars, 0x1C0) << 8));
        }
        if (S32(pvars, 0x1C4) == 1) {
            S32(moby, 0x98) = 0;
            U16(moby, 0x34) = (U16(moby, 0x34) | 0x41) & ~0x1000;
            func_L01_004AA7E8(moby, 1);
        }
        if (S16(pvars, 0x174) == 1 && func_0038CB00(pvars + 0x196) != 0 && U8(moby, 0x20) != 1 && U8(moby, 0x20) != 2) {
            if (U8(moby, 0x43) != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            func_L01_004450F0(moby, 6, 2);
            if (S32(pvars, 0x1C4) == 1) {
                restore_flags(moby);
                if (U8(moby, 0x43) != 5) {
                    func_003C3A10(moby, 5, 2, 2);
                }
                F32(pvars, 0x1D8) = F32(moby, 0xF8);
                func_L01_004450F0(moby, 9, -1);
            }
        } else if (S32(pvars, 0x198) != 0 && func_0038CB00(pvars + 0x196) != 0) {
            func_L01_004450F0(moby, 5, 1);
            S32(pvars, 0x198) = 0;
            if (S32(pvars, 0x190) < 250) {
                S32(pvars, 0x190) = (func_00382498(480, 600) * 5 + 2) / 6;
            }
        }
        break;
    case 4:
        if (S32(pvars, 0x1C0) != -1) {
            trigger_moby = D_L08_001DF21C + (S32(pvars, 0x1C0) << 8);
            if (S32(pvars, 0x1C4) == 0) {
                if (trigger_moby == 0 || U8(trigger_moby, 0x20) == 0xFE || U8(trigger_moby, 0x20) == 0xFD) {
                    restore_flags(moby);
                    if (U8(moby, 0x43) != 2) {
                        func_003C3A10(moby, 2, 0, 8);
                    }
                    func_L01_004450F0(moby, 1, 2);
                }
            } else if (S32(pvars, 0x1C4) == 1 && func_L01_00456250(trigger_moby) != 0) {
                restore_flags(moby);
                if (U8(moby, 0x43) != 2) {
                    func_003C3A10(moby, 2, 0, 8);
                }
                func_L01_004450F0(moby, 1, 2);
            }
        } else if (S32(pvars, 0x1C8) != -1) {
            u8 *watched_moby = D_L08_001DF21C + (S32(pvars, 0x1C8) << 8);
            if (watched_moby == 0 || U8(watched_moby, 0x20) == 0xFE || U8(watched_moby, 0x20) == 0xFD) {
                restore_flags(moby);
                if (U8(moby, 0x43) != 2) {
                    func_003C3A10(moby, 2, 0, 8);
                }
                func_L01_004450F0(moby, 1, 2);
            }
        }
        break;
    case 1:
        if (S16(pvars, 0x174) == 1 && U8(moby, 0x20) != 1 && U8(moby, 0x20) != 2) {
            if (U8(moby, 0x43) != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            func_L01_004450F0(moby, 6, 2);
        } else if (S32(pvars, 0x190) == 0) {
            func_L01_004450F0(moby, 3, 0);
        }
        break;
    case 2:
        if (S16(pvars, 0x174) != 1 && func_L01_004561E0(moby) == 0) {
            func_L01_004450F0(moby, 4, 0);
            if (U8(moby, 0x43) != 0) {
                func_003C3A10(moby, 0, 0, 0);
            }
            S32(pvars, 0x190) = (func_00382498(580, 600) * 5 + 2) / 6;
        }
        break;
    case 3:
        if (F32(pvars, 0x30) <= 0.0f) {
            func_L08_003A0D40(moby);
            func_L08_003A1188(moby);
            S32(moby, 0x98) = 0;
            U16(moby, 0x34) |= 0x41;
            func_L01_004450F0(moby, 11, 5);
            return;
        }
        if (U8(moby, 0x43) != 0) {
            func_003C3A10(moby, 0, 0, 8);
        }
        func_L01_004450F0(moby, 6, 2);
        break;
    }

    switch (U8(moby, 0x20)) {
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            if (U8(moby, 0x43) != 2) {
                func_003C3A10(moby, 2, 2, 2);
            }
            S16(pvars, 0x36) = 0x21;
        }
        if (D_L08_001F1FC0[0] != 1) {
            func_003C41A0(moby + 0x18, func_003C3D30(0.5f, moby + 0x10, 0, 0), 0.00392f, 0.00392f, 0.16000001f, pvars + 0x19C);
        }
        if (U8(moby, 0x60) & 2) {
            func_L01_004450F0(moby, 3, -1);
            if (U8(moby, 0x43) != 1) {
                func_003C3A10(moby, 1, 0, 8);
            }
        }
    case 3:
        if ((D_L08_001F1FC0[0] != 0 || S32(pvars, 0x1C4) == 0) && (U8(moby, 0x60) & 2)) {
            if (U8(moby, 0x43) != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    case 11:
        func_L08_003A15A8(moby);
        if (U16(moby, 0x96) < 26) break;
        goto kill;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            do {
                point_ok = 1;
                angle = func_00382538();
                radius = func_003824E0(4.0f, 8.0f);
                qzero(pvars + 0x1B0);
                F32(pvars, 0x1B0) = func_0038D098(angle) * radius;
                F32(pvars, 0x1B4) = func_0038D0B0(angle) * radius;
                vec_add_ab(pvars + 0x1B0, pvars + 0x1B0, pvars + 0x1A0);
                shape_group = S32(pvars, 0x254);
                if ((u32)(shape_group + 1) >= 2 && func_L01_00456500(pvars + 0x1B0, shape_group) == 0) {
                    point_ok = 0;
                }
            } while (point_ok == 0);
            S16(pvars, 0x194) = func_00382498(300, 530);
            if (D_001D545C == 0x1C) {
                S32(pvars, 0xA8) |= 4;
                F32(pvars, 0x7C) = F32(pvars, 0x78) = 0.7f;
                U16(moby, 0x34) |= 0x100;
                F32(pvars, 0x80) = 12.566371f;
                S32(pvars, 0xA8) |= 1;
            }
            func_L01_0045BD78(0.0032000002f, 0.040000003f, 0.010053097f, 0.25132743f, moby);
        }
        if (D_001D545C == 0x1C) {
            func_0038CF68(3.0f, &offset, moby + 0xC0);
            vec_add_ba(&v, moby + 0x10, &offset);
            func_L01_0045D218(moby, &v);
            if (func_0038DBA0(F32(moby, 0xF8), func_0038D160(F32(pvars, 0x1B0) - F32(moby, 0x10), F32(pvars, 0x1B4) - F32(moby, 0x14))) > 0.17453292f) {
                func_0038D890(moby + 0xC0, moby + 0xC0, moby + 0xE0, 0.09075713f);
                func_0038D890(moby + 0xD0, moby + 0xD0, moby + 0xE0, 0.09075713f);
                F32(moby, 0xF8) = func_0038D160(F32(moby, 0xC0), F32(moby, 0xC4));
            }
        } else {
            func_L01_0045A898(F32(moby, 0xF8), moby, pvars + 0x1B0);
            yaw_ptr = moby + 0xF8;
            func_L01_00448890(yaw_ptr, func_0038D160(F32(pvars, 0x1B0) - F32(moby, 0x10), F32(pvars, 0x1B4) - F32(moby, 0x14)), 0.0050265486f, 0.0050265486f, 0.12566371f, pvars + 0x19C, 0);
        }
        if (func_0038CF38(moby + 0x10, pvars + 0x1B0) < 0.75f) {
            angle = func_00382538();
            radius = func_003824E0(2.0f, 6.0f);
            qzero(pvars + 0x1B0);
            F32(pvars, 0x1B0) = func_0038D098(angle) * radius;
            F32(pvars, 0x1B4) = func_0038D0B0(angle) * radius;
            vec_add_ab(pvars + 0x1B0, pvars + 0x1B0, pvars + 0x1A0);
        }
        if (func_0038CB00(pvars + 0x194) != 0) {
            if (U8(moby, 0x43) != 1) {
                func_003C3A10(moby, 1, 0, 8);
            }
            func_L01_004450F0(moby, 3, -1);
        }
        func_L08_003A0F48(moby);
        break;
    case 9:
        yaw_ptr = moby + 0xF8;
        func_L01_00448890(yaw_ptr, func_0038D160(F32(pvars, 0x160) - F32(moby, 0x10), F32(pvars, 0x164) - F32(moby, 0x14)), 0.0053756144f, 0.0018849557f, 0.09424779f, pvars + 0x19C, 0);
        if (func_L01_004561B8(moby) != 0) {
            S32(pvars, 0x1C4) = 0;
            F32(pvars, 0x1A8) = F32(moby, 0x18);
            F32(pvars, 0x1B8) = F32(moby, 0x18);
            func_L08_003A1188(moby);
        }
        frame = func_L01_004395E0(moby);
        if (U8(moby, 0x42) == 5) {
            F32(moby, 0x48) = 0.7f;
            if (frame > 8.0f && frame < 18.0f) {
                leap_dir.x = func_0038D098(F32(pvars, 0x1D8));
                leap_dir.y = func_0038D0B0(F32(pvars, 0x1D8));
                leap_dir.z = 0.0f;
                func_0038CF68(0.25f, &step, &leap_dir);
                vec_add_ba(&v, moby + 0x10, &step);
            }
            if (frame > 8.0f && frame < 14.0f) {
                func_003C41A0(&v.z, F32(pvars, 0x1B8) + 2.0f + 1.0f, 0.8333333f, 1.6666666f, 0.20833333f, pvars + 0x1D4);
            }
            if (frame == 14.0f) {
                S32(pvars, 0x1D4) = 0;
            }
            if (frame > 14.0f && frame < 18.0f) {
                F32(moby, 0x48) = 0.7f;
                goal_z = &v.z;
                func_003C41A0(goal_z, func_003C3D30(0.5f, moby + 0x10, 0, 0), 0.20833333f, 2.5f, 0.125f, pvars + 0x1D4);
            }
            if (frame > 8.0f && frame < 18.0f) {
                vec_sub_ab(&offset, &v, moby + 0x10);
                func_L01_0045AA30(moby, &offset);
            }
        }
        if (frame > 24.0f) {
            F32(moby, 0x48) = 1.0f;
            func_L01_004450F0(moby, 6, -1);
            if (U8(moby, 0x43) != 0) {
                func_003C3A10(moby, 0, 0, 6);
            }
        }
        break;
    case 6:
        if (func_L01_004561B8(moby) != 0) {
            if (D_001D545C == 0x1C) {
                S32(pvars, 0xA8) |= 4;
                F32(pvars, 0x7C) = F32(pvars, 0x78) = 0.7f;
                U16(moby, 0x34) |= 0x100;
                F32(pvars, 0x80) = 12.566371f;
                S32(pvars, 0xA8) |= 1;
            }
            func_L01_0045BD78(0.0064000003f, 0.080000006f, 0.010053097f, 0.25132743f, moby);
        }
        if (D_001D545C == 0x1C) {
            func_L01_0045D218(moby, pvars + 0x160);
            F32(moby, 0xF8) = func_0038D160(F32(moby, 0xC0), F32(moby, 0xC4));
        } else {
            func_L01_0045A748(moby, pvars + 0x160);
        }
        if (func_0038CF38(moby + 0x10, pvars + 0x160) < 1.5f
            && func_0038DBA0(F32(moby, 0xF8), func_0038D160(F32(pvars, 0x160) - F32(moby, 0x10), F32(pvars, 0x164) - F32(moby, 0x14))) < 0.43633232f) {
            if (U8(moby, 0x43) != 4) {
                func_003C3A10(moby, 4, 0, 8);
            }
            func_L01_004450F0(moby, 7, -1);
        }
        func_L08_003A0F48(moby);
        break;
    case 7:
        if (func_L01_004561B8(moby) != 0) {
            if (D_001D545C == 0x1C) {
                S32(pvars, 0xA8) |= 4;
                F32(pvars, 0x7C) = F32(pvars, 0x78) = 0.7f;
                U16(moby, 0x34) |= 0x100;
                F32(pvars, 0x80) = 12.566371f;
                S32(pvars, 0xA8) |= 1;
            }
            func_L01_0045BD78(0.051200002f, 0.56000006f, 0.010053097f, 0.25132743f, moby);
        }
        if (U8(moby, 0x60) & 2) {
            func_L01_004450F0(moby, 8, -1);
            if (U8(moby, 0x43) != 3) {
                func_003C3A10(moby, 3, 7, 5);
            }
        }
        if (func_L01_004395E0(moby) > 11.0f && func_L01_004395E0(moby) < 18.0f && U8(moby, 0x42) == 4) {
            func_L01_004468C8(moby, 0, 0.75f, S32(pvars, 0x170) == D_001A71A0[0] ? 1 : 0x10001, (f32)U8(pvars, 0x45), 1.5f, 0, 1, 0);
        }
        break;
    case 2: {
        if (func_L01_004561B8(moby) != 0) {
            F32(pvars, 0x200) = func_003824E0(0.012f, 0.016800001f);
            U8(pvars, 0x22D) = 3;
            S32(pvars, 0x210) = 0x200;
            F32(pvars, 0x218) = 0.5f;
            F32(pvars, 0x208) = 0.10000001f;
            F32(pvars, 0x20C) = 0.14000002f;
            S32(pvars, 0x214) = 12;
            F32(pvars, 0x244) = F32(pvars, 0x240) = -1.0f;
            hero = D_001A4BE0;
            yaw_to_moby = func_0038D160(F32(moby, 0x10) - F32(hero, 0x80), F32(moby, 0x14) - F32(hero, 0x84));
            if (S32(pvars, 0x1DC) != 0) {
                launch_yaw = func_0038DAB8(yaw_to_moby, 0.17453292f);
            } else {
                launch_yaw = func_0038DAB8(yaw_to_moby, -0.17453292f);
            }
            frame = launch_yaw;
            func_L08_0042CC70(frame, moby, pvars + 0x1F0, 6, 2, 0);
        }
        yaw_ptr = moby + 0xF8;
        func_L01_00448890(yaw_ptr, func_0038D160(F32(pvars, 0x160) - F32(moby, 0x10), F32(pvars, 0x164) - F32(moby, 0x14)), 0.0053756144f, 0.0018849557f, 0.09424779f, pvars + 0x19C, 0);
        if (func_L08_0042CDA8(moby, pvars + 0x1F0) & 1) {
            func_L01_004450F0(moby, 1, 1);
        }
        if (F32(moby, 0x10) < 2.0f || F32(moby, 0x10) > 1021.0f || F32(moby, 0x14) < 2.0f || F32(moby, 0x14) > 1021.0f
            || F32(moby, 0x18) < 2.0f || F32(moby, 0x18) > 1021.0f) {
        kill:
            func_003C2880(moby);
            return;
        }
        break;
    }
    case 8:
        if (U8(moby, 0x60) & 2) {
            func_L01_004450F0(moby, 6, -1);
            if (U8(moby, 0x43) != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
        }
        break;
    }
    func_L08_003A0D90(moby);
}
/* localdecomp:end func_L08_0039F5E0 */
