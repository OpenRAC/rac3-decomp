#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/variants/levels/08_aquatos/gameplay/splitter_medium_split.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"

/* declared by functions of L08_0039D188.c, which this file was cut from */
extern s32 splitter_medium_init(struct Moby *);
extern void splitter_medium_split(struct Moby *);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L08_0039E8C8 */
#include "vu0.h"
extern s32 moby_play_sound(s32, s32, void *);
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(struct Moby *, struct Moby *);
extern void moby_lights_from_hero(struct Moby *);
extern s32 challenge_mode_active(void);
extern void moby_anim_cut(void *, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void moby_killed(void *, s32, s32);
extern s32 level_current_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern f32 challenge_damage_scale_alt;
__asm__(".extern D_001DA8B8_sda, 4");
extern u8 story_flags[];
extern f32 challenge_damage_scales[];

/* Scales a damage byte by the level's factor while challenge mode is on. */
static __inline__ u8 scale_0039E8C8(u8 value) {
    f32 base = value;
    f32 scaled;
    if (challenge_mode_active() != 0) {
        if (level_current_sda != 7 || story_flags[0x7B] == 0) {
            scaled = base * challenge_damage_scales[level_current_sda];
        } else {
            scaled = base * challenge_damage_scale_alt;
        }
    } else {
        scaled = base;
    }
    return scaled;
}

/* Splits the medium enemy: spawns two mobys of class 0x1969 to either side, passing on its
   target settings, then counts the kill and clears flag 0x20. */
void splitter_medium_split(struct Moby *moby) {
    struct SplitterMediumVars *pvars = moby->pvar;
    struct Moby *child;
    struct SplitterMediumVars *child_pvars;
    s32 i;
    vu0_v4 side_offset;

    moby_play_sound(0, 0, moby);
    moby_play_sound(1, 0, moby);
    for (i = 0; i < 2; i++) {
        child = moby_spawn(0x1969, 0x260);
        if (child == 0) continue;
        child->rotation = moby->rotation;
        moby_follow_parent(child, moby);
        child->mode_flags |= 0x20;
        moby_lights_from_hero(child);
        child->mission = moby->mission;
        child_pvars = child->pvar;
        child_pvars->zone_180 = pvars->zone_180;
        child_pvars->zone_188 = pvars->zone_188;
        child_pvars->scale_18C = pvars->scale_18C;
        child_pvars->scale_184 = pvars->scale_184;
        child_pvars->unk_1C = &child_pvars->walker.radius;
        child_pvars->goal2 = &child_pvars->target_info.position;
        child_pvars->damage2 = &child_pvars->damage;
        child_pvars->damage.hit_delay = 0x19;
        child_pvars->damage.damage = scale_0039E8C8(child_pvars->damage.damage);
        child_pvars->damage.damage2 = scale_0039E8C8(child_pvars->damage.damage2);
        splitter_medium_init(child);
        child->position.z += 0.3f;
        moby_set_state(child, 2, 1);
        moby_anim_cut(child, 6, 0);
        child_pvars->unk_1E0 = pvars->unk_1E0;
        child_pvars->damage.suckable = 1;
        child_pvars->timer_190 = 500;
        child_pvars->unk_1DC = i;
        if (i == 0) {
            if (level_current == 0x1C) vec_set_length(&side_offset, &moby->matrix[1], 1.0f);
            else vec_set_length(&side_offset, &moby->matrix[1], 0.4f);
        } else {
            if (level_current == 0x1C) vec_set_length(&side_offset, &moby->matrix[1], -1.0f);
            else vec_set_length(&side_offset, &moby->matrix[1], -0.4f);
        }
        vec_add_ab(&child->position, &side_offset, &moby->position);
        child->xp = 10;
    }
    moby_killed(moby, 0, 3);
    moby->mode_flags &= ~0x20;
}
/* localdecomp:end func_L08_0039E8C8 */
