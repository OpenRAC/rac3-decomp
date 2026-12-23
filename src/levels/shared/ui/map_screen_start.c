#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/map_screen_start.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w12;
} CollectionItemText;
typedef struct VT_00489FA8 { u8 p0[12]; void (*f12)(void *); } VT_00489FA8;
typedef struct O_00489FA8 { u8 p0[4]; VT_00489FA8 *vt; } O_00489FA8;
typedef struct MissionImageLoader MissionImageLoader;
typedef struct {
    void *pad0[3];
    void (*fn)(MissionImageLoader *);
} MissionImageLoaderVtable;
struct MissionImageLoader {
    s32 pad0;
    MissionImageLoaderVtable *vtbl;
};
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F30 - 0x4958];
    u8 f6F30[1];
} MissionDiscTableView;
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
    s32 w0;
    void (*fn)(u32);
    s32 w8;
} E_0048D0C8;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;

/* declared by functions of L01_0048B738.c, which this file was cut from */
extern char *text_get(s32 id);
extern void func_L01_0047EC88(void);
extern u8 *hero_pad[] __attribute__((section(".sdata")));
extern void *pause_menu_exit_screen(void);
extern s32 gui_screen_set_next(void *);
extern O_00489FA8 *image_loader_get(s32);
extern void pause_menu_text_buffers_clear(void);
extern s32 mission_screen_get(void);

/* localdecomp:start func_L01_0048EEC8 */
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x7080 - 0x4958];
    u8 f7080[1];
} MapStartDiscToc;

extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, f32);
extern void pause_menu_text_buffers_clear(void);
extern void *buffer_pool_take(s32);
__asm__(".extern D_L01_001D8D08, 4");
extern s32 map_screen_buffer;
extern void gui_l01_container_create(s32);
extern void gui_slot_assign(s32, s32);
extern s32 gui_text_create(s32, char *, s32, f32, f32, f32, f32);
extern void gui_element_set_shadow_enabled(s32, s32);
extern s32 func_L01_00516B90(s32, s32, s32);
extern void gui_element_set_font(s32, s32);
extern void gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern void gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, void *);
extern s32 gui_container_add_eight(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern MapStartDiscToc disc_toc;

/* Start callback of the map screen: builds the frame, button legends, planet name, map image and
   outlines, and gives an image loader its buffers for the planet picture. */
void map_screen_start(void) {
    f32 scale = 0.8f;
    f32 left = 0.1f;
    f32 top = 0.785f;
    f32 right = 0.9f;
    f32 bottom = 0.825f;
    f32 box_x = 0.5f;
    f32 box_width = 0.827f;
    f32 bar_width = 0.0035f;
    f32 bar_height = 0.006f;
    s32 load_buffer;
    s32 unpack_buffer;

    gui_frame_build(0x10, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005,
        0xD0008, text_get(0x116), 0xD0006, 0x15C6, 0xD0007, 0x177, 7.5f);
    pause_menu_text_buffers_clear();
    map_screen_buffer = (s32)buffer_pool_take(0);
    gui_l01_container_create(0x180001);
    gui_slot_assign(0x11, 0x180001);
    gui_text_create(0x180003, text_get(0x172), 0x8066CCFF, left, top, scale, scale);
    gui_element_set_shadow_enabled(0x180003, 1);
    func_L01_00516B90(0x180003, 1, 3);
    gui_text_create(0x180002, text_get(0x171), 0x8066CCFF, right, top, scale, scale);
    gui_element_set_shadow_enabled(0x180002, 1);
    func_L01_00516B90(0x180002, 2, 3);
    gui_text_create(0x180008, text_get(0x11A), 0x8066CCFF, left, bottom, scale, scale);
    gui_element_set_shadow_enabled(0x180008, 1);
    func_L01_00516B90(0x180008, 1, 3);
    gui_text_create(0x180009, text_get(0x11B), 0x8066CCFF, right, bottom, scale, scale);
    gui_element_set_shadow_enabled(0x180009, 1);
    func_L01_00516B90(0x180009, 2, 3);
    gui_text_create(0x180007, 0, 0x8066CCFF, 0.89f, 0.32f, 1.25f, 1.25f);
    gui_element_set_shadow_enabled(0x180007, 1);
    func_L01_00516B90(0x180007, 2, 3);
    gui_element_set_font(0x180007, 1);
    gui_outline_create(0x180004, 0x332299DE, box_x, 0.25f, box_width, 0.225f, bar_width, bar_height);
    gui_outline_create(0x180005, 0x332299DE, box_x, 0.615f, box_width, 0.4935f, bar_width, bar_height);
    gui_sprite_create(0x180006, 0x80808080, 0, 0.5025f, 0.251f, 0.818f, 0.21225f);
    gui_element_set_flags(0x180006, 0x8000, 1);
    load_buffer = (map_screen_buffer + 15) & 0xFFFFFFF0;
    unpack_buffer = (load_buffer + 0x8000 + 15) & 0xFFFFFFF0;
    image_loader_configure(image_loader_get(0), load_buffer, unpack_buffer, disc_toc.f4954, (s32)disc_toc.f7080);
    gui_sprite_set_image_loader_by_id(0x180006, image_loader_get(0));
    gui_container_add_eight(0x180001, 0x180002, 0x180003, 0x180008, 0x180009, 0x180006, 0x180007, 0x180004, 0x180005);
}
/* localdecomp:end func_L01_0048EEC8 */

/* localdecomp:start func_L01_0048F390 */
extern s16 disc_read_state[];
extern u8 *hero_pad_0048F390;
extern void map_screen_update_map(void);
extern void gui_screen_set_stopped(void *);
/* Update callback of the map screen: refreshes the map, then leaves on Start, Select or Triangle
   when `disc_read_state` is zero (probably no disc read pending), or goes to the mission screen on
   Square. */
void map_screen_input_update(void *screen) {
    func_L01_0047EC88();
    map_screen_update_map();
    if ((*(s32 *)(hero_pad_0048F390 + 0x1C4) & 0xD10) && disc_read_state[0] == 0) {
        gui_screen_set_next(pause_menu_exit_screen());
        gui_screen_set_stopped(screen);
        return;
    }
    if (*(s32 *)(hero_pad_0048F390 + 0x1C4) & 0x80) {
        gui_screen_set_next((void *)mission_screen_get());
        gui_screen_set_stopped(screen);
    }
}
/* localdecomp:end func_L01_0048F390 */
