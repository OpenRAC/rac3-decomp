#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "structs/globals_ui.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"

/*
 * NTSC-U version of `level19_script_update`: the timer values at 60 Hz (0x1C20, 0x439, 0xA8C) and
 * `play_time_ticks_us` read unscaled (PAL's (n * 5 + 2) / 6 is gone). The loops read the entity's
 * state once into `st` and q[-1] as `*(s16 *)(q - 1)`: with PAL's forms gcse has four more insns,
 * a 207-bucket table instead of 205, and the hoisted high halves of `hero_position_us` and
 * `item_owned_us` swap $s5 and $s6.
 */
/* localdecomp:start func_L19_003D6BB0 */
extern StreamState sound_stream_state_us;
extern HelpSlotsThran help_slots_us;
extern struct ItemOwned item_owned_us;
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
extern void music_restart_track_us(s32, s32, s32);
extern void stream_voice_request_us(s32, s32);
extern s32 stream_voice_play_preloaded_us(void);
extern s32 fe_func_00382380(void *, s32, s32);
extern s32 help_show(s32, s32);
extern s32 fe_func_0038CAD0(void *);
extern void progress_flag_set(s32);

/* Update of the level's script controller. It picks the music track, plays a line once a member
   of either watched moby group is down, shows help messages when the hero enters their cuboids,
   repeats one of them on a timer, and may move the hero to a starting cuboid. */
void level19_script_update_us(struct Moby *obj) {
    struct Level19ScriptVars *p = obj->pvar;
    u16 *q;
    HelpSlotsThran *w;
    s32 v;
    s32 n;
    u32 m;

    if (obj->state == 0) {
        obj->state = 1;
        obj->update_dist = 0xFF;
        obj->behavior = 0;
        D_L19_001DED64 = 0;
        obj->state_time = 0x1C20;
        if ((progress_flags_us[p->unk_24 + level_current_us * 16] & 0x80) &&
            !(progress_flags_us[p->unk_28 + level_current_us * 16] & 0x80) && D_L19_00235640_003D6BB0[0] == 0) {
            level_chunk_load(1, 0);
            hero_teleport(cuboid_array_thran_us + p->cuboid_index4 * 0x80 + 0x30, cuboid_array_thran_us + p->cuboid_index4 * 0x80 + 0x70, 0, 1);
        }
    }
    if ((progress_flags_us[p->unk_24 + level_current_us * 16] & 0x80) &&
        !(progress_flags_us[p->unk_28 + level_current_us * 16] & 0x80) &&
        (game_mode_thran_us == 6 || D_L19_001D66D0_003D6BB0 == 6))
        ship_sequence_skip();
    if (game_mode_in_cutscene() == 0 && game_mode_thran_us != 6) {
        if (D_L19_001F2380_003D6BB0[0] == 0) {
            if (sound_stream_state_us.channels[0].track != 0) {
                sound_stream_state_us.channels[0].state = 5;
                music_restart_track_us(0, 0, 0x400);
            }
        } else if (D_L19_001F2380_003D6BB0[0] == 1) {
            s32 id = p->track;
            D_L19_001DED64 = 0;
            if (sound_stream_state_us.channels[0].track != id) {
                sound_stream_state_us.channels[0].state = 5;
                music_restart_track_us(p->track, 0, 0x400);
            }
        }
    }
    if (obj->behavior == 0 && sound_stream_state_us.channels[1].handle == 0 && sound_stream_state_us.voice_request == -1 && sound_stream_state_us.channels[2].handle == 0) {
        if (!(progress_flags_us[p->unk_08 + level_current_us * 16] & 0x80) && p->moby_group != -1) {
            q = moby_groups_thran_us[p->moby_group];
            while ((p->moby_group & 0xFF) != 0xFF && p->moby_group <= moby_group_total_thran_us && q != 0 &&
                   (*(s16 *)(q - 1) >= 0 || q == moby_groups_thran_us[p->moby_group])) {
                struct Moby *e = moby_array_base_thran_us + ((*q & 0x7FFF) << 8);
                u8 st;
                if (e == 0)
                    break;
                st = e->state;
                if (st != 0xFE)
                    if (st != 0xFD)
                        if (e->oclass == 0x1C13 && (st == 3 || e->behavior == 5 || e->behavior == 6)) {
                            stream_voice_request_us((p->unk_10 & 0x3FFF) + 0x7D0, 0);
                            obj->behavior = 1;
                            p->moby_group = -1;
                        }
                q++;
            }
        }
        if (!(progress_flags_us[p->unk_0C + level_current_us * 16] & 0x80) && p->moby_group2 != -1) {
            q = moby_groups_thran_us[p->moby_group2];
            while ((p->moby_group2 & 0xFF) != 0xFF && p->moby_group2 <= moby_group_total_thran_us && q != 0 &&
                   (*(s16 *)(q - 1) >= 0 || q == moby_groups_thran_us[p->moby_group2])) {
                struct Moby *e = moby_array_base_thran_us + ((*q & 0x7FFF) << 8);
                u8 st;
                if (e == 0)
                    break;
                st = e->state;
                if (st != 0xFE)
                    if (st != 0xFD)
                        if (e->oclass == 0x1C13 && (st == 3 || e->behavior == 5 || e->behavior == 6)) {
                            stream_voice_request_us((p->unk_10 & 0x3FFF) + 0x7D0, 0);
                            obj->behavior = 1;
                            p->moby_group2 = -1;
                        }
                q++;
            }
        }
    } else if (obj->behavior == 1 && sound_stream_state_us.channels[1].state == 0 && sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track < 0x1B58) {
        stream_voice_play_preloaded_us();
        obj->behavior = 0;
    }
    if (D_L19_001DED64 != 0 && sound_stream_state_us.channels[1].state == 0 && sound_stream_state_us.channels[2].state == 3 && sound_stream_state_us.channels[2].track < 0x1B58) {
        if (stream_voice_play_preloaded_us() != 0)
            D_L19_001DED64 = 0;
    }
    if (fe_func_00382380(hero_position_us, p->cuboid_index, 0)) {
        w = &help_slots_us;
        if (w->unk_7D4 != 0) {
            n = play_time_ticks_us;
            m = w->unk_7D8;
            if ((u32)(n - m) >= 0x439 || m == 0)
                help_show(0xD00, 0xA7);
            else if (m < n)
                w->unk_7D8 = n;
        } else {
            w->unk_7D4 = w->unk_7D4 + 1;
            n = play_time_ticks_us;
            if (w->unk_7D8 < n)
                w->unk_7D8 = n;
            w->unk_7DC = w->unk_7DC | (1 << level_current_us) | 0x80000000;
        }
    }
    if (item_owned_us.unk_1F != 0 && !(progress_flags_us[obj->mission + level_current_us * 16] & 0x80)) {
        if (fe_func_00382380(hero_position_us, p->cuboid_index2, 0)) {
            v = obj->state_time;
            if (fe_func_0038CAD0(&v) && help_show(0x186D, 0x15D))
                v = 0xA8C;
            obj->state_time = v;
        }
        if (fe_func_00382380(hero_position_us, p->cuboid_index3, 0))
            progress_flag_set(obj->mission);
    }
}
/* localdecomp:end func_L19_003D6BB0 */
