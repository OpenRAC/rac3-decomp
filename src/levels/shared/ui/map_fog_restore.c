#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/map_fog_restore.h"

/* localdecomp:start func_L01_00430A80 */
extern void map_fog_upscale(u8 *dst, u8 *src);
extern s32 map_fog_map_loaded[];
extern void map_empty_hook(s32 a0, u8 *a1, s32 a2);
extern void map_fog_unpack_rle(s32 a0, u8 *a1, s32 a2);
/* Restores a level's saved exploration into the fog mask, using the compressed or the plain
   low-resolution form according to the first byte of the save. Does nothing when no map is
   loaded. */
void map_fog_restore(s32 fog_mask, u8 *saved, s32 spans) {
    map_empty_hook(fog_mask, saved, spans);
    if (map_fog_map_loaded[0] != 0) {
        if (saved[0] & 1) {
            map_fog_unpack_rle(fog_mask, saved, spans);
        } else {
            ((void (*)(s32 fog_mask, u8 *saved))map_fog_upscale)(fog_mask, saved);
        }
    }
}
/* localdecomp:end func_L01_00430A80 */

/* localdecomp:start func_L01_00430AF8 */
extern void fill_words(void *, s32, s32);
extern void copy_qwords(u8 *, u32 *, s32);

/* Unpacks a run-length coded exploration save into the 512x512 fog mask. The spans table lists
   which pixels are stored (skip, length pairs); the runs in the save alternate between clear and
   set. Works in scratchpad, 16 map rows at a time. */
void map_fog_unpack_rle(s32 out_mask, u8 *packed, s32 spans_ptr) {
    u8 *dst = (u8 *)out_mask;
    u8 *spans = (u8 *)spans_ptr;
    u8 *mask_end;
    u8 *chunk_end;
    u8 *pixel;
    u8 *next_out;
    u8 *next;
    u8 *carried;
    u8 *read;
    u8 *write;
    u8 *from;
    u8 *to;
    s32 run_left;
    s32 span_len;
    s32 value;

    mask_end = dst + 0x8000;
    chunk_end = (u8 *)0x70002000;
    run_left = *packed >> 1;
    packed++;
    fill_words((void *)0x70000000, 0, 0x2400);
    value = 1;
    pixel = (u8 *)0x70000000;
    for (;;) {
        next_out = dst + 0x400;
        do {
            pixel += *spans++;
            span_len = *spans++;
            if (span_len != 0) {
                do {
                    span_len--;
                    next = pixel + 1;
                    if (run_left == 0) {
                        do {
                            run_left = *packed++;
                            value = !value;
                        } while (run_left == 0);
                    }
                    *pixel = value;
                    run_left--;
                    pixel = next;
                } while (span_len != 0);
            }
        } while (pixel < chunk_end);
        read = (u8 *)0x70000000;
        write = (u8 *)0x70000000;
        do {
            *write = *read++;
            *write |= *read++ << 1;
            *write |= *read++ << 2;
            *write |= *read++ << 3;
            *write |= *read++ << 4;
            *write |= *read++ << 5;
            *write |= *read++ << 6;
            *write |= *read++ << 7;
            write++;
        } while (read < chunk_end);
        copy_qwords(dst, (u32 *)0x70000000, 0x400);
        dst = next_out;
        if (next_out == mask_end) {
            return;
        }
        fill_words((void *)0x70000000, 0, 0x2000);
        carried = pixel - 0x2000;
        from = (u8 *)0x70002000;
        to = (u8 *)0x70000000;
        if (pixel > chunk_end) {
            do {
                *to++ = *from++;
            } while (from < pixel);
        }
        fill_words((void *)0x70002000, 0, 0x400);
        pixel = carried;
    }
}
/* localdecomp:end func_L01_00430AF8 */

/* localdecomp:start func_L01_00430D28 */
extern void copy_qwords(u8 *, u32 *, s32);

/* Expands a 2048-byte, 128x128 one-bit exploration save into the 512x512 fog mask, each saved
   bit becoming a 4x4 block. */
void map_fog_upscale(u8 *mask, u8 *saved) {
    u32 nibble_table[256];
    u32 row[16];
    s32 line;
    s32 i;
    s32 j;

    for (i = 0; i < 256; i++) {
        nibble_table[i] = 0;
        if (i & 1) nibble_table[i] = 0xF;
        if (i & 2) nibble_table[i] |= 0xF0;
        if (i & 4) nibble_table[i] |= 0xF00;
        if (i & 8) nibble_table[i] |= 0xF000;
        if (i & 0x10) nibble_table[i] |= 0xF0000;
        if (i & 0x20) nibble_table[i] |= 0xF00000;
        if (i & 0x40) nibble_table[i] |= 0xF000000;
        if (i & 0x80) nibble_table[i] |= 0xF0000000;
    }
    for (line = 0; line < 128; line++) {
        u32 *q = row;
        for (j = 0; j < 16; j++) {
            *q++ = nibble_table[*saved++];
        }
        copy_qwords(mask, row, 64);
        mask += 64;
        copy_qwords(mask, row, 64);
        mask += 64;
        copy_qwords(mask, row, 64);
        mask += 64;
        copy_qwords(mask, row, 64);
        mask += 64;
    }
}
/* localdecomp:end func_L01_00430D28 */

LINKER_REMNANT("asm/levels", func_L01_00430EF8);
