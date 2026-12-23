#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00677EF0 */
extern void texture_paging_begin_mp(s32);
extern void draw_splash_backdrop_mp(void);
extern void draw_splash_caption_mp(void);
extern void dma_close_draw_section(void);
/* Draws the loading splash: the scrolling backdrop and the pulsing caption. */
void draw_loading_splash_mp(void) {
    texture_paging_begin_mp(1);
    draw_splash_backdrop_mp();
    draw_splash_caption_mp();
    dma_close_draw_section();
}
/* localdecomp:end func_L39_00677EF0 */
