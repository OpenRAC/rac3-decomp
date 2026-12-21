#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_init_memory_slots */
/* from rac1-decomp's InitMemSlots (initonce.c), the slot table and its sizes adapted */
extern void func_0011D534(void *, s32, s32);
extern s32 mp_memory_slots[];
extern u8 mp_packet_alignment_anchor[];
extern u8 mp_high_memory_base[];
extern u8 mp_high_memory_end[];
extern s32 mp_packet_buffer_size;
__asm__(".extern mp_packet_buffer_size, 16");

/* mp_init_memory_slots: Clear the slot map and partition memory into two packet buffers, a one
   MiB workspace and high memory reservations. */
void mp_init_memory_slots(void) {
    s32 base;
    s32 packetBytes;
    s32 secondBuffer, workspace, assets;
    s32 highBase, scratch, hudBase;
    s32 highEnd;

    func_0011D534(mp_memory_slots, 0, 0xA0);
    mp_memory_slots[0] = 0;
    base = (s32)mp_packet_alignment_anchor & 0xFFFFF000;
    packetBytes = mp_packet_buffer_size;
    mp_memory_slots[3] = base;
    secondBuffer = base + packetBytes;
    mp_memory_slots[4] = secondBuffer;
    workspace = secondBuffer + packetBytes;
    mp_memory_slots[5] = workspace;
    assets = workspace + 0x100000;
    mp_memory_slots[6] = assets;
    highBase = (s32)mp_high_memory_base;
    highEnd = (s32)mp_high_memory_end;
    mp_memory_slots[34] = highBase;
    scratch = highBase - 0x40000;
    mp_memory_slots[33] = scratch;
    hudBase = scratch - 0x64000;
    mp_memory_slots[32] = hudBase;
    mp_memory_slots[31] = hudBase;
    mp_memory_slots[26] = assets;
    mp_memory_slots[35] = highEnd;
    mp_memory_slots[27] = hudBase;
    mp_memory_slots[36] = 0x7000000;
    mp_memory_slots[37] = 0x7100000;
    mp_memory_slots[38] = 0x7180000;
    mp_memory_slots[1] = 0x100000;
    mp_memory_slots[2] = base;
    mp_memory_slots[39] = 0x7200000;
}
/* localdecomp:end mp_init_memory_slots */

/* localdecomp:start func_00285A48 */
extern void mp_sce_cd_mmode(s32);

/* mp_set_disc_startup_mode: Send mode 2 to disc service command 0x22 while starting the front
   end. */
void func_00285A48(void) {
	mp_sce_cd_mmode(2);
}
/* localdecomp:end func_00285A48 */
