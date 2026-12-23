#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of `mp_profiles_resume_callback` (src/levels/39_multiplayer_menu/L39_00688460.c) */
extern s32 func_003E3988(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E3D08(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003DFCA8(s32);
extern s32 func_003E30C8(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_l01_element_set_alignment(s32, s32, s32);

/* localdecomp:start func_L39_00685D10 */
typedef struct {
    s32 off;
    s32 len;
} MpDiscDirectoryEntry;
typedef struct {
    u8 pad0[0x4954];
    s32 base;
    MpDiscDirectoryEntry e[1];
} MpDiscDirectory;
extern MpDiscDirectory mp_disc_directory_level_us;
extern s32 mp_menu_frame_elements_us[];
extern s32 mp_menu_frame_container_id_us;
__asm__(".extern D_L39_002474DC, 16");
extern s32 mp_menu_image_load_address_us;
__asm__(".extern D_L39_00247680, 16");
extern u8 mp_menu_hint_line_format_us[];
extern s32 mp_menu_status_line_text_us;
__asm__(".extern D_L39_0024D8B0, 32");
extern s32 D_001DBC4C_sda_00685D10;
extern f32 D_001DC2EC_sda;
__asm__(".extern D_001DC2EC_sda, 4");
extern f32 D_001DC2F4_sda;
__asm__(".extern D_001DC2F4_sda, 4");
extern f32 D_001DC2F8_sda;
__asm__(".extern D_001DC2F8_sda, 4");
extern f32 D_001DC30C_sda_00685D10;
__asm__(".extern D_001DC30C_sda_00685D10, 4");
extern f32 D_001DC310_sda_00685D10;
__asm__(".extern D_001DC310_sda_00685D10, 4");
extern f32 D_001DC314_sda_00685D10;
__asm__(".extern D_001DC314_sda_00685D10, 4");
extern f32 D_001DC318_sda_00685D10;
__asm__(".extern D_001DC318_sda_00685D10, 4");
extern f32 D_001DC31C_sda_00685D10;
__asm__(".extern D_001DC31C_sda_00685D10, 4");
extern f32 D_001DC320_sda_00685D10;
__asm__(".extern D_001DC320_sda_00685D10, 4");
extern s32 mp_menu_row_id_next(void);
extern s32 func_003E3BD0(s32, s32, f32, f32, f32, f32, s32);
extern s32 func_003E3250(s32, s32, s32);
extern s32 rand_int_mp_us(s32, s32);
extern s32 func_0039D668(s32, s32, s32);
extern s32 func_003AEDF8(s32);
extern void image_unpacker_set_source_mp(s32, s32, s32);
extern s32 func_003E31A8(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 func_003E3A80(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_0037DF98(s32);
extern void func_003DFE10(s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_colour(s32, s32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 func_003E3330(s32, f32, f32);
extern void mp_menu_frame_reset(s32);
extern s32 func_00120048(u8 *, u8 *, ...);

void mp_menu_frame_elements_create(void) {
    s32 i;
    s32 j;
    s32 s;

    mp_menu_frame_elements_us[4] = mp_menu_row_id_next();
    func_003E3BD0(mp_menu_frame_elements_us[4], 0, 0.5f, 0.5f, 1.999f, 1.0f, 0);
    func_003E3250(mp_menu_frame_elements_us[4], 1, 10);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[4]);
    mp_menu_frame_elements_us[5] = mp_menu_row_id_next();
    func_003E3BD0(mp_menu_frame_elements_us[5], 0, 0.5f, 0.5f, 1.999f, 1.0f, 0);
    func_003E3250(mp_menu_frame_elements_us[5], 1, 10);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[5]);
    s = mp_disc_directory_level_us.e[rand_int_mp_us(0x41, 0x46)].off + mp_disc_directory_level_us.base;
    func_0039D668(mp_menu_image_load_address_us, s, mp_disc_directory_level_us.e[rand_int_mp_us(0x41, 0x46)].len);
    image_unpacker_set_source_mp(func_003AEDF8(0), mp_menu_image_load_address_us, 0);
    func_003E31A8(mp_menu_frame_elements_us[4], func_003AEDF8(0));
    func_003E31A8(mp_menu_frame_elements_us[5], func_003AEDF8(0));
    gui_element_set_sprite(mp_menu_frame_elements_us[4], 1);
    gui_element_set_sprite(mp_menu_frame_elements_us[5], 1);

    mp_menu_frame_elements_us[0xB] = mp_menu_row_id_next();
    func_003E3BD0(mp_menu_frame_elements_us[0xB], 0x331465B7, 0.5f, 0.5f, D_001DC314_sda_00685D10, D_001DC318_sda_00685D10, 0);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[0xB]);
    mp_menu_frame_elements_us[0] = mp_menu_row_id_next();
    func_003E3988(mp_menu_frame_elements_us[0], 0x3D, 0x332299DE, D_001DC31C_sda_00685D10, D_001DC320_sda_00685D10, 1.0f, 1.0f, 0.62f);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[0]);
    mp_menu_frame_elements_us[1] = mp_menu_row_id_next();
    func_003E3988(mp_menu_frame_elements_us[1], 0x3E, 0x332299DE, 0.5f, 0.5f, 1.0f, 1.0f, 0.62f);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[1]);
    mp_menu_frame_elements_us[2] = mp_menu_row_id_next();
    func_003E3988(mp_menu_frame_elements_us[2], 0x3F, 0x331465B7, 0.5f, 0.5f, 1.0f, 1.0f, 0.62f);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[2]);
    mp_menu_frame_elements_us[3] = mp_menu_row_id_next();
    func_003E3988(mp_menu_frame_elements_us[3], 0x40, 0x802299DE, 0.5f, 0.5f, 1.0f, 1.0f, 0.62f);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[3]);
    mp_menu_frame_elements_us[8] = mp_menu_row_id_next();
    func_003E3988(mp_menu_frame_elements_us[8], 0x35, 0x331465B7, D_001DC31C_sda_00685D10, D_001DC320_sda_00685D10, 1.0f, 1.0f, D_001DC2EC_sda);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[8]);
    mp_menu_frame_elements_us[9] = mp_menu_row_id_next();
    func_003E3988(mp_menu_frame_elements_us[9], 0x36, 0x802299DE, D_001DC31C_sda_00685D10, D_001DC320_sda_00685D10, 1.0f, 1.0f, D_001DC2EC_sda);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[9]);
    mp_menu_frame_elements_us[6] = mp_menu_row_id_next();
    func_003E3988(mp_menu_frame_elements_us[6], 0x33, 0x332299DE, D_001DC31C_sda_00685D10, D_001DC320_sda_00685D10, 1.0f, 1.0f, D_001DC2EC_sda);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[6]);
    mp_menu_frame_elements_us[7] = mp_menu_row_id_next();
    func_003E3988(mp_menu_frame_elements_us[7], 0x34, 0x332299DE, D_001DC31C_sda_00685D10, D_001DC320_sda_00685D10, 1.0f, 1.0f, D_001DC2EC_sda);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[7]);
    mp_menu_frame_elements_us[0xA] = mp_menu_row_id_next();
    func_003E3D08(mp_menu_frame_elements_us[0xA], 0x332299DE, D_001DC31C_sda_00685D10, D_001DC320_sda_00685D10, D_001DC314_sda_00685D10, D_001DC318_sda_00685D10, D_001DC2F4_sda, D_001DC2F8_sda);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[0xA]);
    mp_menu_frame_elements_us[0x92] = mp_menu_row_id_next();
    func_003E3988(mp_menu_frame_elements_us[0x92], 0x66, 0x332299DE, 0.5f, 0.5f, 0.5f, 0.5f, 0.0f);
    gui_element_set_flags(mp_menu_frame_elements_us[0x92], 1, 0);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[0x92]);
    mp_menu_frame_elements_us[0x93] = mp_menu_row_id_next();
    func_003E3988(mp_menu_frame_elements_us[0x93], 0x68, 0x332299DE, 0.5f, 0.5f, 0.5f, 0.5f, 0.0f);
    gui_element_set_flags(mp_menu_frame_elements_us[0x93], 1, 0);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[0x93]);
    for (i = 0; i < 4; i++) {
        mp_menu_frame_elements_us[0x94 + i] = mp_menu_row_id_next();
        func_003E3988(mp_menu_frame_elements_us[0x94 + i], 0x69, 0x332299DE, 0.5f, 0.5f, 0.5f, 0.5f, 0.0f);
        gui_element_set_flags(mp_menu_frame_elements_us[0x94 + i], 1, 0);
        func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[0x94 + i]);
    }

    mp_menu_frame_elements_us[0x15] = mp_menu_row_id_next();
    func_003E3988(mp_menu_frame_elements_us[0x15], 0x80, 0x332299DE, 0.5f, 0.5f, 1.0f, 1.0f, 0.5f);
    gui_element_set_flags(mp_menu_frame_elements_us[0x15], 1, 0);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[0x15]);
    mp_menu_frame_elements_us[0x16] = mp_menu_row_id_next();
    func_003E3988(mp_menu_frame_elements_us[0x16], 0x80, 0x332299DE, 0.5f, 0.5f, 1.0f, -1.0f, 0.5f);
    gui_element_set_flags(mp_menu_frame_elements_us[0x16], 1, 0);
    func_003E30C8(D_001DBC4C_sda_00685D10, mp_menu_frame_elements_us[0x16]);
    mp_menu_frame_elements_us[0xC] = mp_menu_row_id_next();
    func_003E3A80(mp_menu_frame_elements_us[0xC], func_0037DF98(0xFFF), 0x8066CCFF, 0.5f, 0.07f, 1.2f, 1.2f);
    gui_element_set_flags(mp_menu_frame_elements_us[0xC], 0x40, 1);
    func_003E30C8(D_001DBC4C_sda_00685D10, mp_menu_frame_elements_us[0xC]);
    mp_menu_frame_elements_us[0xD] = mp_menu_row_id_next();
    func_003E3A80(mp_menu_frame_elements_us[0xD], func_0037DF98(0x218), 0x8066CCFF, D_001DC310_sda_00685D10, 0.93f, 1.0f, 1.0f);
    gui_element_set_flags(mp_menu_frame_elements_us[0xD], 0x40, 1);
    gui_l01_element_set_alignment(mp_menu_frame_elements_us[0xD], 3, 3);
    func_003E30C8(D_001DBC4C_sda_00685D10, mp_menu_frame_elements_us[0xD]);
    mp_menu_frame_elements_us[0xE] = mp_menu_row_id_next();
    func_003E3A80(mp_menu_frame_elements_us[0xE], func_0037DF98(0xCD5), 0x8066CCFF, D_001DC30C_sda_00685D10, 0.93f, 1.0f, 1.0f);
    gui_element_set_flags(mp_menu_frame_elements_us[0xE], 0x40, 1);
    gui_l01_element_set_alignment(mp_menu_frame_elements_us[0xE], 3, 3);
    func_003E30C8(D_001DBC4C_sda_00685D10, mp_menu_frame_elements_us[0xE]);
    mp_menu_frame_elements_us[0xF] = mp_menu_row_id_next();
    func_003E3A80(mp_menu_frame_elements_us[0xF], func_0037DF98(0xCD5), 0x8066CCFF, 0.5f, 0.93f, 1.0f, 1.0f);
    gui_element_set_flags(mp_menu_frame_elements_us[0xF], 0x40, 1);
    func_003E30C8(D_001DBC4C_sda_00685D10, mp_menu_frame_elements_us[0xF]);
    mp_menu_frame_elements_us[0x10] = mp_menu_row_id_next();
    func_003DFE10(mp_menu_frame_elements_us[0x10]);
    func_00120048((u8 *)&mp_menu_status_line_text_us, mp_menu_hint_line_format_us, func_0037DF98(0xF69));
    gui_element_set_position(mp_menu_frame_elements_us[0x10], 0.5f, 0.85f);
    gui_l01_element_set_alignment(mp_menu_frame_elements_us[0x10], 3, 3);
    gui_element_set_flags(mp_menu_frame_elements_us[0x10], 0x40, 1);
    gui_element_set_colour(mp_menu_frame_elements_us[0x10], 0x80CCCCCC);
    gui_text_set_shrink_to_fit(mp_menu_frame_elements_us[0x10], 1);
    func_003E3330(mp_menu_frame_elements_us[0x10], 0.8f, 0.0f);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[0x10]);
    mp_menu_frame_elements_us[0x12] = mp_menu_row_id_next();
    func_003E3BD0(mp_menu_frame_elements_us[0x12], 0x80000000, 0.5f, 0.93f, 0.5f, 0.055f, 0);
    gui_element_set_flags(mp_menu_frame_elements_us[0x12], 1, 0);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[0x12]);
    mp_menu_frame_elements_us[0x13] = mp_menu_row_id_next();
    func_003E3D08(mp_menu_frame_elements_us[0x13], 0x332299DE, 0.5f, 0.93f, 0.5f, 0.055f, 0.004f, 0.005f);
    gui_element_set_flags(mp_menu_frame_elements_us[0x13], 1, 0);
    func_003E30C8(D_001DBC4C_sda_00685D10, mp_menu_frame_elements_us[0x13]);
    mp_menu_frame_elements_us[0x11] = mp_menu_row_id_next();
    func_003E3A80(mp_menu_frame_elements_us[0x11], func_0037DF98(0xFE4), 0x8066CCFF, 0.5f, 0.93f, 0.6f, 1.0f);
    gui_element_set_flags(mp_menu_frame_elements_us[0x11], 0x40, 1);
    gui_element_set_flags(mp_menu_frame_elements_us[0x11], 1, 0);
    func_003E30C8(D_001DBC4C_sda_00685D10, mp_menu_frame_elements_us[0x11]);
    mp_menu_frame_elements_us[0x14] = mp_menu_row_id_next();
    func_003DFCA8(mp_menu_frame_elements_us[0x14]);
    gui_element_set_flags(mp_menu_frame_elements_us[0x14], 1, 0);
    gui_l01_element_set_alignment(mp_menu_frame_elements_us[0x14], 3, 3);
    func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[0x14]);
    for (i = 0; i < 75; i++) {
        mp_menu_frame_elements_us[0x17 + i] = mp_menu_row_id_next();
        func_003DFCA8(mp_menu_frame_elements_us[0x17 + i]);
        gui_element_set_flags(mp_menu_frame_elements_us[0x17 + i], 1, 0);
        gui_l01_element_set_alignment(mp_menu_frame_elements_us[0x17 + i], 3, 3);
        func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[0x17 + i]);
    }
    for (i = 0; i < 8; i++) {
        mp_menu_frame_elements_us[0x62 + i] = mp_menu_row_id_next();
        func_003E3D08(mp_menu_frame_elements_us[0x62 + i], 0x332299DE, 0.5f, 0.5f, 0.5f, 0.5f, 0.05f, 0.05f);
        gui_element_set_flags(mp_menu_frame_elements_us[0x62 + i], 1, 1);
        func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[0x62 + i]);
    }
    for (i = 0; i < 40; i++) {
        mp_menu_frame_elements_us[0x6A + i] = mp_menu_row_id_next();
        func_003DFCA8(mp_menu_frame_elements_us[0x6A + i]);
        gui_element_set_flags(mp_menu_frame_elements_us[0x6A + i], 1, 0);
        gui_l01_element_set_alignment(mp_menu_frame_elements_us[0x6A + i], 3, 3);
        func_003E30C8(mp_menu_frame_container_id_us, mp_menu_frame_elements_us[0x6A + i]);
    }
    for (j = 0x98; j < 0x9E; j++) {
        mp_menu_frame_elements_us[j] = 0;
    }
    mp_menu_frame_reset(0);
}
/* localdecomp:end func_L39_00685D10 */
