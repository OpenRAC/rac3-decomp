#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_00236b90.h"
#include "names/levels/single/d_l01_00237800.h"
#include "names/variants/levels/shared/text/text_fit_width.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"
#include "structs/stream.h"


/* localdecomp:start func_L01_004A32E0 */
extern s32 text_get(s32);
extern f32 gui_screen_width_l01;
__asm__(".extern D_L01_001DC0E8_004A32E0, 16");
extern void *mem_set(void *, s32, s32);
extern s32 libc_strlen(u8 *);
extern s32 font_string_width(u8 *, s32, f32);

/* Copies the localized string `text_id` into `buf` (at most 63 characters plus the terminator).
   While it draws wider than `max_width` at `scale`, it is cut after an earlier space and ended
   with "...". */
void text_fit_width(s32 text_id, u8 *buf, f32 scale, f32 max_width) {
    u8 spaces[0x40];
    u8 *text;
    s32 space_count;
    s32 len;
    s32 i;
    s32 cut;
    f32 width;

    mem_set(spaces, 0, 0x40);
    space_count = 0;
    text = (u8 *)text_get(text_id);
    len = libc_strlen(text);
    if (len > 0x3F) len = 0x3F;
    for (i = 0; i <= len; i++) {
        buf[i] = text[i];
        if (i > 0 && buf[i] == 0x20 && (buf[i - 1] & 0x80) == 0) {
            spaces[space_count++] = i;
        }
    }
    cut = space_count - 1;
    if (cut < 0) cut = 0;
    while (cut > 0 && spaces[cut] >= 0x3C) cut--;
    width = (f32)font_string_width(buf, -1, scale) / gui_screen_width_l01;
    while (cut >= 0 && max_width < width) {
        buf[spaces[cut] + 1] = 0x2E;
        buf[spaces[cut] + 2] = 0x2E;
        buf[spaces[cut] + 3] = 0x2E;
        buf[spaces[cut] + 4] = 0;
        cut--;
        width = (f32)font_string_width(buf, -1, scale) / gui_screen_width_l01;
    }
}
/* localdecomp:end func_L01_004A32E0 */

/* localdecomp:start func_L01_004A34A8 */
extern s32 D_L01_001D9730_004A34A8;
extern s32 D_L01_001D9734_004A34A8;
extern s32 draw_callback2_count;
__asm__(".extern D_L01_001DF988_004A34A8, 16");
extern struct Moby *moby_array_004A34A8;
__asm__(".extern D_L01_001E001C_004A34A8, 16");
extern struct Moby *moby_list_last_004A34A8;
__asm__(".extern D_L01_001E0024_004A34A8, 16");
extern void game_mode_push(s32, s32, s32, s32, s32);
extern s32 gfx_set_fill_color(s32, s32, s32);

/* Enters game mode 7: stores the two arguments (the first is the object whose callback
   `game_mode_7_update` runs each frame), sets the background to black and sets flag 0x80 (probably
   hidden) on every moby. */
void game_mode_handler_enter(s32 handler, s32 handler_arg) {
    struct Moby *moby;
    game_mode_push(7, 1, 0, 0, 0);
    D_L01_001D9734_004A34A8 = handler_arg;
    D_L01_001D9730_004A34A8 = handler;
    draw_callback2_count = 0;
    gfx_set_fill_color(0, 0, 0);
    for (moby = moby_array_004A34A8; moby < moby_list_last_004A34A8; moby++) {
        moby->mode_flags |= 0x80;
    }
}
/* localdecomp:end func_L01_004A34A8 */

/* localdecomp:start func_L01_004A3548 */
extern struct FogFlashViewSettings fog_flash_view_settings;
extern struct Moby *moby_array;
extern struct Moby *moby_list_last;
__asm__(".extern D_L01_001E001C, 16");
__asm__(".extern D_L01_001E0024, 16");
extern s32 game_mode_pop(s32, s32);

/* Leaves the mode entered by `game_mode_handler_enter`: pops the game mode, restores the background
   color and clears flag 0x80 on every moby. */
void game_mode_handler_leave(void) {
    struct Moby *moby;

    game_mode_pop(0, 0);
    gfx_set_fill_color(fog_flash_view_settings.red, fog_flash_view_settings.green, fog_flash_view_settings.blue);
    for (moby = moby_array; moby < moby_list_last; moby++) {
        moby->mode_flags &= 0xFF7F;
    }
}
/* localdecomp:end func_L01_004A3548 */

/* localdecomp:start func_L01_004A35C0 */
extern void fill_words(unsigned int *dst, unsigned int val, int size);
extern char checkpoint_live_record[];
extern char checkpoint_saved_record[];
extern char D_L01_001E0D30[] __attribute__((section(".sdata")));

/* from rac2-decomp's func_L00_003588A8, renamed */
void mem_clear_work_areas(void)
{
    fill_words((unsigned int *)checkpoint_live_record, 0, 0xC70);
    fill_words((unsigned int *)checkpoint_saved_record, 0, 0xC70);
    fill_words((unsigned int *)D_L01_001E0D30, 0, 0x40);
}
/* localdecomp:end func_L01_004A35C0 */

/* localdecomp:start func_L01_004A3610 */
typedef struct {
    s32 valid;
    u8 pad04[0xC];
    vu0_q unk_10;
    vu0_q unk_20;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    u8 unk_3C, unk_3D, unk_3E, unk_3F, unk_40, unk_41;
    u8 pad42[2];
    f32 unk_44, unk_48, unk_4C, unk_50;
    s32 body_kind;
    s32 body_moby;
    s32 unk_5C;
    u8 data60[0x404];
    u8 vis[0x800];
    s32 unk_C64;
    s32 unk_C68;
    u8 padC6C[4];
} CheckpointRecord;
typedef struct {
    u8 pad0[0x40];
    u8 unk_40, unk_41, unk_42, unk_43;
    u8 pad44[0xB4 - 0x44];
    s32 unk_B4;
} CheckpointSoundView;
extern struct Hero hero;
extern CheckpointSoundView sound_slots_base;
extern StreamState sound_stream_state;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 progress_flags[][16];
extern u8 moby_kill_counts[][0x400];
extern s32 level_chunk_current[];
extern u8 level_fog_red;
__asm__(".extern D_L01_001DF9E4, 16");
extern u8 level_fog_green;
__asm__(".extern D_L01_001DF9E5, 16");
extern u8 level_fog_blue;
__asm__(".extern D_L01_001DF9E6, 16");
extern f32 level_fog_near_dist;
__asm__(".extern D_L01_001DF9E8, 16");
extern f32 level_fog_far_dist;
__asm__(".extern D_L01_001DF9EC, 16");
extern f32 level_fog_near_intensity;
__asm__(".extern D_L01_001DF9F0, 16");
extern f32 level_fog_far_intensity;
__asm__(".extern D_L01_001DF9F4, 16");
extern void copy_memory_aligned(void *, void *, s32);
extern s32 autosave_request(s32, s32);

/* Saves a checkpoint: the hero's position and rotation, several hero, camera and level settings,
   and the per-object flags of the level. Flagged objects also bump a 3-bit count in the level's
   kill-count table. Does nothing while the hero's byte 0x25E4 is 4. */
void checkpoint_save(vu0_q *position, vu0_q *rotation) {
    s32 i;
    s32 level;
    u8 *count_byte;
    CheckpointRecord *saved;
    u8 *live_flag;

    if (hero.body_kind == 4) {
        return;
    }
    copy_memory_aligned(((CheckpointRecord *)checkpoint_saved_record)->data60, ((CheckpointRecord *)checkpoint_live_record)->data60, 0x404);
    level = level_current;
    live_flag = ((CheckpointRecord *)checkpoint_live_record)->vis;
    for (i = 0; i < 0x800 - 1; i++, live_flag++) {
        if (*live_flag == 0) {
            continue;
        }
        if (*live_flag != 1 && !(progress_flags[level][*live_flag - 2] & 0x80)) {
            continue;
        }
        ((CheckpointRecord *)checkpoint_saved_record)->vis[i] = *live_flag;
        if (i & 1) {
            count_byte = &moby_kill_counts[0][(i >> 1) + (level << 10)];
            if (((*count_byte >> 4) & 7) != 7) {
                *count_byte += 0x10;
            }
        } else {
            count_byte = &moby_kill_counts[0][(i >> 1) + (level << 10)];
            if ((*count_byte & 7) != 7) {
                *count_byte += 1;
            }
        }
    }
    saved = (CheckpointRecord *)checkpoint_saved_record;
    saved->valid = 1;
    saved->unk_10 = *position;
    *(vu0_q *)&saved->unk_20 = *rotation;
    saved->unk_30 = *(s32 *)&hero.body_moby->light;
    saved->unk_34 = *(s32 *)hero.body_moby->colour;
    saved->body_kind = hero.body_kind;
    saved->body_moby = (s32)hero.body_moby;
    saved->unk_5C = hero.unk_287A;
    saved->unk_38 = sound_slots_base.unk_B4;
    saved->unk_3C = sound_slots_base.unk_40;
    saved->unk_3D = sound_slots_base.unk_41;
    saved->unk_3E = sound_slots_base.unk_42;
    saved->unk_C64 = sound_stream_state.channels[0].track;
    saved->unk_C68 = level_chunk_current[0];
    saved->unk_3F = level_fog_red;
    saved->unk_40 = level_fog_green;
    saved->unk_41 = level_fog_blue;
    saved->unk_44 = level_fog_near_dist;
    saved->unk_48 = level_fog_far_dist;
    saved->unk_4C = level_fog_near_intensity;
    saved->unk_50 = level_fog_far_intensity;
    autosave_request(0, -1);
}
/* localdecomp:end func_L01_004A3610 */
