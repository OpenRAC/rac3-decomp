#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_update_step.h"

typedef struct { int a, b, c; } T;

/* localdecomp:start func_L39_0067C948 */
/*
 * Menu update step. Runs `net_update`, `mp_card_poll`, `gui_sources_update`, `front_gui_update_context`(0)
 * and sound_update_mp (`sound_update_mp`). Then picks the current menu object (`mp_menu_manager`
 * when `mp_lobby_context` is set, after `mp_lobby_update` on it, else `mp_menu_stack`) and, if there is
 * one, calls its virtual method at +0xE8 of the class at +0x60 (the menu's per-frame update).
 */
__asm__(".extern D_L39_0024D760, 16");
extern void *mp_lobby_context;
typedef struct { u8 pad[0xE8]; void (*m)(void *); } MenuObjectClass;
typedef struct { u8 pad[0x60]; MenuObjectClass *vt; } MenuObject;
extern MenuObject *mp_menu_manager __attribute__((section(".data")));
extern void *mp_menu_manager_sda;
void net_update(void);
void mp_card_poll(void);
void gui_sources_update(void);
void front_gui_update_context(s32);
void sound_update_mp(void);
void mp_lobby_update(void *);

void mp_menu_update_step(void) {
    MenuObject *menu;
    net_update();
    mp_card_poll();
    gui_sources_update();
    front_gui_update_context(0);
    sound_update_mp();
    if (mp_lobby_context != 0) {
        mp_lobby_update(mp_lobby_context);
        menu = mp_menu_manager;
    } else {
        menu = mp_menu_manager_sda;
    }
    if (menu != 0) {
        menu->vt->m(menu);
    }
}
/* localdecomp:end func_L39_0067C948 */

/* localdecomp:start func_L39_0067C9C0 */
/*
 * Menu draw step. Runs `queue_clear_packet`(0), `draw_environment_emit_mp`, `packet_set_gs_register`(0x47, 0x33001) and
 * `texture_paging_begin_mp`(0), then calls the current menu object's virtual method at +0x18 of its
 * class (the draw) when `mp_menu_manager` is set, and finishes with `gui_run_callbacks_before_draw`,
 * `front_gui_draw_context`(0), `gui_run_callbacks_after_draw`, `dma_close_draw_section` and `mp_profile_editor_draw_preview`.
 */
void queue_clear_packet(s32);
void draw_environment_emit_mp(void);
extern void packet_set_gs_register(s32, unsigned long);
void texture_paging_begin_mp(s32);
void gui_run_callbacks_before_draw(void);
void front_gui_draw_context(s32);
void gui_run_callbacks_after_draw(void);
void dma_close_draw_section(void);
void mp_profile_editor_draw_preview(void);

void mp_menu_draw_step(void) {
    void *menu;
    queue_clear_packet(0);
    draw_environment_emit_mp();
    packet_set_gs_register(0x47, 0x33001);
    texture_paging_begin_mp(0);
    if (mp_menu_manager != 0) {
        menu = (void *)mp_menu_manager;
        ((void (*)(void *))(*(void **)((u8 *)(*(void **)((u8 *)menu + 0x60)) + 0x18)))(menu);
    }
    gui_run_callbacks_before_draw();
    front_gui_draw_context(0);
    gui_run_callbacks_after_draw();
    dma_close_draw_section();
    mp_profile_editor_draw_preview();
}
/* localdecomp:end func_L39_0067C9C0 */

/* localdecomp:start func_L39_0067CA48 */
/*
 * Menu frame step: the update steps of `mp_menu_update_step` (with `mp_lobby_service` as the menu argument
 * to `mp_lobby_update`), the current menu's update method at +0xE8, and then `mp_menu_draw_step`,
 * the draw step.
 */
extern void *mp_lobby_context_sda;
void net_update(void);
void mp_card_poll(void);
void mp_menu_draw_step(void);
void gui_sources_update(void);
void front_gui_update_context(s32);
void sound_update_mp(void);
void mp_lobby_update(void *);

void mp_menu_net_wait_frame(void) {
    void *menu_obj = mp_lobby_context_sda;
    MenuObject *menu;
    gui_sources_update();
    front_gui_update_context(0);
    sound_update_mp();
    net_update();
    mp_card_poll();
    mp_lobby_update(menu_obj);
    menu = mp_menu_manager;
    if (menu != 0) {
        menu->vt->m(menu);
    }
    mp_menu_draw_step();
}
/* localdecomp:end func_L39_0067CA48 */
