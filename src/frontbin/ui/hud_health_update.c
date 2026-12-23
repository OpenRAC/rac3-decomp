#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/hud_health_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void front_reset_frame_draw_counts(void);
extern void level_frame_count_update(void);
extern s32 camera_track_apply(void);
extern void hud_bolts_show(s32);
extern void cap_f32_in_place(f32 *, f32);
extern s32 gui_create_model(s32);
extern s32 gui_create_sprite(s32);
extern s32 gui_create_text(s32);
/* --- end of declarations from other files --- */

/* declarations of 3E4D10.c's earlier functions */
typedef struct { s32 x0, x4, x8, xC; } GuiManager;
extern GuiManager gui_manager[];
extern u8 hud_health_active;
extern u8 hud_health_disabled;
extern s32 hud_health_pulse_frames;
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 hud_health_screen_get(s32);
extern void hud_health_update();

/* localdecomp:start func_003E4EA8 */
extern s32 hud_health_pulse_frames;
extern u8 hud_health_disabled;
extern void hud_health_refresh_layout(s32);
extern void hud_health_draw(void);
extern void hud_health_xp_bar(void);
extern void hud_health_item_meter_update(void);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
/* Per-frame update of the health HUD screen: counts its timer down and redraws icons, health and
   experience while it runs, and hides the container once it is over. */
void hud_health_update(void) {
    if (hud_health_pulse_frames != 0 && hud_health_disabled == 0) {
        hud_health_pulse_frames--;
        hud_health_refresh_layout(0x90000);
        hud_health_draw();
        hud_health_xp_bar();
        hud_health_item_meter_update();
    } else {
        gui_element_set_flags_by_id(0x90000, 1, 0);
    }
}
/* localdecomp:end func_003E4EA8 */

/* localdecomp:start func_003E4F10 */
extern u8 hud_health_active;
extern s32 gui_slot_release_current_page();
/* Stop callback of the health HUD screen: marks the HUD as not built and releases root slot 7. */
void hud_health_close(void) {
    hud_health_active = 0;
    gui_slot_release_current_page(7);
}
/* localdecomp:end func_003E4F10 */

/* localdecomp:start func_003E4F30 */
typedef struct { u8 b[16]; } HudWeaponScreens;
extern void hud_health_create(s32);
extern void hud_health_close(void);
extern void hud_health_update(void);
extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern s32 hud_health_screen_first_built;
extern s32 hud_health_screen_second_built;
extern s32 hud_health_screen_third_built;
extern s32 hud_health_screen_fourth_built;
extern s32 hud_health_screen_first[2];
extern s32 hud_health_screen_second[2];
extern s32 hud_health_screen_third[2];
extern s32 hud_health_screen_fourth[2];
extern HudWeaponScreens hud_health_screen_table[];
/* Returns the health HUD screen record for index idx, constructing the four records with their
   start, stop and update callbacks on first use. */
s32 hud_health_screen_get(s32 idx) {
    HudWeaponScreens screens;
    if (hud_health_screen_first_built == 0) {
        gui_screen_init(hud_health_screen_first, (s32)hud_health_create, (s32)hud_health_close, (s32)hud_health_update, 0, 0);
        hud_health_screen_first_built = 1;
    }
    if (hud_health_screen_second_built == 0) {
        gui_screen_init(hud_health_screen_second, (s32)hud_health_create, (s32)hud_health_close, (s32)hud_health_update, 0, 0);
        hud_health_screen_second_built = 1;
    }
    if (hud_health_screen_third_built == 0) {
        gui_screen_init(hud_health_screen_third, (s32)hud_health_create, (s32)hud_health_close, (s32)hud_health_update, 0, 0);
        hud_health_screen_third_built = 1;
    }
    if (hud_health_screen_fourth_built == 0) {
        gui_screen_init(hud_health_screen_fourth, (s32)hud_health_create, (s32)hud_health_close, (s32)hud_health_update, 0, 0);
        hud_health_screen_fourth_built = 1;
    }
    screens = hud_health_screen_table[0];
    return *(s32 *)(screens.b + (idx << 2));
}
/* localdecomp:end func_003E4F30 */

/* localdecomp:start func_003E5070 */
/* Lowers *p to a when a is smaller. */
void cap_f32_in_place(f32 *value, f32 limit) {
    *value = (limit < *value) ? limit : *value;
}
/* localdecomp:end func_003E5070 */

/* localdecomp:start func_003E5090 */
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_manager_pool();
extern s32 gui_page_has_element();
extern void gui_page_add_element(void **, s32, s32);
extern void *model_widget_construct();
extern s32 operator_new_placement();
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get();
/* Creates a model element with the given id on the current GUI page: allocates it from the
   element pool, constructs it and registers it. Returns 1 on success, 0 if the id is taken or
   anything fails. */
s32 gui_create_model(s32 id) {
    GuiManager *p;
    GuiManager *q;
    s32 ok = 0;
    s32 page;
    s32 block;
    s32 element;
    s32 size;
    s32 free_pool;
    s32 pool;
    q = gui_manager;
    if (!q->x4) q = gui_manager_init();
    page = gui_manager_current_page(q);
    gui_heap_alloc_size_set(0x48);
    size = gui_heap_alloc_size_get();
    if (page != 0) {
        if (gui_page_has_element(page, id) == 0) {
            p = gui_manager;
            if (p->x4) q = p;
            else q = gui_manager_init(p);
            pool = gui_manager_pool(q, 1);
            block = (*(s32 (**)(s32, s32))(*(s32 *)pool + 8))(pool, size);
            if (block != 0) {
                element = (s32)model_widget_construct(operator_new_placement(0x48, block));
                ok = ((s32 (*)())gui_page_add_element)(page, element, id) != 0;
                if (ok == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    p = gui_manager;
                    if (p->x4) q = p;
                    else q = gui_manager_init(p);
                    free_pool = gui_manager_pool(q, 1);
                    (*(s32 (**)(s32, s32))(*(s32 *)free_pool + 0xC))(free_pool, block);
                }
            }
        }
    }
    return ok;
}
/* localdecomp:end func_003E5090 */

/* localdecomp:start func_003E51F8 */
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_manager_pool();
extern s32 gui_page_has_element();
extern void gui_page_add_element(void **, s32, s32);
extern void *image_widget_construct();
extern s32 operator_new_placement();
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get();
/* Creates a sprite element with the given id on the current GUI page: allocates it from the
   element pool, constructs it and registers it. Returns 1 on success, 0 if the id is taken or
   anything fails. */
s32 gui_create_sprite(s32 id) {
    GuiManager *p;
    GuiManager *q;
    s32 ok = 0;
    s32 page;
    s32 block;
    s32 element;
    s32 size;
    s32 free_pool;
    s32 pool;
    q = gui_manager;
    if (!q->x4) q = gui_manager_init();
    page = gui_manager_current_page(q);
    gui_heap_alloc_size_set(0x54);
    size = gui_heap_alloc_size_get();
    if (page != 0) {
        if (gui_page_has_element(page, id) == 0) {
            p = gui_manager;
            if (p->x4) q = p;
            else q = gui_manager_init(p);
            pool = gui_manager_pool(q, 1);
            block = (*(s32 (**)(s32, s32))(*(s32 *)pool + 8))(pool, size);
            if (block != 0) {
                element = (s32)image_widget_construct(operator_new_placement(0x54, block));
                ok = ((s32 (*)())gui_page_add_element)(page, element, id) != 0;
                if (ok == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    p = gui_manager;
                    if (p->x4) q = p;
                    else q = gui_manager_init(p);
                    free_pool = gui_manager_pool(q, 1);
                    (*(s32 (**)(s32, s32))(*(s32 *)free_pool + 0xC))(free_pool, block);
                }
            }
        }
    }
    return ok;
}
/* localdecomp:end func_003E51F8 */

/* localdecomp:start func_003E5360 */
typedef struct { u8 pad[8]; s32 (*f8)(); s32 (*fC)(); } GuiPoolVtable;
typedef struct { GuiPoolVtable *vt; } GuiPool;
typedef struct { u8 pad[8]; GuiPoolVtable *vt; } GuiTextElement;
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get(void);
extern s32 gui_page_has_element();
extern s32 gui_manager_pool();
extern s32 operator_new_placement(s32, s32);
extern void *gui_text_construct_front();
extern void gui_page_add_element(void **, s32, s32);
/* Creates a text element with the given id on the current GUI page: allocates it from the
   element pool, constructs it and registers it. Returns 1 on success, 0 if the id is taken or
   anything fails. */
s32 gui_create_text(s32 id) {
    GuiManager *p;
    GuiManager *q;
    s32 page, size, block, ok;
    GuiTextElement *element;
    GuiPool *pool;
    ok = 0;
    q = gui_manager;
    if (!q->x4) q = gui_manager_init();
    page = gui_manager_current_page(q);
    gui_heap_alloc_size_set(0x64);
    size = gui_heap_alloc_size_get();
    if (page != 0) {
        if (gui_page_has_element(page, id) == 0) {
            p = gui_manager;
            if (p->x4) q = p; else q = gui_manager_init(p);
            pool = (GuiPool *)gui_manager_pool(q, 1);
            block = pool->vt->f8(pool, size);
            if (block != 0) {
                element = gui_text_construct_front(operator_new_placement(0x64, block));
                ok = ((s32 (*)())gui_page_add_element)(page, element, id) != 0;
                if (ok == 0) {
                    ((void (*)())element->vt->f8)(element, 2);
                    p = gui_manager;
                    if (p->x4) q = p; else q = gui_manager_init(p);
                    pool = (GuiPool *)gui_manager_pool(q, 1);
                    pool->vt->fC(pool, block);
                }
            }
        }
    }
    return ok;
}
/* localdecomp:end func_003E5360 */

LINKER_REMNANT("asm/remnants", func_003E54C8);

/* localdecomp:start func_003E54E0 */
extern u8 hud_bolts_available;
extern s32 hud_bolts_stay_timer;
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
/* Shows the bolt HUD (element 0x10000) for a number of frames, 0 hiding it, when the HUD is
   built. */
void hud_bolts_show(s32 frames) {
    if (hud_bolts_available != 0) {
        hud_bolts_stay_timer = frames;
        gui_element_set_flags_by_id(0x10000, 1, frames != 0);
    }
}
/* localdecomp:end func_003E54E0 */

LINKER_REMNANT("asm/remnants", func_003E5510);

extern u8 hero_body_kind[];
extern s32 game_mode_pending;
extern s32 game_mode;
extern s32 front_draw_callback_count;
extern s32 front_draw_callback2_count;
extern s32 front_early_draw_callback_count;
extern s32 front_pre_moby_draw_callback_count;
extern s32 front_frame_draw_callback_count;
extern s32 front_flat_decal_count;
extern s16 clank_ring_bot_count;
extern s16 D_001D9EB6;
extern s16 clank_ring_choice_6_available;
extern s16 clank_ring_choice_5_available;
extern s16 clank_ring_choice_7_available;
/* localdecomp:start func_003E5520 */
/* large data: retail reaches these with lui/%lo through $at */
__asm__(".extern D_001D9C08_003E5520, 16");
__asm__(".extern D_001D9C0C_003E5520, 16");
__asm__(".extern D_001D9C10_003E5520, 16");
__asm__(".extern D_001D9C14_003E5520, 16");
__asm__(".extern D_001D9C38_003E5520, 16");
__asm__(".extern D_001D9EB4_003E5520, 16");
__asm__(".extern D_001D9EB6_003E5520, 16");
__asm__(".extern D_001D9EB8_003E5520, 16");
__asm__(".extern D_001D9EBA_003E5520, 16");
__asm__(".extern D_001D9EBC_003E5520, 16");
__asm__(".extern D_001D52FC_003E5520, 16");
extern void *pad_player_003E5520;
extern s32 front_draw_callback_count_003E5520;
extern s32 front_draw_callback2_count_003E5520;
extern s32 front_early_draw_callback_count_003E5520;
extern s32 front_pre_moby_draw_callback_count_003E5520;
extern s32 front_frame_draw_callback_count_003E5520;
extern s16 clank_ring_bot_count_003E5520;
extern s16 D_001D9EB6_003E5520;
extern s16 clank_ring_choice_6_available_003E5520;
extern s16 clank_ring_choice_5_available_003E5520;
extern s16 clank_ring_choice_7_available_003E5520;
/* Zeroes a group of HUD state words. While the hero's body kind is 1 (Clank), with no held pad
   bit 0x10 and neither `game_mode_pending` nor `game_mode` equal to 4, also zeroes five counters at
   `clank_ring_bot_count`. Same code as boot_elf's func_003E58D8. */
void front_reset_frame_draw_counts(void) {
    front_draw_callback_count_003E5520 = 0;
    front_early_draw_callback_count_003E5520 = 0;
    front_pre_moby_draw_callback_count_003E5520 = 0;
    front_draw_callback2_count_003E5520 = 0;
    front_frame_draw_callback_count_003E5520 = 0;
    front_flat_decal_count = 0;
    if ((hero_body_kind[0] == 1) && !((*(s32 *)((u8 *)pad_player_003E5520 + 0x1A0)) & 0x10) && (game_mode != 4) && (game_mode_pending != 4)) {
        clank_ring_bot_count_003E5520 = 0;
        D_001D9EB6_003E5520 = 0;
        clank_ring_choice_6_available_003E5520 = 0;
        clank_ring_choice_5_available_003E5520 = 0;
        clank_ring_choice_7_available_003E5520 = 0;
    }
}
/* localdecomp:end func_003E5520 */

/* `level_frame_count_update` (frontbin): PAL matching candidate.
   Based on the US draft (rac3-uya-decomp func_003E0068, commit 13cf5c5) with the
   names moved to the PAL addresses.  The US build needed the single-function
   override @ps2as; here the file's own flags (-mvu0-use-vf0-vf2 -O2 -G8
   -fopt-stack -mno-check-zero-division) have to produce the retail bytes, so
   the globals the retail touches with %hi/%lo (large data) are declared with a
   .extern size above -G8, and the ones the retail touches with $gp (small data)
   with a size of 4.  The frame-counter threshold is the PAL constant 0x2EE. */

/* large data: the retail reaches these with lui/lw (or lui/addiu) */
__asm__(".extern D_001D52FC_003E55B8, 16");
__asm__(".extern D_001D9D00_003E55B8, 16");
__asm__(".extern D_001D4C38_003E55B8, 16");
__asm__(".extern D_001D5BC4_003E55B8, 16");
__asm__(".extern D_001DA580_003E55B8, 16");
__asm__(".extern D_001D9110_003E55B8, 16");
/* small data: the retail reaches these with $gp */
__asm__(".extern D_001D95C8_003E55B8, 4");
__asm__(".extern D_001D4C38_gp_003E55B8, 4");
__asm__(".extern D_001D545C_003E55B8, 4");

extern u8 *pad_player_003E55B8;
extern s32 D_001D95C8_003E55B8;
extern s32 play_time_ticks_gp_003E55B8;
extern s32 play_time_ticks_003E55B8;
extern s32 level_current;
extern s32 level_frame_counter;
extern s32 D_001D5BC4_003E55B8;
extern s32 D_001DA580_003E55B8;
extern s32 D_001D9110_003E55B8;
extern s32 bolt_rate_frames[];

/* localdecomp:start func_003E55B8 */
/* Per-frame bookkeeping: counts the frames the pad has been untouched, advances the frame
   counters, adds one to the level's bolt-rate frame count while that is on and the pad was used
   in the last 750 frames, and clears D_001D9110 after a skipped frame. */
void level_frame_count_update(void) {
    u8 *pad = pad_player_003E55B8;
    s32 *frames;
    if (*(s32 *)(pad + 0x1A0) != 0) {
        D_001D95C8_003E55B8 = 0;
    } else if (*(f32 *)(pad + 0x108) != 0.0f) {
        D_001D95C8_003E55B8 = 0;
    } else if (*(f32 *)(pad + 0x10C) != 0.0f) {
        D_001D95C8_003E55B8 = 0;
    } else if (*(f32 *)(pad + 0x100) != 0.0f) {
        D_001D95C8_003E55B8 = 0;
    } else if (*(f32 *)(pad + 0x104) != 0.0f) {
        D_001D95C8_003E55B8 = 0;
    } else {
        D_001D95C8_003E55B8 = D_001D95C8_003E55B8 + 1;
    }
    level_frame_counter += 1;
    play_time_ticks_gp_003E55B8 = play_time_ticks_003E55B8 + 1;
    if (D_001D5BC4_003E55B8 != 0 && D_001D95C8_003E55B8 < 0x2EE) {
        frames = &bolt_rate_frames[level_current];
        *frames += 1;
    }
    if (D_001DA580_003E55B8 != play_time_ticks_003E55B8 - 1) {
        D_001D9110_003E55B8 = -1;
    }
}
/* localdecomp:end func_003E55B8 */
TEXT_PADDING(2);

LINKER_REMNANT("asm/remnants", func_003E56C8);

/* localdecomp:start func_003E56E0 */
#include "vu0.h"
typedef int Q_003E56E0 __attribute__((mode(TI)));
typedef struct { f32 v[3]; u8 tag; u8 pad[3]; f32 r[4]; } CameraKeyEntry;
typedef struct { u8 pad[0x38]; s32 index; u8 pad3C[0x28]; CameraKeyEntry *entries; } CameraKeyList;
typedef struct { u8 pad[0xB0]; f32 fB0; } RenderViewFov;
typedef struct { vu0_v4 v0; u8 pad[0x370]; f32 f380[4]; f32 f390[4]; f32 f3A0[4]; } CameraViewBasis;
__asm__(".extern D_001D5471_003E56E0, 16");
__asm__(".extern D_001D5BC8_003E56E0, 16");
__asm__(".extern D_001D5BCC_003E56E0, 16");
extern CameraKeyList moby_display_holder;
extern RenderViewFov front_render_view;
extern CameraViewBasis front_camera_views;
extern u8 D_002224A0[];
extern u8 cutscene_joint_scale_enabled;
extern f32 D_001D5BC8_003E56E0;
extern f32 D_001D5BCC_003E56E0;
extern void view_projection_setup();
extern void func_12FF40(f32 *);
extern void func_130088(f32 *, f32 *, f32);
extern void func_130130(f32 *, f32 *, f32);
extern void func_12FFE0(f32 *, f32 *, f32);
extern void vec_set_length(void *, void *, f32);
extern void camera_shake_apply(s32, void *, s32);
extern void camera_publish_view(s32);
/* Sets the camera from the current entry of a camera track: position, field of view and
   orientation, with a pull-back along the view and camera shake applied, and returns the entry's
   tag byte. */
s32 camera_track_apply(void) {
    f32 matrix[16] __attribute__((aligned(16)));
    vu0_v4 offset;
    CameraKeyEntry *entry = &moby_display_holder.entries[moby_display_holder.index];
    f32 *angles = entry->r;
    s32 tag = entry->tag;
    f32 pull_back;
    f32 fov = angles[3];
    front_render_view.fB0 = fov;
    if (cutscene_joint_scale_enabled) {
        front_render_view.fB0 = fov * D_001D5BC8_003E56E0;
    }
    view_projection_setup();
    *(Q_003E56E0 *)&front_camera_views.v0 = *(Q_003E56E0 *)entry;
    func_12FF40(matrix);
    func_130088(matrix, matrix, entry->r[0]);
    func_130130(matrix, matrix, angles[1]);
    func_12FFE0(matrix, matrix, angles[2]);
    front_camera_views.f380[0] = -matrix[8];
    front_camera_views.f390[0] = -matrix[0];
    front_camera_views.f3A0[0] = matrix[4];
    front_camera_views.f380[1] = -matrix[9];
    front_camera_views.f390[1] = -matrix[1];
    front_camera_views.f3A0[1] = matrix[5];
    front_camera_views.f380[2] = -matrix[10];
    front_camera_views.f390[2] = -matrix[2];
    front_camera_views.f3A0[2] = matrix[6];
    if (cutscene_joint_scale_enabled && (pull_back = D_001D5BCC_003E56E0) != 0.0f) {
        *(Q_003E56E0 *)&offset = *(Q_003E56E0 *)front_camera_views.f380;
        vec_set_length(&offset, &offset, pull_back);
        vec_sub_ab(&front_camera_views.v0, &front_camera_views.v0, &offset);
    }
    camera_shake_apply(0, D_002224A0, 0);
    camera_shake_apply(0, D_002224A0 + 0x10, 1);
    camera_shake_apply(0, D_002224A0 + 0x20, 2);
    camera_publish_view(0);
    return tag;
}
/* localdecomp:end func_003E56E0 */
