#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"

extern s32 splitter_medium_init_us(struct Moby *);
extern void splitter_medium_split_us(struct Moby *);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L08_0039CDC8 */
#include "vu0.h"
extern s32 moby_play_sound_us(s32, s32, void *);
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_follow_parent(struct Moby *, struct Moby *);
extern void moby_lights_from_hero(struct Moby *);
extern s32 challenge_mode_active(void);
extern void moby_anim_cut_us(void *, s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_killed_us(void *, s32, s32);
extern s32 D_001D545C_sda_0039CDC8;
__asm__(".extern D_001D545C_sda_0039CDC8, 4");
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern f32 D_001DA8F8_sda;
__asm__(".extern D_001DA8F8_sda, 4");
extern u8 story_flags_us[];
extern f32 challenge_stat_scale_by_level_us[];

static __inline__ u8 scale_0039E8C8(u8 v) {
    f32 f = v;
    f32 r;
    if (challenge_mode_active() != 0) {
        if (D_001D545C_sda_0039CDC8 != 7 || story_flags_us[0x7B] == 0) {
            r = f * challenge_stat_scale_by_level_us[D_001D545C_sda_0039CDC8];
        } else {
            r = f * D_001DA8F8_sda;
        }
    } else {
        r = f;
    }
    return r;
}

/* Splits the medium enemy: spawns two mobys of class 0x1969 to either side, passing on its target
   settings, then counts the kill and clears flag 0x20. */
void splitter_medium_split_us(struct Moby *a0) {
    struct SplitterMediumVars *st = a0->pvar;
    struct Moby *o;
    struct SplitterMediumVars *ost;
    s32 i;
    vu0_v4 v;

    moby_play_sound_us(0, 0, a0);
    moby_play_sound_us(1, 0, a0);
    for (i = 0; i < 2; i++) {
        o = moby_spawn_us(0x1969, 0x260);
        if (o == 0) continue;
        o->rotation = a0->rotation;
        moby_follow_parent(o, a0);
        o->mode_flags |= 0x20;
        moby_lights_from_hero(o);
        o->mission = a0->mission;
        ost = o->pvar;
        ost->zone_180 = st->zone_180;
        ost->zone_188 = st->zone_188;
        ost->scale_18C = st->scale_18C;
        ost->scale_184 = st->scale_184;
        ost->unk_1C = &ost->walker.radius;
        ost->goal2 = &ost->target_info.position;
        ost->damage2 = &ost->damage;
        ost->damage.hit_delay = 0x1E;
        ost->damage.damage = scale_0039E8C8(ost->damage.damage);
        ost->damage.damage2 = scale_0039E8C8(ost->damage.damage2);
        splitter_medium_init_us(o);
        o->position.z += 0.3f;
        moby_set_state(o, 2, 1);
        moby_anim_cut_us(o, 6, 0);
        ost->unk_1E0 = st->unk_1E0;
        ost->damage.suckable = 1;
        ost->timer_190 = 600;
        ost->unk_1DC = i;
        if (i == 0) {
            if (level_current_us == 0x1C) vec_set_length_us(&v, &a0->matrix[1], 1.0f);
            else vec_set_length_us(&v, &a0->matrix[1], 0.4f);
        } else {
            if (level_current_us == 0x1C) vec_set_length_us(&v, &a0->matrix[1], -1.0f);
            else vec_set_length_us(&v, &a0->matrix[1], -0.4f);
        }
        vec_add_ab(&o->position, &v, &a0->position);
        o->xp = 10;
    }
    moby_killed_us(a0, 0, 3);
    a0->mode_flags &= ~0x20;
}
/* localdecomp:end func_L08_0039CDC8 */
