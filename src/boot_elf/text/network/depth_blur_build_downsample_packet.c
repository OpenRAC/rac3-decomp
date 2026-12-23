#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/network/depth_blur_build_downsample_packet.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void screen_effects_init(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003D9378 */
__asm__(".extern D_001D5634_003D9378, 4");
extern s32 screen_effect_width_003D9378;
extern s32 screen_effect_height_003D9378;
extern s32 depth_blur_buffer_003D9378;
extern s32 depth_blur_source_buffer_003D9378;
extern s32 depth_blur_temp_buffer_003D9378;
extern s32 depth_blur_downsample_packet_size_003D9378;
extern u8 D_001D3650_003D9378[];
extern void copy_buffer_scaled(u8 **, s32, s32, s32, s32, s32, s32);
extern void blur_buffer_256();
/* Builds the fixed packet in D_001D3650 that shrinks the screen into a 256 pixel buffer and
   blurs it twice, and stores its length in `depth_blur_downsample_packet_size`. */
void depth_blur_build_downscale(void) {
    u8 *packet;
    unsigned long *header = (unsigned long *)D_001D3650_003D9378;
    header[0] = 0x5000000000000001UL;
    header[1] = 0xEEEEEEEEEEEEEEEEUL;
    header[2] = 0;
    header[3] = 0x3F;
    header[4] = 0xA0000000A0UL;
    header[5] = 0x19;
    header[6] = 0x100000000UL;
    header[7] = 0x4F;
    header[8] = 0x60;
    header[9] = 0x15;
    header[10] = 5;
    header[11] = 9;
    packet = D_001D3650_003D9378 + 0x60;
    copy_buffer_scaled(&packet, depth_blur_source_buffer_003D9378, screen_effect_width_003D9378, screen_effect_height_003D9378, depth_blur_buffer_003D9378, 0x100, 0x100);
    blur_buffer_256(&packet, depth_blur_buffer_003D9378, depth_blur_temp_buffer_003D9378);
    blur_buffer_256(&packet, depth_blur_buffer_003D9378, depth_blur_temp_buffer_003D9378);
    depth_blur_downsample_packet_size_003D9378 = packet - D_001D3650_003D9378;
}
/* localdecomp:end func_003D9378 */

extern s32 screen_effect_width_003D94B8;
extern s32 screen_effect_height_003D94B8;
extern s32 depth_blur_buffer_003D94B8;
extern s32 depth_blur_composite_packet_size_003D94B8;
extern u8 depth_blur_composite_packet[];
extern s32 emit_depth_rectangle();
extern void draw_buffer_to_screen(u8 **, s32, s32, s32, s32, s32, s32);
/* localdecomp:start func_003D94B8 */
__asm__(".extern D_001D5600_003D94B8, 16");
__asm__(".extern D_001D5604_003D94B8, 16");
__asm__(".extern D_001D5628_003D94B8, 16");
__asm__(".extern D_001D55FC_003D94B8, 16");
extern s32 front_emit_invert_depth();
extern s32 front_emit_depth_to_alpha();
/* Builds the fixed packet in `depth_blur_composite_packet` that turns depth into frame alpha and then draws the
   blurred screen over the frame weighted by that alpha (probably a depth-of-field effect), and
   stores its length in `depth_blur_composite_packet_size`. */
void depth_blur_build_composite(void) {
    u8 *packet;
    packet = depth_blur_composite_packet;
    front_emit_invert_depth(&packet, screen_effect_width_003D94B8, screen_effect_height_003D94B8, screen_effect_width_003D94B8 >> 6, 0, 0, (screen_effect_width_003D94B8 + 1) << 4, (screen_effect_height_003D94B8 + 1) << 4);
    front_emit_depth_to_alpha(&packet, 1);
    emit_depth_rectangle(&packet, screen_effect_width_003D94B8, screen_effect_height_003D94B8, screen_effect_width_003D94B8 >> 6, 0, 0, (screen_effect_width_003D94B8 + 1) << 4, (screen_effect_height_003D94B8 + 1) << 4, 0xFF82FF);
    draw_buffer_to_screen(&packet, depth_blur_buffer_003D94B8, 0x100, 0x100, 0, 1, 0x80);
    depth_blur_composite_packet_size_003D94B8 = (s32)packet - (s32)depth_blur_composite_packet;
}
/* localdecomp:end func_003D94B8 */

/* localdecomp:start func_003D95A8 */
__asm__(".extern D_001D5634, 4");
__asm__(".extern D_001D5630, 4");
extern s32 vram_reserve();
extern void depth_blur_build_downscale(void);
extern void depth_blur_build_composite(void);
extern s32 depth_blur_temp_buffer;
extern s32 depth_blur_source_buffer;
extern s32 depth_blur_buffer;
extern s32 gs_frame_buffer_address[];
extern s32 screen_effect_ready_flags;
/* Allocates the two small buffers of the depth blur, takes the frame buffer address from
   `gs_frame_buffer_address`, builds both packets and sets bit 1 of `screen_effect_ready_flags`. */
void depth_blur_init(void) {
    s32 vram_cursor[4];
    vram_cursor[0] = 0x37C000;
    depth_blur_temp_buffer = vram_reserve(vram_cursor, 0x40000);
    depth_blur_buffer = vram_reserve(vram_cursor, 0x40000);
    depth_blur_source_buffer = gs_frame_buffer_address[0];
    depth_blur_build_downscale();
    depth_blur_build_composite();
    screen_effect_ready_flags |= 2;
}
/* localdecomp:end func_003D95A8 */

/* localdecomp:start func_003D9618 */
extern u32 *packet_write_ptr;
extern s32 depth_blur_downsample_packet_size;
extern s32 depth_blur_composite_packet_size;
extern u8 D_001D3650[];
extern u8 depth_blur_composite_packet[];
/* Queues the two depth blur packets (D_001D3650 and `depth_blur_composite_packet`) on the DMA list. */
void depth_blur_draw(void) {
    packet_write_ptr[0] = (depth_blur_downsample_packet_size >> 4) | 0x30000000;
    packet_write_ptr[1] = (u32)D_001D3650;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = (depth_blur_downsample_packet_size >> 4) | 0x50000000;
    packet_write_ptr += 4;
    packet_write_ptr[0] = (depth_blur_composite_packet_size >> 4) | 0x30000000;
    packet_write_ptr[1] = (u32)depth_blur_composite_packet;
    packet_write_ptr[2] = 0;
    packet_write_ptr[3] = (depth_blur_composite_packet_size >> 4) | 0x50000000;
    packet_write_ptr += 4;
}
/* localdecomp:end func_003D9618 */

/* localdecomp:start func_003D96F0 */
typedef struct { u8 pad[0x150]; s16 h150; s16 h152; } ScreenSizeRecord;
extern ScreenSizeRecord screen_state;
extern s32 screen_effect_height;
extern s32 screen_effect_width;
extern void glow_init();
extern void depth_blur_init();
/* Records the screen width and height and initializes both full-screen blur effects. */
void screen_effects_init(void) {
    ScreenSizeRecord *screen = &screen_state;
    screen_effect_width = screen->h150;
    screen_effect_height = screen->h152;
    glow_init();
    depth_blur_init();
}
/* localdecomp:end func_003D96F0 */
