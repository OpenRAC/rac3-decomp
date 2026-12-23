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

/* FAKEMATCH: asm body: whole function (route 2, user-approved last resort). Loop 1's same-register
 * lui/lw loads, its preheader reload registers and the loop-3 order could not be reached from C (47 diffs
 * at best, see the C version kept under #if 0 below and nonmatching/README). Body = retail instructions with
 * symbol names. */
#if 0 /* C version (47 diffs) */
/* Updates player idx's quick select ring: fills the eight slots with their weapons' icons,
   colors and ammo and XP bars, shows the selected item, and hides the ring when its timer runs
   out. */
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
    /* FAKEMATCH: 40 unused locals move slot_word's pseudo so its >> 24 sorts to retail's spill slot 0x70 */
    s32 dz0, dz1, dz2, dz3, dz4, dz5, dz6, dz7, dz8, dz9, dz10, dz11, dz12, dz13, dz14, dz15, dz16, dz17, dz18, dz19, dz20, dz21, dz22, dz23, dz24, dz25, dz26, dz27, dz28, dz29, dz30, dz31, dz32, dz33, dz34, dz35, dz36, dz37, dz38, dz39;
    u32 slot_word;
    List_004D0E90 **pages;

    self->alternateBolts = func_L01_004526F8();
    /* FAKEMATCH: volatile barrier after the first call, with pages set after it: the D_L01_001DFD68 high stays after
     * the alternateBolts store, and sw $a1 goes in the first jal's delay slot as retail */
    __asm__ volatile("");
    pages = D_L01_001DFD68;
    /* FAKEMATCH: the entry list pointer pinned to $s0 (with an empty asm so the pin holds); this changes reload's
     * register order so loop 1's preheader spill/reload registers match retail (retail has it in $v0) */
    if (({ register List_004D0E90 *v __asm__("$16") = D_L01_001DFD68[0]; __asm__("" : "+r"(v)); v; })) {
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
                /* FAKEMATCH: $a1 = 1 pinned and an empty asm that clobbers $a0, so $a1 is set first (bnel steals it) and
                 * move $a0 goes in the jal delay slot */
                { register s32 one __asm__("$5") = 1; __asm__("" : "+r"(one) : : "$4"); func_003AAF00(&self->slots[i], one); }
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
                if (ITEM_004D0E90(w)->active) {
                    s32 level = ITEM_004D0E90(w)->level;
                    s32 enabled = level != 0;
                    s32 capacity = ITEM_004D0E90(w)->max;
                    if (capacity || enabled) {
                        s32 saved = 0;
                        if (level) {
                            func_L01_00418DE0(w, level - 1);
                            saved = ITEM_004D0E90(w)->max;
                            func_L01_00418DE0(w, level);
                        }
                        func_003ABBE0(widget, ITEM_004D0E90(w)->max - saved);
                        if (ITEM_004D0E90(w)->max > 0)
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
            previous = i - 1;
            if (previous < 0) previous = 7;
            if (pages[idx] && pages[idx]->slots[i].name) {
                item = pages[idx]->slots[i].weapon;
                
                /* FAKEMATCH: the empty asms on o (no code) keep mult + addu instead of combine's mtlo + madd, and the 40 of them
                 * bring max_cuid to retail's (gcse hash table 281 buckets; loop 3 over loop.c's hoist threshold at the rerun) */
                { Weapon_004D0E90 *rec = ({ s32 o = D_001425C0[item] * 0xF0;
                    __asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));__asm__("" : "+r"(o));
                    (Weapon_004D0E90 *)((u8 *)D_L01_002C5600 + o); });
                if (rec->active && !D_001427F0[item] && rec->x84) {
                    u32 color = 0x70202080;
                    func_L01_004CC758(&self->slotColors[previous])->word = color;
                } else {
                    /* do { } while (0) group as rac2 src/pal/game/0034F068-menu-g8.c: register order of the colour constants */
                    do { u32 color = 0x331465B7;
                    func_L01_004CC758(&self->slotColors[previous])->word = color; } while (0);
                }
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
#endif
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_L01_004D0E90\n"
    ".ent func_L01_004D0E90\n"
    "func_L01_004D0E90:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0xE0\n"
    "	sd $21, 0xA8($sp)\n"
    "	daddu $21, $4, $0\n"
    "	sd $16, 0x80($sp)\n"
    "	sd $17, 0x88($sp)\n"
    "	sd $18, 0x90($sp)\n"
    "	sd $19, 0x98($sp)\n"
    "	sd $20, 0xA0($sp)\n"
    "	sd $22, 0xB0($sp)\n"
    "	sd $23, 0xB8($sp)\n"
    "	sd $fp, 0xC0($sp)\n"
    "	sd $31, 0xC8($sp)\n"
    "	swc1 $f20, 0xD0($sp)\n"
    "	jal func_L01_004526F8\n"
    "	sw $5, 0x18($sp)\n"
    "	sw $2, 0xB4C($21)\n"
    "	addiu $3, $sp, 0x10\n"
    "	addiu $2, $sp, 0xC\n"
    "	addiu $4, $sp, 0x14\n"
    "	sw $2, 0x3C($sp)\n"
    "	lui $2, %hi(D_L01_001DFD68)\n"
    "	lw $2, %lo(D_L01_001DFD68)($2)\n"
    "	sw $3, 0x40($sp)\n"
    "	beqz $2, .L004D119C\n"
    "	sw $4, 0x48($sp)\n"
    "	lui $2, %hi(D_001439F4)\n"
    "	lbu $3, %lo(D_001439F4)($2)\n"
    "	bnez $3, .L004D0F20\n"
    "	addiu $4, $21, 0x5C8\n"
    "	jal fe_func_003AAF00\n"
    "	addiu $5, $0, 0x1\n"
    "	addiu $4, $21, 0x5F8\n"
    "	jal fe_func_003AAF00\n"
    "	daddu $5, $0, $0\n"
    "	b .L004D0F38\n"
    "	lui $5, (0x10000 >> 16)\n"
    ".L004D0F20:\n"
    "	jal fe_func_003AAF00\n"
    "	daddu $5, $0, $0\n"
    "	addiu $4, $21, 0x5F8\n"
    "	jal fe_func_003AAF00\n"
    "	addiu $5, $0, 0x1\n"
    "	lui $5, (0x10000 >> 16)\n"
    ".L004D0F38:\n"
    "	addiu $3, $sp, 0x8\n"
    "	sw $5, 0x20($sp)\n"
    "	addiu $2, $sp, 0x4\n"
    "	sw $3, 0x34($sp)\n"
    "	addiu $4, $sp, 0xC\n"
    "	lw $3, 0x20($sp)\n"
    "	addiu $5, $sp, 0x10\n"
    "	sw $2, 0x2C($sp)\n"
    "	addiu $22, $21, 0x664\n"
    "	addiu $2, $sp, 0x14\n"
    "	ori $3, $3, 0xFCA8\n"
    "	sw $0, 0x1C($sp)\n"
    "	sw $4, 0x3C($sp)\n"
    "	sw $5, 0x40($sp)\n"
    "	sw $2, 0x48($sp)\n"
    "	sw $3, 0x20($sp)\n"
    "	sw $0, 0x74($sp)\n"
    "	nop\n"
    ".L004D0F80:\n"
    "	lui $2, %hi(D_L01_001DFD68)\n"
    "	lw $2, %lo(D_L01_001DFD68)($2)\n"
    "	lw $4, 0x74($sp)\n"
    "	lw $3, 0x0($2)\n"
    "	addu $3, $4, $3\n"
    "	lw $2, 0x0($3)\n"
    "	bnel $2, $0, .L004D0FB4\n"
    "	addiu $5, $0, 0x1\n"
    "	daddu $4, $22, $0\n"
    "	jal fe_func_003AAF00\n"
    "	daddu $5, $0, $0\n"
    "	b .L004D0FE4\n"
    "	lw $3, 0x20($sp)\n"
    ".L004D0FB4:\n"
    "	jal fe_func_003AAF00\n"
    "	daddu $4, $22, $0\n"
    "	lui $3, %hi(D_L01_001DFD68)\n"
    "	lw $3, %lo(D_L01_001DFD68)($3)\n"
    "	daddu $4, $22, $0\n"
    "	lw $5, 0x74($sp)\n"
    "	daddu $6, $0, $0\n"
    "	lw $2, 0x0($3)\n"
    "	addu $2, $5, $2\n"
    "	jal fe_func_003AB988\n"
    "	lw $5, 0x0($2)\n"
    "	lw $3, 0x20($sp)\n"
    ".L004D0FE4:\n"
    "	lui $2, %hi(D_L01_002C5600)\n"
    "	lui $4, %hi(D_L01_001D67C8)\n"
    "	lw $4, %lo(D_L01_001D67C8)($4)\n"
    "	daddu $5, $0, $0\n"
    "	addiu $23, $2, %lo(D_L01_002C5600)\n"
    "	addiu $fp, $0, 0xF0\n"
    "	jal func_L01_004D25D0\n"
    "	addu $4, $4, $3\n"
    "	lw $4, 0x1C($sp)\n"
    "	addiu $16, $0, 0x3C\n"
    "	daddu $5, $0, $0\n"
    "	mult $16, $4, $16\n"
    "	jal fe_func_003AAF00\n"
    "	addu $4, $2, $16\n"
    "	sw $0, 0x0($sp)\n"
    "	daddu $5, $sp, $0\n"
    "	sw $0, 0x4($sp)\n"
    "	sw $0, 0x8($sp)\n"
    "	lui $3, %hi(D_L01_001DFD68)\n"
    "	lw $3, %lo(D_L01_001DFD68)($3)\n"
    "	lw $6, 0x2C($sp)\n"
    "	lw $2, 0x0($3)\n"
    "	lw $3, 0x74($sp)\n"
    "	lw $7, 0x34($sp)\n"
    "	addu $2, $3, $2\n"
    "	jal func_L01_004CD880\n"
    "	lw $4, 0x18($2)\n"
    "	lw $2, 0x20($sp)\n"
    "	daddu $5, $0, $0\n"
    "	lui $4, %hi(D_L01_001D67C8)\n"
    "	lw $4, %lo(D_L01_001D67C8)($4)\n"
    "	jal func_L01_004D25D0\n"
    "	addu $4, $4, $2\n"
    "	addu $19, $2, $16\n"
    "	addiu $5, $0, 0x1\n"
    "	jal fe_func_003AAF00\n"
    "	daddu $4, $19, $0\n"
    "	lw $5, 0x0($sp)\n"
    "	daddu $4, $19, $0\n"
    "	jal fe_func_003AB530\n"
    "	lw $6, 0x4($sp)\n"
    "	daddu $4, $19, $0\n"
    "	jal fe_func_003ABBE0\n"
    "	addiu $5, $0, 0x64\n"
    "	daddu $4, $19, $0\n"
    "	jal fe_func_003ABBE8\n"
    "	addiu $5, $0, 0x64\n"
    "	lui $3, %hi(D_L01_001DFD68)\n"
    "	lw $3, %lo(D_L01_001DFD68)($3)\n"
    "	lui $5, %hi(D_001425C0)\n"
    "	addiu $4, $5, %lo(D_001425C0)\n"
    "	lw $2, 0x0($3)\n"
    "	lw $3, 0x74($sp)\n"
    "	addu $2, $3, $2\n"
    "	lw $18, 0x18($2)\n"
    "	addu $17, $18, $4\n"
    "	lbu $2, 0x0($17)\n"
    "	mult $2, $2, $fp\n"
    "	addu $2, $2, $23\n"
    "	lbu $3, 0x0($2)\n"
    "	beql $3, $0, .L004D117C\n"
    "	lw $2, 0x1C($sp)\n"
    "	lbu $16, 0x1($2)\n"
    "	lw $2, 0x68($2)\n"
    "	bnez $2, .L004D10F4\n"
    "	sltu $3, $0, $16\n"
    "	beqz $3, .L004D117C\n"
    "	lw $2, 0x1C($sp)\n"
    ".L004D10F4:\n"
    "	beqz $16, .L004D1124\n"
    "	daddu $20, $0, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal func_L01_00418DE0\n"
    "	addiu $5, $16, -0x1\n"
    "	lbu $3, 0x0($17)\n"
    "	daddu $5, $16, $0\n"
    "	daddu $4, $18, $0\n"
    "	mult $2, $3, $fp\n"
    "	addu $3, $2, $23\n"
    "	jal func_L01_00418DE0\n"
    "	lw $20, 0x68($3)\n"
    ".L004D1124:\n"
    "	lbu $2, 0x0($17)\n"
    "	daddu $4, $19, $0\n"
    "	mult $3, $2, $fp\n"
    "	addu $2, $3, $23\n"
    "	lw $5, 0x68($2)\n"
    "	jal fe_func_003ABBE0\n"
    "	subu $5, $5, $20\n"
    "	lbu $2, 0x0($17)\n"
    "	mult $3, $2, $fp\n"
    "	addu $2, $3, $23\n"
    "	lw $3, 0x68($2)\n"
    "	blez $3, .L004D1178\n"
    "	sll $2, $18, 2\n"
    "	lui $5, %hi(D_00142DE0)\n"
    "	addiu $5, $5, %lo(D_00142DE0)\n"
    "	daddu $4, $19, $0\n"
    "	addu $2, $2, $5\n"
    "	lw $5, 0x0($2)\n"
    "	sra $5, $5, 5\n"
    "	jal fe_func_003ABBE8\n"
    "	subu $5, $5, $20\n"
    ".L004D1178:\n"
    "	lw $2, 0x1C($sp)\n"
    ".L004D117C:\n"
    "	addiu $22, $22, 0x30\n"
    "	lw $3, 0x74($sp)\n"
    "	addiu $2, $2, 0x1\n"
    "	sw $2, 0x1C($sp)\n"
    "	addiu $3, $3, 0x1C\n"
    "	slti $2, $2, 0x8\n"
    "	bnez $2, .L004D0F80\n"
    "	sw $3, 0x74($sp)\n"
    ".L004D119C:\n"
    "	lbu $2, 0xB40($21)\n"
    "	beqz $2, .L004D11B0\n"
    "	nop\n"
    "	b .L004D11BC\n"
    "	lw $fp, 0xB44($21)\n"
    ".L004D11B0:\n"
    "	jal fe_func_00396690\n"
    "	nop\n"
    "	daddu $fp, $2, $0\n"
    ".L004D11BC:\n"
    "	lui $4, %hi(D_001425C0)\n"
    "	addiu $16, $21, 0x110\n"
    "	addiu $2, $4, %lo(D_001425C0)\n"
    "	addiu $17, $21, 0x7E8\n"
    "	addu $2, $fp, $2\n"
    "	addiu $4, $0, 0xF0\n"
    "	lbu $3, 0x0($2)\n"
    "	lui $5, %hi(D_L01_002C5600)\n"
    "	addiu $8, $5, %lo(D_L01_002C5600)\n"
    "	sw $16, 0x54($sp)\n"
    "	mult $3, $3, $4\n"
    "	sw $17, 0x68($sp)\n"
    "	sw $0, 0xC($sp)\n"
    "	daddu $4, $fp, $0\n"
    "	sw $0, 0x10($sp)\n"
    "	addiu $18, $21, 0x870\n"
    "	sw $0, 0x14($sp)\n"
    "	addiu $19, $21, 0x8F8\n"
    "	addu $3, $3, $8\n"
    "	lw $5, 0x3C($sp)\n"
    "	lbu $3, 0x0($3)\n"
    "	addiu $22, $21, 0x5C8\n"
    "	lw $6, 0x40($sp)\n"
    "	addiu $23, $21, 0x5F8\n"
    "	lw $7, 0x48($sp)\n"
    "	jal func_L01_004CD880\n"
    "	sw $3, 0x24($sp)\n"
    "	sw $18, 0x4C($sp)\n"
    "	jal func_L01_004CC758\n"
    "	daddu $4, $16, $0\n"
    "	addiu $16, $21, 0x980\n"
    "	lw $3, 0x14($sp)\n"
    "	daddu $4, $17, $0\n"
    "	sw $19, 0x64($sp)\n"
    "	addiu $5, $0, 0x1\n"
    "	sw $3, 0x0($2)\n"
    "	addiu $17, $21, 0xA08\n"
    "	jal func_L01_004CF498\n"
    "	sw $16, 0x44($sp)\n"
    "	daddu $4, $18, $0\n"
    "	jal func_L01_004CF498\n"
    "	addiu $5, $0, 0x1\n"
    "	lui $18, (0xFFFFFF >> 16)\n"
    "	sw $17, 0x60($sp)\n"
    "	daddu $4, $19, $0\n"
    "	addiu $5, $0, 0x1\n"
    "	jal func_L01_004CF498\n"
    "	ori $18, $18, (0xFFFFFF & 0xFFFF)\n"
    "	daddu $4, $16, $0\n"
    "	jal func_L01_004CF498\n"
    "	addiu $5, $0, 0x1\n"
    "	addiu $16, $21, 0x694\n"
    "	lw $2, 0x18($sp)\n"
    "	daddu $4, $17, $0\n"
    "	addiu $5, $0, 0x1\n"
    "	addiu $17, $0, 0x6\n"
    "	sll $2, $2, 2\n"
    "	jal func_L01_004CF498\n"
    "	sw $2, 0x58($sp)\n"
    "	jal func_L01_004CC758\n"
    "	addiu $4, $21, 0x664\n"
    "	addiu $3, $21, 0xA90\n"
    "	addiu $4, $21, 0x2BC\n"
    "	sw $3, 0x38($sp)\n"
    "	addiu $5, $21, 0x244\n"
    "	lbu $3, 0x3($2)\n"
    "	sw $4, 0x28($sp)\n"
    "	addiu $2, $21, 0x280\n"
    "	sll $20, $3, 24\n"
    "	addiu $4, $21, 0xD0\n"
    "	addiu $3, $21, 0x628\n"
    "	sw $5, 0x5C($sp)\n"
    "	sw $2, 0x6C($sp)\n"
    "	daddu $19, $20, $0\n"
    "	sw $3, 0x30($sp)\n"
    "	sw $4, 0x50($sp)\n"
    "	nop\n"
    ".L004D12F0:\n"
    "	daddu $4, $16, $0\n"
    "	jal func_L01_004CC758\n"
    "	addiu $17, $17, -0x1\n"
    "	addiu $16, $16, 0x30\n"
    "	lw $3, 0x0($2)\n"
    "	and $3, $3, $18\n"
    "	or $3, $3, $19\n"
    "	bgez $17, .L004D12F0\n"
    "	sw $3, 0x0($2)\n"
    "	daddu $4, $22, $0\n"
    "	jal func_L01_004CC758\n"
    "	lui $16, (0xFFFFFF >> 16)\n"
    "	ori $16, $16, (0xFFFFFF & 0xFFFF)\n"
    "	lw $3, 0x0($2)\n"
    "	daddu $4, $23, $0\n"
    "	lui $22, (0x70202080 >> 16)\n"
    "	lui $19, (0x331465B7 >> 16)\n"
    "	and $3, $3, $16\n"
    "	daddu $17, $0, $0\n"
    "	or $3, $3, $20\n"
    "	addiu $18, $0, 0x3C\n"
    "	sw $3, 0x0($2)\n"
    "	jal func_L01_004CC758\n"
    "	ori $22, $22, (0x70202080 & 0xFFFF)\n"
    "	ori $19, $19, (0x331465B7 & 0xFFFF)\n"
    "	lw $3, 0x0($2)\n"
    "	addiu $5, $0, 0x1\n"
    "	lw $4, 0x38($sp)\n"
    "	and $3, $3, $16\n"
    "	or $3, $3, $20\n"
    "	jal func_L01_004CF498\n"
    "	sw $3, 0x0($2)\n"
    "	jal func_L01_004CC758\n"
    "	lw $4, 0x28($sp)\n"
    "	lbu $3, 0x3($2)\n"
    "	sw $3, 0x70($sp)\n"
    "	sll $23, $3, 24\n"
    "	nop\n"
    ".L004D1388:\n"
    "	lw $5, 0x58($sp)\n"
    "	lui $4, %hi(D_L01_001DFD68)\n"
    "	addiu $4, $4, %lo(D_L01_001DFD68)\n"
    "	addiu $16, $17, -0x1\n"
    "	addiu $2, $0, -0x1\n"
    "	addu $3, $5, $4\n"
    "	slt $2, $2, $16\n"
    "	addiu $5, $0, 0x7\n"
    "	lw $3, 0x0($3)\n"
    "	beqz $3, .L004D1450\n"
    "	movz $16, $5, $2\n"
    "	addiu $2, $0, 0x1C\n"
    "	lw $4, 0x0($3)\n"
    "	mult $2, $17, $2\n"
    "	addu $2, $2, $4\n"
    "	lw $3, 0x0($2)\n"
    "	beqz $3, .L004D1454\n"
    "	mult $4, $16, $18\n"
    "	lw $6, 0x18($2)\n"
    "	addiu $4, $0, 0xF0\n"
    "	lui $2, %hi(D_001425C0)\n"
    "	addiu $3, $2, %lo(D_001425C0)\n"
    "	lui $2, %hi(D_L01_002C5600)\n"
    "	addu $3, $6, $3\n"
    "	addiu $5, $2, %lo(D_L01_002C5600)\n"
    "	lbu $2, 0x0($3)\n"
    "	mult $2, $2, $4\n"
    "	addu $4, $2, $5\n"
    "	lbu $3, 0x0($4)\n"
    "	beqz $3, .L004D143C\n"
    "	lui $3, %hi(D_001427F0)\n"
    "	sll $2, $6, 2\n"
    "	addiu $3, $3, %lo(D_001427F0)\n"
    "	addu $2, $2, $3\n"
    "	lw $3, 0x0($2)\n"
    "	bnel $3, $0, .L004D1440\n"
    "	mult $4, $16, $18\n"
    "	lhu $2, 0x84($4)\n"
    "	beqz $2, .L004D1440\n"
    "	mult $4, $16, $18\n"
    "	addiu $4, $4, 0x2BC\n"
    "	jal func_L01_004CC758\n"
    "	addu $4, $21, $4\n"
    "	b .L004D1450\n"
    "	sw $22, 0x0($2)\n"
    ".L004D143C:\n"
    "	mult $4, $16, $18\n"
    ".L004D1440:\n"
    "	addiu $4, $4, 0x2BC\n"
    "	jal func_L01_004CC758\n"
    "	addu $4, $21, $4\n"
    "	sw $19, 0x0($2)\n"
    ".L004D1450:\n"
    "	mult $4, $16, $18\n"
    ".L004D1454:\n"
    "	lui $20, (0xFFFFFF >> 16)\n"
    "	ori $20, $20, (0xFFFFFF & 0xFFFF)\n"
    "	addiu $17, $17, 0x1\n"
    "	addiu $4, $4, 0x2BC\n"
    "	jal func_L01_004CC758\n"
    "	addu $4, $21, $4\n"
    "	lw $3, 0x0($2)\n"
    "	slti $4, $17, 0x8\n"
    "	and $3, $3, $20\n"
    "	or $3, $3, $23\n"
    "	bnez $4, .L004D1388\n"
    "	sw $3, 0x0($2)\n"
    "	lui $19, (0xFF000000 >> 16)\n"
    "	jal func_L01_004CC758\n"
    "	lw $4, 0x5C($sp)\n"
    "	lw $4, 0x70($sp)\n"
    "	lw $3, 0x0($2)\n"
    "	sll $5, $4, 24\n"
    "	and $3, $3, $20\n"
    "	lw $4, 0x6C($sp)\n"
    "	or $3, $3, $5\n"
    "	jal func_L01_004CC758\n"
    "	sw $3, 0x0($2)\n"
    "	lw $16, 0x0($2)\n"
    "	lw $4, 0x30($sp)\n"
    "	jal func_L01_004CC758\n"
    "	and $16, $16, $19\n"
    "	lw $3, 0x0($2)\n"
    "	lw $4, 0x50($sp)\n"
    "	and $3, $3, $20\n"
    "	or $3, $3, $16\n"
    "	jal func_L01_004CC758\n"
    "	sw $3, 0x0($2)\n"
    "	lw $17, 0x0($2)\n"
    "	lw $4, 0x54($sp)\n"
    "	jal func_L01_004CC758\n"
    "	and $17, $17, $19\n"
    "	lw $18, 0x0($2)\n"
    "	daddu $4, $21, $0\n"
    "	jal func_L01_004CC758\n"
    "	and $18, $18, $19\n"
    "	lw $16, 0x0($2)\n"
    "	lw $4, 0x50($sp)\n"
    "	and $16, $16, $19\n"
    "	sltu $2, $16, $17\n"
    "	jal func_L01_004CC758\n"
    "	movn $17, $16, $2\n"
    "	lw $3, 0x0($2)\n"
    "	sltu $4, $16, $18\n"
    "	movn $18, $16, $4\n"
    "	and $3, $3, $20\n"
    "	lw $4, 0x54($sp)\n"
    "	or $3, $3, $17\n"
    "	jal func_L01_004CC758\n"
    "	sw $3, 0x0($2)\n"
    "	lw $3, 0x0($2)\n"
    "	and $3, $3, $20\n"
    "	or $3, $3, $18\n"
    "	sw $3, 0x0($2)\n"
    "	lw $2, 0xB38($21)\n"
    "	beqz $2, .L004D15E8\n"
    "	addiu $2, $2, -0x1\n"
    "	bnez $2, .L004D15E8\n"
    "	sw $2, 0xB38($21)\n"
    "	lw $2, 0xB3C($21)\n"
    "	addiu $3, $0, 0x1\n"
    "	beq $2, $3, .L004D15E8\n"
    "	daddu $5, $0, $0\n"
    "	lw $4, 0x30($sp)\n"
    "	jal fe_func_003AAF00\n"
    "	sw $3, 0xB3C($21)\n"
    "	lw $4, 0x68($sp)\n"
    "	jal fe_func_003AD590\n"
    "	addiu $5, $0, -0x1\n"
    "	lw $4, 0x4C($sp)\n"
    "	jal fe_func_003AD590\n"
    "	addiu $5, $0, -0x1\n"
    "	lw $4, 0x64($sp)\n"
    "	jal fe_func_003AD590\n"
    "	addiu $5, $0, -0x1\n"
    "	lw $4, 0x44($sp)\n"
    "	jal fe_func_003AD590\n"
    "	addiu $5, $0, -0x1\n"
    "	lw $4, 0x60($sp)\n"
    "	jal fe_func_003AD590\n"
    "	addiu $5, $0, -0x1\n"
    "	lw $4, 0x38($sp)\n"
    "	jal fe_func_003AD590\n"
    "	addiu $5, $0, -0x1\n"
    "	jal func_L01_004CF3A0\n"
    "	lw $4, 0x68($sp)\n"
    "	jal func_L01_004CF3A0\n"
    "	lw $4, 0x4C($sp)\n"
    "	jal func_L01_004CF3A0\n"
    "	lw $4, 0x64($sp)\n"
    "	jal func_L01_004CF3A0\n"
    "	lw $4, 0x44($sp)\n"
    "	jal func_L01_004CF3A0\n"
    "	lw $4, 0x60($sp)\n"
    "	jal func_L01_004CF3A0\n"
    "	lw $4, 0x38($sp)\n"
    ".L004D15E8:\n"
    "	beqz $fp, .L004D16CC\n"
    "	lw $5, 0x24($sp)\n"
    "	beqz $5, .L004D16CC\n"
    "	lui $2, %hi(D_001425C0)\n"
    "	addiu $5, $0, 0xF0\n"
    "	addiu $3, $2, %lo(D_001425C0)\n"
    "	lui $2, %hi(D_L01_002C5600)\n"
    "	addu $3, $fp, $3\n"
    "	addiu $4, $2, %lo(D_L01_002C5600)\n"
    "	lbu $2, 0x0($3)\n"
    "	mult $2, $2, $5\n"
    "	addu $2, $2, $4\n"
    "	lw $4, 0x68($2)\n"
    "	blez $4, .L004D16B8\n"
    "	lui $2, %hi(D_00142DE0)\n"
    "	sll $3, $fp, 2\n"
    "	addiu $2, $2, %lo(D_00142DE0)\n"
    "	mtc1 $4, $f4\n"
    "	nop\n"
    "	cvt.s.w $f4, $f4\n"
    "	addu $3, $3, $2\n"
    "	lui $at, (0x3F000000 >> 16)\n"
    "	mtc1 $at, $f2\n"
    "	lw $2, 0x0($3)\n"
    "	lwc1 $f3, D_L01_001DB718\n"
    "	sra $2, $2, 5\n"
    "	lui $at, (0x3F800000 >> 16)\n"
    "	mtc1 $at, $f6\n"
    "	mtc1 $2, $f0\n"
    "	nop\n"
    "	cvt.s.w $f0, $f0\n"
    "	lui $at, (0x41F00000 >> 16)\n"
    "	mtc1 $at, $f5\n"
    /* the two nops retail has before div.s come from the divs_nops row */
    "	div.s $f20, $f0, $f4\n"
    "	mul.s $f1, $f20, $f2\n"
    "	sub.s $f2, $f2, $f1\n"
    "	mul.s $f3, $f3, $f2\n"
    "	c.lt.s $f3, $f6\n"
    "	nop\n"
    "	bc1f .L004D1698\n"
    "	mul.s $f20, $f20, $f5\n"
    "	mov.s $f3, $f6\n"
    ".L004D1698:\n"
    "	mul.s $f20, $f20, $f3\n"
    "	c.lt.s $f5, $f20\n"
    "	nop\n"
    "	bc1f .L004D16B0\n"
    "	mov.s $f0, $f20\n"
    "	mov.s $f0, $f5\n"
    ".L004D16B0:\n"
    "	b .L004D16C0\n"
    "	mov.s $f20, $f0\n"
    ".L004D16B8:\n"
    "	lui $at, (0x41F00000 >> 16)\n"
    "	mtc1 $at, $f20\n"
    ".L004D16C0:\n"
    "	jal fe_func_003AB390\n"
    "	addiu $4, $21, 0x78\n"
    "	swc1 $f20, 0x0($2)\n"
    ".L004D16CC:\n"
    "	ld $16, 0x80($sp)\n"
    "	ld $17, 0x88($sp)\n"
    "	ld $18, 0x90($sp)\n"
    "	ld $19, 0x98($sp)\n"
    "	ld $20, 0xA0($sp)\n"
    "	ld $21, 0xA8($sp)\n"
    "	ld $22, 0xB0($sp)\n"
    "	ld $23, 0xB8($sp)\n"
    "	ld $fp, 0xC0($sp)\n"
    "	ld $31, 0xC8($sp)\n"
    "	lwc1 $f20, 0xD0($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0xE0\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_L01_004D0E90\n"
);
/* localdecomp:end func_L01_004D0E90 */

/* localdecomp:start func_L01_004D1700 */
extern s32 D_L01_002D15F0[];
typedef struct { u8 pad[0xB0]; f32 fB0; } S_004D1700;
typedef struct I_004D1700 { u8 pad0[0x24]; void (**vptr)(struct I_004D1700 *); u8 pad28[8]; } I_004D1700;
extern S_004D1700 D_L01_001E7580;
typedef struct { s32 x0; u8 pad4[0x56]; u8 x5A; } S_142660_004D1700;
typedef struct { u8 pad0[0xB7]; u8 xB7; } S_143950_004D1700;
extern S_142660_004D1700 D_00142660;
extern S_143950_004D1700 D_00143950;
extern char D_L01_001DB738[];
extern char D_L01_001DB740[];
extern char D_L01_001DB748[];
__asm__(".extern D_L01_001DB71C, 4");
__asm__(".extern D_L01_001DB720, 4");
__asm__(".extern D_L01_001DB724, 4");
__asm__(".extern D_L01_001DB728, 4");
__asm__(".extern D_L01_001DB72C, 4");
__asm__(".extern D_L01_001DB730, 4");
__asm__(".extern D_L01_001DB348, 4");
__asm__(".extern D_L01_001DB34C, 4");
__asm__(".extern D_L01_001DB350, 4");
extern u32 D_L01_001DB71C;
extern u32 D_L01_001DB720;
extern u32 D_L01_001DB724;
extern u32 D_L01_001DB728;
extern u32 D_L01_001DB72C;
extern u32 D_L01_001DB730;
extern s32 D_L01_001DB348;
extern s32 D_L01_001DB34C;
extern u32 D_L01_001DB350;
extern u32 *func_L01_004CC758(u8 *);
extern f32 *func_L01_004CC750(u8 *);
extern f32 *func_L01_004CC748(u8 *);
extern void func_003AB398(u8 *);
extern void func_L01_004CB540_004D1700(s32);
extern void func_003A9440(s32, unsigned long);
extern void func_003AB890(u8 *);
extern void func_003AAF00(u8 *, s32);
extern void func_003ABAC8(u8 *);
extern long func_00389598(s32);
extern void func_003873C0(void);
extern s32 func_0011B2E8(char *, char *, ...);
extern void func_L01_00412BC0(unsigned long, char *, s32, f32, f32, f32, long, s32);
extern s32 func_L01_004129E0(s32, s32, s32, char *, s32);

/* Draws a player's HUD panel: the quick select ring unless D_L01_002D15F0 is set, then the bolt
   counter with its thousands separators and the bolt multiplier ("xN") when above 1. */
void func_L01_004D1700(u8 *panel) {
    char buf[32];
    char buf2[16];
    f32 scale;
    u8 *p;
    u8 *q;
    f32 *s;
    s32 n;
    s16 bolt_multiplier;
    s32 digit_count;
    s32 alt;
    u32 color;
    u32 multiplier_color;
    u32 sh = 0;
    s16 j;
    s32 k;
    f32 x, y, f, fx, fy;
    s32 dx, dy;
    char *fmt;
    long tex;

    if (D_L01_002D15F0[0] == 0) {
        scale = D_L01_001E7580.fB0;
        if (scale != 0.62f) {
            D_L01_001E7580.fB0 = 0.62f;
            func_003873C0();
        }
        *func_L01_004CC758(panel + 0x244) = D_L01_001DB71C;
        *func_L01_004CC758(panel + 0x4D8) = D_L01_001DB720;
        *func_L01_004CC758(panel + 0x280) = D_L01_001DB724;
        *func_L01_004CC758(panel + 0x514) = D_L01_001DB728;
        *func_L01_004CC758(panel + 0x49C) = D_L01_001DB72C;
        *func_L01_004CC758(panel + 0x550) = D_L01_001DB71C;
        *func_L01_004CC758(panel + 0x58C) = D_L01_001DB728;
        func_L01_004CB540_004D1700(1);
        func_003A9440(0x47, 0x513F1);
        func_003AB398(panel + 0x244);
        func_003AB398(panel + 0x4D8);
        func_003AB398(panel + 0x280);
        func_003AB398(panel + 0x514);
        func_003AB398(panel + 0x49C);
        func_003AB398(panel + 0x550);
        func_003AB398(panel + 0x58C);
        { f32 *t = func_L01_004CC750(panel + 0x244); *t = -*t; }
        { f32 *t = func_L01_004CC750(panel + 0x4D8); *t = -*t; }
        { f32 *t = func_L01_004CC750(panel + 0x280); *t = -*t; }
        { f32 *t = func_L01_004CC750(panel + 0x514); *t = -*t; }
        { f32 *t = func_L01_004CC750(panel + 0x49C); *t = -*t; }
        func_003AB398(panel + 0x244);
        func_003AB398(panel + 0x4D8);
        func_003AB398(panel + 0x280);
        func_003AB398(panel + 0x514);
        func_003AB398(panel + 0x49C);
        { f32 *t = func_L01_004CC750(panel + 0x244); *t = -*t; }
        { f32 *t = func_L01_004CC750(panel + 0x4D8); *t = -*t; }
        { f32 *t = func_L01_004CC750(panel + 0x280); *t = -*t; }
        { f32 *t = func_L01_004CC750(panel + 0x514); *t = -*t; }
        { f32 *t = func_L01_004CC750(panel + 0x49C); *t = -*t; }
        func_003AB398(panel + 0x628);
        {
            s32 i;
            for (i = 0; i < 8; i++) {
                u32 *c = func_L01_004CC758((u8 *)&((I_004D1700 *)(panel + 0x664))[i]);
                *c = (*c & 0xFF000000) | (D_L01_001DB730 & 0xFFFFFF);
            }
        }
        for (j = 0; j < 8; j++) {
        }
        {
            u32 *c = func_L01_004CC758(panel + 0x5C8);
            *c = (*c & 0xFF000000) | 0x6EC8FF;
        }
        {
            u32 *c = func_L01_004CC758(panel + 0x5F8);
            *c = (*c & 0xFF000000) | 0x6EC8FF;
        }
        for (k = 0; k < 8; k++) {
            ((I_004D1700 *)(panel + 0x664))[k].vptr[2](&((I_004D1700 *)(panel + 0x664))[k]);
        }
        func_003AB890(panel + 0x5C8);
        func_003AB890(panel + 0x5F8);
        *func_L01_004CC758(panel + 0x628) = 0x706EC8FF;
        q = panel + 0xA90;
        if (q[0x28] == 0) {
            func_003AAF00(panel + 0x628, 0);
        }
        if (scale != 0.62f) {
            D_L01_001E7580.fB0 = scale;
            func_003873C0();
        }
    }
    func_L01_004CB540_004D1700(0);
    func_003AB398(panel + 0x140);
    func_003AB398(panel + 0x17C);
    func_003ABAC8(panel + 0x1D0);
    func_003AB890(panel + 0x210);
    x = func_L01_004CC748(panel + 0x1D0)[0];
    y = func_L01_004CC748(panel + 0x1D0)[1];
    x += 32.0f;
    y += -10.0f;
    color = *func_L01_004CC758(panel + 0x1D0);
    digit_count = 1;
    for (n = D_00142660.x0; n >= 10; n /= 10) {
        digit_count++;
    }
    alt = D_00143950.xB7 != 3 && D_00143950.xB7 != 5;
    if (alt) {
        fmt = D_L01_001DB738;
    } else {
        fmt = D_L01_001DB740;
    }
    func_0011B2E8(buf, fmt);
    dy = alt ? 0x15 : 0xA;
    dx = alt ? -0x22 : -0x1D;
    for (f = 3.0f; f < digit_count; f += 3.0f) {
        fx = x + dx - (s32)(f * 11.6f);
        fy = y + dy;
        p = panel + 0x1D0;
        s = func_L01_004CC750(p);
        tex = *(long *)(p + 0x30);
        func_L01_00412BC0(color, buf, -1, fx, fy, *s, func_00389598(tex), *(s32 *)(p + 0x28));
    }
    bolt_multiplier = D_00142660.x5A + 1;
    if (bolt_multiplier >= 2) {
        func_0011B2E8(buf2, D_L01_001DB748, bolt_multiplier);
        multiplier_color = (D_L01_001DB350 & 0xFFFFFF) | (color & 0xFF000000);
        sh |= color & 0xFF000000;
        func_L01_004129E0(D_L01_001DB348, D_L01_001DB34C + 2, sh, buf2, -1);
        func_L01_004129E0(D_L01_001DB348 + 2, D_L01_001DB34C, sh, buf2, -1);
        func_L01_004129E0(D_L01_001DB348 + 2, D_L01_001DB34C + 2, sh, buf2, -1);
        func_L01_004129E0(D_L01_001DB348, D_L01_001DB34C, multiplier_color, buf2, -1);
    }
}
/* localdecomp:end func_L01_004D1700 */

LINKER_REMNANT("asm/levels", func_L01_004D1DC0);
