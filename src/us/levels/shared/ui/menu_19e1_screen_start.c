#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/globals_save.h"
#include "structs/ui_types.h"

/* NTSC-U version of `func_L01_004948E8`: the last call passes 0xA, not 8. */
/* localdecomp:start func_L01_004910F0 */
extern void popup_reset_us(void);
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 (*isA)(void *, s32);
} VT_004910F0;
typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ VT_004910F0 *vt;
    /* 0x0C */ u8 padC[0x44];
    /* 0x50 */ void *unk_50;
} O_004910F0;
extern f32 D_L01_001D9000_004910F0;
__asm__(".extern D_L01_001D9000_004910F0, 4");
extern f32 D_L01_001D9010_004910F0;
__asm__(".extern D_L01_001D9010_004910F0, 4");
extern f32 D_L01_001D9020_004910F0;
__asm__(".extern D_L01_001D9020_004910F0, 4");
extern f32 D_L01_001D9040_004910F0;
__asm__(".extern D_L01_001D9040_004910F0, 4");
extern f32 D_L01_001D9050_004910F0;
__asm__(".extern D_L01_001D9050_004910F0, 4");
extern f32 D_L01_001D9004_004910F0;
extern f32 D_L01_001D900C_004910F0;
extern f32 D_L01_001D9014_004910F0;
extern f32 D_L01_001D9018_004910F0;
extern f32 D_L01_001D901C_004910F0;
extern f32 D_L01_001D9024_004910F0;
extern f32 D_L01_001D9028_004910F0;
extern f32 D_L01_001D902C_004910F0;
extern f32 D_L01_001D9044_004910F0;
extern f32 D_L01_001D9048_004910F0;
extern f32 D_L01_001D904C_004910F0;
extern f32 D_L01_001D9030_004910F0[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D9030_004910F0, 8");
extern s32 D_L01_001D8FC0_004910F0;
__asm__(".extern D_L01_001D8FC0_004910F0, 4");
extern s32 D_L01_001D8FC4_004910F0;
__asm__(".extern D_L01_001D8FC4_004910F0, 4");
extern s32 D_L01_001DC1F0_004910F0;
__asm__(".extern D_L01_001DC1F0_004910F0, 4");
extern struct DiscToc disc_toc_us;
extern CardScreenRecheckGuiManager D_L01_001E1660_004910F0[];
extern s32 text_get_us(s32);
extern void func_L01_00494880_004910F0(s32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_text_create_us(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L01_00512AB0_004910F0(s32, s32, s32);
extern s32 gui_container_add_us(s32, s32);
extern void func_L01_00514D50_004910F0(s32);
extern s32 gui_model_create_us(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_text_set_fit_us(s32, f32, f32);
extern s32 func_L01_00514020_004910F0(s32, s32);
extern s32 gui_container_add_two_us(s32, s32, s32);
extern s32 gui_sprite_create_us(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_text_box_create_us(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_element_set_font_us(s32, s32);
extern void func_L01_00513C08_004910F0(s32, s32, s32, s32, s32, s32);
extern void func_L01_00513DC8_004910F0(s32, s32, s32, f32);
extern void func_L01_00490DC0_004910F0(s32, f32 *);
extern s32 gui_slot_assign_us(s32, s32);
extern void func_L01_00490F50_004910F0(void);
extern s32 buffer_pool_take_us(s32);
extern s32 buffer_pool_size_us(s32);
extern void *image_loader_get_us(s32);
extern s32 image_loader_configure_us(void *, s32, s32, s32, s32);
extern void *gui_manager_init_us();
extern s32 gui_manager_current_page_us(void *);
extern s32 gui_page_find_element_us();
extern s32 gui_sprite_set_fade_frames_by_id_us(s32, s32, s32);

/* Start callback of the class 0x19E1 screen: builds its frame, title, model view, name texts,
   scrolling description box, picture and footer row, fills the list and gives the picture half of
   a pooled buffer to load into. */
void menu_19e1_screen_start_us(void)
{
    s32 buf;
    s32 size;
    void *base;
    CardScreenRecheckGuiManager *q;
    O_004910F0 *o;

    func_L01_00494880_004910F0(0xD, 8.5f, 0x1A0000, 0x1A0001, 0x1A0002, 0x1A0003, 0x1A0004, 0x1A0005,
                      0x1A0006, 0xD0008, text_get_us(0x15E1), 0x1A0007, 0x1A0008);
    gui_text_create_us(0x1A0009, text_get_us(0xC96), 0x8066CCFF, 0.5f, 0.93f, 1.0f, 1.0f);
    func_L01_00512AB0_004910F0(0x1A0009, 0x40, 1);
    gui_container_add_us(0x1A0000, 0x1A0009);
    func_L01_00514D50_004910F0(0x1A000A);
    func_L01_00514D50_004910F0(0x1A000B);
    gui_model_create_us(0x1A000D, 0x3B, 0x332299DE, D_L01_001D9040_004910F0, D_L01_001D9044_004910F0, D_L01_001D9048_004910F0,
                  D_L01_001D904C_004910F0, 0.0f);
    gui_container_add_us(0x1A000B, 0x1A000D);
    gui_container_add_us(0x1A000A, 0x1A000B);
    gui_text_create_us(0x1A000F, 0, 0x8066CCFF, D_L01_001D9000_004910F0, D_L01_001D9004_004910F0 - D_L01_001D900C_004910F0 * 0.25f,
                  1.0f, 1.0f);
    func_L01_00512AB0_004910F0(0x1A000F, 0x40, 1);
    gui_text_create_us(0x1A0010, 0, 0x8066CCFF, D_L01_001D9000_004910F0, D_L01_001D9004_004910F0 + D_L01_001D900C_004910F0 * 0.25f,
                  1.0f, 1.0f);
    func_L01_00512AB0_004910F0(0x1A0010, 0x40, 1);
    gui_text_set_fit_us(0x1A0010, 0.39f, 0.6f);
    func_L01_00514020_004910F0(0x1A0010, 1);
    gui_container_add_two_us(0x1A000A, 0x1A000F, 0x1A0010);
    gui_sprite_create_us(0x1A0012, 0x332299DE, 0, D_L01_001D9010_004910F0, D_L01_001D9050_004910F0,
                  D_L01_001D9018_004910F0 + 0.0234375f, 0.006667f);
    gui_text_box_create_us(0x1A0011, 0, 0x8066CCFF, D_L01_001D9010_004910F0, D_L01_001D9014_004910F0, D_L01_001D9018_004910F0,
                  D_L01_001D901C_004910F0, 1.0f);
    gui_element_set_font_us(0x1A0011, 1);
    func_L01_00513C08_004910F0(0x1A0011, 1, 1, 0, 0, 1);
    func_L01_00513DC8_004910F0(0x1A0011, 0x28, 0, 0.0005f);
    func_L01_00512AB0_004910F0(0x1A0011, 0x40, 1);
    gui_container_add_two_us(0x1A000A, 0x1A0012, 0x1A0011);
    gui_sprite_create_us(0x1A0014, 0x80808080, 0, D_L01_001D9020_004910F0, D_L01_001D9024_004910F0, D_L01_001D9028_004910F0,
                  D_L01_001D902C_004910F0);
    gui_container_add_us(0x1A000A, 0x1A0014);
    func_L01_00514D50_004910F0(0x1A0013);
    func_L01_00490DC0_004910F0(0x1A0013, D_L01_001D9030_004910F0);
    gui_container_add_us(0x1A000A, 0x1A0013);
    gui_slot_assign_us(0xE, 0x1A000A);
    func_L01_00490F50_004910F0();
    buf = buffer_pool_take_us(1);
    size = buffer_pool_size_us(buf);
    D_L01_001D8FC0_004910F0 = buf;
    D_L01_001D8FC4_004910F0 = (buf + size / 2 + 0xF) & 0xFFFFFFF0;
    image_loader_configure_us(image_loader_get_us(0), D_L01_001D8FC4_004910F0, D_L01_001D8FC0_004910F0,
                  disc_toc_us.base_sector, (s32)(&disc_toc_us.unk_64D8[928]));
    q = D_L01_001E1660_004910F0;
    if (q->unk_04 != 0) {
        base = q;
    } else {
        base = gui_manager_init_us(q);
    }
    o = (O_004910F0 *)gui_page_find_element_us(gui_manager_current_page_us(base), 0x1A0014);
    if (o == 0 || o->vt->isA(o, D_L01_001DC1F0_004910F0) == 0) {
        o = 0;
    }
    o->unk_50 = image_loader_get_us(0);
    gui_sprite_set_fade_frames_by_id_us(0x1A0014, 1, 0xA);
#ifdef VERSION_ASIA
    popup_reset_us();
#endif
}
/* localdecomp:end func_L01_004910F0 */
