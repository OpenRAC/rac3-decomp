#include "common.h"

typedef struct { u8 pad[4]; s16 f4; u8 pad6[0x76 - 6]; s16 f76; u8 pad78[0x98 - 0x78]; s16 f98; u8 pad9A[4]; s16 f9E; } S_001CCFD0_003AFF18;

/* declared by functions of L03_003AFC08.c, which this file was cut from */
extern int D_001DE858_sda;

/* localdecomp:start func_L03_003B0810 */
typedef struct { char pad0[0x128]; int f128; int f12C; char pad130[0x190-0x130]; int f190[4]; int a1A0[1]; char p1A4[0x1E0-0x1A4]; int a1E0[1]; char p1E4[0x220-0x1E4]; int a220[1]; char p224[0x2A0-0x224]; int a2A0[1]; char p2A4[0x310-0x2A4]; int a310[1]; char p314[0x360-0x314]; int a360[1]; } S_003B0810;
typedef struct { char pad0[0x68]; S_003B0810 *p; } A_003B0810;
extern s32 D_001DE858_sda;
__asm__(".extern D_001DE858_sda, 4");
extern s32 D_001DE830_sda[1];
__asm__(".extern D_001DE830_sda, 4");
extern s32 D_001DE840_sda[1];
__asm__(".extern D_001DE840_sda, 4");
extern u32 D_L03_001E1D90;
extern s32 D_L03_002BE328[][6];
extern s32 D_L03_002BA568[][6];
extern s32 D_L03_002BA4F0[][5];
extern s32 D_L03_002A2430[][30];
extern s32 D_L03_001DE860[][2] __attribute__((section(".sdata")));
extern s32 D_L03_001DE864[][2] __attribute__((section(".sdata")));
extern s32 D_L03_001DE890[][2] __attribute__((section(".sdata")));
extern s32 D_L03_001DE894[][2] __attribute__((section(".sdata")));
extern s32 D_L03_001DE8A0[][2] __attribute__((section(".sdata")));
extern s32 D_L03_001DE8A4[][2] __attribute__((section(".sdata")));
extern s32 D_L03_001DE8D0[][2] __attribute__((section(".sdata")));
extern s32 D_L03_001DE8D4[][2] __attribute__((section(".sdata")));
extern s32 D_L03_001DE900[][2] __attribute__((section(".sdata")));
extern s32 D_L03_001DE904[][2] __attribute__((section(".sdata")));
extern f32 func_003824E0(f32, f32);
extern s32 func_L03_003B0670();
extern s32 func_L03_003B06F0();

/* Chooses the next exchange: a speaker and a listener from the present characters, favoring
   those not used recently, and four unused lines for them. Stores the line ids at pvars+0x190
   and returns 1, or 0 if it found none. */
s32 func_L03_003B0810(A_003B0810 *moby) {
    S_003B0810 *pvars = moby->p;
    s32 main_count, i, n, speaker, listener, skip, t;
    s32 candidates[6];
    s32 picked[4];
    s32 replies[12];
    s32 reply_mask, lo, hi, A;
    s32 between_mains = 0;

    {
        s32 enabled = D_001DE858_sda;
        s32 pair = enabled & 2;
        main_count = (enabled & 1) + (pair > 0);
    }
    if (main_count == 1 && func_003824E0(0.0f, 1.0f) < 0.3f || main_count == 2 && func_003824E0(0.0f, 1.0f) < 0.6f) {
        if (main_count == 2) {
            speaker = D_L03_001E1D90 == 0;
        } else {
            speaker = 0 < (D_001DE858_sda & 2);
        }
        D_L03_001E1D90 = speaker;
        between_mains = 1;
    } else {
        n = 0;
        for (i = 0; i < 6; i++) {
            if ((D_001DE858_sda >> i) & 1) {
                candidates[n++] = i;
            }
        }
        skip = func_003824E0(0.0f, 1.0f) < 0.35f;
        speaker = func_L03_003B0670(D_001DE830_sda, 4, candidates, n, skip);
        if (speaker == 4) {
            if (func_003824E0(0.0f, 1.0f) < 0.35f) {
                speaker = func_L03_003B0670(D_001DE830_sda, 4, candidates, n, 0);
            }
        }
    }
    pvars->f128 = speaker;
    n = 0;
    for (i = 0; i < 6; i++) {
        if (D_L03_002BE328[speaker][i] >= 0 && ((D_001DE858_sda >> i) & 1)) {
            if (i >= 2 || func_003824E0(0.0f, 1.0f) < 0.7f) {
                candidates[n++] = i;
            }
        }
    }
    skip = func_003824E0(0.0f, 1.0f) < 0.6f;
    listener = func_L03_003B0670(D_001DE840_sda, 6, candidates, n, skip);
    if (listener == -1) return 0;
    pvars->f12C = listener;
    if (between_mains) {
        picked[0] = func_L03_003B06F0(D_L03_002A2430[speaker], 30, D_L03_002BE328[speaker][listener], D_L03_002BE328[speaker + 6][listener], 0);
    } else {
        picked[0] = D_L03_002BE328[speaker][listener];
    }
    if (picked[0] == -1) goto fail;
    lo = D_L03_001DE860[listener][0];
    hi = D_L03_001DE864[listener][0];
    t = 0;
    if (listener != 5 && func_003824E0(0.0f, 1.0f) < 0.25f) t = 1;
    picked[1] = func_L03_003B06F0(D_L03_002A2430[listener], 30, lo, hi, t);
    if (picked[1] == -1) goto fail;
    if (between_mains) {
        A = D_L03_001DE890[speaker][0];
        hi = D_L03_001DE894[speaker][0];
    } else {
        A = D_L03_001DE8D0[speaker][0];
        hi = D_L03_001DE8D4[speaker][0];
    }
    picked[2] = func_L03_003B06F0(D_L03_002A2430[speaker], 30, A, hi, 0);
    if (picked[2] == -1) goto fail;
    if (between_mains) {
        lo = D_L03_001DE8A0[listener][0];
        hi = D_L03_001DE8A4[listener][0];
        picked[3] = func_L03_003B06F0(D_L03_002A2430[listener], 30, lo, hi, 0);
    } else {
        reply_mask = D_L03_002BA568[speaker][picked[2] - A];
        lo = D_L03_001DE900[listener][0];
        hi = D_L03_001DE904[listener][0];
        n = 0;
        for (i = 0; i <= hi - lo; i++) {
            if (D_L03_002BA4F0[listener][i] & reply_mask) {
                replies[n++] = lo + i;
            }
        }
        picked[3] = func_L03_003B0670(D_L03_002A2430[listener], 30, replies, n, 0);
    }
    if (picked[3] == -1) {
    fail:
        return 0;
    }
    for (i = 0; i < 4; i++) {
        switch ((i & 1) ? pvars->f12C : pvars->f128) {
        case 0: pvars->f190[i] = pvars->a220[picked[i]]; break;
        case 1: pvars->f190[i] = pvars->a2A0[picked[i]]; break;
        case 2: pvars->f190[i] = pvars->a1A0[picked[i]]; break;
        case 3: pvars->f190[i] = pvars->a310[picked[i]]; break;
        case 4: pvars->f190[i] = pvars->a1E0[picked[i]]; break;
        case 5: pvars->f190[i] = pvars->a360[picked[i]]; break;
        }
    }
    return 1;
}
/* localdecomp:end func_L03_003B0810 */
