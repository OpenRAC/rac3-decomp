#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3AFC48.c's earlier functions */
extern s32 D_001DA088_003AFC48;
extern s32 D_001DA0B4_003AFC48;
extern s32 D_001DA0B8_003AFC48;
extern s32 D_001D4D40;
extern s32 func_003AFE10();

typedef struct { u8 p0[0x1A0]; s32 f1A0; s32 f1A4; } P_3AA4B0;
extern P_3AA4B0 *D_001D52FC_003AFE10;
extern s32 D_001D4D40;
extern volatile s32 D_1DA0CC;
extern s32 D_001DA088_003AFC48;
extern s32 D_001DA0B4_003AFC48;
extern s32 D_001DA0B8_003AFC48;
extern void func_003A3F70(void);
extern void func_003B04E8();
extern void func_003B29D8(void *);
extern s32 func_003B16E0(u8 *, void **);
extern s32 func_003B17F8();
extern void func_003B1710(u8 *, s32);
extern s32 func_003B1750(u8 *, u8 **);
extern s32 func_00139A70(void *, u8 *, s32, u8 *, s32);
extern s32 func_003B1790();
extern void func_003B0400(void);
extern s32 func_003B3020(void *);
extern s32 func_003B0160_003AFE10(void);
extern void func_003B1348(s32);
extern s32 func_003B29E8(void *);
extern s32 func_003B2A68();
extern s32 func_003B2B38(void *);
extern void func_003B1398(void);
extern void func_003B0588(s32 *);
/* localdecomp:start func_003AFE10 */
/* from rac3-uya-decomp's func_003AFC70 (the NTSC-U twin) */
extern void func_003B0140(void);
/* The movie playback loop: reads the stream from disc into the read ring, demuxes it into the
   video and audio decoders, starts the sound and then the picture once enough is buffered, and
   lets a button press abort playback. Waits for the video decoder to flush before stopping.
   Returns 1 if the player skipped the movie. */
s32 func_003AFE10(void *mpeg, u8 *read_ring, s32 *stream_file) {
    void *read_ptr;
    u8 *demux_ptr;
    s32 skipped;
    s32 audio_started;
    s32 bytes_to_demux;
    s32 bytes_to_read;
    s32 can_skip;
    s32 display_started;
    s32 skip_pressed;
    s32 free_bytes;
    s32 buffered_bytes;
    s32 moved_bytes;

    audio_started = 0;
    can_skip = 0;
    display_started = 0;
    bytes_to_demux = *stream_file;
    skipped = 0;
    bytes_to_read = bytes_to_demux;
    D_1DA0CC = 0;
    while (bytes_to_demux >= 5 && func_003B29E8(mpeg) != 3) {
        func_003A3F70();
        skip_pressed = 0;
        if (D_001D52FC_003AFE10->f1A0 == 0 && audio_started && display_started) can_skip = 1;
        if (can_skip && !(D_001D4D40 & 0x80)) {
            s32 state_bits = D_001D4D40 & ~0xC0;
            if (state_bits != 2) {
                if (state_bits == 0 && D_001D52FC_003AFE10->f1A0 != 0 && D_001D52FC_003AFE10->f1A4 == 0) skip_pressed = 1;
                else if (D_001D52FC_003AFE10->f1A4 & 0x800) skip_pressed = 1;
            }
        }
        if (!audio_started && D_1DA0CC >= 10) {
            audio_started = 1;
            func_003B04E8(D_001DA0B8_003AFC48);
        }
        if (skip_pressed && !skipped) {
            skipped = 1;
            func_003B29D8((void *)D_001DA0B4_003AFC48);
        }
        if (!audio_started && D_1DA0CC >= 10) {
            audio_started = 1;
            func_003B04E8(D_001DA0B8_003AFC48);
        }
        free_bytes = func_003B16E0(read_ring, &read_ptr);
        if (bytes_to_read > 0 && free_bytes > 0xFFFF) {
            moved_bytes = func_003B17F8(stream_file, read_ptr, 0x10000);
            bytes_to_read -= moved_bytes;
            func_003B1710(read_ring, moved_bytes);
        }
        func_003B0140();
        if (!audio_started && D_1DA0CC >= 10) {
            audio_started = 1;
            func_003B04E8(D_001DA0B8_003AFC48);
        }
        buffered_bytes = func_003B1750(read_ring, &demux_ptr);
        if (buffered_bytes > 0) {
            moved_bytes = func_00139A70(mpeg, demux_ptr, buffered_bytes, read_ring, *(s32 *)(read_ring + 0x50008));
            bytes_to_demux -= moved_bytes;
            func_003B1790(read_ring, moved_bytes);
        }
        func_003B0400();
        if (!audio_started && D_1DA0CC >= 10) {
            audio_started = 1;
            func_003B04E8(D_001DA0B8_003AFC48);
        }
        if (!display_started && func_003B3020((void *)D_001DA088_003AFC48) && func_003B0160_003AFE10()) {
            func_003B1348(1);
            display_started = 1;
        }
    }
    while (func_003B2A68(mpeg) == 0) {
        func_003B0400();
        func_003B0140();
    }
    while (func_003B2B38(mpeg) == 0 && func_003B29E8(mpeg) != 3) {
        func_003B0400();
        func_003B0140();
    }
    func_003B1398();
    func_003B0588((s32 *)D_001DA0B8_003AFC48);
    return skipped;
}
/* localdecomp:end func_003AFE10 */
