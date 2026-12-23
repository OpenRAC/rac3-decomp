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

typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0xB2 - 0x36];
    s16 fB2;
    u8 padB4[0x100 - 0xB4];
} GameModeHandlerLeaveMoby;

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x4B90 - 0x4958];
    u8 f4B90[1];
    u8 pad2[0x6D28 - 0x4B91];
    u8 fX[1];
} MenuDiscTableView;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 pad[3];
} Ent_0049AB20;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
    u8 pad[3];
} S_2EC7A8;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;
typedef struct {
    s32 v[12][3];
} OptionsButtonLabels;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} UnlockMenuRow;
typedef struct {
    s32 offset;
    s32 data;
    u16 size;
    s16 kind;
    s16 arg1;
    s16 arg0;
} GuiLayoutEntry;
typedef struct {
    s32 count;
    GuiLayoutEntry entries[1];
} GuiLayoutTable;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    u8 pad[11];
} S_2EC760_0049E648;

/* localdecomp:start func_L01_004A32E0 */
extern s32 text_get(s32);
extern f32 gui_screen_width_l01;
__asm__(".extern D_L01_001DC0E8_004A32E0, 16");
extern void *func_0011A264(void *, s32, s32);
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

    func_0011A264(spaces, 0, 0x40);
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
typedef struct {
    u8 pad0[0x34];
    u16 f34;
    u8 pad36[0x100 - 0x36];
} GameModeHandlerEnterMoby;
extern s32 D_L01_001D9730_004A34A8;
extern s32 D_L01_001D9734_004A34A8;
extern s32 draw_callback2_count;
__asm__(".extern D_L01_001DF988_004A34A8, 16");
extern GameModeHandlerEnterMoby *moby_array_004A34A8;
__asm__(".extern D_L01_001E001C_004A34A8, 16");
extern GameModeHandlerEnterMoby *moby_list_last_004A34A8;
__asm__(".extern D_L01_001E0024_004A34A8, 16");
extern void game_mode_push(s32, s32, s32, s32, s32);
extern s32 gfx_set_fill_color(s32, s32, s32);

/* Enters game mode 7: stores the two arguments (the first is the object whose callback
   `game_mode_7_update` runs each frame), sets the background to black and sets flag 0x80 (probably
   hidden) on every moby. */
void game_mode_handler_enter(s32 handler, s32 handler_arg) {
    GameModeHandlerEnterMoby *moby;
    game_mode_push(7, 1, 0, 0, 0);
    D_L01_001D9734_004A34A8 = handler_arg;
    D_L01_001D9730_004A34A8 = handler;
    draw_callback2_count = 0;
    gfx_set_fill_color(0, 0, 0);
    for (moby = moby_array_004A34A8; moby < moby_list_last_004A34A8; moby++) {
        moby->f34 |= 0x80;
    }
}
/* localdecomp:end func_L01_004A34A8 */

/* localdecomp:start func_L01_004A3548 */
typedef struct {
    u8 pad0[0x25C];
    s32 w25C;
    s32 w260;
    s32 w264;
} GameModeBackgroundView;
extern GameModeBackgroundView fog_flash_view_settings;
extern GameModeHandlerLeaveMoby *moby_array;
extern GameModeHandlerLeaveMoby *moby_list_last;
__asm__(".extern D_L01_001E001C, 16");
__asm__(".extern D_L01_001E0024, 16");
extern s32 game_mode_pop(s32, s32);
extern s32 gfx_set_fill_color(s32, s32, s32);

/* Leaves the mode entered by `game_mode_handler_enter`: pops the game mode, restores the background
   color and clears flag 0x80 on every moby. */
void game_mode_handler_leave(void) {
    GameModeHandlerLeaveMoby *moby;

    game_mode_pop(0, 0);
    gfx_set_fill_color(fog_flash_view_settings.w25C, fog_flash_view_settings.w260, fog_flash_view_settings.w264);
    for (moby = moby_array; moby < moby_list_last; moby++) {
        moby->f34 &= 0xFF7F;
    }
}
/* localdecomp:end func_L01_004A3548 */

/* localdecomp:start func_L01_004A35C0 */
extern void fill_words(unsigned int *dst, unsigned int val, int size);
extern char checkpoint_live_record[];
extern char checkpoint_saved_record[];
extern char D_L01_001E0D30[] __attribute__((section(".sdata")));

/* from rac2-decomp's func_L00_003588A8, renamed */
void func_L01_004A35C0(void)
{
    fill_words((unsigned int *)checkpoint_live_record, 0, 0xC70);
    fill_words((unsigned int *)checkpoint_saved_record, 0, 0xC70);
    fill_words((unsigned int *)D_L01_001E0D30, 0, 0x40);
}
/* localdecomp:end func_L01_004A35C0 */

/* localdecomp:start func_L01_004A3610 */
typedef int u128_3610 __attribute__((mode(TI)));
typedef struct {
    s32 valid;
    u8 pad04[0xC];
    u128_3610 q10;
    u128_3610 q20;
    s32 w30;
    s32 w34;
    s32 w38;
    u8 b3C, b3D, b3E, b3F, b40, b41;
    u8 pad42[2];
    f32 f44, f48, f4C, f50;
    s32 w54;
    s32 w58;
    s32 w5C;
    u8 data60[0x404];
    u8 vis[0x800];
    s32 wC64;
    s32 wC68;
    u8 padC6C[4];
} CheckpointRecord;
typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    u8 pad25C4[0x25E4 - 0x25C4];
    u8 b25E4;
    u8 pad25E5[0x287A - 0x25E5];
    s16 h287A;
} CheckpointHeroView;
typedef struct {
    u8 pad0[0x40];
    u8 b40, b41, b42, b43;
    u8 pad44[0xB4 - 0x44];
    s32 wB4;
} CheckpointSoundView;
typedef struct {
    u8 pad0[0x48];
    s16 h48;
} CheckpointStreamView;

extern CheckpointHeroView hero;
extern char checkpoint_live_record[];
extern char checkpoint_saved_record[];
extern CheckpointSoundView sound_slots_base;
extern CheckpointStreamView sound_stream_state;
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
void checkpoint_save(u128_3610 *position, u128_3610 *rotation) {
    s32 i;
    s32 level;
    u8 *count_byte;
    CheckpointRecord *saved;
    u8 *live_flag;

    if (hero.b25E4 == 4) {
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
    *(u128_3610 *)((u8 *)saved + 0x10) = *position;
    *(u128_3610 *)((u8 *)saved + 0x20) = *rotation;
    saved->w30 = *(s32 *)(hero.p25C0 + 0x38);
    saved->w34 = *(s32 *)(hero.p25C0 + 0x3C);
    saved->w54 = hero.b25E4;
    saved->w58 = (s32)hero.p25C0;
    saved->w5C = hero.h287A;
    saved->w38 = sound_slots_base.wB4;
    saved->b3C = sound_slots_base.b40;
    saved->b3D = sound_slots_base.b41;
    saved->b3E = sound_slots_base.b42;
    saved->wC64 = sound_stream_state.h48;
    saved->wC68 = level_chunk_current[0];
    saved->b3F = level_fog_red;
    saved->b40 = level_fog_green;
    saved->b41 = level_fog_blue;
    saved->f44 = level_fog_near_dist;
    saved->f48 = level_fog_far_dist;
    saved->f4C = level_fog_near_intensity;
    saved->f50 = level_fog_far_intensity;
    autosave_request(0, -1);
}
/* localdecomp:end func_L01_004A3610 */
