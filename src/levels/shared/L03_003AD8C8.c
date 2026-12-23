#include "common.h"

typedef struct { u8 p0[0x34]; u16 h34; } M_3ABF90;
typedef struct { u8 p0[0x2C]; s32 w2C; u8 p30[0x20]; s32 w50; s32 w54; } S_3AC2C8;
typedef struct { u8 p0[0x68]; S_3AC2C8 *w68; } M_3AC2C8;

/* localdecomp:start func_L03_003AD8C8 */
extern void func_003C6F90(M_3ABF90 *, s32, s32, s32, s32);
__asm__(".extern D_L03_001DE720, 8");
extern s32 D_L03_001DE720[2];

/* Shows the moby (clears bit 0x80 of its flags) and tints it with the entry of the color table
   D_L03_001DE720 for the given round. */
void func_L03_003AD8C8(M_3ABF90 *moby, s32 round_index) {
    moby->h34 &= ~0x80;
    func_003C6F90(moby, D_L03_001DE720[round_index], 14, 14, 14);
}
/* localdecomp:end func_L03_003AD8C8 */

/* localdecomp:start func_L03_003AD910 */
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern void func_L03_003B5EF8(void *, s32, s32, f32);
extern void *func_L03_003B6CB8(void *, s32, f32);

/* Spawns a wave of count things on distinct random lanes of the ring: each is a pickup with
   probability pickup_percent, a hazard with probability hazard_percent (which assist may turn
   into a pickup), otherwise a blocker. Returns count. */
s32 func_L03_003AD910(u8 *moby, s32 count, s32 pickup_percent, s32 hazard_percent) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 *speed = (f32 *)(vars + (*(s32 *)(vars + 0x2C) * 32 + 0x1F0));
    s32 used_lanes = 0;
    s32 i;
    for (i = 0; i < count; i++) {
        s32 joint = func_00382468(8) * 4;
        s32 kind;
        while ((used_lanes >> joint) & 1) {
            if (joint < 28) {
                joint += 4;
            } else if (joint == 28) {
                joint = 0;
            }
        }
        used_lanes |= 1 << joint;
        kind = func_00382498(0, 100);
        if (kind < pickup_percent) {
            kind = 1;
        } else if (kind < pickup_percent + hazard_percent) {
            kind = 0;
        } else {
            kind = 2;
        }
        if (kind < 2u) {
            if (kind == 0 && *(s32 *)(vars + 0x838) == 1) {
                if (*(s32 *)(vars + 0x834) >= func_00382498(0, 100)) {
                    kind = 1;
                }
            }
            func_L03_003B5EF8(moby, joint, kind, *speed);
        } else {
            func_L03_003B6CB8(moby, joint, *speed);
        }
    }
    return count;
}
/* localdecomp:end func_L03_003AD910 */

/* localdecomp:start func_L03_003ADA98 */
extern void func_L01_00456230(void *, s32);
extern void func_L03_004330B8(s32, s32);
extern u8 *D_L03_001DF99C;

/* Sets the triggered flag on the moby and on the two mobys named in its pvars (+8, +0xC), and
   calls func_L03_004330B8 on its group, if it has one. */
void func_L03_003ADA98(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 *linked;
    s32 i;
    s32 index;
    func_L01_00456230(moby, 1);
    linked = (s32 *)(vars + 8);
    for (i = 0; i < 2; i++) {
        index = linked[i];
        if (index != -1) {
            func_L01_00456230(D_L03_001DF99C + (index << 8), 1);
        }
        if (moby[0x21] != 0xFF) {
            func_L03_004330B8(moby[0x21], 1);
        }
    }
}
/* localdecomp:end func_L03_003ADA98 */

/* localdecomp:start func_L03_003ADB38 */
extern void func_L03_003AE810(u8 *);
/* Counts one hit towards the current round, capped at the number the round needs, and refreshes
   the hit counter text. */
void func_L03_003ADB38(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    s32 hits = *(s32 *)(vars + 80) + 1;
    s32 hits_needed;
    *(s32 *)(vars + 80) = hits;
    hits_needed = vars[*(s32 *)(vars + 44) * 32 + 522];
    if (hits_needed < hits) {
        *(s32 *)(vars + 80) = hits_needed;
    }
    func_L03_003AE810(moby);
}
/* localdecomp:end func_L03_003ADB38 */

/* localdecomp:start func_L03_003ADB80 */
/* Resets the aim: if the ring (class 0x1C01) is alive, sets its target angle to 0 and the aimed
   lane joint back to 0x20. */
void func_L03_003ADB80(unsigned char *moby) {
    int *vars = *(int **)(moby + 0x68);
    unsigned char *ring = (unsigned char *)vars[0];
    if (ring != 0) {
        if (*(short *)(ring + 0xAA) == 0x1C01) {
            if (ring[0x20] != 0xFE) {
                if (ring[0x20] != 0xFD) {
                    int *ring_vars = *(int **)(ring + 0x68);
                    vars[1] = 0x20;
                    *ring_vars = 0;
                }
            }
        }
    }
}
/* localdecomp:end func_L03_003ADB80 */

/* localdecomp:start func_L03_003ADBC8 */
extern void func_L03_003AE810(u8 *);
extern void func_L03_003ADB80(u8 *);
/* Restarts the current round: zeroes the hit count and round timer, refreshes the hit counter
   and resets the aim. */
void func_L03_003ADBC8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    *(s32 *)(vars + 84) = 0;
    *(s32 *)(vars + 80) = 0;
    ((void (*)(void))func_L03_003AE810)();
    func_L03_003ADB80(moby);
}
/* localdecomp:end func_L03_003ADBC8 */

/* localdecomp:start func_L03_003ADC00 */
extern void func_L03_003ADB80(u8 *);
extern void func_L03_003AE810(u8 *);
extern void func_L03_003AE880(M_3AC2C8 *);

/* Restarts the whole game: zeroes the round, hit count and round timer, refreshes both counters
   and resets the aim. */
void func_L03_003ADC00(M_3AC2C8 *moby) {
    S_3AC2C8 *vars = moby->w68;
    vars->w54 = 0;
    vars->w50 = 0;
    vars->w2C = 0;
    func_L03_003AE880(moby);
    ((void (*)(M_3AC2C8 *))func_L03_003AE810)(moby);
    ((void (*)(M_3AC2C8 *))func_L03_003ADB80)(moby);
}
/* localdecomp:end func_L03_003ADC00 */

/* localdecomp:start func_L03_003ADC48 */
extern u8 *D_L03_001DF9A0;
extern u8 *D_L03_001DF9A4;

/* Freezes every live projectile (classes 0x1C04 and 0x1C06) by putting it in state 1, and adds 3
   to the kind of each 0x1C04. */
void func_L03_003ADC48(void) {
    u8 *moby;
    for (moby = D_L03_001DF9A0; moby <= D_L03_001DF9A4; moby += 0x100) {
        if (moby != 0 && moby[0x20] != 0xFE && moby[0x20] != 0xFF) {
            s32 class_id = *(s16 *)(moby + 0xAA);
            if (class_id == 0x1C04 || class_id == 0x1C06) {
                moby[0x20] = 1;
                if (class_id == 0x1C04) {
                    *(s32 *)(*(u8 **)(moby + 0x68) + 0x24) += 3;
                }
            }
        }
    }
}
/* localdecomp:end func_L03_003ADC48 */

/* localdecomp:start func_L03_003ADCD8 */
extern u8 *D_L03_001DF9A0;
extern u8 *D_L03_001DF9A4;
extern f32 D_L03_001DF2D0;
extern void func_L03_003AE558(s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Pauses the game: hides the projectiles, dims the view, shows the pause prompt and puts the
   controller in state 18. */
void func_L03_003ADCD8(u8 *moby) {
    u8 *other;
    for (other = D_L03_001DF9A0; other <= D_L03_001DF9A4; other += 0x100) {
        if (other != 0 && other[0x20] != 0xFE && other[0x20] != 0xFF) {
            s32 class_id = *(s16 *)(other + 0xAA);
            if (class_id == 0x1C04 || class_id == 0x1C06) {
                other[0x31] = 0;
                *(u16 *)(other + 0x34) |= 1;
            }
        }
    }
    D_L03_001DF2D0 = 0.5f;
    func_L03_003AE558(1);
    func_L01_004450F0(moby, 0x12, -1);
}
/* localdecomp:end func_L03_003ADCD8 */

/* localdecomp:start func_L03_003ADDA0 */
extern u8 *D_L03_001DF9A0;
extern u8 *D_L03_001DF9A4;
extern f32 D_L03_001DF2D0;
extern void func_L03_003AE558(s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Resumes from pause: shows the projectiles again, except the 0x1C04 kinds 0, 3 and 6 that have
   no visible model, removes the dimming and pause prompt and returns to state 4. */
void func_L03_003ADDA0(u8 *moby) {
    u8 *other;
    s32 kind;
    for (other = D_L03_001DF9A0; other <= D_L03_001DF9A4; other += 0x100) {
        if (other != 0 && other[0x20] != 0xFE && other[0x20] != 0xFF) {
            s32 class_id = *(s16 *)(other + 0xAA);
            if (class_id == 0x1C04 || class_id == 0x1C06) {
                if (class_id == 0x1C06) {
                    other[0x31] = 1;
                    *(u16 *)(other + 0x34) &= ~1;
                } else if (class_id == 0x1C04) {
                    kind = *(s32 *)(*(u8 **)(other + 0x68) + 0x24);
                    if (kind != 0 && kind != 3 && kind != 6) {
                        other[0x31] = 1;
                        *(u16 *)(other + 0x34) &= ~1;
                    }
                }
            }
        }
    }
    D_L03_001DF2D0 = 0.0f;
    func_L03_003AE558(0);
    func_L01_004450F0(moby, 4, -1);
}
/* localdecomp:end func_L03_003ADDA0 */

/* localdecomp:start func_L03_003ADE98 */
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L03_0043F5D0(s32, s32, f32);

/* Advances the pulse angle by 7.2 degrees and tints the ring and the cover with a color pulsing
   between the two given. */
void func_L03_003ADE98(u8 *moby, s32 color_a, s32 color_b) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 phase = func_0038DAB8(*(f32 *)(vars + 0x10), 0.12566371f);
    *(f32 *)(vars + 0x10) = phase;
    func_003C6F90(*(M_3ABF90 **)vars, func_L03_0043F5D0(color_a, color_b, phase), 14, 14, 14);
    func_003C6F90(*(M_3ABF90 **)(vars + 0x30), func_L03_0043F5D0(color_a, color_b, *(f32 *)(vars + 0x10)), 14, 14, 14);
}
/* localdecomp:end func_L03_003ADE98 */

/* localdecomp:start func_L03_003ADF38 */
__asm__(".extern D_L03_001DE5C0, 4");
extern s32 D_L03_001DE5C0;

/* Counts a shot that hit a blocker (class 0x1C06); three of them bring up a hint. */
void func_L03_003ADF38(void) {
    D_L03_001DE5C0++;
}
/* localdecomp:end func_L03_003ADF38 */

/* localdecomp:start func_L03_003ADF48 */
__asm__(".extern D_L03_001DE5C4, 4");
extern s32 D_L03_001DE5C4;

/* Counts a shot that destroyed a pickup; three of them bring up a hint. */
void func_L03_003ADF48(void) {
    D_L03_001DE5C4++;
}
/* localdecomp:end func_L03_003ADF48 */

/* localdecomp:start func_L03_003ADF58 */
extern void func_L03_00503EB8(s32);
extern s32 func_003B5060(s32);
extern s32 func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E9358(s32, char *, s32, f32, f32, f32, f32, f32);
extern s32 func_003E8630(s32, s32);
extern s32 func_003E8348(s32, s32);
extern char *func_00381FF0(s32);
extern s32 func_0011B2E8(char *, char *, ...);
extern void func_L03_003AE810(u8 *);
extern void func_L03_003AE880(M_3AC2C8 *);
extern void func_L03_003AE4C0(s32);
extern void func_L03_003AE558(s32);
__asm__(".extern D_L03_001DE738, 4");
extern f32 D_L03_001DE738;
extern f32 D_L03_001DE73C;
__asm__(".extern D_L03_001DE740, 4");
extern f32 D_L03_001DE740;
extern f32 D_L03_001DE744;
__asm__(".extern D_L03_001DE748, 4");
extern f32 D_L03_001DE748;
extern f32 D_L03_001DE74C;
__asm__(".extern D_L03_001DE750, 4");
extern f32 D_L03_001DE750;
extern f32 D_L03_001DE754;
__asm__(".extern D_L03_001DE758, 4");
extern f32 D_L03_001DE758;
extern f32 D_L03_001DE75C;
__asm__(".extern D_L03_001DE760, 4");
extern f32 D_L03_001DE760;
extern f32 D_L03_001DE764;
__asm__(".extern D_L03_001DE768, 4");
extern f32 D_L03_001DE768;
extern f32 D_L03_001DE76C;
__asm__(".extern D_L03_001DE778, 4");
extern f32 D_L03_001DE778;
extern f32 D_L03_001DE77C;
__asm__(".extern D_L03_001DE780, 4");
extern f32 D_L03_001DE780;
extern f32 D_L03_001DE784;
__asm__(".extern D_L03_001DE788, 4");
extern f32 D_L03_001DE788;
extern f32 D_L03_001DE78C;
__asm__(".extern D_L03_001DE790, 4");
extern f32 D_L03_001DE790;
extern f32 D_L03_001DE794;
__asm__(".extern D_L03_001DE798, 4");
extern f32 D_L03_001DE798;
extern f32 D_L03_001DE79C;
__asm__(".extern D_L03_001DE7A4, 4");
extern f32 D_L03_001DE7A4;
extern char D_L03_001DE7A8[];
__asm__(".extern D_L03_001E1BD0, 8");
extern char D_L03_001E1BD0[] __attribute__((section(".sdata")));
extern char D_L03_001E1C10[] __attribute__((section(".sdata")));
extern char D_L03_001E1C50[] __attribute__((section(".sdata")));
extern char D_L03_001E1C90[] __attribute__((section(".sdata")));
extern char D_L03_001E1CD0[] __attribute__((section(".sdata")));
extern char D_L03_001E1D10[] __attribute__((section(".sdata")));
extern char D_L03_001E1D50[] __attribute__((section(".sdata")));

/* Builds the minigame's HUD under element 0x4A0000: the icons, the text labels, the hit and
   round counters and the hidden fail and pause prompts. */
void func_L03_003ADF58(u8 *moby) {
    func_L03_00503EB8(1);
    func_003B5060(0x4A0000);
    func_003E8EF0(0x4A0002, 127, 0x331465B7, D_L03_001DE738, D_L03_001DE73C, -1.0f, 1.0f, 0.32f);
    func_003E8630(0x4A0000, 0x4A0002);
    func_003E8EF0(0x4A0001, 126, 0x332299DE, D_L03_001DE738, D_L03_001DE73C, -1.0f, 1.0f, 0.32f);
    func_003E8630(0x4A0000, 0x4A0001);
    func_003E8EF0(0x4A0004, 127, 0x331465B7, D_L03_001DE740, D_L03_001DE744, 1.0f, 1.0f, 0.32f);
    func_003E8630(0x4A0000, 0x4A0004);
    func_003E8EF0(0x4A0003, 126, 0x332299DE, D_L03_001DE740, D_L03_001DE744, 1.0f, 1.0f, 0.32f);
    func_003E8630(0x4A0000, 0x4A0003);
    func_0011B2E8(D_L03_001E1BD0, D_L03_001DE7A8, func_00381FF0(0x10AC));
    func_003E9358(0x4A0005, D_L03_001E1BD0, 0x8066CCFF, D_L03_001DE748, D_L03_001DE74C, 0.5f, 1.0f, D_L03_001DE7A4);
    func_003E8630(0x4A0000, 0x4A0005);
    func_0011B2E8(D_L03_001E1C10, D_L03_001DE7A8, func_00381FF0(0x10AB));
    func_003E9358(0x4A0006, D_L03_001E1C10, 0x8066CCFF, D_L03_001DE750, D_L03_001DE754, 0.5f, 1.0f, D_L03_001DE7A4);
    func_003E8630(0x4A0000, 0x4A0006);
    func_L03_003AE810(moby);
    func_003E9358(0x4A0007, D_L03_001E1C50, 0x8066CCFF, D_L03_001DE758, D_L03_001DE75C, 0.5f, 1.0f, D_L03_001DE7A4);
    func_003E8630(0x4A0000, 0x4A0007);
    func_L03_003AE880((M_3AC2C8 *)moby);
    func_003E9358(0x4A0008, D_L03_001E1C90, 0x8066CCFF, D_L03_001DE760, D_L03_001DE764, 0.5f, 1.0f, D_L03_001DE7A4);
    func_003E8630(0x4A0000, 0x4A0008);
    func_0011B2E8(D_L03_001E1CD0, D_L03_001DE7A8, func_00381FF0(0x10AA));
    func_003E9358(0x4A0009, D_L03_001E1CD0, 0x8066CCFF, D_L03_001DE768, D_L03_001DE76C, 0.5f, 1.0f, D_L03_001DE7A4);
    func_003E8630(0x4A0000, 0x4A0009);
    func_003E8EF0(0x4A000A, 14, 0x331465B7, D_L03_001DE778, D_L03_001DE77C, -1.0f, 1.0f, 0.1f);
    func_003E8630(0x4A0000, 0x4A000A);
    func_003E8EF0(0x4A000B, 15, 0x332299DE, D_L03_001DE780, D_L03_001DE784, -1.0f, 1.0f, 0.1f);
    func_003E8630(0x4A0000, 0x4A000B);
    func_0011B2E8(D_L03_001E1D10, D_L03_001DE7A8, func_00381FF0(0x8DE));
    func_003E9358(0x4A000C, D_L03_001E1D10, 0x8066CCFF, D_L03_001DE788, D_L03_001DE78C, 0.5f, 1.0f, D_L03_001DE7A4);
    func_003E8630(0x4A0000, 0x4A000C);
    func_L03_003AE4C0(0);
    func_003E8EF0(0x4A000F, 14, 0x331465B7, D_L03_001DE790, D_L03_001DE794, -1.0f, 1.0f, 0.1f);
    func_003E8630(0x4A0000, 0x4A000F);
    func_003E8EF0(0x4A0010, 15, 0x332299DE, D_L03_001DE790, D_L03_001DE794, -1.0f, 1.0f, 0.1f);
    func_003E8630(0x4A0000, 0x4A0010);
    func_0011B2E8(D_L03_001E1D50, D_L03_001DE7A8, func_00381FF0(0x15E8));
    func_003E9358(0x4A000E, D_L03_001E1D50, 0x8066CCFF, D_L03_001DE798, D_L03_001DE79C, 0.5f, 1.0f, D_L03_001DE7A4);
    func_003E8630(0x4A0000, 0x4A000E);
    func_L03_003AE558(0);
    func_003E8348(0, 0x4A0000);
}
/* localdecomp:end func_L03_003ADF58 */

/* localdecomp:start func_L03_003AE480 */
extern void func_L01_00516AA0(s32, s32, s32);

/* Shows or hides the whole minigame HUD. */
void func_L03_003AE480(s32 show) {
    if (show) {
        func_L01_00516AA0(0x4A0000, 1, 1);
    } else {
        func_L01_00516AA0(0x4A0000, 1, 0);
    }
}
/* localdecomp:end func_L03_003AE480 */

/* localdecomp:start func_L03_003AE4C0 */
extern void func_L01_00516AA0(s32, s32, s32);

/* Shows or hides the three elements of the fail prompt. */
void func_L03_003AE4C0(s32 show) {
    if (show) {
        func_L01_00516AA0(0x4A000A, 1, 1);
        func_L01_00516AA0(0x4A000B, 1, 1);
        func_L01_00516AA0(0x4A000C, 1, 1);
    } else {
        func_L01_00516AA0(0x4A000A, 1, 0);
        func_L01_00516AA0(0x4A000B, 1, 0);
        func_L01_00516AA0(0x4A000C, 1, 0);
    }
}
/* localdecomp:end func_L03_003AE4C0 */

/* localdecomp:start func_L03_003AE558 */
extern void func_L01_00516AA0(s32, s32, s32);

/* Shows or hides the three elements of the pause prompt. */
void func_L03_003AE558(s32 show) {
    if (show) {
        func_L01_00516AA0(0x4A000F, 1, 1);
        func_L01_00516AA0(0x4A0010, 1, 1);
        func_L01_00516AA0(0x4A000E, 1, 1);
    } else {
        func_L01_00516AA0(0x4A000F, 1, 0);
        func_L01_00516AA0(0x4A0010, 1, 0);
        func_L01_00516AA0(0x4A000E, 1, 0);
    }
}
/* localdecomp:end func_L03_003AE558 */

/* localdecomp:start func_L03_003AE5F0 */
extern void func_L01_00516AA0_003AE5F0(s32, s32, s32);

/* With a nonzero argument, shows the three prompt elements 0x4A000A to 0x4A000C and hides HUD
   elements 1 to 9; with 0 does the reverse. */
void func_L03_003AE5F0(s32 show_prompt) {
    if (show_prompt) {
        func_L01_00516AA0_003AE5F0(0x4A000A, 1, 1);
        func_L01_00516AA0_003AE5F0(0x4A000B, 1, 1);
        func_L01_00516AA0_003AE5F0(0x4A000C, 1, 1);
        func_L01_00516AA0_003AE5F0(0x4A0001, 1, 0);
        func_L01_00516AA0_003AE5F0(0x4A0002, 1, 0);
        func_L01_00516AA0_003AE5F0(0x4A0003, 1, 0);
        func_L01_00516AA0_003AE5F0(0x4A0004, 1, 0);
        func_L01_00516AA0_003AE5F0(0x4A0005, 1, 0);
        func_L01_00516AA0_003AE5F0(0x4A0006, 1, 0);
        func_L01_00516AA0_003AE5F0(0x4A0007, 1, 0);
        func_L01_00516AA0_003AE5F0(0x4A0008, 1, 0);
        func_L01_00516AA0_003AE5F0(0x4A0009, 1, 0);
    } else {
        func_L01_00516AA0_003AE5F0(0x4A000A, 1, 0);
        func_L01_00516AA0_003AE5F0(0x4A000B, 1, 0);
        func_L01_00516AA0_003AE5F0(0x4A000C, 1, 0);
        func_L01_00516AA0_003AE5F0(0x4A0001, 1, 1);
        func_L01_00516AA0_003AE5F0(0x4A0002, 1, 1);
        func_L01_00516AA0_003AE5F0(0x4A0003, 1, 1);
        func_L01_00516AA0_003AE5F0(0x4A0004, 1, 1);
        func_L01_00516AA0_003AE5F0(0x4A0005, 1, 1);
        func_L01_00516AA0_003AE5F0(0x4A0006, 1, 1);
        func_L01_00516AA0_003AE5F0(0x4A0007, 1, 1);
        func_L01_00516AA0_003AE5F0(0x4A0008, 1, 1);
        func_L01_00516AA0_003AE5F0(0x4A0009, 1, 1);
    }
}
/* localdecomp:end func_L03_003AE5F0 */
