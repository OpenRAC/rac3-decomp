#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"

/* localdecomp:start func_L19_003D90B0 */
typedef struct { u8 p0[0x24]; s32 x24; u8 p1[0x48 - 0x28]; s16 x48; u8 p2[0x4E - 0x4A]; s16 x4E; u8 p3[0x6C - 0x50]; s32 x6C; u8 p4[0x76 - 0x70]; s16 x76; u8 p5[0x94 - 0x78]; s32 x94; s16 x98; u8 p6[0x9E - 0x9A]; s16 x9E; } SoundStreamState;
typedef struct { u8 p0[0x7D4]; u16 x7D4; u8 p1[2]; u32 x7D8; u32 x7DC; } HelpSlotsThran;
typedef struct { u8 p0[0x1F]; u8 x1F; u8 p1[0x10]; } ItemOwnedTable;
extern SoundStreamState sound_stream_state;
extern HelpSlotsThran help_slots;
extern ItemOwnedTable item_owned;
extern u8 hero_position[];
extern u8 progress_flags[];
extern s32 level_current;
extern s32 play_time_ticks;
extern s32 game_mode_pending_thran;
extern s32 game_mode_thran;
__asm__(".extern D_L19_001DED24, 4");
extern s32 soldier_voice_line_active_thran;
extern s32 moby_group_total;
extern s32 D_L19_00235640[];
extern s32 D_L19_001F2380[];
extern u8 *cuboids;
extern u8 *moby_array;
extern u16 *moby_groups[];
extern void level_chunk_load(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void ship_sequence_skip(void);
extern s32 game_mode_in_cutscene(void);
extern void music_restart_track(s32, s32, s32);
extern void stream_voice_request(s32, s32);
extern s32 stream_voice_play_preloaded(void);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 help_show(s32, s32);
extern s32 timer_tick(void *);
extern void progress_flag_set(s32);

/* Update of the level's script controller. It picks the music track, plays a line once a member
   of either watched moby group is down, shows help messages when the hero enters their cuboids,
   repeats one of them on a timer, and may move the hero to a starting cuboid. */
void level19_script_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u16 *group_entry;
    HelpSlotsThran *help;
    s32 help_timer;
    s32 now;
    u32 last_shown;

    if (moby[0x20] == 0) {
        moby[0x20] = 1;
        moby[0x30] = 0xFF;
        moby[0x95] = 0;
        soldier_voice_line_active_thran = 0;
        *(s16 *)(moby + 0x96) = 0x1770;
        if ((progress_flags[*(s32 *)(pvars + 0x24) + level_current * 16] & 0x80) &&
            !(progress_flags[*(s32 *)(pvars + 0x28) + level_current * 16] & 0x80) && D_L19_00235640[0] == 0) {
            level_chunk_load(1, 0);
            hero_teleport(cuboids + *(s32 *)(pvars + 0x2C) * 0x80 + 0x30, cuboids + *(s32 *)(pvars + 0x2C) * 0x80 + 0x70, 0, 1);
        }
    }
    if ((progress_flags[*(s32 *)(pvars + 0x24) + level_current * 16] & 0x80) &&
        !(progress_flags[*(s32 *)(pvars + 0x28) + level_current * 16] & 0x80) &&
        (game_mode_thran == 6 || game_mode_pending_thran == 6))
        ship_sequence_skip();
    if (game_mode_in_cutscene() == 0 && game_mode_thran != 6) {
        if (D_L19_001F2380[0] == 0) {
            if (sound_stream_state.x48 != 0) {
                sound_stream_state.x4E = 5;
                music_restart_track(0, 0, 0x400);
            }
        } else if (D_L19_001F2380[0] == 1) {
            s32 id = *(s32 *)(pvars + 0x20);
            soldier_voice_line_active_thran = 0;
            if (sound_stream_state.x48 != id) {
                sound_stream_state.x4E = 5;
                music_restart_track(*(s32 *)(pvars + 0x20), 0, 0x400);
            }
        }
    }
    if (moby[0x95] == 0 && sound_stream_state.x6C == 0 && sound_stream_state.x24 == -1 && sound_stream_state.x94 == 0) {
        if (!(progress_flags[*(s32 *)(pvars + 0x8) + level_current * 16] & 0x80) && *(s32 *)(pvars + 0x0) != -1) {
            group_entry = moby_groups[*(s32 *)(pvars + 0x0)];
            while ((*(s32 *)(pvars + 0x0) & 0xFF) != 0xFF && *(s32 *)(pvars + 0x0) <= moby_group_total && group_entry != 0 &&
                   ((s16)group_entry[-1] >= 0 || group_entry == moby_groups[*(s32 *)(pvars + 0x0)])) {
                u8 *member = moby_array + ((*group_entry & 0x7FFF) << 8);
                if (member == 0)
                    break;
                if (member[0x20] != 0xFE)
                    if (member[0x20] != 0xFD)
                        if (*(s16 *)(member + 0xAA) == 0x1C13 && (member[0x20] == 3 || member[0x95] == 5 || member[0x95] == 6)) {
                            stream_voice_request((*(s32 *)(pvars + 0x10) & 0x3FFF) + 0x7D0, 0);
                            moby[0x95] = 1;
                            *(s32 *)(pvars + 0x0) = -1;
                        }
                group_entry++;
            }
        }
        if (!(progress_flags[*(s32 *)(pvars + 0xC) + level_current * 16] & 0x80) && *(s32 *)(pvars + 0x4) != -1) {
            group_entry = moby_groups[*(s32 *)(pvars + 0x4)];
            while ((*(s32 *)(pvars + 0x4) & 0xFF) != 0xFF && *(s32 *)(pvars + 0x4) <= moby_group_total && group_entry != 0 &&
                   ((s16)group_entry[-1] >= 0 || group_entry == moby_groups[*(s32 *)(pvars + 0x4)])) {
                u8 *member = moby_array + ((*group_entry & 0x7FFF) << 8);
                if (member == 0)
                    break;
                if (member[0x20] != 0xFE)
                    if (member[0x20] != 0xFD)
                        if (*(s16 *)(member + 0xAA) == 0x1C13 && (member[0x20] == 3 || member[0x95] == 5 || member[0x95] == 6)) {
                            stream_voice_request((*(s32 *)(pvars + 0x10) & 0x3FFF) + 0x7D0, 0);
                            moby[0x95] = 1;
                            *(s32 *)(pvars + 0x4) = -1;
                        }
                group_entry++;
            }
        }
    } else if (moby[0x95] == 1 && sound_stream_state.x76 == 0 && sound_stream_state.x9E == 3 && sound_stream_state.x98 < 0x1B58) {
        stream_voice_play_preloaded();
        moby[0x95] = 0;
    }
    if (soldier_voice_line_active_thran != 0 && sound_stream_state.x76 == 0 && sound_stream_state.x9E == 3 && sound_stream_state.x98 < 0x1B58) {
        if (stream_voice_play_preloaded() != 0)
            soldier_voice_line_active_thran = 0;
    }
    if (point_in_cuboid(hero_position, *(s32 *)(pvars + 0x14), 0)) {
        help = &help_slots;
        if (help->x7D4 != 0) {
            now = (play_time_ticks * 5 + 2) / 6;
            last_shown = help->x7D8;
            if ((u32)(now - last_shown) >= 0x385 || last_shown == 0)
                help_show(0xD00, 0xA7);
            else if (last_shown < now)
                help->x7D8 = now;
        } else {
            help->x7D4 = help->x7D4 + 1;
            now = (play_time_ticks * 5 + 2) / 6;
            if (help->x7D8 < now)
                help->x7D8 = now;
            help->x7DC = help->x7DC | (1 << level_current) | 0x80000000;
        }
    }
    if (item_owned.x1F != 0 && !(progress_flags[moby[0xB0] + level_current * 16] & 0x80)) {
        if (point_in_cuboid(hero_position, *(s32 *)(pvars + 0x18), 0)) {
            help_timer = *(u16 *)(moby + 0x96);
            if (timer_tick(&help_timer) && help_show(0x186D, 0x15D))
                help_timer = 0x8CA;
            *(u16 *)(moby + 0x96) = help_timer;
        }
        if (point_in_cuboid(hero_position, *(s32 *)(pvars + 0x1C), 0))
            progress_flag_set(moby[0xB0]);
    }
}
/* localdecomp:end func_L19_003D90B0 */
