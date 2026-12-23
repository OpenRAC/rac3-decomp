#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_00160c40.h"
#include "names/variants/boot_elf/text/save/update_boot_card_check.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void update_boot_card_check(void);
/* --- end of declarations from other files --- */


extern s32 func_0011A264(s32, s32, s32);
extern s32 operator_new_placement(s32, s32);
extern void * gui_memory_map_construct();
extern s32 hud_gui;
typedef struct {
    u8 pad[0x84];
    s32 f84;
} PacketBufferInfo;
extern PacketBufferInfo packet_buffer_info;
extern s32 packet_buffer_info_00381228[];
extern s32 hud_gui_00381228[];
extern void func_11A264(s32, s32, s32);
extern s32 operator_new_placement(s32, s32);
extern void * gui_memory_map_construct();
typedef struct { u8 p0[4]; s32 f4; u8 p8[4]; s32 fC; u8 p10[0x14]; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; } BootGsBufferLayout;
typedef struct { u8 p0[0x18]; u8 *f18; u8 p1C[0x5C]; s32 f78; } BootMemoryBuffers;
typedef struct { u8 p0[7]; u8 f7; u8 p8[0x1C]; s32 f24; u8 p28[0x14]; s16 f3C; u8 p3E[2]; u8 f40; u8 f41; u8 f42; u8 f43; s32 f44; u8 p48[6]; s16 f4E; u8 p50[0x1C]; s32 f6C; u8 p70[6]; s16 f76; u8 p78[0x44]; s32 fBC; u8 pC0[6]; s16 fC6; } BootMusicState;
typedef struct { u8 p0[0x64C]; s32 f64C; u8 p650[0x38]; s32 f688; s32 f68C; } BootDiscToc;
typedef struct { s32 f0; u8 p4[0xB3]; u8 fB7; } BootRegionSettings;
typedef struct { u8 p0[0x15C]; s32 f15C; u8 p160[4]; s32 f164; } S_142430_37D200;
typedef struct { u8 p0[0x2C]; s32 f2C; } TextTableInfo;
typedef struct { u8 p0[0x1A0]; s32 f1A0; s32 f1A4; } BootPadButtons;
typedef struct { s32 a; s32 b; } BootLevelSelectEntry;
typedef struct { s32 off; s32 size; } H_37D200;
extern BootGsBufferLayout gs_buffer_addresses;
extern BootMemoryBuffers packet_buffer_info_00381280;
extern BootMusicState sound_stream_state;
extern BootDiscToc disc_toc;
extern BootRegionSettings display_is_50hz;
extern S_142430_37D200 memory_card_state;
extern TextTableInfo text_table_info_00381280;
extern u8 front_end_active;
extern s32 vram_alloc_ptr;
extern void *hud_archive;
extern s32 hero_health[];
extern s32 game_mode_pending;
extern s32 game_mode;
extern s32 game_mode_previous;
extern s32 mode_frame_count;
extern s32 frame_counter_total;
extern s32 sound_def_count;
extern s32 sound_def_table;
extern u8 boot_sound_defs[];
extern void *text_table;
extern s32 boot_front_end_done;
extern unsigned long frame_timer_total;
extern s32 boot_level_select_row;
extern s32 boot_level_select_code_step;
extern BootLevelSelectEntry boot_level_select_entries[1];
extern s32 D_001D575C[2];
extern s32 boot_level_select_code[2];
extern void *hero_pad;
extern s32 boot_demo_combo_cooldown;
extern s32 boot_gui_screen;
extern s32 boot_idle_frames;
extern s32 boot_prompt_active;
extern s32 boot_prompt_step;
extern s32 boot_prompt_frames;
extern s32 boot_movie_queue[];
extern s32 movie_play_flags;
extern s32 D_00142BA4[];
extern s32 level_pending;
extern f32 frame_load_ratio;
extern u8 level_visited[8];
extern s32 disc_read_start(s32, s32, s32);
extern void gfx_set_fill_color(s32, long, long);
extern void gfx_put_draw_env(void);
extern void queue_clear_packet(s32);
extern void queue_frame_setup(void);
extern s32 sce_gs_sync_v(s32);
extern void display_env_apply(void);
extern s32 disc_read_update(s32);
extern void wad_decompress(u8 *, u32);
extern void load_level_sound_bank(s32 a, s32 idx);
extern void hud_load(void);
extern void screen_change_apply(void);
extern void packet_buffer_kick(void);
extern void packet_buffer_swap(void);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_display_copy(s32);
extern void update_all_pads(void);
extern s32 boot_screen_step_get(void);
extern void boot_screen_step_set_short(s32);
extern s32 popup_queue_push();
extern s32 popup_queue_show_next();
extern void font_select(s32);
extern void gui_update_sources(void);
extern void front_gui_update_context();
extern void packet_upload_texture(u8 *, s32, s32, s32);
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void save_screen_request_close(void);
extern s32 gui_screen_get(s32 arg0, s32 *arg1);
extern s32 gui_screen_state();
extern s32 gui_screen_close(s32 a);
extern void *main_menu_screen();
extern void gui_screen_reset_state(void *);
extern s32 gui_screen_open(s32 arg0);
extern void packet_set_gs_register(s32, unsigned long);
extern void begin_dma_section(s32);
extern void gui_run_deferred_calls(void);
extern void front_gui_draw_context(s32);
extern void gui_run_deferred_calls_2(void);
extern s32 text_get(s32);
extern void font_draw_string_00381280(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
extern void dma_close_draw_section(void);
extern void run_movie_session(void);
extern void stream_update();
extern void card_screen_update(void);
extern void memcard_update(void);
extern void save_card_run_state(void);
extern void packet_wait_flags(s32);
extern void set_display_registers(void);

/* localdecomp:start func_00381B98 */
/* Returns 0. */
s32 func_00381B98(void) {
    return 0;
}
/* localdecomp:end func_00381B98 */

/* localdecomp:start func_00381BA0 */
/* Empty function. */
s32 func_00381BA0(void) {
}
/* localdecomp:end func_00381BA0 */

/* localdecomp:start func_00381BA8 */
/* Empty function. */
s32 func_00381BA8(void) {
}
/* localdecomp:end func_00381BA8 */

/* localdecomp:start func_00381BB0 */
/* Empty function. */
s32 func_00381BB0(void) {
}
/* localdecomp:end func_00381BB0 */

/* localdecomp:start func_00381BB8 */
/* Empty function. */
s32 func_00381BB8(void) {
}
/* localdecomp:end func_00381BB8 */

/* localdecomp:start func_00381BC0 */
extern u8 skin_worn[];
/* Returns the byte at `skin_worn`. */
u8 skin_get(void) {
    return skin_worn[0];
}
/* localdecomp:end func_00381BC0 */

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/* localdecomp:start func_00381BD0 */
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 gui_empty_screen_ready;
extern s32 gui_empty_screen[2];
__asm__(".extern D_001D9898, 4");
__asm__(".extern D_001D9880, 8");
/* Returns the two-word object at `gui_empty_screen`, initializing it with `gui_screen_init` on the first
   call. */
s32 *gui_empty_screen_get(void) {
    if (gui_empty_screen_ready == 0) {
        gui_screen_init(gui_empty_screen, 0, 0, 0, 0, 0);
        gui_empty_screen_ready = 1;
    }
    return gui_empty_screen;
}
/* localdecomp:end func_00381BD0 */

/* localdecomp:start func_00381C18 */
extern s32 * gui_empty_screen_get();
/* Makes sure the object at `gui_empty_screen` is initialized. */
void gui_empty_screen_ensure(void) {
    gui_empty_screen_get();
}
/* localdecomp:end func_00381C18 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00381C38);

/* localdecomp:start func_00381C40 */
/* Empty function. */
s32 func_00381C40(void) {
}
/* localdecomp:end func_00381C40 */

/* localdecomp:start func_00381C48 */
/* Empty function. */
s32 func_00381C48(void) {
}
/* localdecomp:end func_00381C48 */

/* localdecomp:start func_00381C50 */
/* Empty function. */
s32 func_00381C50(void) {
}
/* localdecomp:end func_00381C50 */

/* localdecomp:start func_00381C58 */
/* Returns 0. */
s32 func_00381C58(void) {
    return 0;
}
/* localdecomp:end func_00381C58 */

/* localdecomp:start func_00381C60 */
/* Returns 0. */
s32 func_00381C60(void) {
    return 0;
}
/* localdecomp:end func_00381C60 */

/* localdecomp:start func_00381C68 */
/* Empty function. */
s32 func_00381C68(void) {
}
/* localdecomp:end func_00381C68 */

/* localdecomp:start func_00381C70 */
/* Empty function. */
s32 func_00381C70(void) {
}
/* localdecomp:end func_00381C70 */

/* localdecomp:start func_00381C78 */
/* Empty function. */
s32 func_00381C78(void) {
}
/* localdecomp:end func_00381C78 */

/* localdecomp:start func_00381C80 */
/* Empty function. */
s32 func_00381C80(void) {
}
/* localdecomp:end func_00381C80 */

/* localdecomp:start func_00381C88 */
/* Returns 0. */
s32 func_00381C88(void) {
    return 0;
}
/* localdecomp:end func_00381C88 */

/* localdecomp:start func_00381C90 */
/* Returns 1. */
s32 func_00381C90(void) {
    return 1;
}
/* localdecomp:end func_00381C90 */

/* localdecomp:start func_00381C98 */
typedef struct {
    u8 p0[8]; s32 f8; s32 fC; s32 f10; s32 f14; s16 h18; u8 p1A[0x15C - 0x1A];
    s32 f15C; u8 p160[4]; s32 f164; s32 f168;
} BootMemoryCardState;
typedef struct { u8 p0[0xAD]; u8 bAD; } S_143950_00381C98;
typedef struct { u8 p0[0x1A4]; s32 f1A4; } S_1D52FC_00381C98;
extern BootMemoryCardState memory_card_state_00381C98;
extern S_143950_00381C98 display_is_50hz_00381C98;
extern void *hero_pad;
extern s32 screen_width;
extern s32 boot_prompt_active;
extern s32 boot_prompt_step;
extern s32 boot_prompt_frames;
extern s32 boot_card_check_skip;
extern s32 boot_movie_queue[];
extern s32 movie_play_flags;
__asm__(".extern D_001D568C, 4");
__asm__(".extern D_001D5690, 4");
__asm__(".extern D_001D5694, 4");
__asm__(".extern D_001D5784, 4");
extern s32 popup_queue_push();
extern s32 popup_queue_show_next();
extern void font_select(s32);
extern s32 text_get(s32);

/* Updates and draws the boot screen's memory card check, one step per frame: it waits for the
   card status, shows a warning for a missing or unsuitable card, and continues on a button press
   or after a time limit. The text fades in and out on a frame timer. */
void update_boot_card_check(void) {
    extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
    extern void text_box_draw(s32, long, s32, s32, f32, f32, unsigned long);
    extern void font_draw_string_00381CC0(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
    extern void boot_screen_step_set(s32);
    extern void front_end_exec_program(void);
    s16 text_box[16];
    s32 color;
    s32 text;

    if (boot_prompt_frames < 75) color = (boot_prompt_frames - 12) * 224 / 25;
    else color = (138 - boot_prompt_frames) * 224 / 25;
    if (color < 0) color = 0;
    if (color > 224) color = 224;
    boot_prompt_frames++;
    color = (color | (((color << 16) | 0x80000000) | (color << 8)));
    font_select(1);

    /* `boot_prompt_step` is the step of this screen and `boot_prompt_frames` counts the frames spent in it. */
    switch (boot_prompt_step) {
    case 0:
        boot_prompt_active = 1;
        if (memory_card_state_00381C98.f15C != 2 || memory_card_state_00381C98.f164 >= 0) {
            boot_prompt_step = 1;
        }
        break;

    case 1:
    case 2:
    case 3:
        boot_prompt_active = 1;
        if (memory_card_state_00381C98.f15C == 2 && memory_card_state_00381C98.f164 < 0) {
            if (memory_card_state_00381C98.f8 != 2 || (memory_card_state_00381C98.f14 != 0 && memory_card_state_00381C98.h18 < -1 && memory_card_state_00381C98.fC < 600)) {
                if (memory_card_state_00381C98.f8 != 2) {
                    boot_prompt_step = 2;
                } else if (memory_card_state_00381C98.h18 != -4) {
                    boot_prompt_step = 3;
                }
                memory_card_state_00381C98.f10 = 0;
                if (memory_card_state_00381C98.f164 < 0) {
                    memory_card_state_00381C98.f168 = 0;
                    memory_card_state_00381C98.f164 = 7;
                }
            } else {
                memory_card_state_00381C98.f10 = 0;
                if (memory_card_state_00381C98.f164 < 0) {
                    memory_card_state_00381C98.f168 = 0;
                    memory_card_state_00381C98.f164 = 7;
                }
                boot_prompt_frames = 0;
                boot_prompt_step = 4;
            }
        }
        if (boot_prompt_frames >= 76 && (((S_1D52FC_00381C98 *)hero_pad)->f1A4 & 0xFFFF0FFF)) {
            memory_card_state_00381C98.f10 = 0;
            if (memory_card_state_00381C98.f164 < 0) {
                memory_card_state_00381C98.f168 = 0;
                memory_card_state_00381C98.f164 = 7;
            }
            boot_prompt_frames = 0;
            boot_prompt_step = 4;
        }
        if (boot_prompt_step == 2) {
            f32 scale;
            font_set_window_forward(text_box, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            scale = 1.0f;
            text_box_draw((s32)text_box, 0x80E0E0E0, text_get(0x1FDB), -1, scale, scale, 0x80000000);
            if (boot_prompt_frames >= 76) {
                font_draw_string_00381CC0((f32)(screen_width >> 1), 315.0f, scale, 0x80E0E0E0,
                                       text_get(0x24F), -1, scale, 1, 0, 0x80000000, 0.0f, 0.0f);
            }
        } else if (boot_prompt_step == 3) {
            f32 scale;
            scale = 1.0f;
            font_set_window_forward(text_box, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            text_box_draw((s32)text_box, 0x80E0E0E0, text_get(0x1FD9), -1, scale, scale, 0x80000000);
            if (boot_prompt_frames >= 76) {
                font_draw_string_00381CC0((f32)(screen_width >> 1), 315.0f, scale, 0x80E0E0E0,
                                       text_get(0x24F), -1, scale, 1, 0, 0x80000000, 0.0f, 0.0f);
            }
        }
        break;

    case 4:
        font_set_window_forward(text_box, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0x168, 0x10, 3);
        text = text_get(0x242);
        text_box_draw((s32)text_box, color, text, -1, 1.0f, 1.0f, 0x80000000);
        font_set_window_forward(text_box, 0, 0x1E0, 0xC, 0x1F4, 0x100, 0xC8, 0x12, 3);
        text = text_get(0x245);
        text_box_draw((s32)text_box, color, text, -1, 1.25f, 1.25f, 0x80000000);
        if (memory_card_state_00381C98.h18 == -1 && (((S_1D52FC_00381C98 *)hero_pad)->f1A4 & 0xFFFF0FFF)) {
            boot_card_check_skip = 1;
        }
        boot_prompt_active = 1;
        if (boot_prompt_frames >= 151) {
            if (boot_card_check_skip != 0) {
                boot_prompt_frames = 0;
                boot_prompt_step = 8;
            } else {
                boot_prompt_frames = 0;
                boot_prompt_step = 6;
            }
        }
        break;

    case 6:
        boot_prompt_active = 1;
        font_set_window_forward(text_box, 0, 0x1E0, 0x20, 0x1E0, 0x100, 0xC8, 0x12, 3);
        text_box_draw((s32)text_box, color, text_get(0x1B75), -1, 1.2f, 1.2f, 0x80000000);
        if (memory_card_state_00381C98.h18 == -1 && (((S_1D52FC_00381C98 *)hero_pad)->f1A4 & 0xFFFF0FFF)) {
            boot_prompt_frames = 0;
            boot_prompt_step = 8;
        } else if (boot_prompt_frames >= 151) {
            if (memory_card_state_00381C98.h18 == -1) {
                movie_play_flags = 0;
            } else {
                movie_play_flags = 0x80;
            }
            boot_movie_queue[0] = 3;
            if (display_is_50hz_00381C98.bAD != 0) {
                popup_queue_push(boot_movie_queue, 0x1D);
            } else {
                popup_queue_push(boot_movie_queue, 0x1F);
            }
            popup_queue_show_next(boot_movie_queue);
            boot_prompt_frames = 0;
            boot_prompt_step = 8;
        }
        break;

    case 7:
        movie_play_flags = 0;
        if (display_is_50hz_00381C98.bAD != 0) {
            popup_queue_push(boot_movie_queue, 0x1D);
        } else {
            popup_queue_push(boot_movie_queue, 0x1F);
        }
        boot_movie_queue[0] = 4;
        popup_queue_show_next(boot_movie_queue);
        boot_prompt_frames = 0;
        boot_prompt_step = 8;
        break;

    case 8:
        boot_prompt_active = 0;
        boot_screen_step_set(10);
        if (memory_card_state_00381C98.f15C == 2 && memory_card_state_00381C98.f164 < 0) {
            memory_card_state_00381C98.f168 = 0;
            memory_card_state_00381C98.f164 = 0x18;
        }
        break;

    case 9:
        boot_prompt_active = 1;
        font_set_window_forward(text_box, 0, 0x1E0, 0x20, 0x1E0, 0x100, 0xC8, 0x10, 3);
        text_box_draw((s32)text_box, color, text_get(0x1700), -1, 1.0f, 1.0f, 0x80000000);
        if (boot_prompt_frames >= 151) {
            front_end_exec_program();
        }
        break;
    }
}
/* localdecomp:end func_00381C98 */

typedef struct { u8 p0[0xAD]; u8 bAD; } S_143950_381CC0;
typedef struct { u8 p0[8]; s32 f8; s32 fC; s32 f10; s32 f14; s16 h18; u8 p1A[0x15C - 0x1A]; s32 f15C; u8 p160[4]; s32 f164; s32 f168; } S_142430_381CC0;
typedef struct { u8 p0[0x1A4]; s32 f1A4; } S_1D52FC_381CC0;
extern S_143950_381CC0 display_is_50hz_00381CC0;
extern S_142430_381CC0 memory_card_state_00381CC0;
extern S_1D52FC_381CC0 *hero_pad_00381CC0;
extern s32 boot_prompt_active;
extern s32 boot_prompt_step;
extern s32 boot_prompt_frames;
extern s32 boot_card_check_skip;
extern s32 movie_play_flags;
extern s32 screen_width;
extern s32 boot_movie_queue[];
extern void font_select(s32);
extern void boot_screen_step_set(s32);
extern s32 popup_queue_push();
extern s32 popup_queue_show_next();
extern s32 text_get(s32);
extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void font_draw_string_00381CC0(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);

LINKER_REMNANT("asm/boot_elf/remnants", func_00382358);

extern void *text_table;
typedef struct { u8 pad0[0x2C]; s32 f2C; } S_00318CC0_0037DF28;
extern S_00318CC0_0037DF28 text_table_info[];
/* localdecomp:start func_00382360 */
__asm__(".extern D_001D99A0, 16");
typedef struct { s32 unk00; s32 key; s32 unk08; s32 unk0C; } TextTableEntry;

/* Returns the index of the text table entry with the given id, or -1. */
s32 text_find(s32 key)
{
    s32 index = -1;
    s32 i;
    for (i = 0; i < text_table_info[0].f2C; i++) {
        if (((TextTableEntry *)text_table)[i].key == key) {
            index = i;
            break;
        }
    }
    return index;
}
/* localdecomp:end func_00382360 */

extern s32 text_find(s32);
/* localdecomp:start func_003823D0 */
extern char text_empty_string;
__asm__(".extern D_001D5788, 1");
/* Returns the string for a text id, or the fallback string at `text_empty_string` (probably empty) if the
   table has no such id. */
s32 text_get(s32 id) {
    s32 text;
    s32 index = text_find(id);
    text = (s32)&text_empty_string;
    if (index >= 0) { index <<= 4; index += (s32)text_table; text = *(s32 *)index; }
    return text;
}
/* localdecomp:end func_003823D0 */
