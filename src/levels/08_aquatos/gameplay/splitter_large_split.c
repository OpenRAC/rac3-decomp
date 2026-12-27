#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/variants/levels/08_aquatos/gameplay/splitter_large_split.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"

/* types of `splitter_large_split`, from upstream's L08_0039B088.c */

/* declared by functions of L08_0039B088.c, which this file was cut from */
extern void splitter_large_split(struct Moby *self);
extern s32 level_current;
extern void moby_set_state(void *, s32, s32);

/* declarations `splitter_large_split`'s C had before it in L08_0039B088.c */
extern void vec_set_length(f32, void *, void *);
/* localdecomp:start func_L08_0039C480 */
#include "vu0.h"

extern f32 challenge_damage_scale_alt;
extern u8 story_flags[];
extern f32 challenge_damage_scales[];
extern s32 moby_play_sound(s32, s32, void *);
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void moby_lights_from_hero(void *);
extern s32 challenge_mode_active(void);
extern void splitter_medium_init(void *);
extern void moby_anim_cut(void *, s32, s32);
extern void moby_killed(void *, s32, s32);

/* Splits the large enemy: plays two sounds and spawns two mobys of class 0x1968 to either side,
   passing on its target settings, then counts the kill. */
void splitter_large_split(struct Moby *moby) {
    vu0_v4 side_offset;
    struct SplitterLargeVars *pvars;
    struct SplitterLargeSplitVars *child_pvars;
    struct Moby *child;
    f32 f;
    f32 g;
    s32 i;

    pvars = moby->pvar;
    moby_play_sound(0, 0, moby);
    moby_play_sound(1, 0, moby);
    for (i = 0; i < 2; i++) {
        child = moby_spawn(0x1968, 0x260);
        if (child != 0) {
            child->rotation = moby->rotation;
            moby_follow_parent(child, moby);
            child->mode_flags = child->mode_flags | 0x20;
            moby_lights_from_hero(child);
            child->mission = moby->mission;
            child_pvars = child->pvar;
            child_pvars->unk_180 = pvars->zone_2C0;
            child_pvars->unk_188 = pvars->zone_2C8;
            child_pvars->scale_2CC = pvars->scale_2CC;
            child_pvars->unk_184 = pvars->scale_2C4;
            child_pvars->unk_1C = &child_pvars->unk_46[42];
            child_pvars->unk_0C = &child_pvars->unk_46[282];
            child_pvars->unk_00 = &child_pvars->unk_20[16];
            child_pvars->unk_36 = 25;
            f = (f32)child_pvars->unk_44;
            if (challenge_mode_active() != 0) {
                if (level_current != 7 || story_flags[0x7B] == 0) {
                    g = f * challenge_damage_scales[level_current];
                } else {
                    g = f * challenge_damage_scale_alt;
                }
            } else {
                g = f;
            }
            child_pvars->unk_44 = (s32)g;
            f = (f32)child_pvars->unk_45;
            if (challenge_mode_active() != 0) {
                if (level_current != 7 || story_flags[0x7B] == 0) {
                    g = f * challenge_damage_scales[level_current];
                } else {
                    g = f * challenge_damage_scale_alt;
                }
            } else {
                g = f;
            }
            child_pvars->unk_45 = (s32)g;
            splitter_medium_init(child);
            child->position.z = child->position.z + 0.5f;
            moby_set_state(child, 2, 1);
            child_pvars->position = pvars->position;
            moby_anim_cut(child, 6, 0);
            child_pvars->unk_1DC = i;
            child_pvars->unk_190 = 500;
            if (i == 0) {
                if (level_current == 0x1C) {
                    vec_set_length(1.0f, &side_offset, &moby->matrix[1]);
                } else {
                    vec_set_length(0.57f, &side_offset, &moby->matrix[1]);
                }
            } else {
                if (level_current == 0x1C) {
                    vec_set_length(-1.0f, &side_offset, &moby->matrix[1]);
                } else {
                    vec_set_length(-0.57f, &side_offset, &moby->matrix[1]);
                }
            }
            vec_add_ab(&child->position, &side_offset, &moby->position);
            child->xp = 0x14;
        }
    }
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L08_0039C480 */
