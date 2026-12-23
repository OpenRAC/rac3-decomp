#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/hud_draw.h"

typedef struct HudWidget HudWidget;
typedef struct {
    u8 pad[8];
    void (*fn8)(HudWidget *);
} HudWidgetMethods;
struct HudWidget {
    u8 pad[36];
    HudWidgetMethods *vt;
    u8 pad2[20];
};

/* localdecomp:start func_L01_004D24C0 */
typedef struct {
    u8 pad[0xB0];
    f32 fB0;
} HudDrawViewSettings;

extern HudDrawViewSettings fog_flash_view_settings;
extern s32 current_view_index;
extern s32 level_current;
extern s32 message_slots[];
extern char *hud_object;
extern s32 quick_select_ring_center_x;
__asm__(".extern D_L01_001DB784, 4");
extern s32 quick_select_ring_center_y;
extern void view_projection_setup(void);
extern void hud_player_panel_draw(char *, s32);
extern u32 hud_player_panel_alpha(void *);
extern void quick_select_ring_place(char *, s32, s32, s32, u32);
extern void front_message_box_draw(void *);
extern void hud_draw_tail_stub(void);
extern void func_L01_004D2110_004D24C0(char *);

/* Draws the HUD with the view's field of view set to 0.62, then restores it: the player's panel,
   the quick select ring (unless `message_slots` is set) with the alpha of the panel's color, and
   the message box at +0x4ED0. */
void hud_draw(char *hud) {
    f32 saved_fov;
    u32 panel_color;
    char *p;

    saved_fov = fog_flash_view_settings.fB0;
    fog_flash_view_settings.fB0 = 0.62f;
    view_projection_setup();
    func_L01_004D2110_004D24C0(hud);
    if (level_current != -2) {
        hud_player_panel_draw(hud + (current_view_index * 0xB50 + 0x18A0), current_view_index);
    }
    if (message_slots[0] == 0) {
        if (level_current != -2) {
            panel_color = hud_player_panel_alpha(hud + (current_view_index * 0xB50 + 0x18A0));
            quick_select_ring_place(hud, current_view_index, quick_select_ring_center_x, quick_select_ring_center_y, panel_color >> 24);
        }
    }
    p = hud_object;
    *(s32 *)(p + 0x24DD4) = 0;
    *(s32 *)(p + 0x24DD8) = 0;
    front_message_box_draw(hud + 0x4ED0);
    hud_draw_tail_stub();
    fog_flash_view_settings.fB0 = saved_fov;
    view_projection_setup();
}
/* localdecomp:end func_L01_004D24C0 */
