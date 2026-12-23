#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/buffer_pool_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void buffer_pool_init(s32);
extern s32 buffer_pool_take(s32);
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */
extern s32 screen_request_code[];
typedef struct {
    char pad_0[0x74];
    s32 field_74;      
    s32 field_78;       
} ScreenRequestState;
extern ScreenRequestState save_screen_request_block;
extern s32 screen_request_code[];
extern s8 level_save_picture_ids[1];
typedef struct { u8 pad[0xC]; u8 *buf[4]; } SaveListTextBuffers;
extern SaveListTextBuffers save_screen_request_block_003BB538[];
extern u8 D_002D0040[];
extern void fill_words();

/* localdecomp:start func_003BB5A8 */
typedef struct { u32 a; u32 b; } BufferPoolSlot;
extern BufferPoolSlot buffer_pool_slots_003BB5A8[1];
extern u8 front_end_active;
extern u8 buffer_pool_memory[];
/* Lays out the table of seven reusable buffers: small ones (0x12C00 bytes) and large ones
   (0x4F000 bytes), taken from `buffer_pool_memory` and from a second region starting at address 0. How
   many of each depends on `front_end_active` and arg; unused entries are cleared. */
void buffer_pool_init(s32 arg) {
    s32 A, B, C, D, slot, limit;
    u32 main_addr = (u32)buffer_pool_memory;
    u32 other_addr = 0;
    if (front_end_active != 0) {
        A = 0; B = 0; C = 1; D = 0;
    } else if (arg == 0) {
        A = 1; B = 1; C = 0; D = 0;
    } else {
        A = 3; B = 1; C = 2; D = 1;
    }
    slot = 0;
    limit = A;
    for (; slot < limit; slot++) {
        buffer_pool_slots_003BB5A8[slot].a = main_addr;
        buffer_pool_slots_003BB5A8[slot].b = 0;
        main_addr += 0x12C00;
    }
    limit += B;
    for (; slot < limit; slot++) {
        buffer_pool_slots_003BB5A8[slot].a = other_addr;
        buffer_pool_slots_003BB5A8[slot].b = 0;
        other_addr += 0x12C00;
    }
    limit += C;
    for (; slot < limit; slot++) {
        buffer_pool_slots_003BB5A8[slot].a = main_addr;
        buffer_pool_slots_003BB5A8[slot].b = 1;
        main_addr += 0x4F000;
    }
    limit += D;
    for (; slot < limit; slot++) {
        buffer_pool_slots_003BB5A8[slot].a = other_addr;
        buffer_pool_slots_003BB5A8[slot].b = 1;
        other_addr += 0x4F000;
    }
    for (; slot < 7; slot++) {
        buffer_pool_slots_003BB5A8[slot].b = 0;
        buffer_pool_slots_003BB5A8[slot].a = 0;
    }
}
/* localdecomp:end func_003BB5A8 */

extern void *buffer_pool_slots[];
extern u32 buffer_pool_slot_flags[];
extern s32 buffer_pool_size(s32);
extern void fill_words();
/* localdecomp:start func_003BB760 */
extern s32 buffer_pool_slots_003BB760[2];
extern u32 buffer_pool_slot_flags_003BB760[2];
/* Takes a free buffer of the small class (mode 0) or large class (otherwise), marks it in use,
   fills it with 0xDEADBEEF and returns its address, or 0 if none is free. */
s32 buffer_pool_take(s32 mode) {
    extern s32 buffer_pool_size(s32);
    extern void fill_words();
    s32 slot;
    u32 *flags_base=(u32 *)&buffer_pool_slots_003BB760[1];
    for(slot=0;slot<7;slot++) {
        u32 class_bits=mode ? (((u8 *)flags_base)[slot*8]^1) : flags_base[slot*2];
        if(!(class_bits&1) && buffer_pool_slots_003BB760[slot*2]!=0) {
            u32 *flags=(u32 *)(slot*8+(s32)flags_base);
            if(!(*flags&2)) {
                s32 size;
                *flags|=2;
                size=buffer_pool_size(buffer_pool_slots_003BB760[slot*2]);
                fill_words(buffer_pool_slots_003BB760[slot*2],0xDEADBEEF,size);
                return buffer_pool_slots_003BB760[slot*2];
            }
        }
    }
    return 0;
}
/* localdecomp:end func_003BB760 */

/* localdecomp:start func_003BB820 */
typedef struct { s32 id; s32 fl; } E_3B5F88;
typedef struct { u8 pad[4]; s16 f4; } MusicStreamView;
/* 8-byte (small) aliases: Ps2EeAs builds each address with one adjacent lui/addiu, as retail. */
extern E_3B5F88 buffer_pool_slots_003BB820[1];
extern s32 buffer_pool_slot_flags_003BB820[2];
extern s32 buffer_pool_slot_flags_003B5F88b[2];
extern MusicStreamView sound_stream_state[];
extern void disc_read_cancel();
/* Releases the in-use buffer at the given address; if the entry also has bit 2 set it clears it
   and, when D_1CCFD0+4 is nonzero, calls `disc_read_cancel`. Always returns 0. */
s32 buffer_pool_release(s32 address) {
    s32 slot;
    s32 flags_base = (s32)buffer_pool_slot_flags_003BB820;
    for (slot = 0; slot < 7; slot++) {
        if (buffer_pool_slots_003BB820[slot].id == address) {
            s32 *t = buffer_pool_slot_flags_003B5F88b;
            s32 flags = *(s32 *)(flags_base + slot * 8);
            if (flags & 2) {
                if (flags & 4) {
                    *(s32 *)(flags_base + slot * 8) = flags ^ 4;
                    if (sound_stream_state->f4 != 0) disc_read_cancel();
                }
                t[slot * 2] &= ~2;
                return 0;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_003BB820 */
