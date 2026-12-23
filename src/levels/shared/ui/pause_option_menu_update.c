#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_option_menu_update.h"

typedef struct {
    int f0;
    char pad[64];
} WeaponMenuCell;
typedef struct {
    s32 idx;
    u8 pad[0x40];
} S_482AE0;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct {
    u8 pad0[56];
    u16 x38;
    u8 pad3A[182];
} WeaponIconRow;
typedef struct Obj_484598 Obj_484598;
typedef struct {
    u8 pad[12];
    void (*fn)(Obj_484598 *);
} Vt_484598;
struct Obj_484598 {
    u8 pad[4];
    Vt_484598 *vt;
};
typedef struct { u8 pad[0x38]; u16 h38; u8 pad3A[0xF0 - 0x3A]; } QuickSelectIconRow;
typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[0x82];
    u16 x8A;
    u8 pad8C[0x64];
} QuickSelectWeaponRow;
typedef struct {
    u8 pad[56];
    u16 unk38;
    u8 pad2[182];
} VendorPricedRow;
typedef struct {
    u8 pad0[56];
    u16 f56;
    u8 pad58[182];
} Entry_00485FF8;
typedef struct {
    s32 id;
    u8 flag;
    u8 pad[0xAB];
} GalaxyMapEntry;
typedef struct {
    s32 obj;
    u8 pad[81];
    char name[91];
} Slot_00487740;
typedef struct ImageLoaderObject ImageLoaderObject;
typedef struct {
    u8 pad[12];
    void (*fn)(ImageLoaderObject *self);
} ImageLoaderVtable;
struct ImageLoaderObject {
    s32 pad;
    ImageLoaderVtable *vtbl;
};

/* declared by functions of L01_004838A0.c, which this file was cut from */
extern s32 gui_screen_set_next(s32);
extern void *pause_menu_exit_screen(void);

/* localdecomp:start func_L01_00483DD8 */
typedef struct {
    s32 w0;
    u8 pad4[4];
    u8 on;
    u8 pad9[7];
} PauseOptionRow;
extern u8 *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern u8 pause_option_menu_rows[8];
__asm__(".extern D_L01_001D84B0, 8");
extern s32 pause_option_menu_selection;
extern f32 pause_option_menu_highlight_step;
extern s32 pause_option_menu_row_actions[2];
__asm__(".extern D_L01_001D84BC, 16");
extern void func_L01_0047EC88_00483DD8(void);
extern void *pause_menu_exit_screen_00483DD8(void);
extern s32 gui_screen_set_next_00483DD8(s32);
extern void gui_screen_set_stopped(void *);
extern s32 level_sound_play(s32, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, u32);

/* Update callback of the three-option menu: moves the selection past disabled options, runs the
   chosen one on Cross, leaves the menu on Triangle, Select or Start, and places the highlight. */
void pause_option_menu_update(void *screen) {
    s32 pressed;
    s32 found;
    s32 i;
    PauseOptionRow *option;
    func_L01_0047EC88_00483DD8();
    pressed = *(s32 *)(hero_pad + 0x1C4);
    if (pressed & 0x4000) {
        found = 0;
        do {
            pause_option_menu_selection++;
            if (pause_option_menu_selection >= 3) {
                pause_option_menu_selection = 0;
            }
            if (((PauseOptionRow *)pause_option_menu_rows)[pause_option_menu_selection].on) {
                found = 1;
            }
        } while (!found);
        level_sound_play(3, 0, 0);
    } else if (pressed & 0x1000) {
        found = 0;
        do {
            pause_option_menu_selection--;
            if (pause_option_menu_selection < 0) {
                pause_option_menu_selection = 2;
            }
            if (((PauseOptionRow *)pause_option_menu_rows)[pause_option_menu_selection].on) {
                found = 1;
            }
        } while (!found);
        level_sound_play(3, 0, 0);
    } else if (pressed & 0x40) {
        if (((PauseOptionRow *)pause_option_menu_rows)[pause_option_menu_selection].on) {
            void (*action)(void) = (void (*)(void))pause_option_menu_row_actions[pause_option_menu_selection * 4];
            if (action != 0) {
                action();
                gui_screen_set_stopped(screen);
                level_sound_play(4, 0, 0);
            }
        }
    } else if (pressed & 0x910) {
        gui_screen_set_next_00483DD8(pause_menu_exit_screen_00483DD8());
        gui_screen_set_stopped(screen);
    }
    gui_element_set_position(0xD0028, 0.5f, 0.5f - pause_option_menu_highlight_step + (f32)pause_option_menu_selection * pause_option_menu_highlight_step);
    option = (PauseOptionRow *)pause_option_menu_rows;
    for (i = 2; i >= 0; i--) {
        if (option->on) {
            gui_element_set_colour(option->w0, 0x80808080);
        } else {
            gui_element_set_colour(option->w0, 0x80303030);
        }
        option++;
    }
}
/* localdecomp:end func_L01_00483DD8 */
