#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/sky_draw_begin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void sky_draw_begin(void);
/* --- end of declarations from other files --- */

/* declarations of 3CE2E8.c's earlier functions (tools/port_from_us.py) */
typedef struct { u8 pad[0x20]; s16 *arr[1]; } S_3C8B28;
extern S_3C8B28 *sky_data_003CE450;
extern s32 sky_shell_rotation_matrix[2];
extern void mat4_from_euler_ee(void *, void *);
extern s32 sky_shell_rotate(s32, s32);
void sky_draw_shell(s32);
extern s32 level_frame_counter;
extern void *sky_data_003CE568;
extern s32 sky_last_draw_frame;

/* localdecomp:start func_003CE608 */
typedef struct Config_003C8CE0 {
    unsigned char padding[0xC];
    short count;
    unsigned char padding2[2];
    unsigned char *buffer;
} Config_003C8CE0;

extern int packet_write_ptr;
extern Config_003C8CE0 *sky_data_003CE608;
extern int sky_begin_packet_slot;
extern int vram_alloc_base;
extern int vram_alloc_ptr;
extern int texture_upload_count;
__asm__(".extern D_001D9BFC, 4");

/* Starts that pass: reserves a slot in the DMA chain, switches `vram_alloc_ptr` to `vram_alloc_base` and
   clears the first 8 bytes of each 16-byte record in the buffer of `sky_data`. */
void sky_draw_begin(void) {
    register int value __asm__("$2");
    register int index __asm__("$5");
    register Config_003C8CE0 *config __asm__("$6");
    register int address __asm__("$3");
    register int count __asm__("$4");

    value = packet_write_ptr;
    index = 0;
    config = sky_data_003CE608;
    sky_begin_packet_slot = value;
    address = vram_alloc_base;
    value += 0x10;
    count = config->count;
    packet_write_ptr = value;
    vram_alloc_ptr = address;
    texture_upload_count = 0;
    if (count > 0) {
        do {
            value = (int)config->buffer;
            address = index * 0x10;
            index++;
            address += value;
            __asm__ volatile("" : "+r"(address));
            *(unsigned long *)address = 0;
            value = config->count;
        } while (index < value);
    }
}
/* localdecomp:end func_003CE608 */
