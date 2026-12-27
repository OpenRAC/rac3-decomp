#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003AE8E0 */
extern s32 text_get(s32);
typedef struct {
    /* 0x00 */ char b[28];
} RingGamePromptBox;
extern RingGamePromptBox ring_game_prompt_box;
extern void gui_draw_framed_message(void *buf, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern void packet_set_gs_register(s32, unsigned long);
extern void font_textures_invalidate(void);

/* Draw callback that draws text 0x16C3 in the box described by `ring_game_prompt_box`. */
void ring_game_draw_prompt(void) {
    RingGamePromptBox box = ring_game_prompt_box;
    s32 text = text_get(0x16C3);
    gui_draw_framed_message(&box, 0x80F0F0F0, text, 1, 0, -1, 0, 0, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
    font_textures_invalidate();
}
/* localdecomp:end func_L03_003AE8E0 */
