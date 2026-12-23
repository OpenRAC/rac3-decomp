#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"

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
    s32 w10;
    u8 pad1[0x30];
    u16 h44;
} VoiceTriggerHiddenMobyClass;
typedef struct {
    u8 pad0[0x24];
    VoiceTriggerHiddenMobyClass *class_data;
    u8 pad1[0xC];
    u16 mode_bits;
    u8 pad2[0x62];
    s32 collision;
    u8 pad3[0x64];
} VoiceTriggerHiddenMoby;
extern VoiceTriggerHiddenMoby *moby_array;
extern s32 game_mode_current;
extern u32 level_current;
extern u32 help_record_154_flags[];
extern u32 help_record_273_flags[];
extern s16 armor_worn[];
extern u8 story_flags[];
extern s32 area_deaths[][16];
extern u8 progress_flags[][16];
extern u8 hero_position[];
typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad1[0x44];
    s32 f6C;
    u8 pad2[0x6];
    s16 h76;
    u8 pad3[0x1C];
    s32 f94;
    s16 h98;
    u8 pad4[0x4];
    s16 h9E;
} VoiceTriggerStreamState;
extern VoiceTriggerStreamState sound_stream_state;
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
void level_voice_triggers_update(u8 *moby) {
    s32 *pvars;
    s32 state;
    s32 first_flag;
    s32 voice_id;
    s32 line_index;
    s32 lines[5];

    state = moby[0x20];
    pvars = *(s32 **)(moby + 0x68);
    switch (state) {
    case 0:
        moby[0x30] = 0xFF;
        D_L05_001DEE78_003CB758 = 0;
        moby[0x20] = 1;
        break;
    case 1:
        if (game_mode_current != 6 && game_mode_in_cutscene() == 0 && (help_record_154_flags[0] & (state << level_current)) == 0) {
            help_show(0xCF3, 0x9A);
        }
        first_flag = progress_flags[level_current][pvars[0]] >> 7;
        if ((progress_flags[level_current][pvars[1]] >> 7) != 0) {
            if (pvars[4] >= 0) {
                moby_array[pvars[4]].mode_bits &= 0xFFBE;
                moby_array[pvars[4]].mode_bits |= moby_array[pvars[4]].class_data->h44 & 0x1000;
                moby_array[pvars[4]].collision = moby_array[pvars[4]].class_data->w10;
                pvars[4] = -1;
            }
            if (story_flags[0x7B] == 0) {
                story_flags[0x7B] = 1;
                objectives_refresh_all();
                story_flags[0x13] = 1;
                objectives_refresh_all();
            }
        }
        if (area_deaths[5][pvars[0]] + area_deaths[5][pvars[6]] >= 3 && armor_worn[0] < 2
            && (help_record_273_flags[0] & (1 << level_current)) == 0) {
            help_show(0x140F, 0x111);
        }
        if (moby[0x95] == 0) {
            if (sound_stream_state.f6C == 0 && sound_stream_state.f24 == -1 && sound_stream_state.f94 == 0) {
                voice_id = -1;
                if (first_flag == 0) {
                    if (point_in_cuboid(hero_position, pvars[8], 0) != 0) {
                        voice_id = pvars[11];
                        pvars[8] = -1;
                    } else if (point_in_cuboid(hero_position, pvars[9], 0) != 0) {
                        voice_id = pvars[12];
                        pvars[9] = -1;
                    } else if (point_in_cuboid(hero_position, pvars[10], 0) != 0) {
                        voice_id = pvars[13];
                        pvars[10] = -1;
                    }
                }
                if (voice_id == -1) {
                    if (D_L05_001DEE78_003CB758 == 0 && point_in_cuboid(hero_position, pvars[5], 0) != 0) {
                        line_index = D_L05_001DEE7C_003CB758;
                        lines[0] = pvars[17];
                        lines[1] = pvars[14];
                        lines[2] = pvars[16];
                        lines[3] = pvars[15];
                        lines[4] = pvars[18];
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
                moby[0x95] = 1;
            }
        } else if (moby[0x95] == 1) {
            if (sound_stream_state.h76 == 0 && sound_stream_state.h9E == 3 && sound_stream_state.h98 < 0x1B58) {
                stream_voice_play_preloaded();
                moby[0x95] = 0;
            }
        }
        break;
    }
    timer_tick(&D_L05_001DEE78_003CB758);
}
/* localdecomp:end func_L05_003CB758 */
