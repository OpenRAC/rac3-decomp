#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct { int a, b, c; } T;

/* declared by functions of L39_0067A788.c, which this file was cut from */
extern void func_L39_00595628(u8 *, u8 *);


/* localdecomp:start func_L39_0067A458 */
/* best: 201 diff with file flags; 25 diff with --mode S --as ps2as. File flags put 0.7f/0.4f etc. in a $gp literal pool where retail builds them inline with lui/ori (li.s), so it looks like a flags question. Under mode S/ps2as the rest differs only in $v0 vs $v1 choice (retail never uses $v0 after the func_0037DF98 call: its result is stored to 0x18($sp) later), the slti/bnez register in loop 2, and sb to `mp_menu_transition_pending_us` via $at vs $v0 at the end. */
__asm__(".extern D_001DB154_sda, 4");
__asm__(".extern D_001DB158_sda, 4");
__asm__(".extern D_001DB134_sda, 4");
extern void mp_image_buffers_init(void);
extern void func_0038DA28(s32, s32, s32);
extern char *func_0037DF98(s32);
extern s32 mp_screen_frame_create(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, f32);
extern s32 gui_l01_container_create(s32);
extern void mp_net_status_tables_set(unsigned int);
extern s32 func_003E30C8(s32, s32);
extern s32 func_003DFE10(s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_element_set_text(s32 id, s32 v);
extern s32 func_003E3DF0_0067A458(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E2DE0(s32, s32);
extern s32 func_003E3BD0(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 func_003E3D08(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003DFCA8(s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 func_003E3988(s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 mp_menu_language_index_us[];
extern u8 mp_text_list_rows_us[];
extern u8 mp_net_message_box_text_us[];
extern u8 mp_menu_transition_pending_us;
extern f32 D_001DB154_sda __attribute__((section(".sdata")));
extern f32 D_001DB158_sda __attribute__((section(".sdata")));
extern s32 D_001DB134_sda __attribute__((section(".sdata")));

void mp_text_list_scene_setup_us(void) {
    s32 i;
    u8 *p;

    mp_image_buffers_init();
    func_0038DA28(0, 0, 0);
    mp_screen_frame_create(0, 0x450001, 0x450002, 0x450003, 0x450000, 0x450004, 0x450005, 0x450006,
                      0x450007, 0x450008, 0x450009, func_0037DF98(0x1000), 0x45000A, 0x124,
                      0x45000B, 0x177, 9.0f);
    gui_l01_container_create(0x45000D);
    mp_net_status_tables_set(mp_menu_language_index_us[0]);
    func_003E30C8(0x450000, 0x45000D);
    p = mp_text_list_rows_us;
    for (i = 0x45000E; i <= 0x45001C; i++) {
        func_003DFE10(i);
        func_003E30C8(0x45000D, i);
        gui_l01_element_set_alignment(i, 1, 3);
        gui_element_set_flags(i, 1, 0);
        *p = 0;
        gui_element_set_text(i, (s32)p);
        p += 0x100;
    }
    gui_l01_container_create(0x45001D);
    func_003E3DF0_0067A458(0x45001E, 0, 0x80FFFFFF, 0.5f, 0.5f, 0.7f, 0.4f, 1.0f);
    func_003E30C8(0x45001D, 0x45001E);
    func_003E2DE0(1, 0x45001D);
    gui_element_set_text(0x45001E, (s32)mp_net_message_box_text_us);
    func_003E3BD0(0x45000C, 0x80808080, 0, 0.5f, 0.5f, D_001DB154_sda, D_001DB158_sda);
    gui_element_set_sprite(0x45000C, 0xED5C);
    func_003E30C8(0x450000, 0x45000C);
    gui_l01_container_create(0x450026);
    func_003E30C8(0x450000, 0x450026);
    gui_element_set_flags(0x450026, 1, 0);
    func_003E3D08(0x45001F, 0x332299DE, 0.5f, 0.5f, 0.82f, 0.5f, 0.004f, 0.005f);
    gui_element_set_flags(0x45001F, 1, 1);
    func_003E30C8(0x450026, 0x45001F);
    for (i = 0; i < 3; i++) {
        func_003DFCA8(i + 0x450020);
        gui_element_set_flags(i + 0x450020, 1, 1);
        gui_l01_element_set_alignment(i + 0x450020, 3, 3);
        gui_element_set_position(i + 0x450020, 0.5f, 0.5f);
        gui_element_set_size(i + 0x450020, 0.8f, 0.004f);
        gui_element_set_colour(i + 0x450020, 0x332299DE);
        func_003E30C8(0x450026, i + 0x450020);
    }
    func_003E3988(0x450024, 0x80, 0x332299DE, 0.5f, 0.5f, 1.0f, 1.0f, 0.5f);
    gui_element_set_flags(0x450024, 1, 1);
    func_003E30C8(0x450026, 0x450024);
    func_003E3988(0x450025, 0x80, 0x332299DE, 0.5f, 0.5f, 1.0f, -1.0f, 0.5f);
    gui_element_set_flags(0x450025, 1, 1);
    func_003E30C8(0x450026, 0x450025);
    func_003DFCA8(0x450023);
    gui_element_set_flags(0x450023, 1, 1);
    gui_l01_element_set_alignment(0x450023, 3, 3);
    func_003E30C8(0x450026, 0x450023);
    mp_menu_transition_pending_us = 0;
    D_001DB134_sda = 1;
}
/* localdecomp:end func_L39_0067A458 */
