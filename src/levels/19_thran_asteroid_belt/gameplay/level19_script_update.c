#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"

/* localdecomp:start func_L19_003D90B0 */
extern StreamState sound_stream_state;
extern HelpSlotsThran help_slots;
extern struct ItemOwned item_owned;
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
void level19_script_update(struct Moby *moby) {
    struct Level19ScriptVars *pvars = moby->pvar;
    u16 *group_entry;
    HelpSlotsThran *help;
    s32 help_timer;
    s32 now;
    u32 last_shown;

    if (moby->state == 0) {
        moby->state = 1;
        moby->update_dist = 0xFF;
        moby->behavior = 0;
        soldier_voice_line_active_thran = 0;
        moby->state_time = 0x1770;
        if ((progress_flags[pvars->unk_24 + level_current * 16] & 0x80) &&
            !(progress_flags[pvars->unk_28 + level_current * 16] & 0x80) && D_L19_00235640[0] == 0) {
            level_chunk_load(1, 0);
            hero_teleport(cuboids + pvars->cuboid_index4 * 0x80 + 0x30, cuboids + pvars->cuboid_index4 * 0x80 + 0x70, 0, 1);
        }
    }
    if ((progress_flags[pvars->unk_24 + level_current * 16] & 0x80) &&
        !(progress_flags[pvars->unk_28 + level_current * 16] & 0x80) &&
        (game_mode_thran == 6 || game_mode_pending_thran == 6))
        ship_sequence_skip();
    if (game_mode_in_cutscene() == 0 && game_mode_thran != 6) {
        if (D_L19_001F2380[0] == 0) {
            if (sound_stream_state.channels[0].track != 0) {
                sound_stream_state.channels[0].state = 5;
                music_restart_track(0, 0, 0x400);
            }
        } else if (D_L19_001F2380[0] == 1) {
            s32 id = pvars->track;
            soldier_voice_line_active_thran = 0;
            if (sound_stream_state.channels[0].track != id) {
                sound_stream_state.channels[0].state = 5;
                music_restart_track(pvars->track, 0, 0x400);
            }
        }
    }
    if (moby->behavior == 0 && sound_stream_state.channels[1].handle == 0 && sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0) {
        if (!(progress_flags[pvars->unk_08 + level_current * 16] & 0x80) && pvars->moby_group != -1) {
            group_entry = moby_groups[pvars->moby_group];
            while ((pvars->moby_group & 0xFF) != 0xFF && pvars->moby_group <= moby_group_total && group_entry != 0 &&
                   ((s16)group_entry[-1] >= 0 || group_entry == moby_groups[pvars->moby_group])) {
                struct Moby *member = moby_array + ((*group_entry & 0x7FFF) << 8);
                if (member == 0)
                    break;
                if (member->state != 0xFE)
                    if (member->state != 0xFD)
                        if (member->oclass == 0x1C13 && (member->state == 3 || member->behavior == 5 || member->behavior == 6)) {
                            stream_voice_request((pvars->unk_10 & 0x3FFF) + 0x7D0, 0);
                            moby->behavior = 1;
                            pvars->moby_group = -1;
                        }
                group_entry++;
            }
        }
        if (!(progress_flags[pvars->unk_0C + level_current * 16] & 0x80) && pvars->moby_group2 != -1) {
            group_entry = moby_groups[pvars->moby_group2];
            while ((pvars->moby_group2 & 0xFF) != 0xFF && pvars->moby_group2 <= moby_group_total && group_entry != 0 &&
                   ((s16)group_entry[-1] >= 0 || group_entry == moby_groups[pvars->moby_group2])) {
                struct Moby *member = moby_array + ((*group_entry & 0x7FFF) << 8);
                if (member == 0)
                    break;
                if (member->state != 0xFE)
                    if (member->state != 0xFD)
                        if (member->oclass == 0x1C13 && (member->state == 3 || member->behavior == 5 || member->behavior == 6)) {
                            stream_voice_request((pvars->unk_10 & 0x3FFF) + 0x7D0, 0);
                            moby->behavior = 1;
                            pvars->moby_group2 = -1;
                        }
                group_entry++;
            }
        }
    } else if (moby->behavior == 1 && sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) {
        stream_voice_play_preloaded();
        moby->behavior = 0;
    }
    if (soldier_voice_line_active_thran != 0 && sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) {
        if (stream_voice_play_preloaded() != 0)
            soldier_voice_line_active_thran = 0;
    }
    if (point_in_cuboid(hero_position, pvars->cuboid_index, 0)) {
        help = &help_slots;
        if (help->unk_7D4 != 0) {
            now = (play_time_ticks * 5 + 2) / 6;
            last_shown = help->unk_7D8;
            if ((u32)(now - last_shown) >= 0x385 || last_shown == 0)
                help_show(0xD00, 0xA7);
            else if (last_shown < now)
                help->unk_7D8 = now;
        } else {
            help->unk_7D4 = help->unk_7D4 + 1;
            now = (play_time_ticks * 5 + 2) / 6;
            if (help->unk_7D8 < now)
                help->unk_7D8 = now;
            help->unk_7DC = help->unk_7DC | (1 << level_current) | 0x80000000;
        }
    }
    if (item_owned.unk_1F != 0 && !(progress_flags[moby->mission + level_current * 16] & 0x80)) {
        if (point_in_cuboid(hero_position, pvars->cuboid_index2, 0)) {
            help_timer = moby->state_time;
            if (timer_tick(&help_timer) && help_show(0x186D, 0x15D))
                help_timer = 0x8CA;
            moby->state_time = help_timer;
        }
        if (point_in_cuboid(hero_position, pvars->cuboid_index3, 0))
            progress_flag_set(moby->mission);
    }
}
/* localdecomp:end func_L19_003D90B0 */
