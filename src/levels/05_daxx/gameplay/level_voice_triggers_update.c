#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/moby.h"
#include "structs/stream.h"

/* localdecomp:start func_L05_003CB758 */
__asm__(".extern D_L05_001DEE74_003CB758, 4");
__asm__(".extern D_L05_001DEE78_003CB758, 4");
__asm__(".extern D_L05_001DEE7C_003CB758, 4");
__asm__(".extern D_L05_001DFB9C, 4");
__asm__(".extern D_L05_001D6694, 4");
__asm__(".extern D_001D545C, 16");
extern s32 D_L05_001DEE74_003CB758;
extern s32 D_L05_001DEE78_003CB758;
extern s32 D_L05_001DEE7C_003CB758;
typedef struct {
    u8 pad0[0x10];
    s32 collision;
    u8 pad1[0x30];
    u16 unk_44;
} VoiceTriggerHiddenMobyClass;
extern struct Moby *moby_array;
extern s32 game_mode_current;
extern u32 level_current;
extern u32 help_record_154_flags[];
extern u32 help_record_273_flags[];
extern s16 armor_worn[];
extern u8 story_flags[];
extern s32 area_deaths[][16];
extern u8 progress_flags[][16];
extern u8 hero_position[];
extern StreamState sound_stream_state;
extern s32 game_mode_in_cutscene(void);
extern void help_show(s32, s32);
extern void objectives_refresh_all(void);
extern s32 point_in_cuboid(void *, s32, s32);
extern void stream_voice_request(s32, s32);
extern void stream_voice_play_preloaded(void);
extern s32 timer_tick(void *);

/* Plays the level's voice lines and help messages: fixed lines when the hero first enters some
   cuboids, a rotating set of five with a cooldown in another, and a help message after repeated
   deaths. Also restores a hidden moby once a progress flag is set. */
void level_voice_triggers_update(struct Moby *moby) {
    struct LevelVoiceTriggersVars *pvars;
    s32 state;
    s32 first_flag;
    s32 voice_id;
    s32 line_index;
    s32 lines[5];

    state = moby->state;
    pvars = moby->pvar;
    switch (state) {
    case 0:
        moby->update_dist = 0xFF;
        D_L05_001DEE78_003CB758 = 0;
        moby->state = 1;
        break;
    case 1:
        if (game_mode_current != 6 && game_mode_in_cutscene() == 0 && (help_record_154_flags[0] & (state << level_current)) == 0) {
            help_show(0xCF3, 0x9A);
        }
        first_flag = progress_flags[level_current][pvars->unk_00] >> 7;
        if ((progress_flags[level_current][pvars->unk_04] >> 7) != 0) {
            if (pvars->moby_index >= 0) {
                moby_array[pvars->moby_index].mode_flags &= 0xFFBE;
                moby_array[pvars->moby_index].mode_flags |= ((VoiceTriggerHiddenMobyClass *)moby_array[pvars->moby_index].pclass)->unk_44 & 0x1000;
                moby_array[pvars->moby_index].collision = ((VoiceTriggerHiddenMobyClass *)moby_array[pvars->moby_index].pclass)->collision;
                pvars->moby_index = -1;
            }
            if (story_flags[0x7B] == 0) {
                story_flags[0x7B] = 1;
                objectives_refresh_all();
                story_flags[0x13] = 1;
                objectives_refresh_all();
            }
        }
        if (area_deaths[5][pvars->unk_00] + area_deaths[5][pvars->unk_18] >= 3 && armor_worn[0] < 2
            && (help_record_273_flags[0] & (1 << level_current)) == 0) {
            help_show(0x140F, 0x111);
        }
        if (moby->behavior == 0) {
            if (sound_stream_state.channels[1].handle == 0 && sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0) {
                voice_id = -1;
                if (first_flag == 0) {
                    if (point_in_cuboid(hero_position, pvars->cuboid_index2, 0) != 0) {
                        voice_id = pvars->voice_id_2C;
                        pvars->cuboid_index2 = -1;
                    } else if (point_in_cuboid(hero_position, pvars->cuboid_index3, 0) != 0) {
                        voice_id = pvars->voice_id_30;
                        pvars->cuboid_index3 = -1;
                    } else if (point_in_cuboid(hero_position, pvars->cuboid_index4, 0) != 0) {
                        voice_id = pvars->voice_id_34;
                        pvars->cuboid_index4 = -1;
                    }
                }
                if (voice_id == -1) {
                    if (D_L05_001DEE78_003CB758 == 0 && point_in_cuboid(hero_position, pvars->cuboid_index, 0) != 0) {
                        line_index = D_L05_001DEE7C_003CB758;
                        lines[0] = pvars->unk_44;
                        lines[1] = pvars->unk_38;
                        lines[2] = pvars->unk_40;
                        lines[3] = pvars->unk_3C;
                        lines[4] = pvars->unk_48;
                        voice_id = lines[line_index];
                        D_L05_001DEE7C_003CB758 = line_index + 1;
                        if (line_index + 1 >= 5) {
                            D_L05_001DEE7C_003CB758 = 0;
                        }
                        D_L05_001DEE78_003CB758 = D_L05_001DEE74_003CB758;
                    }
                    if (voice_id == -1) {
                        break;
                    }
                }
                stream_voice_request((voice_id & 0x3FFF) + 0x7D0, 0);
                moby->behavior = 1;
            }
        } else if (moby->behavior == 1) {
            if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) {
                stream_voice_play_preloaded();
                moby->behavior = 0;
            }
        }
        break;
    }
    timer_tick(&D_L05_001DEE78_003CB758);
}
/* localdecomp:end func_L05_003CB758 */
