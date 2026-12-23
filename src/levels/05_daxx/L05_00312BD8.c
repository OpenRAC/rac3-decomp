#include "common.h"

/* localdecomp:start func_L05_00312BD8 */
#include "vu0.h"

typedef int u128_00312BD8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00312BD8;

extern u8 D_001A4C60[];
extern u8 *D_L05_001DFC80;
__asm__(".extern D_L05_001DFC80, 4");
extern u8 *D_L05_001DFC80_00312BD8;
extern u8 *D_L05_0021ED80[];
extern u8 D_L05_001E2680[];
extern s32 func_00382380(void *, s32, s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern void func_L01_003F2AF8(s32, void *);
extern u8 *func_L01_003F2A50(s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
extern s32 func_L05_003E6220(s32);
extern void func_L05_003E63C0(s32, s32, s32);
extern void func_L01_003EB5E0(s32, s32);
extern s32 func_0038DC20(void *, f32);

/* Update of a camera zone moby. While the hero is inside the cuboid at pvars+0x10, it either
   keeps a camera volume added (only while the moby groups listed at pvars+0..0xC are not all
   cleared) or, if pvars+0x38 names a spline, puts the scripted camera on the spline's first
   point, looking at the hero. Otherwise it removes the volume or ends the scripted camera. */
void func_L05_00312BD8(u8 *moby) {
    V4_00312BD8 loc0;
    V4_00312BD8 loc10;
    u8 *pvars;
    u8 *volume;
    u8 *new_volume;
    u8 *active_volume;
    s32 hero_inside;
    s32 groups_cleared;
    f32 angle;

    pvars = *(u8 **)(moby + 0x68);
    /* The groups count as cleared when none has a live member; a zone listing no group at all
       never does. */
    groups_cleared = 1;
    hero_inside = func_00382380(D_001A4C60, *(s32 *)(pvars + 0x10), 0);
    if (*(s32 *)pvars == -1 && *(s32 *)(pvars + 4) == -1 && *(s32 *)(pvars + 8) == -1) {
        if (*(s32 *)(pvars + 0xC) == -1) {
            groups_cleared = 0;
        }
    }
    if (*(s32 *)pvars != -1 && func_L01_00445AD0(*(s32 *)pvars, -1, 0) != 0) {
        groups_cleared = 0;
    }
    if (*(s32 *)(pvars + 4) != -1 && func_L01_00445AD0(*(s32 *)(pvars + 4), -1, 0) != 0) {
        groups_cleared = 0;
    }
    if (*(s32 *)(pvars + 8) != -1 && func_L01_00445AD0(*(s32 *)(pvars + 8), -1, 0) != 0) {
        groups_cleared = 0;
    }
    if (*(s32 *)(pvars + 0xC) != -1 && func_L01_00445AD0(*(s32 *)(pvars + 0xC), -1, 0) != 0) {
        groups_cleared = 0;
    }
    /* State 0 only initializes; everything else runs from the next frame. */
    if (moby[0x20] != 0) {
        volume = *(u8 **)(pvars + 0x14);
        if (volume != 0) {
            if (hero_inside == 0 || groups_cleared != 0) {
                func_L01_003F2AF8(0, volume);
                *(s32 *)(pvars + 0x14) = 0;
                goto tail;
            }
        } else if (hero_inside == 0) {
            goto l404;
        } else if (groups_cleared == 0 && *(s32 *)(pvars + 0x38) == -1) {
            new_volume = func_L01_003F2A50(0, pvars[0x33]);
            *(u8 **)(pvars + 0x14) = new_volume;
            if (new_volume == 0) {
                return;
            }
            *(f32 *)new_volume = *(f32 *)(pvars + 0x18);
            angle = *(f32 *)(pvars + 0x1C);
            if (angle != -1.0f) {
                angle = angle * 0.017453292f;
            }
            *(f32 *)(new_volume + 0xC) = angle;
            *(f32 *)(new_volume + 4) = *(f32 *)(pvars + 0x20);
            *(f32 *)(new_volume + 8) = *(f32 *)(pvars + 0x24);
            if (pvars[0x45] == 0) {
                *(f32 *)(new_volume + 0x14) = *(f32 *)(pvars + 0x28);
            } else {
                *(f32 *)(new_volume + 0x14) = -1.0f;
            }
            angle = *(f32 *)(pvars + 0x2C);
            if (angle != -1.0f) {
                angle = angle * 0.017453292f;
            }
            *(f32 *)(new_volume + 0x10) = angle;
            *(u16 *)(new_volume + 0x1A) = pvars[0x30];
            new_volume[0x1E] = pvars[0x31];
            new_volume[0x1F] = pvars[0x32];
            new_volume[0x18] = pvars[0x46];
            if (*(s32 *)(pvars + 0x40) != -1) {
                *(s32 *)(new_volume + 0x34) = *(s32 *)(pvars + 0x40);
            }
            if (*(s32 *)(pvars + 0x34) == -1) {
                goto tail;
            }
            if (pvars[0x49] != 0) {
                *(u128_00312BD8 *)(new_volume + 0x20) = *(u128_00312BD8 *)((u8 *)((*(s32 *)(pvars + 0x34) << 7) + (s32)D_L05_001DFC80));
                goto tail;
            }
            vec_sub_ba(&loc10, (u8 *)((*(s32 *)(pvars + 0x34) << 7) + (s32)D_L05_001DFC80) + 0x30, D_001A4C60);
            *(u128_00312BD8 *)&loc0 = *(u128_00312BD8 *)&loc10;
            *(u128_00312BD8 *)(new_volume + 0x20) = *(u128_00312BD8 *)&loc0;
            goto tail;
        }
        if (hero_inside != 0 && *(s32 *)(pvars + 0x3C) == 0 && *(s32 *)(pvars + 0x38) != -1) {
            u8 *node = D_L05_0021ED80[*(s32 *)(pvars + 0x38)];
            u8 *np;
            *(u128_00312BD8 *)&loc0 = *(u128_00312BD8 *)D_001A4C60;
            loc0.z = loc0.z + 1.25f;
            np = node + 0x10;
            loc10.z = func_0038D160(loc0.x - *(f32 *)(node + 0x10), loc0.y - *(f32 *)(node + 0x14));
            loc10.y = -func_0038D160(func_0038CF38(np, &loc0), loc0.z - *(f32 *)(node + 0x18));
            loc10.x = 0.0f;
            func_L01_003EB438(0, D_L05_001E2680, D_L05_001E2680 + 0x10, 3, 100, 0);
            func_L01_003EB350(0, np);
            func_L01_003EB3C0(0, &loc10);
            *(s32 *)(pvars + 0x3C) = 1;
            goto tail;
        }
        if (hero_inside != 0) {
            if (*(s32 *)(pvars + 0x3C) == 0) {
                goto l41c;
            }
            if (*(s32 *)(pvars + 0x3C) == 1) {
                if (func_L05_003E6220(0) & 1) {
                    *(s32 *)(pvars + 0x3C) = 2;
                    func_L05_003E63C0(0, 1, 0);
                }
            }
            {
                u8 *node = D_L05_0021ED80[*(s32 *)(pvars + 0x38)];
                u8 *np;
                *(u128_00312BD8 *)&loc0 = *(u128_00312BD8 *)D_001A4C60;
                loc0.z = loc0.z + 1.25f;
                np = node + 0x10;
                loc10.z = func_0038D160(loc0.x - *(f32 *)(node + 0x10), loc0.y - *(f32 *)(node + 0x14));
                loc10.y = -func_0038D160(func_0038CF38(np, &loc0), loc0.z - *(f32 *)(node + 0x18));
                loc10.x = 0.0f;
                func_L01_003EB350(0, np);
                func_L01_003EB3C0(0, &loc10);
            }
            goto tail;
        }
    l404:
        if (*(s32 *)(pvars + 0x3C) != 0) {
            func_L01_003EB5E0(0, 1);
            *(s32 *)(pvars + 0x3C) = 0;
            goto tail;
        }
    l41c:
        if (volume == 0) {
            return;
        }
        if (*(s32 *)(pvars + 0x34) != -1) {
            if (pvars[0x49] != 0) {
                *(u128_00312BD8 *)(volume + 0x20) = *(u128_00312BD8 *)((u8 *)((*(s32 *)(pvars + 0x34) << 7) + (s32)D_L05_001DFC80));
            } else {
                vec_sub_ba(&loc10, (u8 *)((*(s32 *)(pvars + 0x34) << 7) + (s32)D_L05_001DFC80_00312BD8) + 0x30, D_001A4C60);
                *(u128_00312BD8 *)&loc0 = *(u128_00312BD8 *)&loc10;
                *(u128_00312BD8 *)(volume + 0x20) = *(u128_00312BD8 *)&loc0;
            }
        }
    tail:
        active_volume = *(u8 **)(pvars + 0x14);
        if (active_volume != 0) {
            /* Applied once, the first time the sphere at the cuboid's center passes the view
               frustum test. */
            if (pvars[0x47] == 0) {
                if (*(s32 *)(pvars + 0x34) != -1) {
                    *(u128_00312BD8 *)&loc0 = *(u128_00312BD8 *)((u8 *)((*(s32 *)(pvars + 0x34) << 7) + (s32)D_L05_001DFC80) + 0x30);
                    loc0.w = 1.0f;
                    if (func_0038DC20(&loc0, 255.0f) != -1) {
                        pvars[0x47] = 1;
                        if (pvars[0x45] != 0) {
                            *(f32 *)(*(u8 **)(pvars + 0x14) + 0x14) = *(f32 *)(pvars + 0x28);
                        }
                        if (pvars[0x44] != 0) {
                            (*(u8 **)(pvars + 0x14))[0x1F] = 0;
                            (*(u8 **)(pvars + 0x14))[0x1E] = 0;
                        }
                        if (pvars[0x48] != 0) {
                            (*(u8 **)(pvars + 0x14))[0x18] = 1;
                        }
                    }
                }
            }
            *(f32 *)(active_volume + 0x10) = *(f32 *)(pvars + 0x2C) * 0.017453292f;
        }
    } else {
        *(s32 *)(pvars + 0x14) = 0;
        *(s32 *)(pvars + 0x3C) = 0;
        pvars[0x47] = 0;
        moby[0x20] = 1;
        moby[0x30] = 0xFF;
    }
}
/* localdecomp:end func_L05_00312BD8 */
