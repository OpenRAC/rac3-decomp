#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L08_0039AA50 */
extern s32 level_current_us;
extern f32 challenge_stat_scale_alt_us;
extern u8 story_flags_us[];
extern f32 challenge_stat_scale_by_level_us[];
extern s32 moby_play_sound_us(s32, s32, void *);
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void moby_lights_from_hero(void *);
extern s32 challenge_mode_active(void);
extern void splitter_medium_init_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_cut_us(void *, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_killed_us(void *, s32, s32);

/* Splits off two child mobys (class 0x1968) from the given moby, each copying its transform and
 * stats (scaled by the challenge-mode table when challenge_mode_active), set 0.57 to the side, with
 * 600 life; then calls `moby_killed_us`. */
void splitter_large_split_us(struct Moby *self) {
    vu0_v4 vec;
    struct SplitterLargeVars *s3;
    struct SplitterLargeSplitVars *s0;
    struct Moby *obj;
    f32 f;
    f32 g;
    s32 i;

    s3 = self->pvar;
    moby_play_sound_us(0, 0, self);
    moby_play_sound_us(1, 0, self);
    for (i = 0; i < 2; i++) {
        obj = moby_spawn_us(0x1968, 0x260);
        if (obj != 0) {
            obj->rotation = self->rotation;
            moby_follow_parent(obj, self);
            obj->mode_flags = obj->mode_flags | 0x20;
            moby_lights_from_hero(obj);
            obj->mission = self->mission;
            s0 = obj->pvar;
            s0->unk_180 = s3->zone_2C0;
            s0->unk_188 = s3->zone_2C8;
            s0->scale_2CC = s3->scale_2CC;
            s0->unk_184 = s3->scale_2C4;
            s0->unk_1C = &s0->unk_46[42];
            s0->unk_0C = &s0->unk_46[282];
            s0->unk_00 = &s0->unk_20[16];
            s0->unk_36 = 0x1E;
            f = (f32)s0->unk_44;
            if (challenge_mode_active() != 0) {
                if (level_current_us != 7 || story_flags_us[0x7B] == 0) {
                    g = f * challenge_stat_scale_by_level_us[level_current_us];
                } else {
                    g = f * challenge_stat_scale_alt_us;
                }
            } else {
                g = f;
            }
            s0->unk_44 = (s32)g;
            f = (f32)s0->unk_45;
            if (challenge_mode_active() != 0) {
                if (level_current_us != 7 || story_flags_us[0x7B] == 0) {
                    g = f * challenge_stat_scale_by_level_us[level_current_us];
                } else {
                    g = f * challenge_stat_scale_alt_us;
                }
            } else {
                g = f;
            }
            s0->unk_45 = (s32)g;
            splitter_medium_init_us(obj);
            obj->position.z = obj->position.z + 0.5f;
            moby_set_state(obj, 2, 1);
            s0->position = s3->position;
            moby_anim_cut_us(obj, 6, 0);
            s0->unk_1DC = i;
            s0->unk_190 = 600;
            if (i == 0) {
                if (level_current_us == 0x1C) {
                    vec_set_length_us(&vec, &self->matrix[1], 1.0f);
                } else {
                    vec_set_length_us(&vec, &self->matrix[1], 0.57f);
                }
            } else {
                if (level_current_us == 0x1C) {
                    vec_set_length_us(&vec, &self->matrix[1], -1.0f);
                } else {
                    vec_set_length_us(&vec, &self->matrix[1], -0.57f);
                }
            }
            vec_add_ab(&obj->position, &vec, &self->position);
            obj->xp = 0x14;
        }
    }
    moby_killed_us(self, 0, 3);
}
/* localdecomp:end func_L08_0039AA50 */
