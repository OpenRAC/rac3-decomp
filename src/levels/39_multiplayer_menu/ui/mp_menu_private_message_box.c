#include "common.h"

typedef struct { u8 pad0[0xF4]; u8 *city_select_screen; } O_A;

/* localdecomp:start func_L39_006876A0 */
/*
 * mp_menu_private_message_box: Opens screen 28 (PRIVATE MESSAGE, object at +0xD4) as a question
 * or message box: a1 is the title text, a2 the message and a3 the button mask (for example 0x18
 * for two buttons, 5 for OK). After it closes it copies the screen's reply text into a4 when a4
 * is not 0 and returns the button the player pressed (8 and 4 are the confirming ones in the
 * callers).
 */
extern void func_L39_006B6A80(void *, s32);
extern void func_L39_006B6AA8(void *, s32);
extern void func_L39_006B6AD8(void *, s32);
extern void func_L39_00687268(void *, s32);
extern s32 func_L39_006B6AD0(s32);
extern s32 func_L39_006B6BC0(void *);
extern void func_1206F4(void *, s32);

s32 func_L39_006876A0(void *manager, s32 title, void *message, void *buttons, void *reply) {
    void *screen;

    screen = *(void **)((u8 *)manager + 0xD4);
    if (screen != 0) {
        func_L39_006B6A80(screen, title);
        func_L39_006B6AA8(screen, (s32)message);
        func_L39_006B6AD8(screen, (s32)buttons);
        func_L39_00687268(manager, 0x1C);
        if (reply != 0) {
            func_1206F4(reply, func_L39_006B6AD0((s32)screen));
        }
        return func_L39_006B6BC0(screen);
    }
    return 0;
}
/* localdecomp:end func_L39_006876A0 */

/* localdecomp:start func_L39_00687750 */
/*
 * mp_menu_run_popup_40: Opens screen 40 (a popup with no title of its own, object at +0x104),
 * sets it up and runs it with the value arg1 (func_L39_0069F618).
 */
void func_L39_00687268(void *, s32);
void func_L39_0069F5E8(s32);
void func_L39_0069F618(s32, s32);

void func_L39_00687750(void *manager, s32 enabled_weapons) {
    s32 screen;

    screen = *(s32 *)((u8 *)manager + 0x104);
    if (screen != 0) {
        /* Screen 40 is the weapon picker. enabled_weapons reaches this call in the second
           argument register. */
        func_L39_0069F5E8(screen);
        func_L39_00687268(manager, 0x28);
        func_L39_0069F618(screen, enabled_weapons);
    }
}
/* localdecomp:end func_L39_00687750 */

/* localdecomp:start func_L39_006877B0 */
/*
 * mp_menu_run_city_select: Opens screen 36 (City Select, the object the manager keeps in its first field),
 * runs it and returns the city the player picked (+0x2A8).
 */
extern void func_L39_006C87E0(void *a);
extern void func_L39_00687268(void *a, s32 b);
s32 func_L39_006877B0(O_A *manager) {
    u8 *screen = manager->city_select_screen;
    s32 city = 0;
    if (screen != 0) {
        func_L39_006C87E0(screen);
        func_L39_00687268(manager, 0x24);
        city = *(s32 *)(screen + 0x2A8);
    }
    return city;
}
/* localdecomp:end func_L39_006877B0 */

/* localdecomp:start func_L39_00687800 */
/*
 * mp_menu_titled_list: Opens screen 37, the titled list (object at +0xF8): arg2 is the table of
 * texts and arg3 how many (at most 256; a count of 0 or less returns -1 at once) and arg4 the
 * starting cursor. It runs the list and returns the index the player picked, or -1 when they
 * backed out (byte +0x6B4). The port also shows a server's extra screens through it.
 */
void func_L39_00687268(void *, s32);
void func_L39_006CAA70(void *);
void func_L39_006CAA98(void *, s32, s32);

s32 func_L39_00687800(void *manager, s32 title, s32 texts, s32 count, s32 cursor) {
    void *screen = *(void **)((u8 *)manager + 0xF8);
    if (count > 0) {
        if (screen != 0) {
            do {
                /* The title reaches this call in the second argument register. */
                func_L39_006CAA70(screen);
                func_L39_006CAA98(screen, texts, count);
            } while (0);
            do {
                *(s32 *)((u8 *)screen + 0x6B0) = cursor;
            } while (0);
            func_L39_00687268(manager, 0x25);
            if (*(u8 *)((u8 *)screen + 0x6B4) == 0) {
                return *(s32 *)((u8 *)screen + 0x6B0);
            }
        }
    }
    return -1;
}
/* localdecomp:end func_L39_00687800 */

/* localdecomp:start func_L39_006878A0 */
/*
 * mp_menu_two_choice_popup: Opens screen 41, a popup of two choices (object at +0x108, whose
 * texts are set before by func_L39_0069EAA8), runs it and returns the choice (+0x2A8), or -1
 * when the screen does not exist. The host's player menu in the staging room uses it.
 */
void func_L39_00687268(void *, s32);
void func_L39_0069EAA8(void *);

s32 func_L39_006878A0(void *manager) {
    s32 choice;
    void *screen;

    screen = *(void **)((u8 *)manager + 0x108);
    choice = -1;
    if (screen != 0) {
        func_L39_0069EAA8(screen);
        func_L39_00687268(manager, 0x29);
        choice = *(s32 *)((u8 *)screen + 0x2A8);
    }
    return choice;
}
/* localdecomp:end func_L39_006878A0 */

/* localdecomp:start func_L39_006878F0 */
/*
 * mp_menu_run_team_skin_picker: Opens screen 34, the player's team and skin picker (object at
 * +0xEC), places it at (a1, a2) (func_L39_006CC108) and runs it. Returns 1, or 0 when the
 * screen does not exist.
 */
extern void func_L39_006CC0E8(void *);
extern void func_L39_006CC108(void *, f32, f32);
extern void func_L39_00687268(void *, s32);

s32 func_L39_006878F0(void *manager, f32 x, f32 y) {
    void *screen = *(void **)((u8 *)manager + 0xEC);
    if (screen != 0) {
        func_L39_006CC0E8(screen);
        func_L39_006CC108(screen, x, y);
        func_L39_00687268(manager, 0x22);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_006878F0 */

/* localdecomp:start func_L39_00687968 */
/*
 * mp_menu_manager_init: Constructor of the lobby screen manager (class vtable D_L39_0047C208).
 * Runs the base constructor, sets the vtable, marks no current screen (+0x270 = -1) and no
 * popup (+0x274 = -1), the three request words (+0x284, +0x288, +0x28C) as 0x2D (nothing) and
 * clears the three tables of 43 entries: screen objects (+0x64), the stack (+0x110) and the ids
 * (+0x1C0, 0x2D).
 */
extern u8 D_L39_0047C208[];
void func_L39_0067EE00(void *);

void *func_L39_00687968(void *self) {
    u8 *manager;
    u8 *id_slot;
    s32 i;
    s32 no_screen;
    s32 no_request;

    manager = self;
    func_L39_0067EE00(self);
    *(u8 **)(manager + 0x60) = D_L39_0047C208;
    no_screen = -1;
    no_request = 0x2D;
    *(s32 *)(manager + 0x270) = no_screen;
    *(s32 *)(manager + 0x284) = no_request;
    *(s32 *)(manager + 0x288) = no_request;
    *(s32 *)(manager + 0x274) = no_screen;
    *(s32 *)(manager + 0x28C) = no_request;
    id_slot = manager + 0x1C0;
    i = 0x2A;
    do {
        *(s32 *)(id_slot - 0x15C) = 0;
        i--;
        *(s32 *)(id_slot - 0xB0) = 0;
        *(s32 *)id_slot = 0x2D;
        id_slot += 4;
    } while (i >= 0);
    return manager;
}
/* localdecomp:end func_L39_00687968 */
