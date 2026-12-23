#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/dispatch_mpeg_cb_nodata.h"

/* localdecomp:start func_L01_00403B68 */
extern s32 draw_layer_mask;
extern void draw_frame(s32);

/* Sets the enabled draw layers to 0x100FF and draws a frame of view 0. */
void func_L01_00403B68(void) {
    draw_layer_mask = 0x100FF;
    draw_frame(0);
}
/* localdecomp:end func_L01_00403B68 */

/* localdecomp:start func_L01_00403B90 */
extern s32 draw_layer_mask;
extern void draw_frame(s32);

/* Sets the enabled draw layers to 80 (0x50) and draws a frame of view 0. */
void func_L01_00403B90(void) {
    draw_layer_mask = 80;
    draw_frame(0);
}
/* localdecomp:end func_L01_00403B90 */

/* localdecomp:start func_L01_00403BB8 */
extern s32 draw_layer_mask;
extern void queue_clear_packet(s32);
extern void draw_frame(s32);

/* Calls `queue_clear_packet`(0), sets the enabled draw layers to 127 (0x7F) and draws a frame of view
   0. */
void func_L01_00403BB8(void) {
    queue_clear_packet(0);
    draw_layer_mask = 127;
    draw_frame(0);
}
/* localdecomp:end func_L01_00403BB8 */

/* localdecomp:start func_L01_00403BE8 */
extern s32 overlay_screen_shows_world(void);
extern void overlay_draw(void);
extern void queue_clear_packet(s32);
extern void draw_frame(s32);
extern s32 D_L01_001DBCC4[];
extern s32 D_L01_001DBCBC;
extern s32 draw_layer_mask_00403BE8[];

/* When `overlay_screen_shows_world` returns 1, draws a frame of view 0 with draw layers 0x100FF; calls
   `overlay_draw` in any case. */
void overlay_screen_draw_frame(void) {
    if (overlay_screen_shows_world() == 1) {
        queue_clear_packet(0);
        draw_layer_mask_00403BE8[0] = 0x100FF;
        D_L01_001DBCBC = D_L01_001DBCC4[0];
        draw_frame(0);
    }
    overlay_draw();
}
/* localdecomp:end func_L01_00403BE8 */

/* localdecomp:start func_L01_00403C48 */
extern s32 draw_layer_mask;
extern void queue_clear_packet(s32);
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void draw_frame(s32);

/* Blacks out the screen, sets the enabled draw layers to 240 (0xF0) and draws a frame of view 0. */
void draw_frame_blacked_out(void) {
    queue_clear_packet(0);
    fill_screen_rgba(0, 0, 0, 128);
    draw_layer_mask = 240;
    draw_frame(0);
}
/* localdecomp:end func_L01_00403C48 */

/* localdecomp:start func_L01_00403C88 */
extern void func_L01_004CB540_00403C88(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void begin_dma_section(s32);
extern void pause_menu_draw_background(void);
extern void gui_run_callbacks_before_draw(void);
extern void front_gui_draw_context(s32);
extern void gui_run_callbacks_after_draw(void);
extern void dma_close_draw_section(void);

/* Sets the GS pixel test and runs a fixed chain of drawing calls, from fx_frame_reset to
   DoGifPaging. */
void func_L01_00403C88(void) {
    func_L01_004CB540_00403C88(0);
    packet_set_gs_register(71, 0x33001UL);
    begin_dma_section(0);
    pause_menu_draw_background();
    gui_run_callbacks_before_draw();
    front_gui_draw_context(0);
    gui_run_callbacks_after_draw();
    dma_close_draw_section();
}
/* localdecomp:end func_L01_00403C88 */
