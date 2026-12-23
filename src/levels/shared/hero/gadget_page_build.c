#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/gadget_page_build.h"

typedef struct {
    int f0;
    char pad[64];
} S_002EA318;
typedef struct {
    s32 idx;
    u8 pad[0x40];
} S_482AE0;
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
    u8 pad0[56];
    u16 x38;
    u8 pad3A[182];
} Entry_00483CD8;
typedef struct Obj_484598 Obj_484598;
typedef struct {
    u8 pad[12];
    void (*fn)(Obj_484598 *);
} Vt_484598;
struct Obj_484598 {
    u8 pad[4];
    Vt_484598 *vt;
};
typedef struct { u8 pad[0x38]; u16 h38; u8 pad3A[0xF0 - 0x3A]; } E_4848A8;
typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[0x82];
    u16 x8A;
    u8 pad8C[0x64];
} E_4858E8;
typedef struct {
    u8 pad[56];
    u16 unk38;
    u8 pad2[182];
} VendorPricedRow;
typedef struct {
    u8 pad0[56];
    u16 f56;
    u8 pad58[182];
} Entry_00485FF8;
typedef struct {
    s32 id;
    u8 flag;
    u8 pad[0xAB];
} GalaxyMapEntry;
typedef struct {
    s32 obj;
    u8 pad[81];
    char name[91];
} Slot_00487740;
typedef struct ImageLoaderObject ImageLoaderObject;
typedef struct {
    u8 pad[12];
    void (*fn)(ImageLoaderObject *self);
} ImageLoaderVtable;
struct ImageLoaderObject {
    s32 pad;
    ImageLoaderVtable *vtbl;
};

/* declared by functions of L01_004838A0.c, which this file was cut from */
extern Obj *image_loader_get(s32);

/* localdecomp:start func_L01_00486B58 */
extern s32 D_L01_001D86D8, D_L01_001D86DC, D_L01_001D86E0, D_L01_001D86E4;
typedef struct { u8 pad0[0x4954]; s32 f4954; } GadgetPageDiscToc;
extern GadgetPageDiscToc disc_toc;
extern f32 gadget_page_grid_x, gadget_page_grid_y, gadget_page_cell_spacing_x, gadget_page_cell_spacing_y;
extern f32 D_L01_001D8740, D_L01_001D8744, D_L01_001D8748, D_L01_001D874C;
extern f32 D_L01_001D8750, D_L01_001D8754, D_L01_001D8758, D_L01_001D875C;
extern f32 gadget_page_cell_width, gadget_page_cell_height, gadget_page_outline_width, gadget_page_outline_height;
__asm__(".extern D_L01_001D86D8, 4");
__asm__(".extern D_L01_001D86DC, 4");
__asm__(".extern D_L01_001D86E0, 4");
__asm__(".extern D_L01_001D86E4, 4");
__asm__(".extern D_L01_001D86C8, 4");
__asm__(".extern D_L01_001D86CC, 4");
__asm__(".extern D_L01_001D86D0, 4");
__asm__(".extern D_L01_001D86D4, 4");
__asm__(".extern D_L01_001D8740, 4");
__asm__(".extern D_L01_001D8744, 4");
__asm__(".extern D_L01_001D8748, 4");
__asm__(".extern D_L01_001D874C, 4");
__asm__(".extern D_L01_001D8750, 4");
__asm__(".extern D_L01_001D8754, 4");
__asm__(".extern D_L01_001D8758, 4");
__asm__(".extern D_L01_001D875C, 4");
__asm__(".extern D_L01_001D8760, 4");
__asm__(".extern D_L01_001D8764, 4");
__asm__(".extern D_L01_001D8768, 4");
__asm__(".extern D_L01_001D876C, 4");
extern u8 gadget_page_name_text[], gadget_page_description_text[];
extern void *buffer_pool_take(s32);
extern void func_L01_00486A38(s32, f32 *, f32 *);
extern Obj *image_loader_get(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
extern s32 text_get(s32);
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_container_add_two(s32, s32, s32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_container_create(s32);
extern s32 gui_outline_create(s32, u32, f32, f32, f32, f32, f32, f32);
extern void gui_sprite_create(s32, u32, f32, f32, f32, f32, s32);
extern s32 gui_text_box_create(s32, void *, u32, f32, f32, f32, f32, f32);
extern s32 gui_element_set_shadow_enabled(s32, s32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern s32 gui_container_add_five(s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_four(s32, s32, s32, s32, s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, void *);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id(s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern void gadget_page_icons_refresh(void);
extern void gui_textbox_set_options(s32, s32, s32, s32, s32, s32);
extern void gui_textbox_set_scroll_timing(s32, s32, s32, f32);
extern void gui_textbox_restart(s32);

static __inline__ s32 slot_offset_00486B58(s32 i, s32 j, f32 *off) {
    s32 ok = 0;
    *off = 0.0f;
    if (j <= 0 || i < 4) {
        if (j > 0) *off = gadget_page_cell_spacing_x * 0.5f;
        ok = 1;
    }
    return ok;
}

/* Builds the pause menu's gadget page (probably): sets up its image loaders, then creates the
   title, button prompts, description panel, preview images and the two rows of five and four
   item cells. */
void gadget_page_build(void) {
    f32 title_scale = 1.0f, frame_width = 0.0f;
    s32 i, j, cell;
    f32 row_offset;
    s32 box_id, frame_id, highlight_id;
    D_L01_001D86D8 = (s32)buffer_pool_take(0);
    D_L01_001D86E0 = (s32)buffer_pool_take(0);
    D_L01_001D86DC = D_L01_001D86D8 + 0x9600;
    D_L01_001D86E4 = D_L01_001D86E0 + 0x9600;
    func_L01_00486A38(0x103, &title_scale, &frame_width);
    image_loader_configure(image_loader_get(0), D_L01_001D86D8, D_L01_001D86DC, disc_toc.f4954, (s32)&disc_toc + 0x6478);
    image_loader_configure(image_loader_get(1), D_L01_001D86E0, D_L01_001D86E4, disc_toc.f4954, (s32)&disc_toc + 0x5800);
    gadget_page_name_text[0] = 0;
    gadget_page_description_text[0] = 0;
    gui_frame_build(0x10, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005, 0xD0008,
        text_get(0x103), 0xD0006, 0x124, 0xD0007, 0xCD5, frame_width);
    gui_text_create(0xD0009, text_get(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font(0xD0009, 1);
    gui_text_create(0xD000A, text_get(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font(0xD000A, 1);
    gui_container_add_two(0xD000B, 0xD0009, 0xD000A);
    gui_element_set_size(0xD0005, title_scale, title_scale);
    gui_container_create(0xF0001);
    gui_container_create(0xF000E);
    gui_container_create(0xF001A);
    gui_container_create(0xF0009);
    gui_container_create(0xF0025);
    gui_container_create(0xF0003);
    gui_outline_create(0xF0004, 0x332299DE, 0.332655f, 0.372141f, 0.48969f, 0.468423f, gadget_page_outline_width, gadget_page_outline_height);
    gui_sprite_create(0xF0005, 0x332299DE, 0.332655f, 0.210096f, 0.466855f, 0.004917f, 0);
    gui_sprite_create(0xF0006, 0x332299DE, 0.332655f, 0.578772f, 0.466855f, 0.004917f, 0);
    gui_text_box_create(0xF0008, gadget_page_description_text, 0x8066CCFF, 0.336166f, 0.388667f, 0.460996f, 0.3115f, 1.0f);
    gui_text_create(0xF0007, (s32)gadget_page_name_text, 0x8066CCFF, 0.328167f, 0.179251f, 1.0f, 1.0f);
    gui_element_set_shadow_enabled(0xF0007, 1);
    gui_element_set_shadow_enabled(0xF0008, 1);
    gui_text_set_shrink_to_fit(0xF0007, 1);
    gui_text_set_fit(0xF0007, 0.460996f, 0.0f);
    gui_element_set_font(0xF0008, 1);
    gui_container_add_five(0xF0003, 0xF0004, 0xF0005, 0xF0006, 0xF0008, 0xF0007);
    gui_outline_create(0xF000A, 0x332299DE, D_L01_001D8740, D_L01_001D8744, D_L01_001D8748, D_L01_001D874C, gadget_page_outline_width, gadget_page_outline_height);
    gui_outline_create(0xF000C, 0x332299DE, D_L01_001D8750, D_L01_001D8754, D_L01_001D8758, D_L01_001D875C, gadget_page_outline_width, gadget_page_outline_height);
    gui_sprite_create(0xF000B, 0x80808080, D_L01_001D8740 + 0.00048825f, D_L01_001D8744 + 0.002404f,
        (D_L01_001D8748 - gadget_page_outline_width * 2.0f) + 0.0009765f, D_L01_001D874C - gadget_page_outline_height * 2.0f, 0);
    gui_sprite_create(0xF000D, 0x80808080, D_L01_001D8750 + 0.000244125f, D_L01_001D8754 + 0.001202f,
        (D_L01_001D8758 - gadget_page_outline_width * 2.0f) + 0.00048825f, (D_L01_001D875C - gadget_page_outline_height * 2.0f) + 0.002404f, 0);
    gui_container_add_four(0xF0003, 0xF000A, 0xF000C, 0xF000B, 0xF000D);
    gui_sprite_set_image_loader_by_id(0xF000B, image_loader_get(0));
    gui_sprite_set_image_loader_by_id(0xF000D, image_loader_get(1));
    gui_element_set_visible(0xF000B, 0);
    gui_sprite_set_fade_frames_by_id(0xF000B, 1, 8);
    gui_element_set_visible(0xF000D, 0);
    gui_sprite_set_fade_frames_by_id(0xF000D, 1, 8);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 2; j++) {
            if (slot_offset_00486B58(i, j, &row_offset)) {
                cell = i + j * 5;
                box_id = cell + 0xF000F;
                gui_outline_create(box_id, 0x332299DE, (gadget_page_grid_x + row_offset) + (f32)i * gadget_page_cell_spacing_x,
                    gadget_page_grid_y + (f32)j * gadget_page_cell_spacing_y, gadget_page_cell_width, gadget_page_cell_height, gadget_page_outline_width, gadget_page_outline_height);
                frame_id = cell + 0xF001B;
                gui_sprite_create(frame_id, 0x8066CCFF, (gadget_page_grid_x + row_offset) + (f32)i * gadget_page_cell_spacing_x,
                    gadget_page_grid_y + (f32)j * gadget_page_cell_spacing_y, gadget_page_cell_width - gadget_page_outline_width * 6.0f, gadget_page_cell_height - gadget_page_outline_width * 8.0f, 0);
                highlight_id = cell + 0xF0026;
                gui_sprite_create(highlight_id, 0x192299DE, (gadget_page_grid_x + row_offset) + (f32)i * gadget_page_cell_spacing_x,
                    gadget_page_grid_y + (f32)j * gadget_page_cell_spacing_y, gadget_page_cell_width - gadget_page_outline_width * 2.0f, gadget_page_cell_height - gadget_page_outline_height * 2.0f, 0);
                gui_container_add(0xF001A, frame_id);
                gui_container_add(0xF000E, box_id);
                gui_container_add(0xF0025, highlight_id);
                gui_element_set_visible(highlight_id, 0);
            }
        }
    }
    gui_sprite_create(0xF0019, 0x332299DE, 0.333237f, gadget_page_grid_y + gadget_page_cell_spacing_y * 0.5f, 0.487357f, 0.0055f, 0);
    gui_outline_create(0xF0002, 0x332299DE, gadget_page_grid_x, gadget_page_grid_y, gadget_page_cell_width, gadget_page_cell_height, gadget_page_outline_width, gadget_page_outline_height);
    gui_container_add_two(0xF000E, 0xF0019, 0xF0002);
    gui_container_add_five(0xF0001, 0xF0025, 0xF000E, 0xF001A, 0xF0009, 0xF0003);
    gui_slot_assign(19, 0xF0001);
    gadget_page_icons_refresh();
    gui_textbox_set_options(0xF0008, 1, 1, 1, 0, 0);
    gui_textbox_set_scroll_timing(0xF0008, 120, 0, 0.0005f);
    gui_element_set_font(0xF0007, 1);
    gui_textbox_restart(0xF0008);
}
/* localdecomp:end func_L01_00486B58 */
