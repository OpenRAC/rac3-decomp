#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004D7378 */
extern void packet_set_gs_register(s32, unsigned long);
extern void sky_draw_and_set_depth_test();

extern void sky_draw_begin(void);
extern void sky_draw_shells(void);
extern void do_gif_paging(void);
extern s32 depth_buffer_address[];
/* Runs the three GIF paging routines, then writes the GS registers TEST_1 (0x5360B) and ZBUF_1
   (depth buffer at the address in `depth_buffer_address`, 24-bit). */
void sky_draw_and_set_depth_test(void) {
    sky_draw_begin();
    sky_draw_shells();
    do_gif_paging();
    packet_set_gs_register(0x47, 0x5360B);
    packet_set_gs_register(0x4E, (depth_buffer_address[0] >> 13) | 0x1000000);
}
/* localdecomp:end func_L01_004D7378 */
