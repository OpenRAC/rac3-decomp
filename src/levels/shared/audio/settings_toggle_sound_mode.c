#include "common.h"

/* localdecomp:start func_L39_005E5FA0 */
extern u8 D_001A5810[];
extern void func_L39_005F3548(s32, s32, s32);
extern void func_00193C60(s32);

/* On Left, Right or Cross, plays sound 4, flips the word at +8 of the player settings (probably
   the stereo/mono choice) and passes the result on to the sound driver's playback mode. */
void func_L39_005E5FA0(s32 buttons) {
    if (buttons & 0xA040) {
        s32 *settings;
        s32 is_off;
        ((s32 (*)(s32, s32, s32))func_L39_005F3548)(4, 0, 0);
        settings = (s32 *)D_001A5810;
        is_off = settings[2] == 0;
        settings[2] = is_off;
        func_00193C60(is_off == 0);
    }
}
/* localdecomp:end func_L39_005E5FA0 */

/* localdecomp:start func_L39_005E5FE8 */
typedef struct {
    s32 pad[3];
    s32 volume;
} S_48DA70;
extern u8 D_001A5810[];
extern void func_003A5348(s32 a0, s32 a1, s32 a2);
/* Lowers (Left) or raises (Right) the word at +0xC of the player settings, probably the music
   volume, by 30 within 0 to 1024, then plays sound 3. */
void func_L39_005E5FE8(s32 buttons) {
    s32 volume;
    if (buttons & 0x8000) {
        S_48DA70 *settings = &(*(S_48DA70 *)&D_001A5810);
        volume = settings->volume - 30;
        settings->volume = (volume < 0) ? 0 : volume;
    } else if (buttons & 0x2000) {
        S_48DA70 *settings = &(*(S_48DA70 *)&D_001A5810);
        volume = settings->volume + 30;
        settings->volume = (volume > 1024) ? 1024 : volume;
    }
    func_003A5348(3, 0, 0);
}
/* localdecomp:end func_L39_005E5FE8 */

/* localdecomp:start func_L39_005E6060 */
typedef struct {
    s32 pad[4];
    s32 volume;
} S_005E6060;
extern u8 D_001A5810[];
extern void func_L39_005F3548(s32, s32, s32);

/* Lowers (Left) or raises (Right) the word at +0x10 of the player settings, probably the effects
   volume, by 30 within 0 to 1024, then plays sound 3. */
void func_L39_005E6060(s32 buttons) {
    s32 volume;
    if (buttons & 0x8000) {
        S_005E6060 *settings = (S_005E6060 *)D_001A5810;
        volume = settings->volume - 30;
        settings->volume = (volume < 0) ? 0 : volume;
    } else if (buttons & 0x2000) {
        S_005E6060 *settings = (S_005E6060 *)D_001A5810;
        volume = settings->volume + 30;
        settings->volume = (volume > 1024) ? 1024 : volume;
    }
    func_L39_005F3548(3, 0, 0);
}
/* localdecomp:end func_L39_005E6060 */

/* localdecomp:start func_L39_005E60D8 */
extern u8 D_001A5810[];
extern void func_L39_005F3548(s32, s32, s32);
/* On Left, Right or Cross, plays sound 4 and flips the byte at +5 of the player settings. It
   returns no meaningful value. */
s32 func_L39_005E60D8(s32 buttons) {
    if (buttons & 0xA040) {
        u8 *settings;
        func_L39_005F3548(4, 0, 0);
        settings = D_001A5810;
        settings[5] = settings[5] == 0;
    }
}
/* localdecomp:end func_L39_005E60D8 */

/* localdecomp:start func_L39_005E6118 */
typedef struct {
    s32 v[4];
} S_005E6118;
extern s32 D_L39_0024C738 __attribute__((section(".sdata")));
extern s32 D_001D8434_sda;
extern s32 D_001D8430_sda;
extern s32 D_001D8370_sda;
extern s32 D_L39_0024C728[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024C728, 4");
extern s32 D_001D8438_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8438_sda, 4");
extern s32 func_L01_00517688(void);
extern u8 *func_L39_0061BF38(s32);

/* Returns the menu buttons pressed this frame on the current context's controller, with
   auto-repeat: while the same buttons stay held, those in the repeat mask are reported again
   after a first delay and then every repeat period. */
s32 func_L39_005E6118(void) {
    s32 context;
    u8 *hero;
    s32 held;
    s32 pressed;
    if (D_L39_0024C738 == 0) {
        s32 v = D_001D8434_sda;
        S_005E6118 initial_delays = { { v, v, v, v } };
        D_L39_0024C738 = 1;
        *(S_005E6118 *)D_L39_0024C728 = initial_delays;
    }
    context = func_L01_00517688();
    hero = func_L39_0061BF38(context);
    held = *(s32 *)(*(u8 **)(hero + 0x2534) + 0x1C0);
    pressed = *(s32 *)(*(u8 **)(hero + 0x2534) + 0x1C4);
    if (held != 0 && held == D_001D8438_sda[context]) {
        s32 frames_left = --D_L39_0024C728[context];
        if (frames_left == 0 || frames_left == 0xFF) {
            D_L39_0024C728[context] = D_001D8430_sda;
            pressed = *(s32 *)(*(u8 **)(hero + 0x2534) + 0x1C0) & D_001D8370_sda;
        }
    } else {
        D_L39_0024C728[context] = D_001D8434_sda;
    }
    D_001D8438_sda[context] = *(s32 *)(*(u8 **)(hero + 0x2534) + 0x1C0);
    return pressed;
}
/* localdecomp:end func_L39_005E6118 */
