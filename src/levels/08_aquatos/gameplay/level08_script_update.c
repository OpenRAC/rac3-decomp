#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l08_001e1d40.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L08_00313F20 */
extern s32 game_mode_current_aquatos_us;
extern f32 camera_position[];
extern s32 D_L08_001DBB3C;
extern u8 D_001D5587[] __attribute__((section(".sdata")));
extern u8 D_001D5579;
extern s32 level_current;
extern s32 level_change_source_level;
extern u8 progress_flags[][16];
extern u8 item_owned[];
extern u8 story_flags[];
extern u8 hero_position[];
extern s32 help_slot_88_levels[];
extern s32 help_slot_53_levels[];
extern s32 help_slot_140_levels[];
extern u16 D_001A7C94[];
extern s32 frame_counter;
typedef struct { u8 p0[0x30]; u8 f30[0x40]; u8 p70[0x10]; } AquatosCuboid;
extern AquatosCuboid *cuboids;
extern u8 *moby_array;
extern void ship_sequence_skip(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void help_show(s32, s32);
extern s32 point_in_cuboid(void *, s32, s32);

/* Update for an Aquatos level controller: on the first frame restores state from saved flags,
   then shows one-time help messages when the hero enters certain cuboids and sets a hero value
   to 346 or 349 by area. */
void level08_script_update(u8 *moby) {
    s32 *pvars;
    u8 *flags;
    u8 *flags_again;
    u8 *hero_pos;
    s32 m, m2, m3;

    pvars = *(s32 **)(moby + 0x68);
    if (game_mode_current_aquatos_us == 0 && camera_position[2] > 423.0f) {
        D_L08_001DBB3C = 1;
    }
    if (moby[0x20] == 0) {
        if (D_001D5587[5] != 0) {
            if ((progress_flags[level_current][pvars[0x11]] & 0x80) == 0) {
                ship_sequence_skip();
                hero_teleport(cuboids[pvars[0x10]].f30, cuboids[pvars[0x10]].p70, 0, 1);
            }
        }
        moby[0x30] = 0xFF;
        moby[0x20] = 1;
        if (item_owned[0x21] != 0) {
            flags = story_flags;
            if (flags[0x74] == 0) {
                m = help_slot_88_levels[0] & (1 << level_current);
                if (m == 0) {
                    help_show(0xC94, 0x58);
                }
                flags[0x74] = 1;
            }
        }
        if (D_001D5587[5] != 0) {
            u8 *source = cuboids[pvars[0x13]].f30;
            u8 *dest = moby_array + (pvars[0x12] << 8) + 0x10;
            *(u128_t *)dest = *(u128_t *)source;
        }
        if (D_001D5579 != 0) {
            hero_teleport(cuboids[pvars[0x14]].f30, cuboids[pvars[0x14]].p70, 0, 1);
        }
    }
    if (frame_counter < 200) {
        if ((D_001D5587[5] != 0 && (progress_flags[level_current][pvars[0x11]] & 0x80) == 0) || level_change_source_level == 0x1C) {
            ship_sequence_skip();
        }
    }
    *(u16 *)(moby + 0x96) += 1;
    if (point_in_cuboid(hero_position, pvars[0x15], 0) != 0) {
        if ((u32)(*(s32 *)(hero_position + 0x254C) - 0x11) < 2 && D_001A7C94[0] == 0) {
            m2 = help_slot_53_levels[0] & (1 << level_current);
            if (m2 == 0) {
                help_show(0xB92, 0x35);
            }
        }
    }
    if (point_in_cuboid(hero_position, pvars[0x16], 0) != 0) {
        m3 = help_slot_140_levels[0] & (1 << level_current);
        if (m3 == 0) {
            help_show(0xCE3, 0x8C);
        }
    }
    if (item_owned[0x21] != 0) {
        flags_again = story_flags;
        if (flags_again[0x74] == 0) {
            m = help_slot_88_levels[0] & (1 << level_current);
            if (m == 0) {
                help_show(0xC94, 0x58);
            }
            flags_again[0x74] = 1;
        }
    }
    hero_pos = hero_position;
    if (point_in_cuboid(hero_pos, pvars[0xE], 0) != 0) {
        *(f32 *)(hero_pos + 0x2D0) = 346.0f;
    }
    if (point_in_cuboid(hero_pos, pvars[0xF], 0) != 0) {
        *(f32 *)(hero_pos + 0x2D0) = 349.0f;
    }
}
/* localdecomp:end func_L08_00313F20 */
