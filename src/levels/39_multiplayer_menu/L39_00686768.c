#include "common.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} S_00683550;
typedef struct {
    u8 pad0[0x48];
    s32 f48;
} T_00683550;

typedef struct Vt_00685D48 {
    u8 pad_00[0x30];
    s32 (*f30)(void *, void *, void *);
    s32 (*f34)(void *, void *, void *);
} Vt_00685D48;

typedef void (*Fn_00686768)(void *);
typedef struct S_00686768 {
    u8 pad[0x110];
    u8 *screens[1];
} S_00686768;

/* declared by functions of L39_00681758.c, which this file was cut from */
s32 func_L39_00688340(s32, s32, s32);

/* localdecomp:start func_L39_00686768 */
/*
 * mp_menu_manager_draw: Draws the lobby's screens: first the current screen (+0x270) through
 * its draw method (vtable +0x18), then every screen above it, up to the topmost popup (+0x274).
 * The port hooks this function.
 */
void func_L39_00686768(void *self_ptr) {
    S_00686768 *manager = self_ptr;
    u8 *manager_bytes = self_ptr;
    s32 i;
    s32 current = *(s32 *)(manager_bytes + 0x270);
    if (current >= 0) {
        u8 *screen = manager->screens[current];
        u8 *vt = *(u8 **)(screen + 0x60);
        Fn_00686768 draw = *(Fn_00686768 *)(vt + 0x18);
        draw(screen);
    }
    for (i = *(s32 *)(manager_bytes + 0x270) + 1; i <= *(s32 *)(manager_bytes + 0x274); i++) {
        u8 *screen = ((u8 **)(manager_bytes + 0x110))[i];
        u8 *vt = *(u8 **)(screen + 0x60);
        Fn_00686768 draw = *(Fn_00686768 *)(vt + 0x18);
        draw(screen);
    }
}
/* localdecomp:end func_L39_00686768 */

/* localdecomp:start func_L39_00686810 */
/*
 * mp_menu_screen_create: Builds the screen object for a screen id (0 to 42) out of the arena
 * (D_001DC208_sda): allocates its size with func_L01_00521C90, runs the screen's constructor
 * (the table in docs/port/MULTIPLAYER_UI.md lists them) and records the id in the object
 * (+0x108). The arena then moves on to the end of the object (+0x294) and shrinks by its size
 * (+0x298). Returns the object, or 0 for an unknown id.
 */
typedef struct S_00686810 {
    u8 pad0[0x108];
    s32 screen_id;
    u8 pad10C[0x294 - 0x10C];
    s32 arena_next;
    s32 object_size;
} S_00686810;

extern s32 func_L01_00521C90(s32, s32);
extern S_00686810 *func_L39_0068B4D0(s32);
extern S_00686810 *func_L39_0068CDA8(s32);
extern S_00686810 *func_L39_0068D808(s32);
extern S_00686810 *func_L39_0068E160(s32);
extern S_00686810 *func_L39_0068FFD8(s32);
extern S_00686810 *func_L39_00691E60(s32);
extern S_00686810 *func_L39_006932E8(s32);
extern S_00686810 *func_L39_00694E78(s32);
extern S_00686810 *func_L39_00695530(s32);
extern S_00686810 *func_L39_00696308(s32);
extern S_00686810 *func_L39_00698C28(s32);
extern S_00686810 *func_L39_00699838(s32);
extern S_00686810 *func_L39_0069C138(s32);
extern S_00686810 *func_L39_0069D2D8(s32);
extern S_00686810 *func_L39_0069E5C0(s32);
extern S_00686810 *func_L39_0069EB18(s32);
extern S_00686810 *func_L39_0069F650(s32);
extern S_00686810 *func_L39_006A05F8(s32);
extern S_00686810 *func_L39_006A0E80(s32);
extern S_00686810 *func_L39_006A2F50(s32);
extern S_00686810 *func_L39_006A57B0(s32);
extern S_00686810 *func_L39_006A69C0(s32);
extern S_00686810 *func_L39_006A9160(s32);
extern S_00686810 *func_L39_006ABC38(s32);
extern S_00686810 *func_L39_006ACEA8(s32);
extern S_00686810 *func_L39_006AF168(s32);
extern S_00686810 *func_L39_006AF810(s32);
extern S_00686810 *func_L39_006B0728(s32);
extern S_00686810 *func_L39_006B1080(s32);
extern S_00686810 *func_L39_006B2D50(s32);
extern S_00686810 *func_L39_006B3308(s32);
extern S_00686810 *func_L39_006B63B8(s32);
extern S_00686810 *func_L39_006B6CC8(s32);
extern S_00686810 *func_L39_006B9008(s32);
extern S_00686810 *func_L39_006BAB00(s32);
extern S_00686810 *func_L39_006BE7E0(s32);
extern S_00686810 *func_L39_006C4818(s32);
extern S_00686810 *func_L39_006C8050(s32);
extern S_00686810 *func_L39_006C8BE0(s32);
extern S_00686810 *func_L39_006CA2C0(s32);
extern S_00686810 *func_L39_006CAEC8(s32);
extern S_00686810 *func_L39_006CB4D8(s32);
__asm__(".extern D_001DC208_sda, 4");
extern s32 D_001DC208_sda;
__asm__(".extern D_001DC20C_sda, 4");
extern s32 D_001DC20C_sda;

s32 func_L39_00686810(void *manager, s32 id) {
    S_00686810 *screen = 0;

    if (id == 0) {
        screen = func_L39_0068B4D0(func_L01_00521C90(0x33C, D_001DC208_sda));
    } else if (id == 1) {
        screen = func_L39_0068CDA8(func_L01_00521C90(0x2C4, D_001DC208_sda));
    } else if (id == 2) {
        screen = func_L39_0068D808(func_L01_00521C90(0x778, D_001DC208_sda));
    } else if (id == 38) {
        screen = func_L39_006CAEC8(func_L01_00521C90(0x2B8, D_001DC208_sda));
    } else if (id == 3) {
        screen = func_L39_0068E160(func_L01_00521C90(0x3BC, D_001DC208_sda));
    } else if (id == 4) {
        screen = func_L39_0068FFD8(func_L01_00521C90(0x27C8, D_001DC208_sda));
    } else if (id == 5) {
        screen = func_L39_00691E60(func_L01_00521C90(0x169C, D_001DC208_sda));
    } else if (id == 6) {
        screen = func_L39_006932E8(func_L01_00521C90(0x3D8, D_001DC208_sda));
    } else if (id == 7) {
        screen = func_L39_00694E78(func_L01_00521C90(0x2BC, D_001DC208_sda));
    } else if (id == 8) {
        screen = func_L39_00695530(func_L01_00521C90(0x408, D_001DC208_sda));
    } else if (id == 9) {
        screen = func_L39_00696308(func_L01_00521C90(0x4C4, D_001DC208_sda));
    } else if (id == 10) {
        screen = func_L39_006C8BE0(func_L01_00521C90(0x4C0, D_001DC208_sda));
    } else if (id == 11) {
        screen = func_L39_00698C28(func_L01_00521C90(0x2B8, D_001DC208_sda));
    } else if (id == 12) {
        screen = func_L39_00699838(func_L01_00521C90(0x62C, D_001DC208_sda));
    } else if (id == 13) {
        screen = func_L39_0069C138(func_L01_00521C90(0x2E0, D_001DC208_sda));
    } else if (id == 42) {
        screen = func_L39_0069D2D8(func_L01_00521C90(0x2CC, D_001DC208_sda));
    } else if (id == 41) {
        screen = func_L39_0069E5C0(func_L01_00521C90(0x2B0, D_001DC208_sda));
    } else if (id == 14) {
        screen = func_L39_006A05F8(func_L01_00521C90(0x2D0, D_001DC208_sda));
    } else if (id == 15) {
        screen = func_L39_006A0E80(func_L01_00521C90(0x1644, D_001DC208_sda));
    } else if (id == 16) {
        screen = func_L39_006A2F50(func_L01_00521C90(0x340, D_001DC208_sda));
    } else if (id == 17) {
        screen = func_L39_006A57B0(func_L01_00521C90(0x1728, D_001DC208_sda));
    } else if (id == 18) {
        screen = func_L39_006A69C0(func_L01_00521C90(0x494, D_001DC208_sda));
    } else if (id == 19) {
        screen = func_L39_006A9160(func_L01_00521C90(0x3C0, D_001DC208_sda));
    } else if (id == 20) {
        screen = func_L39_006AF168(func_L01_00521C90(0x2AC, D_001DC208_sda));
    } else if (id == 21) {
        screen = func_L39_006ABC38(func_L01_00521C90(0x2E8, D_001DC208_sda));
    } else if (id == 23) {
        screen = func_L39_006ACEA8(func_L01_00521C90(0x3C4, D_001DC208_sda));
    } else if (id == 22) {
        screen = func_L39_006AF810(func_L01_00521C90(0x2A8, D_001DC208_sda));
    } else if (id == 24) {
        screen = func_L39_006B0728(func_L01_00521C90(0x2B0, D_001DC208_sda));
    } else if (id == 25) {
        screen = func_L39_006B1080(func_L01_00521C90(0x2898, D_001DC208_sda));
    } else if (id == 26) {
        screen = func_L39_006B2D50(func_L01_00521C90(0x2B0, D_001DC208_sda));
    } else if (id == 27) {
        screen = func_L39_006B3308(func_L01_00521C90(0x2F4, D_001DC208_sda));
    } else if (id == 28) {
        screen = func_L39_006B63B8(func_L01_00521C90(0x320, D_001DC208_sda));
    } else if (id == 29) {
        screen = func_L39_006B6CC8(func_L01_00521C90(0x2C8, D_001DC208_sda));
    } else if (id == 30) {
        screen = func_L39_006B9008(func_L01_00521C90(0x2B4, D_001DC208_sda));
    } else if (id == 31) {
        screen = func_L39_006BAB00(func_L01_00521C90(0x8768, D_001DC208_sda));
    } else if (id == 33) {
        screen = func_L39_006BE7E0(func_L01_00521C90(0x304, D_001DC208_sda));
    } else if (id == 34) {
        screen = func_L39_006CB4D8(func_L01_00521C90(0x2C4, D_001DC208_sda));
    } else if (id == 39) {
        screen = func_L39_0069F650(func_L01_00521C90(0x2CC, D_001DC208_sda));
    } else if (id == 35) {
        screen = func_L39_006C4818(func_L01_00521C90(0xD54, D_001DC208_sda));
    } else if (id == 36) {
        screen = func_L39_006C8050(func_L01_00521C90(0x3AC, D_001DC208_sda));
    } else if (id == 40) {
        screen = func_L39_0069EB18(func_L01_00521C90(0x2B4, D_001DC208_sda));
    } else if (id == 37) {
        screen = func_L39_006CA2C0(func_L01_00521C90(0x6B8, D_001DC208_sda));
    }
    if (screen != 0) {
        s32 size = screen->object_size;
        screen->screen_id = id;
        D_001DC208_sda = screen->arena_next;
        D_001DC20C_sda -= size;
    }
    return (s32)screen;
}
/* localdecomp:end func_L39_00686810 */

/* localdecomp:start func_L39_00686E40 */
/*
 * mp_menu_apply_requests: Applies the screen change requests the screens wrote into the
 * manager. +0x284 asks for a screen (0x2C means back one screen, 0x2D nothing): the current
 * screen is closed (vtable +0xF0) and the new one opened (+0xEC); when the table D_004AE240
 * gives it a fixed parent it restarts the stack at depth 0, otherwise it is pushed, or the
 * stack is cut back to an earlier occurrence of the same id. +0x288 replaces the current
 * screen. +0x28C opens a popup above the current screen (the top index +0x274 grows; the popup
 * flag +0x29C is set). Back on a popup removes it. All three requests are cleared afterwards,
 * and a change resets +0x278.
 */
typedef struct Vt_00686E40 {
    u8 pad0[0xEC];
    void (*open)(void *);
    void (*close)(void *);
} Vt_00686E40;

typedef struct O_00686E40 {
    u8 pad0[0x60];
    Vt_00686E40 *vt;
    u8 pad64[0x29C - 0x64];
    u8 is_popup;
} O_00686E40;

typedef struct S_00686E40 {
    u8 pad0[0x64];
    O_00686E40 *screens[(0x110 - 0x64) / 4];
    O_00686E40 *stack[(0x1C0 - 0x110) / 4];
    s32 ids[(0x270 - 0x1C0) / 4];
    s32 current;
    s32 popup_top;
    s32 changed;
    u8 pad27C[8];
    s32 goto_id;
    s32 replace_id;
    s32 popup_id;
} S_00686E40;

extern s32 D_004AE240[];

void func_L39_00686E40(void *self_ptr) {
    S_00686E40 *manager = self_ptr;
    s32 i;
    s32 parent;

    if (manager->goto_id == 0x2C) {
        if (manager->popup_top > manager->current) {
            manager->stack[manager->popup_top]->vt->close(manager->stack[manager->popup_top]);
            manager->stack[manager->popup_top] = 0;
            manager->ids[manager->popup_top] = 0x2D;
            manager->popup_top--;
        } else if (manager->current >= 0) {
            parent = D_004AE240[manager->ids[manager->current]];
            manager->stack[manager->current]->vt->close(manager->stack[manager->current]);
            manager->stack[manager->current] = 0;
            manager->ids[manager->current] = 0x2D;
            if (parent != 0x2C) {
                manager->current = 0;
                manager->stack[0] = manager->screens[parent];
                manager->ids[0] = parent;
            } else {
                manager->current--;
            }
            if (manager->current >= 0) {
                manager->stack[manager->current]->is_popup = 0;
                manager->stack[manager->current]->vt->open(manager->stack[manager->current]);
            }
        }
        if (manager->popup_top <= manager->current) {
            manager->popup_top = -1;
        }
    } else if (manager->goto_id != 0x2D) {
        if (manager->current >= 0) {
            manager->stack[manager->current]->vt->close(manager->stack[manager->current]);
        }
        if (D_004AE240[manager->goto_id] != 0x2C) {
            manager->current = 0;
        } else {
            manager->current++;
            for (i = 0; i < manager->current - 1; i++) {
                if (manager->ids[i] == manager->goto_id) {
                    manager->current = i;
                    break;
                }
            }
        }
        manager->stack[manager->current] = manager->screens[manager->goto_id];
        manager->ids[manager->current] = manager->goto_id;
        manager->stack[manager->current]->is_popup = 0;
        manager->stack[manager->current]->vt->open(manager->stack[manager->current]);
    } else if (manager->replace_id != 0x2D) {
        if (manager->current >= 0) {
            manager->stack[manager->current]->vt->close(manager->stack[manager->current]);
        }
        if (D_004AE240[manager->replace_id] != 0x2C) {
            manager->current = 0;
        }
        manager->stack[manager->current] = manager->screens[manager->replace_id];
        manager->ids[manager->current] = manager->replace_id;
        manager->stack[manager->current]->is_popup = 0;
        manager->stack[manager->current]->vt->open(manager->stack[manager->current]);
    } else if (manager->popup_id != 0x2D) {
        if (manager->popup_top < manager->current) {
            manager->popup_top = manager->current;
        }
        manager->popup_top++;
        manager->stack[manager->popup_top] = manager->screens[manager->popup_id];
        manager->ids[manager->popup_top] = manager->popup_id;
        manager->stack[manager->popup_top]->is_popup = 1;
        manager->stack[manager->popup_top]->vt->open(manager->stack[manager->popup_top]);
    }
    if (manager->goto_id != 0x2D || manager->replace_id != manager->goto_id || manager->popup_id != manager->replace_id) {
        manager->changed = 0;
    }
    manager->goto_id = 0x2D;
    manager->replace_id = 0x2D;
    manager->popup_id = 0x2D;
}
/* localdecomp:end func_L39_00686E40 */

/* localdecomp:start func_L39_00687268 */
/*
 * mp_menu_run_overlay: Opens the screen menu_id as a popup above the current one (request
 * +0x28C) and runs the menus by itself until it closes: it plays sound 0x15, then each round
 * waits a frame (func_00195410), runs the manager's update method (vtable +0xE8) and applies
 * the requests (mp_menu_apply_requests), until the popup level (+0x274) is what it was before.
 * It then plays sound 0x14. Callers use it to ask a question and wait for the answer.
 */
extern void func_L39_00686E40(void *);
extern s32 func_L39_00688340(s32, s32, s32);
extern void func_00195410(void);

void func_L39_00687268(void *manager, s32 menu_id) {
    s32 saved_popup;

    *(s32 *)((u8 *)manager + 0x28C) = menu_id;
    saved_popup = *(s32 *)((u8 *)manager + 0x274);
    func_L39_00686E40(manager);
    func_L39_00688340(0x15, 0, 0);
    do {
        func_00195410();
        (*(void (**)(void *))(*(u8 **)((u8 *)manager + 0x60) + 0xE8))(manager);
        func_L39_00686E40(manager);
    } while (*(s32 *)((u8 *)manager + 0x274) != saved_popup);
    func_L39_00688340(0x14, 0, 0);
}
/* localdecomp:end func_L39_00687268 */

/* localdecomp:start func_L39_006872E8 */
/*
 * mp_menu_message_box: Shows the lobby's message box (screen 11, the object at +0x90) and waits
 * for the player. text1 and text2 are joined with the format D_L39_002479A8 when both are not
 * empty, otherwise the one given is used; if both are empty it returns 0. The buttons (Yes, No,
 * OK, Cancel, Retry, Disconnect) come from the bits of the mask arg3, and arg4 and arg5 set the
 * box's two other settings (a byte and a float, for example 1.6 and 0.6 for the box size). It
 * runs the box with mp_menu_run_overlay (screen 11) and returns the button the player chose
 * (func_L39_00699828). The port uses it for all its messages.
 */
extern u8 D_L39_002479A8[];
extern s32 func_00120048(u8 *, u8 *, ...);
extern void func_L39_00687268(void *, s32);
extern void func_L39_00699668(void *, u8 *);
extern void func_L39_00699690_006872E8(void *, s32, f32, s32);
extern s32 func_L39_00699828(void *);

s32 func_L39_006872E8(void *manager, u8 *text1, u8 *text2, s32 buttons, f32 box_size, s32 is_tall) {
    u8 text[0xD0];
    void *box = *(void **)((u8 *)manager + 0x90);

    if (box != 0) {
        if (text1 != 0 && *text1 != 0) {
            if (text2 != 0 && *text2 != 0) {
                func_00120048(text, D_L39_002479A8, text1, text2);
                func_L39_00699668(box, text);
            } else {
                func_L39_00699668(box, text1);
            }
        } else if (text2 != 0 && *text2 != 0) {
            func_L39_00699668(box, text2);
        } else {
            return 0;
        }
        func_L39_00699690_006872E8(box, buttons, box_size, is_tall);
        func_L39_00687268(manager, 11);
        return func_L39_00699828(box);
    }
    return 0;
}
/* localdecomp:end func_L39_006872E8 */
