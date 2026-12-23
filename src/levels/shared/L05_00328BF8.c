#include "common.h"
#include "vu0.h"

typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;
typedef struct {
    u8 pad0[208];
    s32 table[35];
    s32 index;
} Obj329158;

/* localdecomp:start func_L05_00328BF8 */
typedef struct {
    u8 pad0[208];
    s32 table[35];
    s32 index;
} Obj329158_00328BF8;
typedef struct {
    u8 pad0[144];
    s32 next[4];
    s32 ids[47];
    s32 cur;
} S_00328BF8;

extern void func_L05_0032AB50_00328BF8(u8 *, u8 *);
extern void func_L05_003298C0_00328BF8(u8 *, u8 *);
extern void func_L05_00328F00_00328BF8(u8 *o, u8 *s);
extern s32 func_L05_00328FF8_00328BF8(s32 a0);
extern void func_L05_00329A78_00328BF8(s32 a0, Obj329158_00328BF8 *obj);
extern s32 func_L05_00329AD0_00328BF8();
extern void func_L01_004450F0_00328BF8(void *, s32, s32);
extern s32 func_L05_00329050_00328BF8(u8 *a0, u8 *a1, s32 a2);
extern void func_L05_0032A0B0_00328BF8(u8 *a0, u8 *a1, s32 a2, s32 a3);
extern s32 func_L05_00329DA8_00328BF8(u8 *a0, u8 *a1);
extern void func_L05_00329ED0_00328BF8();
extern s32 func_L05_0032A4D8_00328BF8(u8 *, u8 *);
extern void func_L05_00329C68_00328BF8(s32 a0, u8 *a1);
extern void func_L05_00329C58_00328BF8(s32 arg0, void *arg1);
extern void func_L05_00329CA0_00328BF8(void *a0, u8 *a1, f32 *a2, f32 *a3, f32 *a4);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C4DA8(void *, void *, void *, void *);
extern void func_L05_00329BC8_00328BF8(s32 a0, u8 *a1);
extern void func_L05_00329120_00328BF8(u8 *m, u8 *v);
extern void func_L05_003293B0_00328BF8(u8 *, u8 *, Vec4 *);
extern void func_L05_003296F8_00328BF8(u8 *o, u8 *s);

/* Update for a ride that carries the hero between stops along splines. It idles until activated,
   waits at a stop for a destination to be confirmed, and flies there; each frame it adds a hover
   bob and runs engine sound, exhaust and lights. */
void func_L05_00328BF8(u8 *moby) {
    Vec4 old_pos;
    Vec4 old_rot;
    Vec4 movement;
    f32 bob_height;
    f32 bob_roll;
    f32 bob_pitch;
    u8 *pvars;
    s32 stop;
    f32 *rot_ptr;

    pvars = *(u8 **)(moby + 104);
    if (moby[32] == 0) {
        func_L05_0032AB50_00328BF8(moby, pvars);
    }
    old_pos = *(Vec4 *)(moby + 16);
    old_rot = *(Vec4 *)(moby + 240);
    *(Vec4 *)(moby + 16) = *(Vec4 *)(pvars + 432);
    *(Vec4 *)(moby + 240) = *(Vec4 *)(pvars + 448);
    func_L05_003298C0_00328BF8(moby, pvars);
    switch (moby[32]) {
    case 1:
        func_L05_00328F00_00328BF8(moby, pvars);
        if (*(s32 *)(pvars + 112) != 0) {
            func_L05_00329ED0_00328BF8(moby, pvars, func_L05_00329DA8_00328BF8(moby, pvars));
        }
        break;
    case 2:
        if (func_L05_00328FF8_00328BF8((s32)moby) != 0) {
            func_L05_00329A78_00328BF8((s32)moby, (Obj329158_00328BF8 *)pvars);
            if (func_L05_00329AD0_00328BF8(moby, pvars) != 0) {
                func_L01_004450F0_00328BF8(moby, 3, -1);
                stop = func_L05_00329050_00328BF8(moby, pvars, ((S_00328BF8 *)pvars)->ids[((S_00328BF8 *)pvars)->cur]);
                func_L05_0032A0B0_00328BF8(moby, pvars, ((S_00328BF8 *)pvars)->ids[((S_00328BF8 *)pvars)->cur], ((S_00328BF8 *)pvars)->next[stop]);
                *(s32 *)(pvars + 348) = stop;
            }
        } else {
            func_L05_00329ED0_00328BF8(moby, pvars, func_L05_00329DA8_00328BF8(moby, pvars));
        }
        break;
    case 3:
        if (func_L05_0032A4D8_00328BF8(moby, pvars) == 0) {
            func_L01_004450F0_00328BF8(moby, 2, -1);
            func_L05_00329C68_00328BF8((s32)moby, pvars);
        } else if (*(s32 *)(pvars + 128) == 0) {
            *(s32 *)(pvars + 128) = func_L05_00328FF8_00328BF8((s32)moby);
            if (*(s32 *)(pvars + 128) == 0) {
                func_L05_00329C58_00328BF8((s32)moby, pvars);
            }
        }
        break;
    }
    rot_ptr = (f32 *)(moby + 240);
    *(Vec4 *)(pvars + 432) = *(Vec4 *)(moby + 16);
    *(Vec4 *)(pvars + 448) = *(Vec4 *)rot_ptr;
    func_L05_00329CA0_00328BF8(moby, pvars, &bob_height, &bob_roll, &bob_pitch);
    *(f32 *)(moby + 24) += bob_height;
    *(f32 *)(moby + 240) = func_0038DAB8(*(f32 *)(moby + 240), bob_roll);
    *(f32 *)(moby + 244) = func_0038DAB8(*(f32 *)(moby + 244), bob_pitch);
    vec_sub_ba(&movement, moby + 16, &old_pos);
    func_003C4DA8(pvars + 48, &movement, &old_rot, rot_ptr);
    if (func_L05_00328FF8_00328BF8((s32)moby) != 0 && moby[32] == 3) {
        func_L05_00329BC8_00328BF8((s32)moby, pvars);
    }
    func_L05_00329120_00328BF8(moby, pvars);
    func_L05_003293B0_00328BF8(moby, pvars, &old_pos);
    func_L05_003296F8_00328BF8(moby, pvars);
}
/* localdecomp:end func_L05_00328BF8 */

/* localdecomp:start func_L05_00328E98 */

/* Stores the ride's rest position and rotation (pvars +0x1B0 and +0x1C0), the pose without hover
   bob. */
void func_L05_00328E98(u8 *pvars, Vec4 pos, Vec4 rot) {
    *(Vec4 *)(pvars + 432) = pos;
    *(Vec4 *)(pvars + 448) = rot;
}
/* localdecomp:end func_L05_00328E98 */

/* localdecomp:start func_L05_00328EC0 */

extern void func_L05_00328E98(u8 *obj, Vec4 a, Vec4 b);

/* Moves the ride to a position and rotation and makes them its rest pose. */
void func_L05_00328EC0(u8 *moby, u8 *pvars, Vec4 pos, Vec4 rot) {
    *(Vec4 *)(moby + 16) = pos;
    *(Vec4 *)(moby + 240) = rot;
    func_L05_00328E98(pvars, pos, rot);
}
/* localdecomp:end func_L05_00328EC0 */

/* localdecomp:start func_L05_00328F00 */
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_0043B510(s32);
extern void func_L05_00329618(s32, u8 *);
extern u8 D_001A4C60[];
extern u8 D_001BBC40[];
extern s32 D_001D545C;

/* Activates the dormant ride once its progress flag is set or the hero enters its trigger
   cuboid: enables collision, shows it, sets the flag and spawns its lights. */
void func_L05_00328F00(u8 *moby, u8 *pvars) {
    s32 flag = *(s32 *)(pvars + 0x78);
    if (flag == -1 || (D_001BBC40[flag + D_001D545C * 16] & 0x80) == 0) {
        if (*(s32 *)(pvars + 0x74) == -1) {
            return;
        }
        if (func_00382380(D_001A4C60, *(s32 *)(pvars + 0x74), 0) == 0) {
            return;
        }
    }
    *(s32 *)(pvars + 0x70) = 1;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    *(u16 *)(moby + 0x34) &= ~1;
    if (*(s32 *)(pvars + 0x74) != -1 && *(s32 *)(pvars + 0x78) != -1 && (D_001BBC40[*(s32 *)(pvars + 0x78) + D_001D545C * 16] & 0x80) == 0) {
        func_L01_0043B510(*(s32 *)(pvars + 0x78));
    }
    func_L05_00329618((s32)moby, pvars);
}
/* localdecomp:end func_L05_00328F00 */

/* localdecomp:start func_L05_00328FF8 */
extern u8 D_001A4BE0[];

/* from rac2-decomp's func_L00_00324120, renamed, constants adapted */
s32 func_L05_00328FF8(s32 moby) {
    u8 *hero_data = D_001A4BE0;
    if (*(s32 *)(hero_data + 0x25cc) == 3 || *(s32 *)(hero_data + 0x25c4) == 0x1B) {
        if (*(s32 *)(hero_data + 0x538) != moby)
            goto Lzero;
        return 1;
    }
    if (*(short *)(hero_data + 0x36e) != 0)
        goto Lzero;
    if (*(s32 *)(hero_data + 0x35c) == moby) {
        return 1;
    }
Lzero:
    return 0;
}
/* localdecomp:end func_L05_00328FF8 */

/* localdecomp:start func_L05_00329050 */
extern s32 *D_L05_0021ED80[];
extern u8 *D_L05_001DFC80;
extern f32 func_0038CF00(void *, void *);

/* Returns which of the ride's four stops is nearest to the last point of a spline, or -1 if it
   has none. */
s32 func_L05_00329050(u8 *moby, u8 *pvars, s32 spline) {
    s32 best = -1;
    f32 best_distance = 9999.0f;
    s32 *points = D_L05_0021ED80[spline];
    s32 i;
    f32 distance;
    for (i = 0; i < 4; i++) {
        s32 cuboid = *(s32 *)(pvars + 0x90 + i * 4);
        if (cuboid != -1) {
            distance = func_0038CF00((u8 *)points + points[0] * 16, D_L05_001DFC80 + (cuboid << 7) + 0x30);
            if (distance < best_distance) {
                best_distance = distance;
                best = i;
            }
        }
    }
    return best;
}
/* localdecomp:end func_L05_00329050 */

/* localdecomp:start func_L05_00329120 */
extern u8 D_001A30B0[];
extern u8 D_L05_001FEEB6_00329120[];
extern s32 func_L01_004AA710_00329120(void *, s32);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L01_004AAC98_00329120(s32, s32, void *, s32);

/* Keeps the ride's engine sound right: while flying (state 3 with speed above 0) it plays the
   moving sound, otherwise the idle one or none, depending on the class. */
void func_L05_00329120(u8 *moby, u8 *pvars) {
    if (*(s16 *)(moby + 0xAA) == 0x1C82) {
        if (moby[0x20] == 3 && *(f32 *)(pvars + 0x168) > 0.0f) {
            if (func_L01_004AA710_00329120(moby, *(s32 *)(pvars + 0x16C))) {
                s32 sound_index = *(s32 *)(pvars + 0x16C);
                u8 *sound_slot = D_001A30B0 + sound_index * 128;

                if (*(s16 *)(sound_slot + 0xCA) == 0) {
                    if (sound_index != -1) {
                        if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                            func_003A4F28(sound_index);
                        }
                    }
                    *(s32 *)(pvars + 0x16C) = -1;
                }
            }
            if (!func_L01_004AA710_00329120(moby, *(s32 *)(pvars + 0x16C))) {
                s32 sound_index = *(s32 *)(pvars + 0x16C);

                if (sound_index != -1) {
                    u8 *sound_slot = D_001A30B0 + sound_index * 128;

                    if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                        return;
                    }
                }
                *(s32 *)(pvars + 0x16C) = func_003A52A0(1, 4, moby);
            }
        } else {
            if (func_L01_004AA710_00329120(moby, *(s32 *)(pvars + 0x16C))) {
                s32 sound_index = *(s32 *)(pvars + 0x16C);
                u8 *sound_slot = D_001A30B0 + sound_index * 128;

                if (*(s16 *)(sound_slot + 0xCA) == 1) {
                    if (sound_index != -1) {
                        if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                            func_003A4F28(sound_index);
                        }
                    }
                    *(s32 *)(pvars + 0x16C) = -1;
                }
            }
            if (!func_L01_004AA710_00329120(moby, *(s32 *)(pvars + 0x16C))) {
                s32 sound_index = *(s32 *)(pvars + 0x16C);

                if (sound_index != -1) {
                    u8 *sound_slot = D_001A30B0 + sound_index * 128;

                    if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                        return;
                    }
                }
                *(s32 *)(pvars + 0x16C) = func_003A52A0(0, 4, moby);
            }
        }
    } else {
        if (moby[0x20] == 3 && *(f32 *)(pvars + 0x168) > 0.0f) {
            if (!func_L01_004AA710_00329120(moby, *(s32 *)(pvars + 0x16C))) {
                if (D_L05_001FEEB6_00329120[0] != 0xFF) {
                    *(s32 *)(pvars + 0x16C) = func_L01_004AAC98_00329120(0, 4, moby, 0x1626);
                }
            }
        } else {
            s32 sound_index = *(s32 *)(pvars + 0x16C);

            if (sound_index != -1) {
                u8 *sound_slot = D_001A30B0 + sound_index * 128;

                if (*(u8 **)(sound_slot + 0xDC) == moby && sound_slot[0xD0] != 0) {
                    func_003A4F28(sound_index);
                }
            }
            *(s32 *)(pvars + 0x16C) = -1;
        }
    }
}
/* localdecomp:end func_L05_00329120 */

/* localdecomp:start func_L05_003293B0 */
#include "vu0.h"

extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_004669B0_003293B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void func_L01_004668A0_003293B0(void *, void *, s32, s32, s32, f32);
extern u8 D_L05_001DC8F0_003293B0[8];
__asm__(".extern D_L05_001DC8F0_003293B0, 8");
extern f32 D_L05_001DC91C_003293B0;
__asm__(".extern D_L05_001DC91C_003293B0, 4");

/* While the ride is flying, emits smoke and glow particles from two exhaust points; prev_pos is
   used to fill the gap moved since the last frame. */
void func_L05_003293B0(u8 *moby, u8 *pvars, vu0_v4 prev_pos) {
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 offset;
    s32 i;
    s32 shade;
    s32 spin;
    f32 size;
    u32 color;

    if (moby[0x20] == 3 && *(f32 *)(pvars + 0x168) > 0.0f) {
        for (i = 0; i < 2; i++) {
            pos = *(vu0_v4 *)(moby + 0x10);
            func_0038D000(&offset, (vu0_v4 *)D_L05_001DC8F0_003293B0 + i, moby + 0xC0);
            vec_add_ab(&pos, &pos, &offset);
            func_0038CE20(&velocity, moby + 0xC0, *(f32 *)(pvars + 0x168) * D_L05_001DC91C_003293B0);
            shade = func_00382498(0x10, 0x20);
            color = 0x7F000000 | ((shade + 8) << 16) | (shade << 8) | shade;
            spin = func_00382498(0, 2) - 1;
            func_L01_004669B0_003293B0(&pos, 0.25f, 0.8f, 1.01f, func_003824E0(0.5f, 0.75f) * 210000.0f, spin, &velocity, color, 0);
            vec_sub_ba(&offset, &prev_pos, moby + 0x10);
            func_0038CE20(&offset, &offset, 0.5f);
            vec_add_ab(&pos, &pos, &offset);
            shade = func_00382498(0x20, 0x40);
            color = 0x40000000 | (shade << 16) | (shade << 8) | shade;
            size = func_003824E0(1.0f, 1.5f) * 210000.0f;
            func_L01_004668A0_003293B0(&pos, &velocity, color, 0x101010, (func_00382498(0xF, 0x14) * 5 + 2) / 6, size);
        }
    }
}
/* localdecomp:end func_L05_003293B0 */

/* localdecomp:start func_L05_00329618 */
extern s32 func_L01_00470150(void *, s32, s32, s32, s32, s32, f32, f32, s32, s32, f32, s32, s32);
extern u8 D_L05_002B2100[];

/* Spawns any missing light particles on the ride, one for each of 8 table rows; rows without the
   flag at +0x30 are skipped unless pvar +0x84 is set. */
void func_L05_00329618(s32 moby, u8 *pvars) {
    u8 *row = D_L05_002B2100;
    s32 *light = (s32 *)(pvars + 0x130);
    s32 i;
    for (i = 0; i < 8; i++) {
        if (*light == 0) {
            if (*(s32 *)(pvars + 0x84) != 0 || *(s32 *)(row + 0x30) != 0) {
                *light = func_L01_00470150(row + 0x10, moby, *(s32 *)(row + 0x28), -1, *(s32 *)row, -1,
                                          *(f32 *)(row + 0x24) * 210000.0f, *(f32 *)(row + 0x20), *(s32 *)(row + 0x2C), -1, 1.0f, 0, 0);
            }
        }
        light++;
        row += 0x40;
    }
}
/* localdecomp:end func_L05_00329618 */

/* localdecomp:start func_L05_003296F8 */
extern s32 *D_L05_0021ED80[];
extern u8 D_L05_002B2100[];
__asm__(".extern D_L05_001DC8D8, 4");
extern s32 D_L05_001DC8D8;
__asm__(".extern D_L05_001DC8DC, 4");
extern s32 D_L05_001DC8DC;
__asm__(".extern D_L05_001DC8E0, 4");
extern s32 D_L05_001DC8E0;
__asm__(".extern D_L05_001DC8E4, 4");
extern f32 D_L05_001DC8E4;

/* Recolors the flagged light particles when the ride's light mode changes: mode 1 or 2 by pvar
   +0x84, and 3 while waiting or nearing the end of a spline (which also resizes them). */
void func_L05_003296F8(u8 *moby, u8 *pvars) {
    s32 old_mode = *(s32 *)(pvars + 0x88);
    s32 state;
    s32 mode;
    s32 i;
    s32 color;
    f32 size_scale;
    u8 *row;
    u8 **light;
    u8 *particle;

    if (*(s32 *)(pvars + 0x84) != 0) {
        *(s32 *)(pvars + 0x88) = 2;
    } else {
        *(s32 *)(pvars + 0x88) = 1;
    }
    state = moby[0x20];
    if (state == 2) {
        *(s32 *)(pvars + 0x88) = 3;
    } else if (state == 3) {
        if (!((s32)*(f32 *)(pvars + 0x164) < *D_L05_0021ED80[*(s32 *)(pvars + 0x160)] - 2)) {
            *(s32 *)(pvars + 0x88) = 3;
        }
    }
    mode = *(s32 *)(pvars + 0x88);
    if (mode == old_mode) {
        return;
    }
    switch (mode) {
    case 1:
        color = D_L05_001DC8E0;
        row = D_L05_002B2100;
        light = (u8 **)(pvars + 0x130);
        for (i = 0; i < 8; i++) {
            if (*(s32 *)(row + 0x30) != 0) {
                particle = *light;
                *(s32 *)(particle + 4) = color;
                *(f32 *)(particle + 0xC) = *(f32 *)(row + 0x24) * 210000.0f;
            }
            light++;
            row += 0x40;
        }
        break;
    case 2:
        color = D_L05_001DC8D8;
        row = D_L05_002B2100;
        light = (u8 **)(pvars + 0x130);
        for (i = 0; i < 8; i++) {
            if (*(s32 *)(row + 0x30) != 0) {
                particle = *light;
                *(s32 *)(particle + 4) = color;
                *(f32 *)(particle + 0xC) = *(f32 *)(row + 0x24) * 210000.0f;
            }
            light++;
            row += 0x40;
        }
        break;
    case 3:
        color = D_L05_001DC8DC;
        size_scale = D_L05_001DC8E4;
        row = D_L05_002B2100;
        light = (u8 **)(pvars + 0x130);
        for (i = 0; i < 8; i++) {
            if (*(s32 *)(row + 0x30) != 0) {
                particle = *light;
                *(s32 *)(particle + 4) = color;
                *(f32 *)(particle + 0xC) = *(f32 *)(row + 0x24) * size_scale * 210000.0f;
            }
            light++;
            row += 0x40;
        }
        break;
    }
}
/* localdecomp:end func_L05_003296F8 */

/* localdecomp:start func_L05_003298C0 */
typedef struct {
    u8 p0[0x90];
    s32 t90[4];
    s32 tA0[4];
    u8 pB0[0xD0 - 0xB0];
    s32 tD0[4];
    s32 tE0[4];
    s32 tF0[4];
    s32 t100[4];
    s32 t110[4];
    s32 t120[4];
} S_003298C0;

/* Unlocks pending destinations: when an entry's progress flag is set or the hero enters its
   cuboid, gives the matching stop its departure spline and message and removes the entry. */
void func_L05_003298C0(u8 *moby, S_003298C0 *pvars) {
    s32 i;
    s32 stop;
    s32 flag;

    for (i = 0; i < 4; i++) {
        if (pvars->tE0[i] != -1) {
            flag = pvars->t110[i];
            if (flag == -1 || (D_001BBC40[flag + D_001D545C * 16] & 0x80) == 0) {
                if (pvars->t100[i] == -1) {
                    continue;
                }
                if (func_00382380(D_001A4C60, pvars->t100[i], 0) == 0) {
                    continue;
                }
            }
            for (stop = 0; stop < 4 && pvars->tE0[i] != pvars->t90[stop]; stop++) {
            }
            pvars->tA0[stop] = pvars->tF0[i];
            pvars->tD0[stop] = pvars->t120[i];
            pvars->tE0[i] = -1;
            if (pvars->t100[i] != -1 && (D_001BBC40[pvars->t110[i] + D_001D545C * 16] & 0x80) == 0) {
                func_L01_0043B510(pvars->t110[i]);
            }
        }
    }
}
/* localdecomp:end func_L05_003298C0 */

/* localdecomp:start func_L05_00329A78 */

extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
__asm__(".extern D_L05_001DC8A0, 8");
extern s32 D_L05_001DC8A0[2];

/* Shows the destination prompt for the ride's current stop in message slot 9. */
void func_L05_00329A78(s32 unused, Obj329158 *pvars) {
    func_L01_00452560(0, 9, D_L05_001DC8A0[pvars->table[pvars->index]], 1, 0, 0, 0);
}
/* localdecomp:end func_L05_00329A78 */

/* localdecomp:start func_L05_00329AD0 */
extern s32 D_L05_002D3FB0[];
extern u8 *D_001D52FC;

/* Returns 1 if the prompt in slot 9 is up and button 0x10 was just pressed. */
s32 func_L05_00329AD0(void) {
    s32 confirmed = 0;
    if (D_L05_002D3FB0[0] == 9) {
        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) confirmed = 1;
    }
    return confirmed;
}
/* localdecomp:end func_L05_00329AD0 */

/* localdecomp:start func_L05_00329B00 */
extern void func_0038D000(void *, void *, void *);
extern s32 *D_L05_0021ED80[];
extern vu0_v4 D_L05_002B2090[];

/* Writes 7 points into the spline at pvar +0x7C from local offsets placed by the moby's position
   and orientation. */
void func_L05_00329B00(s32 moby_ptr, char *pvars) {
    u8 *moby = (u8 *)moby_ptr;
    vu0_v4 *point = (vu0_v4 *)(D_L05_0021ED80[*(s32 *)(pvars + 0x7C)] + 4);
    vu0_v4 *offset = D_L05_002B2090;
    s32 i;
    for (i = 0; i < 7; i++) {
        func_0038D000(point, offset, moby + 0xC0);
        vec_add_ab(point, point, moby + 0x10);
        point++;
        offset++;
    }
}
/* localdecomp:end func_L05_00329B00 */

/* localdecomp:start func_L05_00329B98 */
extern u16 D_001A7466[];
extern void func_L05_00329B00(s32, char *);
/* Rebuilds the 7 moby-relative spline points and publishes that spline's index in D_001A7466. */
void func_L05_00329B98(s32 moby, char *pvars) {
    func_L05_00329B00(moby, pvars);
    D_001A7466[0] = *(u16 *)(pvars + 124);
}
/* localdecomp:end func_L05_00329B98 */

/* localdecomp:start func_L05_00329BC8 */
extern u8 D_001A4BE0[];
extern s32 *D_L05_0021ED80[];
extern void func_L05_00329B98(s32, char *);
extern void func_L05_00329C88(s32, u8 *);

/* Per-frame work while carrying the hero: holds two hero timers, refreshes the moby-relative
   spline and, near the end of the flight path, clears pvar +0x8C. */
void func_L05_00329BC8(s32 moby, u8 *pvars) {
    u8 *hero_data = D_001A4BE0;
    *(s16 *)(hero_data + 0x212) = 5;
    *(s16 *)(hero_data + 0x214) = 10;
    func_L05_00329B98(moby, (char *)pvars);
    if ((s32)*(f32 *)(pvars + 0x164) >= *D_L05_0021ED80[*(s32 *)(pvars + 0x160)] - 2) {
        func_L05_00329C88(moby, pvars);
    }
}
/* localdecomp:end func_L05_00329BC8 */

/* localdecomp:start func_L05_00329C58 */
/* Sets the word at pvar +0x80. */
void func_L05_00329C58(s32 moby, void *pvars) {
    *(s32 *)((u8 *)pvars + 0x80) = 1;
}
/* localdecomp:end func_L05_00329C58 */

/* localdecomp:start func_L05_00329C68 */
extern void func_L05_00329C88(s32, u8 *);
/* Arrival cleanup: clears the words at pvar +0x80 and +0x8C. */
void func_L05_00329C68(s32 moby, u8 *pvars) {
    *(s32 *)(pvars + 128) = 0;
    func_L05_00329C88(moby, pvars);
}
/* localdecomp:end func_L05_00329C68 */

/* localdecomp:start func_L05_00329C88 */
/* from rac4-decomp's func_01EFDCD4 */
void func_L05_00329C88(s32 moby, u8 *pvars) {
    if (*(s32 *)(pvars + 0x8C) != 0) {
        *(s32 *)(pvars + 0x8C) = 0;
    }
}
/* localdecomp:end func_L05_00329C88 */

/* localdecomp:start func_L05_00329CA0 */
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);

/* Advances the hover animation and returns this frame's bob: a height change and two small tilt
   angles. */
void func_L05_00329CA0(void *moby, u8 *pvars, f32 *height_delta, f32 *roll, f32 *pitch) {
    f32 phase = func_0038DAB8(*(f32 *)(pvars + 0x150), 0.0418879054f);
    *(f32 *)(pvars + 0x150) = phase;
    *height_delta = func_0038D0B0(phase) * 0.2f;
    *roll = func_0038D0B0(*(f32 *)(pvars + 0x154)) * 0.0785398185f * func_0038D0B0(*(f32 *)(pvars + 0x158));
    *pitch = func_0038D0B0(*(f32 *)(pvars + 0x154)) * 0.0785398185f * func_0038D098(*(f32 *)(pvars + 0x158));
    *(f32 *)(pvars + 0x154) = func_0038DAB8(*(f32 *)(pvars + 0x154), 0.0244346112f);
    *(f32 *)(pvars + 0x158) = func_0038DAB8(*(f32 *)(pvars + 0x158), 0.0349065885f);
}
/* localdecomp:end func_L05_00329CA0 */

/* localdecomp:start func_L05_00329DA8 */
typedef struct { s32 e[4]; } S_329DA8;
extern s32 func_00382380(void *, s32, s32);
extern f32 func_0038CF00(void *, void *);
extern u8 D_001A4C60[];
extern u8 *D_L05_001DFC80;

/* Picks the stop the ride should go to: the one whose call cuboid holds the hero, otherwise the
   stop nearest him. If that nearest stop has a call cuboid, the current stop is kept. */
s32 func_L05_00329DA8(u8 *moby, u8 *pvars) {
    s32 *call_cuboids = (s32 *)(pvars + 0xC0);
    s32 *call_cuboid = call_cuboids;
    s32 i;
    s32 best;
    f32 best_distance;
    for (i = 0; i < 4; i++) {
        if (*call_cuboid != -1) {
            if (func_00382380(D_001A4C60, *call_cuboid, 0) != 0) {
                return i;
            }
        }
        call_cuboid++;
    }
    best_distance = 9999.0f;
    best = -1;
    for (i = 0; i < 4; i++) {
        s32 cuboid = *(s32 *)(pvars + 0x90 + i * 4);
        if (cuboid != -1) {
            f32 distance = func_0038CF00(D_001A4C60, D_L05_001DFC80 + (cuboid << 7) + 0x30);
            if (distance < best_distance) {
                best_distance = distance;
                best = i;
            }
        }
    }
    if (((S_329DA8 *)call_cuboids)->e[best] != -1) {
        return *(s32 *)(pvars + 0x15C);
    }
    return best;
}
/* localdecomp:end func_L05_00329DA8 */

/* localdecomp:start func_L05_00329ED0 */

typedef struct {
    u8 pad0[0x90];
    s32 n[8];
    s32 w[8];
    u8 padD0[0x15C - 0xD0];
    s32 cur;
} S_329ED0_00329ED0;

extern s32 *D_L05_0021ED80_00329ED0[];
extern u8 *D_L05_001DFC80_00329ED0;
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038D160(f32, f32);
extern void func_L01_004450F0_00329ED0(void *, s32, s32);
extern s32 func_L03_003F6A80_00329ED0(void *, void *, void *, s32, s32);
extern void func_L05_00328E98_00329ED0(u8 *obj, Vec4 a, Vec4 b);
extern void func_L05_0032A0B0_00329ED0(u8 *a0, u8 *a1, s32 a2, s32 a3);

/* Sends the ride to a stop unless it is already there: flies the stop's approach spline if it
   has one, otherwise places it at the stop's cuboid directly. */
void func_L05_00329ED0(u8 *moby, S_329ED0_00329ED0 *pvars, s32 stop) {
    u8 *cuboid = D_L05_001DFC80_00329ED0 + (pvars->n[stop] << 7);
    Vec4 pos;
    Vec4 rot;
    s32 *points;
    f32 reach;

    if (stop == pvars->cur) {
        if (pvars->w[stop] != -1) {
            points = D_L05_0021ED80_00329ED0[pvars->w[stop]];
            reach = func_0038CF00(cuboid + 0x30, points + 4) + 5.0f;
        } else {
            reach = 10.0f;
        }
        if (func_0038CF00(cuboid + 0x30, moby + 0x10) <= reach) {
            return;
        }
    }
    if (pvars->w[stop] != -1) {
        points = D_L05_0021ED80_00329ED0[pvars->w[stop]];
        pos = *(Vec4 *)(points + 4);
        qzero(&rot);
        rot.v[2] = func_0038D160(((f32 *)points)[8] - ((f32 *)points)[4], ((f32 *)points)[9] - ((f32 *)points)[5]);
        func_L01_004450F0_00329ED0(moby, 3, -1);
    } else {
        pos = *(Vec4 *)(cuboid + 0x30);
        rot = *(Vec4 *)(cuboid + 0x70);
        func_L01_004450F0_00329ED0(moby, 2, -1);
    }
    pvars->cur = stop;
    func_L03_003F6A80_00329ED0(moby, &pos, &rot, 0, 0);
    func_L05_00328E98_00329ED0((u8 *)pvars, pos, rot);
    if (pvars->w[stop] != -1) {
        func_L05_0032A0B0_00329ED0(moby, (u8 *)pvars, pvars->w[stop], pvars->n[stop]);
    }
}
/* localdecomp:end func_L05_00329ED0 */

/* localdecomp:start func_L05_0032A0B0 */
extern s32 *D_L05_0021ED80[];
extern u8 *D_L05_001DFC80;
extern f32 func_0038CF00(void *, void *);
extern void func_0038CF68(void *, void *, f32);
__asm__(".extern D_L05_001DC8BC, 4");
extern f32 D_L05_001DC8BC;

/* Starts a flight along a spline ending at a cuboid: resets speed, sets up a lead-in from the
   current position if the ride is not at the first point, and a lead-out point ahead of the
   cuboid. */
void func_L05_0032A0B0(u8 *moby, u8 *pvars, s32 spline, s32 cuboid) {
    s32 *points;
    f32 distance;
    s32 cuboid_offset;

    *(s32 *)(pvars + 0x168) = 0;
    qzero(pvars + 0x170);
    *(s32 *)(pvars + 0x160) = spline;
    points = D_L05_0021ED80[spline];
    if (func_0038CF00(moby + 0x10, points + 4) < 0.01f) {
        *(s32 *)(pvars + 0x164) = 0;
        *(vu0_q *)(pvars + 0x180) = *(vu0_q *)(points + 4);
        *(f32 *)(pvars + 0x18C) = -1.0f;
    } else {
        *(f32 *)(pvars + 0x164) = -1.0f;
        *(vu0_q *)(pvars + 0x180) = *(vu0_q *)(moby + 0x10);
        *(f32 *)(pvars + 0x18C) = func_0038CF00(moby + 0x10, points + 4);
    }
    cuboid_offset = cuboid << 7;
    *(vu0_q *)(pvars + 0x190) = *(vu0_q *)((u8 *)(cuboid_offset + (s32)D_L05_001DFC80) + 0x30);
    distance = func_0038CF00(D_L05_001DFC80 + cuboid_offset + 0x30, (u8 *)points + points[0] * 16);
    {
        f32 lead_length = D_L05_001DC8BC;
        u8 *cuboid_data = D_L05_001DFC80 + cuboid_offset;
        *(f32 *)((u8 *)points + ((points[0] - 1) << 4) + 0x1C) = distance;
        func_0038CF68(pvars + 0x1A0, cuboid_data, lead_length);
    }
    vec_add_ab(pvars + 0x1A0, pvars + 0x1A0, (u8 *)(cuboid_offset + (s32)D_L05_001DFC80) + 0x30);
    distance = func_0038CF00(pvars + 0x1A0, D_L05_001DFC80 + cuboid_offset + 0x30);
    {
        f32 lead_length2 = D_L05_001DC8BC;
        *(f32 *)(pvars + 0x19C) = distance;
        *(f32 *)(pvars + 0x1AC) = lead_length2;
    }
}
/* localdecomp:end func_L05_0032A0B0 */

/* localdecomp:start func_L05_0032A238 */
/* Advances a path position (segment plus fraction) by a distance, using each segment's length,
   and stores the segment reached in out. Negative positions are on the lead-in segment, and out
   is -1 there. */
f32 func_L05_0032A238(u8 *pvars, s32 *points, s32 *segment, f32 position, f32 distance) {
    f32 remaining = 1.0f;
    f32 step;
    f32 d;
    f32 used;
    s32 i;

    while (remaining > 0.0f) {
        if (position < 0.0f) {
            *segment = -1;
            step = distance / *(f32 *)(pvars + 0x18C) * remaining;
            if (position + step >= 0.0f) {
                used = (0.0f - position) / step;
                *segment = 0;
                position = 0.0f;
                remaining -= used * remaining;
            } else {
                position += step;
                remaining = 0.0f;
            }
        } else {
            i = position;
            *segment = i;
            step = distance / *(f32 *)((u8 *)points + (i << 4) + 0x1C) * remaining;
            d = position + step - (f32)i;
            if (d >= 1.0f && i < points[0] - 1) {
                used = (step - (d - 1.0f)) / step;
                position += step * used;
                remaining -= used * remaining;
                *segment = position;
            } else {
                position += step;
                remaining = 0.0f;
            }
        }
    }
    return position;
}
/* localdecomp:end func_L05_0032A238 */

/* localdecomp:start func_L05_0032A360 */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V_32A;
extern void func_0038CDF8(f32 *, f32 *, f32 *, f32);
static __inline__ void copy_v4_32A(V_32A *d, V_32A *s) { *d = *s; }
/* Writes to dst the point at fraction t of a path segment, including the lead-in before the
   first point and the lead-out after the last. */
void func_L05_0032A360(u8 *pvars, u8 *path, s32 segment, f32 *dst, f32 t) {
    V_32A from;
    V_32A to;
    V_32A *points = (V_32A *)path;
    s32 count = *(s32 *)path;
    if (segment >= count) {
        from = *(V_32A *)(pvars + 0x190);
        to = *(V_32A *)(pvars + 0x1A0);
    } else if (segment == count - 2) {
        copy_v4_32A(&from, &points[segment + 1]); copy_v4_32A(&to, &points[segment + 2]);
    } else if (segment == count - 1) {
        from = points[segment + 1];
        to = *(V_32A *)(pvars + 0x190);
    } else {
        if (segment < 0) {
            from = *(V_32A *)(pvars + 0x180);
        } else {
            from = points[segment + 1];
        }
        to = points[segment + 2];
    }
    func_0038CDF8(dst, (f32 *)&from, (f32 *)&to, t);
}
/* localdecomp:end func_L05_0032A360 */
