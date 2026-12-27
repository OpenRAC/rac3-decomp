#include "common.h"
#include "names/us/boot_elf.h"

typedef struct {
    u8 unk_00[0x18];
    void (*unk_18)(void *);
    u8 p1c[0x74];
} S_396B30;

/* localdecomp:start func_U_00396B30 */
extern S_396B30 D_U_00331B60[];
extern s32 D_U_001D9F40;
extern s32 D_001D9F3C_00396B30;
extern s32 letterbox_active_us;
extern s32 D_U_001D9F14;
extern s32 D_U_001D9E80;
/* Retail addresses these two globals both absolutely and through $gp. */
extern s32 D_001D9E78_00396B30;
extern s32 D_001D9E7C_00396B30;
extern s32 D_U_001D9E78;
__asm__(".extern D_U_001D9E78, 4");
extern s32 D_U_001D9E7C;
__asm__(".extern D_U_001D9E7C, 4");
extern s32 game_mode_us;
__asm__(".extern D_U_001D5B94, 4");

/* Draws the HUD widgets through each slot's draw callback. Then, while
   `front_hud_fade_level_timer` or `front_hud_fade_level` is nonzero and `game_mode` is 0, steps
   the level `front_hud_fade_level` up to 0x80 as long as the timer `front_hud_fade_level_timer`
   runs, and back down to 0 after. When `front_gui_hidden` or `front_letterbox_requested` is set
   it draws nothing and just clears `front_gui_hidden`. */
void hud_widgets_draw_boot_us(void) {
    S_396B30 *p;
    s32 i;
    if (D_U_001D9F40 || letterbox_active_us) {
        (&D_001D9F3C_00396B30)[1] = 0;
        return;
    }
    D_U_001D9F14 = 0xFFFFF0;
    p = D_U_00331B60;
    for (i = 12; i >= 0; i--) {
        if (p->unk_18) p->unk_18(p);
        p++;
    }
    if (D_001D9E78_00396B30 || D_001D9E7C_00396B30) {
        if (game_mode_us == 0) {
            if (D_001D9E78_00396B30) {
                D_U_001D9E7C += 0x10;
                if (D_U_001D9E7C > 0x80) D_U_001D9E7C = 0x80;
            } else {
                D_U_001D9E7C -= 0x10;
                if (D_U_001D9E7C < 0) D_001D9E7C_00396B30 = 0;
            }
            if (D_001D9E78_00396B30) D_001D9E78_00396B30 = D_001D9E78_00396B30 - 1;
            if (D_001D9E78_00396B30 == 1000) D_U_001D9E78 = 0;
            return;
        }
    }
    D_U_001D9E80 = 100;
}
/* localdecomp:end func_U_00396B30 */
