#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/set_screen_message.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 text_get(s32);
extern s32 text_get();
extern void set_screen_message(s32);
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load();
extern s32 scene_pool_pick_random();
extern void scene_for_each_moby();
extern s32 scene_pool_pick_random(void);
extern void scene_for_each_moby(void *);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void message_screen_preset_clear(void);
extern void scene_pool_set(s32, s32 *, s32);
extern void scene_start();
extern void scene_start(s32);


/* localdecomp:start func_003C0CA0 */
extern void init_particle_pool(void *);
extern u8 screen_particle_pool[];
 
/* Initializes the particle pool at `screen_particle_pool`. */
void message_screen_particle_pool_init(void) {
    init_particle_pool(screen_particle_pool);
}
/* localdecomp:end func_003C0CA0 */

/* localdecomp:start func_003C0CC0 */
extern u8 screen_message_preset;
/* Clears the flag set by `set_screen_message`, so the message screen picks its own text again. */
void message_screen_preset_clear(void) {
    screen_message_preset = 0;
}
/* localdecomp:end func_003C0CC0 */

/* localdecomp:start func_003C0CC8 */
extern s32 message_screen_text[];
extern s32 str_copy_n(void *, s32, s32);
/* Sets the text of the message screen in advance and flags it so that entering the screen keeps
   it. */
void set_screen_message(s32 text) {
    screen_message_preset = 1;
    str_copy_n(message_screen_text, text, 0x40);
}
/* localdecomp:end func_003C0CC8 */

/* localdecomp:start func_003C0CF8 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ u8 unk_10[0x40];
    /* 0x50 */ u8 unk_50;
    /* 0x51 */ u8 unk_51;
} MessageScreenState;
typedef struct {
    /* 0x00 */ u8 p[0x68];
    /* 0x68 */ s32 unk_68;
} T_BB7E8;
extern MessageScreenState message_screen_state[];
extern T_BB7E8 memory_regions[];
extern struct MessageScreenTextIds message_screen_text_ids[];
extern s32 message_screen_fallback_text_id[];
extern s32 message_screen_fallback_text_id_alt[];
extern s32 message_screen_exit_scene;
extern u8 message_screen_scene_pool[];
extern s32 screen_ship_parts[];
extern CutscenePlayback cutscene_playback;
extern s32 transition_destination_level();
extern void screen_data_chunk_decompress();
extern void create_ship_parts();
extern void message_screen_moby_setup();
/* Init callback of the message screen: unless a text was set in advance, picks one from a table
   according to the destination level, loads the screen's scenes and that level's data, and
   starts a random scene. Returns 1. */
s32 message_screen_enter(void) {
    s32 to_level, message_id, data_addr, data_size;
    s32 *p;
    u8 *message;
    s32 t;
    MessageScreenState *screen;
    screen = message_screen_state;
    screen->unk_50 = 0;
    screen->unk_51 = 0;
    to_level = transition_destination_level();
    if (screen_message_preset) {
        screen_message_preset = 0;
    } else {
        message = screen->unk_10;
        if ((u32)(to_level - 1) < 2 || to_level == 4 || to_level == 8 || to_level == 0x1B || to_level == 0x1C || to_level == 9 || to_level == 0x1D
            || to_level == 5 || to_level == 0xD || to_level == 0x17 || to_level == 0xA || to_level == 0x12 || to_level == 0xE) {
            if (to_level > 0) message_id = message_screen_text_ids[to_level % 60].unk_04;
            else message_id = message_screen_fallback_text_id_alt[0];
        } else {
            if (to_level > 0) message_id = message_screen_text_ids[to_level % 60].unk_00;
            else message_id = message_screen_fallback_text_id[0];
        }
        str_copy_n(message, text_get(message_id), 0x40);
    }
    screen_chunk_load(1, 0);
    screen_sound_banks_load(5, &message_screen_exit_scene);
    scene_pool_set(4, (s32 *)message_screen_scene_pool, message_screen_exit_scene);
    data_addr = memory_regions[0].unk_68;
    screen_data_chunk_decompress(to_level, &data_size, data_addr);
    message_screen_state[0].unk_00 = data_addr;
    data_addr = data_addr + data_size;
    memory_regions[0].unk_68 = data_addr;
    scene_start(scene_pool_pick_random());
    scene_for_each_moby(message_screen_moby_setup);
    { s32 i = 0; while (screen_ship_parts[i]) { screen_ship_parts[i] = 0; i++; } }
    create_ship_parts(cutscene_playback.ship);
    message_screen_particle_pool_init();
    return 1;
}
/* localdecomp:end func_003C0CF8 */

/* localdecomp:start func_003C0F00 */
extern void message_screen_moby_update();
/* Sets up one moby of a newly started scene: class 0x1E03 gets mode bit 1 and an update function
   and class 0xD54 gets none; both have mode bit 2 cleared and all other mobys have it set. */
void message_screen_moby_setup(struct Moby *moby) {
    s32 keep = 0;
    switch (moby->oclass) {
    case 0x1E03:
        moby->mode_flags |= 1;
        moby->update = message_screen_moby_update;
        keep = 1;
        break;
    case 0xD54:
        moby->update = 0;
        keep = 1;
        break;
    }
    if (keep) moby->mode_flags &= ~2;
    else moby->mode_flags |= 2;
}
/* localdecomp:end func_003C0F00 */
