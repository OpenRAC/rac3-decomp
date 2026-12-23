#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001df950.h"
#include "names/variants/levels/shared/ui/pause_menu_vidcomic_screen.h"

typedef struct Obj_4917A0 Obj_4917A0;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj_4917A0 *);
} Vt_4917A0;
struct Obj_4917A0 {
    s32 pad;
    Vt_4917A0 *vt;
};
typedef struct S_492AF0 S_492AF0;
typedef struct { u8 pad[0xC]; void (*fC)(S_492AF0 *); } V_492AF0;
struct S_492AF0 { s32 f0; V_492AF0 *vt; };
typedef struct Obj_492EE8 Obj_492EE8;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj_492EE8 *);
} Vt_492EE8;
struct Obj_492EE8 {
    s32 pad;
    Vt_492EE8 *vt;
};

/* localdecomp:start func_L01_004962F0 */
extern void disc_read_update(s32);
extern Obj_4917A0 *image_loader_get(s32);
extern s32 vidcomic_menu_image_buffer;
extern void gui_slot_release(s32);
extern void buffer_pool_release(s32);

/* Stop callback of the five-entry selection screen: releases GUI slot 13 and the image loader,
   waits for the disc and returns the pooled buffer. */
void vidcomic_menu_stop(void) {
    S_492AF0 *loader;
    gui_slot_release(13);
    loader = ((S_492AF0 * (*)(s32))image_loader_get)(0);
    loader->vt->fC(loader);
    ((s32 (*)(s32))disc_read_update)(1);
    buffer_pool_release(vidcomic_menu_image_buffer);
}
/* localdecomp:end func_L01_004962F0 */

/* localdecomp:start func_L01_00496338 */
extern void pause_menu_screen_draw_empty_00496338();

/* Pre-draw callback of the five-entry selection screen; the routine it calls is empty. */
void vidcomic_menu_pre_draw(void) {
    pause_menu_screen_draw_empty_00496338();
}
/* localdecomp:end func_L01_00496338 */

/* localdecomp:start func_L01_00496358 */
extern void pause_menu_screen_post_draw_00496358();

/* Post-draw callback of the five-entry selection screen: runs the pause menu's shared post-draw. */
void vidcomic_menu_post_draw(void) {
    pause_menu_screen_post_draw_00496358();
}
/* localdecomp:end func_L01_00496358 */

/* localdecomp:start func_L01_00496378 */
extern s32 pause_menu_vidcomic_screen(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 vidcomic_menu_record_ready;
extern s32 vidcomic_menu_record[2];
extern void vidcomic_menu_start();
extern void vidcomic_menu_stop();
extern void vidcomic_menu_update();
extern void vidcomic_menu_pre_draw_00496378(void);
extern void vidcomic_menu_post_draw_00496378();
/* Returns the five-entry selection screen record, setting it up with its five callbacks on first
   use. */
s32 pause_menu_vidcomic_screen(void) {
    if (vidcomic_menu_record_ready == 0) {
        gui_screen_init(vidcomic_menu_record, (s32)vidcomic_menu_start, (s32)vidcomic_menu_stop, (s32)vidcomic_menu_update, (s32)vidcomic_menu_pre_draw_00496378, (s32)vidcomic_menu_post_draw_00496378);
        vidcomic_menu_record_ready = 1;
    }
    return (s32)vidcomic_menu_record;
}
/* localdecomp:end func_L01_00496378 */

/* localdecomp:start func_L01_004963D0 */
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad4958[0x7260 - 0x4958];
    u8 f7260[1];
} S_4963D0d_004963D0;
typedef struct S_4963D0o_004963D0 S_4963D0o_004963D0;
typedef struct {
    u8 pad0[0x10];
    s32 (*fn10)(S_4963D0o_004963D0 *, s32);
} S_4963D0vt_004963D0;
struct S_4963D0o_004963D0 {
    u8 pad0[8];
    S_4963D0vt_004963D0 *vt;
    u8 pad0C[0x44];
    Obj_4917A0 *f50;
};
typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
} S_513C08g_004963D0;
typedef struct {
    s32 (*f0)(void);
    s32 f4;
    s32 (*f8)(void);
} Vt_4963D0_004963D0;

extern void detail_screen_gui_create(void);
extern void level_sound_play(s32, s32, s32);
extern s32 level_current_004963D0;
__asm__(".extern D_001D545C_004963D0, 16");
extern Vt_4963D0_004963D0 *class_vtable_get_kind0_004963D0(s32, s32);
extern u8 D_L01_001D9190_004963D0;
extern s32 D_L01_001D9198_004963D0;
extern void *buffer_pool_take(s32);
extern Obj_4917A0 *image_loader_get(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
extern S_4963D0d_004963D0 disc_toc;
extern S_513C08g_004963D0 gui_manager_l01[];
extern S_513C08g_004963D0 *gui_manager_init(void);
extern s32 gui_manager_current_page(S_513C08g_004963D0 *);
extern S_4963D0o_004963D0 *gui_page_find_element(s32, s32);
extern s32 gui_sprite_type_id_l01;

/* Start callback of the screen with root element 0x470000: builds its GUI, plays level sound
   0x12, calls the level 3 or level 7 class method, resets the state and gives the picture
   element a pooled buffer to load into. */
void func_L01_004963D0(void) {
    S_513C08g_004963D0 *manager;
    S_513C08g_004963D0 *ready_manager;
    S_4963D0o_004963D0 *picture;
    detail_screen_gui_create();
    level_sound_play(0x12, 0, 0);
    if (level_current_004963D0 == 3) {
        Vt_4963D0_004963D0 *methods = class_vtable_get_kind0_004963D0(0x1936, 0x10);
        if (methods != 0) {
            methods->f8();
        }
    } else if (level_current_004963D0 == 7) {
        Vt_4963D0_004963D0 *methods = class_vtable_get_kind0_004963D0(0x1AD1, 0xC);
        if (methods != 0) {
            methods->f0();
        }
    }
    D_L01_001D9190_004963D0 = 0;
    D_L01_001D9198_004963D0 = ((u32)buffer_pool_take(1) + 0xF) & 0xFFFFFFF0;
    image_loader_configure(image_loader_get(0), D_L01_001D9198_004963D0, 0, disc_toc.f4954, (s32)disc_toc.f7260);
    manager = gui_manager_l01;
    if (manager->w4 != 0) {
        ready_manager = manager;
    } else {
        ready_manager = gui_manager_init();
    }
    picture = gui_page_find_element(gui_manager_current_page(ready_manager), 0x47001C);
    if (picture == 0 || picture->vt->fn10(picture, gui_sprite_type_id_l01) == 0) {
        picture = 0;
    }
    picture->f50 = image_loader_get(0);
}
/* localdecomp:end func_L01_004963D0 */

/* localdecomp:start func_L01_00496518 */
typedef struct { u8 pad0[4]; s32 (*f4)(void); u8 pad8[4]; s32 (*fC)(void); } Vt_00496518;
extern u8 D_L01_001D9190;
extern s16 D_L01_001D9192;
extern f32 D_L01_001D9194;
extern f32 screen_fade_level[] __attribute__((section(".sdata")));
extern u8 *hero_pad[] __attribute__((section(".sdata")));
extern u8 *hero_pad_00496518;
extern s32 level_current_00496518;
extern Vt_00496518 *class_vtable_get_kind0_00496518(s32, s32);
extern void detail_screen_gui_release(void);
extern void pause_menu_set_exit_action(s32);
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);
extern void gui_screen_set_stopped(s32);

/* Per-frame update of the 0x470000 screen. State 0 asks the level 3 or level 7 class what to do
   (square also leaves), state 1 waits for triangle and state 2 counts up to a delay, then
   releases the screen's slots and leaves. */
void func_L01_00496518(s32 screen) {

    if (D_L01_001D9190 == 1) {
        if (*(s32 *)(hero_pad[0] + 0x1C4) & 0x10) {
            D_L01_001D9190 = 0;
        }
    } else if (D_L01_001D9190 == 2) {
        D_L01_001D9192++;
        if ((D_L01_001D9194 * 5.0f + 2.0f) / 6.0f <= D_L01_001D9192) {
            detail_screen_gui_release();
            gui_screen_set_next(pause_menu_exit_screen());
            gui_screen_set_stopped(screen);
        }
    } else if (level_current_00496518 == 3) {
        Vt_00496518 *methods = class_vtable_get_kind0_00496518(0x1936, 0x10);
        if (methods != 0) {
            if (methods->f4() != 0 || (*(s32 *)(hero_pad_00496518 + 0x1C4) & 0x80)) {
                pause_menu_set_exit_action(4);
                gui_screen_set_next(pause_menu_exit_screen());
                gui_screen_set_stopped(screen);
            } else if (methods->fC() != 0) {
                gui_screen_set_next(pause_menu_exit_screen());
                gui_screen_set_stopped(screen);
            }
        }
    } else if (level_current_00496518 == 7) {
        Vt_00496518 *methods = class_vtable_get_kind0_00496518(0x1AD1, 0xC);
        if (*(s32 *)(hero_pad[0] + 0x1C4) & 0x80) {
            pause_menu_set_exit_action(4);
            gui_screen_set_next(pause_menu_exit_screen());
            gui_screen_set_stopped(screen);
        } else if (methods != 0) {
            s32 choice = methods->f4();
            if (choice == 1) {
                gui_screen_set_next(pause_menu_exit_screen());
                gui_screen_set_stopped(screen);
            } else if (choice == 3) {
                pause_menu_set_exit_action(10);
                D_L01_001D9190 = 2;
                screen_fade_level[0] = 1.0f;
                D_L01_001D9192 = 0;
            } else if (choice == 2) {
                D_L01_001D9190 = 1;
            }
        }
    }
}
/* localdecomp:end func_L01_00496518 */

/* localdecomp:start func_L01_00496710 */
extern Obj_4917A0 *image_loader_get(s32);
extern s32 D_L01_001D9198;
extern void detail_screen_gui_release(void);
extern void level_sound_play(s32, s32, s32);
extern void disc_read_update(s32);
extern void buffer_pool_release(s32);
/* Stop callback of the 0x470000 screen: releases its GUI slots and the image loader, plays level
   sound 20, waits for the disc and returns the pooled buffer. */
void func_L01_00496710(void) {
    Obj_492EE8 *loader;
    detail_screen_gui_release();
    level_sound_play(20, 0, 0);
    loader = ((Obj_492EE8 * (*)(s32))image_loader_get)(0);
    loader->vt->fn(loader);
    disc_read_update(1);
    buffer_pool_release(D_L01_001D9198);
}
/* localdecomp:end func_L01_00496710 */

/* localdecomp:start func_L01_00496768 */
extern void pause_menu_screen_draw_empty_00496768();

/* Pre-draw callback of the 0x470000 screen; the routine it calls is empty. */
void func_L01_00496768(void) {
    pause_menu_screen_draw_empty_00496768();
}
/* localdecomp:end func_L01_00496768 */

/* localdecomp:start func_L01_00496788 */
typedef struct { u8 pad0[8]; s32 (*fn)(void); } Vt_496788;
extern u8 D_L01_001D9190;
extern s16 D_L01_001D9192;
extern f32 D_L01_001D9194;
extern s32 level_current[] __attribute__((section(".sdata")));
extern Vt_496788 *class_vtable_get_kind0(s32, s32);
extern void message_box_draw(s32 r);
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void pause_menu_screen_post_draw(void);

/* Post-draw callback of the 0x470000 screen: in state 1 on level 7 draws the message box the
   class asks for, in state 2 fades the screen out, then runs the pause menu's shared post-draw. */
void func_L01_00496788(void) {
    if (D_L01_001D9190 == 1) {
        if (level_current[0] == 7) {
            Vt_496788 *methods = class_vtable_get_kind0(0x1AD1, 0xC);
            if (methods != 0) {
                s32 text_id = methods->fn();
                if (text_id != -1) {
                    message_box_draw(text_id);
                } else {
                    D_L01_001D9190 = 0;
                }
            }
        }
    } else if (D_L01_001D9190 == 2) {
        fill_screen_rgba(0, 0, 0, (s32)(D_L01_001D9192 / ((D_L01_001D9194 * 5.0f + 2.0f) / 6.0f) * 255.0f));
    }
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_00496788 */

/* localdecomp:start func_L01_00496868 */
extern s32 func_L01_00496868(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 D_L01_001E0B88;
extern s32 D_L01_001E0B70[2];
extern void func_L01_004963D0();
extern void func_L01_00496710();
extern void func_L01_00496518();
extern void func_L01_00496768_00496868(void);
extern void func_L01_00496788();
/* Returns the 0x470000 screen record, setting it up with its five callbacks on first use. */
s32 func_L01_00496868(void) {
    if (D_L01_001E0B88 == 0) {
        gui_screen_init(D_L01_001E0B70, (s32)func_L01_004963D0, (s32)func_L01_00496710, (s32)func_L01_00496518, (s32)func_L01_00496768_00496868, (s32)func_L01_00496788);
        D_L01_001E0B88 = 1;
    }
    return (s32)D_L01_001E0B70;
}
/* localdecomp:end func_L01_00496868 */
