#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/set_screen_message.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 text_get(s32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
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
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void moby_remove(s32 p);
typedef int u128_t __attribute__((mode(TI)));
extern void anim_pose_slots_update(void);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void moby_joint_matrix();
extern void anim_pose_slots_update();
extern void message_screen_preset_clear(void);
extern void anim_pose_slots_clear();
extern void moby_anim_keys();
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
extern s32 func_11BB58(void *, s32, s32);
extern u8 screen_message_preset;
/* Sets the text of the message screen in advance and flags it so that entering the screen keeps
   it. */
void set_screen_message(s32 text) {
    screen_message_preset = 1;
    func_11BB58(message_screen_text, text, 0x40);
}
/* localdecomp:end func_003C0CC8 */

/* localdecomp:start func_003C0CF8 */
typedef struct { s32 f0; u8 p4[0x4C]; u8 f50; u8 f51; } MessageScreenState;
typedef struct { s32 a; s32 b; } MessageTextIdPair;
typedef struct { u8 p[0x68]; s32 f68; } T_BB7E8;
extern MessageScreenState message_screen_state[];
extern T_BB7E8 memory_regions[];
extern MessageTextIdPair message_screen_text_ids[];
extern s32 message_screen_fallback_text_id[];
extern s32 message_screen_fallback_text_id_alt[];
extern s32 message_screen_exit_scene;
extern u8 message_screen_scene_pool[];
extern s32 screen_ship_parts[];
extern s32 moby_display_holder[];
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
    screen->f50 = 0;
    screen->f51 = 0;
    to_level = transition_destination_level();
    if (screen_message_preset) {
        screen_message_preset = 0;
    } else {
        message = (u8 *)screen + 0x10;
        if ((u32)(to_level - 1) < 2 || to_level == 4 || to_level == 8 || to_level == 0x1B || to_level == 0x1C || to_level == 9 || to_level == 0x1D
            || to_level == 5 || to_level == 0xD || to_level == 0x17 || to_level == 0xA || to_level == 0x12 || to_level == 0xE) {
            if (to_level > 0) message_id = message_screen_text_ids[to_level % 60].b;
            else message_id = message_screen_fallback_text_id_alt[0];
        } else {
            if (to_level > 0) message_id = message_screen_text_ids[to_level % 60].a;
            else message_id = message_screen_fallback_text_id[0];
        }
        func_11BB58(message, text_get(message_id), 0x40);
    }
    screen_chunk_load(1, 0);
    screen_sound_banks_load(5, &message_screen_exit_scene);
    scene_pool_set(4, (s32 *)message_screen_scene_pool, message_screen_exit_scene);
    data_addr = memory_regions[0].f68;
    screen_data_chunk_decompress(to_level, &data_size, data_addr);
    message_screen_state[0].f0 = data_addr;
    data_addr = data_addr + data_size;
    memory_regions[0].f68 = data_addr;
    scene_start(scene_pool_pick_random());
    scene_for_each_moby(message_screen_moby_setup);
    { s32 i = 0; while (screen_ship_parts[i]) { screen_ship_parts[i] = 0; i++; } }
    create_ship_parts(moby_display_holder[0x15]);
    message_screen_particle_pool_init();
    return 1;
}
/* localdecomp:end func_003C0CF8 */

/* localdecomp:start func_003C0F00 */
extern void message_screen_moby_update();
/* Sets up one moby of a newly started scene: class 0x1E03 gets mode bit 1 and an update function
   and class 0xD54 gets none; both have mode bit 2 cleared and all other mobys have it set. */
void message_screen_moby_setup(u8 *moby) {
    s32 keep = 0;
    switch (*(s16 *)(moby + 0xAA)) {
    case 0x1E03:
        *(u16 *)(moby + 0x34) |= 1;
        *(void **)(moby + 0x64) = message_screen_moby_update;
        keep = 1;
        break;
    case 0xD54:
        *(void **)(moby + 0x64) = 0;
        keep = 1;
        break;
    }
    if (keep) *(u16 *)(moby + 0x34) &= ~2;
    else *(u16 *)(moby + 0x34) |= 2;
}
/* localdecomp:end func_003C0F00 */
