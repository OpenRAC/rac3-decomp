#include "common.h"
#include "names/boot_elf.h"
#include "names/boot_elf/single/d_00160c40.h"
#include "names/variants/boot_elf/text/ui/hud_gui_construct.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *gui_memory_map_construct();
extern void * gui_memory_map_construct();
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AF0C8 */
/* Constructor of the whole in-game GUI: four sets of 26 bar widgets, one more bar, four weapon
   panels, a sprite and five message boxes. */
u8 *hud_gui_construct(u8 *hud) {
    u8 *item; u8 *bar_set; s32 i, j, k;
    bar_set = hud;
    for (j = 3; j != -1; j--) {
        item = bar_set;
        for (k = 25; k != -1; k--) { bar_widget_construct(item); item += 0x3C; }
        bar_set += 0x618;
    }
    bar_widget_construct(hud + 0x1860);
    item = hud + 0x18A0;
    for (i = 3; i != -1; i--) { weapon_panel_construct(item); item += 0xB50; }
    sprite_widget_construct(hud + 0x45E0);
    item = hud + 0x4610;
    for (i = 3; i != -1; i--) { message_box_construct(item); item += 0x230; }
    message_box_construct(hud + 0x4ED0);
    return hud;
}
/* localdecomp:end func_003AF0C8 */

extern u8 *hud_gui_003AF1F0;
extern s32 level_current;
extern u8 D_001D8730[];
extern u8 D_001D8740[];
extern s32 widget3d_archive_find();
extern void bar_widget_init();
extern void widget_set_height();
extern void bar_widget_set_max();
extern void front_bar_widget_set_value();
extern void widget_set_color_pair();
extern void widget_set_color_pair2();
extern void bar_widget_set_back_color();
extern void func_003AC0C8();
extern void weapon_panel_init();
extern void message_box_init();
extern void sprite_widget_init();
extern f32 *sprite_widget_get_sprite_front();
typedef struct { u8 pad[0x5100]; s32 corner_models[4]; s32 edge_models[4]; } GuiHud;
/* localdecomp:start func_003AF1F0 */
extern s32 *widget_get_color();
extern u8 *hud_gui_003AF1F0;
extern s32 level_current;
extern u8 D_001D8730[];
__asm__(".extern D_001D5C78_003AF1F0, 16");
__asm__(".extern D_001D545C, 16");
/* Initializes the GUI: looks up the two box frame models for each of four players, then (unless
   `level_current` is -2) sets up their bars, weapon panels and message boxes, and finally the shared
   sprite and fifth message box. */
void hud_gui_init(GuiHud *hud, s32 gui, s32 pool) {
    u8 *bytes = (u8 *)hud;
    u8 *bar;
    u8 *sprite;
    s32 i;
    s32 player;
    u32 j;
    f32 *r;
    for (player = 0; player < 4; player++) {
        hud->corner_models[player] = widget3d_archive_find(hud_gui_003AF1F0 + 0x7090, 0xC);
        hud->edge_models[player] = widget3d_archive_find(hud_gui_003AF1F0 + 0x7090, 0xD);
    }
    if (level_current != -2) {
        for (i = 0; i < 4; i++) {
            bar = bytes + i * 0x618;
            j = 0;
            do {
                bar_widget_init(bar, 0x16, 1, D_001D8730, pool);
                widget_set_height(bar, 5);
                bar_widget_set_max(bar, 0x64);
                front_bar_widget_set_value(bar, 0);
                widget_set_color_pair(bar, 0x706EC8FF, 0x706EC8FF);
                widget_set_color_pair2(bar, 0x80808080, 0x80808080);
                bar_widget_set_back_color(bar, 0x80000000);
                func_003AC0C8(bar, 1);
                j++;
                bar += 0x3C;
            } while (j < 0x1A);
            weapon_panel_init(bytes + (i * 0xB50 + 0x18A0), gui, pool);
            message_box_init(bytes + (i * 0x230 + 0x4610), pool);
        }
    }
    sprite = bytes + 0x45E0;
    sprite_widget_init(sprite, D_001D8740, pool);
    *(f32 *)widget_get_color(sprite) = 2155905024.0f;
    *sprite_widget_get_sprite_front(sprite) = 60008.0f;
    ((s32 *)sprite_widget_get_sprite_front(sprite))[1] = 0;
    *(s32 *)(bytes + 0x189C) = pool;
    message_box_init(bytes + 0x4ED0, pool);
}
/* localdecomp:end func_003AF1F0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AF410);

/* localdecomp:start func_003AF420 */
extern void message_box_tick(void *);
 
/* Updates message box `index` of the GUI. */
void hud_gui_update_message_box(void *hud, s32 index) {
    message_box_tick((u8 *)hud + (index * 0x230 + 0x4610));
}
/* localdecomp:end func_003AF420 */

/* localdecomp:start func_003AF448 */
extern void front_message_box_draw(void *);
 
/* Draws message box `index` of the GUI. */
void hud_gui_draw_message_box(void *hud, s32 index) {
    front_message_box_draw((u8 *)hud + (index * 0x230 + 0x4610));
}
/* localdecomp:end func_003AF448 */

extern void *pool_construct(void *);
extern void kprintf(void *, void *);
extern s32 disc_read();
extern void widget_pool_init(void *, s32, void *, s32);
extern void flush_cache_syscall(s32);
extern s32 disc_read_update(s32);
extern void widget3d_archive_parse(void *);
extern void hud_gui_init(void *, void *, void *);
extern s32 hud_gui;
extern u8 disc_toc[];
typedef struct { u8 b[8]; } V8_3A9B10;
extern u8 D_001D8790[];
extern u8 D_001D8770[];
extern void func_11A264();
extern void kprintf_short();
extern void flush_cache_syscall_short();
/* localdecomp:start func_003AF470 */
/* Constructs the GUI memory map in the buffer at `gui`: constructs the pool and widgets, loads
   the 3D widget archive, parses it and initializes the GUI. Returns `gui`. */
void *gui_memory_map_construct(u8 *gui, s32 log_value) {
    s32 i;
    s32 *p;
    s32 z;
    V8_3A9B10 v;
    u32 j;
    s32 arena_offset;
    u8 *toc;

    p = (s32 *)(gui + 4);
    for (i = 0x707; i != -1; i--) {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p += 4;
    }
    pool_construct(gui + 0x1FC90);
    hud_gui_construct(gui + 0x1FCA8);
    kprintf_short(D_001D8770, log_value);
    arena_offset = 0x24F10;
    hud_gui = (s32)gui;
    *(s32 *)gui = ((s32)gui + arena_offset + 3) & ~3;
    *(s32 *)(gui + 0x24DC8) = arena_offset;
    toc = disc_toc;
    disc_read(gui + 0x7090, *(s32 *)(toc + 0x61C8) + *(s32 *)(toc + 0x4954), *(s32 *)(toc + 0x61CC));
    ((void (*)(void *, u32, s32, s32))widget_pool_init)(gui + 0x1FC90, 0x10, (s32)(gui + 4), 0x7080);
    *(s32 *)(gui + 0x24DCC) = 0;
    *(s32 *)(gui + 0x24DD0) = 0;
    *(s32 *)(gui + 0x24DD4) = 0;
    *(s32 *)(gui + 0x24DD8) = 0;
    *(s32 *)(gui + 0x24DE4) = 0;
    *(s32 *)(gui + 0x24DE8) = 0;
    *(s32 *)(gui + 0x24DEC) = 0;
    func_11A264(gui + 0x24DF0, 0, 0x20);
    func_11A264(gui + 0x24E10, 0, 0x100);
    flush_cache_syscall_short(0);
    z = 0;
    do {
        v = *(V8_3A9B10 *)D_001D8790;
    } while (z);
    j = 0;
    do { j++; } while (j < 8);
    disc_read_update(1);
    widget3d_archive_parse(gui + 0x7090);
    hud_gui_init(gui + 0x1FCA8, gui, gui + 0x1FC90);
    return gui;
}
/* localdecomp:end func_003AF470 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AF648);
