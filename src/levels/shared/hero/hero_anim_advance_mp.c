#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00622450 */
typedef struct {
    u8 pad0[0x10];
    u8 b10;
    u8 pad11;
    u8 b12;
    u8 pad13[0x1C - 0x13];
    f32 *f1C[1];
} MpAnimSequence;

typedef struct {
    u8 pad0[0x48];
    MpAnimSequence *anim[1];
} MpAnimSequenceSet;

typedef struct {
    u8 pad0[0x24];
    MpAnimSequenceSet *p24;
    u8 pad28[0x40 - 0x28];
    u8 b40;
    u8 b41;
    u8 b42;
    u8 b43;
    f32 f44;
    u8 pad48[0x58 - 0x48];
    f32 *p58;
    f32 *p5C;
    u8 pad60[0x6C - 0x60];
    u8 b6C;
    u8 b6D;
    u8 b6E;
    u8 pad6F[0xAA - 0x6F];
    s16 hAA;
} MpAnimatedHeroMoby;

typedef struct {
    u8 pad0[0x610];
    f32 f610;
    f32 f614;
    s32 w618;
    s32 w61C;
    s32 w620;
    s32 w624;
    f32 f628;
    f32 f62C;
    s32 w630;
    s32 w634;
    s32 w638;
    u8 pad63C[0x2524 - 0x63C];
    MpAnimatedHeroMoby *a2524;
} MpHeroAnimAdvanceState;

extern f32 hero_anim_blend_curves[][25];
extern const f32 hero_anim_loop_exit_rate_mp __attribute__((section(".data")));
extern u8 mp_sound_state[];
extern f32 moby_anim_frame_number(void *);
extern void hero_anim_clear_loop_mp(void *);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern void sound_stop_mp(s32);

/* Advances the hero's moby animation by one frame: steps the keyframe time at the hero's rate
   (or a blend curve), moves to the next keyframes, loops or jumps as asked, plays the sequence's
   sound events and updates the moby's voice sound and its frame position. */
void hero_anim_advance_mp(MpHeroAnimAdvanceState *ratchet) {
    MpAnimatedHeroMoby *moby = ratchet->a2524;
    u8 old_keyframe;
    f32 old_time;
    s32 not_blending;
    f32 time_step;
    s32 i;
    s32 old_position, new_position;
    s32 event;
    f32 old_frame;

    ratchet->w618 &= ~3;
    old_keyframe = moby->b40;
    old_time = moby->f44;
    not_blending = (moby->b42 == moby->b43);
    if (moby->b42 == moby->b43) {
        moby->f44 = old_time + ratchet->f610 * (ratchet->f614 * 1.2f);
    } else if (ratchet->w620 >= 0) {
        moby->f44 = hero_anim_blend_curves[ratchet->w620][ratchet->w624++];
    } else {
        moby->f44 = old_time + ratchet->f614 * 1.2f;
    }
    if (moby->f44 > 0.99f && moby->f44 < 1.01f) {
        moby->f44 = 1.0f;
    }
    if (moby->f44 > -0.01f && moby->f44 < 0.01f) {
        moby->f44 = 0.0f;
    }
    time_step = moby->f44 - old_time;
    while (moby->f44 >= 1.0f) {
        if (moby->b42 != moby->b43) {
            moby->b42 = moby->b43;
            moby->b6E = moby->p24->anim[moby->b42]->b12;
        }
        ratchet->w620 = -1;
        ratchet->w618 |= 1;
        moby->b40 = moby->b41;
        moby->p58 = moby->p5C;
        moby->b41++;
        if (ratchet->w638 != 0) {
            ratchet->w638 = 0;
            ratchet->f614 = hero_anim_loop_exit_rate_mp;
            moby->f44 = ratchet->w638;
            moby->b41 = ratchet->w634;
            moby->p5C = moby->p24->anim[moby->b43]->f1C[moby->b41];
            hero_anim_clear_loop_mp(ratchet);
        } else {
            if (ratchet->w630 != -1 && ratchet->w634 < moby->b41) {
                ratchet->f614 = 0.33333334f;
                moby->f44 = 0.0f;
                moby->b41 = ratchet->w630;
                moby->p5C = moby->p24->anim[moby->b43]->f1C[moby->b41];
            } else {
                if (moby->b41 >= moby->p24->anim[moby->b43]->b10) {
                    moby->b41 = 0;
                    ratchet->w618 |= 2;
                }
                moby->p5C = moby->p24->anim[moby->b43]->f1C[moby->b41];
                moby->f44 -= 1.0f;
                moby->f44 /= ratchet->f614;
                ratchet->f614 = *moby->p58;
                moby->f44 *= ratchet->f614;
            }
        }
    }
    if (not_blending && moby->b6E != 0) {
        MpAnimSequence *sequence = moby->p24->anim[moby->b42];
        s32 *events = (s32 *)&sequence->f1C[sequence->b10];
        new_position = (moby->b40 << 4) + (s32)(moby->f44 * 16.0f);
        old_position = (old_keyframe << 4) + (s32)(old_time * 16.0f);
        for (i = 0; i < sequence->b12; i++, events++) {
            event = *events;
            if (old_position < (event >> 16) && !(new_position < (event >> 16))) {
                if (moby->b42 != moby->b43 || moby->b42 != 0x28) {
                    u16 id = event;
                    if (id - 0x25 < 3U && moby->hAA != 0x171C) id = 0;
                    moby_play_sound_mp(id, 0, moby);
                }
                break;
            }
        }
    }
    if (moby->b6D != 0xFF) {
        u8 *slot = mp_sound_state + (moby->b6D << 7);
        if (*(void **)(slot + 0xDC) != moby) {
            moby->b6D = 0xFF;
        } else if (*(s16 *)(slot + 0xCA) != moby->b6C) {
            sound_stop_mp(moby->b6D);
            moby->b6D = 0xFF;
        }
    } else if (moby->b6C != 0xFF) {
        moby->b6D = moby_play_sound_mp(moby->b6C, 4, moby);
    }
    old_frame = ratchet->f628;
    {
        f32 d = moby_anim_frame_number(moby);
        ratchet->f628 = d;
        if (old_frame <= d) {
            ratchet->f62C = d - old_frame;
        } else {
            ratchet->f62C = time_step;
        }
    }
    ratchet->w61C = (moby->b42 != moby->b43);
}
/* localdecomp:end func_L39_00622450 */
