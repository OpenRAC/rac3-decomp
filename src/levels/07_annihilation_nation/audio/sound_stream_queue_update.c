#include "common.h"

typedef struct R_L07_003A2380 {
    u8 pad0[0x1D0];
    s32 f1D0[8];
    u8 f1F0[8];
    u8 f1F8[8];
    s16 f200[8];
    s16 f210;
    s16 f212;
    s16 f214;
} R_L07_003A2380;
typedef struct Q_L07_003A2380 {
    u8 pad0[0x68];
    R_L07_003A2380 *f68;
} Q_L07_003A2380;

/* localdecomp:start func_L07_003A2108 */
extern Q_L07_003A2380 *D_L07_001DE330;
extern u8 D_001CCFD0[];
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_0038CB00(s16 *);
extern s32 func_L07_003A2408(u8);
extern void func_003A2B68(s32, s32);
extern void func_003A1798(void);

/* Update of the voice-line queue controller: counts down the queued lines' lifetimes and, when
   the audio stream is free, starts the oldest one still alive, skipping a repeat of the last
   line in its group. */
void func_L07_003A2108(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 i;
    u8 slot;
    s32 group;
    u8 *stream;
    if (moby[0x20] == 0) {
        *(s16 *)(vars + 0x214) = 0;
        *(s16 *)(vars + 0x212) = 0;
        *(s16 *)(vars + 0x210) = 0;
        D_L07_001DE330 = (Q_L07_003A2380 *)moby;
        func_L01_004450F0(moby, 1, -1);
    }
    for (i = 0; i < *(s16 *)(vars + 0x214); i++) {
        func_0038CB00((s16 *)(vars + 0x200 + (((*(s16 *)(vars + 0x210) + i) & 7) << 1)));
    }
    switch (moby[0x20]) {
    case 1:
        stream = D_001CCFD0;
        if (*(s32 *)(stream + 0x6C) != 0 || *(s32 *)(stream + 0x24) != -1 || *(s32 *)(stream + 0x94) != 0) break;
        *(u16 *)(moby + 0x96) += 1;
        while (*(s16 *)(vars + 0x214) > 0) {
            slot = *(u8 *)(vars + 0x210);
            *(s16 *)(vars + 0x214) -= 1;
            *(s16 *)(vars + 0x210) = (*(u16 *)(vars + 0x210) + 1) & 7;
            if (*(s16 *)((s32)vars + (slot << 1) + 0x200) > 0) {
                u8 *lines = vars + 0x1F0;
                u8 *line = lines + slot;

                group = func_L07_003A2408(*line);
                if (group != -1) {
                    u8 *last = vars + 0x218;
                    u8 *prev = last + group;
                    if (*prev == *line) continue;
                    *prev = *line;
                }
                if (*line >= 0x62 && *line <= 0x72) {
                    func_003A2B68(((*(s32 *)(vars + (*line << 2))) & 0x3FFF) + 0xBB8, 0);
                } else if (*(u8 *)((s32)vars + slot + 0x1F8) != 0) {
                    func_003A2B68(*(s32 *)(vars + (*line << 2)) + 0x7D0, *(s32 *)((s32)vars + (slot << 2) + 0x1D0));
                } else {
                    func_003A2B68((*(s32 *)(vars + (*line << 2)) & 0x3FFF) + 0x7D0, 0);
                }
                func_L01_004450F0(moby, 2, -1);
                break;
            }
        }
        break;
    case 2:
        stream = D_001CCFD0;
        if (*(s16 *)(stream + 0x76) == 0 && *(s16 *)(stream + 0x9E) == 3 && *(s16 *)(stream + 0x98) < 7000) {
            func_003A1798();
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L07_003A2108 */

/* localdecomp:start func_L07_003A2380 */
extern Q_L07_003A2380 *D_L07_001DE330;

/* Adds a line to the 8-entry voice queue with its moby, positional flag and lifetime in frames.
   Returns 1, or 0 when the queue is full. */
s32 func_L07_003A2380(u8 line, s32 moby_addr, u8 positional, s16 frames)
{
    R_L07_003A2380 *queue = D_L07_001DE330->f68;

    if (queue->f214 < 8) {
        queue->f1D0[queue->f212] = moby_addr;
        queue->f1F8[queue->f212] = positional;
        queue->f1F0[queue->f212] = line;
        queue->f200[queue->f212] = frames;
        queue->f212 = (queue->f212 + 1) & 7;
        queue->f214++;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_003A2380 */

/* localdecomp:start func_L07_003A2408 */
/* Returns the group (0-3) that a voice line number belongs to, or -1 for 98 and above. */
s32 func_L07_003A2408(u8 line) {
    if (line < 9) return 0;
    if (line < 17) return 1;
    if (line < 27) return 2;
    if (line < 98) return 3;
    return -1;
}
/* localdecomp:end func_L07_003A2408 */

/* localdecomp:start func_L07_003A2450 */
extern u8 *D_L07_001DE330_003A2450;
extern u8 D_001CCFD0[];
__asm__(".extern D_001CCFD0, 16");

/* Drops every queued voice line, returns the controller to state 1 and tells both stream
   channels to stop unless they are already stopping. */
void func_L07_003A2450(void) {
    u8 *controller = D_L07_001DE330_003A2450;
    s16 *lifetime = (s16 *)(*(u8 **)(controller + 0x68) + 0x20E);
    s32 i;
    u16 *stream;

    for (i = 7; i >= 0; i--) {
        *lifetime = 0;
        lifetime--;
    }
    D_L07_001DE330_003A2450[0x20] = 1;
    stream = (u16 *)D_001CCFD0;
    if ((u16)(stream[0x76 / 2] - 6) >= 2) stream[0x76 / 2] = 5;
    if ((u16)(stream[0x9E / 2] - 6) >= 2) stream[0x9E / 2] = 5;
}
/* localdecomp:end func_L07_003A2450 */

/* localdecomp:start func_L07_003A24C8 */
extern u8 *D_L07_001DE330_003A24C8;
/* Returns the controller's counter of frames with a free stream when it is in state 1 with an
   empty queue, else 0. */
s32 func_L07_003A24C8(void) {
    u8 *controller = D_L07_001DE330_003A24C8;
    u8 *vars = *(u8 **)(controller + 0x68);
    if (controller[0x20] == 1 && *(s16 *)(vars + 0x214) == 0) {
        return *(u16 *)(controller + 0x96);
    }
    return 0;
}
/* localdecomp:end func_L07_003A24C8 */
