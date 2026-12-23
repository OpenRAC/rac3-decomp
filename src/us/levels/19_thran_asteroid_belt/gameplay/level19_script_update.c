#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_003D90B0 (src/levels/19_thran_asteroid_belt/L19_003D90B0.c): the timer
 * values at 60 Hz (0x1C20, 0x439, 0xA8C) and `play_time_ticks_us` read unscaled (PAL's (n * 5 + 2) / 6 is gone).
 * The loops read the entity's state once into `st` and q[-1] as `*(s16 *)(q - 1)`: with PAL's forms
 * gcse has four more insns, a 207-bucket table instead of 205, and the hoisted high halves of
 * `hero_position_us` and `item_owned_us` swap $s5 and $s6. */
/* localdecomp:start func_L19_003D6BB0 */
typedef struct { u8 p0[0x24]; s32 x24; u8 p1[0x48 - 0x28]; s16 x48; u8 p2[0x4E - 0x4A]; s16 x4E; u8 p3[0x6C - 0x50]; s32 x6C; u8 p4[0x76 - 0x70]; s16 x76; u8 p5[0x94 - 0x78]; s32 x94; s16 x98; u8 p6[0x9E - 0x9A]; s16 x9E; } SoundStreamState;
typedef struct { u8 p0[0x7D4]; u16 x7D4; u8 p1[2]; u32 x7D8; u32 x7DC; } HelpSlotsThran;
typedef struct { u8 p0[0x1F]; u8 x1F; u8 p1[0x10]; } ItemOwnedTable;
extern SoundStreamState sound_stream_state_us;
extern HelpSlotsThran help_slots_us;
extern ItemOwnedTable item_owned_us;
extern u8 hero_position_us[];
extern u8 progress_flags_us[];
extern s32 level_current_us;
extern s32 play_time_ticks_us;
extern s32 D_L19_001D66D0_003D6BB0;
extern s32 game_mode_thran_us;
__asm__(".extern D_L19_001DED64, 4");
extern s32 D_L19_001DED64;
extern s32 moby_group_total_thran_us;
extern s32 D_L19_00235640_003D6BB0[];
extern s32 D_L19_001F2380_003D6BB0[];
extern u8 *cuboid_array_thran_us;
extern u8 *moby_array_base_thran_us;
extern u16 *moby_groups_thran_us[];
extern void level_chunk_load(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void ship_sequence_skip(void);
extern s32 game_mode_in_cutscene(void);
extern void fe_func_003A1930(s32, s32, s32);
extern void fe_func_003A2B68(s32, s32);
extern s32 fe_func_003A1798(void);
extern s32 fe_func_00382380(void *, s32, s32);
extern s32 help_show(s32, s32);
extern s32 fe_func_0038CAD0(void *);
extern void progress_flag_set(s32);

void level19_script_update_us(u8 *obj) {
    u8 *p = *(u8 **)(obj + 0x68);
    u16 *q;
    HelpSlotsThran *w;
    s32 v;
    s32 n;
    u32 m;

    if (obj[0x20] == 0) {
        obj[0x20] = 1;
        obj[0x30] = 0xFF;
        obj[0x95] = 0;
        D_L19_001DED64 = 0;
        *(s16 *)(obj + 0x96) = 0x1C20;
        if ((progress_flags_us[*(s32 *)(p + 0x24) + level_current_us * 16] & 0x80) &&
            !(progress_flags_us[*(s32 *)(p + 0x28) + level_current_us * 16] & 0x80) && D_L19_00235640_003D6BB0[0] == 0) {
            level_chunk_load(1, 0);
            hero_teleport(cuboid_array_thran_us + *(s32 *)(p + 0x2C) * 0x80 + 0x30, cuboid_array_thran_us + *(s32 *)(p + 0x2C) * 0x80 + 0x70, 0, 1);
        }
    }
    if ((progress_flags_us[*(s32 *)(p + 0x24) + level_current_us * 16] & 0x80) &&
        !(progress_flags_us[*(s32 *)(p + 0x28) + level_current_us * 16] & 0x80) &&
        (game_mode_thran_us == 6 || D_L19_001D66D0_003D6BB0 == 6))
        ship_sequence_skip();
    if (game_mode_in_cutscene() == 0 && game_mode_thran_us != 6) {
        if (D_L19_001F2380_003D6BB0[0] == 0) {
            if (sound_stream_state_us.x48 != 0) {
                sound_stream_state_us.x4E = 5;
                fe_func_003A1930(0, 0, 0x400);
            }
        } else if (D_L19_001F2380_003D6BB0[0] == 1) {
            s32 id = *(s32 *)(p + 0x20);
            D_L19_001DED64 = 0;
            if (sound_stream_state_us.x48 != id) {
                sound_stream_state_us.x4E = 5;
                fe_func_003A1930(*(s32 *)(p + 0x20), 0, 0x400);
            }
        }
    }
    if (obj[0x95] == 0 && sound_stream_state_us.x6C == 0 && sound_stream_state_us.x24 == -1 && sound_stream_state_us.x94 == 0) {
        if (!(progress_flags_us[*(s32 *)(p + 0x8) + level_current_us * 16] & 0x80) && *(s32 *)(p + 0x0) != -1) {
            q = moby_groups_thran_us[*(s32 *)(p + 0x0)];
            while ((*(s32 *)(p + 0x0) & 0xFF) != 0xFF && *(s32 *)(p + 0x0) <= moby_group_total_thran_us && q != 0 &&
                   (*(s16 *)(q - 1) >= 0 || q == moby_groups_thran_us[*(s32 *)(p + 0x0)])) {
                u8 *e = moby_array_base_thran_us + ((*q & 0x7FFF) << 8);
                u8 st;
                if (e == 0)
                    break;
                st = e[0x20];
                if (st != 0xFE)
                    if (st != 0xFD)
                        if (*(s16 *)(e + 0xAA) == 0x1C13 && (st == 3 || e[0x95] == 5 || e[0x95] == 6)) {
                            fe_func_003A2B68((*(s32 *)(p + 0x10) & 0x3FFF) + 0x7D0, 0);
                            obj[0x95] = 1;
                            *(s32 *)(p + 0x0) = -1;
                        }
                q++;
            }
        }
        if (!(progress_flags_us[*(s32 *)(p + 0xC) + level_current_us * 16] & 0x80) && *(s32 *)(p + 0x4) != -1) {
            q = moby_groups_thran_us[*(s32 *)(p + 0x4)];
            while ((*(s32 *)(p + 0x4) & 0xFF) != 0xFF && *(s32 *)(p + 0x4) <= moby_group_total_thran_us && q != 0 &&
                   (*(s16 *)(q - 1) >= 0 || q == moby_groups_thran_us[*(s32 *)(p + 0x4)])) {
                u8 *e = moby_array_base_thran_us + ((*q & 0x7FFF) << 8);
                u8 st;
                if (e == 0)
                    break;
                st = e[0x20];
                if (st != 0xFE)
                    if (st != 0xFD)
                        if (*(s16 *)(e + 0xAA) == 0x1C13 && (st == 3 || e[0x95] == 5 || e[0x95] == 6)) {
                            fe_func_003A2B68((*(s32 *)(p + 0x10) & 0x3FFF) + 0x7D0, 0);
                            obj[0x95] = 1;
                            *(s32 *)(p + 0x4) = -1;
                        }
                q++;
            }
        }
    } else if (obj[0x95] == 1 && sound_stream_state_us.x76 == 0 && sound_stream_state_us.x9E == 3 && sound_stream_state_us.x98 < 0x1B58) {
        fe_func_003A1798();
        obj[0x95] = 0;
    }
    if (D_L19_001DED64 != 0 && sound_stream_state_us.x76 == 0 && sound_stream_state_us.x9E == 3 && sound_stream_state_us.x98 < 0x1B58) {
        if (fe_func_003A1798() != 0)
            D_L19_001DED64 = 0;
    }
    if (fe_func_00382380(hero_position_us, *(s32 *)(p + 0x14), 0)) {
        w = &help_slots_us;
        if (w->x7D4 != 0) {
            n = play_time_ticks_us;
            m = w->x7D8;
            if ((u32)(n - m) >= 0x439 || m == 0)
                help_show(0xD00, 0xA7);
            else if (m < n)
                w->x7D8 = n;
        } else {
            w->x7D4 = w->x7D4 + 1;
            n = play_time_ticks_us;
            if (w->x7D8 < n)
                w->x7D8 = n;
            w->x7DC = w->x7DC | (1 << level_current_us) | 0x80000000;
        }
    }
    if (item_owned_us.x1F != 0 && !(progress_flags_us[obj[0xB0] + level_current_us * 16] & 0x80)) {
        if (fe_func_00382380(hero_position_us, *(s32 *)(p + 0x18), 0)) {
            v = *(u16 *)(obj + 0x96);
            if (fe_func_0038CAD0(&v) && help_show(0x186D, 0x15D))
                v = 0xA8C;
            *(u16 *)(obj + 0x96) = v;
        }
        if (fe_func_00382380(hero_position_us, *(s32 *)(p + 0x1C), 0))
            progress_flag_set(obj[0xB0]);
    }
}
/* localdecomp:end func_L19_003D6BB0 */
