#include "common.h"

typedef struct S_0067EF00 {
    s32 f0;
    s32 f4;
    s32 f8;
} S_0067EF00;

/* localdecomp:start func_L39_0067F648 */
/*
 * mp_notice_queue_add: Appends the text arg1 (up to 0x6F characters) with the owner arg0 to the
 * notice queue D_L39_003D2140 (12 entries of 0x70 bytes, owners in D_L39_0024D778) if it is not
 * full, and counts it in D_L39_0024D770 (entries) and D_L39_0024D7A8.
 */
typedef struct E_0067F648 { char b[0x70]; } E_0067F648;
extern s32 D_L39_0024D770;
extern s32 D_L39_0024D7A8;
extern void *D_L39_0024D778;
extern E_0067F648 D_L39_003D2140[12];
char *func_00120D28(char *, const char *, s32);

void func_L39_0067F648(void *owner, const char *text) {
    if (D_L39_0024D770 < 12) {
        (&D_L39_0024D778)[D_L39_0024D770] = owner;
        func_00120D28(D_L39_003D2140[D_L39_0024D770].b, text, 0x6F);
        D_L39_003D2140[D_L39_0024D770].b[0x6F] = 0;
        D_L39_0024D770++;
        D_L39_0024D7A8++;
    }
}
/* localdecomp:end func_L39_0067F648 */

/* localdecomp:start func_L39_0067F6E8 */
/*
 * mp_notice_queue_take: Takes the oldest notice off the queue: copies its text to arg1, stores
 * its owner in *arg0 if arg0 is not 0, shifts the others down and resets the counter
 * D_L39_0024D7A8 and D_001E205C. Does nothing when the queue is empty.
 */
/* reuses the file's E_0067F648 / D_L39_003D2140 / func_00120D28 declarations */
extern s32 D_L39_0024D770;
extern void *D_L39_0024D778;
extern s32 D_L39_0024D7A8;
extern s32 D_001E205C_sda;

void func_L39_0067F6E8(void **owner_out, E_0067F648 *text_out) {
    s32 i;

    if (D_L39_0024D770 > 0) {
        D_L39_0024D7A8 = 0;
        D_L39_0024D770 = D_L39_0024D770 - 1;
        D_001E205C_sda = 0;
        if (owner_out != 0) {
            *owner_out = D_L39_0024D778;
        }
        func_00120D28(text_out->b, D_L39_003D2140[0].b, 0x6F);
        text_out->b[0x6F] = 0;
        for (i = 0; i < 11; i++) {
            func_00120D28(D_L39_003D2140[i].b, D_L39_003D2140[i + 1].b, 0x6F);
            D_L39_003D2140[i].b[0x6F] = 0;
        }
    }
}
/* localdecomp:end func_L39_0067F6E8 */

/* localdecomp:start func_L39_0067F7B0 */
/*
 * mp_notice_queue_drop_v: Removes every queued notice whose text starts with 'V' (0x56) from
 * the notice queue, shifting the later ones down (the last one gets the character
 * D_L39_002473A8 as its first byte).
 */
/* reuses the file's E_0067F648 / D_L39_003D2140 / func_00120D28 declarations */
extern s32 D_L39_0024D770;
extern u8 D_L39_002473A8 __attribute__((section(".data")));

void func_L39_0067F7B0(void) {
    s32 i;

    for (i = 0; i < D_L39_0024D770; i++) {
        if ((u8)D_L39_003D2140[i].b[0] == 0x56) {
            if (i < D_L39_0024D770 - 1) {
                func_00120D28(D_L39_003D2140[i].b, D_L39_003D2140[i + 1].b, 0x6F);
                D_L39_003D2140[i].b[0x6F] = 0;
            } else {
                D_L39_003D2140[i].b[0] = D_L39_002473A8;
            }
            D_L39_0024D770--;
            i--;
        }
    }
}
/* localdecomp:end func_L39_0067F7B0 */
