#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/update_boot_card_check.h"
#include "structs/globals_render.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/collision_types.h"
#include "structs/system_types.h"
#include "structs/stream.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void update_boot_card_check(void);
/* --- end of declarations from other files --- */


typedef struct {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ s32 unk_2C;
} TextTableInfo;
extern void *text_table;
extern struct Pad *hero_pad;
extern s32 boot_prompt_active;
extern s32 boot_prompt_step;
extern s32 boot_prompt_frames;
extern s32 boot_movie_queue[];
extern s32 movie_play_flags;
extern s32 popup_queue_push();
extern s32 popup_queue_show_next();
extern void font_select(s32);
extern s32 text_get(s32);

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
extern struct MemoryCardState memory_card_state;
extern struct DisplayIs50hz display_is_50hz;
extern s32 screen_width;
extern s32 boot_card_check_skip;
__asm__(".extern D_001D568C, 4");
__asm__(".extern D_001D5690, 4");
__asm__(".extern D_001D5694, 4");
__asm__(".extern D_001D5784, 4");

/* Updates and draws the boot screen's memory card check, one step per frame: it waits for the
   card status, shows a warning for a missing or unsuitable card, and continues on a button press
   or after a time limit. The text fades in and out on a frame timer. */
void update_boot_card_check(void) {
    extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
    extern void text_box_draw(s32, long, s32, s32, f32, f32, unsigned long);
    extern void font_draw_string(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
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
        if (memory_card_state.state != 2 || memory_card_state.timer >= 0) {
            boot_prompt_step = 1;
        }
        break;

    case 1:
    case 2:
    case 3:
        boot_prompt_active = 1;
        if (memory_card_state.state == 2 && memory_card_state.timer < 0) {
            if (memory_card_state.type != 2 || (memory_card_state.held != 0 && memory_card_state.save_slot < -1 && memory_card_state.unk_0C < 600)) {
                if (memory_card_state.type != 2) {
                    boot_prompt_step = 2;
                } else if (memory_card_state.save_slot != -4) {
                    boot_prompt_step = 3;
                }
                memory_card_state.unk_10 = 0;
                if (memory_card_state.timer < 0) {
                    memory_card_state.job_card = 0;
                    memory_card_state.timer = 7;
                }
            } else {
                memory_card_state.unk_10 = 0;
                if (memory_card_state.timer < 0) {
                    memory_card_state.job_card = 0;
                    memory_card_state.timer = 7;
                }
                boot_prompt_frames = 0;
                boot_prompt_step = 4;
            }
        }
        if (boot_prompt_frames >= 76 && (hero_pad->pressed & 0xFFFF0FFF)) {
            memory_card_state.unk_10 = 0;
            if (memory_card_state.timer < 0) {
                memory_card_state.job_card = 0;
                memory_card_state.timer = 7;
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
                font_draw_string((f32)(screen_width >> 1), 315.0f, scale, 0x80E0E0E0,
                                       text_get(0x24F), -1, scale, 1, 0, 0x80000000, 0.0f, 0.0f);
            }
        } else if (boot_prompt_step == 3) {
            f32 scale;
            scale = 1.0f;
            font_set_window_forward(text_box, 0, 0x1E0, 0x2C, 0x1D4, 0x100, 0xC8, 0x10, 3);
            text_box_draw((s32)text_box, 0x80E0E0E0, text_get(0x1FD9), -1, scale, scale, 0x80000000);
            if (boot_prompt_frames >= 76) {
                font_draw_string((f32)(screen_width >> 1), 315.0f, scale, 0x80E0E0E0,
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
        if (memory_card_state.save_slot == -1 && (hero_pad->pressed & 0xFFFF0FFF)) {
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
        if (memory_card_state.save_slot == -1 && (hero_pad->pressed & 0xFFFF0FFF)) {
            boot_prompt_frames = 0;
            boot_prompt_step = 8;
        } else if (boot_prompt_frames >= 151) {
            if (memory_card_state.save_slot == -1) {
                movie_play_flags = 0;
            } else {
                movie_play_flags = 0x80;
            }
            boot_movie_queue[0] = 3;
            if (display_is_50hz.unk_AD != 0) {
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
        if (display_is_50hz.unk_AD != 0) {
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
        if (memory_card_state.state == 2 && memory_card_state.timer < 0) {
            memory_card_state.job_card = 0;
            memory_card_state.timer = 0x18;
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

extern void boot_screen_step_set(s32);
extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void font_draw_string(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);

LINKER_REMNANT("asm/boot_elf/remnants", func_00382358);

extern struct TextTableInfo text_table_info[];
/* localdecomp:start func_00382360 */
__asm__(".extern D_001D99A0, 16");
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 key;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} TextTableEntry;

/* Returns the index of the text table entry with the given id, or -1. */
s32 text_find(s32 key)
{
    s32 index = -1;
    s32 i;
    for (i = 0; i < text_table_info[0].unk_2C; i++) {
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
