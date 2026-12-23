#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0066EC58 */
/* Writes the low n bits of val into a bit stream, most significant first, starting at bit
   *bitpos, and advances *bitpos. */
void bits_write(u8 *stream, s32 value, s32 *bitpos, s32 count) {
    u8 bits_left = count;
    s32 byte;
    s32 bit;
    s32 avail;
    u8 take;
    u8 shift;
    u8 mask;
    s32 remaining;

    byte = *bitpos / 8;
    bit = *bitpos % 8;
    stream += byte;
    avail = 8 - bit;
    if (avail < bits_left) {
        take = avail;
        shift = 0;
    } else {
        take = bits_left;
        shift = 8 - (bits_left + bit);
    }
    *bitpos += take;
    mask = 0xFF >> (8 - take);
    remaining = bits_left - take;
    bits_left = remaining;
    *stream = (*stream & ~(mask << shift)) | ((mask & (value >> remaining)) << shift);
    while (bits_left != 0) {
        u8 m;

        stream++;
        if (bits_left > 8) {
            shift = 0;
            take = 8;
        } else {
            take = bits_left;
            shift = 8 - bits_left;
        }
        *bitpos += take;
        m = 0xFF >> (8 - take);
        remaining = bits_left - take;
        bits_left = remaining;
        *stream = (*stream & ~(m << shift)) | ((m & (value >> remaining)) << shift);
    }
}
/* localdecomp:end func_L39_0066EC58 */

/* localdecomp:start func_L39_0066ED88 */
/* Reads nbits bits, most significant first, from a bit stream at bit *bitpos, advances *bitpos
   and returns the value. */
s32 bits_read(u8 *stream, s32 *bitpos, u8 bits_left) {
    s32 byte;
    s32 bit;
    s32 avail;
    u8 take;
    u8 shift;
    u8 mask;
    s32 result;
    s32 remaining;

    byte = *bitpos / 8;
    bit = *bitpos % 8;
    stream += byte;
    avail = 8 - bit;
    if (avail < bits_left) {
        take = avail;
        shift = 0;
    } else {
        take = bits_left;
        shift = 8 - (bits_left + bit);
    }
    *bitpos += take;
    mask = (0xFF >> (8 - take)) << shift;
    remaining = bits_left - take;
    result = ((*stream & mask) >> shift) << remaining;
    bits_left = remaining;
    while (bits_left != 0) {
        u8 m;

        stream++;
        if (bits_left > 8) {
            shift = 0;
            take = 8;
        } else {
            take = bits_left;
            shift = 8 - bits_left;
        }
        *bitpos += take;
        m = (0xFF >> (8 - take)) << shift;
        remaining = bits_left - take;
        result |= ((*stream & m) >> shift) << remaining;
        bits_left = remaining;
    }
    return result;
}
/* localdecomp:end func_L39_0066ED88 */

/* localdecomp:start func_L39_0066EE90 */
typedef struct {
    char pad0[0x8];
    char head[0x19 - 0x8];
    char bits[0x1DC - 0x19];
    s32 count;
} Obj;

extern void copy_memory_aligned(char *, char *, s32);
extern f32 mp_ceilf(f32);

/* Writes the packed input block to dst: the 8 bytes of left stick samples, then the button bit
   stream. Returns its length in bytes, or 0 when no group of four frames is complete. */
s32 pad_history_serialize(Obj *input, char *out) {
    s32 length;

    if (input->count == -1) {
        length = 0;
    } else {
        copy_memory_aligned(out, input->head, 8);
        out += 8;
        copy_memory_aligned(out, input->bits, (s32)mp_ceilf(input->count * 0.125f));
        length = (s32)mp_ceilf(input->count * 0.125f) + 8;
    }
    return length;
}
/* localdecomp:end func_L39_0066EE90 */

LINKER_REMNANT("asm/levels", func_L39_0066EF40);

/* localdecomp:start func_L39_0066EF48 */
typedef struct {
    char pad0[0x1CC];
    s32 f1CC;
} Ctx_0066EF48;

typedef struct {
    u16 w[12];
    u8 nib : 4;
    char pad1C[0x3C - 0x1C];
    s32 pos;
    char pad40[0x1D8 - 0x40];
    s32 count;
    s32 saved;
} PadHistoryPacker;

extern void bits_write(u8 *, s32, s32 *, s32);
extern u8 mp_neutral_pad_frame[0x14] __attribute__((section(".sdata")));
__asm__(".extern D_L39_002463A8, 8");
__asm__(".extern D_L39_002463A0, 4");
__asm__(".extern D_L39_002463A4, 4");
extern s32 mp_pad_history_bit_total;
extern s32 mp_pad_history_frame_total;
extern u8 mp_neutral_pad_left_stick[] __attribute__((section(".sdata")));
extern u8 mp_neutral_pad_right_stick[] __attribute__((section(".sdata")));

/* Adds one frame of pad input to a group of four: stores buttons and sticks and appends to the
   bit stream which buttons changed (all 16 bits when four or more did). Uses neutral input while
   the context's word at +0x1CC is set. */
void pad_history_push(Ctx_0066EF48 *ctx, u8 *pad_data, s32 pad_mode, PadHistoryPacker *input) {
    u8 *data;
    s32 frame;
    s32 prev_buttons;
    s32 changed;
    s32 bit;
    s32 changes;
    s32 start_pos;

    data = ctx->f1CC ? mp_neutral_pad_frame : pad_data;
    frame = input->count % 4;
    copy_memory_aligned((char *)&input->w[frame], (char *)data + 2, 2);
    if (pad_mode >= 8) {
        copy_memory_aligned((char *)&input->w[frame + 4], (char *)data + 6, 2);
        copy_memory_aligned((char *)&input->w[frame + 8], (char *)data + 4, 2);
    } else {
        copy_memory_aligned((char *)&input->w[frame + 4], (char *)mp_neutral_pad_left_stick, 2);
        copy_memory_aligned((char *)&input->w[frame + 8], (char *)mp_neutral_pad_right_stick, 2);
    }
    start_pos = input->pos;
    prev_buttons = 0xFFFF;
    if (frame > 0) {
        prev_buttons = input->w[frame - 1];
    }
    changed = input->w[frame] ^ prev_buttons;
    changes = 0;
    for (bit = 0; bit < 16 && changes < 4; bit++) {
        if ((changed >> bit) & 1) {
            if (changes != 0) {
                bits_write((u8 *)input + 0x19, 0, &input->pos, 1);
            }
            bits_write((u8 *)input + 0x19, bit, &input->pos, 4);
            changes++;
        }
    }
    if (changes == 0) {
        input->nib &= ~(1 << frame);
    } else {
        if (changes >= 4) {
            input->pos = start_pos;
            bits_write((u8 *)input + 0x19, input->w[frame] >> 12, &input->pos, 4);
            bits_write((u8 *)input + 0x19, 0, &input->pos, 1);
            bits_write((u8 *)input + 0x19, (input->w[frame] & 0xF00) >> 8, &input->pos, 4);
            bits_write((u8 *)input + 0x19, 0, &input->pos, 1);
            bits_write((u8 *)input + 0x19, (input->w[frame] & 0xF0) >> 4, &input->pos, 4);
            bits_write((u8 *)input + 0x19, 0, &input->pos, 1);
            bits_write((u8 *)input + 0x19, input->w[frame] & 0xF, &input->pos, 4);
        } else {
            bits_write((u8 *)input + 0x19, 1, &input->pos, 1);
        }
        input->nib |= 1 << frame;
    }
    input->count++;
    if ((input->count & 3) == 0) {
        input->saved = input->pos;
        mp_pad_history_bit_total += input->pos + 4;
        mp_pad_history_frame_total += 4;
        input->pos = 0;
    } else {
        input->saved = -1;
    }
}
/* localdecomp:end func_L39_0066EF48 */

/* localdecomp:start func_L39_0066F260 */
typedef struct {
    u16 hdr[4];
    u8 bits[0x28];
} PadHistoryBlock;

typedef struct {
    u8 pad0[2];
    u8 lo;
    u8 hi;
    u8 pad4[0x10];
} PadFrameBuffer;

extern s32 bits_read(u8 *, s32 *, u8);
extern u8 mp_neutral_pad_frame[0x14] __attribute__((section(".sdata")));
__asm__(".extern D_L39_002463A8, 8");

/* Unpacks a block of four frames of pad input into the four 0x14-byte pad buffers; mask has a
   bit per frame whose buttons changed. Also copies the 0x11 bytes that follow the block to +0x50
   and returns the block's length. */
s32 pad_history_unpack(u8 changed_mask, PadFrameBuffer *frames) {
    PadHistoryBlock packed;
    u16 buttons;
    s32 bitpos;
    s32 prev_buttons;
    u16 *buttons_ptr;
    s32 i;
    s32 changes;
    s32 end_flag;
    s32 start_pos;
    s32 length;
    u8 *stream;
    s32 k;
    s32 m;

    copy_memory_aligned((char *)&packed, (char *)frames, 0x30);
    copy_memory_aligned((char *)&frames[0], (char *)mp_neutral_pad_frame, 0x14);
    copy_memory_aligned((char *)&frames[1], (char *)mp_neutral_pad_frame, 0x14);
    copy_memory_aligned((char *)&frames[2], (char *)mp_neutral_pad_frame, 0x14);
    copy_memory_aligned((char *)&frames[3], (char *)mp_neutral_pad_frame, 0x14);
    copy_memory_aligned((char *)frames + 6, (char *)&packed.hdr[0], 2);
    copy_memory_aligned((char *)frames + 0x1A, (char *)&packed.hdr[1], 2);
    copy_memory_aligned((char *)frames + 0x2E, (char *)&packed.hdr[2], 2);
    copy_memory_aligned((char *)frames + 0x42, (char *)&packed.hdr[3], 2);
    stream = packed.bits;
    prev_buttons = 0xFFFF;
    buttons_ptr = &buttons;
    bitpos = 0;
    buttons = prev_buttons;
    for (i = 0; i < 4; i++) {
        k = i;
        if (i > 0) {
            m = i - 1;
            prev_buttons = frames[m].lo | (frames[m].hi << 8);
        } else {
            bitpos = 0;
        }
        buttons = prev_buttons;
        if ((changed_mask >> i) & 1) {
            start_pos = bitpos;
            changes = 0;
            do {
                changes++;
                buttons ^= 1 << bits_read(stream, &bitpos, 4);
                end_flag = bits_read(stream, &bitpos, 1) != 0;
            } while (end_flag == 0 && changes < 3);
            if (changes == 3 && end_flag == 0) {
                bitpos = start_pos;
                buttons = 0;
                buttons |= bits_read(stream, &bitpos, 4) << 12;
                bits_read(stream, &bitpos, 1);
                buttons |= bits_read(stream, &bitpos, 4) << 8;
                bits_read(stream, &bitpos, 1);
                buttons |= bits_read(stream, &bitpos, 4) << 4;
                bits_read(stream, &bitpos, 1);
                buttons |= bits_read(stream, &bitpos, 4);
            }
        }
        copy_memory_aligned((char *)frames + k * 0x14 + 2, (char *)buttons_ptr, 2);
    }
    length = (s32)mp_ceilf(bitpos * 0.125f) + 8;
    copy_memory_aligned((char *)frames + 0x50, (char *)&packed + length, 0x11);
    return length;
}
/* localdecomp:end func_L39_0066F260 */

/* localdecomp:start func_L39_0066F558 */
/* Maps four damage source classes (0x109F, 0x109A, 0x109D, 0x1A1B) to the codes -10 to -7 used
   in place of a killer's player index; -1 otherwise. */
/* Retail case-block order: 0x109F, 0x109A, 0x109D, 0x1A1B (fixes block layout). */
s32 kill_source_code_from_class(s32 moby_class) {
    switch (moby_class) {
    case 0x109F: return -10;
    case 0x109A: return -9;
    case 0x109D: return -8;
    case 0x1A1B: return -7;
    default: return -1;
    }
}
/* localdecomp:end func_L39_0066F558 */

/* localdecomp:start func_L39_0066F5C0 */
/* Turns a killer code from -10 to -7 into an index from 0 to 3; -1 for anything else. */
s32 kill_source_index(s32 code)
{
    switch (code) {
    case -10: return 0;
    case -9: return 1;
    case -8: return 2;
    case -7: return 3;
    }
    return -1;
}
/* localdecomp:end func_L39_0066F5C0 */

/* localdecomp:start func_L39_0066F628 */
typedef struct {
    char pad0[0x40];
    s32 f40[8];
    s32 f60[8];
    s32 f80;
    s32 f84;
    s32 f88[8];
    s32 fA8[8];
    s32 fC8[8];
    s32 fE8[8];
    s32 f108;
    char pad10C[0x168 - 0x10C];
    s32 f168;
} S_0066F628_A;

typedef struct {
    s32 f0[64];
    s32 f100;
    s32 f104;
    s32 f108;
} S_0066F628_B;

typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
    u16 f18[8][2];
    u8 f38[8];
    u8 f40[8];
    u8 f48[8];
    u8 f50[8];
    s32 f58[8];
    char f78[0x120];
    u16 f198[8];
    s32 f1A8;
    struct { s32 a, b, c, d, e; } e[3];
    s32 f1E8, f1EC, f1F0, f1F4;
    s32 f1F8[2];
    s32 f200, f204, f208;
    S_0066F628_A *f20C;
    s32 f210;
    S_0066F628_B *f214;
} S_0066F628_G;

typedef struct { char pad[0xB8]; u8 fB8; } S_0066F628_C;

extern S_0066F628_G mp_score_table;
extern s32 mp_status_message_count;
extern S_0066F628_C mp_network_state;
extern s32 current_level_mp;
extern void mp_memset(void *, s32, s32);

/* Initializes the match state from the time limit, team data, scores and spawn point list, and
   works out how many of the best spawn points to choose among (8 or less, or a third of them if
   more). */
void mp_match_state_init(s32 time_limit, S_0066F628_A *team_data, s32 scores, S_0066F628_B *spawn_list) {
    s32 i, j, k, l, m, n, min_candidates, third;
    mp_score_table.f0 = time_limit;
    mp_score_table.f4 = -1;
    mp_score_table.f10 = -1;
    mp_score_table.f1A8 = 0;
    mp_score_table.f1E8 = 0;
    mp_score_table.f1EC = 0;
    mp_score_table.fC = 0;
    mp_score_table.f14 = 0;
    mp_score_table.f1F0 = 0;
    mp_score_table.f1F4 = 0;
    mp_status_message_count = 0;
    for (j = 2; j >= 0; j--) mp_score_table.e[j].d = 0;
    for (k = 0; k < 8; k++) {
        if (team_data->f60[k] != -1) mp_score_table.f1F4++;
    }
    for (l = 1; l >= 0; l--) mp_score_table.f1F8[l] = 0;
    for (i = 0; i < 8; i++) {
        mp_score_table.f18[i][0] = 0;
        mp_score_table.f18[i][1] = 0;
        mp_score_table.f58[i] = 0;
        mp_score_table.f38[i] = 0;
        mp_score_table.f40[i] = 0;
        mp_score_table.f48[i] = 0;
        mp_score_table.f50[i] = 0;
        mp_score_table.f198[i] = 0;
    }
    mp_network_state.fB8 = 0;
    mp_score_table.f200 = 0;
    mp_score_table.f204 = 0;
    mp_score_table.f208 = 0;
    mp_memset(mp_score_table.f78, 0, 0x120);
    mp_score_table.f20C = team_data;
    mp_score_table.f210 = scores;
    mp_score_table.f214 = spawn_list;
    for (i = 0; i < 8; i++) {
        mp_score_table.f20C->f88[i] = 6;
        mp_score_table.f20C->fA8[i] = -1;
        mp_score_table.f20C->fE8[i] = 100;
        if (mp_score_table.f20C->f40[i] != -1) mp_score_table.f20C->f168++;
    }
    mp_score_table.f20C->f88[mp_score_table.f20C->f80] = 0;
    mp_score_table.f20C->fC8[mp_score_table.f20C->f80] = 0;
    mp_score_table.f20C->fE8[mp_score_table.f20C->f80] = 100;
    mp_score_table.f20C->f88[mp_score_table.f20C->f84] = 1;
    mp_score_table.f20C->fC8[mp_score_table.f20C->f84] = 1;
    mp_score_table.f20C->fE8[mp_score_table.f20C->f84] = 100;
    mp_score_table.f214->f104 = 0;
    min_candidates = 8;
    if (mp_score_table.f214->f108 <= min_candidates) {
        n = 0;
        for (m = 0; m < 64; m++) {
            if (mp_score_table.f214->f0[m] != -1) n++;
        }
        if ((u32)(current_level_mp - 0x2E) <= 3) min_candidates = 4;
        third = (s32)((f32)n * 0.33f);
        mp_score_table.f214->f108 = (min_candidates < third) ? third : min_candidates;
    }
}
/* localdecomp:end func_L39_0066F628 */
