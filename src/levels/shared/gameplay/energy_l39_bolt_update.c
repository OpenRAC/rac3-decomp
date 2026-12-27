#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_00541F78 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_v4 v;
    /* 0x10 */ s32 owner;
    /* 0x14 */ f32 damage;
    /* 0x18 */ u8 unk_18[0xC];
    /* 0x24 */ s32 age;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 damage_flags;
    /* 0x30 */ s32 shooter_id;
    /* 0x34 */ u8 unk_34[4];
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
} EnergyBoltVars;
extern struct MpHero *mp_local_player;
extern struct CollResult coll_result;
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void player_moby_lists_coll_on(s32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern void player_moby_lists_coll_off(void);
extern void vec_scale(void *, void *, f32);
extern void ball_damage(void *, s32, void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void draw_callback_add(void *, void *);
extern void energy_bolt_burst(f32, void *, u32, u32, u32, u32, u32);
extern void energy_bolt_draw(void);

/* Update of an energy bolt: moves it, damages what it hits (skipping its owner when a shooter id
   is set), bursts in state 1, and removes it after 57 frames. */
void energy_l39_bolt_update(EnergyBoltMoby *moby) {
    EnergyBoltVars *pvars = moby->pvars;
    u8 *skip_moby = (u8 *)moby;
    vu0_v4 next_pos; EnergyBoltDamageRecord damage_record; vu0_v4 push; EnergyBoltDamageRecord hit_record;
    s32 hit, a;
    void *p;

    if (pvars->shooter_id != 0xFFFFFFFF) {
        skip_moby = (u8 *)pvars->owner;
    }
    pvars->age = pvars->age + 1;
    if (pvars->age >= 0x3A) {
        moby_remove(moby);
        return;
    }
    switch (moby->state) {
    case 0:
        pvars->unk_38 = pvars->unk_38 + pvars->unk_3C;
        vec_add_ba(&next_pos, &moby->pos, pvars);
        damage_info_fill(&damage_record, moby, pvars->damage_flags, pvars->damage, pvars);
        damage_record.unk_1A = moby->oclass;
        damage_record.shooter_id = pvars->shooter_id;
        damage_record.unk_18 = 0;
        damage_record.unk_19 = 1;
        a = -1; if (mp_local_player != 0) { a = mp_local_player->team; }
        player_moby_lists_coll_on(a);
        hit = coll_line(&moby->pos, &next_pos, 0, skip_moby, &damage_record);
        player_moby_lists_coll_off();
        if (hit != 0) {
            if (coll_result.moby != 0) {
                if ((s32)coll_result.moby != pvars->owner) {
                    push = pvars->v;
                    vec_scale(&push, &push, 2.0f);
                    skip_moby = ((u8 *)&coll_result.pos);
                    push.w = 5627.9248f;
                    damage_info_fill(&hit_record, moby, pvars->damage_flags, pvars->damage, &push);
                    hit_record.unk_19 = 1;
                    hit_record.unk_1A = moby->oclass;
                    hit_record.unk_14 = 0x10001;
                    hit_record.unk_18 = 0;
                    hit_record.shooter_id = pvars->shooter_id;
                    a = -1; if (mp_local_player != 0) { a = mp_local_player->team; }
                    player_moby_lists_coll_on(a);
                    ball_damage(skip_moby, 0, moby, &hit_record, 1.0f);
                    player_moby_lists_coll_off();
                    moby_set_state(moby, 1, -1);
                    return;
                }
            } else {
                push = pvars->v;
                vec_scale(&push, &push, 3.0f);
                p = (&coll_result.pos);
                push.w = 5627.9248f;
                damage_info_fill(&hit_record, moby, pvars->damage_flags, pvars->damage, &push);
                hit_record.unk_19 = 1;
                hit_record.unk_1A = moby->oclass;
                hit_record.unk_18 = 0;
                hit_record.shooter_id = pvars->shooter_id;
                a = -1; if (mp_local_player != 0) { a = mp_local_player->team; }
                player_moby_lists_coll_on(a);
                ball_damage(p, 0, skip_moby, &hit_record, 2.0f);
                player_moby_lists_coll_off();
                moby_set_state(moby, 1, -1);
                return;
            }
        }
        moby->pos = next_pos;
        vec_scale(&push, pvars, -0.5f);
        qzero(&hit_record);
        break;
    case 1:
        energy_bolt_burst(5.85f, &moby->pos, 0x803B0612, 0x80DA5615, 0x64FFFFFF, 0x507030FF, 0x320000FF);
        moby_remove(moby);
        return;
    default:
        break;
    }
    vec_rotate_axis(moby->unk_E0, moby->unk_E0, moby->unk_D0, 0.0f);
    vec_rotate_axis(moby->unk_C0, moby->unk_C0, moby->unk_D0, 0.0f);
    draw_callback_add(energy_bolt_draw, moby);
}
/* localdecomp:end func_L39_00541F78 */

/* localdecomp:start func_L39_005422E8 */
extern struct Moby *moby_spawn(s32, s32);
extern f32 vec_length(void *);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 rand_range_mp(f32, f32);
extern u8 *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind, s32 spin, void *velocity, f32 unk, s32 delay);
extern s32 moby_play_sound_mp(s32, s32, s32);
extern u8 zero_vector[8];
__asm__(".extern D_L39_0024AE8C, 4");
__asm__(".extern D_L39_0024AE90, 4");
__asm__(".extern D_L39_0024AE94, 4");
__asm__(".extern D_L39_0024AE98, 4");
extern s32 D_L39_0024AE8C;
extern s32 D_L39_0024AE90;
extern s32 D_L39_0024AE94;
extern s32 D_L39_0024AE98;

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ unsigned long unk_38;
} EnergyL39BoltUpdateSource;


/* Fires an energy bolt (class 0xEA7) from a position with a velocity, turned to face along it,
   with two sparkles and the class's sound 0; returns the moby, or 0. color_set 1 picks the
   second pair of trail colors. */
struct Moby *energy_bolt_spawn(EnergyL39BoltUpdateSource *source, f32 damage, f32 *velocity, vu0_q *position, s32 damage_flags, s32 shooter_id, s32 a5, s32 color_set) {
    struct Moby *bolt;
    struct EnergyBoltVars *pvars;
    f32 flash_size;
    f32 h;
    s32 n;
    f32 z;
    unsigned long t;

    n = 10;
    bolt = moby_spawn(0xEA7, 0x80);
    if (bolt != 0) {
        bolt->update_dist = 0xFF;
        bolt->draw_dist = 0xFF;
        bolt->in_view = 1;
        bolt->state = 0;
        pvars = bolt->pvar;
        t = source->unk_38;
        bolt->light = t;
        *(vu0_q *)&bolt->position = *position;
        *(vu0_q *)&pvars->push = *(vu0_q *)velocity;
        *(u8 * *)&pvars->source = source;
        pvars->damage = damage;
        pvars->unk_20 = 0.15f;
        bolt->mode_flags |= 0x208;
        pvars->damage_flags = damage_flags;
        pvars->skip_source = shooter_id;
        pvars->unk_34 = a5;
        h = vec_length(velocity) * 0.8f;
        pvars->phase_step = h;
        pvars->unk_38 = -h;
        bolt->rotation.z = angle_add(fast_atan2(velocity[0], velocity[1]), 1.5707964f);
        bolt->rotation.x = -fast_atan2(vec_length_xy(velocity), velocity[2]);
        mat3_from_euler_vu0(bolt->matrix, &bolt->rotation);
        bolt->mode_flags |= 0x100;
        bolt->opacity = 0x80;
        bolt->scale = 0.0725f;
        pvars->counter = 0;
        flash_size = rand_range_mp(1.5f, 3.0f);
        switch (color_set) {
        case 1: {
            s32 x = D_L39_0024AE94;
            s32 y = D_L39_0024AE98;
            pvars->unk_40 = x;
            pvars->unk_44 = y;
            pvars->spin = x;
            break;
        }
        case 0:
        default: {
            s32 c0 = D_L39_0024AE8C;
            s32 c1 = D_L39_0024AE90;
            pvars->unk_40 = c0;
            pvars->unk_44 = c1;
            pvars->spin = 0x80803010;
            break;
        }
        }
        pvars->extra = color_set;
        z = 0.0f;
        particle_spawn_sparkle(&bolt->position, 12, flash_size * 0.3f, flash_size, pvars->spin, 0, n, zero_vector, z, 0);
        particle_spawn_sparkle(&bolt->position, 12, flash_size * 0.04f, flash_size * 0.4f, -1, 1, -n, zero_vector, z, 0);
        moby_play_sound_mp(0, 0, (s32)bolt);
    }
    return bolt;
}
/* localdecomp:end func_L39_005422E8 */
