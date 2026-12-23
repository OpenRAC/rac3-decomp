#include "common.h"

/* localdecomp:start func_L39_005E0FC8 */
typedef struct H_005E0FC8 {
    s16 a;
    s16 b;
} H_005E0FC8;

typedef struct G_005E0FC8 {
    s32 w0;
    s32 w4;
    u8 pad8[0x10];
    H_005E0FC8 x18[96];
    s16 h198[58];
    u8 *p20C;
    s32 *p210;
} G_005E0FC8;

extern u8 *D_00241640;
__asm__(".extern D_00241640, 16");
extern s32 *D_00241120;
extern G_005E0FC8 D_L39_00352940;
extern s32 D_001A5DF8[];
__asm__(".extern D_L39_0024C580, 16");
__asm__(".extern D_L39_0024C590, 16");
extern s32 D_L39_0024C580[2];
extern long D_L39_0024C590[2] __attribute__((section(".sdata")));
extern u8 D_L39_0024C5A0[] __attribute__((section(".sdata")));
extern u8 D_L39_0024C5A8[] __attribute__((section(".sdata")));
extern u8 D_L39_0024C5B0[] __attribute__((section(".sdata")));
extern u8 D_L39_00243978[];
extern u8 D_L39_00243980[];
extern u8 D_L39_00243990[];
extern u8 D_L39_002439A0[];
extern u8 D_L39_002439A8[];
extern u8 D_L39_002B5BF0[];

extern s32 func_L01_00517190(s32, s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_005170B8(s32, s32);
extern s32 func_L01_00516FD8(s32, void *);
extern s32 func_L01_00517688(void);
extern s32 func_00120048(u8 *, u8 *, ...);
extern void func_L39_005E0F00(s32, long);

/* Updates the multiplayer match HUD for the game mode (settings +0x180): mode 1 shows the two
   team scores (probably Capture the Flag), mode 0 two team health bars that flash when the value
   changes (probably Siege), and other modes the player's score against a limit. Every mode shows
   the remaining match time as minutes and seconds; the timer is shown only with three or more
   local players. */
void func_L39_005E0FC8(void)
{
    s32 mode;
    s32 context_index;
    s32 time_left;
    s32 elapsed;
    s32 minutes;
    s32 seconds;
    u8 *score_text;
    s32 score_limit;
    s32 score;
    f32 fraction_team1;
    f32 fraction_team0;

    mode = *(s32 *)(D_00241640 + 0x180);
    if (mode == 1) {
        G_005E0FC8 *match = &D_L39_00352940;

        func_L01_00517190(0x3000F, 0xED5B);
        func_L01_00516470(0x30012, 0.83f, 0.08f);
        func_L01_00516470(0x30013, 0.74f, 0.08f);
        func_L01_00516470(0x30014, 0.825f, 0.062f);
        func_L01_00516470(0x30015, 0.74f, 0.062f);
        func_L01_00517538(0x30012, 0.073f, 0.055f);
        func_L01_00517538(0x30013, 0.073f, 0.055f);
        func_L01_00517538(0x30014, 0.7f, 0.75f);
        func_L01_00517538(0x30015, 0.7f, 0.75f);
        func_L01_00516AA0(0x3000C, 1, 1);
        func_L01_00516AA0(0x30011, 1, 0);
        func_L01_00516AA0(0x30010, 1, 0);
        func_L01_00516AA0(0x30012, 1, 1);
        func_L01_00516AA0(0x30013, 1, 1);
        func_L01_00516AA0(0x30014, 1, 1);
        func_L01_00516AA0(0x30015, 1, 1);
        func_L01_00516AA0(0x30017, 1, 0);
        func_00120048(D_L39_0024C5A0, D_L39_00243978, match->p210[3]);
        func_00120048(D_L39_0024C5A8, D_L39_00243978, match->p210[2]);
    } else if (mode == 0) {
        G_005E0FC8 *match;

        func_L01_00517190(0x3000F, 0xED33);
        match = &D_L39_00352940;
        if (*(f32 *)(match->p20C + 0x128) != *(f32 *)(match->p20C + 0x148)) {
            D_L39_0024C580[0] = 0x3C;
        }
        if (*(f32 *)(match->p20C + 0x12C) != *(f32 *)(match->p20C + 0x14C)) {
            D_L39_0024C580[1] = 0x3C;
        }
        func_L39_005E0F00(0, 0x60FF0000);
        func_L39_005E0F00(1, 0x600000FF);
        fraction_team1 = *(f32 *)(match->p20C + 0x14C) / *(f32 *)(match->p20C + 0x10C);
        fraction_team0 = *(f32 *)(match->p20C + 0x148) / *(f32 *)(match->p20C + 0x108);
        func_L01_00517538(0x30011, fraction_team1 * 0.18f, 0.02f);
        func_L01_00517538(0x30010, fraction_team0 * 0.18f, 0.02f);
        func_L01_005170B8(0x30010, D_L39_0024C590[0]);
        func_L01_005170B8(0x30011, D_L39_0024C590[1]);
        func_L01_00516AA0(0x3000C, 1, 1);
        func_L01_00516AA0(0x30011, 1, 1);
        func_L01_00516AA0(0x30010, 1, 1);
        func_L01_00516AA0(0x30012, 1, 0);
        func_L01_00516AA0(0x30013, 1, 0);
        func_L01_00516AA0(0x30014, 1, 0);
        func_L01_00516AA0(0x30015, 1, 0);
        func_L01_00516AA0(0x30017, 1, 0);
    } else {
        G_005E0FC8 *match;

        func_L01_00517190(0x3000F, 0xED3B);
        func_L01_00516AA0(0x3000C, 1, 1);
        func_L01_00516AA0(0x30011, 1, 0);
        func_L01_00516AA0(0x30010, 1, 0);
        func_L01_00516AA0(0x30012, 1, 0);
        func_L01_00516AA0(0x30013, 1, 0);
        func_L01_00516AA0(0x30014, 1, 0);
        func_L01_00516AA0(0x30015, 1, 0);
        func_L01_00516AA0(0x30017, 1, 1);
        context_index = func_L01_00517688();
        match = &D_L39_00352940;
        score = match->x18[context_index].a - match->h198[context_index];
        score_text = D_L39_002B5BF0 + context_index * 16;
        score_limit = *(s8 *)(D_00241640 + 0x197);
        func_00120048(score_text, D_L39_00243980, score, score_limit);
        func_L01_00516470(0x30017, 0.78f, 0.06f);
        func_L01_00517538(0x30017, 0.6f, 0.7f);
        func_L01_00516FD8(0x30017, score_text);
    }
    if (*D_00241120 < 3) {
        func_L01_00516AA0(0x3000C, 1, 0);
    }
    elapsed = D_001A5DF8[0] - D_L39_00352940.w4;
    time_left = D_L39_00352940.w0 - elapsed;
    if (time_left < 0) {
        time_left = 0;
    }
    minutes = time_left / 60000;
    seconds = time_left % 60000 / 1000;
    func_00120048(D_L39_0024C5B0, D_L39_00243990, minutes < 10 ? D_L39_002439A0 : D_L39_002439A8, minutes, seconds < 10 ? D_L39_002439A0 : D_L39_002439A8, seconds);
    func_L01_00516FD8(0x30016, D_L39_0024C5B0);
    func_L01_00516470(0x30016, 0.77f, 0.12f);
    func_L01_00517538(0x30016, 0.55f, 0.7f);
    if (*D_00241120 >= 3) {
        if (D_L39_00352940.w0 != -1) {
            func_L01_00516AA0(0x30016, 1, 1);
        } else {
            func_L01_00516AA0(0x30016, 1, 0);
        }
    } else {
        func_L01_00516AA0(0x30016, 1, 0);
        func_L01_00516AA0(0x30017, 1, 0);
    }
}
/* localdecomp:end func_L39_005E0FC8 */
