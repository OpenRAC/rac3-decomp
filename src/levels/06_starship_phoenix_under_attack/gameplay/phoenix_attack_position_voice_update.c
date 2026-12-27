#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_06.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l06_001ded9c.h"
#include "structs/moby.h"
#include "structs/stream.h"

/* localdecomp:start func_L06_0032E168 */
typedef struct {
    u8 unk_00[0x260];
    void *moby;
} S_0032E168_O;


typedef struct {
    u8 unk_00[0x10];
    s32 unk_10;
    u8 unk_14[0x54];
    S_0032E168_O *pvars;
} S_0032E168_A;

extern struct Moby *moby_array;
extern struct Moby *moby_array_end;
__asm__(".extern D_L06_001DED9C, 16");
extern void moby_remove(void *);

/*
 * Removes the live mobys of classes 0x1699, 0x1619 and 0x1BDC whose group byte matches the pvars
 * word; for class 0x1699 the moby stored in its pvars +0x260 is removed too.
 */
void phoenix_attack_group_remove(S_0032E168_A *moby) {
    struct Moby *other = moby_array;
    S_0032E168_A *pvars = (S_0032E168_A *)moby->pvars;
    if (other < moby_array_end) {
        do {
            if (other->mission == pvars->unk_10 && other != 0 && other->state != 0xFE && other->state != 0xFD) {
                switch (other->oclass) {
                case 0x1699: {
                    S_0032E168_O *other_pvars = other->pvar;
                    moby_remove(other_pvars->moby);
                    other_pvars->moby = 0;
                }
                    /* fall through */
                case 0x1619:
                case 0x1BDC:
                    moby_remove(other);
                }
            }
            other = (struct Moby *)((u8 *)other + 0x100);
        } while (other < moby_array_end);
    }
}
/* localdecomp:end func_L06_0032E168 */

/* localdecomp:start func_L06_0032E280 */
void skill_point_award(s32);
extern s16 armor_worn[];

/* Awards skill point 4 if the hero is wearing armor 4. */
void phoenix_attack_armor_skill_point(void) {
    if (armor_worn[0] == 4) {
        skill_point_award(4);
    }
}
/* localdecomp:end func_L06_0032E280 */

/* localdecomp:start func_L06_0032E2B0 */
typedef struct {
    s32 voice_ids[3];
    s16 state;
    u8 played_mask;
    u8 line;
} PositionVoicePvars;


extern u8 story_flag_14[];
extern f32 hero_position_y[];
extern StreamState sound_stream_state;
__asm__(".extern D_001426F4, 16");
__asm__(".extern D_001A4C64, 16");

extern void stream_voice_request(s32, s32);
extern void stream_voice_play_preloaded(void);

/* Plays up to three voice lines, one each as the hero's y position passes 150, 215 and 280,
   until the saved flag at `story_flag_14` is set. */
void phoenix_attack_position_voice_update(struct Moby *moby) {
    PositionVoicePvars *pvars = moby->pvar;
    s32 bit;

    if (!story_flag_14[0]) {
        if (hero_position_y[0] > 280.0f) {
            pvars->line = 2;
        } else if (hero_position_y[0] > 215.0f) {
            pvars->line = 1;
        } else if (hero_position_y[0] > 150.0f) {
            pvars->line = 0;
        }

        switch (pvars->state) {
        case 0:
            if (sound_stream_state.channels[1].handle == 0 && sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0 &&
                pvars->line != 255 && ((1 ^ (pvars->played_mask >> pvars->line)) & 1)) {
                stream_voice_request((pvars->voice_ids[pvars->line] & 0x3FFF) + 2000, 0);
                bit = 1 << pvars->line;
                pvars->line = 255;
                pvars->state = 1;
                pvars->played_mask |= bit;
            }
            break;
        case 1:
            if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 7000) {
                stream_voice_play_preloaded();
                pvars->state = 0;
            }
            break;
        }
    }
}
/* localdecomp:end func_L06_0032E2B0 */
