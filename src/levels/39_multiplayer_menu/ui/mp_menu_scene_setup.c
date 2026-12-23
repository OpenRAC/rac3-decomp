#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_scene_setup.h"

typedef struct { int a, b, c; } T;

/* localdecomp:start func_L39_0067A888 */
/*
 * mp_menu_scene_setup: Sets up the lobby's background GUI scene when the multiplayer menu is
 * entered. Runs the shared start steps (`disc_read_break_pending_mp`, `stream_reset_mp`), remembers the
 * thread's priority (`mp_get_thread_id`, `mp_change_thread_priority` with 0x60) and builds the scene's elements
 * with `mp_screen_frame_create` (ids 0x460000 to 0x46000F). Elements 0x460004 to 0x460007 are hidden-
 * flag cleared and given the colour 0x8066CCFF, 0x460003 gets 0x80000000. Element 0x460008 is a
 * sprite whose object (found through the GUI manager `mp_gui_manager` and a type check) gets a
 * texture handle from `image_unpacker_get`(1) in +0x50; if the game has a saved image (`disc_toc_mp`
 * +0x6A34 bytes) it is unpacked first. The counterpart is `mp_menu_scene_teardown`.
 */
typedef struct { s32 f0; s32 f4; s32 f8[4]; } MpMenuSceneGuiManager;
typedef struct {
    u8 pad0[0x4954];
    s32 asset_base;
    u8 pad4958[0x6A30 - 0x4958];
    s32 image_offset;
    s32 image_size;
} MpMenuSceneImageToc;
typedef struct {
    u8 pad[0x50];
    s32 texture;
} MpMenuSpriteElement;

extern s32 mp_sprite_type_id;
extern u8 mp_menu_transition_pending;
extern MpMenuSceneGuiManager mp_gui_manager;
extern MpMenuSceneImageToc disc_toc_mp;
extern u8 mp_menu_image_data[];
extern u8 D_L39_003573A0[];
extern s32 mp_dnas_screen_state;
extern s32 mp_menu_scene_saved_priority;
extern void disc_read_break_pending_mp(void);
extern void stream_reset_mp(void);
extern int mp_get_thread_id(void);
extern int mp_change_thread_priority(int arg0, int arg1);
extern void mp_image_buffers_init(void);
extern s32 text_get(s32);
extern void mp_screen_frame_create(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_colour(s32, s32);
extern void gui_text_box_add(s32);
extern s32 gui_container_add(s32, s32);
extern void gui_element_set_flags(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 disc_read(void *, s32, s32);
extern s32 image_unpacker_get(s32);
extern void image_unpacker_set_source_mp(s32, s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern s32 camera_swing_cond(s32);

void mp_menu_scene_setup(void) {
    s32 *pages;
    MpMenuSpriteElement *sprite;
    MpMenuSpriteElement *element;
    MpMenuSceneImageToc *saved;
    s32 element_id;
    s32 thread_id;

    disc_read_break_pending_mp();
    stream_reset_mp();
    thread_id = mp_get_thread_id();
    mp_dnas_screen_state = 0;
    mp_menu_scene_saved_priority = mp_change_thread_priority(thread_id, 0x60);
    camera_swing_cond(thread_id);
    mp_image_buffers_init();
    mp_screen_frame_create(1, 0x460001, 0x460002, 0x460003, 0x460000, 0x460009, 0x46000A, 0x46000B, 9.0f,
                      0x46000C, 0x46000D, 0x46000E, text_get(0x1000), 0x46000F, 0x125D, 0x460010, 0x177);
    gui_element_set_colour(0x460003, 0x80000000);
    element_id = 0x460004;
    do {
        gui_text_box_add(element_id);
        gui_container_add(0x460000, element_id);
        gui_element_set_flags(element_id, 1, 0);
        gui_l01_element_set_alignment(element_id, 3, 3);
        gui_element_set_colour(element_id, 0x8066CCFF);
        element_id++;
    } while (element_id < 0x460008);
    gui_sprite_create(0x460008, 0xAFAFAFAF, 0.5f, 0.4655f, 0.4f, 0.4f, 0);
    if (mp_gui_manager.f4 != 0) {
        pages = (s32 *)&mp_gui_manager;
    } else {
        pages = (s32 *)gui_manager_init(&mp_gui_manager);
    }
    element = (MpMenuSpriteElement *)gui_page_find_element(gui_manager_current_page(pages), 0x460008);
    if (element != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, mp_sprite_type_id) != 0) {
        sprite = element;
    } else {
        sprite = 0;
    }
    saved = &disc_toc_mp;
    if (saved->image_size != 0) {
        disc_read(mp_menu_image_data, saved->image_offset + saved->asset_base, saved->image_size);
        image_unpacker_set_source_mp(image_unpacker_get(1), (s32)mp_menu_image_data, (s32)D_L39_003573A0);
    } else {
        image_unpacker_set_source_mp(image_unpacker_get(1), 0, 0);
    }
    sprite->texture = image_unpacker_get(1);
    gui_element_set_sprite(0x460008, 1);
    gui_container_add(0x460000, 0x460008);
    mp_menu_transition_pending = 0;
}
/* localdecomp:end func_L39_0067A888 */
