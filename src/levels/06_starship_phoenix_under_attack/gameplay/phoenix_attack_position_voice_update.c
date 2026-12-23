#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_06.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l06_001ded9c.h"

/* localdecomp:start func_L06_0032E168 */
typedef struct {
    u8 p0[0x260];
    void *f260;
} S_0032E168_O;

typedef struct {
    u8 p0[0x20];
    u8 state;
    u8 p21[0x47];
    S_0032E168_O *f68;
    u8 p6C[0x3E];
    s16 class_id;
    u8 pAC[4];
    u8 group;
} S_0032E168_E;

typedef struct {
    u8 p0[0x10];
    s32 f10;
    u8 p14[0x54];
    S_0032E168_O *f68;
} S_0032E168_A;

extern S_0032E168_E *moby_array;
extern S_0032E168_E *moby_array_end;
__asm__(".extern D_L06_001DED9C, 16");
extern void moby_remove(void *);

/* Removes the live mobys of classes 0x1699, 0x1619 and 0x1BDC whose group byte matches the pvars
   word at +0x10; for class 0x1699 the moby stored in its pvars +0x260 is removed too. */
void phoenix_attack_group_remove(S_0032E168_A *moby) {
    S_0032E168_E *other = moby_array;
    S_0032E168_A *pvars = (S_0032E168_A *)moby->f68;
    if (other < moby_array_end) {
        do {
            if (other->group == pvars->f10 && other != 0 && other->state != 0xFE && other->state != 0xFD) {
                switch (other->class_id) {
                case 0x1699: {
                    S_0032E168_O *other_pvars = other->f68;
                    moby_remove(other_pvars->f260);
                    other_pvars->f260 = 0;
                }
                    /* fall through */
                case 0x1619:
                case 0x1BDC:
                    moby_remove(other);
                }
            }
            other = (S_0032E168_E *)((u8 *)other + 0x100);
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

typedef struct {
    u8 pad[0x68];
    PositionVoicePvars *sub;
} PositionVoiceMoby;

typedef struct {
    u8 pad00[0x24];
    s32 f24;
    u8 pad28[0x44];
    s32 f6C;
    u8 pad70[6];
    s16 f76;
    u8 pad78[0x1C];
    s32 f94;
    s16 f98;
    s16 f9A;
    s16 f9C;
    s16 f9E;
} PositionVoiceStreamState;

extern u8 story_flag_14[];
extern f32 hero_position_y[];
extern PositionVoiceStreamState sound_stream_state;
__asm__(".extern D_001426F4, 16");
__asm__(".extern D_001A4C64, 16");

extern void stream_voice_request(s32, s32);
extern void stream_voice_play_preloaded(void);

/* Plays up to three voice lines, one each as the hero's y position passes 150, 215 and 280,
   until the saved flag at `story_flag_14` is set. */
void phoenix_attack_position_voice_update(PositionVoiceMoby *moby) {
    PositionVoicePvars *pvars = moby->sub;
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
            if (sound_stream_state.f6C == 0 && sound_stream_state.f24 == -1 && sound_stream_state.f94 == 0 &&
                pvars->line != 255 && ((1 ^ (pvars->played_mask >> pvars->line)) & 1)) {
                stream_voice_request((pvars->voice_ids[pvars->line] & 0x3FFF) + 2000, 0);
                bit = 1 << pvars->line;
                pvars->line = 255;
                pvars->state = 1;
                pvars->played_mask |= bit;
            }
            break;
        case 1:
            if (sound_stream_state.f76 == 0 && sound_stream_state.f9E == 3 && sound_stream_state.f98 < 7000) {
                stream_voice_play_preloaded();
                pvars->state = 0;
            }
            break;
        }
    }
}
/* localdecomp:end func_L06_0032E2B0 */
