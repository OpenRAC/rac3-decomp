#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/buffer_pool_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct { u8 pad0[0x44]; u32 f44; s16 f48; s16 f4A; s16 f4C; s16 f4E; u8 pad50[4]; s16 f54; u8 pad56[2]; s32 f58; s32 f5C; } MusicPreloadChannel;
extern MusicPreloadChannel stream_state_003A1838;
typedef struct {
    u32 h; s16 a; s16 b; s16 c; s16 st; s16 fl; u8 pE[2]; s16 f10; u8 p12[2]; s32 f14; s32 f18; u8 p1C[4]; s32 f20; s32 f24;
} E_39CEA8;
typedef struct {
    u8 p0[4]; s16 h4; u8 b6; u8 b7; s32 f8; u8 pC[4]; s32 f10; s32 f14;
    void (*f18)(s32, s32); s32 f1C; u8 p20[4]; s32 f24; s32 f28; s16 f2C; u8 p2E[2];
    s32 f30; s32 f34; s32 f38; s16 f3C; s16 f3E; u8 p40[4];
    E_39CEA8 e[4];
} S_39CEA8;
#define D (*(S_39CEA8 *)&D_1CCFD0_003A1838)
#undef D
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void buffer_pool_init(s32);
extern s32 buffer_pool_take(s32);
typedef struct {
    char pad_0[0x74];
    s32 field_74;      
    s32 field_78;       
} TargetStruct_0037BA20;


typedef struct { u32 a; u32 b; } BufferPoolSlot;
extern BufferPoolSlot buffer_pool_slots_003BB1F0[1];
extern u8 front_end_active;
extern u8 buffer_pool_memory[];
/* localdecomp:start func_003BB1F0 */
extern TargetStruct_0037BA20 save_screen_block_003BB1F0;
extern s32 save_screen_request[];
extern s8 level_save_picture_ids[1];
typedef struct { u8 pad[0xC]; u8 *buf[4]; } S_3B5CA0_003BB1F0;
extern S_3B5CA0_003BB1F0 save_screen_block_003BB538[];
extern u8 D_002D0040[];
extern void func_0038CF58();

typedef struct { u32 a; u32 b; } E_3B5D10_003BB1F0;
extern E_3B5D10_003BB1F0 buffer_pool_slots_003BB1F0_003BB1F0[1];
extern u8 front_end_active_003BB1F0;
extern u8 buffer_pool_memory_003BB1F0[];
/* Lays out the table of up to seven pooled buffers, small (0x12C00 bytes) and large (0x4F000
   bytes), in two series: one from `buffer_pool_memory` and one counting from address 0. How many of each
   depends on `front_end_active` and layout. */
void buffer_pool_init(s32 layout) {
    s32 A, B, C, D, i, end;
    u32 main_addr = (u32)buffer_pool_memory_003BB1F0;
    u32 other_addr = 0;
    if (front_end_active_003BB1F0 != 0) {
        A = 0; B = 0; C = 1; D = 0;
    } else if (layout == 0) {
        A = 1; B = 1; C = 0; D = 0;
    } else {
        A = 3; B = 1; C = 2; D = 1;
    }
    i = 0;
    end = A;
    for (; i < end; i++) {
        buffer_pool_slots_003BB1F0_003BB1F0[i].a = main_addr;
        buffer_pool_slots_003BB1F0_003BB1F0[i].b = 0;
        main_addr += 0x12C00;
    }
    end += B;
    for (; i < end; i++) {
        buffer_pool_slots_003BB1F0_003BB1F0[i].a = other_addr;
        buffer_pool_slots_003BB1F0_003BB1F0[i].b = 0;
        other_addr += 0x12C00;
    }
    end += C;
    for (; i < end; i++) {
        buffer_pool_slots_003BB1F0_003BB1F0[i].a = main_addr;
        buffer_pool_slots_003BB1F0_003BB1F0[i].b = 1;
        main_addr += 0x4F000;
    }
    end += D;
    for (; i < end; i++) {
        buffer_pool_slots_003BB1F0_003BB1F0[i].a = other_addr;
        buffer_pool_slots_003BB1F0_003BB1F0[i].b = 1;
        other_addr += 0x4F000;
    }
    for (; i < 7; i++) {
        buffer_pool_slots_003BB1F0_003BB1F0[i].b = 0;
        buffer_pool_slots_003BB1F0_003BB1F0[i].a = 0;
    }
}
/* localdecomp:end func_003BB1F0 */

extern void *buffer_pool_slots[];
extern u32 buffer_pool_slot_flags[];
extern s32 buffer_pool_size(s32);
extern void fill_words();
/* localdecomp:start func_003BB3A8 */
extern s32 buffer_pool_slots_003BB3A8[2];
extern s32 buffer_pool_size(s32);
extern void fill_words();

/* Takes a free pooled buffer, small for mode 0 and large otherwise, marks it in use and fills it
   with 0xDEADBEEF. Returns its address, or 0 if none is free. */
s32 buffer_pool_take(s32 mode) {
    s32 i;
    u32 *flag_base = (u32 *)&buffer_pool_slots_003BB3A8[1];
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

typedef struct { s32 id; s32 fl; } E_3B5F88;
typedef struct { u8 pad[4]; s16 f4; } S_3B5F88;
extern E_3B5F88 buffer_pool_slots_003BB468[1];
extern s32 buffer_pool_slot_flags_003BB468[2];
extern s32 buffer_pool_slot_flags_003B5F88b[2];
extern S_3B5F88 stream_state_003BB468[];
extern void disc_read_cancel();
/* localdecomp:start func_003BB468 */
typedef struct { s32 id; s32 fl; } E_3B5F88_003BB468;
typedef struct { u8 pad[4]; s16 f4; } S_3B5F88_003BB468;
/* 8-byte (small) aliases: Ps2EeAs builds each address with one adjacent lui/addiu, as retail. */
extern E_3B5F88_003BB468 buffer_pool_slots_003BB468_003BB468[1];
extern s32 buffer_pool_slot_flags_003BB468_003BB468[2];
extern s32 buffer_pool_slot_flags_003B5F88b_003BB468[2];
extern S_3B5F88_003BB468 stream_state_003BB820[];
extern void disc_read_cancel_003BB468();
/* Returns the pooled buffer at the given address to the pool; if its flag 4 is set it clears
   that first and may call `disc_read_cancel`. Always returns 0. */
s32 buffer_pool_release(s32 address) {
    s32 i;
    s32 flag_base = (s32)buffer_pool_slot_flags_003BB468_003BB468;
    for (i = 0; i < 7; i++) {
        if (buffer_pool_slots_003BB468_003BB468[i].id == address) {
            s32 *t = buffer_pool_slot_flags_003B5F88b_003BB468;
            s32 flags = *(s32 *)(flag_base + i * 8);
            if (flags & 2) {
                if (flags & 4) {
                    *(s32 *)(flag_base + i * 8) = flags ^ 4;
                    if (stream_state_003BB820->f4 != 0) disc_read_cancel_003BB468();
                }
                t[i * 2] &= ~2;
                return 0;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_003BB468 */
