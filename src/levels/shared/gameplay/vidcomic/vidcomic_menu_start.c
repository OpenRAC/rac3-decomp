#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_menu_start.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L01_00495088 */
extern u8 D_L01_001D90D4;
extern f32 D_L01_001D90B8;
extern s32 D_L01_001D9134;
extern s32 D_L01_001D9120[] __attribute__((section(".sdata")));
extern f32 D_L01_001D90F0[] __attribute__((section(".sdata")));
extern f32 D_L01_001D9108[] __attribute__((section(".sdata")));
extern f32 D_L01_001D90E8;
extern f32 D_L01_001D90EC;
extern f32 D_L01_001D9030;
extern f32 D_L01_001D9034;
extern s32 vidcomic_menu_image_buffer;
extern f32 D_L01_001D90D8;
extern f32 D_L01_001D90DC;
extern f32 D_L01_001D90E0;
extern f32 D_L01_001D90E4;
extern f32 D_L01_001D9038;
extern f32 D_L01_001D903C;
extern f32 D_L01_001D9040;
extern f32 D_L01_001D9044;
extern f32 D_L01_001D9048;
extern f32 D_L01_001D904C;
extern f32 D_L01_001D9050;
extern f32 D_L01_001D9054;
extern f32 D_L01_001D9068;
extern f32 D_L01_001D906C;
extern f32 D_L01_001D9070;
extern f32 D_L01_001D9074;
extern f32 D_L01_001D9078;
extern f32 D_L01_001D907C;
extern f32 D_L01_001D9080;
extern f32 D_L01_001D9084;
extern f32 D_L01_001D9088;
extern f32 D_L01_001D908C;
extern f32 D_L01_001D9090;
extern f32 D_L01_001D9094;
extern f32 D_L01_001D9098;
extern f32 D_L01_001D909C;
extern f32 D_L01_001D90A0;
extern f32 D_L01_001D90A4;
extern f32 D_L01_001D90A8;
extern f32 D_L01_001D90AC;
extern f32 D_L01_001D90B0;
extern f32 D_L01_001D90B4;
extern s32 vidcomic_menu_selection;
__asm__(".extern D_L01_001D90D4, 1");
__asm__(".extern D_L01_001D90B8, 4");
__asm__(".extern D_L01_001D9134, 4");
__asm__(".extern D_L01_001D90E8, 4");
__asm__(".extern D_L01_001D90EC, 4");
__asm__(".extern D_L01_001D9030, 4");
__asm__(".extern D_L01_001D9034, 4");
__asm__(".extern D_L01_001D902C, 4");
__asm__(".extern D_L01_001D90D8, 4");
__asm__(".extern D_L01_001D90DC, 4");
__asm__(".extern D_L01_001D90E0, 4");
__asm__(".extern D_L01_001D90E4, 4");
__asm__(".extern D_L01_001D9038, 4");
__asm__(".extern D_L01_001D903C, 4");
__asm__(".extern D_L01_001D9040, 4");
__asm__(".extern D_L01_001D9044, 4");
__asm__(".extern D_L01_001D9048, 4");
__asm__(".extern D_L01_001D904C, 4");
__asm__(".extern D_L01_001D9050, 4");
__asm__(".extern D_L01_001D9054, 4");
__asm__(".extern D_L01_001D9068, 4");
__asm__(".extern D_L01_001D906C, 4");
__asm__(".extern D_L01_001D9070, 4");
__asm__(".extern D_L01_001D9074, 4");
__asm__(".extern D_L01_001D9078, 4");
__asm__(".extern D_L01_001D907C, 4");
__asm__(".extern D_L01_001D9080, 4");
__asm__(".extern D_L01_001D9084, 4");
__asm__(".extern D_L01_001D9088, 4");
__asm__(".extern D_L01_001D908C, 4");
__asm__(".extern D_L01_001D9090, 4");
__asm__(".extern D_L01_001D9094, 4");
__asm__(".extern D_L01_001D9098, 4");
__asm__(".extern D_L01_001D909C, 4");
__asm__(".extern D_L01_001D90A0, 4");
__asm__(".extern D_L01_001D90A4, 4");
__asm__(".extern D_L01_001D90A8, 4");
__asm__(".extern D_L01_001D90AC, 4");
__asm__(".extern D_L01_001D90B0, 4");
__asm__(".extern D_L01_001D90B4, 4");
__asm__(".extern D_L01_001D9028, 4");
__asm__(".extern D_L01_001D9120, 8");
__asm__(".extern D_L01_001D90F0, 8");
__asm__(".extern D_L01_001D9108, 8");
extern u8 vidcomic_issue_0_available;
__asm__(".extern D_001D554E, 16");
extern u8 vidcomic_issue_1_available;
__asm__(".extern D_001D554F, 16");
extern u8 vidcomic_issue_2_available;
__asm__(".extern D_001D5550, 16");
extern u8 vidcomic_issue_3_available;
__asm__(".extern D_001D5551, 16");
extern u8 vidcomic_issue_4_available;
__asm__(".extern D_001D5552, 16");
extern u8 vidcomic_issue_5_available;
__asm__(".extern D_001D5553, 16");
extern u8 story_flags[];
extern struct DiscToc disc_toc;
extern char vidcomic_menu_footer_text[];
extern char vidcomic_menu_footer_format[];

/* Start callback of the five-entry selection screen with best times (probably the vid-comic
   menu): builds the frame, five framed pictures from class 0x18E2's table, the preview and text
   lines, and preselects the first entry that is available but not yet marked in `story_flags`
   +0x54. */
void vidcomic_menu_start(void) {
    extern s32 (**class_vtable_get_kind0(s32, s32))(s32);
    extern s32 text_get(s32);
    extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32);
    extern void gui_l01_container_create(s32);
    extern s32 gui_container_add(s32, s32);
    extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
    extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
    extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
    extern void gui_sprite_set_image_loader_by_id(s32, void *);
    extern s32 gui_element_set_font(s32, s32);
    extern s32 gui_element_set_flags(s32, s32, s32);
    extern void gui_element_set_flags_level(s32, s32, s32);
    extern void gui_sprite_set_image_and_param(s32, s32, s32);
    extern void gui_element_set_sprite(s32, s32);
    extern s32 buffer_pool_take(s32);
    extern void image_loader_configure(void *, s32, s32, s32, void *);
    extern void libc_sprintf(char *, char *, s32, s32);
    extern s32 mem_set(void *, s32, s32);
    s32 (**methods)(s32);
    s32 i;
    s32 picture_id;
    s32 outline_id;
    s32 inner_id;
    s32 picture;
    s32 text;
    s32 buffer;
    f32 picture_x;
    u8 available[6];
    u8 visited[6];
    u8 visited_bits;
    u8 *available_ptr;
    char *footer_text;
    char *footer_format;
    u8 *visited_ptr;

    methods = class_vtable_get_kind0(0x18E2, 0xC);
    i = 0;
    D_L01_001D90D4 = 0;
    text = text_get(0x14EC);
    gui_frame_build(0xD, 0x110000, 0x110001, 0x110002, 0x110003, 0x110004, 0x110005, 0x110007,
                  D_L01_001D90B8, 0x110006, text, 0x110008, ASIA_OR(0x1FE1, 0x124), 0x110009, 0xCD5);
    gui_l01_container_create(0x11000B);
    gui_container_add(0x110000, 0x11000B);
    gui_l01_container_create(0x11001C);
    gui_container_add(0x110000, 0x11001C);
    available_ptr = available;
    visited_ptr = visited;
    picture_x = 0.21f;
    do {
        picture_id = 0x110011;
        picture_id += i;
        gui_sprite_create(picture_id, D_L01_001D9134, 0, 0.15f, picture_x, 0.112f, 0.135f);
        picture = methods[1](i);
        gui_element_set_flags(picture_id, 1, picture);
        gui_container_add(0x11000B, picture_id);
        outline_id = 0x11000C + i;
        gui_outline_create(outline_id, 0x332299DE, 0.15f, picture_x, 0.112f, 0.135f, 0.004f, 0.005f);
        gui_container_add(0x11000B, outline_id);
        inner_id = 0x11001D + i;
        gui_sprite_create(inner_id, D_L01_001D9120[i], 0, D_L01_001D90F0[i] + 0.15f, picture_x + D_L01_001D9108[i],
                      0.112f - D_L01_001D90E8 * 2.0f, 0.135f - D_L01_001D90EC * 2.0f);
        gui_sprite_set_image_and_param(inner_id, 0xED58, i);
        picture = methods[1](i);
        i++;
        gui_element_set_flags(inner_id, 1, picture);
        gui_element_set_flags(inner_id, 0x40, 1);
        gui_container_add(0x11001C, inner_id);
        picture_x += 0.145f;
    } while (i < 5);
    gui_outline_create(0x110016, 0x332299DE, 0.56f, D_L01_001D9030, 0.69f, D_L01_001D9034, 0.004f, 0.005f);
    gui_container_add(0x11000B, 0x110016);
    i = 0;
    buffer = buffer_pool_take(0);
    vidcomic_menu_image_buffer = buffer;
    gui_sprite_create(0x110022, 0x80808080, 0, D_L01_001D90D8 + 0.56f, D_L01_001D9030 + D_L01_001D90DC,
                  0.69f - D_L01_001D90E0 * 2.0f, D_L01_001D9034 - D_L01_001D90E4 * 2.0f);
    gui_container_add(0x11001C, 0x110022);
    gui_outline_create(0x110017, 0x332299DE, 0.56f, D_L01_001D9038, 0.69f, D_L01_001D903C, 0.004f, 0.005f);
    gui_container_add(0x11000B, 0x110017);
    picture_x = D_L01_001D9040;
    do {
        picture_id = 0x110018 + i;
        gui_sprite_create(picture_id, 0x331465B7, 0, 0.56f, picture_x, 0.66f, 0.005f);
        i++;
        gui_container_add(0x11000B, picture_id);
        picture_x += D_L01_001D9044;
    } while (i < 4);
    footer_text = vidcomic_menu_footer_text;
    footer_format = vidcomic_menu_footer_format;
    text = text_get(0xC6E);
    gui_text_create(0x110023, text, 0x8066CCFF, D_L01_001D9048, D_L01_001D904C, D_L01_001D9050,
                  D_L01_001D9054);
    gui_element_set_font(0x110023, 1);
    gui_container_add(0x11001C, 0x110023);
    text = text_get(0x14F7);
    gui_text_create(0x11002C, text, 0x8066CCFF, D_L01_001D9048, D_L01_001D9070, D_L01_001D9074,
                  D_L01_001D9078);
    gui_container_add(0x11001C, 0x11002C);
    text = text_get(0x14EF);
    gui_text_create(0x110024, text, 0x8066CCFF, D_L01_001D9068, D_L01_001D9070, D_L01_001D9074,
                  D_L01_001D9078);
    gui_container_add(0x11001C, 0x110024);
    gui_element_set_flags_level(0x110024, 1, 3);
    text = text_get(0x14EF);
    gui_text_create(0x110025, text, 0x8066CCFF, D_L01_001D906C, D_L01_001D9070, D_L01_001D9074,
                  D_L01_001D9078);
    gui_container_add(0x11001C, 0x110025);
    gui_element_set_flags_level(0x110025, 2, 3);
    text = text_get(0x14ED);
    gui_text_create(0x110026, text, 0x8066CCFF, D_L01_001D907C, D_L01_001D9084, D_L01_001D9088,
                  D_L01_001D908C);
    gui_container_add(0x11001C, 0x110026);
    gui_element_set_flags_level(0x110026, 1, 3);
    text = text_get(0x14ED);
    gui_text_create(0x110027, text, 0x8066CCFF, D_L01_001D9080, D_L01_001D9084, D_L01_001D9088,
                  D_L01_001D908C);
    gui_container_add(0x11001C, 0x110027);
    gui_element_set_flags_level(0x110027, 2, 3);
    text = text_get(0x14EE);
    gui_text_create(0x110028, text, 0x8066CCFF, D_L01_001D9090, D_L01_001D9098, D_L01_001D909C,
                  D_L01_001D90A0);
    gui_container_add(0x11001C, 0x110028);
    gui_element_set_flags_level(0x110028, 1, 3);
    text = text_get(0x14F0);
    gui_text_create(0x110029, text, 0x8066CCFF, D_L01_001D9094, D_L01_001D9098, D_L01_001D909C,
                  D_L01_001D90A0);
    gui_container_add(0x11001C, 0x110029);
    gui_element_set_flags_level(0x110029, 2, 3);
    text = text_get(0x186A);
    gui_text_create(0x11002A, text, 0x8066CCFF, D_L01_001D90A4, D_L01_001D90AC, D_L01_001D90B0,
                  D_L01_001D90B4);
    gui_container_add(0x11001C, 0x11002A);
    gui_element_set_flags_level(0x11002A, 1, 3);
    text = text_get(0x14F0);
    gui_text_create(0x11002B, text, 0x8066CCFF, D_L01_001D90A8, D_L01_001D90AC, D_L01_001D90B0,
                  D_L01_001D90B4);
    gui_container_add(0x11001C, 0x11002B);
    gui_element_set_flags_level(0x11002B, 2, 3);
    text = text_get(0xE73);
    libc_sprintf(footer_text, footer_format, 0x13, text);
    gui_text_create(0x11002D, (s32)footer_text, 0x8066CCFF, 0.5f, 0.93f, 1.0f, 1.0f);
    gui_element_set_flags_level(0x11002D, 3, 3);
    gui_container_add(0x11001C, 0x11002D);
    mem_set(available_ptr, 0, 6);
    mem_set(visited_ptr, 0, 6);
    visited_bits = story_flags[0x54];
    available[0] = vidcomic_issue_0_available;
    available[1] = vidcomic_issue_1_available;
    available[2] = vidcomic_issue_2_available;
    available[3] = vidcomic_issue_3_available;
    available[4] = vidcomic_issue_4_available;
    available[5] = vidcomic_issue_5_available;
    visited[0] = visited_bits & 1;
    visited[1] = visited_bits & 2;
    visited[2] = visited_bits & 4;
    visited[3] = visited_bits & 8;
    visited[4] = visited_bits & 0x10;
    visited[5] = visited_bits & 0x20;
    vidcomic_menu_selection = -1;
    if (available[1] && !visited[1]) vidcomic_menu_selection = 0;
    else if (available[3] && !visited[3]) vidcomic_menu_selection = 1;
    else if (available[4] && !visited[4]) vidcomic_menu_selection = 2;
    else if (available[2] && !visited[2]) vidcomic_menu_selection = 3;
    else if (available[5] && !visited[5]) vidcomic_menu_selection = 4;
    else vidcomic_menu_selection = 0;
    buffer = (vidcomic_menu_image_buffer + 0xF) & 0xFFFFFFF0;
    image_loader_configure(image_loader_get(0), buffer, 0, disc_toc.base_sector, disc_toc.unk_73A8);
    gui_sprite_set_image_loader_by_id(0x110022, image_loader_get(0));
    gui_element_set_sprite(0x110022, vidcomic_menu_selection + 1);
}
/* localdecomp:end func_L01_00495088 */
