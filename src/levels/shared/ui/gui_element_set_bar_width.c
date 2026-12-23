#include "common.h"

/* localdecomp:start func_L01_004783E0 */
extern void func_L01_00517538(f32);
/* Sizes a GUI bar element by value / max (at most 1, and 0 for a negative max) times its full
   width. */
void func_L01_004783E0(s32 element_id, s32 value, s32 max, f32 full_width) {
    f32 ratio;
    if (max == 0) {
        max = 1;
    }
    if (max > 0) {
        ratio = (f32)value / (f32)max;
    } else {
        ratio = 0.0f;
    }
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    func_L01_00517538(full_width * ratio);
}
/* localdecomp:end func_L01_004783E0 */

/* localdecomp:start func_L01_00478450 */
extern void func_L01_005169C8(f32);
/* Sets a GUI model element's frame to value / max (at most 1, and 0 for a negative max) times
   the full frame. */
void func_L01_00478450(s32 element_id, s32 value, s32 max, f32 full_frame) {
    f32 ratio;
    if (max == 0) {
        max = 1;
    }
    if (max > 0) {
        ratio = (f32)value / (f32)max;
    } else {
        ratio = 0.0f;
    }
    if (ratio > 1.0f) {
        ratio = 1.0f;
    }
    func_L01_005169C8(full_frame * ratio);
}
/* localdecomp:end func_L01_00478450 */

/* localdecomp:start func_L01_004784C0 */
typedef struct {
    u8 kind;
    u8 level;
    u8 pad[0x66];
    s32 xp;
    u8 tail[0xF0-0x6C];
} Row_004784C0;
extern u8 D_001425C0[];
extern u8 D_L01_002C5600[];
extern s32 D_00142DE0[];
extern void func_L01_004783E0_004784C0(s32, s32, s32, f32, f32);
/* Sizes a weapon's XP bar: the XP gathered in its current level over what the level needs, or
   full when the row has no XP target. */
void func_L01_004784C0(s32 item,s32 element_id,f32 width,f32 height) {
    extern s32 func_L01_00418DE0(s32,s32);
    u8 *item_row = D_001425C0+item;
    Row_004784C0 *rows=(Row_004784C0 *)D_L01_002C5600;
    s32 previous_total;
    s32 level_total;
    if (rows[*item_row].xp>0) {
        previous_total=0;
        if (rows[*item_row].level) {
            previous_total=rows[*item_row].level;
            func_L01_00418DE0(item,previous_total-1);
            level_total=rows[*item_row].xp;
            func_L01_00418DE0(item,previous_total);
            previous_total=level_total;
        }
        func_L01_004783E0_004784C0(element_id,(D_00142DE0[item]>>5)-previous_total,rows[*item_row].xp-previous_total,width,height);
    } else {
        func_L01_004783E0_004784C0(element_id,1,1,width,height);
    }
}
/* localdecomp:end func_L01_004784C0 */

/* localdecomp:start func_L01_004785E8 */
typedef struct { u8 pad[4648]; s32 held_item; u8 pad2[9700 - 4652]; u8 body_kind; } S474;
extern S474 D_001A4BE0;
/* Returns the item in the hero's hand, or 0 when it is the wrench or the hero is not in
   Ratchet's body. */
s32 func_L01_004785E8(void) {
    S474 *hero_block = &D_001A4BE0;
    s32 item = hero_block->held_item;
    if (item == 9) item = 0;
    if (hero_block->body_kind) item = 0;
    return item;
}
/* localdecomp:end func_L01_004785E8 */

/* localdecomp:start func_L01_00478608 */
extern u8 D_L01_001E15E0[];
extern u8 D_L01_00221800[], D_L01_00221400[];
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 4");
/* Sets up the GUI: its handler tables, screen metrics, page, object table and two memory pools
   and, outside Vid-Comic levels, the four HUD screens. Returns 1 when both pools were set up. */
s32 func_L01_00478608(void)
{
    extern void func_L01_004CB540_00478608(s32);
    extern void func_003E9470(void);
    extern void func_003E72B8(s32);
    extern void *func_003E6C08();
    extern void *func_003B2DC8(s32);
    extern void func_003E5AA0(void *, s32);
    extern void func_003E6CD8(void *, s32, void *);
    extern void *func_003B42C0(void);
    extern void *func_003B42F8(s32);
    extern void *func_003B4380(void);
    extern void *func_003B43B0(s32);
    extern void func_003E69B0(void *, s32, void *);
    extern s32 func_003E6D10(void *, s32, s32, void *, s32);
    extern void func_003E6E10(void *, s32);
    extern s32 func_L01_0041A518(s32);
    extern void *func_L01_00479578(s32);
    extern void *func_L01_0047B638(s32);
    extern void *func_L01_0047C368(s32);
    extern void *func_L01_0047C4A8(void);
    extern void func_003E6FE0(void *);
    extern void func_003E8440(void *);
    s32 ok = 1;
    s32 i, r;
    u8 *gui;
    void *manager;
    func_L01_004CB540_00478608(1);
    func_003E9470();
    func_003E72B8(1);
    func_003E6C08();
    gui = D_L01_001E15E0;
    if (*(s32 *)(gui + 4) != 0) {
        manager = gui;
    } else {
        manager = func_003E6C08();
    }
    for (i = 0; i < 1; i++) {
        func_003E5AA0(func_003B2DC8(i), i);
        func_003E6CD8(manager, i, func_003B2DC8(i));
    }
    func_003E69B0(manager, 0, func_003B42C0());
    func_003E69B0(manager, 1, func_003B42F8(0));
    func_003E69B0(manager, 2, func_003B42F8(1));
    func_003E69B0(manager, 3, func_003B42F8(2));
    func_003E69B0(manager, 4, func_003B42F8(3));
    func_003E69B0(manager, 5, func_003B4380());
    func_003E69B0(manager, 6, func_003B43B0(0));
    func_003E69B0(manager, 7, func_003B43B0(1));
    func_003E69B0(manager, 8, func_003B43B0(1));
    func_003E69B0(manager, 9, func_003B43B0(1));
    r = func_003E6D10(manager, 0, 0x400, D_L01_00221800, 16);
    ok = (ok != 0) & (r != 0);
    r = func_003E6D10(manager, 1, 0x12000, D_L01_00221400, 100);
    ok = (ok != 0) & (r != 0);
    func_003E6E10(manager, 0);
    if (!func_L01_0041A518(D_001D545C)) {
        func_003E6FE0(func_L01_00479578(0));
        func_003E6FE0(func_L01_0047B638(0));
        func_003E6FE0(func_L01_0047C368(0));
        func_003E6FE0(func_L01_0047C4A8());
        func_003E8440(func_L01_00479578(0));
        func_003E8440(func_L01_0047B638(0));
        func_003E8440(func_L01_0047C368(0));
        func_003E8440(func_L01_0047C4A8());
    }
    return ok;
}
/* localdecomp:end func_L01_00478608 */

/* localdecomp:start func_L01_00478898 */
extern void func_L01_00478898(void);
extern void *func_003E6C08();

extern void func_003E69F8(void *);
extern u8 D_L01_001E15E0[];
 
/* Calls the method at vtable offset 0x10 of every object in the GUI manager's object table. */
void func_L01_00478898(void) {
    void *manager = D_L01_001E15E0;
    if (*(s32 *)((u8 *)manager + 0x4) == 0) {
        manager = func_003E6C08();
    }
    func_003E69F8(manager);
}
/* localdecomp:end func_L01_00478898 */

/* localdecomp:start func_L01_004788D0 */
typedef struct {
    u8 pad0[0x38];
    u16 icon;       /* 0x38 */
    u8 pad3A[0x8A - 0x3A];
    u16 max_ammo;   /* 0x8A */
    u8 pad8C[0xF0 - 0x8C];
} GunRow_004788D0;
typedef struct {
    u8 pad0[0x14];
    s32 recent_guns[2]; /* 0x14: recent_guns[1] and [2] */
} Game_004788D0;
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L01_001D8048, 1");
__asm__(".extern D_L01_001D8049, 1");
extern u8 D_L01_001D8048;
extern u8 D_L01_001D8049;
extern s32 D_L01_001D6694;       /* no size hint: Ps2EeAs reads it with `lui` */
extern u8 D_001425C0[];
extern s32 D_001427F0[];
extern s32 D_00142660[];
extern u8 D_L01_002C5600[];
extern u8 D_L01_001E15E0[];
extern s32 func_003E82F8(void);   /* its (unused) result keeps $v0 busy: the next temporary is $v1 */
extern void *func_003E6C08();
extern s32 func_003E6A60(void *);
extern void *func_003E6518(s32);
extern void func_003E6F18(void *, s32);
extern s32 func_L01_004785E8(void);
extern void func_L01_0047B798(s32, s32);
extern void func_L01_0047B820(s32, s32);
extern void func_L01_0047B9B8(s32);
extern void func_L01_0047C220(s32);

typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } List_004788D0;

/* hud_weapon_fill: each gameplay frame with a hand item other than the wrench: its icon,
   recent_guns[1] and [2] smaller, the ammo, the XP bar and V label; keeps the weapon HUD
   up for 20 more frames. The game block's address is written at each read (a pointer local
   would tie the recent gun to its register). */
void func_L01_004788D0(void) {
    List_004788D0 *group;
    List_004788D0 *list;
    s32 item;

    if (D_L01_001D8049 != 0) {
        return;
    }
    func_003E82F8();
    list = (List_004788D0 *)D_L01_001E15E0;
    if (list->x4) group = list;
    else group = func_003E6C08(list);
    func_003E6A60(group);
    if (D_L01_001D6694 != 5 && D_L01_001D8048 == 0) {
        item = func_L01_004785E8();
        if (item != 0) {
            func_L01_0047B798(((GunRow_004788D0 *)D_L01_002C5600)[D_001425C0[item]].icon, 0);
            if (((Game_004788D0 *)D_00142660)->recent_guns[0] != 0) {
                func_L01_0047B798(((GunRow_004788D0 *)D_L01_002C5600)[D_001425C0[((Game_004788D0 *)D_00142660)->recent_guns[0]]].icon, 1);
            } else {
                func_L01_0047B798(0, 1);
            }
            if (((Game_004788D0 *)D_00142660)->recent_guns[1] != 0) {
                func_L01_0047B798(((GunRow_004788D0 *)D_L01_002C5600)[D_001425C0[((Game_004788D0 *)D_00142660)->recent_guns[1]]].icon, 2);
            } else {
                func_L01_0047B798(0, 2);
            }
            func_L01_0047B820(D_001427F0[item], ((GunRow_004788D0 *)D_L01_002C5600)[D_001425C0[item]].max_ammo);
            func_L01_0047B9B8(item);
            func_L01_0047C220(8);
        }
    }
    D_L01_001D8048 = 0;
    func_003E6F18(func_003E6518(0), 20);
}
/* localdecomp:end func_L01_004788D0 */

/* localdecomp:start func_L01_00478AA0 */
extern void func_L01_00478AA0(void);
extern void *func_003E6C08();

extern void func_003E6A98(void *);
extern u8 D_L01_001E15E0[];
 
/* Runs and clears the callbacks queued at +0x64 of the GUI manager's data. */
void func_L01_00478AA0(void) {
    void *manager = D_L01_001E15E0;
    if (*(s32 *)((u8 *)manager + 0x4) == 0) {
        manager = func_003E6C08();
    }
    func_003E6A98(manager);
}
/* localdecomp:end func_L01_00478AA0 */

/* localdecomp:start func_L01_00478AD8 */
extern void func_L01_00478AD8(void);
extern void *func_003E6C08();

extern void func_003E6B28(void *);
extern u8 D_L01_001E15E0[];
 
/* Runs and clears the callbacks queued at +0x50 of the GUI manager's data. */
void func_L01_00478AD8(void) {
    void *manager = D_L01_001E15E0;
    if (*(s32 *)((u8 *)manager + 0x4) == 0) {
        manager = func_003E6C08();
    }
    func_003E6B28(manager);
}
/* localdecomp:end func_L01_00478AD8 */
