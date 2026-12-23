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
extern f32 detail_screen_outline_thickness_x;
extern f32 detail_screen_outline_thickness_y;
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern void detail_screen_text_pair_create(s32 a, s32 b);

/* localdecomp:start func_L01_004973B0 */
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern f32 detail_screen_outline_thickness_x;
__asm__(".extern D_L01_001D91B0, 4");
extern f32 detail_screen_outline_thickness_y;
__asm__(".extern D_L01_001D91B4, 4");

/* Creates an outline with two empty texts stacked above and below its center. */
void detail_screen_text_pair_create(s32 parent_id, s32 rect) {
    f32 *area = (f32 *)rect;
    f32 offset_y = area[3] * 0.25f;

    gui_text_create(0x470019, 0, 0x8066CCFF, area[0], area[1] - offset_y, 0.85f, 0.85f);
    gui_element_set_flags(0x470019, 0x40, 1);
    gui_text_create(0x47001A, 0, 0x8066CCFF, area[0], area[1] + offset_y, 0.85f, 0.85f);
    gui_element_set_flags(0x47001A, 0x40, 1);
    gui_outline_create(0x470018, 0x332299DE, area[0], area[1], area[2], area[3], detail_screen_outline_thickness_x * 0.001953125f, detail_screen_outline_thickness_y / 416.0f);
    gui_container_add_three(parent_id, 0x470018, 0x470019, 0x47001A);
}
/* localdecomp:end func_L01_004973B0 */
