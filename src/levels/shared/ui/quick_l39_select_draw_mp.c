#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00605EF8 */
typedef struct { s32 w0; u8 pad4[0x14]; s32 id; } QuickSelectSlotMp;
typedef struct { u8 key; } ScrambledValueKeyMp;
typedef struct { u8 pad[0x478]; s32 w478; u8 pad47C[0x1A41 - 0x47C]; ScrambledValueKeyMp h1A41; u8 pad1A42[0x10]; ScrambledValueKeyMp h1A52[0x10]; ScrambledValueKeyMp h1A62[0x10]; u8 pad1A72[0x2544 - 0x1A72]; s32 idx; } QuickSelectHeroMp;
/* `mp_weapon_table`'s 0x80-byte record: the f32 at 0x34 is the siblings' (Ent_00522328, Tab_0051F740,
 * Ent_0051E370), so the record is 4-aligned; expr.c then keeps the h1E offset in the load
 * (`lh 0x1e(reg)` as retail) instead of folding it into the table address (-0x3752). */
typedef struct { u8 pad0[8]; u8 b8; u8 pad9[0x15]; s16 h1E; u8 pad20[1]; s8 b21; u8 pad22[0x34 - 0x22]; f32 f34; u8 pad38[0x80 - 0x38]; } MpWeaponTableEntry;
typedef union { u8 b[8]; u32 w[2]; u16 h[4]; } ScrambleBufferMp;
typedef struct { u8 d[0x30]; } SpriteWidgetBlockMp;
typedef struct { u8 d[0x3C]; } Widget3dBlockMp;
typedef struct { u8 d[0x88]; } TweenBlockMp;
typedef struct {
    u8 limit[0xD0];
    u8 ammoIcon[0x40];
    u8 selectedIcon[0x134];
    u8 background[0x3C];
    u8 alphaSource[0x3C];
    Widget3dBlockMp slotColors[8];
    u8 pad49C[0x5C8 - 0x49C];
    SpriteWidgetBlockMp w5C8;
    SpriteWidgetBlockMp w5F8;
    u8 prompt[0x3C];
    SpriteWidgetBlockMp slots[8];
    u8 pad7E4[4];
    TweenBlockMp hide[6];
    u8 padB18[0xB38 - 0xB18];
    s32 hideTimer;
    s32 hidden;
    u8 selectionMode;
    u8 padB41[3];
    s32 selected;
} QuickSelectPanelMp;
extern MpWeaponTableEntry mp_weapon_table[];
typedef struct { u8 pad[0xA4]; u8 bA4[4]; } MpPlayerFlagBytes;
extern MpPlayerFlagBytes mp_player_settings;
extern u8 hero_weapon_kills_decode_table[];
extern u8 hero_weapon_bits_decode_table[];
extern u8 *mp_hud_gui;
__asm__(".extern D_L39_00242A50, 16");
extern s32 *widget_get_color_mp(void *);
extern void item_entry_colors_mp(s32, s32, u32 *, u32 *, u32 *);
extern s32 hero_weapon_upgraded_mp(QuickSelectHeroMp *, s32);
extern void widget_set_visible(void *, s32);
extern void sprite_widget_set_sprite(void *, s32, s32);
extern void widget_set_color_pair(void *, s32, s32);
extern void bar_widget_set_max(void *, s32);
extern void front_bar_widget_set_value(void *, s32);
extern void hud_anim_rewind(void *);
extern void tween_play(void *, s32);
extern void hud_anim_update(void *, s32);
extern u8 *quick_select_player_block(u8 *, s32);

/* FAKEMATCH: asm body: whole function (coordinator-approved last resort, as `quick_select_update`). The C version
 * under #if 0 is at 18 diffs: the colour constant's hoisted lw/ori/sw before the w5F8 call (retail schedules
 * it before the jal, with the sw in the delay slot) and the reload registers of hi = slotWord >> 24 and the
 * 0x1C stride ($v1/$a1 in retail, $a1/$a2 in ours) could not be reached from C. Body = retail instructions
 * with symbol names; the four short-loop branches stay raw .words so ee-as can't pad them. */
#if 0 /* C version (18 diffs) */
extern QuickSelectHeroMp *hero_local_get(s32);
extern QuickSelectSlotMp **mp_quick_select_slot_pages[] __attribute__((section(".sdata")));
/* Unscrambles the 16-bit value stored at e: the byte there selects, together with the address,
   eight bytes of the table `hero_weapon_kills_decode_table`, which are mixed with the address. Returns 0 when the
   byte is 0. */
static __inline__ s16 DecB_00605EF8(ScrambledValueKeyMp *e) {
    ScrambleBufferMp buf;
    u8 *key_ptr = &e->key;
    u32 a;
    u32 b;
    s32 key;
    s32 row;
    s32 column;
    s32 i;
    u8 *out;

    if (*key_ptr == 0) {
        return 0;
    }
    key = *key_ptr;
    row = ((u32)key_ptr - key) & 7;
    column = key + 1;
    out = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 j = column + ((row + i) & 7) * 129;
        *out++ = hero_weapon_kills_decode_table[j];
    }
    a = buf.w[0] ^ (u32)key_ptr;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Same as DecB_00605EF8 with the second table, `hero_weapon_bits_decode_table`, whose rows are 209 bytes long.
   Returns 0 when the key byte at e is 0. */
static __inline__ s16 Dec2_00605EF8(ScrambledValueKeyMp *e) {
    ScrambleBufferMp buf;
    u8 *key_ptr = &e->key;
    u32 a;
    u32 b;
    s32 key;
    s32 row;
    s32 column;
    s32 i;
    u8 *out;

    if (*key_ptr == 0) {
        return 0;
    }
    key = *key_ptr;
    row = ((u32)key_ptr - key) & 7;
    column = key + 1;
    out = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 j = ((row + i) & 7) * 209 + column;
        *out++ = hero_weapon_bits_decode_table[j];
    }
    a = buf.w[0] ^ (u32)key_ptr;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Same as Dec2_00605EF8, with the loop setup written in assembly. Returns the unscrambled 16-bit
   value, or 0 when the key byte at e is 0. */
/* Dec2_00605EF8 with its loop setup in an asm body (FAKEMATCH), used for the h1A41 decode only. */
static __inline__ s16 Dec3_00605EF8(ScrambledValueKeyMp *e) {
    ScrambleBufferMp buf;
    u8 *key_ptr = &e->key;
    u32 a;
    u32 b;

    if (*key_ptr == 0) {
        return 0;
    }
    {
        register u8 *d __asm__("$5") = buf.b;
        register s32 n __asm__("$2") = *key_ptr;
        register s32 i __asm__("$6");
        register s32 c __asm__("$9");
        register s32 m __asm__("$10");
        register s32 k __asm__("$7");
        /* FAKEMATCH: asm body: retail's setup order for the second decode (move $a2,$0; li $t1,209;
         * addiu $t2; subu; andi) cannot be scheduled from C; the outputs are pinned to retail's registers
         * and the loop below stays C. */
        __asm__ volatile("move %0,$0\n\tli %1,209\n\taddiu %2,%4,1\n\tsubu %4,%5,%4\n\tandi %3,%4,7"
                         : "=r"(i), "=r"(c), "=r"(m), "=r"(k), "+r"(n) : "r"(key_ptr));
        do {
            s32 j = ((k + i) & 7) * c + m;
            *d++ = hero_weapon_bits_decode_table[j];
            i += 3;
        } while (i < 24);
    }
    a = buf.w[0] ^ (u32)key_ptr;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Per-frame update of one player's quick select menu: shows the eight slots with their item
   sprites and bars, colors each slot and the highlighted item, matches the text and icon
   transparency to the menu's, and hides the menu parts when the hide timer runs out. */
void quick_select_panel_update_mp(QuickSelectPanelMp *self, s32 player) {
    QuickSelectHeroMp *p;
    s32 i;
    s32 prev_slot;
    u32 c0, c1, c2;
    u32 w;
    u32 limit;
    u32 slot_alpha;
    s32 selected_item;
    MpWeaponTableEntry *e;
    Widget3dBlockMp *widget;

    p = hero_local_get(player);
    if (mp_quick_select_slot_pages[player] != 0 && p != 0) {
        if (mp_player_settings.bA4[p->idx] == 0) {
            widget_set_visible(&self->w5C8, 1);
            widget_set_visible(&self->w5F8, 0);
        } else {
            widget_set_visible(&self->w5C8, 0);
            widget_set_visible(&self->w5F8, 1);
        }
        for (i = 0; i < 8; i++) {
            if ((*mp_quick_select_slot_pages[player])[i].w0 == 0) {
                widget_set_visible(&self->slots[i], 0);
            } else {
                widget_set_visible(&self->slots[i], 1);
                sprite_widget_set_sprite(&self->slots[i], (*mp_quick_select_slot_pages[player])[i].w0, 0);
            }
            widget_set_visible((Widget3dBlockMp *)quick_select_player_block(mp_hud_gui + 0x1FCA8, player) + i, 0);
            if ((*mp_quick_select_slot_pages[player])[i].id > 0) {
                u32 x = 0, y = 0, color = 0;
                item_entry_colors_mp(player, (*mp_quick_select_slot_pages[player])[i].id, &x, &y, &color);
                {
                    s32 *c = widget_get_color_mp(&self->slots[i]);
                    *c = (*c & 0xFF000000) | (color & 0xFFFFFF);
                }
                widget = (Widget3dBlockMp *)quick_select_player_block(mp_hud_gui + 0x1FCA8, player) + i;
                widget_set_visible(widget, 1);
                widget_set_color_pair(widget, x, y);
                bar_widget_set_max(widget, 100);
                front_bar_widget_set_value(widget, 100);
                /* FAKEMATCH: statement-expression pin of the table address to $a0, so local-alloc keeps
                 * the lui in $a2 and the addiu in $a0 as retail. */
                if (({ register MpWeaponTableEntry *t __asm__("$4") = mp_weapon_table; t; })[(*mp_quick_select_slot_pages[player])[i].id].b8 != 0) {
                    s16 v;
                    bar_widget_set_max(widget, 5);
                    v = DecB_00605EF8(&p->h1A62[(*mp_quick_select_slot_pages[player])[i].id]);
                    if (v >= 4) {
                        v = 3;
                    }
                    front_bar_widget_set_value(widget, v);
                }
            }
        }
    }
    selected_item = p->w478;
    /* FAKEMATCH: asm barrier adds two refs to pl, so global allocates pl before loop 2's pd and k's
     * neighbours: pl gets $s7 and pd $fp, as retail. */
    __asm__("" : "+r"(player));
    if (hero_weapon_upgraded_mp(p, selected_item) != 0) {
        e = &mp_weapon_table[mp_weapon_table[selected_item].b21];
    } else {
        e = &mp_weapon_table[selected_item];
    }
    if (e->h1E == 0) {
        selected_item = 0;
    }
    if (self->selectionMode != 0) {
        selected_item = self->selected;
    }
    c0 = 0;
    c1 = 0;
    c2 = 0;
    item_entry_colors_mp(player, selected_item, &c0, &c1, &c2);
    *widget_get_color_mp(self->selectedIcon) = c2;
    hud_anim_update(&self->hide[0], 1);
    hud_anim_update(&self->hide[1], 1);
    hud_anim_update(&self->hide[2], 1);
    hud_anim_update(&self->hide[3], 1);
    hud_anim_update(&self->hide[4], 1);
    w = *widget_get_color_mp(&self->slots[0]);
    slot_alpha = (w >> 24) << 24;
    {
    s32 j;
    /* FAKEMATCH: block-scoped pin, the colour loop reads a copy of slot_alpha in $s4 (retail `move $s4, $s3`). */
    register u32 la __asm__("$20") = slot_alpha;
    for (j = 1; j < 8; j++) {
        {
            s32 *c = widget_get_color_mp(&self->slots[j]);
            *c = (*c & 0xFFFFFF) | la;
        }
    }
    }
    {
    /* FAKEMATCH: 62 unused locals take 62 pseudo numbers before slotWord; gcse hashes a REG by its number,
     * so (slotWord >> 24) moves to a later PRE bucket and its spill slot becomes the last one (0x74) as retail. */
    s32 dz0;
    s32 dz1;
    s32 dz2;
    s32 dz3;
    s32 dz4;
    s32 dz5;
    s32 dz6;
    s32 dz7;
    s32 dz8;
    s32 dz9;
    s32 dz10;
    s32 dz11;
    s32 dz12;
    s32 dz13;
    s32 dz14;
    s32 dz15;
    s32 dz16;
    s32 dz17;
    s32 dz18;
    s32 dz19;
    s32 dz20;
    s32 dz21;
    s32 dz22;
    s32 dz23;
    s32 dz24;
    s32 dz25;
    s32 dz26;
    s32 dz27;
    s32 dz28;
    s32 dz29;
    s32 dz30;
    s32 dz31;
    s32 dz32;
    s32 dz33;
    s32 dz34;
    s32 dz35;
    s32 dz36;
    s32 dz37;
    s32 dz38;
    s32 dz39;
    s32 dz40;
    s32 dz41;
    s32 dz42;
    s32 dz43;
    s32 dz44;
    s32 dz45;
    s32 dz46;
    s32 dz47;
    s32 dz48;
    s32 dz49;
    s32 dz50;
    s32 dz51;
    s32 dz52;
    s32 dz53;
    s32 dz54;
    s32 dz55;
    s32 dz56;
    s32 dz57;
    s32 dz58;
    s32 dz59;
    s32 dz60;
    s32 dz61;
    u32 slotWord;
    u32 col;

    /* FAKEMATCH: asm barrier adds refs to slot_alpha, so global allocates it before k: slot_alpha gets $s3,
     * k and the 0x5C8 pointer $s6, as retail. */
    __asm__("" : "+r"(slot_alpha));
    {
        s32 *c = widget_get_color_mp(&self->w5C8);
        *c = (*c & 0xFFFFFF) | slot_alpha;
    }
    {
        SpriteWidgetBlockMp *a = &self->w5F8;
        s32 *c;
        /* FAKEMATCH: asm barrier on the w5F8 argument; sched1 then orders the 0x5C8 store and the
         * pd address as retail. */
        __asm__("" : "+r"(a));
        c = widget_get_color_mp(a);
        *c = (*c & 0xFFFFFF) | slot_alpha;
    }
    hud_anim_update(&self->hide[5], 1);
    slotWord = *widget_get_color_mp(&self->slotColors[0]) & 0xFF000000;
    {
    s32 k;
    QuickSelectSlotMp ***pd = &mp_quick_select_slot_pages[player];
    QuickSelectSlotMp **t;
    for (k = 0; k < 8; k++) {
        {
            /* FAKEMATCH: asm body: retail code for prev = (k - 1 < 0) ? 7 : k - 1 (slt with -1 in $v0, 7 in $v1, movz)
             * and the *pd load; C gives other regs and order. */
            __asm__ volatile("addiu %0,%2,-1\n\tli $2,-1\n\tli $3,7\n\tslt $2,$2,%0\n\tmovz %0,$3,$2\n\tlw %1,0(%3)"
                             : "=&r"(prev_slot), "=&r"(t) : "r"(k), "r"(pd) : "$2", "$3", "memory");
            /* FAKEMATCH: ref boost on pl and prev, so global alloc gives pl $s7, pd $fp, prev $s1, pp $s2 as retail. */
            __asm__("" : "+r"(player), "+r"(prev_slot));
        }
        if (t != 0 && (*t)[k].w0 != 0) {
            QuickSelectHeroMp *pp;
            s32 id;
            s32 f;
            pp = hero_local_get(player);
            f = 0;
            id = (**pd)[k].id;
            /* re-reads the slot id at each use instead of the local id, as retail does (permuter, 116 -> 112) */
            /* FAKEMATCH: matching-operand tie builds `mp_weapon_table` in $a2 (retail `lui $a2; addiu $a2`). */
            if (id > 0 && ({ register MpWeaponTableEntry *v __asm__("$6"); __asm__("" : "=r"(v) : "0"(mp_weapon_table)); v; })[(**pd)[k].id].b8 != 0) {
                f = 1;
            }
            if (f) {
                if (Dec2_00605EF8(&pp->h1A52[(**pd)[k].id]) == 0 && mp_weapon_table[(**pd)[k].id].h1E != 0) {
                    *widget_get_color_mp(&self->slotColors[prev_slot]) = 0x70202080;
                } else {
                    *widget_get_color_mp(&self->slotColors[prev_slot]) = 0x331465B7;
                }
                Dec3_00605EF8(&pp->h1A41);
            } else {
                *widget_get_color_mp(&self->slotColors[prev_slot]) = 0x331465B7;
            }
        }
        {
            s32 *c = widget_get_color_mp(&self->slotColors[prev_slot]);
            *c = (*c & 0xFFFFFF) | ((slotWord >> 24) << 24);
        }
    }
    }
    {
        s32 *c = widget_get_color_mp(self->background);
        *c = (*c & 0xFFFFFF) | ((slotWord >> 24) << 24);
    }
    {
        u32 prompt_alpha = *widget_get_color_mp(self->alphaSource) & 0xFF000000;
        {
            s32 *c = widget_get_color_mp(self->prompt);
            *c = (*c & 0xFFFFFF) | prompt_alpha;
        }
    }
    {
        u32 alpha, alpha2;
        alpha = *widget_get_color_mp(self->ammoIcon) & 0xFF000000;
        alpha2 = *widget_get_color_mp(self->selectedIcon) & 0xFF000000;
        limit = *widget_get_color_mp(self) & 0xFF000000;
        if (limit < alpha) {
            alpha = limit;
        }
        {
            s32 *c = widget_get_color_mp(self->ammoIcon);
            if (limit < alpha2) {
                alpha2 = limit;
            }
            *c = (*c & 0xFFFFFF) | alpha;
        }
        {
            s32 *c = widget_get_color_mp(self->selectedIcon);
            *c = (*c & 0xFFFFFF) | alpha2;
        }
    }
    if (self->hideTimer != 0 && --self->hideTimer == 0 && self->hidden != 1) {
        self->hidden = 1;
        widget_set_visible(self->prompt, 0);
        tween_play(&self->hide[0], -1);
        tween_play(&self->hide[1], -1);
        tween_play(&self->hide[2], -1);
        tween_play(&self->hide[3], -1);
        tween_play(&self->hide[4], -1);
        tween_play(&self->hide[5], -1);
        hud_anim_rewind(&self->hide[0]);
        hud_anim_rewind(&self->hide[1]);
        hud_anim_rewind(&self->hide[2]);
        hud_anim_rewind(&self->hide[3]);
        hud_anim_rewind(&self->hide[4]);
        hud_anim_rewind(&self->hide[5]);
    }
    }
    /* FAKEMATCH: 72 dead sets of $v0 (deleted by flow after gcse). They raise gcse's max_cuid to fit a
     * 353-bucket expression table (retail's spill-slot order of the self+N PRE pseudos only fits 349-353). */
    { register s32 z __asm__("$2") = 1; }
    { register s32 z __asm__("$2") = 2; }
    { register s32 z __asm__("$2") = 3; }
    { register s32 z __asm__("$2") = 4; }
    { register s32 z __asm__("$2") = 5; }
    { register s32 z __asm__("$2") = 6; }
    { register s32 z __asm__("$2") = 7; }
    { register s32 z __asm__("$2") = 8; }
    { register s32 z __asm__("$2") = 9; }
    { register s32 z __asm__("$2") = 10; }
    { register s32 z __asm__("$2") = 11; }
    { register s32 z __asm__("$2") = 12; }
    { register s32 z __asm__("$2") = 13; }
    { register s32 z __asm__("$2") = 14; }
    { register s32 z __asm__("$2") = 15; }
    { register s32 z __asm__("$2") = 16; }
    { register s32 z __asm__("$2") = 17; }
    { register s32 z __asm__("$2") = 18; }
    { register s32 z __asm__("$2") = 19; }
    { register s32 z __asm__("$2") = 20; }
    { register s32 z __asm__("$2") = 21; }
    { register s32 z __asm__("$2") = 22; }
    { register s32 z __asm__("$2") = 23; }
    { register s32 z __asm__("$2") = 24; }
    { register s32 z __asm__("$2") = 25; }
    { register s32 z __asm__("$2") = 26; }
    { register s32 z __asm__("$2") = 27; }
    { register s32 z __asm__("$2") = 28; }
    { register s32 z __asm__("$2") = 29; }
    { register s32 z __asm__("$2") = 30; }
    { register s32 z __asm__("$2") = 31; }
    { register s32 z __asm__("$2") = 32; }
    { register s32 z __asm__("$2") = 33; }
    { register s32 z __asm__("$2") = 34; }
    { register s32 z __asm__("$2") = 35; }
    { register s32 z __asm__("$2") = 36; }
    { register s32 z __asm__("$2") = 37; }
    { register s32 z __asm__("$2") = 38; }
    { register s32 z __asm__("$2") = 39; }
    { register s32 z __asm__("$2") = 40; }
    { register s32 z __asm__("$2") = 41; }
    { register s32 z __asm__("$2") = 42; }
    { register s32 z __asm__("$2") = 43; }
    { register s32 z __asm__("$2") = 44; }
    { register s32 z __asm__("$2") = 45; }
    { register s32 z __asm__("$2") = 46; }
    { register s32 z __asm__("$2") = 47; }
    { register s32 z __asm__("$2") = 48; }
    { register s32 z __asm__("$2") = 49; }
    { register s32 z __asm__("$2") = 50; }
    { register s32 z __asm__("$2") = 51; }
    { register s32 z __asm__("$2") = 52; }
    { register s32 z __asm__("$2") = 53; }
    { register s32 z __asm__("$2") = 54; }
    { register s32 z __asm__("$2") = 55; }
    { register s32 z __asm__("$2") = 56; }
    { register s32 z __asm__("$2") = 57; }
    { register s32 z __asm__("$2") = 58; }
    { register s32 z __asm__("$2") = 59; }
    { register s32 z __asm__("$2") = 60; }
    { register s32 z __asm__("$2") = 61; }
    { register s32 z __asm__("$2") = 62; }
    { register s32 z __asm__("$2") = 63; }
    { register s32 z __asm__("$2") = 64; }
    { register s32 z __asm__("$2") = 65; }
    { register s32 z __asm__("$2") = 66; }
    { register s32 z __asm__("$2") = 67; }
    { register s32 z __asm__("$2") = 68; }
    { register s32 z __asm__("$2") = 69; }
    { register s32 z __asm__("$2") = 70; }
    { register s32 z __asm__("$2") = 71; }
    { register s32 z __asm__("$2") = 72; }
    { register s32 z __asm__("$2") = 73; }
    { register s32 z __asm__("$2") = 74; }
    { register s32 z __asm__("$2") = 75; }
    { register s32 z __asm__("$2") = 76; }
    { register s32 z __asm__("$2") = 77; }
    { register s32 z __asm__("$2") = 78; }
}
#endif
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_L39_00605EF8\n"
    ".ent func_L39_00605EF8\n"
    "func_L39_00605EF8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "\taddiu $sp, $sp, -0xD0\n"
    "\tsd $21, 0xA8($sp)\n"
    "\tsd $23, 0xB8($sp)\n"
    "\tdaddu $21, $4, $0\n"
    "\tdaddu $23, $5, $0\n"
    "\tsd $22, 0xB0($sp)\n"
    "\tsd $16, 0x80($sp)\n"
    "\tsd $17, 0x88($sp)\n"
    "\tsd $18, 0x90($sp)\n"
    "\tsd $19, 0x98($sp)\n"
    "\tsd $20, 0xA0($sp)\n"
    "\tsd $fp, 0xC0($sp)\n"
    "\tsd $31, 0xC8($sp)\n"
    "\tjal func_L39_0061BF38\n"
    "\tdaddu $4, $23, $0\n"
    "\tdaddu $22, $2, $0\n"
    "\tsll $3, $23, 2\n"
    "\tlui $2, %hi(D_L39_0024BD48)\n"
    "\taddiu $2, $2, %lo(D_L39_0024BD48)\n"
    "\taddiu $5, $sp, 0x24\n"
    "\taddu $3, $3, $2\n"
    "\taddiu $2, $sp, 0x1C\n"
    "\tsw $2, 0x54($sp)\n"
    "\tlw $2, 0x0($3)\n"
    "\taddiu $3, $sp, 0x20\n"
    "\tsw $5, 0x60($sp)\n"
    "\tbeqz $2, .L00606288\n"
    "\tsw $3, 0x58($sp)\n"
    "\tbeqz $22, .L00606288\n"
    "\tlui $2, %hi(D_001A5810)\n"
    "\tlw $4, 0x2544($22)\n"
    "\taddiu $2, $2, %lo(D_001A5810)\n"
    "\taddu $2, $2, $4\n"
    "\tlbu $3, 0xA4($2)\n"
    "\tbnez $3, .L00605FA4\n"
    "\taddiu $4, $21, 0x5C8\n"
    "\tjal func_003AAF00\n"
    "\taddiu $5, $0, 0x1\n"
    "\taddiu $4, $21, 0x5F8\n"
    "\tjal func_003AAF00\n"
    "\tdaddu $5, $0, $0\n"
    "\tb .L00605FBC\n"
    "\tsll $6, $23, 2\n"
    ".L00605FA4:\n"
    "\tjal func_003AAF00\n"
    "\tdaddu $5, $0, $0\n"
    "\taddiu $4, $21, 0x5F8\n"
    "\tjal func_003AAF00\n"
    "\taddiu $5, $0, 0x1\n"
    "\tsll $6, $23, 2\n"
    ".L00605FBC:\n"
    "\tlui $2, %hi(D_L39_0024BD48)\n"
    "\taddiu $2, $2, %lo(D_L39_0024BD48)\n"
    "\taddu $2, $6, $2\n"
    "\tsw $6, 0x70($sp)\n"
    "\taddiu $3, $sp, 0x1C\n"
    "\taddiu $5, $sp, 0x20\n"
    "\taddiu $6, $sp, 0x24\n"
    "\tsw $2, 0x28($sp)\n"
    "\tsw $3, 0x54($sp)\n"
    "\tdaddu $18, $0, $0\n"
    "\tsw $5, 0x58($sp)\n"
    "\tsw $6, 0x60($sp)\n"
    "\tlw $2, 0x28($sp)\n"
    ".L00605FF0:\n"
    "\taddiu $5, $0, 0x1C\n"
    "\tmult $17, $18, $5\n"
    "\tlw $3, 0x0($2)\n"
    "\tlw $2, 0x0($3)\n"
    "\taddu $2, $17, $2\n"
    "\tlw $3, 0x0($2)\n"
    "\tbnez $3, .L00606030\n"
    "\taddiu $2, $0, 0x30\n"
    "\taddiu $6, $0, 0x30\n"
    "\tdaddu $5, $0, $0\n"
    "\tmult $4, $18, $6\n"
    "\taddiu $4, $4, 0x664\n"
    "\tjal func_003AAF00\n"
    "\taddu $4, $21, $4\n"
    "\tb .L0060606C\n"
    "\tlw $6, 0x70($sp)\n"
    ".L00606030:\n"
    "\taddiu $5, $0, 0x1\n"
    "\tmult $16, $18, $2\n"
    "\taddiu $16, $16, 0x664\n"
    "\taddu $16, $21, $16\n"
    "\tjal func_003AAF00\n"
    "\tdaddu $4, $16, $0\n"
    "\tlw $5, 0x28($sp)\n"
    "\tdaddu $4, $16, $0\n"
    "\tdaddu $6, $0, $0\n"
    "\tlw $3, 0x0($5)\n"
    "\tlw $2, 0x0($3)\n"
    "\taddu $2, $17, $2\n"
    "\tjal func_003AB988\n"
    "\tlw $5, 0x0($2)\n"
    "\tlw $6, 0x70($sp)\n"
    ".L0060606C:\n"
    "\tlui $16, (0x1FCA8 >> 16)\n"
    "\tlui $4, %hi(D_L39_00242A50)\n"
    "\tlw $4, %lo(D_L39_00242A50)($4)\n"
    "\tlui $2, %hi(D_L39_0024BD48)\n"
    "\taddiu $2, $2, %lo(D_L39_0024BD48)\n"
    "\tori $16, $16, (0x1FCA8 & 0xFFFF)\n"
    "\taddu $19, $6, $2\n"
    "\tdaddu $5, $23, $0\n"
    "\tjal func_L01_004D25D0\n"
    "\taddu $4, $4, $16\n"
    "\taddiu $fp, $18, 0x1\n"
    "\taddiu $3, $0, 0x3C\n"
    "\tdaddu $5, $0, $0\n"
    "\tmult $20, $18, $3\n"
    "\tjal func_003AAF00\n"
    "\taddu $4, $2, $20\n"
    "\taddiu $3, $0, 0x1C\n"
    "\tlw $5, 0x0($19)\n"
    "\tmult $17, $18, $3\n"
    "\tlw $2, 0x0($5)\n"
    "\taddu $2, $17, $2\n"
    "\tlw $3, 0x18($2)\n"
    "\tblez $3, .L00606278\n"
    "\taddiu $6, $sp, 0x10\n"
    "\tsw $0, 0x10($sp)\n"
    "\tsw $0, 0x14($sp)\n"
    "\taddiu $7, $sp, 0x14\n"
    "\tsw $0, 0x18($sp)\n"
    "\taddiu $8, $sp, 0x18\n"
    "\tdaddu $4, $23, $0\n"
    "\tlw $2, 0x0($5)\n"
    "\taddu $2, $17, $2\n"
    "\tjal func_L39_00602258\n"
    "\tlw $5, 0x18($2)\n"
    "\taddiu $5, $0, 0x30\n"
    "\tmult $4, $18, $5\n"
    "\taddiu $4, $4, 0x664\n"
    "\tjal func_L39_006010E0\n"
    "\taddu $4, $21, $4\n"
    "\tlw $5, 0x18($sp)\n"
    "\tlui $4, (0xFFFFFF >> 16)\n"
    "\tlw $6, 0x0($2)\n"
    "\tlui $3, (0xFF000000 >> 16)\n"
    "\tori $4, $4, (0xFFFFFF & 0xFFFF)\n"
    "\tand $6, $6, $3\n"
    "\tand $5, $5, $4\n"
    "\tor $6, $6, $5\n"
    "\tsw $6, 0x0($2)\n"
    "\tdaddu $5, $23, $0\n"
    "\tlui $4, %hi(D_L39_00242A50)\n"
    "\tlw $4, %lo(D_L39_00242A50)($4)\n"
    "\tjal func_L01_004D25D0\n"
    "\taddu $4, $4, $16\n"
    "\taddu $16, $2, $20\n"
    "\taddiu $5, $0, 0x1\n"
    "\tjal func_003AAF00\n"
    "\tdaddu $4, $16, $0\n"
    "\tlw $5, 0x10($sp)\n"
    "\tdaddu $4, $16, $0\n"
    "\tjal func_003AB530\n"
    "\tlw $6, 0x14($sp)\n"
    "\tdaddu $4, $16, $0\n"
    "\tjal func_003ABBE0\n"
    "\taddiu $5, $0, 0x64\n"
    "\tdaddu $4, $16, $0\n"
    "\tjal func_003ABBE8\n"
    "\taddiu $5, $0, 0x64\n"
    "\tlw $3, 0x0($19)\n"
    "\tlui $6, %hi(D_L39_0049C890)\n"
    "\taddiu $4, $6, %lo(D_L39_0049C890)\n"
    "\tlw $2, 0x0($3)\n"
    "\taddu $2, $17, $2\n"
    "\tlw $3, 0x18($2)\n"
    "\tsll $3, $3, 7\n"
    "\taddu $3, $3, $4\n"
    "\tlbu $2, 0x8($3)\n"
    "\tbeqz $2, .L00606278\n"
    "\tdaddu $4, $16, $0\n"
    "\tjal func_003ABBE0\n"
    "\taddiu $5, $0, 0x5\n"
    "\tlw $3, 0x0($19)\n"
    "\tlw $2, 0x0($3)\n"
    "\taddu $2, $17, $2\n"
    "\tlw $3, 0x18($2)\n"
    "\taddu $3, $3, $22\n"
    "\taddiu $7, $3, 0x1A62\n"
    "\tlbu $2, 0x0($7)\n"
    "\tbnel $2, $0, .L006061D8\n"
    "\tlbu $3, 0x0($7)\n"
    "\tb .L0060625C\n"
    "\tdaddu $2, $0, $0\n"
    ".L006061D8:\n"
    "\tlui $2, %hi(D_L39_0049C340)\n"
    "\taddiu $10, $2, %lo(D_L39_0049C340)\n"
    "\tdaddu $5, $sp, $0\n"
    "\taddiu $9, $3, 0x1\n"
    "\tdaddu $6, $0, $0\n"
    "\tsubu $3, $7, $3\n"
    "\tandi $8, $3, 0x7\n"
    "\tnop\n"
    ".L006061F8:\n"
    "\taddu $3, $8, $6\n"
    "\tandi $3, $3, 0x7\n"
    "\taddiu $6, $6, 0x3\n"
    "\tsll $2, $3, 7\n"
    "\tslti $4, $6, 0x18\n"
    "\taddu $2, $2, $3\n"
    "\taddu $2, $9, $2\n"
    "\taddu $2, $2, $10\n"
    "\tlbu $3, 0x0($2)\n"
    "\tsb $3, 0x0($5)\n"
    "\t.word 0x1480FFF5\n"
    "\taddiu $5, $5, 0x1\n"
    "\tlw $3, 0x0($sp)\n"
    "\tlw $2, 0x4($sp)\n"
    "\txor $3, $3, $7\n"
    "\txor $2, $2, $3\n"
    "\tsw $3, 0x0($sp)\n"
    "\tsrl $4, $2, 16\n"
    "\txor $2, $2, $4\n"
    "\tsll $2, $2, 16\n"
    "\taddiu $2, $2, 0x1\n"
    "\tdivu $0, $4, $2\n"
    "\tmflo $4\n"
    "\tsw $4, 0x4($sp)\n"
    "\tlhu $2, 0x4($sp)\n"
    ".L0060625C:\n"
    "\tsll $5, $2, 16\n"
    "\taddiu $3, $0, 0x3\n"
    "\tsra $5, $5, 16\n"
    "\tdaddu $4, $16, $0\n"
    "\tslti $2, $5, 0x4\n"
    "\tjal func_003ABBE8\n"
    "\tmovz $5, $3, $2\n"
    ".L00606278:\n"
    "\tdaddu $18, $fp, $0\n"
    "\tslti $2, $18, 0x8\n"
    "\tbnez $2, .L00605FF0\n"
    "\tlw $2, 0x28($sp)\n"
    ".L00606288:\n"
    "\tlw $16, 0x478($22)\n"
    "\tdaddu $4, $22, $0\n"
    "\tjal func_L39_00648AE0\n"
    "\tdaddu $5, $16, $0\n"
    "\tbeqz $2, .L006062BC\n"
    "\tlui $3, %hi(D_L39_0049C890)\n"
    "\taddiu $2, $3, %lo(D_L39_0049C890)\n"
    "\tsll $3, $16, 7\n"
    "\taddu $3, $3, $2\n"
    "\tlb $4, 0x21($3)\n"
    "\tsll $4, $4, 7\n"
    "\tb .L006062CC\n"
    "\taddu $2, $4, $2\n"
    ".L006062BC:\n"
    "\tlui $5, %hi(D_L39_0049C890)\n"
    "\tsll $2, $16, 7\n"
    "\taddiu $3, $5, %lo(D_L39_0049C890)\n"
    "\taddu $2, $2, $3\n"
    ".L006062CC:\n"
    "\tlh $2, 0x1E($2)\n"
    "\tlbu $3, 0xB40($21)\n"
    "\tbeqz $3, .L006062E0\n"
    "\tmovz $16, $0, $2\n"
    "\tlw $16, 0xB44($21)\n"
    ".L006062E0:\n"
    "\tdaddu $5, $16, $0\n"
    "\tlw $6, 0x54($sp)\n"
    "\tlw $7, 0x58($sp)\n"
    "\taddiu $16, $21, 0x110\n"
    "\tlw $8, 0x60($sp)\n"
    "\tdaddu $4, $23, $0\n"
    "\tsw $16, 0x5C($sp)\n"
    "\taddiu $17, $21, 0x7E8\n"
    "\tsw $0, 0x1C($sp)\n"
    "\tlui $18, (0xFFFFFF >> 16)\n"
    "\tsw $0, 0x20($sp)\n"
    "\taddiu $22, $21, 0x5C8\n"
    "\tsw $0, 0x24($sp)\n"
    "\tjal func_L39_00602258\n"
    "\taddiu $fp, $21, 0x5F8\n"
    "\tori $18, $18, (0xFFFFFF & 0xFFFF)\n"
    "\tsw $17, 0x50($sp)\n"
    "\tjal func_L39_006010E0\n"
    "\tdaddu $4, $16, $0\n"
    "\taddiu $16, $21, 0x870\n"
    "\tlw $3, 0x24($sp)\n"
    "\tdaddu $4, $17, $0\n"
    "\tsw $16, 0x34($sp)\n"
    "\taddiu $5, $0, 0x1\n"
    "\tsw $3, 0x0($2)\n"
    "\tjal func_L01_004CF498\n"
    "\taddiu $17, $21, 0x8F8\n"
    "\tsw $17, 0x40($sp)\n"
    "\tdaddu $4, $16, $0\n"
    "\taddiu $5, $0, 0x1\n"
    "\tjal func_L01_004CF498\n"
    "\taddiu $16, $21, 0x980\n"
    "\tdaddu $4, $17, $0\n"
    "\tjal func_L01_004CF498\n"
    "\taddiu $5, $0, 0x1\n"
    "\taddiu $17, $0, 0x6\n"
    "\tsw $16, 0x68($sp)\n"
    "\tdaddu $4, $16, $0\n"
    "\taddiu $5, $0, 0x1\n"
    "\tjal func_L01_004CF498\n"
    "\taddiu $16, $21, 0x694\n"
    "\taddiu $4, $21, 0xA08\n"
    "\taddiu $5, $0, 0x1\n"
    "\tjal func_L01_004CF498\n"
    "\tsw $4, 0x38($sp)\n"
    "\tsll $6, $23, 2\n"
    "\taddiu $4, $21, 0x664\n"
    "\tjal func_L39_006010E0\n"
    "\tsw $6, 0x70($sp)\n"
    "\tlbu $3, 0x3($2)\n"
    "\taddiu $5, $21, 0x2BC\n"
    "\taddiu $2, $21, 0xA90\n"
    "\tsw $5, 0x6C($sp)\n"
    "\tsll $19, $3, 24\n"
    "\tsw $2, 0x4C($sp)\n"
    "\taddiu $6, $21, 0x244\n"
    "\taddiu $2, $21, 0x280\n"
    "\taddiu $3, $21, 0x628\n"
    "\taddiu $5, $21, 0xD0\n"
    "\tsw $6, 0x48($sp)\n"
    "\tdaddu $20, $19, $0\n"
    "\tsw $2, 0x64($sp)\n"
    "\tsw $3, 0x3C($sp)\n"
    "\tsw $5, 0x44($sp)\n"
    ".L006063E0:\n"
    "\tdaddu $4, $16, $0\n"
    "\tjal func_L39_006010E0\n"
    "\taddiu $17, $17, -0x1\n"
    "\taddiu $16, $16, 0x30\n"
    "\tlw $3, 0x0($2)\n"
    "\tand $3, $3, $18\n"
    "\tor $3, $3, $20\n"
    "\t.word 0x0621FFF8\n"
    "\tsw $3, 0x0($2)\n"
    "\tdaddu $4, $22, $0\n"
    "\tjal func_L39_006010E0\n"
    "\tlui $16, (0xFFFFFF >> 16)\n"
    "\tori $16, $16, (0xFFFFFF & 0xFFFF)\n"
    "\tlw $3, 0x0($2)\n"
    "\tlui $6, (0x33140000 >> 16)\n"
    "\tsw $6, 0x30($sp)\n"
    "\tdaddu $4, $fp, $0\n"
    "\tand $3, $3, $16\n"
    "\tlw $5, 0x70($sp)\n"
    "\tor $3, $3, $19\n"
    "\tlui $6, %hi(D_L39_0024BD48)\n"
    "\taddiu $6, $6, %lo(D_L39_0024BD48)\n"
    "\tsw $3, 0x0($2)\n"
    "\taddu $fp, $5, $6\n"
    "\tlw $2, 0x30($sp)\n"
    "\tdaddu $22, $0, $0\n"
    "\tori $2, $2, 0x65B7\n"
    "\tjal func_L39_006010E0\n"
    "\tsw $2, 0x30($sp)\n"
    "\tlw $3, 0x0($2)\n"
    "\taddiu $5, $0, 0x1\n"
    "\tlw $4, 0x4C($sp)\n"
    "\tand $3, $3, $16\n"
    "\tor $3, $3, $19\n"
    "\tjal func_L01_004CF498\n"
    "\tsw $3, 0x0($2)\n"
    "\tjal func_L39_006010E0\n"
    "\tlw $4, 0x6C($sp)\n"
    "\tlw $4, 0x0($2)\n"
    "\tlui $2, (0xFF000000 >> 16)\n"
    "\tand $4, $4, $2\n"
    "\tsw $4, 0x2C($sp)\n"
    ".L00606488:\n"
    "\taddiu $17, $22, -0x1\n"
    "\taddiu $2, $0, -0x1\n"
    "\taddiu $3, $0, 0x7\n"
    "\tslt $2, $2, $17\n"
    "\tmovz $17, $3, $2\n"
    "\tlw $4, 0x0($fp)\n"
    "\tlw $3, 0x2C($sp)\n"
    "\taddiu $19, $22, 0x1\n"
    "\tsrl $3, $3, 24\n"
    "\tbeqz $4, .L006066D4\n"
    "\tsw $3, 0x74($sp)\n"
    "\taddiu $5, $0, 0x1C\n"
    "\tlw $2, 0x0($4)\n"
    "\tmult $16, $22, $5\n"
    "\taddu $2, $16, $2\n"
    "\tlw $3, 0x0($2)\n"
    "\tbeqz $3, .L006066D8\n"
    "\taddiu $5, $0, 0x3C\n"
    "\tjal func_L39_0061BF38\n"
    "\tdaddu $4, $23, $0\n"
    "\tlw $3, 0x0($fp)\n"
    "\tdaddu $18, $2, $0\n"
    "\tlw $2, 0x0($3)\n"
    "\taddu $2, $16, $2\n"
    "\tlw $4, 0x18($2)\n"
    "\tblez $4, .L0060650C\n"
    "\tdaddu $5, $0, $0\n"
    "\tlui $6, %hi(D_L39_0049C890)\n"
    "\tsll $2, $4, 7\n"
    "\taddiu $6, $6, %lo(D_L39_0049C890)\n"
    "\taddu $2, $2, $6\n"
    "\tlbu $3, 0x8($2)\n"
    "\tsltu $5, $0, $3\n"
    ".L0060650C:\n"
    "\tbeqz $5, .L006066B8\n"
    "\taddu $2, $4, $18\n"
    "\taddiu $7, $2, 0x1A52\n"
    "\tlbu $3, 0x0($7)\n"
    "\tbnel $3, $0, .L00606530\n"
    "\tlbu $2, 0x0($7)\n"
    "\tdaddu $2, $0, $0\n"
    "\tb .L006065B8\n"
    "\taddiu $16, $18, 0x1A41\n"
    ".L00606530:\n"
    "\tdaddu $5, $sp, $0\n"
    "\tdaddu $6, $0, $0\n"
    "\taddiu $16, $18, 0x1A41\n"
    "\taddiu $11, $2, 0x1\n"
    "\taddiu $10, $0, 0xD1\n"
    "\tsubu $2, $7, $2\n"
    "\tandi $8, $2, 0x7\n"
    "\tlui $2, %hi(D_L39_00483A00)\n"
    "\taddiu $9, $2, %lo(D_L39_00483A00)\n"
    "\tnop\n"
    ".L00606558:\n"
    "\taddu $2, $8, $6\n"
    "\tandi $2, $2, 0x7\n"
    "\taddiu $6, $6, 0x3\n"
    "\tmult $3, $2, $10\n"
    "\tslti $4, $6, 0x18\n"
    "\taddu $2, $3, $11\n"
    "\taddu $2, $2, $9\n"
    "\tlbu $3, 0x0($2)\n"
    "\tsb $3, 0x0($5)\n"
    "\t.word 0x1480FFF6\n"
    "\taddiu $5, $5, 0x1\n"
    "\tlw $3, 0x0($sp)\n"
    "\tlw $2, 0x4($sp)\n"
    "\txor $3, $3, $7\n"
    "\txor $2, $2, $3\n"
    "\tsw $3, 0x0($sp)\n"
    "\tsrl $4, $2, 16\n"
    "\txor $2, $2, $4\n"
    "\tsll $2, $2, 16\n"
    "\taddiu $2, $2, 0x1\n"
    "\tdivu $0, $4, $2\n"
    "\tmflo $4\n"
    "\tsw $4, 0x4($sp)\n"
    "\tlhu $2, 0x4($sp)\n"
    ".L006065B8:\n"
    "\tsll $2, $2, 16\n"
    "\tbnez $2, .L00606614\n"
    "\taddiu $6, $0, 0x3C\n"
    "\taddiu $2, $0, 0x1C\n"
    "\tmult $4, $22, $2\n"
    "\tlw $2, 0x0($fp)\n"
    "\tlw $3, 0x0($2)\n"
    "\taddu $4, $4, $3\n"
    "\tlw $2, 0x18($4)\n"
    "\tlui $3, %hi(D_L39_0049C890)\n"
    "\taddiu $3, $3, %lo(D_L39_0049C890)\n"
    "\tsll $2, $2, 7\n"
    "\taddu $2, $2, $3\n"
    "\tlh $3, 0x1E($2)\n"
    "\tbeqz $3, .L00606614\n"
    "\taddiu $5, $0, 0x3C\n"
    "\tmult $4, $17, $5\n"
    "\taddiu $4, $4, 0x2BC\n"
    "\tjal func_L39_006010E0\n"
    "\taddu $4, $21, $4\n"
    "\tlui $3, (0x70202080 >> 16)\n"
    "\tb .L00606628\n"
    "\tori $3, $3, (0x70202080 & 0xFFFF)\n"
    ".L00606614:\n"
    "\tmult $4, $17, $6\n"
    "\taddiu $4, $4, 0x2BC\n"
    "\tjal func_L39_006010E0\n"
    "\taddu $4, $21, $4\n"
    "\tlw $3, 0x30($sp)\n"
    ".L00606628:\n"
    "\tsw $3, 0x0($2)\n"
    "\tlbu $2, 0x1A41($18)\n"
    "\tbeqz $2, .L006066D4\n"
    "\tdaddu $5, $sp, $0\n"
    "\tdaddu $6, $0, $0\n"
    "\taddiu $9, $0, 0xD1\n"
    "\taddiu $10, $2, 0x1\n"
    "\tsubu $2, $16, $2\n"
    "\tandi $7, $2, 0x7\n"
    "\tlui $2, %hi(D_L39_00483A00)\n"
    "\taddiu $8, $2, %lo(D_L39_00483A00)\n"
    "\tnop\n"
    ".L00606658:\n"
    "\taddu $2, $7, $6\n"
    "\tandi $2, $2, 0x7\n"
    "\taddiu $6, $6, 0x3\n"
    "\tmult $3, $2, $9\n"
    "\tslti $4, $6, 0x18\n"
    "\taddu $2, $3, $10\n"
    "\taddu $2, $2, $8\n"
    "\tlbu $3, 0x0($2)\n"
    "\tsb $3, 0x0($5)\n"
    "\t.word 0x1480FFF6\n"
    "\taddiu $5, $5, 0x1\n"
    "\tlw $3, 0x0($sp)\n"
    "\tlw $2, 0x4($sp)\n"
    "\txor $3, $3, $16\n"
    "\txor $2, $2, $3\n"
    "\tsw $3, 0x0($sp)\n"
    "\tsrl $4, $2, 16\n"
    "\txor $2, $2, $4\n"
    "\tsll $2, $2, 16\n"
    "\taddiu $2, $2, 0x1\n"
    "\tdivu $0, $4, $2\n"
    "\tmflo $4\n"
    "\tb .L006066D4\n"
    "\tsw $4, 0x4($sp)\n"
    ".L006066B8:\n"
    "\taddiu $2, $0, 0x3C\n"
    "\tmult $4, $17, $2\n"
    "\taddiu $4, $4, 0x2BC\n"
    "\tjal func_L39_006010E0\n"
    "\taddu $4, $21, $4\n"
    "\tlw $3, 0x30($sp)\n"
    "\tsw $3, 0x0($2)\n"
    ".L006066D4:\n"
    "\taddiu $5, $0, 0x3C\n"
    ".L006066D8:\n"
    "\tlw $6, 0x74($sp)\n"
    "\tmult $4, $17, $5\n"
    "\tlui $20, (0xFFFFFF >> 16)\n"
    "\tsll $16, $6, 24\n"
    "\tori $20, $20, (0xFFFFFF & 0xFFFF)\n"
    "\tdaddu $22, $19, $0\n"
    "\taddiu $4, $4, 0x2BC\n"
    "\tjal func_L39_006010E0\n"
    "\taddu $4, $21, $4\n"
    "\tlw $3, 0x0($2)\n"
    "\tslti $4, $22, 0x8\n"
    "\tand $3, $3, $20\n"
    "\tor $3, $3, $16\n"
    "\tbnez $4, .L00606488\n"
    "\tsw $3, 0x0($2)\n"
    "\tlui $19, (0xFF000000 >> 16)\n"
    "\tjal func_L39_006010E0\n"
    "\tlw $4, 0x48($sp)\n"
    "\tlw $3, 0x0($2)\n"
    "\tlw $4, 0x64($sp)\n"
    "\tand $3, $3, $20\n"
    "\tor $3, $3, $16\n"
    "\tjal func_L39_006010E0\n"
    "\tsw $3, 0x0($2)\n"
    "\tlw $16, 0x0($2)\n"
    "\tlw $4, 0x3C($sp)\n"
    "\tjal func_L39_006010E0\n"
    "\tand $16, $16, $19\n"
    "\tlw $3, 0x0($2)\n"
    "\tlw $4, 0x44($sp)\n"
    "\tand $3, $3, $20\n"
    "\tor $3, $3, $16\n"
    "\tjal func_L39_006010E0\n"
    "\tsw $3, 0x0($2)\n"
    "\tlw $17, 0x0($2)\n"
    "\tlw $4, 0x5C($sp)\n"
    "\tjal func_L39_006010E0\n"
    "\tand $17, $17, $19\n"
    "\tlw $18, 0x0($2)\n"
    "\tdaddu $4, $21, $0\n"
    "\tjal func_L39_006010E0\n"
    "\tand $18, $18, $19\n"
    "\tlw $16, 0x0($2)\n"
    "\tlw $4, 0x44($sp)\n"
    "\tand $16, $16, $19\n"
    "\tsltu $2, $16, $17\n"
    "\tjal func_L39_006010E0\n"
    "\tmovn $17, $16, $2\n"
    "\tlw $3, 0x0($2)\n"
    "\tsltu $4, $16, $18\n"
    "\tmovn $18, $16, $4\n"
    "\tand $3, $3, $20\n"
    "\tlw $4, 0x5C($sp)\n"
    "\tor $3, $3, $17\n"
    "\tjal func_L39_006010E0\n"
    "\tsw $3, 0x0($2)\n"
    "\tlw $3, 0x0($2)\n"
    "\tand $3, $3, $20\n"
    "\tor $3, $3, $18\n"
    "\tsw $3, 0x0($2)\n"
    "\tlw $2, 0xB38($21)\n"
    "\tbeqz $2, .L00606870\n"
    "\taddiu $2, $2, -0x1\n"
    "\tbnez $2, .L00606870\n"
    "\tsw $2, 0xB38($21)\n"
    "\tlw $2, 0xB3C($21)\n"
    "\taddiu $3, $0, 0x1\n"
    "\tbeq $2, $3, .L00606870\n"
    "\tdaddu $5, $0, $0\n"
    "\tsw $3, 0xB3C($21)\n"
    "\tjal func_003AAF00\n"
    "\tlw $4, 0x3C($sp)\n"
    "\tlw $4, 0x50($sp)\n"
    "\tjal func_003AD590\n"
    "\taddiu $5, $0, -0x1\n"
    "\tlw $4, 0x34($sp)\n"
    "\tjal func_003AD590\n"
    "\taddiu $5, $0, -0x1\n"
    "\tlw $4, 0x40($sp)\n"
    "\tjal func_003AD590\n"
    "\taddiu $5, $0, -0x1\n"
    "\tlw $4, 0x68($sp)\n"
    "\tjal func_003AD590\n"
    "\taddiu $5, $0, -0x1\n"
    "\tlw $4, 0x38($sp)\n"
    "\tjal func_003AD590\n"
    "\taddiu $5, $0, -0x1\n"
    "\tlw $4, 0x4C($sp)\n"
    "\tjal func_003AD590\n"
    "\taddiu $5, $0, -0x1\n"
    "\tjal func_L01_004CF3A0\n"
    "\tlw $4, 0x50($sp)\n"
    "\tjal func_L01_004CF3A0\n"
    "\tlw $4, 0x34($sp)\n"
    "\tjal func_L01_004CF3A0\n"
    "\tlw $4, 0x40($sp)\n"
    "\tjal func_L01_004CF3A0\n"
    "\tlw $4, 0x68($sp)\n"
    "\tjal func_L01_004CF3A0\n"
    "\tlw $4, 0x38($sp)\n"
    "\tjal func_L01_004CF3A0\n"
    "\tlw $4, 0x4C($sp)\n"
    ".L00606870:\n"
    "\tld $16, 0x80($sp)\n"
    "\tld $17, 0x88($sp)\n"
    "\tld $18, 0x90($sp)\n"
    "\tld $19, 0x98($sp)\n"
    "\tld $20, 0xA0($sp)\n"
    "\tld $21, 0xA8($sp)\n"
    "\tld $22, 0xB0($sp)\n"
    "\tld $23, 0xB8($sp)\n"
    "\tld $fp, 0xC0($sp)\n"
    "\tld $31, 0xC8($sp)\n"
    "\tjr $31\n"
    "\taddiu $sp, $sp, 0xD0\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_L39_00605EF8\n"
);
/* localdecomp:end func_L39_00605EF8 */

/* localdecomp:start func_L39_006068A0 */
typedef struct { s32 w0; s32 w4; s32 w8; u8 pad[0x10]; } MpRequestSlotRecord;
typedef struct { u8 pad[0x2544]; s32 idx; } P_006068A0;
extern P_006068A0 *hero_local_get(s32);
extern MpRequestSlotRecord mp_request_slots[];
extern f32 mp_view_context[];
extern void view_projection_setup_mp(void);
extern s32 *widget_get_color_mp(void *);
extern f32 *widget_get_size_mp(void *);
extern void model_widget_draw_mp(void *);
extern void map_reveal_set_disabled(s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void sprite_widget_draw(void *);
extern void widget_set_visible(void *, s32);
extern void item_entry_colors_mp(s32, s32, u32 *, u32 *, u32 *);
extern s32 D_001D9FA0_sda;
__asm__(".extern D_001D9FA0_sda, 4");
extern s32 D_001D9FA4_sda;
__asm__(".extern D_001D9FA4_sda, 4");
extern s32 D_001D9FA8_sda;
__asm__(".extern D_001D9FA8_sda, 4");
extern s32 D_001D9FAC_sda;
__asm__(".extern D_001D9FAC_sda, 4");
extern s32 D_001D9FB0_sda;
__asm__(".extern D_001D9FB0_sda, 4");
extern u32 D_001D9FB4_sda;
__asm__(".extern D_001D9FB4_sda, 4");
typedef struct { u8 pad[0x18]; s32 id; } R_006068A0;
extern R_006068A0 **mp_quick_select_slot_pages[] __attribute__((section(".sdata")));

/* Draws one player's quick select menu, but only while the word for that player's slot in
   `mp_request_slots` is 0: sets the model colors, draws the large models twice with positions
   negated in between, colors the eight slot models from their items, then draws the slots and
   labels. The view's 0.62 field of view is set while drawing and restored. */
void quick_l39_select_draw_mp(void *self, s32 player) {
    u8 *panel = self;
    f32 saved_view_tangent;
    u8 *t;
    s32 i;
    u32 mask;
    u8 *label;
    u8 *c;
    u8 *e;
    u8 *d;
    u8 *p;
    s32 j;
    u32 c0, c1;
    s32 k;
    s32 player_slot;

    player_slot = hero_local_get(player)->idx;
    if (mp_request_slots[player_slot].w0 == 0) {
        saved_view_tangent = mp_view_context[44];
        if (saved_view_tangent != 0.62f) {
            mp_view_context[44] = 0.62f;
            view_projection_setup_mp();
        }
        t = panel + 0x628;
        c = panel + 0x5C8;
        d = panel + 0x5F8;
        e = panel + 0xA90;
        *widget_get_color_mp(panel + 0x244) = D_001D9FA0_sda;
        *widget_get_color_mp(panel + 0x4D8) = D_001D9FA4_sda;
        *widget_get_color_mp(panel + 0x280) = D_001D9FA8_sda;
        *widget_get_color_mp(panel + 0x514) = D_001D9FAC_sda;
        *widget_get_color_mp(panel + 0x49C) = D_001D9FB0_sda;
        *widget_get_color_mp(panel + 0x550) = D_001D9FA0_sda;
        *widget_get_color_mp(panel + 0x58C) = D_001D9FAC_sda;
        map_reveal_set_disabled(1);
        packet_set_gs_register(0x47, 0x513F1);
        model_widget_draw_mp(panel + 0x244);
        model_widget_draw_mp(panel + 0x4D8);
        model_widget_draw_mp(panel + 0x280);
        model_widget_draw_mp(panel + 0x514);
        model_widget_draw_mp(panel + 0x49C);
        model_widget_draw_mp(panel + 0x550);
        model_widget_draw_mp(panel + 0x58C);
        {
            f32 *f;
            f = widget_get_size_mp(panel + 0x244); *f = -*f;
            f = widget_get_size_mp(panel + 0x4D8); *f = -*f;
            f = widget_get_size_mp(panel + 0x280); *f = -*f;
            f = widget_get_size_mp(panel + 0x514); *f = -*f;
            f = widget_get_size_mp(panel + 0x49C); *f = -*f;
        }
        model_widget_draw_mp(panel + 0x244);
        model_widget_draw_mp(panel + 0x4D8);
        model_widget_draw_mp(panel + 0x280);
        model_widget_draw_mp(panel + 0x514);
        model_widget_draw_mp(panel + 0x49C);
        {
            f32 *f;
            f = widget_get_size_mp(panel + 0x244); *f = -*f;
            f = widget_get_size_mp(panel + 0x4D8); *f = -*f;
            f = widget_get_size_mp(panel + 0x280); *f = -*f;
            f = widget_get_size_mp(panel + 0x514); *f = -*f;
            f = widget_get_size_mp(panel + 0x49C); *f = -*f;
        }
        model_widget_draw_mp(t);
        label = panel + 0x628;
        p = panel + 0x664;
        mask = 0xFFFFFF;
        for (i = 0; i < 8; i++) {
            s32 *r;
            if (mp_quick_select_slot_pages[player] != 0 && (*mp_quick_select_slot_pages[player])[i].id > 0) {
                item_entry_colors_mp(player, (*mp_quick_select_slot_pages[player])[i].id, &c0, &c1, &D_001D9FB4_sda);
            }
            r = widget_get_color_mp(p);
            p += 0x30;
            *r = (*r & 0xFF000000) | (D_001D9FB4_sda & mask);
        }
        for (j = 0; j < 8; j++) {
        }
        {
            s32 *r = widget_get_color_mp(c);
            *r = (*r & 0xFF000000) | 0x6EC8FF;
        }
        {
            s32 *r = widget_get_color_mp(d);
            *r = (*r & 0xFF000000) | 0x6EC8FF;
        }
        for (k = 0; k < 8; k++) {
            void (*fn)(void *);
            fn = (void (*)(void *))(*(s32 **)(panel + 0x688 + k * 0x30))[2];
            t = panel + 0x664 + k * 0x30;
            fn(t);
        }
        sprite_widget_draw(c);
        sprite_widget_draw(d);
        *widget_get_color_mp(label) = 0x706EC8FF;
        if (e[0x28] == 0) {
            widget_set_visible(label, 0);
        }
        if (saved_view_tangent != 0.62f) {
            mp_view_context[44] = saved_view_tangent;
            view_projection_setup_mp();
        }
    }
    map_reveal_set_disabled(0);
}
/* localdecomp:end func_L39_006068A0 */
