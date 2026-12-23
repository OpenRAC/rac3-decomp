#include "common.h"
#include "vu0.h"

typedef int s128_0039AA50 __attribute__((mode(TI)));

/* localdecomp:start func_L08_0039B088 */
extern s32 D_001D6694;
extern s32 D_001D545C;
extern u8 *D_L08_001DF21C;
extern s32 D_L08_001F1FC0[];
extern s32 D_001A71A0[];
extern u8 D_001A4BE0[];

extern s32 func_L08_0039C028(u8 *);
extern void func_L01_004AA7E8(u8 *, s32);
extern s32 func_L01_004561E0(u8 *);
extern s32 func_L01_004561B8(u8 *);
extern s16 func_00382498(s32, s32);
extern s32 func_L01_00456250();
extern s32 func_0038CB00(void *);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L08_0039C480(u8 *);
extern void func_L08_0039CB60(u8 *);
extern void func_L08_0039CF78(u8 *);
extern void func_L08_0039C760(void *);
extern void func_L08_0039C930(u8 *);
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
extern s32 func_L01_0044E1B8(f32, u8 *);
extern void func_L01_0045AA30(u8 *, void *);
extern void func_L01_0045A748(u8 *, void *);
extern void func_L01_004468C8(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L08_0042CC70(f32, u8 *, void *, s32, s32, s32);
extern s32 func_L08_0042CDA8(u8 *, void *);
extern s32 func_L01_00454370(u8 *, void *);

/* Field access through a struct member, as the original's structs give: gcc 2.95's alias
 * analysis (MEM_IN_STRUCT_P against a fixed scalar) lets the scheduler move global loads
 * above these stores, as retail does. */
#define U8(p, o) (((struct { u8 _p[o]; u8 v; } *)(p))->v)
#define U16(p, o) (((struct { u8 _p[o]; u16 v; } *)(p))->v)
#define S16(p, o) (((struct { u8 _p[o]; s16 v; } *)(p))->v)
#define S64(p, o) (((struct { u8 _p[o]; long v; } *)(p))->v)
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

/* Update of the large splitting enemy. The sub-state picks the behavior (waiting, asleep until
   triggered, noticing the player, hit reaction) and the state runs it: idle, wander, chase,
   attack, and death. It is hidden during cutscenes, and on death it splits in two and bursts. */
void func_L08_0039B088(u8 *moby) {
    vu0_v4 v;
    vu0_v4 offset;
    vu0_v4 step;
    vu0_v4 leap_dir;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *trigger_moby;
    s32 hit_result;
    s32 trigger_ready;
    f32 angle, radius, frame;
    u8 *yaw_ptr;
    u8 *yaw_ptr3;
    f32 *goal_z;

    if (func_L08_0039C028(moby) != 0) goto kill;

    if (D_001D6694 == 2) {
        if ((U8(moby, 0x34) ^ 1) & 1) {
            S32(moby, 0x98) = 0;
            U16(moby, 0x34) = (U16(moby, 0x34) | 0x41) & ~0x1000;
            func_L01_004AA7E8(moby, 1);
            S32(pvars, 0x328) = 1;
        }
        return;
    }

    if (S32(pvars, 0x328) != 0) {
        restore_flags(moby);
        S32(pvars, 0x328) = 0;
    }

    switch (U8(moby, 0x95)) {
    case 0:
        if (func_L01_004561E0(moby) != 0 && S16(pvars, 0x2D6) == 0) {
            S16(pvars, 0x2D6) = (func_00382498(0, 100) * 5 + 2) / 6;
        }
        if (D_001D545C != 8) {
            trigger_ready = 1;
        } else if (S32(pvars, 0x300) == -1) {
            trigger_ready = 1;
        } else {
            trigger_ready = func_L01_00456250(D_L08_001DF21C + (S32(pvars, 0x300) << 8)) != 0;
        }
        if (S32(pvars, 0x314) != 0) {
            S32(moby, 0x98) = 0;
            U16(moby, 0x34) = (U16(moby, 0x34) | 0x41) & ~0x1000;
            func_L01_004AA7E8(moby, 1);
        }
        if (S16(pvars, 0x234) == 1 && func_0038CB00(pvars + 0x2D6) != 0 && trigger_ready) {
            if (U8(moby, 0x43) != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            func_L01_004450F0(moby, 5, 2);
            if (S32(pvars, 0x314) != 0) {
                restore_flags(moby);
                if (U8(moby, 0x43) != 9) {
                    func_003C3A10(moby, 9, 1, 2);
                }
                F32(pvars, 0x324) = F32(moby, 0xF8);
                func_L01_004450F0(moby, 3, -1);
            }
        } else if (S32(pvars, 0x2D8) != 0 && func_0038CB00(pvars + 0x2D6) != 0) {
            func_L01_004450F0(moby, 4, 1);
            S32(pvars, 0x2D8) = 0;
            if (S32(pvars, 0x2D0) < 250) {
                S32(pvars, 0x2D0) = (func_00382498(480, 600) * 5 + 2) / 6;
            }
        }
        break;
    case 4:
        if (S32(pvars, 0x300) != -1) {
            trigger_moby = D_L08_001DF21C + (S32(pvars, 0x300) << 8);
            if (S32(pvars, 0x304) == 0) {
                if (trigger_moby == 0 || U8(trigger_moby, 0x20) == 0xFE || U8(trigger_moby, 0x20) == 0xFD) {
                    restore_flags(moby);
                    if (U8(moby, 0x43) != 0) {
                        func_003C3A10(moby, 0, 0, 8);
                    }
                    func_L01_004450F0(moby, 5, 2);
                }
            } else if (S32(pvars, 0x304) == 1 && func_L01_00456250(trigger_moby) != 0) {
                restore_flags(moby);
                if (U8(moby, 0x43) != 0) {
                    func_003C3A10(moby, 0, 0, 8);
                }
                func_L01_004450F0(moby, 5, 2);
            }
        } else if (S32(pvars, 0x308) != -1) {
            u8 *watched_moby = D_L08_001DF21C + (S32(pvars, 0x308) << 8);
            if (watched_moby == 0 || U8(watched_moby, 0x20) == 0xFE || U8(watched_moby, 0x20) == 0xFD) {
                restore_flags(moby);
                if (U8(moby, 0x43) != 0) {
                    func_003C3A10(moby, 0, 0, 8);
                }
                func_L01_004450F0(moby, 5, 2);
            }
        }
        break;
    case 1:
        if (S16(pvars, 0x234) == 1) {
            if (U8(moby, 0x43) != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            func_L01_004450F0(moby, 5, 2);
        } else if (S32(pvars, 0x2D0) == 0) {
            func_L01_004450F0(moby, 1, 0);
        }
        break;
    case 2:
        if (S16(pvars, 0x234) != 1 && func_L01_004561E0(moby) == 0) {
            func_L01_004450F0(moby, 1, 0);
            if (U8(moby, 0x43) != 3) {
                func_003C3A10(moby, 3, 0, 8);
            }
            S32(pvars, 0x2D0) = (func_00382498(580, 600) * 5 + 2) / 6;
        }
        break;
    case 3:
        hit_result = func_L01_00454370(moby, pvars + 0x160);
        if ((hit_result & 1) || F32(pvars, 0x30) <= 0.0f) {
            func_L08_0039C480(moby);
            func_L08_0039CB60(moby);
            S32(moby, 0x98) = 0;
            U16(moby, 0x34) |= 0x41;
            func_L01_004450F0(moby, 10, 5);
            return;
        }
        if ((hit_result & 2) || func_L01_004395E0(moby) > 17.0f) {
            if (S16(pvars, 0x234) == 1) {
                if (U8(moby, 0x43) != 0) {
                    func_003C3A10(moby, 0, 0, 6);
                }
                func_L01_004450F0(moby, 5, 2);
            } else {
                func_L01_004450F0(moby, 4, 1);
                S32(pvars, 0x2D0) = (func_00382498(580, 600) * 5 + 2) / 6;
            }
        }
        break;
    }

    switch (U8(moby, 0x20)) {
    case 1:
        if ((U8(moby, 0x60) & 2) && S64(pvars, 0x310) == 0) {
            if (U8(moby, 0x43) != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 10:
        func_L08_0039CF78(moby);
        if (U16(moby, 0x96) < 34) break;
    kill:
        func_003C2880(moby);
        return;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            angle = func_00382538();
            radius = func_003824E0(4.0f, 8.0f);
            qzero(pvars + 0x2F0);
            F32(pvars, 0x2F0) = func_0038D098(angle) * radius;
            F32(pvars, 0x2F4) = func_0038D0B0(angle) * radius;
            vec_add_ab(pvars + 0x2F0, pvars + 0x2F0, pvars + 0x2E0);
            S16(pvars, 0x2D4) = func_00382498(300, 530);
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
            func_0038CF68(3.0f, &offset, moby + 0xC0);
            vec_add_ba(&v, moby + 0x10, &offset);
            func_L01_0045D218(moby, &v);
            if (func_0038DBA0(F32(moby, 0xF8), func_0038D160(F32(pvars, 0x2F0) - F32(moby, 0x10), F32(pvars, 0x2F4) - F32(moby, 0x14))) > 0.17453292f) {
                func_0038D890(moby + 0xC0, moby + 0xC0, moby + 0xE0, 0.09075713f);
                func_0038D890(moby + 0xD0, moby + 0xD0, moby + 0xE0, 0.09075713f);
                F32(moby, 0xF8) = func_0038D160(F32(moby, 0xC0), F32(moby, 0xC4));
            }
        } else {
            u8 *yaw_ptr2;
            func_L01_0045A898(F32(moby, 0xF8), moby, pvars + 0x2F0);
            yaw_ptr2 = moby + 0xF8;
            func_L01_00448890(yaw_ptr2, func_0038D160(F32(pvars, 0x2F0) - F32(moby, 0x10), F32(pvars, 0x2F4) - F32(moby, 0x14)), 0.0050265486f, 0.0050265486f, 0.12566371f, pvars + 0x2DC, 0);
        }
        if (func_0038CF38(moby + 0x10, pvars + 0x2F0) < 0.75f) {
            angle = func_00382538();
            radius = func_003824E0(2.0f, 6.0f);
            qzero(pvars + 0x2F0);
            F32(pvars, 0x2F0) = func_0038D098(angle) * radius;
            F32(pvars, 0x2F4) = func_0038D0B0(angle) * radius;
            vec_add_ab(pvars + 0x2F0, pvars + 0x2F0, pvars + 0x2E0);
        }
        if (func_0038CB00(pvars + 0x2D4) != 0) {
            if (U8(moby, 0x43) != 4) {
                func_003C3A10(moby, 4, 0, 8);
            }
            func_L01_004450F0(moby, 1, -1);
        }
        func_L08_0039C930(moby);
        break;
    case 3:
        yaw_ptr = moby + 0xF8;
        func_L01_00448890(yaw_ptr, func_0038D160(F32(pvars, 0x220) - F32(moby, 0x10), F32(pvars, 0x224) - F32(moby, 0x14)), 0.004886922f, 0.0018849557f, 0.06981318f, pvars + 0x2DC, 0);
        if (func_L01_004561B8(moby) != 0) {
            S32(pvars, 0x314) = 0;
            F32(pvars, 0x2E8) = F32(moby, 0x18);
            F32(pvars, 0x2F8) = F32(moby, 0x18);
        }
        if (U8(moby, 0x42) == 9) {
            frame = func_L01_004395E0(moby);
            if (frame > 8.0f && frame < 19.0f) {
                leap_dir.x = func_0038D098(F32(pvars, 0x324));
                leap_dir.y = func_0038D0B0(F32(pvars, 0x324));
                leap_dir.z = 0.0f;
                func_0038CF68(0.13636364f, &step, &leap_dir);
                vec_add_ba(&v, moby + 0x10, &step);
            }
            if (frame > 8.0f && frame < 14.0f) {
                func_003C41A0(&v.z, F32(pvars, 0x2F8) + 1.5f + 1.0f, 0.75f, 1.5f, 0.1875f, pvars + 0x318);
            }
            if (frame == 14.0f) {
                S32(pvars, 0x318) = 0;
            }
            if (frame > 14.0f && frame < 19.0f) {
                F32(moby, 0x48) = 0.7f;
                goal_z = &v.z;
                func_003C41A0(goal_z, func_003C3D30(0.5f, moby + 0x10, 0, 0), 0.14999999f, 1.8f, 0.089999996f, pvars + 0x318);
            }
            if (frame > 8.0f && frame < 19.0f) {
                vec_sub_ab(&offset, &v, moby + 0x10);
                func_L01_0045AA30(moby, &offset);
            }
        }
        if (U8(moby, 0x60) & 2) {
            F32(moby, 0x48) = 1.0f;
            func_L01_004450F0(moby, 5, -1);
            if (U8(moby, 0x43) != 0) {
                func_003C3A10(moby, 0, 0, 5);
            }
        }
        break;
    case 5:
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
            func_L01_0045D218(moby, pvars + 0x220);
            F32(moby, 0xF8) = func_0038D160(F32(moby, 0xC0), F32(moby, 0xC4));
        } else {
            func_L01_0045A748(moby, pvars + 0x220);
        }
        if (func_0038CF38(moby + 0x10, pvars + 0x220) < 1.5f
            && func_0038DBA0(F32(moby, 0xF8), func_0038D160(F32(pvars, 0x220) - F32(moby, 0x10), F32(pvars, 0x224) - F32(moby, 0x14))) < 0.43633232f) {
            if (U8(moby, 0x43) != 1) {
                func_003C3A10(moby, 1, 0, 8);
            }
            func_L01_004450F0(moby, 6, -1);
        }
        func_L08_0039C930(moby);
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
            func_L01_0045BD78(0.051200002f, 0.56000006f, 0.010053097f, 0.25132743f, moby);
        }
        if (U8(moby, 0x42) == 1 && func_L01_0044E1B8(30.0f, moby) != 0) {
            func_L01_004450F0(moby, 7, -1);
            if (U8(moby, 0x43) != 7) {
                func_003C3A10(moby, 7, 0, 5);
            }
        }
        if (func_L01_004395E0(moby) > 11.0f && func_L01_004395E0(moby) < 18.0f && U8(moby, 0x42) == 1) {
            func_L01_004468C8(moby, 0, 0.75f, S32(pvars, 0x230) == D_001A71A0[0] ? 1 : 0x10001, (f32)U8(pvars, 0x45), 1.5f, 0, 1, 0);
        }
        break;
    case 7:
        if (U8(moby, 0x60) & 2) {
            func_L01_004450F0(moby, 5, -1);
            if (U8(moby, 0x43) != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
        }
        break;
    }
    func_L08_0039C760(moby);
}
/* localdecomp:end func_L08_0039B088 */
