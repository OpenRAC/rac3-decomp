#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L11_003A8FE0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) q_3A8FE0;
typedef struct { u8 pad[0x464]; u8 spent[1]; } S_3A8FE0;
extern S_3A8FE0 D_L11_00234CC0;
__asm__(".extern D_L11_00234CC0, 16");
extern u8 *D_L11_001DEE1C;
extern u8 D_001BBE90[];
extern s32 D_001D545C;
extern u8 D_001A30B0[];
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_00456250(void *);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451290(void *, void *, s32);
extern void func_003C4098(void *, void *, void *, f32);
extern void func_L01_004515D8(void *, void *, void *);
extern void func_003A4F28(s32);

/* Update of a moby that tips over once: it starts when its trigger moby fires, or at once if the
   save data says it already happened. It then leans further from upright each frame, stops its
   sound after 100 frames and counts itself in the per-level kill counts. */
void func_L11_003A8FE0(u8 *moby)
{
    s32 *pvars = *(s32 **)(moby + 0x68);
    q_3A8FE0 gravity_up;
    q_3A8FE0 up;
    q_3A8FE0 new_up;
    s32 sound_slot;
    u8 *e;
    u16 uid;
    u8 *p;
    s32 b;

    if (pvars == 0) {
        return;
    }
    switch (moby[0x20]) {
    case 0:
        *(u16 *)(moby + 0x34) |= 0x100;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_L01_00456250(D_L11_001DEE1C + (pvars[0] << 8)) == 0) {
            uid = *(u16 *)(moby + 0xB2);
            if (D_L11_00234CC0.spent[(s16)uid] == 0) {
                b = D_001BBE90[((s16)uid >> 1) + (D_001D545C << 10)];
                if (uid & 1) {
                    if (((b >> 4) & 7) != 0) {
                        goto spawn;
                    }
                    break;
                }
                if ((b & 7) == 0) {
                    break;
                }
            }
        }
spawn:
        func_L01_004450F0(moby, 2, -1);
        func_003A52A0(0, 0, moby);
        break;
    case 2:
        if (*(u16 *)(moby + 0x96) < 200) {
            *(u16 *)(moby + 0x96) += 1;
        }
        func_L01_00451290(moby, &gravity_up, 1);
        up = *(q_3A8FE0 *)(moby + 0xE0);
        func_003C4098(&new_up, &up, &gravity_up, -0.02f);
        func_L01_004515D8(moby + 0xC0, &new_up, 0);
        if (*(u16 *)(moby + 0x96) >= 100) {
            sound_slot = pvars[1];
            if (sound_slot != -1) {
                e = D_001A30B0 + (sound_slot << 7);
                if (*(u8 **)(e + 0xDC) == moby && e[0xD0] != 0) {
                    func_003A4F28(sound_slot);
                }
            }
            pvars[1] = -1;
        }
        if (*(u16 *)(moby + 0xB2) & 1) {
            p = &D_001BBE90[(*(s16 *)(moby + 0xB2) >> 1) + (D_001D545C << 10)];
            if (((*p >> 4) & 7) != 7) {
                *p += 0x10;
            }
        } else {
            p = &D_001BBE90[(*(s16 *)(moby + 0xB2) >> 1) + (D_001D545C << 10)];
            if ((*p & 7) != 7) {
                *p += 1;
            }
        }
        break;
    }
}
/* localdecomp:end func_L11_003A8FE0 */

/* localdecomp:start func_L11_003A9260 */
extern u8 *D_L11_0021CB80[];

extern s32 func_L11_003A9860(u8 *);
extern void func_L11_003A9CB0(u8 *);
extern void func_L11_003A9D50(void *);
extern void func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);
extern void func_003C2880(u8 *);
extern s32 func_L01_004561E0(u8 *);
extern s32 func_00382498(s32, s32);
extern void func_003E8B18(void *, void *, void *, f32);
extern s32 func_003E7938(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern s32 func_L01_00454370(u8 *, u8 *);
extern void func_L01_00315900(u8 *, s32, s32);
extern s32 func_L01_004561B8(u8 *);
extern f32 func_003E7E28(void *, void *);
extern void func_003E7F68(void *, void *, f32);

/* Update of an enemy that follows a path. It dies with an explosion at zero health; otherwise it
   runs its alert states, walks towards the nearest path point and advances along the path. */
void func_L11_003A9260(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 d;
    u8 *path;
    u8 *current_path;
    f32 best_distance;
    s32 i;
    s32 r;

    if (func_L11_003A9860(moby) != 0) {
        func_003C2880(moby);
        return;
    }
    if (*(f32 *)(pvars + 0x30) <= 0.0f) {
        func_L11_003A9CB0(moby);
        func_L01_003303B8(moby + 0x10, 1, 0x28, 0x28, 0x28, 0x28, 0x41, 0, 3.0f, 0.0f, 0.0f, 2.0f,
                          0, 1, 1, 1, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_003C2880(moby);
        return;
    }
    switch (moby[0x95]) {
    case 0:
        if (func_L01_004561E0(moby) != 0) {
            *(u16 *)(pvars + 0x2D6) = (func_00382498(0, 0x1E) * 5 + 2) / 6;
        }
        func_003E8B18(moby + 0xD0, moby + 0xD0, moby + 0xE0, 0.041887905f);
        func_003E8B18(moby + 0xC0, moby + 0xC0, moby + 0xE0, 0.041887905f);
        if (*(s16 *)(pvars + 0x234) == 1) {
            if (func_003E7938(pvars + 0x2D6) != 0) {
                break;
            }
        }
        if (*(s32 *)(pvars + 0x2D8) == 0) {
            break;
        }
        if (func_003E7938(pvars + 0x2D6) == 0) {
            break;
        }
        *(s32 *)(pvars + 0x2D8) = 0;
        if (*(s32 *)(pvars + 0x2D0) < 250) {
            *(s32 *)(pvars + 0x2D0) = (func_00382498(0x1E0, 0x258) * 5 + 2) / 6;
        }
        break;
    case 1:
        if (*(s16 *)(pvars + 0x234) == 1) {
            func_L01_004450F0(moby, 3, 2);
        } else if (*(s32 *)(pvars + 0x2D0) == 0) {
            func_L01_004450F0(moby, 1, 0);
        }
        break;
    case 2:
        if (moby[0x42] == 2) {
            if (moby[0x20] != 4 && moby[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 2);
            }
        }
        if (moby[0x42] == 3 && (moby[0x60] & 2) != 0 && moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 2);
        }
        if (*(s16 *)(pvars + 0x234) != 1) {
            func_L01_004561E0(moby);
        }
        break;
    case 3:
        r = func_L01_00454370(moby, pvars + 0x160);
        if (r & 1) {
            func_L11_003A9CB0(moby);
            func_L01_00315900(moby, 0, 0);
            return;
        }
        if (r & 2) {
            if (*(s16 *)(pvars + 0x234) == 1) {
                func_L01_004450F0(moby, 3, 2);
            } else {
                func_L01_004450F0(moby, 2, 1);
                *(s32 *)(pvars + 0x2D0) = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    switch (moby[0x20]) {
    case 1:
        break;
    case 2:
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0 && moby[0x94] != 4) {
            path = D_L11_0021CB80[*(s32 *)(pvars + 0x2E4)];
            best_distance = 1.0e9f;
            for (i = 0; i < *(s32 *)path - 1; i++) {
                if (func_003E7E28(moby + 0x10, path + 0x10 + i * 0x10) < best_distance) {
                    best_distance = func_003E7E28(moby + 0x10, path + 0x10 + i * 0x10);
                    *(s32 *)(pvars + 0x2E8) = i;
                }
            }
        }
        if (*(s32 *)(pvars + 0x2E4) != -1) {
            current_path = D_L11_0021CB80[*(s32 *)(pvars + 0x2E4)];
            vec_sub_ba(&d, current_path + 0x10 + *(s32 *)(pvars + 0x2E8) * 0x10, moby + 0x10);
            func_003E7F68(&d, &d, *(s32 *)(pvars + 0x2E4) * 0.020000001f);
            if (func_003E7E28(moby + 0x10, current_path + 0x10 + *(s32 *)(pvars + 0x2E8) * 0x10) < 1.0f) {
                *(s32 *)(pvars + 0x2E8) += 1;
                if (*(s32 *)(pvars + 0x2E8) >= *(s32 *)current_path) {
                    *(s32 *)(pvars + 0x2E8) = 0;
                }
            }
        }
        if (*(u16 *)(moby + 0x96) >= 0xC9) {
            func_L01_004450F0(moby, 4, -1);
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 8);
            }
        }
        break;
    case 4:
        if (moby[0x42] == 1 && (moby[0x60] & 2) != 0 && moby[0x43] != 2) {
            func_003C3A10(moby, 2, 0, 2);
        }
        func_003E8B18(moby + 0xD0, moby + 0xD0, moby + 0xE0, 0.041887905f);
        func_003E8B18(moby + 0xC0, moby + 0xC0, moby + 0xE0, 0.041887905f);
        if (*(u16 *)(moby + 0x96) >= 0x33) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 5:
        break;
    }
    func_L11_003A9D50(moby);
}
/* localdecomp:end func_L11_003A9260 */

/* localdecomp:start func_L11_003A9860 */
extern vu0_v4 D_001A4C60;
extern s32 func_L11_003A9B30(u8 *);
extern void func_L11_003A9CB0(u8 *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038D810(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_L02_0034FD58(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Per-frame housekeeping of the path enemy: setup on the first frame, turns it partly towards
   the hero, takes hits and infection and registers it as an enemy looking for a target. Returns
   1 when it has died and should be removed. */
s32 func_L11_003A9860(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 d;
    vu0_v4 m[3];
    vu0_v4 q;
    vu0_v4 e;
    f32 t;
    f32 old_health;

    if (moby[0x20] == 0 && func_L11_003A9B30(moby) != 0) {
        return 1;
    }
    *(u16 *)(moby + 0x34) |= 0x100;
    vec_sub_ba(&d, &D_001A4C60, moby + 0x10);
    func_0038CF68(&d, &d, 1.0f);
    func_0038CF68(&e, &d, 1.0f);
    func_0038CE90(&q, &e, moby + 0xE0);
    func_0038CE20(&q, &q, 0.5f);
    t = func_0038CEA8(&q);
    q.w = -sqrt_asm(1.0f - t * t);
    func_0038D810(&q, m);
    func_0038D5F0(moby + 0xC0, m, moby + 0xC0);
    if (pvars[0x3E] == 2) {
        goto die;
    }
    old_health = *(f32 *)(pvars + 0x30);
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 1) != 0) {
        func_L02_0034FD58(moby);
    }
    if (*(f32 *)(pvars + 0x30) < old_health && moby[0x95] != 2) {
        func_L01_004450F0(moby, 3, 2);
    }
    func_L01_00452860(moby, pvars + 0x30, 0);
    if (pvars[0x5E] != 0) {
die:
        func_L11_003A9CB0(moby);
        return 1;
    }
    if (pvars[0x5F] != 0) {
        func_L01_00456BD0(moby, 5);
        if (moby[0x95] == 0) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 3, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
        }
    } else {
        func_L01_00456BD0(moby, 3);
        if (moby[0x95] == 0) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C0), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2C4), 10.0f, 1.0f);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C8), 0, 0, 0, 0, 1, 0, 0, 0, *(f32 *)(pvars + 0x2CC), 10.0f, 1.0f);
        }
    }
    return 0;
}
/* localdecomp:end func_L11_003A9860 */

/* localdecomp:start func_L11_003A9B30 */
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);

/* Sets up the path enemy's pvars (walker limits, 100 health) and starts it in state 1. Always
   returns 0. */
s32 func_L11_003A9B30(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(u16 *)(moby + 0x7C) = 0xFF;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    pvars[0x1D7] = 1;
    pvars[0x1D8] = 0;
    pvars[0x1D9] = 0;
    pvars[0x1DA] = 0;
    pvars[0x170] = 6;
    pvars[0x1A8] = 3;
    *(f32 *)(pvars + 0x19C) = 0.150000006f;
    pvars[0x1DB] = 0xFF;
    *(f32 *)(pvars + 0x70) = 0.699999988f;
    *(f32 *)(pvars + 0x74) = 0.5f;
    *(f32 *)(pvars + 0x78) = 0.5f;
    *(f32 *)(pvars + 0x7C) = 1.0f;
    *(f32 *)(pvars + 0x80) = 0.785398185f;
    *(f32 *)(pvars + 0xA0) = 0.34906584f;
    *(f32 *)(pvars + 0x9C) = 0.00392f;
    func_L01_0045BD78(moby, 0.020000001f, 0.40000004f, 0.010053097f, 0.25132743f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(u16 *)(pvars + 0x34) = 100;
        *(f32 *)(pvars + 0x30) = 100.0f;
    }
    pvars[0x39] = 1;
    pvars[0x3E] = 1;
    *(f32 *)(pvars + 0x40) = 2.0f;
    func_L01_004450F0(moby, 1, 0);
    if (moby[0x43] != 2) {
        func_003C3A10(moby, 2, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L11_003A9B30 */

/* localdecomp:start func_L11_003A9CB0 */
__asm__(".extern D_L11_001D66B0, 16");
extern u8 D_L11_001D66B0;
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_004443E8(void *, s32, s32);

/* Death effects of the path enemy: debris, death sound and kill record. */
void func_L11_003A9CB0(u8 *moby)
{
    func_L01_00451FE0(moby, 0x3FFF, &D_L11_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
    func_003A52A0(0, 0, moby);
    func_L01_004443E8(moby, 0, 3);
}
/* localdecomp:end func_L11_003A9CB0 */

/* localdecomp:start func_L11_003A9D50 */
void func_0038CAD0(s32);
void func_0038CB00(s32);

/* Ticks the path enemy's two timers and counts up its frames-in-state counter, stopping at
   0xFFFF. */
void func_L11_003A9D50(void *moby) {
    s32 pvars;
    u16 frames;

    pvars = *(s32 *)((u8 *)moby + 0x68);
    func_0038CAD0(pvars + 0x2D0);
    func_0038CB00(pvars + 0x2D4);
    frames = *(u16 *)((u8 *)moby + 0x96);
    if (frames <= 0xFFFEU) {
        *(u16 *)((u8 *)moby + 0x96) = (u16) (frames + 1);
    }
}
/* localdecomp:end func_L11_003A9D50 */
