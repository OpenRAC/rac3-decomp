#include "vu0.h"
#include "common.h"

typedef struct {
    s32 segment;
    f32 val;
} E_00353160;
typedef struct {
    u8 pad0[0x274];
    s32 marker_count;
    u8 pad1[0x280 - 0x278];
    E_00353160 markers[1];
} O_00353160;

typedef int u128_t __attribute__((mode(TI)));

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00352CA0;
typedef struct {
    V_00352CA0 dir;
    u8 pad10[8];
    u8 b18;
    u8 pad19;
    u16 h1A;
    f32 f1C;
    s32 flags;
    u8 pad24[0x30 - 0x24];
} D_00352CA0;
typedef struct { u8 pad[0x18]; u8 *target; } G_00352CA0;

/* localdecomp:start func_L06_00351930 */
extern void func_003C3A10(u8 *, s32, s32, s32);
/* Blends the moby and its part moby (pvars +0x260) into animation sequence a2, unless the moby
   is already playing it. a3 and a4 are passed on to moby_anim_blend. */
void func_L06_00351930(u8 *moby, u8 *pvars, s32 sequence, s32 start_frame, s32 blend_frames) {
    if (moby[67] != sequence) {
        func_003C3A10(moby, sequence, start_frame, blend_frames);
        func_003C3A10(*(u8 **)(pvars + 608), sequence, start_frame, blend_frames);
    }
}
/* localdecomp:end func_L06_00351930 */

/* localdecomp:start func_L06_003519A0 */
extern void func_003C3A10(u8 *, s32, s32, s32);
/* Blends the moby alone into the given animation sequence, unless it is already playing it. The
   second argument is unused. */
void func_L06_003519A0(u8 *moby, s32 a1, s32 sequence, s32 start_frame, s32 blend_frames) {
    if (moby[67] != sequence) {
        func_003C3A10(moby, sequence, start_frame, blend_frames);
    }
}
/* localdecomp:end func_L06_003519A0 */

/* localdecomp:start func_L06_003519D0 */
extern void func_003C3A10(u8 *o, s32 a, s32 b, s32 c);

/* Blends only the part moby (pvars +0x260) into animation sequence x, unless it is already
   playing it. */
void func_L06_003519D0(s32 unused, u8 *pvars, s32 sequence, s32 start_frame, s32 blend_frames) {
    u8 *part = *(u8 **)(pvars + 608);
    if (part[67] != sequence) {
        func_003C3A10(part, sequence, start_frame, blend_frames);
    }
}
/* localdecomp:end func_L06_003519D0 */

/* localdecomp:start func_L06_00351A08 */
extern void func_003C3A10(u8 *o, s32 a, s32 b, s32 c);
typedef struct { u8 pad[0x10]; u8 x10; } M_350D10;
typedef struct { u8 pad[0x48]; M_350D10 *x48[1]; } L_350D10;
typedef struct { u8 pad[0x24]; L_350D10 *x24; u8 pad28[0x41 - 0x28]; u8 x41; u8 x42; u8 x43; } A_350D10;
typedef struct { u8 pad[0x260]; A_350D10 *x260; } B_350D10;
/* Brings the moby into step with its part moby: when their animation sequences differ, blends
   the moby into the part's sequence, starting at the part's current frame plus a tenth of the
   blend length, wrapped to the sequence's frame count. */
void func_L06_00351A08(A_350D10 *moby, B_350D10 *pvars, s32 blend_frames) {
    A_350D10 *part = pvars->x260;
    s32 sequence = part->x43;
    if (moby->x43 != sequence) {
        ((void (*)(A_350D10 *, s32, s32, s32))func_003C3A10)(moby, sequence, (part->x41 + blend_frames / 10) % moby->x24->x48[sequence]->x10, blend_frames);
    }
}
/* localdecomp:end func_L06_00351A08 */

/* localdecomp:start func_L06_00351A68 */
extern void func_003C3A10(u8 *, s32, s32, s32);
/* Changes the walking animation of the moby and its part while keeping the phase of the step:
   from sequence 5, 0x14 or 0x15 the new sequence starts at the matching point of its cycle. From
   any other sequence it blends from frame 0. */
void func_L06_00351A68(u8 *moby, u8 *pvars, s32 sequence) {
    f32 phase;
    s32 frame;

    if (moby[0x43] == sequence) {
        return;
    }
    if (moby[0x43] == 5) {
        phase = moby[0x41] / 40.0f;
    } else if (moby[0x43] == 0x15) {
        phase = moby[0x41] / 50.0f;
    } else if (moby[0x43] == 0x14) {
        phase = moby[0x41] / 50.0f;
    } else {
        func_003C3A10(moby, sequence, 0, 10);
        func_003C3A10(*(u8 **)(pvars + 0x260), sequence, 0, 10);
        return;
    }
    if (sequence == 5) {
        frame = ((s32)(phase * 40.0f) + 1) % (*(u8 **)(*(u8 **)(moby + 0x24) + 0x5C))[0x10];
    } else if (sequence == 0x15) {
        frame = ((s32)(phase * 50.0f) + 1) % (*(u8 **)(*(u8 **)(moby + 0x24) + 0x9C))[0x10];
    } else {
        frame = ((s32)(phase * 50.0f) + 1) % (*(u8 **)(*(u8 **)(moby + 0x24) + 0x98))[0x10];
    }
    func_003C3A10(moby, sequence, frame, 10);
    func_003C3A10(*(u8 **)(pvars + 0x260), sequence, frame, 10);
}
/* localdecomp:end func_L06_00351A68 */

/* localdecomp:start func_L06_00351BB8 */
extern s32 D_L06_001E8458[];
extern void func_003C2F58(u8 *a, s32 b, f32 *out);
extern s32 func_003D3CB0(void *a, void *b, s32 c, u8 *d, s32 e);

/* Line-of-sight test from part joint 4 to the target position (pvars +0x220). Returns 0 with no
   target; returns 1 when coll_line reports nothing, otherwise 1 only if the moby it hit is the
   current target (pvars +0x230). */
s32 func_L06_00351BB8(u8 *moby, u8 *pvars) {
    f32 joint_pos[4];
    s32 hit_moby;
    if (*(s16 *)(pvars + 0x23C) != 0) {
        func_003C2F58(*(u8 **)(pvars + 0x260), 4, joint_pos);
        if (func_003D3CB0(joint_pos, pvars + 0x220, 0, moby, 0) == 0) {
            return 1;
        }
        hit_moby = D_L06_001E8458[0];
        if (hit_moby == 0) {
            return 0;
        }
        return hit_moby == *(s32 *)(pvars + 0x230);
    }
    return 0;
}
/* localdecomp:end func_L06_00351BB8 */

/* localdecomp:start func_L06_00351C48 */
extern void func_L01_0044ABD0(void *, void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_0038CC88(void *, void *, s32);
extern void func_L06_00352110(u8 *, u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L01_00456BD0(void *, s32);
extern s32 func_L01_00456C98(void *, s32, f32, void *, f32, s32, s32, s32, s32, f32, s32, s32, s32);
extern s32 func_0038CAD0(s32 *);
extern void func_L06_00351678(u8 *, u8 *);
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_00451DF8(void *, void *, s32, s32, f32);
extern u8 D_L06_001E1700_00351C48[];
extern u8 D_001A4C60[];
extern s32 D_001A71A0[];

/* Per-frame upkeep of the Megabot: handles incoming hits (flinching, dying), looks for a target,
   runs its timers and drives the part's joint layer. Returns 0 if the moby was destroyed, 1
   otherwise; state 0x1F only updates the color pulses. */
s32 func_L06_00351C48(u8 *moby, u8 *pvars) {
    s32 hit_type;
    u8 *part;

    if (moby[0x20] == 0x1F) {
        func_L01_0044ABD0(moby, pvars + 0x160);
        func_L01_0044ABD0(*(u8 **)(pvars + 0x260), pvars + 0x250);
        return 1;
    }
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L06_001E1700_00351C48, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
    part = *(u8 **)(pvars + 0x260);
    if (part != 0 && part[0x31] != 0) {
        if (func_L01_0040E548(D_L06_001E1700_00351C48, part + 0x10) < 576.0f) {
            func_L01_004472C0(*(u8 **)(pvars + 0x260));
            (*(u8 **)(pvars + 0x260))[0x6F] = 0x16;
        }
    }
    hit_type = func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0);
    if (hit_type != 0 || *(f32 *)(pvars + 0x30) <= 0.0f) {
        func_0038CC88(pvars + 0x250, pvars + 0x160, 0x10);
        if (hit_type == 5) {
            func_L06_00352110(moby, pvars);
            return 0;
        }
        if (hit_type == 4 || *(f32 *)(pvars + 0x30) <= 0.0f) {
            if (*(s32 *)(pvars + 0x350) != 0) {
                func_L06_00352110(moby, pvars);
                return 0;
            }
            func_L01_004450F0(moby, 0x1F, -1);
            return 1;
        }
        if ((hit_type == 2 && 0.0f < *(f32 *)(pvars + 0x328)) || hit_type == 3) {
            if ((u8)(moby[0x20] - 0xD) >= 2) {
                if (moby[0x20] != 0x1E && moby[0x20] != 0x18 && moby[0x94] != 0x18) {
                    if (*(s32 *)(pvars + 0x350) != 0) {
                        func_L01_004450F0(moby, 0xE, -1);
                    } else if ((u8)(moby[0x20] - 4) < 0xB) {
                        func_L01_004450F0(moby, 0xD, -1);
                    } else {
                        func_L01_004450F0(moby, 0x1E, -1);
                    }
                }
            }
        }
        if (moby[0x95] == 0 && moby[0x20] == 1) {
            func_L01_004450F0(moby, 2, -1);
        }
    }
    if (pvars[0x3E] == 2 || pvars[0x5E] != 0) {
        func_L06_00352110(moby, pvars);
        return 0;
    }
    func_L01_0044ABD0(*(u8 **)(pvars + 0x260), pvars + 0x250);
    func_L01_00452860(moby, pvars + 0x30, 0);
    if (pvars[0x5F] != 0) {
        if (moby[0x95] != 0) {
            func_L01_00456BD0(moby, 5);
        }
        func_L01_00456C98(moby, *(s32 *)(pvars + 0x378), *(f32 *)(pvars + 0x31C) + *(f32 *)(pvars + 0x31C), 0, 15.0f, 0, 0, 0, 3, 1.0f, 0, 0, 0);
    } else {
        if (moby[0x95] != 0) {
            func_L01_00456BD0(moby, 3);
        }
        if (*(s32 *)(pvars + 0x398) != 0) {
            func_0038CAD0((s32 *)(pvars + 0x398));
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x378), *(f32 *)(pvars + 0x31C) + *(f32 *)(pvars + 0x31C), 0, 15.0f, 0, 0, 0, 4, 1.0f, 0, 0, 0);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x378), *(f32 *)(pvars + 0x31C) + *(f32 *)(pvars + 0x31C), 0, 15.0f, 0, 0, 0, 1, 1.0f, 0, 0, 0);
            if (*(s16 *)(pvars + 0x23C) != 0 && *(s32 *)(pvars + 0x230) != D_001A71A0[0]) {
                if (func_L06_00351BB8(moby, pvars) == 0) {
                    func_L01_00456C98(moby, *(s32 *)(pvars + 0x378), *(f32 *)(pvars + 0x31C) + *(f32 *)(pvars + 0x31C), 0, 15.0f, 0, 0, 0, 4, 1.0f, 0, 0, 0);
                    *(s32 *)(pvars + 0x398) = 0x78;
                }
            }
        }
    }
    func_0038CAD0((s32 *)(pvars + 0x324));
    func_0038CAD0((s32 *)(pvars + 0x388));
    func_L06_00351678(moby, pvars);
    if (*(s32 *)(pvars + 0x30C) != -1) {
        if (func_00382380(D_001A4C60, *(s32 *)(pvars + 0x30C), 0) != 0) {
            *(s32 *)(pvars + 0x30C) = -1;
            *(f32 *)(pvars + 0x308) = 1.0f;
        }
    }
    func_L01_00451DF8(*(u8 **)(pvars + 0x260), pvars + 0x500, 4, 1, 2.5f);
    return 1;
}
/* localdecomp:end func_L06_00351C48 */

/* localdecomp:start func_L06_00352110 */
typedef struct { u8 pad[0x20]; f32 f20; u8 pad24[4]; s32 w28; s32 w2C; } S_00352110;
extern void func_L01_004443E8(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_003C2880(void *);
extern S_00352110 D_L06_001E1700;
extern vu0_v4 D_L06_001D66B0 __attribute__((section(".sdata")));

/* Destroys the Megabot: reports the kill, then unless pvars +0x5E is set plays two sounds,
   spawns an explosion and debris and sets up what is probably a screen shake. Removes the part
   moby and the moby. */
void func_L06_00352110(u8 *moby, u8 *pvars) {
    vu0_v4 pos;

    func_L01_004443E8(moby, 0, 3);
    if (pvars[0x5E] == 0) {
        func_003A52A0(0xC, 0, moby);
        func_003A52A0(0xF, 0, moby);
        pos = *(vu0_v4 *)(*(u8 **)(pvars + 0x260) + 0x10);
        pos.z += 0.5f;
        func_L01_003303B8(&pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.5f, 0.0f, 0.0f, 2.0f,
                          1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        D_L06_001E1700.f20 = 0.1f;
        D_L06_001E1700.w28 = 25;
        D_L06_001E1700.w2C = 0;
        func_L01_00451FE0(*(u8 **)(pvars + 0x260), 0xFF, &D_L06_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF,
                          -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_L01_00451FE0(moby, 0x3F, &D_L06_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF,
                          -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    }
    func_003C2880(*(u8 **)(pvars + 0x260));
    func_003C2880(moby);
}
/* localdecomp:end func_L06_00352110 */

/* localdecomp:start func_L06_00352370 */
extern s32 func_00382498(s32, s32);

/* Starts a new gun volley: picks an even random number of shots (twice rand_int(4, 6)) and
   clears the record of which side fired last. */
void func_L06_00352370(void *moby, u8 *pvars) {
    s32 shots;
    *(s32 *)(pvars + 896) = -1;
    shots = func_00382498(4, 6) * 2;
    *(s32 *)(pvars + 860) = shots;
    *(s32 *)(pvars + 908) = shots;
}
/* localdecomp:end func_L06_00352370 */

/* localdecomp:start func_L06_003523B0 */
extern s32 func_00382498(s32, s32);
/* Sets the gun cooldown to a random 90 to 120 frames. */
void func_L06_003523B0(s32 moby, char *pvars) {
    *(s32 *)(pvars + 904) = func_00382498(90, 120);
}
/* localdecomp:end func_L06_003523B0 */

/* localdecomp:start func_L06_003523E0 */
/* Sets the gun cooldown to 20 frames. */
void func_L06_003523E0(s32 moby, void *pvars) {
    *(s32 *)((u8 *)pvars + 0x388) = 0x14;
}
/* localdecomp:end func_L06_003523E0 */

/* localdecomp:start func_L06_003523F0 */
/* Returns 1 when the gun cooldown (pvars +0x388) has run out and no shots are left in the
   volley. */
s32 func_L06_003523F0(s32 moby, u8 *pvars) {
    s32 ready = 0;
    if (*(s32 *)(pvars + 904) <= 0) {
        ready = *(s32 *)(pvars + 860) < 1;
    }
    return ready;
}
/* localdecomp:end func_L06_003523F0 */

/* localdecomp:start func_L06_00352410 */
extern void func_L06_00350C50(u8 *, u8 *, s32, void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern void func_L06_00358938(u8 *, void *, void *, s32, f32, f32);
extern void func_L01_0046B458(void *, s32, u32, s32, s32, void *, s32, f32, f32, f32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00352410;
/* Fires one energy shot from the gun on side a2: takes the muzzle position and direction from
   the part, launches the projectile with the pvars damage (+0x37C) and adds a sparkle at the
   muzzle. */
void func_L06_00352410(u8 *moby, u8 *pvars, s32 side) {
    V_00352410 muzzle_pos;
    V_00352410 muzzle_dir;
    V_00352410 velocity;
    V_00352410 muzzle_matrix[4];
    func_L06_00350C50(moby, pvars, side, muzzle_matrix, &muzzle_pos, &muzzle_dir);
    func_0038CE20(&velocity, &muzzle_dir, 0.70000005f);
    func_L06_00358938(moby, &muzzle_pos, &velocity, *(s32 *)(pvars + 0x37C),
                      -func_0038D160(func_0038CED8(muzzle_matrix), muzzle_matrix[0].z), (f32)pvars[0x44]);
    func_L01_0046B458(&muzzle_pos, 8, 0x5F007000, 0, 2, &D_L06_001D66B0, 0, 4.0f, 5.0f, 0.0f);
}
/* localdecomp:end func_L06_00352410 */

/* localdecomp:start func_L06_00352500 */
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_L06_00352410(u8 *, u8 *, s32);
/* Fires the guns in time with the part's animation: side 0 at frame 9 and side 1 at frame 1, one
   shot each, counting down the volley. Returns 1 when a shot was fired. */
s32 func_L06_00352500(u8 *moby, u8 *pvars) {
    s32 fired = 0;
    if (func_L01_0044E1B8(*(void **)(pvars + 0x260), 9.0f) && *(s32 *)(pvars + 0x380) != 0) {
        if (*(s32 *)(pvars + 0x35C) > 0) {
            func_L06_00352410(moby, pvars, 0);
            *(s32 *)(pvars + 0x380) = 0;
            fired = 1;
        }
        *(s32 *)(pvars + 0x35C) -= 1;
    } else if (func_L01_0044E1B8(*(void **)(pvars + 0x260), 1.0f) && *(s32 *)(pvars + 0x380) != 1) {
        if (*(s32 *)(pvars + 0x35C) > 0) {
            func_L06_00352410(moby, pvars, 1);
            *(s32 *)(pvars + 0x380) = 1;
            fired = 1;
        }
        *(s32 *)(pvars + 0x35C) -= 1;
    }
    return fired;
}
/* localdecomp:end func_L06_00352500 */

/* localdecomp:start func_L06_003525E0 */
extern s32 func_00382498(s32, s32);
/* Starts a new mortar volley: an even random number of shells (more when moby byte +0x94 is
   0x18) and a 20-frame delay before the first. */
void func_L06_003525E0(u8 *moby, u8 *pvars) {
    *(s32 *)(pvars + 0x380) = -1;
    if (moby[0x94] == 0x18) {
        *(s32 *)(pvars + 0x35C) = func_00382498(8, 10) * 2;
    } else {
        *(s32 *)(pvars + 0x35C) = func_00382498(4, 4) * 2;
    }
    *(s32 *)(pvars + 0x330) = 0x14;
    *(s32 *)(pvars + 0x38C) = *(s32 *)(pvars + 0x35C);
}
/* localdecomp:end func_L06_003525E0 */

/* localdecomp:start func_L06_00352648 */
#include "vu0.h"
extern void func_003C2F58(u8 *a, s32 b, f32 *out);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern u8 *func_L06_00359650(u8 *a0, u8 *a1, f32 *a2, s32 a3, f32 f);
extern void func_L01_0046E078(s32, void *, void *, void *, s32);
extern void func_L06_00354828(u8 *, u8 *, void *, s32);
__asm__(".extern D_L06_001DD2E0, 4");
extern s32 D_L06_001DD2E0[2];
__asm__(".extern D_L06_001DD2F0, 4");
extern s32 D_L06_001DD2F0[2];
__asm__(".extern D_L06_001DD2F8_00352648, 4");
extern u8 D_L06_001DD2F8_00352648;

/* Launches a mortar shell from one side of the part, aimed forward and up, with muzzle jets and
   dust below. When (shots left - 1) is a multiple of 4 the shell is spawned with its aim flag
   set. */
void func_L06_00352648(u8 *moby, u8 *pvars, s32 side) {
    vu0_v4 pos;
    vu0_v4 velocity;
    vu0_v4 muzzle_pos;
    vu0_v4 jet_velocity;
    vu0_v4 offset;
    s32 i;

    func_003C2F58(*(u8 **)(pvars + 0x260), D_L06_001DD2E0[side], (f32 *)&pos);
    if (side == 0) {
        func_0038CE20(&offset, *(u8 **)(pvars + 0x260) + 0xD0, -0.35f);
        vec_add_ab(&pos, &offset, &pos);
    } else {
        func_0038CE20(&offset, *(u8 **)(pvars + 0x260) + 0xD0, 0.35f);
        vec_add_ab(&pos, &offset, &pos);
    }
    pos.z += 0.3f;
    func_0038CE20(&velocity, *(u8 **)(pvars + 0x260) + 0xC0, 0.2f);
    velocity.z = 1.0f;
    func_0038CF68(&velocity, &velocity, 0.6f);
    func_L06_00359650(moby, (u8 *)&pos, (f32 *)&velocity, ((*(s32 *)(pvars + 0x35C) - 1) & 3) == 0, pvars[0x45]);
    func_003C2F58(*(u8 **)(pvars + 0x260), D_L06_001DD2F0[side], (f32 *)&muzzle_pos);
    qzero(&jet_velocity);
    jet_velocity.z += -0.36f;
    for (i = 3; i >= 0; i--) {
        func_L01_0046E078(0, &muzzle_pos, &jet_velocity, &D_L06_001DD2F8_00352648, 1);
        func_0038CE20(&jet_velocity, &jet_velocity, 0.75f);
    }
    func_L06_00354828(moby, pvars, &muzzle_pos, 15);
}
/* localdecomp:end func_L06_00352648 */

/* localdecomp:start func_L06_00352810 */
typedef struct {
    u8 pad0[148];
    u8 unk94;
} P351B10;

typedef struct {
    u8 pad0[816];
    s32 unk330;
    u8 pad334[860 - 820];
    s32 unk35C;
    u8 pad360[896 - 864];
    s32 unk380;
} O351B10;

extern s32 func_0038CAD0(s32 *);
extern void func_L06_00352648_00352810(P351B10 *, O351B10 *, s32);

/* Runs the mortar volley: when the delay expires, fires a shell from alternate sides, then waits
   12 or 20 frames (12 when moby +0x94 is 0x18). Returns 1 on the frames a shell is fired. */
s32 func_L06_00352810(P351B10 *moby, O351B10 *pvars) {
    if (pvars->unk35C != 0) {
        if (func_0038CAD0(&pvars->unk330) == 0) {
            return 0;
        }
        if (pvars->unk380 == 0) {
            func_L06_00352648_00352810(moby, pvars, 1);
            pvars->unk380 = 1;
        } else {
            func_L06_00352648_00352810(moby, pvars, 0);
            pvars->unk380 = 0;
        }
        if (moby->unk94 == 24) {
            pvars->unk330 = 12;
        } else {
            pvars->unk330 = 20;
        }
        pvars->unk35C--;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00352810 */

/* localdecomp:start func_L06_003528B8 */
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L01_003FB640(void *, f32, s32, u8 *);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D4D00(void *, f32, s32, void *, void *);
extern void func_L01_00446978(void *, void *);
extern G_00352CA0 D_L06_001E8440;
extern u8 *D_L06_001EC4C0[];
__asm__(".extern D_L06_001DD2E8, 4");
extern s32 D_L06_001DD2E8[2];

/* The walk stomp: during the walking sequences (5, 0x14, 0x15), pushes the hero away from each
   of two joints and, if the hero is touched, damages what is within 0.8 units (heavier damage
   for one object class). */
void func_L06_003528B8(u8 *moby, u8 *pvars) {
    V_00352CA0 pos;
    V_00352CA0 forward;
    D_00352CA0 damage;
    G_00352CA0 *hero_contact;
    u8 **hit;
    u8 *class_data;
    s32 foot;
    s32 hit_count;
    s32 hits_left;

    if (moby[0x43] != 5 && moby[0x43] != 0x14 && moby[0x43] != 0x15) {
        return;
    }
    for (foot = 0; foot < 2; foot++) {
        func_003C2F58(moby, D_L06_001DD2E8[foot], (f32 *)&pos);
        func_0038CE20(&forward, moby + 0xC0, 0.4f);
        vec_add_ab(&pos, &forward, &pos);
        if (func_L01_003FB640(&pos, 0.8f, 1, moby)) {
            hero_contact = &D_L06_001E8440;
            if (hero_contact->target != 0 && hero_contact->target != moby) {
                func_L01_00446760(&damage, moby, 0x10001, 5.0f, pvars + 0x110);
                damage.h1A = *(u16 *)(moby + 0xAA);
                damage.b18 = 0;
                hit_count = func_003D4D00(&pos, 0.8f, 0, moby, 0);
                if (hit_count > 0) {
                    hit = D_L06_001EC4C0;
                    hits_left = hit_count;
                    do {
                        class_data = *(u8 **)(*hit + 0x24);
                        if (class_data != 0 && class_data[0x46] == 0x16) {
                            damage.f1C = 9999.9f;
                        } else {
                            damage.f1C = 5.0f;
                        }
                        func_L01_00446978(*hit, &damage);
                        hit++;
                    } while (--hits_left != 0);
                }
            }
        }
    }
}
/* localdecomp:end func_L06_003528B8 */

/* localdecomp:start func_L06_00352AA0 */
#include "vu0.h"
extern f32 func_003C3D30_00352AA0(void *, s32, s32, f32);
extern s32 func_L01_003FB640(void *, f32, s32, u8 *);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D4D00(void *, f32, s32, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446978(void *, void *);
extern G_00352CA0 D_L06_001E8440;
extern u8 *D_L06_001EC4C0[];

/* While the thruster flag (pvars +0x360) is set and the ground is less than 5 units below,
   pushes and damages whatever is near the ground point under the moby, knocking the hero away
   from it. */
void func_L06_00352AA0(u8 *moby, u8 *pvars) {
    V_00352CA0 pos;
    D_00352CA0 damage;
    G_00352CA0 *hero_contact;
    u8 *class_data;
    f32 ground_z;
    f32 height;
    s32 hit_count;
    s32 i;

    if (*(s32 *)(pvars + 0x360) == 0) {
        return;
    }
    ground_z = func_003C3D30_00352AA0(moby + 0x10, 0, 0, 0.5f);
    height = *(f32 *)(moby + 0x18) - ground_z;
    if (0.0f < height && height < 5.0f) {
        *(u128_t *)&pos = *(u128_t *)(moby + 0x10);
        pos.z = ground_z + 0.5f;
        if (func_L01_003FB640(&pos, 2.0f, 1, moby)) {
            hero_contact = &D_L06_001E8440;
            if (hero_contact->target != 0 && hero_contact->target != moby) {
                func_L01_00446760(&damage, moby, 0x10001, 5.0f, pvars + 0x110);
                damage.b18 = 5;
                damage.h1A = *(u16 *)(moby + 0xAA);
                vec_sub_ba(&damage.dir, hero_contact->target + 0x10, moby + 0x10);
                damage.dir.z = 0.0f;
                func_0038CF68(&damage.dir, &damage.dir, 3.0000002f);
                damage.dir.w = 5627.925f;
                damage.flags |= 1;
                hit_count = func_003D4D00(&pos, 2.0f, 0, moby, 0);
                for (i = 0; i < hit_count; i++) {
                    class_data = *(u8 **)(D_L06_001EC4C0[i] + 0x24);
                    if (class_data != 0 && class_data[0x46] == 0x16) {
                        damage.f1C = 9999.9f;
                    } else {
                        damage.f1C = 5.0f;
                    }
                    func_L01_00446978(D_L06_001EC4C0[i], &damage);
                }
            }
        }
    }
}
/* localdecomp:end func_L06_00352AA0 */

/* localdecomp:start func_L06_00352CA0 */
extern void func_0038CDF8(void *, void *, void *, f32);
extern s32 func_L01_003FB640(void *, f32, s32, u8 *);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern s32 func_003D4D00(void *, f32, s32, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern G_00352CA0 D_L06_001E8440;
/* Pushes and damages around the ground point midway between the two thruster joints, knocking
   the hero away from the moby. */
void func_L06_00352CA0(u8 *moby, u8 *pvars) {
    V_00352CA0 left_joint;
    V_00352CA0 right_joint;
    V_00352CA0 mid;
    V_00352CA0 ground_point;
    D_00352CA0 damage;
    G_00352CA0 *hero_contact;
    func_L06_00351628((s32)moby, pvars, &left_joint, &right_joint);
    func_0038CDF8(&mid, &left_joint, &right_joint, 0.5f);
    ground_point = mid;
    ground_point.z = *(f32 *)(moby + 0x18) + 0.3f;
    if (func_L01_003FB640(&ground_point, 3.0f, 1, moby)) {
        hero_contact = &D_L06_001E8440;
        if (hero_contact->target != 0 && hero_contact->target != moby) {
            func_L01_00446760(&damage, moby, 0x10001, 1.0f, pvars + 0x110);
            damage.b18 = 2;
            damage.h1A = *(u16 *)(moby + 0xAA);
            vec_sub_ba(&damage.dir, hero_contact->target + 0x10, moby + 0x10);
            damage.dir.z = 0.0f;
            func_0038CF68(&damage.dir, &damage.dir, 4.0000005f);
            damage.dir.w = 5627.925f;
            damage.flags |= 1;
            func_003D4D00(&ground_point, 3.0f, 0, moby, &damage);
        }
    }
}
/* localdecomp:end func_L06_00352CA0 */

/* localdecomp:start func_L06_00352E08 */
/* Resets the volley state: no last firing side and shot counts of -1. */
void func_L06_00352E08(s32 moby, u8 *pvars) {
    *(s32 *)(pvars + 0x380) = -1;
    *(s32 *)(pvars + 0x35C) = -1;
    *(s32 *)(pvars + 0x38C) = -1;
}
/* localdecomp:end func_L06_00352E08 */

/* localdecomp:start func_L06_00352E20 */
#include "vu0.h"
/* Looks up the last path marker at or before segment k. If it starts a raised stretch (value
   above 0), writes to out the point where that stretch is entered in travel direction dir (1
   forward, 0 backward) and returns 1; otherwise returns 0. */
s32 func_L06_00352E20(O_00353160 *pvars, s32 dir, s32 segment, void *out) {
    s32 marker_count = pvars->marker_count;
    s32 i;
    s32 j;

    if (marker_count == 0 || segment < pvars->markers[0].segment) {
    none:
        qzero(out);
        return 0;
    }
    for (; segment >= 0; segment--) {
        for (i = marker_count - 1; i >= 0; i--) {
            if (pvars->markers[i].segment == segment) {
                break;
            }
        }
        if (i >= 0) {
            if (!(0.0f < pvars->markers[i].val)) {
                goto none;
            }
            j = i;
            if (dir <= 0) {
                for (segment++; segment < (*(s32 **)((u8 *)pvars + 0x358))[0]; segment++) {
                    for (i = j + 1; i < pvars->marker_count; i++) {
                        if (pvars->markers[i].segment == segment) {
                            break;
                        }
                    }
                    if (i != pvars->marker_count) {
                        j = i;
                        break;
                    }
                }
                if (segment == (*(s32 **)((u8 *)pvars + 0x358))[0]) {
                    *(u128_t *)out = *(u128_t *)((*(s32 **)((u8 *)pvars + 0x358)) + segment * 4);
                    return 1;
                }
            }
            *(u128_t *)out = *(u128_t *)((*(s32 **)((u8 *)pvars + 0x358)) + 4 + pvars->markers[j].segment * 4);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L06_00352E20 */

/* localdecomp:start func_L06_00352FB0 */
/* Counterpart of the takeoff lookup for ground stretches. If the last marker at or before
   segment k is not raised (or there is none), writes a path point to out, stores the marker's
   index in idx and returns 1; on a raised stretch returns 0. */
s32 func_L06_00352FB0(O_00353160 *pvars, s32 dir, s32 segment, void *out, s32 *marker_index) {
    s32 marker_count = pvars->marker_count;
    s32 i;
    s32 j;

    if (marker_count == 0 || segment < pvars->markers[0].segment) {
        *(u128_t *)out = *(u128_t *)((*(s32 **)((u8 *)pvars + 0x358)) + 4);
        return 1;
    }
    for (; segment >= 0; segment--) {
        for (i = marker_count - 1; i >= 0; i--) {
            if (pvars->markers[i].segment == segment) {
                break;
            }
        }
        if (i >= 0) {
            if (0.0f < pvars->markers[i].val) {
                qzero(out);
                if (marker_index != 0) {
                    *marker_index = -1;
                }
                return 0;
            }
            j = i;
            if (marker_index != 0) {
                *marker_index = j;
            }
            if (dir <= 0) {
                for (segment++; segment < (*(s32 **)((u8 *)pvars + 0x358))[0]; segment++) {
                    for (i = j + 1; i < pvars->marker_count; i++) {
                        if (pvars->markers[i].segment == segment) {
                            break;
                        }
                    }
                    if (i != pvars->marker_count) {
                        j = i;
                        break;
                    }
                }
                if (segment == (*(s32 **)((u8 *)pvars + 0x358))[0]) {
                    *(u128_t *)out = *(u128_t *)((*(s32 **)((u8 *)pvars + 0x358)) + segment * 4);
                    return 1;
                }
            }
            *(u128_t *)out = *(u128_t *)((*(s32 **)((u8 *)pvars + 0x358)) + 4 + pvars->markers[j].segment * 4);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L06_00352FB0 */

/* localdecomp:start func_L06_00353160 */
/* Returns the value of the last path marker at or before segment a1 (positive values are the
   height of a raised stretch), or 0 if there is none. */
f32 func_L06_00353160(u8 *pvars, s32 segment) {
    O_00353160 *markers = (O_00353160 *)pvars;
    s32 marker_count = markers->marker_count;
    s32 k;
    s32 i;
    if (marker_count == 0) {
        return 0.0f;
    }
    if (segment < markers->markers[0].segment) {
        return 0.0f;
    }
    for (k = segment; k >= 0; k--) {
        for (i = marker_count - 1; i >= 0; i--) {
            if (markers->markers[i].segment == k) {
                break;
            }
        }
        if (i >= 0) {
            return markers->markers[i].val;
        }
    }
    return 0.0f;
}
/* localdecomp:end func_L06_00353160 */

/* localdecomp:start func_L06_00353208 */
/* Sets the signed distance still to travel along the path (pvars +0x34C). */
void func_L06_00353208(s32 moby, u8 *pvars, f32 distance) {
    *(f32 *)(pvars + 844) = distance;
}
/* localdecomp:end func_L06_00353208 */

/* localdecomp:start func_L06_00353210 */
extern void func_0038CF68(void *, void *, f32);
/* Writes to d a point on segment i of the path, offset from point i along the segment direction.
   The distance is a float argument passed straight through to vec_set_length; the last segment's
   direction is reused past the end. */
void func_L06_00353210(u8 *out, s32 *path, s32 segment) {
    if (segment < path[0] - 1) {
        vec_sub_ab(out, (u8 *)path + segment * 16 + 0x20, (u8 *)path + segment * 16 + 0x10);
    } else {
        vec_sub_ab(out, (u8 *)path + segment * 16 + 0x10, (u8 *)path + segment * 16);
    }
    ((void (*)(void *, void *))func_0038CF68)(out, out);
    vec_add_ab(out, out, (u8 *)path + segment * 16 + 0x10);
}
/* localdecomp:end func_L06_00353210 */

/* localdecomp:start func_L06_003532B8 */
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CDF8(void *, void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
typedef struct { s32 count; u8 pad[0xC]; vu0_v4 points[1]; } P_003532B8;
/* Writes to out path point i moved sideways by d: the offset is perpendicular to the path's
   flattened direction there (averaged over both neighbors inside the path) and to the axis k. */
void func_L06_003532B8(void *vars_ptr, void *path_ptr, s32 point, s32 axis, f32 offset, void *out) {
    u8 *pvars = vars_ptr;
    P_003532B8 *path = path_ptr;
    vu0_v4 dir_in;
    vu0_v4 dir_out;
    vu0_v4 tangent;
    vu0_v4 side;
    if (point == 0 && *(s32 *)(pvars + 0x340) == 0) {
        vec_sub_ab(&tangent, &path->points[1], &path->points[0]);
        tangent.z = 0.0f;
    } else if (point == path->count - 1 && *(s32 *)(pvars + 0x340) == 0) {
        vec_sub_ab(&tangent, &path->points[point], &path->points[point - 1]);
        tangent.z = 0.0f;
    } else {
        vec_sub_ab(&dir_in, &path->points[point], &path->points[(point + path->count - 1) % path->count]);
        dir_in.z = 0.0f;
        func_0038CF68(&dir_in, &dir_in, 1.0f);
        vec_sub_ba(&dir_out, &path->points[(point + 1) % path->count], &path->points[point]);
        dir_out.z = 0.0f;
        func_0038CF68(&dir_out, &dir_out, 1.0f);
        func_0038CDF8(&tangent, &dir_in, &dir_out, 0.5f);
    }
    func_0038CE90(&side, (void *)axis, &tangent);
    func_0038CF68(out, &side, offset);
    vec_add_ab(out, out, &path->points[point]);
}
/* localdecomp:end func_L06_003532B8 */

/* localdecomp:start func_L06_00353480 */
extern void func_L06_003532B8(void *, void *, s32, s32, f32, void *);
extern void func_0038CDF8(void *, void *, void *, f32);
typedef struct { u8 pad[0xC]; f32 f; } __attribute__((aligned(16))) E_00353480;
typedef struct { s32 n; u8 pad[0xC]; E_00353480 e[1]; } P_00353480;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00353480;
/* Writes to out the position t units along segment i of the path, shifted sideways by d,
   interpolating between the offset points at both ends of the segment. */
void func_L06_00353480(u8 *pvars, P_00353480 *path, s32 segment, f32 t, f32 offset, s32 axis, void *out) {
    V_00353480 from_point;
    V_00353480 to_point;
    s32 from_index;
    s32 to_index;
    if (segment == path->n - 1) {
        if (*(s32 *)(pvars + 0x340) != 0) {
            from_index = segment;
            to_index = (segment + 1) % path->n;
        } else if (0.0001f < t) {
            from_index = path->n - 2;
            to_index = segment;
            t += path->e[from_index].f;
        } else {
            from_index = segment;
            t = 0.0f;
            to_index = from_index;
        }
    } else {
        from_index = segment;
        to_index = from_index + 1;
    }
    if (0.0001f < t) {
        func_L06_003532B8(pvars, path, from_index, axis, offset, &from_point);
        func_L06_003532B8(pvars, path, to_index, axis, offset, &to_point);
        func_0038CDF8(out, &from_point, &to_point, t / path->e[from_index].f);
    } else {
        func_L06_003532B8(pvars, path, from_index, axis, offset, out);
    }
}
/* localdecomp:end func_L06_00353480 */

/* localdecomp:start func_L06_00353610 */
#include "vu0.h"
extern void func_0038CE90(void *, void *, void *);
/* Writes to out the cross product of segment i's flattened direction and the flattened vector
   from a3 to a4, probably to tell which side of the path a4 is on. */
void func_L06_00353610(u8 *pvars, u32 path, s32 segment, void *from, void *to, void *out) {
    vu0_v4 seg_start;
    vu0_v4 seg_end;
    vu0_v4 seg_dir;
    vu0_v4 to_vec;
    s32 n = *(s32 *)path;
    if (segment < n - 1 || *(s32 *)(pvars + 0x340) != 0) {
        seg_start = *(vu0_v4 *)(path + segment * 16 + 0x10);
        seg_end = *(vu0_v4 *)(path + ((segment + 1) % n) * 16 + 0x10);
    } else {
        seg_start = *(vu0_v4 *)(path + segment * 16); seg_end = *(vu0_v4 *)(path + segment * 16 + 0x10);
    }
    vec_sub_ba(&seg_dir, &seg_end, &seg_start);
    seg_dir.z = 0.0f;
    vec_sub_ab(&to_vec, to, from);
    to_vec.z = 0.0f;
    func_0038CE90(out, &seg_dir, &to_vec);
}
/* localdecomp:end func_L06_00353610 */

/* localdecomp:start func_L06_003536C0 */
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF38(void *, void *);
extern s32 func_L05_0043F7E0(void *, void *, void *, void *, void *, void *, void *, f32);
extern void func_L06_003532B8(void *, void *, s32, s32, f32, void *);
typedef struct { s32 n; u8 pad[0xC]; vu0_v4 e[1]; } P_003536C0;
typedef struct {
    u8 *pvars;
    s32 segment;
    vu0_v4 *start;
    vu0_v4 *center;
    s32 axis;
    f32 radius;
    f32 offset;
} Ctx_003536C0;
typedef struct {
    vu0_v4 pos;
    s32 segment;
    f32 dist;
} Hit_003536C0;

static __inline__ void vcopy_003536C0(void *d, void *s) { *(vu0_v4 *)d = *(vu0_v4 *)s; }

/* Finds where the path, shifted sideways, crosses a circle around the center point, searching
   forward and then backward from the start segment. h1 and h2 receive the two crossings; the
   result has bit 0 set if h1 was found and bit 1 if h2 was. Returns 0 at once when the start is
   already far outside. */
s32 func_L06_003536C0(Ctx_003536C0 *query, Hit_003536C0 *entry, Hit_003536C0 *exit)
{
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 hit_a;
    vu0_v4 hit_b;
    vu0_v4 center;
    f32 t1;
    f32 t2;
    s32 flags;
    P_003536C0 *path;
    s32 segments_left;
    s32 i;

    flags = 0;
    path = *(P_003536C0 **)(query->pvars + 0x358);
    if (func_0038CF38(query->center, query->start) > query->offset + query->radius) {
        entry->pos = *query->start;
        entry->segment = query->segment;
        vec_sub_ab(&hit_a, query->start, &path->e[query->segment]);
        entry->dist = func_0038CEA8(&hit_a);
        exit->pos = *query->start;
        exit->segment = query->segment;
        exit->dist = entry->dist;
        return 0;
    }
    if (*(s32 *)(query->pvars + 0x340) != 0) {
        segments_left = path->n;
    } else {
        segments_left = path->n - query->segment - 1;
    }
    for (i = query->segment; segments_left != 0; segments_left--) {
        if (0.0f < query->offset) {
            func_L06_003532B8(query->pvars, path, i, query->axis, query->offset, &a);
            func_L06_003532B8(query->pvars, path, i + 1, query->axis, query->offset, &b);
        } else {
            vcopy_003536C0(&a, &path->e[i]);
            vcopy_003536C0(&b, &path->e[i + 1]);
        }
        center = *query->center;
        if (func_L05_0043F7E0(&hit_a, &hit_b, &t1, &t2, &a, &b, &center, query->radius) != 0) {
            if (0.0001f < t1 && t1 < 0.999f) {
                entry->pos = hit_a;
                entry->segment = i;
                flags |= 1;
                entry->dist = path->e[i].w * t1;
            }
            if (0.0001f < t2 && t2 < 0.999f) {
                exit->pos = hit_b;
                exit->segment = i;
                flags |= 2;
                exit->dist = path->e[i].w * t2;
                break;
            }
        }
        i = (i + 1) % path->n;
    }
    if ((flags ^ 1) & 1) {
        if (*(s32 *)(query->pvars + 0x340) != 0) {
            segments_left = path->n;
        } else {
            segments_left = query->segment;
        }
        for (i = query->segment - 1; segments_left != 0; segments_left--) {
            if (0.0f < query->offset) {
                func_L06_003532B8(query->pvars, path, i, query->axis, query->offset, &a);
                func_L06_003532B8(query->pvars, path, i + 1, query->axis, query->offset, &b);
            } else {
                vcopy_003536C0(&a, &path->e[i]);
                vcopy_003536C0(&b, &path->e[i + 1]);
            }
            center = *query->center;
            if (func_L05_0043F7E0(&hit_a, &hit_b, &t1, &t2, &a, &b, &center, query->radius) != 0 && 0.0001f < t1 && t1 < 0.999f) {
                entry->pos = hit_a;
                entry->segment = i;
                flags |= 1;
                entry->dist = path->e[i].w * t1;
                break;
            }
            i = (i + path->n - 1) % path->n;
        }
    }
    return flags;
}
/* localdecomp:end func_L06_003536C0 */

/* localdecomp:start func_L06_00353AC8 */
extern f32 func_0038CEA8(void *);
/* Keeps point a0 between lo and hi units from a1 (with a 0.01 margin), moving it along the line
   between them. Returns 1 if it was moved. */
s32 func_L06_00353AC8(void *point, void *center, f32 min_dist, f32 max_dist) {
    vu0_v4 offset;
    f32 dist;
    vec_sub_ab(&offset, point, center);
    dist = func_0038CEA8(&offset);
    if (dist < min_dist + 0.01f) {
        func_0038CF68(&offset, &offset, min_dist + 0.01f);
    } else if (max_dist - 0.01f < dist) {
        func_0038CF68(&offset, &offset, max_dist - 0.01f);
    } else {
        return 0;
    }
    vec_add_ab(point, center, &offset);
    return 1;
}
/* localdecomp:end func_L06_00353AC8 */

/* localdecomp:start func_L06_00353B90 */
extern void func_L06_00353210(u8 *, s32 *, s32);
extern f32 func_0038CF38(void *, void *);
extern void func_L06_00353480_00353B90(void *, void *, s32, f32, f32, s32, void *);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00353B90;
/* Keeps a destination within the path's maximum side offset (pvars +0x304) and inside the path's
   ends. When it has to change it, rewrites the position a1 and returns 1. */
s32 func_L06_00353B90(u8 **query, void *pos, s32 *segment, f32 *segment_dist) {
    V_00353B90 path_pos;
    s32 *path = *(s32 **)(*(u8 **)(*query + 4) + 0x358);
    f32 side_dist;
    f32 max_side;
    s32 changed;
    ((void (*)(void *, void *, s32, f32))func_L06_00353210)(&path_pos, path, *segment, *segment_dist);
    side_dist = func_0038CF38(pos, &path_pos);
    max_side = *(f32 *)(*(u8 **)(*query + 4) + 0x304);
    changed = 0;
    if (max_side < side_dist) {
        side_dist = max_side;
        changed = 1;
    }
    if (*segment == path[0] - 1 && 0.0f < *segment_dist) {
        *segment_dist = 0.0f;
        changed = 1;
    } else if (*segment == 0 && *segment_dist < 0.0f) {
        *segment_dist = 0.0f;
        changed = 1;
    }
    if (changed) {
        func_L06_00353480_00353B90(*(void **)(*query + 4), path, *segment, *segment_dist, side_dist, *(s32 *)(query + 5), pos);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00353B90 */

/* localdecomp:start func_L06_00353CB8 */
/* localdecomp:start func_L06_00353CB8 */
extern s32 func_L06_00352E20_00353CB8(void *, s32, s32, void *);
extern s32 func_L06_00353AC8_00353CB8(void *a0, void *a1, f32 lo, f32 hi);
extern s32 func_L06_00353B90_00353CB8(u8 **a0, void *a1, s32 *a2, f32 *a3);
extern void func_L06_00353480_00353CB8(void *, void *, s32, f32, f32, s32, void *);
extern void func_L06_0045B1F8_00353CB8(void *, void *, void *, void *);
extern s32 func_L01_00476498_00353CB8(void *, void *, void *, void *, s32, f32);
extern f32 func_L06_0045B290_00353CB8(void *, s32, s32, f32, f32);
extern f32 func_003824E0(f32, f32);
typedef struct { u8 pad[0x10]; s32 k; f32 t; } K_00353CB8;
typedef struct { u8 pad[0x340]; s32 n340; u8 pad344[0x358 - 0x344]; void *path; u8 pad35C[0x390 - 0x35C]; s32 f390; } Y_00353CB8;
typedef struct { u8 pad[4]; Y_00353CB8 *y; void *pos; u8 pad0C[0x14 - 0xC]; f32 lo; f32 hi; f32 lim; } O_00353CB8;
typedef struct { void *pos; s32 *k; f32 *t; } Q_00353CB8;
typedef struct {
    O_00353CB8 *obj;
    Q_00353CB8 *q;
    s32 pad8;
    f32 fC;
    f32 f10;
    s32 k14;
    K_00353CB8 *a;
    K_00353CB8 *b;
} S_00353CB8;
/* Picks a random destination on the stretch of path between the two bounds, after pulling the
   bounds off raised stretches, with a random side offset, and keeps it in range of the reference
   point. Writes the position, segment and distance; returns 0 if the stretch is empty or the
   result lands on a raised stretch. */
s32 func_L06_00353CB8(S_00353CB8 *query) {
    vu0_v4 out;
    vu0_v4 takeoff_pos;
    s32 clip_segment;
    f32 clip_dist;
    s32 pick_segment;
    f32 pick_dist;
    void *path;
    s32 k;
    s32 i;
    f32 d;
    f32 max_side;

    k = query->a->k;
    path = query->obj->y->path;
    if (0.0f < query->a->t) {
        k++;
    }
    if (func_L06_00352E20_00353CB8(query->obj->y, -1, k, &takeoff_pos)) {
        func_L06_0045B1F8_00353CB8(path, &takeoff_pos, &query->a->k, &query->a->t);
        func_L01_00476498_00353CB8(path, query->a, &query->a->k, &query->a->t, query->obj->y->n340, 0.1f);
    } else if (0.0f < query->a->t) {
        k = query->a->k;
        if (func_L06_00352E20_00353CB8(query->obj->y, -1, k, &takeoff_pos)) {
            func_L06_0045B1F8_00353CB8(path, &takeoff_pos, &clip_segment, &clip_dist);
            if (clip_segment != k || !(clip_dist < query->a->t)) {
                query->a->k = clip_segment;
                query->a->t = clip_dist;
                func_L01_00476498_00353CB8(path, query->a, &query->a->k, &query->a->t, query->obj->y->n340, 0.1f);
            }
        }
    }
    k = query->b->k;
    if (func_L06_00352E20_00353CB8(query->obj->y, 1, k, &takeoff_pos)) {
        func_L06_0045B1F8_00353CB8(path, &takeoff_pos, &query->b->k, &query->b->t);
        func_L01_00476498_00353CB8(path, query->b, &query->b->k, &query->b->t, query->obj->y->n340, -0.1f);
    } else if (0.0f < query->b->t) {
        k = query->b->k + 1;
        if (func_L06_00352E20_00353CB8(query->obj->y, 1, k, &takeoff_pos)) {
            func_L06_0045B1F8_00353CB8(path, &takeoff_pos, &clip_segment, &clip_dist);
            if (clip_segment != k || !(query->b->t < clip_dist)) {
                query->b->k = clip_segment;
                query->b->t = clip_dist;
                func_L01_00476498_00353CB8(path, query->b, &query->b->k, &query->b->t, query->obj->y->n340, -0.1f);
            }
        }
    }
    if (func_L06_0045B290_00353CB8(path, query->a->k, query->b->k, query->a->t, query->b->t) < 0.0f) {
        return 0;
    }
    d = func_003824E0(0.0f, func_L06_0045B290_00353CB8(path, query->a->k, query->b->k, query->a->t, query->b->t));
    pick_segment = query->a->k;
    pick_dist = query->a->t;
    func_L01_00476498_00353CB8(path, &out, &pick_segment, &pick_dist, query->obj->y->n340, d);
    d = func_003824E0(query->fC, query->f10);
    max_side = query->obj->lim;
    if (max_side < d) {
        d = max_side;
    } else if (d < -max_side) {
        d = -max_side;
    }
    func_L06_00353480_00353CB8(query->obj->y, path, pick_segment, pick_dist, d, query->k14, query->q->pos);
    *query->q->k = pick_segment;
    *query->q->t = pick_dist;
    if (query->obj->y->f390 == 0) {
        for (i = 3; i > 0; i--) {
            if (!func_L06_00353AC8_00353CB8(query->q->pos, query->obj->pos, query->obj->lo, query->obj->hi)) {
                break;
            }
            func_L06_0045B1F8_00353CB8(path, query->q->pos, query->q->k, query->q->t);
            if (!func_L06_00353B90_00353CB8((u8 **)query, query->q->pos, query->q->k, query->q->t)) {
                break;
            }
        }
    }
    return !func_L06_00352E20_00353CB8(query->obj->y, -1, *query->q->k, &takeoff_pos);
}
/* localdecomp:end func_L06_00353CB8 */
/* localdecomp:end func_L06_00353CB8 */

/* localdecomp:start func_L06_00354118 */
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CF00(void *, void *);
typedef struct { u8 pad[0x358]; u8 *pts; } M_00354118;
typedef struct { u8 pad[4]; M_00354118 *m; vu0_v4 *to; s32 idx; vu0_v4 *from; u8 pad2[8]; f32 len; } A_00354118;
typedef struct { vu0_v4 *pos; s32 *idx; f32 *out; } B_00354118;
/* Fallback destination: the point a fixed distance from `from` towards `to`, with its segment
   and the distance to the next path point. */
void func_L06_00354118(void *query_ptr, s32 out_ptr) {
    A_00354118 *query = query_ptr;
    B_00354118 *result = (B_00354118 *)out_ptr;
    vu0_v4 dir;
    vu0_v4 *points = (vu0_v4 *)query->m->pts;
    vec_sub_ab(&dir, query->to, query->from);
    func_0038CF68(result->pos, &dir, query->len);
    vec_add_ab(result->pos, result->pos, query->from);
    *result->idx = query->idx;
    *result->out = func_0038CF00(&points[query->idx + 1], result->pos);
}
/* localdecomp:end func_L06_00354118 */

/* localdecomp:start func_L06_003541C8 */
typedef struct {
    u8 pad0[832];
    s32 unk340;
    u8 pad344[856 - 836];
    s32 *unk358;
} O3534C8;

typedef struct {
    s32 unk0;
    O3534C8 *unk4;
    s32 unk8;
    s32 unkC;
} S3534C8;

typedef struct {
    u8 pad0[16];
    s32 unk10;
    f32 unk14;
} T3534C8;

extern void func_L06_00354118(void *, s32);

/* Completes the pair of path bounds after a circle search. With nothing found it writes the
   fallback destination and returns 0; otherwise a missing bound is filled from the start point
   on a looped path, or from the path's end, and it returns 1. */
s32 func_L06_003541C8(s32 flags, f32 start_dist, S3534C8 *query, s32 result, T3534C8 *lower, T3534C8 *upper) {
    if (flags == 0) {
        func_L06_00354118(query, result);
        return 0;
    }
    if (query->unk4->unk340 != 0) {
        if ((flags ^ 1) & 1) {
            lower->unk10 = query->unkC;
            lower->unk14 = start_dist;
        }
        if (!(flags & 2)) {
            upper->unk10 = query->unkC;
            upper->unk14 = start_dist;
        }
    } else {
        if ((flags ^ 1) & 1) {
            lower->unk10 = 0;
            lower->unk14 = 0.0f;
        }
        if (!(flags & 2)) {
            upper->unk10 = query->unk4->unk358[0] - 1;
            upper->unk14 = 0.0f;
        }
    }
    return 1;
}
/* localdecomp:end func_L06_003541C8 */

/* localdecomp:start func_L06_00354270 */
extern void func_L06_00354118_00354270(void *, s32);
typedef struct {
    u8 pad[0x344];
    s32 k344;
    f32 t348;
    u8 pad34C[0x358 - 0x34C];
    P_003532B8 *pts;
    u8 pad35C[0x390 - 0x35C];
    s32 f390;
} M_00354270;
typedef struct {
    u8 pad[4];
    M_00354270 *m;
    vu0_v4 *to;
    s32 idx;
    vu0_v4 *from;
    f32 lo;
    f32 hi;
    f32 lim;
} A_00354270;
typedef struct {
    vu0_v4 pos;
    s32 k;
    f32 t;
} K_00354270;
typedef struct {
    M_00354270 *m;
    s32 idx;
    vu0_v4 *from;
    vu0_v4 *to;
    vu0_v4 *mid;
    f32 hi;
    f32 lim;
} P_00354270;
typedef struct {
    A_00354270 *a;
    s32 b;
    f32 dist;
    f32 fC;
    f32 f10;
    vu0_v4 *mid;
    K_00354270 *k0;
    K_00354270 *k1;
} S_00354270;
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF00(void *, void *);
extern f32 func_L06_0045B290_00354270(void *, s32, s32, f32, f32);
extern void func_L06_00353610_00354270(void *, void *, s32, void *, void *, void *);
extern s32 func_L06_003536C0_00354270(void *, void *, void *);
extern s32 func_L06_00352E20_00354270(void *, s32, s32, void *);
extern f32 func_L01_0040E570_00354270(void *, void *);
extern void func_0038CC88(void *, void *, s32);
extern void func_0038CD28(void *, void *, s32);
extern s32 func_L06_003541C8_00354270(s32, f32, S3534C8 *, s32, T3534C8 *, T3534C8 *);
extern s32 func_L06_00353CB8_00354270(S_00353CB8 *);

/* Chooses a destination on the path at the wanted range from the target. Returns 1 with a
   destination, 0 if none was found, and -1 when the target is too far from the path, after
   writing a point towards it instead. */
s32 func_L06_00354270(A_00354270 *query, s32 result) {
    vu0_v4 start_offset;
    vu0_v4 mid;
    vu0_v4 v;
    K_00354270 lower;
    K_00354270 upper;
    K_00354270 save;
    P_00354270 circle;
    S_00354270 pick;
    K_00354270 tmp;
    P_003532B8 *path;
    f32 start_dist;
    f32 target_dist;
    f32 travel;
    s32 flags;
    s32 k;

    path = query->m->pts;
    vec_sub_ab(&start_offset, query->from, &path->points[query->idx]);
    start_dist = func_0038CEA8(&start_offset);
    target_dist = func_0038CF00(query->to, query->from);
    travel = func_L06_0045B290_00354270(path, query->idx, query->m->k344, start_dist, query->m->t348);
    if (query->hi + query->lim < target_dist) {
        func_L06_00354118_00354270(query, result);
        return -1;
    }
    func_L06_00353610_00354270(query->m, path, query->idx, query->from, query->to, &mid);
    circle.m = query->m;
    circle.idx = query->idx;
    circle.from = query->from;
    circle.to = query->to;
    circle.mid = &mid;
    circle.hi = query->hi;
    circle.lim = query->lim;
    pick.a = query;
    pick.b = result;
    pick.dist = target_dist;
    pick.mid = &mid;
    pick.k0 = &lower;
    pick.k1 = &upper;
    if (query->m->f390 != 0) {
        lower.k = 0;
        lower.t = 0.0f;
        upper.k = path->count - 1;
        upper.t = 0.0f;
        return func_L06_00353CB8_00354270((S_00353CB8 *)&pick) != 0;
    } else {
        if (query->lim < target_dist && target_dist - query->lim < query->lo * 0.5f && 0.0f < target_dist - query->lo) {
            flags = func_L06_003536C0_00354270(&circle, &lower, &upper);
            if (!func_L06_003541C8_00354270(flags, start_dist, (S3534C8 *)query, result, (T3534C8 *)&lower, (T3534C8 *)&upper)) {
                return 0;
            }
            if (travel < 0.0f) {
                k = lower.k;
                k -= 0 < k;
            } else {
                k = upper.k;
                k += k < path->count - 1;
            }
            if (func_L06_00352E20_00354270(query->m, 0.0f < travel, k, &v) && func_L01_0040E570_00354270(&v, query->to) < query->lo) {
                travel = -travel;
            }
            if (travel < 0.0f) {
                func_0038CC88(&save, &upper, 0x20);
                upper.k = query->idx;
                upper.t = start_dist;
            } else {
                func_0038CC88(&save, &lower, 0x20);
                lower.k = query->idx;
                lower.t = start_dist;
            }
            pick.fC = target_dist - query->hi;
            pick.f10 = query->lim;
            if (func_L06_00353CB8_00354270((S_00353CB8 *)&pick)) {
                return 1;
            }
            if (travel < 0.0f) {
                func_0038CC88(&upper, &save, 0x20);
                lower.k = query->idx;
                lower.t = start_dist;
            } else {
                func_0038CC88(&lower, &save, 0x20);
                upper.k = query->idx;
                upper.t = start_dist;
            }
            if (func_L06_00353CB8_00354270((S_00353CB8 *)&pick)) {
                return 1;
            }
        }
        if (target_dist < query->lo) {
            circle.lim = 0.0f;
            flags = func_L06_003536C0_00354270(&circle, &lower, &upper);
            if (!func_L06_003541C8_00354270(flags, start_dist, (S3534C8 *)query, result, (T3534C8 *)&lower, (T3534C8 *)&upper)) {
                return 0;
            }
            if (travel < 0.0f) {
                k = lower.k;
                k -= 0 < k;
            } else {
                k = upper.k;
                k += k < path->count - 1;
            }
            if (func_L06_00352E20_00354270(query->m, 0.0f < travel, k, &v) && func_L01_0040E570_00354270(&v, query->to) < query->lo) {
                travel = -travel;
            }
            if (travel < 0.0f) {
                func_0038CD28(&tmp, &lower, 0x20);
            } else {
                func_0038CD28(&tmp, &upper, 0x20);
            }
            circle.hi = query->lo;
            flags = func_L06_003536C0_00354270(&circle, &lower, &upper);
            func_L06_003541C8_00354270(flags, start_dist, (S3534C8 *)query, result, (T3534C8 *)&lower, (T3534C8 *)&upper);
            if (travel < 0.0f) {
                func_0038CD28(&upper, &lower, 0x20);
                func_0038CD28(&lower, &tmp, 0x20);
            } else {
                func_0038CD28(&lower, &upper, 0x20);
                func_0038CD28(&upper, &tmp, 0x20);
            }
            pick.fC = -query->lim;
            pick.f10 = query->lim;
            if (func_L06_00353CB8_00354270((S_00353CB8 *)&pick)) {
                return 1;
            }
        }
        flags = func_L06_003536C0_00354270(&circle, &lower, &upper);
        if (!func_L06_003541C8_00354270(flags, start_dist, (S3534C8 *)query, result, (T3534C8 *)&lower, (T3534C8 *)&upper)) {
            return 0;
        }
        pick.fC = target_dist - query->hi;
        pick.f10 = query->lim;
        return func_L06_00353CB8_00354270((S_00353CB8 *)&pick) != 0;
    }
}
/* localdecomp:end func_L06_00354270 */

/* localdecomp:start func_L06_00354828 */
/* from level 04's func_L04_003E1B88 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00354828;
typedef struct { u8 pad[0x5C]; u8 *p5C; } S_00354828;

extern S_00354828 D_L06_0021E4D8;
__asm__(".extern D_L06_0021E4D8, 16");
extern f32 func_003C3D30(void *, s32, void *, f32);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_00382468(s32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Puffs dust on the ground below a point less than 20 units up: a3 particles, fainter the higher
   the point is. The moby and pvars arguments are unused. */
void func_L06_00354828(u8 *a0, u8 *a1, void *pos, s32 count) {
    V4_00354828 probe;
    V4_00354828 ground_pos;
    V4_00354828 velocity;
    V4_00354828 *pp;
    V4_00354828 *qq;
    f32 height;
    f32 ratio;
    f32 ground_z;
    f32 z;
    s32 alpha;
    u8 *particle;

    probe = *(V4_00354828 *)pos;
    ground_pos = *(V4_00354828 *)pos;
    ground_z = func_003C3D30(&probe, 0, 0, 0.5f);
    height = probe.z - ground_z;
    ground_pos.z = ground_z;
    if (height > 0.0f && height < 20.0f) {
        ratio = (height - 10.0f) / 10.0f;
        if (ratio > 1.0f) {
            ratio = 1.0f;
        } else if (ratio < 0.0f) {
            ratio = 0.0f;
        }
        alpha = 64 - (s32)(ratio * 64.0f);
        if (alpha < 15) {
            return;
        }
        ratio = (height - 10.0f) / 10.0f;
        if (ratio > 1.0f) {
            ratio = 1.0f;
        } else if (ratio < 0.0f) {
            ratio = 0.0f;
        }
        if (count > 0) {
            z = 0.010000001f;
            pp = &ground_pos;
            qq = &velocity;
            do {
                ratio = func_00382538();
                velocity.x = func_0038D098(ratio) * 0.060000002f;
                ratio = func_00382538();
                velocity.y = func_0038D0B0(ratio) * 0.060000002f;
                velocity.z = z;
                particle = func_L01_0046FB40(pp, qq, 0x32, 0x303234, func_00382468(3), alpha, 0, 0, 157500.0f, 315000.0f, 0.0f);
                if (particle != 0) {
                    particle[2] = *D_L06_0021E4D8.p5C;
                    particle[3] = 0x48;
                }
                count--;
            } while (count != 0);
        }
    }
}
/* localdecomp:end func_L06_00354828 */

/* localdecomp:start func_L06_00354A40 */
extern void func_L06_00351628(s32, u8 *, void *, void *);
extern void func_L01_0046E078(s32, void *, void *, void *, s32);
extern void func_L06_00354828(u8 *, u8 *, void *, s32);
__asm__(".extern D_L06_001DD2F8, 4");
extern u8 D_L06_001DD2F8;

/* Draws one frame of the thruster effect: a jet downwards from each of the two thruster joints,
   with a little dust below. */
void func_L06_00354A40(u8 *moby, u8 *pvars) {
    u128_t vectors[3];
    vectors[2] = *(u128_t *)(pvars + 0x110);
    ((float *)&vectors[2])[2] += -0.36f;
    func_L06_00351628((s32)moby, pvars, &vectors[0], &vectors[1]);
    func_L01_0046E078(0, &vectors[0], &vectors[2], &D_L06_001DD2F8, 1);
    func_L01_0046E078(0, &vectors[1], &vectors[2], &D_L06_001DD2F8, 1);
    func_L06_00354828(moby, pvars, &vectors[0], 1);
    func_L06_00354828(moby, pvars, &vectors[1], 1);
}
/* localdecomp:end func_L06_00354A40 */

/* localdecomp:start func_L06_00354B08 */
extern void func_L06_00352CA0(u8 *, u8 *);
extern s32 D_L06_001DD308;
__asm__(".extern D_L06_001DD308, 4");
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00354B08;
/* Thruster burst: the ground blast, two jets from each thruster joint and a heavy puff of dust. */
void func_L06_00354B08(u8 *moby, u8 *pvars) {
    V_00354B08 left_joint;
    V_00354B08 right_joint;
    V_00354B08 jet_velocity;
    func_L06_00352CA0(moby, pvars);
    func_L06_00351628((s32)moby, pvars, &left_joint, &right_joint);
    jet_velocity = *(V_00354B08 *)(pvars + 0x110);
    jet_velocity.z += -0.36f;
    func_L01_0046E078(0, &left_joint, &jet_velocity, &D_L06_001DD308, 1);
    func_L01_0046E078(0, &right_joint, &jet_velocity, &D_L06_001DD308, 1);
    jet_velocity.z += -0.09f;
    func_L01_0046E078(0, &left_joint, &jet_velocity, &D_L06_001DD308, 1);
    func_L01_0046E078(0, &right_joint, &jet_velocity, &D_L06_001DD308, 1);
    func_L06_00354828(moby, pvars, &left_joint, 20);
    func_L06_00354828(moby, pvars, &right_joint, 20);
}
/* localdecomp:end func_L06_00354B08 */

/* localdecomp:start func_L06_00354C28 */
extern s32 D_L06_001DD308;
__asm__(".extern D_L06_001DD308, 4");
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00354C28;
/* Thruster burst, identical to func_L06_00354B08 but used when the moby leaves animation
   sequence 7. */
void func_L06_00354C28(u8 *moby, u8 *pvars) {
    V_00354C28 left_joint;
    V_00354C28 right_joint;
    V_00354C28 jet_velocity;
    func_L06_00352CA0(moby, pvars);
    func_L06_00351628((s32)moby, pvars, &left_joint, &right_joint);
    jet_velocity = *(V_00354C28 *)(pvars + 0x110);
    jet_velocity.z += -0.36f;
    func_L01_0046E078(0, &left_joint, &jet_velocity, &D_L06_001DD308, 1);
    func_L01_0046E078(0, &right_joint, &jet_velocity, &D_L06_001DD308, 1);
    jet_velocity.z += -0.09f;
    func_L01_0046E078(0, &left_joint, &jet_velocity, &D_L06_001DD308, 1);
    func_L01_0046E078(0, &right_joint, &jet_velocity, &D_L06_001DD308, 1);
    func_L06_00354828(moby, pvars, &left_joint, 20);
    func_L06_00354828(moby, pvars, &right_joint, 20);
}
/* localdecomp:end func_L06_00354C28 */

/* localdecomp:start func_L06_00354D48 */
extern void func_L06_00354A40(u8 *a0, u8 *a1);
extern void func_L06_00354C28(u8 *a0, u8 *a1);
extern void func_L06_00354B08(u8 *a0, u8 *a1);

/* Runs what are probably the thruster effects from the animation: a burst on entering sequence
   7, a steady jet while in it and a second burst on leaving. Pvars +0x360 records that they are
   on. */
void func_L06_00354D48(u8 *moby, u8 *pvars) {
    if (*(s32 *)(pvars + 864) != 0) {
        if (moby[67] == 7) {
            func_L06_00354A40(moby, pvars);
        } else {
            func_L06_00354C28(moby, pvars);
            *(s32 *)(pvars + 864) = 0;
        }
    } else if (moby[67] == 7) {
        func_L06_00354B08(moby, pvars);
        *(s32 *)(pvars + 864) = 1;
    }
}
/* localdecomp:end func_L06_00354D48 */

/* localdecomp:start func_L06_00354DC0 */
extern void func_L06_00351930(u8 *a0, u8 *a1, s32 a2, s32 a3, s32 a4);
extern s32 func_L06_00351390(u8 *a0, s32 a1);
extern void func_L01_004450F0(u8 *a0, s32 a1, s32 a2);
/* Idle check: when the hero is in the trigger area or range, or the moby's state is 2, goes to
   state 1 substate 1 with animation 1 and returns 1. */
s32 func_L06_00354DC0(u8 *moby) {
    s32 pvars = *(s32 *)(moby + 104);
    if (func_L06_00351390(moby, pvars) != 0 || moby[32] == 2) {
        func_L01_004450F0(moby, 1, 1);
        ((void (*)(u8 *moby, s32 a1, s32 a2, s32 a3, s32 t0))func_L06_00351930)(moby, pvars, 1, 0, 10);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L06_00354DC0 */

/* localdecomp:start func_L06_00354E38 */
/* When the animation has finished, either plays the queued sequence 0x11 (pvars +0x33C), or goes
   to state 1 with substate 3 (a distance is queued in pvars +0x338) or 5, returning 1. */
s32 func_L06_00354E38(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x60] & 2) {
        if (*(s32 *)(pvars + 0x33C) != 0) {
            func_L06_00351930(moby, pvars, 0x11, 0, 10);
            *(s32 *)(pvars + 0x33C) = 0;
        } else {
            if (0.0f < *(f32 *)(pvars + 0x338)) {
                func_L01_004450F0(moby, 1, 3);
                func_L06_00351930(moby, pvars, 2, 0, 10);
            } else {
                func_L01_004450F0(moby, 1, 5);
                func_L06_00351930(moby, pvars, 2, 0, 10);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L06_00354E38 */
