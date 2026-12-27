#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/ember_shot_update.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L40_004179D0 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ u8 *pvar;
    /* 0x6C */ u8 unk_6C[0x3E];
    /* 0xAA */ u16 unk_AA;
} EmberShotMoby;
typedef struct {
    /* 0x00 */ vu0_v4 vel;
    /* 0x10 */ u8 unk_10[0x1C];
    /* 0x2C */ s32 shooter;
    /* 0x30 */ s32 curve_slot;
    /* 0x34 */ f32 damage_amount;
} EmberShotVars;
typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ u8 unk_10[8];
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 state;
    /* 0x1A */ u16 unk_1A;
    /* 0x1C */ u8 unk_1C[0x14];
} EmberShotDamage;

extern struct CollResult coll_result;
extern void func_L19_003B1A70(s32, void *, s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_scale(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void ball_damage(void *, s32, void *, void *, f32);
extern void projectile_curve_release(s32);
extern void moby_remove(void *);
void ember_shot_trail_emit(struct Moby *, vu0_v4 *, vu0_v4 *);

/* from this repository's `campaign_ember_shot_update` (the same shot, story version) */
/*
 * Update of a fiery shot moby (a copy of the campaign's shot, `campaign_ember_shot_update`): state
 * 1 moves it by its velocity, frees it past the map edge (2 to 1021) or when its curve ends, and
 * on a hit (coll_line) moves it to the hit point, sets state 2 and applies area damage
 * (ball_damage, 0.3 against units, 0.6 otherwise). State 2 spawns the explosion and removes it.
 * Each frame it also leaves the ember trail.
 * @param m the shot moby.
 */
void ember_shot_update(EmberShotMoby *moby) {
    s32 state = moby->state;
    EmberShotVars *pvar = (EmberShotVars *)moby->pvar;
    vu0_v4 previous_pos;
    vu0_v4 scratch;
    EmberShotDamage damage;

    switch (state) {
    case 1: {
        vu0_v4 *old_pos = &previous_pos;
        *old_pos = moby->pos;
        vec_add_ba(&moby->pos, &pvar->vel, &moby->pos);
        func_L19_003B1A70(pvar->curve_slot, pvar, 0);
        if (moby->pos.x < 2.0f || 1021.0f < moby->pos.x || moby->pos.y < 2.0f || 1021.0f < moby->pos.y ||
            moby->pos.z < 2.0f || 1021.0f < moby->pos.z) {
            projectile_curve_release(pvar->curve_slot);
            moby_remove(moby);
            return;
        }
        if (coll_line(old_pos, &moby->pos, 0, moby, 0)) {
            vu0_v4 *hit_point = &coll_result.pos;

            moby->pos = *hit_point;
            moby->state = 2;
            scratch = pvar->vel;
            vec_scale(&scratch, &scratch, 0.5f);
            scratch.w = 5627.925f;
            damage_info_fill(&damage, moby, 0x10001, pvar->damage_amount, &scratch);
            damage.state = state;
            damage.unk_1A = moby->unk_AA;
            damage.unk_18 = 0;
            if (coll_result.moby != 0) {
                if ((s32)coll_result.moby != pvar->shooter) ball_damage(hit_point, 0, moby, &damage, 0.3f);
            } else {
                ball_damage(hit_point, 0, moby, &damage, 0.6f);
            }
        }
        break;
    }
    case 2:
        explosion_spawn((u8 *)&moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0, 0, 0.25f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 1, 0, 1, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0x8FFF,
                          0xFF6430, 0x7FFFA060, 0x280000FF, 0xFF6430, 0);
        projectile_curve_release(pvar->curve_slot);
        moby_remove(moby);
        return;
    }
    scratch = moby->pos;
    ember_shot_trail_emit(moby, &scratch, &previous_pos);
}
/* localdecomp:end func_L40_004179D0 */

/* localdecomp:start func_L40_00417CC0 */
#include "vu0.h"

extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern void gravity_up_at_mp(void *, void *, s32);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern s32 mp_rand(void);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 particle_texture_table[];
extern u8 ranger_debris_pieces[1];

#define RANDF(lo, hi) ({ f32 _lo = (lo), _hi = (hi); func_L39_005B4410(_lo, _hi); })
#define JITTER(c, r) ({ f32 _c = (c), _r = (r); func_L39_005B4468(_c, _r); })
#define RANDI(lo, hi) ({ s32 _lo = (lo), _hi = (hi); func_L39_005B43C8(_lo, _hi); })

/*
 * Emits the trail of an ember shot: ember particles every 0.1 along the segment from the previous
 * to the current position, and 50 flame particles round the shot.
 * @param self the shot moby.
 * @param a1 the current position.
 * @param a2 the previous position.
 */
void ember_shot_trail_emit(struct Moby *moby, vu0_v4 *now, vu0_v4 *before) {
    vu0_v4 current;
    vu0_v4 previous;
    vu0_v4 particle_velocity;
    vu0_v4 emit_pos;
    vu0_v4 step;
    vu0_v4 up;
    vu0_v4 flame_pos;
    struct EmberShotTrailEmitVars *pvar;
    s32 ember_count;
    s32 i;
    s32 j;
    f32 travel;

    current = *now;
    pvar = moby->pvar;
    previous = *before;
    travel = vec_length(pvar);
    emit_pos = previous;
    vec_sub_ab(&step, &current, &previous);
    ember_count = (s32)(travel / 0.1f);
    vec_set_length(&step, &step, travel / (f32)ember_count);
    gravity_up_at_mp(&moby->position, &up, 1);
    for (i = 0; i < ember_count; i++) {
        s32 spin;
        s32 k;
        s32 alpha;
        s32 color;
        u8 *p;
        struct EmberShotTrailEmitParticleTable *particle_table = (struct EmberShotTrailEmitParticleTable *)particle_texture_table;
        {
            f32 sf = JITTER(1.0f, 3.0f);
            spin = (s32)sf;
        }
        {
            f32 sp = -(RANDF(0.1f, 0.2f) * 0.020000001f);
            vec_scale(&particle_velocity, &up, sp);
        }
        k = RANDI(6, 9);
        if (mp_rand() & 2) {
            alpha = 0x60;
            color = 0xBB7F40;
        } else {
            alpha = 0x7F;
            color = 0xFF4040;
        }
        p = particle_spawn_ember(&emit_pos, &particle_velocity, (k * 5 + 2) / 6, alpha, color, spin, 1050.0f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&emit_pos, &emit_pos, &step);
        if (p != 0) {
            p[2] = (((u8 *)particle_table->unk_184))[7];
            p[3] = (alpha == 0x60) ? 0x48 : 0x44;
        }
    }
    for (j = 0; j < 50; j++) {
        f32 size;
        s32 k;
        u8 *p;
        struct EmberShotTrailEmitParticleTable *particle_table = (struct EmberShotTrailEmitParticleTable *)particle_texture_table;
        vu0_v4 *q = &flame_pos;
        vec3_lerp(q, pvar->unk_10, &moby->position, RANDF(0.0f, 1.0f));
        k = rand_below_mp(0xFF);
        size = RANDF(0.2f, 0.35f);
        flame_pos.x += JITTER(0.0f, 0.02f);
        flame_pos.y += JITTER(0.0f, 0.02f);
        flame_pos.z += JITTER(0.0f, 0.02f);
        p = particle_spawn_flame(q, ranger_debris_pieces, 7, 0xFF1010, k, 0x30, 0, size * 210000.0f, size * 0.2f * 210000.0f, 0.0f, 0);
        if (p != 0) {
            p[2] = *(u8 *)particle_table->unk_16C;
        }
        size *= 0.5f;
        p = particle_spawn_flame(&flame_pos, ranger_debris_pieces, 7, 0x808080, k, 0x30, 0, size * 210000.0f, size * 0.2f * 210000.0f, 0.0f, 0);
        if (p != 0) {
            p[2] = *(u8 *)particle_table->unk_16C;
        }
    }
}
/* localdecomp:end func_L40_00417CC0 */
