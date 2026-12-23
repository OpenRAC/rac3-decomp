#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct Obj_4917A0 Obj_4917A0;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj_4917A0 *);
} Vt_4917A0;
struct Obj_4917A0 {
    s32 pad;
    Vt_4917A0 *vt;
};
typedef struct S_492AF0 S_492AF0;
typedef struct { u8 pad[0xC]; void (*fC)(S_492AF0 *); } V_492AF0;
struct S_492AF0 { s32 f0; V_492AF0 *vt; };
typedef struct Obj_492EE8 Obj_492EE8;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj_492EE8 *);
} Vt_492EE8;
struct Obj_492EE8 {
    s32 pad;
    Vt_492EE8 *vt;
};

/* declared by functions of L01_00494F98.c, which this file was cut from */
extern void detail_screen_heading_create(s32 a, s32 b);

/* localdecomp:start func_L01_00496F78 */
extern f32 detail_screen_heading_divider_offset_y;
extern f32 detail_screen_heading_divider_height;
extern f32 detail_screen_heading_divider_inset_x;
__asm__(".extern D_L01_001D91E4, 4");
__asm__(".extern D_L01_001D91E8, 4");
__asm__(".extern D_L01_001D91EC, 4");
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_container_add_two(s32, s32, s32);

/* Creates the heading text, shrunk to fit the width, with a divider sprite below it, and adds
   both to the parent. */
void detail_screen_heading_create(s32 parent_id, s32 rect) {
    f32 *area = (f32 *)rect;

    gui_text_create(0x47000F, 0, 0x8066CCFF, area[0], area[1], 1.0f, 1.0f);
    gui_element_set_flags(0x47000F, 0x40, 1);
    gui_element_set_font(0x47000F, 1);
    gui_text_set_shrink_to_fit(0x47000F, 1);
    gui_text_set_fit(0x47000F, area[2] * 0.9f, 0.0f);
    gui_sprite_create(0x470010, 0x202299DE, 0, area[0], area[1] + area[3] + detail_screen_heading_divider_offset_y, area[2] - detail_screen_heading_divider_inset_x * 0.001953125f, detail_screen_heading_divider_height);
    gui_container_add_two(parent_id, 0x47000F, 0x470010);
}
/* localdecomp:end func_L01_00496F78 */
