#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_00492F60 */
extern u8 D_L01_001D91C0;
__asm__(".extern D_L01_001D91C0, 1");
extern s16 D_L01_001D91C2;
__asm__(".extern D_L01_001D91C2, 2");
extern f32 D_L01_001D91C4;
__asm__(".extern D_L01_001D91C4, 4");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern u8 *class_vtable_get_kind0(s32, s32);
extern void message_box_draw(s32);
extern void fill_screen_rgba_us(s32, s32, s32, s32);
extern void pause_menu_screen_post_draw(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ void *unk_08;
} ClassMessageScreenPostDrawData;


/* Per-frame check of a mode byte: in mode 1 (when `level_current_us` is 7) calls a record's callback and
 * passes its result on, or clears the mode on -1; in mode 2 applies a screen fade scaled to 255;
 * then calls `pause_menu_screen_post_draw`. */
void class_message_screen_post_draw_us(void) {
    s32 r;
    ClassMessageScreenPostDrawData *p;

    if (D_L01_001D91C0 == 1) {
        if (level_current_us == 7) {
            p = class_vtable_get_kind0(0x1AD1, 0xC);
            if (p != 0) {
                r = ((s32(*)(void)) p->unk_08)();
                if (r != -1) {
                    message_box_draw(r);
                } else {
                    D_L01_001D91C0 = 0;
                }
            }
        }
    } else if (D_L01_001D91C0 == 2) {
        fill_screen_rgba_us(0, 0, 0, (s32)((f32)D_L01_001D91C2 / D_L01_001D91C4 * 255.0f));
    }
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_00492F60 */
