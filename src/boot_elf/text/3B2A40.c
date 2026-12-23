#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003B2A68();
extern s32 func_003B2B38(void *);
extern void func_003B2B80();
extern s32 func_003B1AB0();
typedef struct { u8 pad[0x14]; s32 w14; u8 pad2[0x28]; s32 w40; } S_ACAA8;
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B2A40 */
/* Returns the number of bytes waiting in the decoder's video input buffer. */
s32 func_003B2A40(s32 dec) {
    func_003B23B8(dec + 0x48);
}
/* localdecomp:end func_003B2A40 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003B2A60);

typedef struct { char c[4]; } S4_3AD108;
typedef struct { u8 p0[0x48]; u8 p48[0x60]; s32 fA8; } S_3AD108;
extern S4_3AD108 D_001D8830[];
extern s32 D_001DA0B4_003B2A68;
extern s32 func_003B2E80();
/* localdecomp:start func_003B2A68 */
extern s32 func_003B2958(s32);
extern s32 func_003B2978(s32);
extern void func_003B2408(S_ACAA8 *);
__asm__(".extern D_001DA0B4_003B2A68, 16");

/* Appends the 4-byte end code at D_001D8830 to the video input and flushes it, putting a normal
   decoder into the flushing state. Returns 0 if there is no room yet. */
s32 func_003B2A68(u8 *dec)
{
    S4_3AD108 end_code[4];
    s32 first_address, first_count, second_address, second_count;
    s32 copied;
    end_code[0] = D_001D8830[0];
    ((void (*)(u8 *, s32 *, s32 *, s32 *, s32 *))func_003B2958)(dec, &first_address, &first_count, &second_address, &second_count);
    if (first_count + second_count < 4) {
        return 0;
    }
    copied = func_003B2E80((first_address & 0x0FFFFFFF) | 0x20000000, first_count,
                            (second_address & 0x0FFFFFFF) | 0x20000000, second_count,
                            end_code, 4, 0, 0);
    ((void (*)(s32, s32))func_003B2978)(D_001DA0B4_003B2A68, copied);
    func_003B2408((S_ACAA8 *)(dec + 0x48));
    if (*(s32 *)(dec + 0xA8) == 0) {
        *(s32 *)(dec + 0xA8) = 2;
    }
    return 1;
}
/* localdecomp:end func_003B2A68 */

/* localdecomp:start func_003B2B38 */
extern s32 func_00135CF0(void *);
/* Returns 1 once the video input buffer is empty and func_00135CF0 reports the decoder's
   reference buffers drained. */
s32 func_003B2B38(void *dec) {
    s32 flushed = 0;
    if (func_003B2A40(dec) == 0) flushed = func_00135CF0(dec) != 0;
    return flushed;
}
/* localdecomp:end func_003B2B38 */

extern void func_003B3010();
extern s32 D_001DA088;
extern s32 *D_001DA088_003B2B80[];
/* localdecomp:start func_003B2B80 */
extern s32 func_003B29F0();
extern s32 func_003B2BE8();
/* Entry point of the video decode thread: resets the input buffer and output queue, decodes the
   stream, waits for every queued frame to be shown, then marks the decoder finished. */
void func_003B2B80(s32 dec) {
    volatile s32 *queue;
    s32 queued;
    func_003B1AB0(dec + 0x48);
    func_003B3010(D_001DA088);
    func_003B2BE8(dec);
    queue = (volatile s32 *)D_001DA088_003B2B80[0];
    do { queued = queue[3]; } while (queued != 0);
    func_003B29F0(dec, 3);
}
/* localdecomp:end func_003B2B80 */

/* localdecomp:start func_003B2BE8 */
typedef struct { s32 frames; s32 tags; s32 x8; s32 xC; s32 capacity; } S_3AD288;
__asm__(".extern D_001DA088_003B2BE8, 16");
extern S_3AD288 *D_001DA088_003B2BE8;
extern u8 D_001D8850[];
extern u8 D_001D8838[];
extern s32 func_003B30A8();
extern void func_003B0140();
extern s32 func_135C10();
extern s32 func_135CE0();
extern void func_135C60();
extern void func_003B3038();
extern void func_003B0F70();
extern s32 func_003B29E8();
extern void func_11AF48();
extern s32 func_003B03F8();
/* Decodes pictures into free frames of the output queue until the stream ends, building every
   frame's upload packets when the first picture gives the movie's size. Returns -1 if aborted,
   else 1, and resets the decoder. */
s32 func_003B2BE8(s32 *mpeg) {
    s32 status = 1;
    s32 frame, i, height, width;
    while (func_135CE0(mpeg) == 0) {
        if (func_003B29E8(mpeg) == 1) {
            status = -1;
            func_11AF48(D_001D8838);
            break;
        }
        while ((frame = func_003B30A8(D_001DA088)) == 0) {
            func_003B0140();
        }
        if (func_135C10(mpeg, frame, 0x340) < 0) {
            func_003B03F8(D_001D8850);
        }
        if (mpeg[2] == 0) {
            S_3AD288 *queue;
            width = mpeg[0];
            height = mpeg[1];
            i = 0;
            queue = (S_3AD288 *)D_001DA088;
            if (i < queue->capacity) {
                do {
                    func_003B0F70(queue->tags + i * 0x27E40 + 0x40, queue->frames + i * 0xD0000, 0, width, height);
                    func_003B0F70(D_001DA088_003B2BE8->tags + i * 0x27E40 + 0x13F40, D_001DA088_003B2BE8->frames + i * 0xD0000, 1, width, height);
                    i++;
                    queue = D_001DA088_003B2BE8;
                } while (i < queue->capacity);
            }
        }
        func_003B3038(D_001DA088);
        func_003B0140();
    }
    func_135C60(mpeg);
    return status;
}
/* localdecomp:end func_003B2BE8 */
