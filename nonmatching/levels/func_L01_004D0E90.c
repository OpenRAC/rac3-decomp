/* func_L01_004D0E90 (w12h, 2026-12-02): 380 diffs at all 34 places (was 498), file line, divs row 'func_L01_004D0E90 2'.
 * Rewritten after rac2's same HUD function (src/pal/game/0034F068-menu-g8.c update_item_status_hud_pal): Hud struct
 * fields, ITEM() macro, separate block-scoped loop counters (loop 1 i spilled, loop 3 i in s1 as retail), rac2's
 * enabled/capacity test, rows re-taken with rec = ITEM(w) (keeps the table base in s7: no madd), alpha as
 * bytes[3] (gives retail's s4 -> s3 copy before the reversed loop), rac2 float clamps in retail's compare order.
 * Frame 0xE0 and float tail now match. Left: (1) gcse expression table: retail's spill-slot order fits
 * (13258 + regno + off) % 281 exactly (obj = r116), this draft has 261, so retail had ~40 more real insns at gcse
 * time (max_cuid 560-563 vs 520-523): the original source is more verbose somewhere; not found. (2) loop 3: loop.c
 * hoists &D_L01_001DFD68[idx] (plus) and, in the rerun, 0x1C so i*0x1C is strength-reduced; retail keeps both in
 * the loop (likely the same missing RTL: rerun N must exceed the threshold ~63-65, here 60). The hoisted plus takes
 * fp, so `selected` spills (retail: fp). Tried: rac2's do { } while (0) on 0x70202080 (383, loop is phony),
 * ITEM inline function (same), list/slot spellings, prev spellings, shared i (all 380), slot_word as byte (433). */
#include "common.h"

/* localdecomp:start func_L01_004D0E90 */
typedef union { u32 word; u8 bytes[4]; } Color_004D0E90;
typedef struct { s32 name; u8 pad4[0x14]; s32 weapon; } Slot_004D0E90;
typedef struct { Slot_004D0E90 *slots; } List_004D0E90;
typedef struct {
    u8 active;
    u8 level;
    u8 pad2[0x66];
    s32 max;
    u8 pad6C[0x18];
    u16 x84;
    u8 pad86[0x6A];
} Weapon_004D0E90;
typedef struct { u8 data[0x3C]; } W3C_004D0E90;
typedef struct { u8 data[0x30]; } W30_004D0E90;
typedef struct { u8 data[0x88]; } W88_004D0E90;
typedef struct {
    u8 pad0[0x78];
    u8 ammoBar[0x58];
    u8 ammoIcon[0x40];
    u8 selectedIcon[0x134];
    u8 background[0x3C];
    u8 alphaSource[0x3C];
    W3C_004D0E90 slotColors[8];
    u8 pad49C[0x12C];
    W30_004D0E90 left;
    W30_004D0E90 right;
    u8 prompt[0x3C];
    W30_004D0E90 slots[8];
    u8 pad7E4[4];
    W88_004D0E90 hideWidgets[6];
    u8 padB18[0x20];
    s32 hideTimer;
    s32 hidden;
    u8 selectionMode;
    u8 padB41[3];
    s32 selected;
    u8 padB48[4];
    s32 alternateBolts;
} Hud_004D0E90;
extern List_004D0E90 *D_L01_001DFD68[];
extern u8 D_001439F4[];
extern u8 *D_L01_001D67C8[];
extern Weapon_004D0E90 D_L01_002C5600[];
extern u8 D_001425C0[];
extern s32 D_00142DE0[];
extern s32 D_001427F0[];
extern f32 D_L01_001DB718;
__asm__(".extern D_L01_001DB718, 4");
#define ITEM_004D0E90(n) (&D_L01_002C5600[D_001425C0[n]])

void func_L01_004D0E90(Hud_004D0E90 *self, s32 idx) {
    extern s32 func_L01_004526F8(void);
    extern void func_003AAF00(void *, s32);
    extern Color_004D0E90 *func_L01_004CC758(void *);
    extern void func_003AB988(void *, s32, s32);
    extern u8 *func_L01_004D25D0(u8 *, s32);
    extern void func_L01_004CD880(s32, s32 *, s32 *, s32 *);
    extern void func_003AB530(void *, s32, s32);
    extern void func_003ABBE0(void *, s32);
    extern void func_003ABBE8(void *, s32);
    extern s32 func_L01_00418DE0(s32, s32);
    extern s32 func_00396690(void);
    extern void func_L01_004CF498(void *, s32);
    extern void func_003AD590(void *, s32);
    extern void func_L01_004CF3A0(void *);
    extern f32 *func_003AB390(void *);
    s32 x, y, color;
    s32 sel_x, sel_y, sel_color;
    s32 previous, item;
    u32 limit;
    W3C_004D0E90 *widget;
    f32 scale, width;
    u32 slot_word;

    self->alternateBolts = func_L01_004526F8();
    if (D_L01_001DFD68[0]) {
        int i;
        if (!D_001439F4[0]) {
            func_003AAF00(&self->left, 1);
            func_003AAF00(&self->right, 0);
        } else {
            func_003AAF00(&self->left, 0);
            func_003AAF00(&self->right, 1);
        }
        for (i = 0; i < 8; i++) {
            if (!D_L01_001DFD68[0]->slots[i].name)
                func_003AAF00(&self->slots[i], 0);
            else {
                func_003AAF00(&self->slots[i], 1);
                func_003AB988(&self->slots[i], D_L01_001DFD68[0]->slots[i].name, 0);
            }
            widget = (W3C_004D0E90 *)func_L01_004D25D0(D_L01_001D67C8[0] + 0x1FCA8, 0) + i;
            func_003AAF00(widget, 0);
            x = 0; y = 0; color = 0;
            func_L01_004CD880(D_L01_001DFD68[0]->slots[i].weapon, &x, &y, &color);
            widget = (W3C_004D0E90 *)func_L01_004D25D0(D_L01_001D67C8[0] + 0x1FCA8, 0) + i;
            func_003AAF00(widget, 1);
            func_003AB530(widget, x, y);
            func_003ABBE0(widget, 100);
            func_003ABBE8(widget, 100);
            {
                s32 w = D_L01_001DFD68[0]->slots[i].weapon;
                Weapon_004D0E90 *rec = ITEM_004D0E90(w);
                if (rec->active) {
                    s32 level = rec->level;
                    s32 enabled = level != 0;
                    s32 capacity = rec->max;
                    if (capacity || enabled) {
                        s32 saved = 0;
                        if (level) {
                            func_L01_00418DE0(w, level - 1);
                            rec = ITEM_004D0E90(w);
                            saved = rec->max;
                            func_L01_00418DE0(w, level);
                        }
                        rec = ITEM_004D0E90(w);
                        func_003ABBE0(widget, rec->max - saved);
                        rec = ITEM_004D0E90(w);
                        if (rec->max > 0)
                            func_003ABBE8(widget, (D_00142DE0[w] >> 5) - saved);
                    }
                }
            }
        }
    }
    {
    s32 selected, present;
    if (self->selectionMode) selected = self->selected;
    else selected = func_00396690();
    sel_x = 0; sel_y = 0; sel_color = 0;
    present = ITEM_004D0E90(selected)->active;
    func_L01_004CD880(selected, &sel_x, &sel_y, &sel_color);
    func_L01_004CC758(self->selectedIcon)->word = sel_color;
    func_L01_004CF498(&self->hideWidgets[0], 1);
    func_L01_004CF498(&self->hideWidgets[1], 1);
    func_L01_004CF498(&self->hideWidgets[2], 1);
    func_L01_004CF498(&self->hideWidgets[3], 1);
    func_L01_004CF498(&self->hideWidgets[4], 1);
    {
        u32 w = func_L01_004CC758(&self->slots[0])->bytes[3];
        {
            int i;
            for (i = 1; i < 8; i++) {
                Color_004D0E90 *c = func_L01_004CC758(&self->slots[i]);
                c->word = (c->word & 0xFFFFFF) | (w << 24);
            }
        }
        {
            Color_004D0E90 *c = func_L01_004CC758(&self->left);
            c->word = (c->word & 0xFFFFFF) | (w << 24);
        }
        {
            Color_004D0E90 *c = func_L01_004CC758(&self->right);
            c->word = (c->word & 0xFFFFFF) | (w << 24);
        }
    }
    func_L01_004CF498(&self->hideWidgets[5], 1);
    slot_word = func_L01_004CC758(&self->slotColors[0])->word;
    {
        int i;
        for (i = 0; i < 8; i++) {
            previous = i;
            previous--;
            if (previous < 0) previous = 7;
            if (D_L01_001DFD68[idx] && D_L01_001DFD68[idx]->slots[i].name) {
                Slot_004D0E90 *slot = &D_L01_001DFD68[idx]->slots[i];
                Weapon_004D0E90 *rec;
                item = slot->weapon;
                rec = ITEM_004D0E90(item);
                if (rec->active && !D_001427F0[item] && rec->x84) {
                    W3C_004D0E90 *w = &self->slotColors[previous];
                    u32 color = 0x70202080;
                    func_L01_004CC758(w)->word = color;
                } else {
                    u32 color = 0x331465B7;
                    func_L01_004CC758(&self->slotColors[previous])->word = color;
                }
            }
            {
                Color_004D0E90 *c = func_L01_004CC758(&self->slotColors[previous]);
                c->word = (c->word & 0xFFFFFF) | ((slot_word >> 24) << 24);
            }
        }
    }
    {
        Color_004D0E90 *c = func_L01_004CC758(self->background);
        c->word = (c->word & 0xFFFFFF) | ((slot_word >> 24) << 24);
    }
    {
        u32 prompt_alpha = func_L01_004CC758(self->alphaSource)->word & 0xFF000000;
        {
            Color_004D0E90 *c = func_L01_004CC758(self->prompt);
            c->word = (c->word & 0xFFFFFF) | prompt_alpha;
        }
    }
    {
        u32 alpha, alpha_2;
        alpha = func_L01_004CC758(self->ammoIcon)->word & 0xFF000000;
        alpha_2 = func_L01_004CC758(self->selectedIcon)->word & 0xFF000000;
        limit = func_L01_004CC758(self)->word & 0xFF000000;
        if (limit < alpha) alpha = limit;
        {
            Color_004D0E90 *c = func_L01_004CC758(self->ammoIcon);
            if (limit < alpha_2) alpha_2 = limit;
            c->word = (c->word & 0xFFFFFF) | alpha;
        }
        {
            Color_004D0E90 *c = func_L01_004CC758(self->selectedIcon);
            c->word = (c->word & 0xFFFFFF) | alpha_2;
        }
    }
    if (self->hideTimer && --self->hideTimer == 0 && self->hidden != 1) {
        self->hidden = 1;
        func_003AAF00(self->prompt, 0);
        func_003AD590(&self->hideWidgets[0], -1);
        func_003AD590(&self->hideWidgets[1], -1);
        func_003AD590(&self->hideWidgets[2], -1);
        func_003AD590(&self->hideWidgets[3], -1);
        func_003AD590(&self->hideWidgets[4], -1);
        func_003AD590(&self->hideWidgets[5], -1);
        func_L01_004CF3A0(&self->hideWidgets[0]);
        func_L01_004CF3A0(&self->hideWidgets[1]);
        func_L01_004CF3A0(&self->hideWidgets[2]);
        func_L01_004CF3A0(&self->hideWidgets[3]);
        func_L01_004CF3A0(&self->hideWidgets[4]);
        func_L01_004CF3A0(&self->hideWidgets[5]);
    }
    if (selected && present) {
        if (ITEM_004D0E90(selected)->max > 0) {
            width = (f32)(D_00142DE0[selected] >> 5) / (f32)ITEM_004D0E90(selected)->max;
            scale = D_L01_001DB718 * (0.5f - width * 0.5f);
            width *= 30.0f;
            scale = scale < 1.0f ? 1.0f : scale;
            width *= scale;
            width = width > 30.0f ? 30.0f : width;
        } else width = 30.0f;
        *func_003AB390(self->ammoBar) = width;
    }
    }
}
/* localdecomp:end func_L01_004D0E90 */
