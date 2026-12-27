#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/set_screen_message.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/globals_vehicles.h"
#include "structs/hero.h"
#include "structs/particles_types.h"
#include "structs/effects_types.h"
#include "structs/moby_types.h"
#include "structs/ui_types.h"
#include "structs/vehicles_types.h"
#include "structs/cutscene.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void message_screen_preset_clear(void);
extern void set_screen_message(s32);
/* --- end of declarations from other files --- */

/* declarations of 3BE710.c's earlier functions (tools/port_from_us.py) */
extern void screen_chunk_load(s32, s32);
extern void screen_sound_banks_load();
extern void scene_pool_set(s32, s32 *, s32);
extern s32 scene_pool_pick_random();
extern void scene_start();
extern void scene_for_each_moby();
u8 scene_update(void);
extern s32 scene_pool_pick_random(void);
extern void scene_start(s32);
extern void scene_for_each_moby(void *);
extern void init_particle_pool(void *);
extern u8 screen_particle_pool[];
u8 scene_update(void);
extern s32 text_get(s32);
extern s32 str_copy_n(void *, s32, s32);

/* localdecomp:start func_003C1058 */
 
/* Initializes the particle pool at `screen_particle_pool`. */
void message_screen_particle_pool_init(void) {
    init_particle_pool(screen_particle_pool);
}
/* localdecomp:end func_003C1058 */

/* localdecomp:start func_003C1078 */
extern u8 screen_message_preset;
/* Clears the flag set by `set_screen_message`, so the message screen picks its own text again. */
void message_screen_preset_clear(void) {
    screen_message_preset = 0;
}
/* localdecomp:end func_003C1078 */

/* localdecomp:start func_003C1080 */
extern s32 message_screen_text[];
/* Sets the text of the message screen in advance and flags it so that entering the screen keeps
   it. */
void set_screen_message(s32 text) {
    screen_message_preset = 1;
    str_copy_n(message_screen_text, text, 0x40);
}
/* localdecomp:end func_003C1080 */

/* localdecomp:start func_003C10B0 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04[0xC];
    /* 0x10 */ u8 unk_10[0x40];
    /* 0x50 */ u8 unk_50;
    /* 0x51 */ u8 unk_51;
} S_BB7E8;
typedef struct {
    /* 0x00 */ u8 p[0x68];
    /* 0x68 */ s32 unk_68;
} T_BB7E8;
extern S_BB7E8 scene_caption_state[];
extern T_BB7E8 packet_buffer_info[];
extern struct MessageScreenTextIds message_screen_text_ids[];
extern s32 D_0037FA60[];
extern s32 level_fallback_name_text_id[];
extern s32 message_screen_exit_scene;
extern u8 message_screen_scene_pool[];
extern s32 ship_part_mobys[];
extern CutscenePlayback cutscene_playback;
extern s32 transition_destination_level();
extern void screen_data_chunk_decompress();
extern void create_ship_parts();
extern void message_screen_moby_setup();
/* Enters the message screen: unless a text was set in advance, picks one from a table according
   to the code from `transition_destination_level`; loads the screen's scenes and the data for that code, and
   starts a random scene. Returns 1. */
s32 message_screen_enter(void) {
    s32 reason, message_id, data_addr, data_size;
    s32 *p;
    u8 *message;
    s32 t;
    S_BB7E8 *screen;
    screen = scene_caption_state;
    screen->unk_50 = 0;
    screen->unk_51 = 0;
    reason = transition_destination_level();
    if (screen_message_preset) {
        screen_message_preset = 0;
    } else {
        message = screen->unk_10;
        if ((u32)(reason - 1) < 2 || reason == 4 || reason == 8 || reason == 0x1B || reason == 0x1C || reason == 9 || reason == 0x1D
            || reason == 5 || reason == 0xD || reason == 0x17 || reason == 0xA || reason == 0x12 || reason == 0xE) {
            if (reason > 0) message_id = message_screen_text_ids[reason % 60].unk_04;
            else message_id = level_fallback_name_text_id[0];
        } else {
            if (reason > 0) message_id = message_screen_text_ids[reason % 60].unk_00;
            else message_id = D_0037FA60[0];
        }
        str_copy_n(message, text_get(message_id), 0x40);
    }
    screen_chunk_load(1, 0);
    screen_sound_banks_load(5, &message_screen_exit_scene);
    scene_pool_set(4, (s32 *)message_screen_scene_pool, message_screen_exit_scene);
    data_addr = packet_buffer_info[0].unk_68;
    screen_data_chunk_decompress(reason, &data_size, data_addr);
    scene_caption_state[0].unk_00 = data_addr;
    data_addr = data_addr + data_size;
    packet_buffer_info[0].unk_68 = data_addr;
    scene_start(scene_pool_pick_random());
    scene_for_each_moby(message_screen_moby_setup);
    { s32 i = 0; while (ship_part_mobys[i]) { ship_part_mobys[i] = 0; i++; } }
    create_ship_parts(cutscene_playback.ship);
    message_screen_particle_pool_init();
    return 1;
}
/* localdecomp:end func_003C10B0 */

/* localdecomp:start func_003C12B8 */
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
/* localdecomp:end func_003C12B8 */
