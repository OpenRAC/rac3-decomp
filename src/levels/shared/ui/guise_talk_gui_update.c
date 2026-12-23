#include "common.h"

typedef struct {
    u8 p0[4];
    s32 buttons[16];
    s32 starts[16];
    s32 durations[16];
    u8 p1[0x188 - 0xC4];
} Rec188;

/* localdecomp:start func_L22_003B8100 */
/* PAL port of the NTSC-U match src/us/levels/func_L22_003B6840.c */
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_00381FF0(s32);
extern void func_L22_003B7A70(s32);

/* Shows and hides the conversation GUI elements to suit the creature's current state and puts
   that state's text into the wrapped text buffer. */
void func_L22_003B8100(u8 *moby) {
    u8 *pvars;
    s32 i;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0x14 || moby[0x20] == 0x12 || moby[0x20] == 0x13) {
        func_L01_00516AA0(0x120094, 1, 0);
        func_L22_003B7A70(func_00381FF0(0x15F3));
    } else if (moby[0x20] == 0x15) {
        func_L01_00516AA0(0x12008E, 1, 0);
        func_L01_00516AA0(0x12008D, 1, 0);
        for (i = 0; i < 0x10; i++) {
            func_L01_00516AA0(0x120044 + i, 1, 0);
            func_L01_00516AA0(0x120055 + i, 1, 0);
            func_L01_00516AA0(0x120066 + i, 1, 0);
            func_L01_00516AA0(0x120077 + i, 1, 0);
            func_L01_00516AA0(0x120000 + i, 1, 0);
            func_L01_00516AA0(0x120011 + i, 1, 0);
            func_L01_00516AA0(0x120022 + i, 1, 0);
            func_L01_00516AA0(0x120033 + i, 1, 0);
        }
        func_L01_00516AA0(0x120094, 1, 1);
    } else if (moby[0x20] == 0x17 || moby[0x20] == 0x1A) {
        func_L01_00516AA0(0x12008E, 1, 1);
        func_L01_00516AA0(0x12008D, 1, 0);
        func_L22_003B7A70(func_00381FF0(*(s32 *)(pvars + 0x4AC)));
    } else if (moby[0x20] == 0x16) {
        func_L01_00516AA0(0x12008E, 1, 0);
        func_L01_00516AA0(0x12008D, 1, 1);
        if (*(u16 *)(moby + 0x96) >= 26) {
            func_L01_00516AA0(0x120094, 1, 0);
        }
        func_L22_003B7A70(func_00381FF0(*(s32 *)(pvars + 0x4AC)));
    } else if (moby[0x20] == 0x18 || moby[0x20] == 0x19) {
        func_L01_00516AA0(0x120094, 1, 0);
        func_L22_003B7A70(func_00381FF0(*(s32 *)(pvars + 0x4AC)));
    }
}
/* localdecomp:end func_L22_003B8100 */

/* localdecomp:start func_L22_003B83A0 */
/* PAL port of the NTSC-U match src/us/levels/func_L22_003B6AE0.c */


extern void func_L01_00436660(void *, s32, s32);
extern void func_L01_00448248(void *, s32, s32);
extern void func_L22_003B7C20(s32, s32, s32, f32, f32, f32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern u8 D_L22_002A21B0[];
extern Rec188 D_L22_002BA430[];
extern s32 D_L22_001E1FB8;
__asm__(".extern D_L22_001E1FB8, 16");
extern s32 D_L22_001E1FC0[2];
__asm__(".extern D_L22_001E1FC0, 64");
extern s32 D_L22_001E2000[2];
__asm__(".extern D_L22_001E2000, 64");
extern s32 D_L22_001E2040[2];
__asm__(".extern D_L22_001E2040, 64");
extern s32 D_L22_001E2080;
__asm__(".extern D_L22_001E2080, 16");
extern s32 D_L22_001E2084;
__asm__(".extern D_L22_001E2084, 16");
extern f32 D_L22_001DE4F0;
__asm__(".extern D_L22_001DE4F0, 4");
extern f32 D_L22_001DE4F4;
__asm__(".extern D_L22_001DE4F4, 4");

/* Per-frame drawing of the conversation: prints the current text and, during the phrase states,
   places the pattern notes and the player's notes on the time-line (225 frames span the screen).
   For notes without a duration, the player's recorded start and end are nudged towards the
   pattern's start. */
void func_L22_003B83A0(u8 *moby) {
    u8 *pvars;
    Rec188 *phrase;
    s32 i;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0x16 || moby[0x20] == 0x17 || moby[0x20] == 0x1A || moby[0x20] == 0x14 || moby[0x20] == 0x19) {
        func_L01_00436660(D_L22_002A21B0, 2, 0);
    }
    if (moby[0x20] == 0x18 && *(u16 *)(moby + 0x96) >= 100) {
        func_L01_00436660(D_L22_002A21B0, 2, 0);
    }
    if (moby[0x20] == 0x15 || moby[0x20] == 0x16 || moby[0x20] == 0x1A || moby[0x20] == 0x17) {
        phrase = &D_L22_002BA430[*(s32 *)(pvars + (*(s32 *)(pvars + 0x498) << 2) + 0x4C0)];
        for (i = 0; phrase->buttons[i] > 0; i++) {
            if (phrase->durations[i] == 0 && D_L22_001E2084 < 0 && D_L22_001E1FB8 >= i && (D_L22_001E2080 == 0 || i < D_L22_001E1FB8)) {
                func_L01_00448248(&D_L22_001E1FC0[i], phrase->starts[i], 1);
                func_L01_00448248(&D_L22_001E2000[i], phrase->starts[i], 1);
            }
            func_L22_003B7C20(i + 0x120044, phrase->buttons[i], i == D_L22_001E2084,
                              (f32)(phrase->starts[i] - *(s32 *)(pvars + 0x49C)) / 225.0f + 0.5f,
                              (f32)(phrase->starts[i] + phrase->durations[i] - *(s32 *)(pvars + 0x49C)) / 225.0f + 0.5f, D_L22_001DE4F4);
            if (D_L22_001E1FB8 >= i) {
                func_L22_003B7C20(i + 0x120000, D_L22_001E2040[i], i == D_L22_001E2084,
                                  (f32)(D_L22_001E1FC0[i] - *(s32 *)(pvars + 0x49C)) / 225.0f + 0.5f,
                                  (f32)(D_L22_001E2000[i] - *(s32 *)(pvars + 0x49C)) / 225.0f + 0.5f, D_L22_001DE4F0);
            } else {
                func_L01_00516AA0(i + 0x120000, 1, 0);
                func_L01_00516AA0(i + 0x120011, 1, 0);
                func_L01_00516AA0(i + 0x120022, 1, 0);
                func_L01_00516AA0(i + 0x120033, 1, 0);
            }
        }
    }
}
/* localdecomp:end func_L22_003B83A0 */
