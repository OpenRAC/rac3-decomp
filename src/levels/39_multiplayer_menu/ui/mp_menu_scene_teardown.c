#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_scene_teardown.h"


/* declared by functions of L39_0067A788.c, which this file was cut from */
void moby_ground_probe_thunk(s32);

/* localdecomp:start func_L39_0067AB38 */
__asm__(".extern D_L39_0024D0C0, 16");
__asm__(".extern D_L39_0024D0F4, 16");
extern s32 mp_dnas_screen_state;
extern s32 mp_menu_scene_saved_priority;
extern s32 mp_dnas_screen_state_sda;
extern int mp_get_thread_id(void);
extern int mp_change_thread_priority(int arg0, int arg1);
extern void dnas_shutdown(void);
extern void moby_ground_probe_thunk(s32);
extern void gui_slot_release_mp(s32);
extern s32 image_unpacker_get(s32);
extern s32 image_unpacker_set_source_mp(s32, s32, s32);
extern void mp_image_buffers_free(void);
extern void music_play_random_mp(s32, s32, s32);

/*
 * Closes the scene behind the menu: DNAS, thread priority, GUI slot and images. Undoes
 * mp_menu_scene_setup (`mp_menu_scene_setup`) when the multiplayer menu is left: calls
 * `dnas_shutdown` if `mp_dnas_screen_state` is above 0, puts the thread's priority back
 * (`mp_change_thread_priority` with `mp_menu_scene_saved_priority`), releases GUI slot 1
 * (`gui_slot_release_mp`), clears the sprite's texture handle with `image_unpacker_set_source_mp`
 * and runs `mp_image_buffers_free` and `music_play_random_mp`.
 */
void mp_menu_scene_teardown(void) {
    s32 thread_id;

    if (mp_dnas_screen_state > 0) {
        dnas_shutdown();
    }
    thread_id = mp_get_thread_id();
    moby_ground_probe_thunk(thread_id);
    mp_change_thread_priority(thread_id, mp_menu_scene_saved_priority);
    mp_dnas_screen_state_sda = 0;
    gui_slot_release_mp(1);
    image_unpacker_set_source_mp(image_unpacker_get(1), 0, 0);
    mp_image_buffers_free();
    music_play_random_mp(0, 0, 0x400);
}
/* localdecomp:end func_L39_0067AB38 */
