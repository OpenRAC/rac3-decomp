#include "common.h"

/* localdecomp:start func_L39_0068C718 */
/*
 * mp_profiles_screen_layout: Lays out the PROFILES screen (screen 0) when it opens: places the
 * frame panels and the profile name field and, through the separators (func_L39_0068A4A8), the
 * six profile rows (each with its position, size, flags 0x40 and alignment 3, 3, stepped down
 * by a fixed pitch). It shows the cursor hint only when the player is not signed in (D_001A5CD0
 * +0x174 is 0).
 */
typedef struct O_0068C718 O_0068C718;
typedef struct {
    u8 pad0[0x1C];
    void (*setFlags)(O_0068C718 *, s32, s32);
    u8 pad20[0x8];
    void (*setPos)(O_0068C718 *, f32, f32);
    void (*setSize)(O_0068C718 *, f32, f32);
    u8 pad30[0x10];
    void (*f40)(O_0068C718 *, s32);
    u8 pad44[0x4];
    void (*f48)(O_0068C718 *, s32, s32);
    void (*f4C)(O_0068C718 *, s32, s32);
} V_0068C718;
struct O_0068C718 {
    u8 pad0[0x60];
    V_0068C718 *vt;
};
typedef struct {
    f32 a, b, c, d;
    s32 e;
    s32 pad;
} A_0068C718;
typedef struct {
    s32 a;
    f32 b, c, d, e;
    s32 f;
} B_0068C718;
typedef struct {
    f32 x, row_y, w, h;
    s32 pad;
    f32 step;
} C_0068C718;

extern A_0068C718 D_L39_004AE2F0;
extern f32 D_L39_004AE308[];
extern A_0068C718 D_L39_004AE320;
extern B_0068C718 D_L39_004AE338;
extern C_0068C718 D_L39_004AE350;
extern f32 D_L39_004AE388[];
extern s32 D_L39_001A5CD0[];
extern void func_L39_0068A6D0(void *, s32, f32, f32, f32, f32, s32);
extern void func_L39_0068A4A8(void *, s32, s32, s32, f32, f32, f32, f32);
extern void func_L39_00689B58(void);
extern void func_L39_00689B80(void);

void func_L39_0068C718(void *menu)
{
    O_0068C718 **widgets = (O_0068C718 **)((u8 *)menu + 0x110);
    f32 row_y;
    s32 row;
    s32 next;

    func_L39_0068A6D0(menu, 0, D_L39_004AE2F0.a, D_L39_004AE2F0.b, D_L39_004AE2F0.c, D_L39_004AE2F0.d, D_L39_004AE2F0.e);
    widgets[0]->vt->setPos(widgets[0], D_L39_004AE308[0], D_L39_004AE308[1]);
    widgets[0]->vt->setSize(widgets[0], D_L39_004AE308[2], D_L39_004AE308[3]);
    widgets[0]->vt->setFlags(widgets[0], 1, 0);
    func_L39_0068A6D0(menu, 1, D_L39_004AE320.a, D_L39_004AE320.b, D_L39_004AE320.c, D_L39_004AE320.d, D_L39_004AE320.e);
    ((void (*)(void *, s32, s32, f32, f32, f32, f32, s32))func_L39_0068A4A8)(menu, 0, D_L39_004AE338.a, D_L39_004AE338.b, D_L39_004AE338.c, D_L39_004AE338.d, D_L39_004AE338.e, D_L39_004AE338.f);
    row_y = D_L39_004AE350.row_y;
    row = 0;
    do {
        next = row + 1;
        (*(O_0068C718 **)((u8 *)widgets + (next << 2)))->vt->setPos((*(O_0068C718 **)((u8 *)widgets + (next << 2))), D_L39_004AE350.x, row_y);
        (*(O_0068C718 **)((u8 *)widgets + (next << 2)))->vt->setSize((*(O_0068C718 **)((u8 *)widgets + (next << 2))), D_L39_004AE350.w, D_L39_004AE350.h);
        (*(O_0068C718 **)((u8 *)widgets + (next << 2)))->vt->f40((*(O_0068C718 **)((u8 *)widgets + (next << 2))), 1);
        (*(O_0068C718 **)((u8 *)widgets + (next << 2)))->vt->f4C((*(O_0068C718 **)((u8 *)widgets + (next << 2))), 0x40, 1);
        (*(O_0068C718 **)((u8 *)widgets + (next << 2)))->vt->f48((*(O_0068C718 **)((u8 *)widgets + (next << 2))), 3, 3);
        row_y += D_L39_004AE350.step;
        row = next;
    } while (row < 6);
    if (D_L39_001A5CD0[0x174 / 4] == 0) {
        ((void (*)(void *, f32, f32))func_L39_00689B58)(menu, D_L39_004AE388[0], D_L39_004AE388[1]);
    } else {
        ((void (*)(void *))func_L39_00689B80)(menu);
    }
}
/* localdecomp:end func_L39_0068C718 */

/* localdecomp:start func_L39_0068C918 */
/*
 * mp_profiles_screen_refresh: Per-frame refresh of the PROFILES screen (screen 0). It sets the
 * footer text 0x185C when there is no stored login, runs func_L39_00195010 while the account is
 * not signed in, then fills the six rows from the stored profiles (D_001FC6B0, 0x1F0 bytes
 * each): an active profile shows its key text and is selectable, an empty one is greyed. If
 * fewer than six exist the next row becomes the new-profile entry (text 0x10C8, grey
 * 0x80CCCCCC). The highlight is placed on the selected row with an end-piece mode that depends
 * on whether it is the first, the last, or in between.
 */
typedef struct O_0068C918 O_0068C918;
typedef struct {
    u8 pad0[0x1C];
    s32 (*setFlags)(O_0068C918 *, s32, s32);
    u8 pad20[0x4];
    void (*setText)(O_0068C918 *, void *);
    u8 pad28[0x8];
    void (*getPos)(O_0068C918 *, f32 *, f32 *);
    u8 pad34[0x1C];
    void (*setColor)(O_0068C918 *, u32);
} V_0068C918;
struct O_0068C918 {
    u8 pad0[0x60];
    V_0068C918 *vt;
};
typedef struct {
    u8 pad0[0x1D];
    u8 key[0xCF];
    u8 active;
    u8 pad1[0x1F0 - 0xED];
} S_0068C918;
typedef struct {
    u8 pad0[0x8];
    s32 state;
    u8 pad1[0x15C - 0xC];
    s32 f15C;
    u8 pad2[0x4];
    s32 f164;
} M_0068C918;
typedef struct {
    u8 pad0[0x8];
    f32 w, h, x, y, a, b;
} R_0068C918;

extern s32 D_L39_001A5E44 __attribute__((section(".data")));
extern M_0068C918 D_L39_001A43E0;
extern s32 D_L39_002403F8;
__asm__(".extern D_L39_002403F8, 16");
extern S_0068C918 D_001FC6B0_0068C918[];
extern u8 D_L39_00247B20_0068C918[];
extern R_0068C918 D_L39_004AE368;
extern char *func_00381FF0(s32);
extern void func_L39_00689E58(void *, char *, u32, f32, f32);
extern void func_L39_00195010(void);
extern s32 func_00120048(u8 *, u8 *, ...);
extern void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

typedef struct {
    u8 pad0[0x110];
    O_0068C918 *objs[7];
    u8 pad12C[0x290 - 0x12C];
    s32 selected;
    u8 pad294[0x334 - 0x294];
    s32 profile_count;
} P_0068C918;

void func_L39_0068C918(P_0068C918 *menu)
{
    u8 name[0x20];
    f32 x, y;
    s32 row;
    s32 selected;
    s32 mode;

    if (D_L39_001A5E44 == 0) {
        func_L39_00689E58(menu, func_00381FF0(0x185C), 0x706EC8FF, 1.0f, 1.0f);
    }
    if (D_L39_001A43E0.state != 2 || (D_L39_001A43E0.f15C < 3 && D_L39_001A43E0.f164 < 0 && D_L39_002403F8 != 1)) {
        func_L39_00195010();
    }
    menu->profile_count = 0;
    for (row = 0; row < 6; row++) {
        if ((&D_001FC6B0_0068C918[row])->active == 1) {
            menu->objs[row + 1]->vt->setFlags(menu->objs[row + 1], 3, 0);
            func_00120048(name, D_L39_00247B20_0068C918, D_001FC6B0_0068C918[row].key);
            menu->objs[row + 1]->vt->setText(menu->objs[row + 1], name);
            (menu->profile_count)++;
        } else {
            menu->objs[row + 1]->vt->setFlags(menu->objs[row + 1], 0, 0);
        }
    }
    if (menu->profile_count < 6) {
        menu->objs[menu->profile_count + 1]->vt->setText(menu->objs[menu->profile_count + 1], func_00381FF0(0x10C8));
        menu->objs[menu->profile_count + 1]->vt->setFlags(menu->objs[menu->profile_count + 1], 3, 0);
        menu->objs[menu->profile_count + 1]->vt->setColor(menu->objs[menu->profile_count + 1], 0x80CCCCCC);
    }
    mode = 0;
    selected = menu->selected;
    if (menu->profile_count > 0) {
        if (selected == 0) {
            mode = 2;
        } else if (menu->profile_count == selected || selected == 5) {
            mode = 1;
        } else {
            mode = 3;
        }
    }
    menu->objs[selected]->vt->getPos(menu->objs[selected], &x, &y);
    func_L39_00689F00(menu, mode, 3, 3, x + D_L39_004AE368.x, y + D_L39_004AE368.y,
                      D_L39_004AE368.w, D_L39_004AE368.h, D_L39_004AE368.a, D_L39_004AE368.b);
}
/* localdecomp:end func_L39_0068C918 */

/* localdecomp:start func_L39_0068CBE8 */
/*
 * mp_profiles_delete: Deletes profile arg1 on the PROFILES screen (screen 0): marks it
 * inactive, compacts the list of six by moving the later profiles up, raises the save flag
 * (D_001D82EC_sda) and, on the PROFILES screen, moves its state machine to 6. Returns 1.
 */
typedef struct {
    u8 pad0[0xEC];
    u8 active;
    u8 pad1[0x1F0 - 0xED];
} S_0068CBE8;

extern S_0068CBE8 D_001FC6B0[];
extern u8 D_001D82EC_sda;
extern s32 D_L39_002403F8;
__asm__(".extern D_L39_002403F8, 16");
extern s32 D_001DC3F4_sda;

s32 func_L39_0068CBE8(void *menu, s32 profile)
{
    s32 i;
    s32 next;
    S_0068CBE8 *slot;
    S_0068CBE8 *next_slot;

    (profile + D_001FC6B0)->active = 0;
    for (i = 0; i < 5; i = next) {
        next = i + 1;
        slot = &D_001FC6B0[i];
        if (slot->active == 0) {
            *slot = (D_001FC6B0 + 1)[i];
            next_slot = &D_001FC6B0[next];
            next_slot->active = 0;
        }
    }
    D_001D82EC_sda = 1;
    if (D_L39_002403F8 == 1) {
        D_001DC3F4_sda = 6;
    }
    return 1;
}
/* localdecomp:end func_L39_0068CBE8 */

/* localdecomp:start func_L39_0068CD28 */
/*
 * mp_item_desc_init: Fills the header of a screen item description (the first 0x48 bytes every
 * item kind starts with): the name text (at most 0x33 characters at +4, or empty) and four
 * floats, the item's rectangle (x, y, width, height at +0x38 to +0x44). mp_menu_build_items
 * reads these.
 */
void func_00120D28(s32, s32, s32);

void func_L39_0068CD28(u8 *item, s32 name, f32 x, f32 y, f32 width, f32 height)
{
    if (name != 0) {
        func_00120D28(item + 4, name, 0x33);
        *(s8 *)(item + 0x37) = 0;
    } else {
        *(s8 *)(item + 4) = 0;
    }
    *(f32 *)(item + 0x38) = x;
    *(f32 *)(item + 0x3C) = y;
    *(f32 *)(item + 0x40) = width;
    *(f32 *)(item + 0x44) = height;
}
/* localdecomp:end func_L39_0068CD28 */
