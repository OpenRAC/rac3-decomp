#include "common.h"
#include "vu0.h"

typedef int Quad_3543C8 __attribute__((mode(TI)));
typedef struct Obj_3543C8 {
    u8 pad0[0x10];
    Quad_3543C8 pos;
    u8 pad20[4];
    u8 *def;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x32];
    u8 *vars;
    u8 pad6C[0x2A];
    u16 timer;
    s32 collision;
    u8 pad9C[0xC];
    u8 alpha;
    u8 padA9[0x13];
    u8 state;
    u8 padBD[0x33];
    Quad_3543C8 rot;
} Obj_3543C8;
typedef struct Vars_3543C8 {
    u8 pad0[0x30];
    f32 health;
    s16 max_health;
    s16 hurt_frames;
    u8 pad38[0x48];
    s32 w80;
    u8 pad84[0x2FE];
    u8 b382;
    u8 pad383[0x7D];
    Quad_3543C8 spawn_pos;
    Quad_3543C8 spawn_rot;
} Vars_3543C8;

/* declared by functions of L18_00350FB0.c, which this file was cut from */
extern void func_0038CF68(void *, void *, f32);

/* localdecomp:start func_L18_003537D8 */
/* Returns whether the moby's sub-state (+0x95) is 5, the state in which the hero is riding the
   vehicle. */
s32 func_L18_003537D8(u8 *moby) {
    return moby[149] == 5;
}
/* localdecomp:end func_L18_003537D8 */

/* localdecomp:start func_L18_003537E8 */
typedef struct {
    f32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} S_003537E8;

extern S_003537E8 D_L18_001E2AC0[];
extern void func_L01_003F1F20(s32, s32);
extern s32 func_003A52A0(s32, s32, void *);

/* Feedback for the vehicle taking a hit: starts rumble 18, writes values into the camera block
   that probably set off a screen shake, and plays the moby's sound 6. */
void func_L18_003537E8(void *moby) {
    ((s32 (*)(s32, s32))func_L01_003F1F20)(18, 0);
    D_L18_001E2AC0[2].f8 = 25;
    D_L18_001E2AC0[3].f8 = 25;
    D_L18_001E2AC0[2].f0 = 0.5f;
    D_L18_001E2AC0[3].f0 = 0.2f;
    D_L18_001E2AC0[4].f0 = 0.02f;
    D_L18_001E2AC0[4].f8 = 25;
    D_L18_001E2AC0[2].fC = 0;
    func_003A52A0(6, 0, moby);
}
/* localdecomp:end func_L18_003537E8 */

/* localdecomp:start func_L18_00353870 */
typedef struct Vars_353870 {
    u8 pad0[0x290];
    u8 v290[0x20];
    f32 f2B0;
    u8 pad2B4[0x430 - 0x2B4];
    s8 engine_sound;
    s8 h431;
    s8 h432;
    s8 h433;
    s32 sound_mode;
    f32 f438;
} Vars_353870;

extern u8 D_001A30B0[];
extern f32 D_001A6E44 __attribute__((section(".data")));
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A53E8(s32, s32);
extern void func_L04_004BA9F8(s32, s32);
extern s32 func_L01_00448070(s32, s32, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);

/* Runs the vehicle's looping sounds. The mode in pvars says whether it is ridden, waiting or
   destroyed; loops are started and stopped on each change, and while ridden their volume and
   pitch follow the velocity, a value at pvar +0x2B0 and the hero's stick input. */
void func_L18_00353870(Obj_3543C8 *moby) {
    Vars_353870 *pvars = (Vars_353870 *)moby->vars;
    s32 state = pvars->sound_mode;
    f32 amount;

    switch (state) {
    case 2:
        if (moby->state != 10 && moby->state != 7 && moby->state != 8) {
            pvars->sound_mode = 1;
        }
        break;
    /* Mode 1: nobody aboard. Mode 0: ridden. Mode 2: destroyed. */
    case 1:
        if (func_L18_003537D8((u8 *)moby) == state) {
            {
                s32 h = pvars->h431;
                if (h != -1) {
                    u8 *e = D_001A30B0 + (h << 7);
                    if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        func_003A4F28(h);
                    }
                }
                pvars->h431 = -1;
            }
            pvars->sound_mode = 0;
            break;
        }
        if (moby->state == 10) {
            {
                s32 h = pvars->h431;
                if (h != -1) {
                    u8 *e = D_001A30B0 + (h << 7);
                    if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        func_003A4F28(h);
                    }
                }
                pvars->h431 = -1;
            }
            {
                s32 h = pvars->h432;
                if (h != -1) {
                    u8 *e = D_001A30B0 + (h << 7);
                    if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        func_003A4F28(h);
                    }
                }
                pvars->h432 = -1;
            }
            {
                s32 h = pvars->engine_sound;
                if (h != -1) {
                    u8 *e = D_001A30B0 + (h << 7);
                    if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        func_003A4F28(h);
                    }
                }
                pvars->engine_sound = -1;
            }
            {
                s32 h = pvars->h433;
                if (h != -1) {
                    u8 *e = D_001A30B0 + (h << 7);
                    if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        func_003A4F28(h);
                    }
                }
                pvars->h433 = -1;
            }
            func_003A52A0(0, 0, moby);
            pvars->sound_mode = 2;
            break;
        }
        {
            s32 h = pvars->h431;
            u8 *e;
            if (h == -1 || (e = D_001A30B0 + (h << 7), *(void **)(e + 0xDC) != moby) || e[0xD0] == 0) {
                pvars->h431 = func_003A52A0(3, 4, moby);
            }
        }
        {
            s32 h = pvars->h431;
            if (h != -1) {
                u8 *e = D_001A30B0 + (h << 7);
                if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                    func_003A53E8(h, 0x300);
                }
            }
        }
        break;
    case 0:
        if (func_L18_003537D8((u8 *)moby) == 0) {
            {
                s32 h = pvars->h432;
                if (h != -1) {
                    u8 *e = D_001A30B0 + (h << 7);
                    if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        func_003A4F28(h);
                    }
                }
                pvars->h432 = -1;
            }
            {
                s32 h = pvars->engine_sound;
                if (h != -1) {
                    u8 *e = D_001A30B0 + (h << 7);
                    if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        func_003A4F28(h);
                    }
                }
                pvars->engine_sound = -1;
            }
            {
                s32 h = pvars->h433;
                if (h != -1) {
                    u8 *e = D_001A30B0 + (h << 7);
                    if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        func_003A4F28(h);
                    }
                }
                pvars->h433 = -1;
            }
            pvars->sound_mode = 1;
            break;
        }
        if (moby->state == 10) {
            {
                s32 h = pvars->h432;
                if (h != -1) {
                    u8 *e = D_001A30B0 + (h << 7);
                    if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        func_003A4F28(h);
                    }
                }
                pvars->h432 = -1;
            }
            {
                s32 h = pvars->engine_sound;
                if (h != -1) {
                    u8 *e = D_001A30B0 + (h << 7);
                    if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        func_003A4F28(h);
                    }
                }
                pvars->engine_sound = -1;
            }
            {
                s32 h = pvars->h433;
                if (h != -1) {
                    u8 *e = D_001A30B0 + (h << 7);
                    if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        func_003A4F28(h);
                    }
                }
                pvars->h433 = -1;
            }
            func_003A52A0(0, 0, moby);
            pvars->sound_mode = 2;
            break;
        }
        {
            s32 h = pvars->engine_sound;
            u8 *e;
            if (h == -1 || (e = D_001A30B0 + (h << 7), *(void **)(e + 0xDC) != moby) || e[0xD0] == 0) {
                pvars->engine_sound = func_003A52A0(2, 4, moby);
            }
        }
        {
            s32 h = pvars->h433;
            if (h != -1) {
                u8 *e = D_001A30B0 + (h << 7);
                if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                    f32 f = func_0038CEA8(pvars->v290);
                    f32 g;
                    s32 vol;
                    pvars->f438 = func_0038DAB8(pvars->f438, 0.07853982f);
                    g = func_0038D0B0(pvars->f438);
                    vol = func_L01_00448070(-0x17D, 0x477, f);
                    func_L04_004BA9F8(pvars->engine_sound, vol + (s32)(g * 40.0f));
                    func_003A53E8(pvars->engine_sound, 0x300);
                }
            }
        }
        amount = fabs_asm(pvars->f2B0);
        if (amount > 1e-05f) {
            s32 vol;
            {
                s32 h = pvars->h433;
                u8 *e;
                if (h == -1 || (e = D_001A30B0 + (h << 7), *(void **)(e + 0xDC) != moby) || e[0xD0] == 0) {
                    pvars->h433 = func_003A52A0(5, 4, moby);
                }
            }
            amount = amount * 3.3333333f;
            vol = func_L01_00448070(0x28A, 0x348, amount);
            {
                s32 h = pvars->h433;
                if (h != -1) {
                    u8 *e = D_001A30B0 + (h << 7);
                    if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        s32 pitch;
                        func_003A53E8(h, vol);
                        pitch = func_L01_00448070(0, 0x2FA, amount);
                        func_L04_004BA9F8(pvars->h433, pitch);
                    }
                }
            }
        } else {
            {
                s32 h = pvars->h433;
                if (h != -1) {
                    u8 *e = D_001A30B0 + (h << 7);
                    if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        func_003A4F28(h);
                    }
                }
                pvars->h433 = -1;
            }
        }
        amount = D_001A6E44;
        if (amount > 0.0001f) {
            {
                s32 h = pvars->h432;
                u8 *e;
                if (h == -1 || (e = D_001A30B0 + (h << 7), *(void **)(e + 0xDC) != moby) || e[0xD0] == 0) {
                    pvars->h432 = func_003A52A0(4, 4, moby);
                }
            }
            {
                s32 h = pvars->h432;
                if (h != -1) {
                    u8 *e = D_001A30B0 + (h << 7);
                    if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        s32 vol = func_L01_00448070(0, 0x200, amount);
                        s32 pitch = func_L01_00448070(-0xFE, 0xFE, amount);
                        func_003A53E8(pvars->h432, vol);
                        func_L04_004BA9F8(pvars->h432, pitch);
                    }
                }
            }
        } else {
            {
                s32 h = pvars->h432;
                if (h != -1) {
                    u8 *e = D_001A30B0 + (h << 7);
                    if (*(void **)(e + 0xDC) == moby && e[0xD0] != 0) {
                        func_003A4F28(h);
                    }
                }
                pvars->h432 = -1;
            }
        }
        break;
    }
}
/* localdecomp:end func_L18_00353870 */

/* localdecomp:start func_L18_00353F58 */
/* log: from NTSC draft (func_L18_00353350), PAL names, 0.020000001f */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00353F58;
extern f32 D_L18_001DD3B4;
__asm__(".extern D_L18_001DD3B4, 4");
extern f32 D_L18_001DD3B8;
__asm__(".extern D_L18_001DD3B8, 4");
extern f32 D_L18_001DD3BC;
__asm__(".extern D_L18_001DD3BC, 4");
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_003D8E60(void *, void *, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* While the vehicle is dying (state 9), emits particles at three of its joints and, on about one
   frame in 15, may set off an explosion at one of them. */
void func_L18_00353F58(void *moby_arg, s32 pick_range, void *joints_arg) {
    u8 *moby = (u8 *)moby_arg;
    s32 *joints = (s32 *)joints_arg;
    V4_00353F58 joint_pos;
    V4_00353F58 drift;
    s32 blast_joint;
    s32 i;
    f32 size;

    if (moby[0xBC] == 9) {
        if (func_00382468(15) == 0) {
            blast_joint = func_00382468(pick_range);
        } else {
            blast_joint = -1;
        }
        drift = (V4_00353F58){0.0f, 0.0f, D_L18_001DD3BC * 0.020000001f, 0.0f};
        for (i = 0; i < 3; i++) {
            size = func_003824E0(D_L18_001DD3B4, D_L18_001DD3B4 + 0.3f);
            func_003C2F58(moby, joints[i], &joint_pos);
            func_L01_003D8E60(&joint_pos, &drift, -100000.0f, size, D_L18_001DD3B8, 10, 2, 0, 2, 0x40, 0);
            func_L01_003D8E60(&joint_pos, &drift, -100000.0f, size, D_L18_001DD3B8, 20, 2, 0, 2, 0x40, 0);
            if (blast_joint == i) {
                func_L01_003303B8(&joint_pos, 0, 5, 0, 5, 10, 0, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                    0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
        }
    }
}
/* localdecomp:end func_L18_00353F58 */

/* localdecomp:start func_L18_00354198 */
typedef struct {
    void (*fn0)(void *);
} Iface;

typedef struct {
    char pad0[0x30];
    f32 health;
    char pad34[0x80 - 0x34];
    s32 unk80;
} Vars;

typedef struct {
    char pad0[0x68];
    Vars *vars;
    char pad6C[0x96 - 0x6C];
    s16 state_timer;
} Moby;

extern Moby *D_001A65C0[];
extern s32 D_001D545C;
extern void func_L18_00351068(Moby *);
extern void func_L01_003F1F20(s32, s32);
extern Iface *func_L01_0043B548(s32, s32);

/* If the hero is riding the vehicle, takes him off it (when it still has health, or on level 20)
   and starts rumble 28. Then, when pvar +0x80 is set, calls the class 6625 handler unless the
   second argument is set; otherwise it clears the counter at +0x96. */
void func_L18_00354198(Moby *moby, s32 skip_handler) {
    Vars *pvars = moby->vars;

    if (D_001A65C0[0] == moby) {
        if (pvars->health > 0.0f || D_001D545C == 20) {
            func_L18_00351068(moby);
        }
        func_L01_003F1F20(28, 0);
    }
    if (pvars->unk80 != 0) {
        if (skip_handler == 0) {
            func_L01_0043B548(6625, 108)->fn0(moby);
        }
    } else {
        moby->state_timer = 0;
    }
}
/* localdecomp:end func_L18_00354198 */

/* localdecomp:start func_L18_00354250 */
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00452310(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);

/* from the NTSC-U draft of func_L18_00353648 */
/* Blows the vehicle up: spawns the explosion and debris, plays its sound 0 and releases the
   hero. */
void func_L18_00354250(void *moby_arg) {
    u8 *moby = moby_arg;
    vu0_v4 debris_velocity;
    u8 *pvars = *(u8 **)(moby + 0x68);
    func_L01_003303B8(moby + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.5f, 10.0f, 0.0f, 2.0f,
                      0, 0, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                      0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    func_0038CF68(&debris_velocity, pvars + 0x290, 0.10000001f);
    func_L01_00452310(moby, 0x3FF, &debris_velocity, 1, 0x23, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
    func_003A52A0(0, 0, moby);
    func_L18_00354198(moby_arg, 1);
}
/* localdecomp:end func_L18_00354250 */

/* localdecomp:start func_L18_003543C8 */
/* PAL port of the NTSC-U match src/us/levels/func_L18_003537C0.c */
extern s32 D_001D545C;

extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern s32 D_L18_001DD3C0;
__asm__(".extern D_L18_001DD3C0, 4");
extern u8 D_L18_001DD308[8];
__asm__(".extern D_L18_001DD308, 8");
extern u8 *func_L01_00447490(void *, s32, s32);
extern void func_003E4D10(s32);
extern s32 func_0038CB00(void *);
extern void func_L18_003537E8(void *);
extern void func_L18_00351068(Moby *);
extern void func_L01_004EDE10(void);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L18_00353F58(void *, s32, void *);
extern void func_L18_00354250(void *);
extern void func_L01_005003D0(s32, s32);

/* Handles damage, death and respawn of the vehicle. A hit takes health and starts 50 frames of
   invulnerability; at zero health it burns (state 9), explodes and hides (state 10), and after
   100 frames comes back at its starting position with full health. */
void func_L18_003543C8(Obj_3543C8 *moby) {
    Vars_3543C8 *pvars = (Vars_3543C8 *)moby->vars;
    u8 *hit = func_L01_00447490(moby, 1, 0);
    func_003E4D10(25);
    func_0038CB00(&pvars->hurt_frames);
    if (hit != 0) {
        if (pvars->hurt_frames <= 0) {
            if (moby->state != 9) {
                if (moby->state != 10) {
                    f32 damage = *(f32 *)(hit + 0x2C);
                    pvars->hurt_frames = 50;
                    pvars->health = pvars->health - damage;
                    func_L18_003537E8(moby);
                    if (pvars->health < 0.0f) pvars->health = 0.0f;
                    if (pvars->health <= 0.0f) {
                        moby->state = 9;
                        moby->timer = 0;
                    }
                }
            }
        }
        moby->alpha = 0xFF;
    }
    if (moby->state == 10) {
        if (moby->timer >= 101) {
            moby->collision = *(s32 *)(moby->def + 0x10);
            moby->flags = moby->flags & 0xFFBE;
            if (pvars->w80 == 0) {
                moby->state = 0;
            } else {
                func_L18_00351068(moby);
                func_L01_004EDE10();
                pvars->b382 = 1;
                moby->state = 0;
            }
            func_L01_004450F0(moby, 0, 3);
            moby->pos = pvars->spawn_pos;
            moby->rot = pvars->spawn_rot;
            pvars->health = (f32)pvars->max_health;
        }
    } else if (moby->state == 9) {
        func_L18_00353F58(moby, 6, D_L18_001DD308);
        if (moby->timer > (D_L18_001DD3C0 * 5 + 2) / 6) {
            moby->state = 10;
            func_L01_004450F0(moby, 0, 8);
            moby->collision = 0;
            moby->flags = moby->flags | 0x41;
            func_L18_00354250(moby);
            if (D_001D545C == 0x14) {
                func_L01_005003D0(0x86, 1);
            }
        }
    }
}
/* localdecomp:end func_L18_003543C8 */

/* localdecomp:start func_L18_003545D0 */
typedef struct M_003545D0 {
    u8 pad0[0x34];
    u16 flags;
    u8 pad36[0x62];
    s32 w98;
    u8 pad9C[0x64];
} M_003545D0;

typedef struct G_003545D0 {
    u8 pad0[0x360];
    s32 x360;
    u8 pad364[0x19E0 - 0x364];
    void *x19E0;
    u8 pad19E4[0x25C0 - 0x19E4];
    u8 *x25C0;
    s32 x25C4;
    u8 pad25C8[4];
    s32 x25CC;
    u8 pad25D0[0x14];
    u8 x25E4;
    u8 pad25E5[0x280C - 0x25E5];
    s32 x280C;
    u8 pad2810[0x288C - 0x2810];
    s16 x288C;
} G_003545D0;

typedef struct V_003545D0 {
    u8 pad0[0x30];
    f32 x30;
    u8 pad34[0x2E];
    u8 x62;
    u8 pad63[0x1D];
    s32 x80;
    u8 pad84[0x284];
    s32 list[18];
    u8 pad350[0x20];
    s32 x370;
    u8 pad374[0xE];
    u8 x382;
    u8 pad383;
    s32 x384;
    u8 pad388[0x78];
    vu0_q x400;
    vu0_q x410;
    u8 pad420[0x10];
    s8 x430;
    s8 x431;
    s8 x432;
    s8 x433;
    s32 x434;
    s32 x438;
    u8 pad43C[4];
    u8 x440;
    u8 pad441[3];
    f32 x444;
    s32 x448;
} V_003545D0;

extern M_003545D0 *D_L18_001E009C;
extern s32 D_L18_001D678C;
extern u8 D_001BBC40[];
extern s32 D_001A71A0[];
extern s32 D_001A71A4[];
extern u8 D_00142703[];
extern u8 *D_001D52FC;
extern u16 D_001A8B50[];
extern s32 D_L18_001DFC40;
extern s32 D_L18_001DFC48;
extern s32 D_L18_001DFC90;
extern u8 D_L18_001E2AC0_003545D0[];
extern G_003545D0 D_001A4BE0_003545D0;

extern void func_003C2880(void *);
extern void func_0038D278(void *);
extern void func_003C5180(void *, void *, s32);
extern void func_L01_004515D8(void *, void *, void *);
extern f32 func_L18_0044E098(void *, void *);
extern s32 func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0050FB40(s32, s32, f32);
extern void func_L01_0041BE28(s32, s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern s32 func_0038CAD0(void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern void func_L18_00351548(void *);
extern void func_L18_00351298(void *);
extern void func_L18_00350FB0_003545D0(void *);
extern void func_L18_00352350(void *);
extern void func_L18_00353658(void *);
extern void func_L18_00353138(void *);
extern void func_L18_00352D30(void *);
extern void func_L18_00353870_003545D0(void *);
extern void func_L18_00352288(void *);

/* Main update of the rideable vehicle. Sets it up, scales it in, waits for the hero to come
   close and press the mount button, then drives, fires and lets him off; every frame it also
   handles damage, hover motion, sounds and the ground probe. */
void func_L18_003545D0(u8 *moby) {
    V_003545D0 *pvars = *(V_003545D0 **)(moby + 0x68);
    vu0_v4 up;
    vu0_v4 basis[3];
    s32 i;
    s32 prompt_shown;

    if (pvars->x62 == 1) {
        func_003C2880(moby);
        return;
    }
    /* Sub-state: 0 set up, 1 scale in, 3 waiting for a rider, 4 boarding, 5 ridden, 6 to 8 the
       ways off. */
    switch (moby[0x95]) {
    case 0:
        for (i = 0; i < 18; i++) {
            s32 linked_index = pvars->list[i];
            if (linked_index != -1) {
                M_003545D0 *linked = &D_L18_001E009C[linked_index];
                linked->w98 = 0;
                linked->flags |= 0x41;
            }
        }
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0x1FF;
        if (D_L18_001D678C != 0) {
            *(u16 *)(moby + 0x34) |= 0x100;
            func_0038D278(moby + 0xC0);
        }
        if (D_001BBC40[moby[0xB0] + D_001D545C * 16] & 0x80) {
            if (D_001D545C == 11) {
                *(f32 *)(moby + 0x10) = 502.78f;
                *(f32 *)(moby + 0x14) = 201.07f;
                *(f32 *)(moby + 0x18) = 802.0f;
                func_003C5180(moby + 0x10, &up, 0);
                func_L01_004515D8(moby + 0xC0, &up, basis);
            }
        }
        pvars->x384 = 0;
        func_L18_00351548(moby);
        pvars->x400 = *(vu0_q *)(moby + 0x10);
        pvars->x410 = *(vu0_q *)(moby + 0xF0);
        pvars->x448 = 0;
        pvars->x432 = -1;
        pvars->x430 = -1;
        pvars->x431 = -1;
        pvars->x433 = -1;
        pvars->x434 = 2;
        pvars->x438 = 0;
        pvars->x382 = 0;
        break;
    case 1:
        if (pvars->x440 == 0) {
            s32 settled = ((s32 (*)(void *))func_L18_00352288)(moby);
            *(f32 *)(moby + 0x2C) += (*(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.8f - *(f32 *)(moby + 0x2C)) * 0.060000002f;
            if (*(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.8f * 0.98f < *(f32 *)(moby + 0x2C) && settled != 0) {
                *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.8f;
                func_L01_004450F0(moby, 0, 3);
            }
            break;
        }
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.8f;
        func_L01_004450F0(moby, 0, 3);
        /* fallthrough */
    case 3:
        if (pvars->x440 == 0) {
            ((s32 (*)(void *))func_L18_00352288)(moby);
        }
        if ((pvars->x440 != 0 && pvars->x444 == 3.0f) ||
            func_L18_0044E098(moby, (void *)D_001A71A0[0]) < pvars->x444) {
            if (D_L18_001DFC40 >= 4 && D_L18_001DFC48 >= 4 && D_001A4BE0_003545D0.x25E4 == 0 &&
                D_001A4BE0_003545D0.x25C4 != 0x31 && pvars->x30 > 0.0f &&
                D_001A4BE0_003545D0.x288C == 0) {
                if (pvars->x440 == 0) {
                    prompt_shown = func_L01_00452560(0, 8, 0x855, 1, 0, 0, 0) != 0;
                }
                if (pvars->x440 != 0 || ((*(s32 *)(D_001D52FC + 0x1A4) & 0x10) && prompt_shown)) {
                    func_L01_005003D0(0x31, 0);
                    func_L01_0050FB40(0xD, 0, 15.0f);
                    func_L18_00350FB0_003545D0(moby);
                    D_001A4BE0_003545D0.x19E0 = moby;
                    *(s32 *)(D_001A4BE0_003545D0.x25C0 + 0x9C) = -1;
                    D_001A4BE0_003545D0.x280C = 0x1D;
                    func_L01_004450F0(moby, 0, 4);
                    if (D_001A8B50[0] == 0) {
                        if (D_001D545C == 0x12 || D_001D545C == 0x1A) {
                            pvars->x448 = 350;
                        } else if (D_001D545C == 0x1D) {
                            pvars->x448 = 300;
                        } else {
                            func_L01_0041BE28(0x14D0, 0x11A);
                        }
                    }
                    D_L18_001DFC90 = 2;
                }
            }
        }
        break;
    case 4:
        ((s32 (*)(void *))func_L18_00352288)(moby);
        func_L18_00350FB0_003545D0(moby);
        func_L01_004450F0(moby, 0, 5);
        break;
    case 5:
        func_L18_00352350(moby);
        func_L18_00350FB0_003545D0(moby);
        if ((*(s32 *)(D_001D52FC + 0x1A4) & 0x10) && D_001D545C != 11 && D_001D545C != 20 &&
            pvars->x80 == 0) {
            func_L01_004450F0(moby, 0, 6);
        } else if (pvars->x370 != -1) {
            func_L01_00445AD0(pvars->x370, -1, 0);
            D_00142703[0] = 1;
            func_L01_004450F0(moby, 0, 7);
        } else {
            func_L18_00353658(moby);
        }
        D_L18_001DFC90 = 2;
        break;
    case 6:
        func_L18_00351068((Moby *)moby);
        ((s32 (*)(void *))func_L18_00352288)(moby);
        func_L01_004450F0(moby, 0, 3);
        break;
    case 7:
        func_L18_00351298(moby);
        ((s32 (*)(void *))func_L18_00352288)(moby);
        func_L01_004450F0(moby, 0, 3);
        break;
    case 8:
        if (pvars->x80 != 0) {
            D_L18_001DFC90 = 2;
        }
        if (moby[0xBC] == 0) {
            if (D_001A71A4[0] == 0x31) {
                func_L18_00351068((Moby *)moby);
                func_L01_004EDE10();
            }
            func_L01_004450F0(moby, 0, 3);
        }
        break;
    }
    func_L18_003543C8((Obj_3543C8 *)moby);
    if (moby[0xBC] != 10) {
        func_L18_00353138(moby);
        func_L18_00352D30(moby);
    }
    (*(u16 *)(moby + 0x96))++;
    if (pvars->x448 != 0 && func_0038CAD0(&pvars->x448) != 0) {
        func_L01_0041BE28(0x14D0, 0x11A);
    }
    func_L18_00353870_003545D0(moby);
    if (moby[0xBC] != 10 && moby[0x31] != 0) {
        if (func_L01_0040E548(D_L18_001E2AC0_003545D0, moby + 0x10) < 484.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 20;
        }
    }
    if (pvars->x382 != 0) {
        if (D_001A4BE0_003545D0.x360 != 0 && D_001A4BE0_003545D0.x25CC != 20) {
            pvars->x382 = 0;
            D_L18_001DFC90 = 0;
        } else {
            D_L18_001DFC90 = 2;
        }
    }
}
/* localdecomp:end func_L18_003545D0 */

/* localdecomp:start func_L18_00354C60 */
typedef struct M_00354C60 {
    u8 pad[0x100];
} M_00354C60;

typedef struct V_00354C60 {
    u8 pad0[0x300];
    f32 x300;
    f32 x304;
    s32 linked_mobys[18];
    u8 pad350[0xEC];
    s32 x43C;
    u8 x440;
    u8 pad441[3];
    f32 mount_distance;
} V_00354C60;

extern s16 *D_L18_0021DEA0[];
extern M_00354C60 *D_L18_001E009C_00354C60;
extern s32 D_L18_001E00D8;

/* Copies the vehicle's settings from another moby's pvars: the list of up to 18 linked mobys
   taken from a moby group, two tuning values when positive, a flag byte and the mounting
   distance. */
void func_L18_00354C60(u8 *moby, u8 *source) {
    u8 *source_pvars = *(u8 **)(source + 0x68);
    V_00354C60 *pvars = *(V_00354C60 **)(moby + 0x68);

    if (*(s32 *)(source_pvars + 0x2C) != -1) {
        s16 *entry = D_L18_0021DEA0[*(s32 *)(source_pvars + 0x2C)];
        s32 i = 0;
        for (;;) {
            s32 group = *(s32 *)(source_pvars + 0x2C);
            M_00354C60 *linked;
            if ((group & 0xFF) == 0xFF || group > D_L18_001E00D8 || entry == 0 ||
                (entry[-1] < 0 && entry != D_L18_0021DEA0[group])) {
                break;
            }
            linked = &D_L18_001E009C_00354C60[*entry & 0x7FFF];
            if (linked == 0 || i >= 18) {
                break;
            }
            pvars->linked_mobys[i] = linked - D_L18_001E009C_00354C60;
            i++;
            entry++;
        }
    }
    pvars->x43C = *(s32 *)(source_pvars + 0x68);
    if (*(f32 *)(source_pvars + 0x4) > 0.0f) {
        pvars->x300 = *(f32 *)(source_pvars + 0x4);
    }
    if (*(f32 *)(source_pvars + 0xC) > 0.0f) {
        pvars->x304 = *(f32 *)(source_pvars + 0xC);
    }
    pvars->x440 = source_pvars[0x1C];
    pvars->mount_distance = *(f32 *)(source_pvars + 0x60);
}
/* localdecomp:end func_L18_00354C60 */
