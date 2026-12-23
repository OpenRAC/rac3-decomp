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
typedef struct { s32 a, b, c, d; } GuiRect;
extern void detail_screen_frame_and_content_create(s32, GuiRect *);

/* localdecomp:start func_L01_00496B60 */
extern void gui_frame_build_default_footer(s32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 text_get(s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern void gui_container_add(s32, s32);
extern void detail_screen_content_layout(s32 a0, s32 a1);
extern void gui_layout_child(void *, s32, s32, s32, s32, s32, f32, f32);
extern f32 detail_screen_frame_angle;
__asm__(".extern D_L01_001D91D0, 4");
extern f32 detail_screen_content_width_frac;
__asm__(".extern D_L01_001D91C8, 4");
extern f32 detail_screen_content_height_frac;
__asm__(".extern D_L01_001D91CC, 4");

/* Builds the standard frame and footer under root 0x470001, then lays out the screen's content
   below container a0 inside rect. */
void detail_screen_frame_and_content_create(s32 container_id, GuiRect *rect) {
    gui_frame_build_default_footer(0xD, detail_screen_frame_angle, 0x470001, 0x470002, 0x470003, 0x470004, 0x470005, 0x470006,
                      0x470007, 0xD0008, 0, 0x470008, 0x470009);
    gui_text_create(0x47000A, text_get(0xC96), 0x8066CCFF, 0.5f, 0.93f, 1.0f, 1.0f);
    gui_element_set_flags(0x47000A, 0x40, 1);
    gui_container_add(0x470001, 0x47000A);
    gui_layout_child(detail_screen_content_layout, container_id, (s32)rect, 1, 1, 1, detail_screen_content_width_frac, detail_screen_content_height_frac);
}
/* localdecomp:end func_L01_00496B60 */
