#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/sky_draw_shell.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3CE2E8.c's earlier functions (tools/port_from_us.py) */
typedef struct { u8 pad[0x20]; s16 *arr[1]; } S_3C8B28;
extern S_3C8B28 *sky_data_003CE450;
extern s32 sky_shell_rotation_matrix[2];
extern void mat4_from_euler_ee(void *, void *);
extern s32 sky_shell_rotate(s32, s32);
void sky_draw_shell_003CE568(s32);
extern s32 level_frame_counter;
extern void *sky_data_003CE568;
extern s32 sky_last_draw_frame;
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
extern u32 *packet_write_ptr_003CE678;
extern u32 *sky_begin_packet_slot_003CE678;
extern u32 *D_001DA604_003CE678;
extern s32 vram_alloc_ptr_003CE678;
extern s32 vram_alloc_base_003CE678;
extern void texture_upload_queue_flush();
extern void packet_add_texflush_tex0();

LINKER_REMNANT("asm/boot_elf/remnants", func_003CE790);

/* localdecomp:start func_003CE798 */
typedef struct { u16 pad; u16 flags; } Q_3C8E70;
typedef struct { u8 pad[6]; s16 n; u8 pad2[0x18]; Q_3C8E70 *arr[1]; } SkyHeader;
extern SkyHeader *sky_data[];
extern void sky_draw_shell_gouraud(Q_3C8E70 *);
extern void sky_draw_shell_textured(Q_3C8E70 *);
/* Draws entry i of the header at `sky_data`, choosing the routine by its flag bit 0.
   Out-of-range indices are ignored. */
void sky_draw_shell(s32 i) {
    SkyHeader *header = sky_data[0];
    if (i < header->n) {
        Q_3C8E70 *entry = header->arr[i];
        if (entry->flags & 1) sky_draw_shell_gouraud(entry);
        else sky_draw_shell_textured(entry);
    }
}
/* localdecomp:end func_003CE798 */
