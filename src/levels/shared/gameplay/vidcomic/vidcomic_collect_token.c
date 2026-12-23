#include "common.h"

/* localdecomp:start func_L30_00357DD8 */
typedef struct {
    u8 pad[0x60];
    s32 token_bits[1];
} S_00357DD8;

extern S_00357DD8 D_00142660;
extern void func_L30_003582E0(void *, s32);

/* Collects a token moby: a class 0x1B30 bundle counts as ten tokens, any other as one. Shows the
   matching help message the first time, records the token as collected and triggers the moby. */
void func_L30_00357DD8(u8 *controller, u8 *token) {
    u8 *vars = *(u8 **)(controller + 0x68);
    u8 *token_vars = *(u8 **)(token + 0x68);

    if (controller != 0 && token != 0) {
        if (*(s16 *)(token + 0xAA) == 0x1B30) {
            ((void (*)(s32, s32))func_L30_003582E0)(0xC6B, 0x55);
            func_L30_00357ED8(controller, token);
        } else {
            s32 token_id;
            s32 bit;

            ((void (*)(s32, s32))func_L30_003582E0)(0xC6A, 0x54);
            token_id = *(s32 *)(token_vars + 0x10);
            bit = token_id % 32;
            if (((D_00142660.token_bits[token_id >> 5] >> bit) ^ 1) & 1) {
                *(s32 *)(vars + 0xE4) += 1;
                D_00142660.token_bits[token_id >> 5] |= 1 << bit;
            }
            func_L01_00456230(token, 1);
        }
    }
}
/* localdecomp:end func_L30_00357DD8 */

/* localdecomp:start func_L30_00357ED8 */
extern s32 D_001426C0[];
extern void func_L01_00456230(void *, s32);

/* Collects the ten tokens of a bundle: each one not yet recorded is added to the count and
   saved, then the bundle is triggered. */
void func_L30_00357ED8(u8 *controller, u8 *bundle) {
    s32 i;
    u8 *bundle_moby = bundle;
    u8 *vars = *(u8 **)(controller + 104);
    s32 *bundle_vars = *(s32 **)(bundle_moby + 104);

    if (controller != 0 && bundle_moby != 0) {
        i = 0;
        do {
            s32 token_id = *bundle_vars + i;
            s32 bit = token_id % 32;
            s32 mask = 1 << bit;
            s32 *word = &D_001426C0[token_id >> 5];
            if (((*word >> bit) ^ 1) & 1) {
                *(s32 *)(vars + 228) += 1;
                *word |= mask;
            }
            i++;
        } while (i < 10);
        func_L01_00456230(bundle_moby, 1);
    }
}
/* localdecomp:end func_L30_00357ED8 */

/* localdecomp:start func_L30_00357F90 */
extern s16 *D_L30_0021C420[];
extern u8 *D_L30_001DF71C;
__asm__(".extern D_L30_001DF71C, 16");
extern s32 D_L30_001DF758;
extern s32 func_L30_003580F8(u8 *, u8 *);

/* Numbers the level's tokens at start-up from the controller's moby group, giving a bundle ten
   ids, and counts and triggers those already collected. Leaves the total at pvars +0xE8 and the
   collected count at +0xE4. */
void func_L30_00357F90(u8 *controller) {
    u8 *vars = *(u8 **)(controller + 0x68);
    s16 *entry;

    *(s32 *)(vars + 0xE4) = 0;
    *(s32 *)(vars + 0xE8) = 0;
    entry = D_L30_0021C420[*(s32 *)(vars + 0xE0)];
    while ((*(s32 *)(vars + 0xE0) & 0xFF) != 0xFF && *(s32 *)(vars + 0xE0) <= D_L30_001DF758 && entry != 0 &&
           (entry[-1] >= 0 || entry == D_L30_0021C420[*(s32 *)(vars + 0xE0)])) {
        u8 *token = D_L30_001DF71C + (*entry & 0x7FFF) * 0x100;

        if (token == 0) {
            return;
        }
        if (*(s16 *)(token + 0xAA) == 0x1B30) {
            **(s32 **)(token + 0x68) = *(s32 *)(vars + 0xE8);
            *(s32 *)(vars + 0xE8) += 10;
            if (func_L30_003580F8(controller, token)) {
                *(s32 *)(vars + 0xE4) += 10;
                func_L01_00456230(token, 1);
            }
        } else {
            *(s32 *)(*(u8 **)(token + 0x68) + 0x10) = *(s32 *)(vars + 0xE8);
            *(s32 *)(vars + 0xE8) += 1;
            if (func_L30_003580F8(controller, token)) {
                *(s32 *)(vars + 0xE4) += 1;
                func_L01_00456230(token, 1);
            }
        }
        entry++;
    }
}
/* localdecomp:end func_L30_00357F90 */

/* localdecomp:start func_L30_003580F8 */
/* D_00142660 is declared by the file (S_00357DD8: pad[0x60], s32 x60[]) */

/* Returns 1 if the token moby's saved bit is set, that is, it was already collected (for a
   bundle, its first token). Returns 0 for a null argument. */
s32 func_L30_003580F8(u8 *controller, u8 *token) {
    s32 token_id;
    s32 word_index;
    s32 bit;

    if (controller == 0 || token == 0) {
        return 0;
    }
    if (*(s16 *)(token + 0xAA) == 0x1B30) {
        token_id = **(s32 **)(token + 0x68);
        word_index = token_id >> 5;
        bit = token_id % 32;
    } else {
        token_id = *(s32 *)(*(u8 **)(token + 0x68) + 0x10);
        word_index = token_id >> 5;
        bit = token_id % 32;
    }
    return (D_00142660.token_bits[word_index] >> bit) & 1;
}
/* localdecomp:end func_L30_003580F8 */

LINKER_REMNANT("asm/levels", func_L30_00358170);

/* localdecomp:start func_L30_00358180 */
#include "vu0.h"

extern void func_L30_00358210(u8 *);
extern void func_L30_004CF4B0(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Starts an iris transition lasting n frames: stores the given point (zero if null) at pvars
   +0xC0, ends any transition already running, puts the hero in state 0x74 and switches the
   controller to state 1. */
void func_L30_00358180(u8 *controller, u8 *point, s32 frames) {
    vu0_q zero;
    u8 *vars;

    qzero(&zero);
    vars = *(u8 **)(controller + 0x68);
    if (*(s32 *)(vars + 0xD8) > 0) {
        func_L30_00358210(controller);
    }
    *(vu0_q *)(vars + 0xC0) = point != 0 ? *(vu0_q *)point : zero;
    *(s32 *)(vars + 0xD8) = *(s32 *)(vars + 0xDC) = frames;
    func_L30_004CF4B0(0x74, 1);
    func_L01_004450F0(controller, 1, -1);
}
/* localdecomp:end func_L30_00358180 */

/* localdecomp:start func_L30_00358210 */
extern void func_L30_004CF4B0(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
/* Ends the iris transition: clears its timers, puts the hero in state 0x9A and returns the
   controller to state 6. */
void func_L30_00358210(u8 *controller) {
    u8 *vars = *(u8 **)(controller + 104);
    *(s32 *)(vars + 220) = 0;
    *(s32 *)(vars + 216) = 0;
    func_L30_004CF4B0(154, 1);
    func_L01_004450F0(controller, 6, -1);
}
/* localdecomp:end func_L30_00358210 */

/* localdecomp:start func_L30_00358258 */
extern s32 D_L30_001DDAA4;

/* Computes how far the iris is closed, from 0 to 1, at pvars +0xD0: it closes over the first
   D_L30_001DDAA4 frames of the transition, stays closed, and opens over the last ones. */
void func_L30_00358258(u8 *controller) {
    u8 *vars = *(u8 **)(controller + 104);
    s32 ramp_frames = D_L30_001DDAA4;
    s32 frames_left = *(s32 *)(vars + 220);
    f32 frames_left_f = frames_left;
    s32 duration = *(s32 *)(vars + 216);

    if (frames_left < ramp_frames) {
        *(f32 *)(vars + 208) = frames_left_f / ramp_frames;
        return;
    }
    if (duration - ramp_frames < frames_left) {
        *(f32 *)(vars + 208) = (f32)(frames_left - duration) / (f32)(-ramp_frames);
        return;
    }
    *(f32 *)(vars + 208) = 1.0f;
}
/* localdecomp:end func_L30_00358258 */

/* localdecomp:start func_L30_003582E0 */
typedef struct {
    u16 shown_count;
    u8 pad[10];
} S_1A7E18;

extern S_1A7E18 D_001A7E18[];
extern s32 func_L01_0041A5B0(void *, s32);
extern void func_L01_0041BE28(void *, s32);

/* Shows a help message once: if help slot i has never been shown, asks for the text now, queues
   it if that fails, and marks the slot as shown. */
void func_L30_003582E0(void *text, s32 slot) {
    S_1A7E18 *help_slot = &D_001A7E18[slot];

    if (help_slot->shown_count == 0) {
        if (func_L01_0041A5B0(text, slot) == 0) {
            func_L01_0041BE28(text, slot);
        }
        if (help_slot->shown_count == 0) {
            help_slot->shown_count = 1;
        }
    }
}
/* localdecomp:end func_L30_003582E0 */

/* localdecomp:start func_L30_00358360 */
extern u16 D_001426D0[];

/* Returns the vid-comic level timer, in frames. */
u16 func_L30_00358360(void) {
    return D_001426D0[0];
}
/* localdecomp:end func_L30_00358360 */

LINKER_REMNANT("asm/levels", func_L30_00358370);
