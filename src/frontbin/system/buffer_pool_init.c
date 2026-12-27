#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/buffer_pool_init.h"
#include "structs/globals_system.h"
#include "structs/system_types.h"
#include "structs/stream.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern struct StreamState stream_state_003A1838;
#define D (*(StreamUpdateState *)&D_1CCFD0_003A1838)
#undef D
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void buffer_pool_init(s32);
extern s32 buffer_pool_take(s32);


/* localdecomp:start func_003BB1F0 */

extern struct BufferPoolSlots buffer_pool_slots_003BB1F0_003BB1F0[1];
extern u8 front_end_active;
extern u8 buffer_pool_memory[];
/* Lays out the table of up to seven pooled buffers, small (0x12C00 bytes) and large (0x4F000
   bytes), in two series: one from `buffer_pool_memory` and one counting from address 0. How many of each
   depends on `front_end_active` and layout. */
void buffer_pool_init(s32 layout) {
    s32 A, B, C, D, i, end;
    u32 main_addr = (u32)buffer_pool_memory;
    u32 other_addr = 0;
    if (front_end_active != 0) {
        A = 0; B = 0; C = 1; D = 0;
    } else if (layout == 0) {
        A = 1; B = 1; C = 0; D = 0;
    } else {
        A = 3; B = 1; C = 2; D = 1;
    }
    i = 0;
    end = A;
    for (; i < end; i++) {
        buffer_pool_slots_003BB1F0_003BB1F0[i].id = main_addr;
        buffer_pool_slots_003BB1F0_003BB1F0[i].unk_04 = 0;
        main_addr += 0x12C00;
    }
    end += B;
    for (; i < end; i++) {
        buffer_pool_slots_003BB1F0_003BB1F0[i].id = other_addr;
        buffer_pool_slots_003BB1F0_003BB1F0[i].unk_04 = 0;
        other_addr += 0x12C00;
    }
    end += C;
    for (; i < end; i++) {
        buffer_pool_slots_003BB1F0_003BB1F0[i].id = main_addr;
        buffer_pool_slots_003BB1F0_003BB1F0[i].unk_04 = 1;
        main_addr += 0x4F000;
    }
    end += D;
    for (; i < end; i++) {
        buffer_pool_slots_003BB1F0_003BB1F0[i].id = other_addr;
        buffer_pool_slots_003BB1F0_003BB1F0[i].unk_04 = 1;
        other_addr += 0x4F000;
    }
    for (; i < 7; i++) {
        buffer_pool_slots_003BB1F0_003BB1F0[i].unk_04 = 0;
        buffer_pool_slots_003BB1F0_003BB1F0[i].id = 0;
    }
}
/* localdecomp:end func_003BB1F0 */

extern s32 buffer_pool_size(s32);
extern void fill_words();
/* localdecomp:start func_003BB3A8 */
extern s32 buffer_pool_slots_003BB3A8[2];

/* Takes a free pooled buffer, small for mode 0 and large otherwise, marks it in use and fills it
   with 0xDEADBEEF. Returns its address, or 0 if none is free. */
s32 buffer_pool_take(s32 mode) {
    s32 i;
    u32 *flag_base = &buffer_pool_slots_003BB3A8[1];
    for (i = 0; i < 7; i++) {
        u32 f = mode ? (((u8 *)flag_base)[i * 8] ^ 1) : flag_base[i * 2];
        if (!(f & 1) && buffer_pool_slots_003BB3A8[i * 2] != 0) {
            u32 *flags = (u32 *)(i * 8 + (s32)flag_base);
            if (!(*flags & 2)) {
                s32 size;
                *flags |= 2;
                size = buffer_pool_size(buffer_pool_slots_003BB3A8[i * 2]);
                fill_words(buffer_pool_slots_003BB3A8[i * 2], 0xDEADBEEF, size);
                return buffer_pool_slots_003BB3A8[i * 2];
            }
        }
    }
    return 0;
}
/* localdecomp:end func_003BB3A8 */

/* localdecomp:start func_003BB468 */
/* 8-byte (small) aliases: Ps2EeAs builds each address with one adjacent lui/addiu, as retail. */
extern struct BufferPoolSlots buffer_pool_slots_003BB468_003BB468[1];
extern s32 buffer_pool_slot_flags_003BB468_003BB468[2];
extern s32 buffer_pool_slot_flags_003B5F88b_003BB468[2];
extern StreamState stream_state_003BB820[];
extern void disc_read_cancel();

typedef struct {
    /* 0x00 */ s32 flags;
    /* 0x04 */ u8 pad_04[0x4];
} BufferPoolInitFlagBaseEntry;

/* Returns the pooled buffer at the given address to the pool; if its flag 4 is set it clears
   that first and may call `disc_read_cancel`. Always returns 0. */
s32 buffer_pool_release(s32 address) {
    s32 i;
    s32 flag_base = (s32)buffer_pool_slot_flags_003BB468_003BB468;
    for (i = 0; i < 7; i++) {
        if (buffer_pool_slots_003BB468_003BB468[i].id == address) {
            s32 *t = buffer_pool_slot_flags_003B5F88b_003BB468;
            s32 flags = ((BufferPoolInitFlagBaseEntry *)flag_base)[i].flags;
            if (flags & 2) {
                if (flags & 4) {
                    ((BufferPoolInitFlagBaseEntry *)flag_base)[i].flags = flags ^ 4;
                    if (stream_state_003BB820->read_status != 0) disc_read_cancel();
                }
                t[i * 2] &= ~2;
                return 0;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_003BB468 */
