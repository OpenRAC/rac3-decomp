#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3AF2A0.c's earlier functions */
extern s32 D_001DA088_003AF890;
extern s32 D_001DA0B4_003AF890;
extern s32 D_001DA0B8_003AF890;
extern s32 D_001D4D40;
extern s32 func_003AFA58();

typedef struct { u8 p0[0x1A0]; s32 f1A0; s32 f1A4; } P_3AA4B0;
extern P_3AA4B0 *D_001D52FC_003AFA58;
extern s32 D_001D4D40;
extern volatile s32 D_001DA0CC;
extern s32 D_001DA088_003AF890;
extern s32 D_001DA0B4_003AF890;
extern s32 D_001DA0B8_003AF890;
extern void func_003A3B70(void);
extern void func_003B0130();
extern void func_003B2620(void *);
extern s32 func_003B1328(u8 *, void **);
extern s32 func_003B1440();
extern void func_003B1358(u8 *, s32);
extern s32 func_003B1398(u8 *, u8 **);
extern s32 func_139A70(void *, u8 *, s32, u8 *, s32);
extern s32 func_003B13D8();
extern void func_003B0048(void);
extern s32 func_003B2C68(void *);
extern s32 func_003AFDA8_003AFA58(void);
extern void func_003B0F90(s32);
extern s32 func_003B2630(void *);
extern s32 func_003B26B0();
extern s32 func_003B2780(void *);
extern void func_003B0FE0(void);
extern void func_003B01D0(s32 *);
/* localdecomp:start func_003AFA58 */
extern void func_003AFD88(void);
/* Movie playback loop: feeds file data into the read buffer, demultiplexes it to the video and
   audio decoders and handles the skip button, until the data runs out or the video decoder stops
   (state 3). Audio starts once D_001DA0CC reaches 10. Returns nonzero if the player skipped the
   movie. */
s32 func_003AFA58(void *video_decoder, u8 *read_buffer, s32 *movie_file) {
    void *put_ptr;
    u8 *get_ptr;
    s32 skipped;
    u8 *bp;
    s32 audio_started;
    s32 bytes_left;
    s32 bytes_to_read;
    s32 can_skip;
    s32 display_started;
    s32 skip_requested;
    s32 put_space;
    s32 get_size;
    s32 count;

    audio_started = 0;
    can_skip = 0;
    display_started = 0;
    bytes_left = *movie_file;
    skipped = 0;
    bp = read_buffer + 0x50000;
    bytes_to_read = bytes_left;
    D_001DA0CC = 0;
    while (bytes_left >= 5 && func_003B2630(video_decoder) != 3) {
        func_003A3B70();
        skip_requested = 0;
        if (D_001D52FC_003AFA58->f1A0 == 0 && audio_started && display_started) can_skip = 1;
        if (can_skip && !(D_001D4D40 & 0x80)) {
            s32 pad_mode = D_001D4D40 & ~0xC0;
            if (pad_mode != 2) {
                if (pad_mode == 0 && D_001D52FC_003AFA58->f1A0 != 0 && D_001D52FC_003AFA58->f1A4 == 0) skip_requested = 1;
                else if (D_001D52FC_003AFA58->f1A4 & 0x800) skip_requested = 1;
            }
        }
        if (!audio_started && D_001DA0CC >= 10) {
            audio_started = 1;
            func_003B0130(D_001DA0B8_003AF890);
        }
        if (skip_requested && !skipped) {
            skipped = 1;
            func_003B2620((void *)D_001DA0B4_003AF890);
        }
        if (!audio_started && D_001DA0CC >= 10) {
            audio_started = 1;
            func_003B0130(D_001DA0B8_003AF890);
        }
        put_space = func_003B1328(read_buffer, &put_ptr);
        if (bytes_to_read > 0 && put_space > 0xFFFF) {
            count = func_003B1440(movie_file, put_ptr, 0x10000);
            bytes_to_read -= count;
            func_003B1358(read_buffer, count);
        }
        func_003AFD88();
        if (!audio_started && D_001DA0CC >= 10) {
            audio_started = 1;
            func_003B0130(D_001DA0B8_003AF890);
        }
        get_size = func_003B1398(read_buffer, &get_ptr);
        if (get_size > 0) {
            count = func_139A70(video_decoder, get_ptr, get_size, read_buffer, *(s32 *)(bp + 8));
            bytes_left -= count;
            func_003B13D8(read_buffer, count);
        }
        func_003B0048();
        if (!audio_started && D_001DA0CC >= 10) {
            audio_started = 1;
            func_003B0130(D_001DA0B8_003AF890);
        }
        if (!display_started && func_003B2C68((void *)D_001DA088_003AF890) && func_003AFDA8_003AFA58()) {
            func_003B0F90(1);
            display_started = 1;
        }
    }
    while (func_003B26B0(video_decoder) == 0) {
        func_003B0048();
        func_003AFD88();
    }
    while (func_003B2780(video_decoder) == 0 && func_003B2630(video_decoder) != 3) {
        func_003B0048();
        func_003AFD88();
    }
    func_003B0FE0();
    func_003B01D0((s32 *)D_001DA0B8_003AF890);
    return skipped;
}
/* localdecomp:end func_003AFA58 */
