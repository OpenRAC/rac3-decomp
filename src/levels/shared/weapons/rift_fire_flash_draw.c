#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_00374630 */
extern s32 timer_tick(void *);
extern void rift_fire_flame_draw(void *);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);

/*
 * Draws the Rift Inducer's muzzle flash (two flames, sparkles, a glow and a star) until the timer
 * in its pvars has run out.
 */
void rift_fire_flash_draw(struct Moby *obj) {
    u8 *pvars = obj->pvar;
    u8 *muzzle_position;

    if (timer_tick(pvars + 84) != 0) {
        return;
    }
    rift_fire_flame_draw(obj);
    rift_fire_flame_draw(obj);
    muzzle_position = pvars + 16;
    fx_billboard(muzzle_position, 49, 0x3F204090, 1, 0.9f, 0.0f, rand_angle());
    fx_billboard(muzzle_position, 49, 0x3F204090, 1, 0.9f, 0.0f, rand_angle());
    fx_billboard(muzzle_position, 11, 0x3F204090, 1, 0.9f, 0.08f, 0.0f);
    fx_billboard(muzzle_position, 65, 0x3F909090, 1, 1.0f, 0.0f, rand_range(30.0f, 60.0f) * DEG_TO_RAD(1.0f));
}
/* localdecomp:end func_L01_00374630 */

LINKER_REMNANT("asm/levels", func_L01_00374770);

/* localdecomp:start func_L01_00374790 */

typedef struct {
    f32 dir_pos[4];   /* 0x00 */
    f32 pad10[4];
    vu0_q color;     /* 0x20 */
    f32 angle;
    s32 unk_34;
    void *owner;      /* 0x38 */
    u8 pad3c[0x4C - 0x3C];
    s32 x4c;
    u8 pad50[4];
    s32 unk_54;
    u8 pad58[4];
    s32 x5c;
    u8 pad60[4];
    s32 unk_64;
    f32 size;         /* 0x68 */
    s32 x6c;
    f32 unk_70;
    f32 unk_74;
    s32 unk_78;
    s32 x7c;
    s32 unk_80;
    u8 pad84[8];
    s32 curve;
    f32 unk_90;
    s32 unk_94;
} R_374790;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;       /* 0x10 */
    u8 unk_20;
    u8 pad21[0xF];
    u8 update_dist;
    u8 pad31;
    s16 draw_dist;
    u16 flags;        /* 0x34 */
    u8 pad36[0x68 - 0x36];
    R_374790 *state;  /* 0x68 */
    u8 pad6c[0x98 - 0x6C];
    s32 collision;
} M_374790;

extern struct Moby *moby_spawn(s32, s32);
extern void gravity_up(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 projectile_curve_acquire(void *, f32, f32, f32, s32);
extern void moby_sounds_stop(void *, s32);
extern struct Hero hero;

/* Spawn the Rift Inducer's rift (class 0x186B) from the gun. */
M_374790 *rift_spawn(void *owner, vu0_q *pos, vu0_q *dir, f32 size) {
    struct Moby *rift = moby_spawn(0x186B, 0x700);
    R_374790 *vars;
    vu0_q *rift_position;
    vu0_q colour;

    if (rift != 0) {
        rift->state = 0;
        rift->draw_dist = 0xFF;
        rift->update_dist = 0xFF;
        rift_position = &rift->position;
        vars = rift->pvar;
        *(vu0_q *)&rift->position = *pos;
        *(vu0_q *)vars = *dir;
        vars->owner = owner;
        vars->angle = rand_angle();
        vars->unk_34 = 0;
        gravity_up(rift_position, &vars->pad10);
        vec_set_length(&vars->pad10, &vars->pad10, 0.1f);
        colour = *(vu0_q *)&hero.body_moby->matrix[1];
        vars->size = size;
        vars->x4c = 0;
        vars->unk_54 = 0;
        vars->x5c = 0;
        vars->unk_78 = 0;
        vars->x7c = 0;
        vars->unk_80 = 0;
        vars->unk_64 = -1;
        vars->unk_70 = 2.25f;
        vars->unk_74 = 2.25f;
        vars->x6c = -1;
        vars->color = colour;
        vars->curve = projectile_curve_acquire(rift, 1.0f, 1.0f, 1.0f, 0);
        vars->unk_90 = rand_range(7.0f, 23.0f);
        vars->unk_94 = 0;
        rift->collision = 0;
        rift->mode_flags = (rift->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(rift, 1);
    }
    return rift;
}
/* localdecomp:end func_L01_00374790 */

/* localdecomp:start func_L01_00374908 */

typedef struct {
    u8 pad0[0x54];
    struct Moby *target;
} S_3738B0m;


/* the six rift slots are reached from the first one: a scalar here, so the compiler leaves its address to the assembler (lui/addiu in one register) */
extern struct Moby *open_rifts;
extern f32 vec_distance_squared(f32 *a0, f32 *a1);

/* Lets an open rift take an enemy as its target. If another open rift already holds that enemy,
   it is handed over only when this rift is closer; otherwise nothing changes. */
void rift_target_take(struct Moby *rift, struct Moby *target) {
    S_3738B0m *vars;
    S_3738B0m *other_vars;
    struct Moby **slot;
    f32 distance;
    s32 i;

    if (rift == 0 || target == 0) {
        return;
    }
    vars = rift->pvar;
    for (i = 0; i < 6; i++) {
        slot = &open_rifts + i;
        if (*slot == 0) {
            continue;
        }
        other_vars = (*slot)->pvar;
        if (other_vars == 0 || other_vars->target != target) {
            continue;
        }
        if (vars == 0) {
            return;
        }
        distance = vec_distance_squared(((f32 *)&rift->position), ((f32 *)&target->position));
        if (distance < vec_distance_squared(((f32 *)&(*slot)->position), ((f32 *)&target->position))) {
            vars->target = target;
            other_vars->target = 0;
        }
        return;
    }
    vars->target = target;
}
/* localdecomp:end func_L01_00374908 */

/* localdecomp:start func_L01_003749E8 */


extern u8 sound_slots_base[];
extern u8 item_weapon_rows[];
extern u8 item_xp[];
extern vu0_v4 hero_position[];
extern vu0_v4 camera_position[];
extern vu0_v4 camera_transform[];
extern vu0_v4 camera_matrix[];
extern struct CollResult coll_result;
extern struct LightSlots light_slots[];
extern u8 zero_vector;
extern u8 *particle_type_textures[];
extern u8 *ball_touched_mobys[];
extern struct WeaponRow weapon_table_l01[];
extern u32 challenge_current_index;
__asm__(".extern D_L01_001D7BE0, 4");

extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern f32 vec_length(void *);
extern void projectile_curve_update(void *, void *, s32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void light_remove(s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern void vec_scale(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage(void *, s32, f32, void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 sphere_frustum_classify(void *, f32);
extern void draw_callback_add(void (*)(void *), void *);
extern void rift_flight_draw(void *);
extern void rift_open_draw(void *);
extern void rift_close_draw(void *);
extern void rift_flight_trail(void *, void *, void *);
extern void rand_direction(void *, f32, f32);
extern void vec3_cross(void *, void *, void *);
extern s32 rift_slots_full(void);
extern void rift_slot_evict(void);
extern void rift_slot_add(void *);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern f32 rand_range_signed(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 moby_is_class_500_to_540(void *);
extern void lightning_bolt_spawn(void *, s32, void *, void *, s32);
extern u8 **moby_linked_moby_ref(void *);
extern f32 vec_spring(void *, void *, void *, f32, f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_update_bounds(void *);
extern f32 vec_distance(void *, void *);
extern s32 challenge_kill_bolts(void);
extern void crate_deactivate(void *);
extern void rift_slot_remove(void *);
extern void projectile_curve_release(void *);
extern void moby_remove(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} RiftFireFlashDrawTbl;

typedef struct {
    /* 0x000 */ u8 pad_00[0x12C];
    /* 0x12C */ s32 unk_12C;
} RiftUpdateVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ vu0_q unk_20;
} RiftFireFlashDrawPos;


/* A Veldin projectile's update (shared by 34 levels): state 0 flies and collides, 1 sets up the 24
 * vector pairs, 2 spawns particles and hunts a target, 3 and 4 wind down. The particle chains are
 * per-instruction VU0 asm with TImode operands, as in L03_003AF848.c. */
void rift_update(struct Moby *self) {
    UpdateState *state = self->pvar;
    u8 *target;
    struct SoundSlot *sound_entry;
    vu0_v4 f[13];
    f32 scale;
    s32 ia, ib, ic, id2, ie, if_, ig;
    s32 n, k, k1, k2, id, life, rint;
    struct Moby *p;
    struct Moby *m;
    struct RiftRecord *q;
    struct MobyClass *cls;
    struct ItemXpRecord *xp;
    f32 zf;

    if (hero_ground_carry_check()) {
        vec_copy_unless_flag((&self->position), (&self->position));
    }

    switch (self->state) {
    case 0:
        f[0] = self->position;
        scale = vec_length(&state->velocity);
        projectile_curve_update(state->effect, state, 0);
        vec_add_ba((&self->position), &state->velocity, (&self->position));
        state->rotation = angle_add(state->rotation, 0.6981317400932312f);
        vec_set_length(&state->directionA, &state->directionA,
                      fast_sin(state->rotation) * 0.05f);
        vec_set_length(&state->directionB, &state->directionB,
                      fast_sin(state->rotation) * 0.05f);
        vec_add_ba(&state->velocity, &state->directionA, &state->velocity);
        vec_add_ba(&state->velocity, &state->directionB, &state->velocity);
        vec_set_length(&state->velocity, &state->velocity, scale);
        vec_set_length(&state->velocity, &state->velocity, scale * 0.9040000438690186f);
        if (self->position.x < 2.0f || 1021.0f < self->position.x ||
            self->position.y < 2.0f || 1021.0f < self->position.y ||
            self->position.z < 2.0f || 1021.0f < self->position.z) {
            if (state->sound != -1) {
                light_remove(state->sound);
            }
            state->sound = -1;
            projectile_curve_release(state->effect);
            moby_remove(self);
            return;
        }
        state->timer++;
        if (coll_line(&f[0], (&self->position), 0, self, 0)) {
            *(vu0_q *)&self->position = *(vu0_q *)((u8 *)&coll_result.pos);
            *(vu0_q *)&f[1] = ((RiftFireFlashDrawPos *)(&coll_result.pos))->unk_20;
            vec_set_length(&f[1], &f[1], 0.5f);
            vec_add_ba((&self->position), (&self->position), &f[1]);
            state->timer = 0;
            moby_set_state(self, 1, -1);
            f[2] = state->velocity;
            vec_scale(&f[2], &f[2], 3.0f);
            f[2].w = 5627.9248046875f;
            zf = 0.0f;
            damage_info_fill(&f[3], self, 0x10000, zf, &f[2]);
            ((HitInfo *)&f[3])->unk_18 = 0;
            ((HitInfo *)&f[3])->unk_19 = 1;
            ((HitInfo *)&f[3])->oclass = (u16)self->oclass;
            if ((u8 *)coll_result.moby != 0) {
                if ((u8 *)coll_result.moby != (u8 *)state->unk_38) {
                    ball_damage(((u8 *)&coll_result.pos), 0, 1.0f, self, &f[3]);
                }
            } else {
                ball_damage(((u8 *)&coll_result.pos), 0, 1.0f, self, &f[3]);
            }
        }
        if (state->sound == -1) {
            state->sound = light_add_floats((&self->position), 5.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            struct LightSlots *row = &light_slots[state->sound];
            *(vu0_v4 *)&row->pos = self->position;
            row->w = 5.0f;
            row->red = 0.45f;
            row->green = 0.2f;
            row->blue = 1.0f;
            row->x = 0;
        }
        f[1] = self->position;
        f[1].w = 0.5f;
        if (sphere_frustum_classify(&f[1], 96.0f) > 0) {
            draw_callback_add(rift_flight_draw, self);
            f[2] = self->position;
            rift_flight_trail(self, &f[2], &f[0]);
        }
        if (state->timer >= 30) {
            state->timer = 0;
            moby_set_state(self, 1, -1);
        }
        return;
    /* State 1 builds the 24 ray directions, takes one of the six rift slots (closing another
       rift if all are in use) and moves on to state 2. */
    case 1: {
        for (ia = 0; ia < 24; ia++) {
            state->phase[ia] = rand_range(0.01745329424738884f, 0.05235987901687622f);
            state->crossScale = state->scale * 0.1f;
            rand_direction(&state->base[ia], 1.0f, 1.0f);
            vec_sub_ab(&f[1], camera_position, (&self->position));
            vec_set_length(&f[1], &f[1], 1.0f);
            vec3_cross(&state->vectors[ia], &state->base[ia], &f[1]);
            vec_set_length(&state->vectors[ia], &state->vectors[ia], state->crossScale);
        }
        if (state->sound != -1) {
            light_remove(state->sound);
        }
        state->sound = -1;
        if (rift_slots_full() && state->target == 0) {
            rift_slot_evict();
        }
        rift_slot_add(self);
        moby_set_state(self, 2, -1);
        return;
    }
    /* State 2 is the open rift: it emits smoke, damages what is near it, picks an enemy and
       draws it in. */
    case 2:
        state->timer++;
        if ((state->target == 0 && state->timer >= 501) ||
            (state->target != 0 && 2500.0f < vec_distance_squared((f32 *)(state->target + 0x10), &self->position.x))) {
            state->timer = 0;
            moby_set_state(self, 3, -1);
        }
        if ((state->target == 0 && 900.0f < vec_distance_squared(&self->position.x, (f32 *)(hero_position))) ||
            (state->target != 0 && 2500.0f < vec_distance_squared((f32 *)(state->target + 0x10), (f32 *)(hero_position)))) {
            state->timer = 0;
            moby_set_state(self, 3, -1);
        }
        state->intensity += 0.005f;
        if (state->intensity > 0.75f) {
            state->intensity = 0.75f;
        }
        if (!sound_slot_active_for_moby(self, state->entry)) {
            state->entry = moby_play_sound(0, 4, self);
        }
        f[1] = self->position;
        f[1].w = 0.5f;
        if (sphere_frustum_classify(&f[1], 96.0f) > 0) {
            f32 puff_start_size, puff_end_min, puff_end_max;
            draw_callback_add(rift_open_draw, self);
            for (ib = 0; ib < 4; ib++) {
                s32 rint;
                s32 life;
                struct Particle *p;
                rint = (s32)rand_range_signed(2.0f, 5.0f);
                rand_direction(&f[2], state->scale, state->scale * 2.200000047683716f);
                {
                    vu0_q x, y, c;
                    __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_q *)&self->position));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&f[10]) : "j"(c));
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&f[2]));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&self->position));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&f[2]) : "j"(x));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&f[2]));
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&f[10]));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(c) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&f[3]) : "j"(c));
                }
                vec_set_length(&f[3], &f[3],
                              rand_range(state->scale + state->scale, state->scale * 2.700000047683716f) *
                                  0.020000001415610313f);
                life = rand_int(20, 25) * 5;
                life = life + 2;
                life = life / 6;
                p = particle_spawn_sprite(&f[2], &f[3], life, 0x804040, rint, 0, 0x7F,
                                      state->scale * 0.800000011920929f * 210000.0f,
                                      rand_range(state->scale * 0.30000001192092896f, state->scale * 0.5f) * 210000.0f,
                                      0.0f, 6);
                if (p != 0) {
                    p->texture = *particle_type_textures[23];
                }
            }
            puff_start_size = state->scale * 0.800000011920929f;
            puff_end_min = state->scale * 0.4000000059604645f;
            puff_end_max = state->scale * 0.6000000238418579f;
            gravity_up((&self->position), &f[4]);
            vec_set_length(&f[4], &f[4], -5.0f);
            vec_add_ab(&f[5], (&self->position), &f[4]);
            if (coll_line((&self->position), &f[5], 0, self, 0)) {
                *(vu0_q *)&f[2] = *(vu0_q *)&((RiftFireFlashDrawPos *)(&coll_result.pos))->unk_20;
                *(vu0_q *)&f[3] = *(vu0_q *)((u8 *)&coll_result.pos);
                vec_set_length(&f[2], &f[2], 0.05f);
                vec_add_ba(&f[3], &f[3], &f[2]);
                vec_set_length(&f[2], &f[2], 1.0f);
                vec_sub_ab(&f[6], camera_transform, (&self->position));
                vec3_cross(&f[7], &f[6], &f[2]);
                vec_set_length(&f[7], &f[7],
                              rand_range(state->scale + state->scale, state->scale * 3.0f));
                for (ic = 0; ic < 5; ic++) {
                s32 rint;
                s32 life;
                struct Particle *p;
                    rint = (s32)rand_range_signed(2.0f, 5.0f);
                    vec_rotate_axis(&f[8], &f[7], &f[2], rand_angle());
                    {
                        vu0_q x, y, c;
                        __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_q *)&self->position));
                        *(vu0_q *)&f[11] = c;
                        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&f[8]));
                        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&f[3]));
                        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                        *(vu0_q *)&f[8] = x;
                        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&f[8]));
                        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&f[11]));
                        __asm__("vsub.xyz %0, %1, %2" : "=j"(c) : "j"(x), "j"(y));
                        __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&f[9]) : "j"(c));
                    }
                    vec_set_length(&f[9], &f[9], state->scale * 4.0f * 0.020000001415610313f);
                    life = rand_int(20, 25) * 5;
                life = life + 2;
                life = life / 6;
                    p = particle_spawn_sprite(&f[8], &f[9], life, 0x404040, rint, 0, 0x7F,
                                          puff_start_size * 210000.0f,
                                          rand_range(puff_end_min, puff_end_max) * 210000.0f, 0.0f, 6);
                    if (p != 0) {
                        p->texture = *particle_type_textures[23];
                        if (ic == 3) {
                            p->blend = 0x44;
                        }
                    }
                    if (ic == 3) {
                        if (rand_below(2)) {
                            f32 s;
                            s32 col;
                            struct Particle *p2;
                            s = rand_range(0.05999999865889549f, 0.12999999523162842f);
                            col = rand_below(3) ? 0x263438 : 0x273538;
                            vec_set_length(&f[9], &f[9], 0.1300000101327896f);
                            n = rand_int(15, 20);
                            p2 = particle_spawn_sprite(&f[8], &f[9], (n * 5 + 2) / 6, col, -2, 0x7F, 0x7F,
                                                  s * 210000.0f, s * 210000.0f,
                                                  0.006240000482648611f, 0);
                            if (p2 != 0) {
                                p2->texture = (particle_type_textures[0x61])[rand_below(3) + 0xA];
                                p2->blend = 0x44;
                            }
                        }
                    }
                }
            }
            vec_set_length(&f[2], camera_matrix, -0.05000000074505806f);
            vec_add_ba(&f[3], camera_matrix, (&self->position));
            vec_add_ab(&f[3], &f[3], &f[2]);
            vec_set_length(&f[6], &camera_matrix[2],
                          rand_range(state->scale + state->scale, state->scale * 3.0f));
            for (id2 = 0; id2 < 5; id2++) {
                s32 rint;
                s32 life;
                struct Particle *p;
                rint = (s32)rand_range_signed(2.0f, 5.0f);
                vec_rotate_axis(&f[7], &f[6], &f[2], rand_angle());
                {
                    vu0_q x, y, c;
                    __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_q *)&self->position));
                    *(vu0_q *)&f[12] = c;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&f[7]));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&f[3]));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    *(vu0_q *)&f[7] = x;
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&f[7]));
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)&f[12]));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(c) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&f[8]) : "j"(c));
                }
                vec_set_length(&f[8], &f[8], state->scale * 4.0f * 0.020000001415610313f);
                life = rand_int(20, 25) * 5;
                life = life + 2;
                life = life / 6;
                p = particle_spawn_sprite(&f[7], &f[8], life, 0x404040, rint, 0, 0x7F,
                                      puff_start_size * 210000.0f,
                                      rand_range(puff_end_min, puff_end_max) * 210000.0f, 0.0f, 6);
                if (p != 0) {
                    p->texture = *particle_type_textures[23];
                    if (id2 == 3) {
                        p->blend = 0x44;
                    }
                }
            }
        }
        if ((weapon_table_l01 + item_weapon_rows[0x5F])->level >= 4) {
            n = ball_damage((&self->position), 1, state->scale + 4.5f, (void *)(s32)hero.body_moby, 0);
            if (n > 0) {
                u8 **tbl = ball_touched_mobys;
                for (k1 = n; k1 != 0; k1--, tbl++) {
                    struct Moby *m;
                    struct MobyClass *cls;
                    s32 id, cc;
                    struct DamageRecord *q;
                    m = *tbl;
                    if (m == 0) {
                        continue;
                    }
                    cls = (struct MobyClass *)m->pclass;
                    if (cls == 0 || cls->kind != 5) {
                        if (!moby_is_class_500_to_540(m)) {
                            continue;
                        }
                        m = *tbl;
                    }
                    id = m->oclass;
                    if (id == 0x1F8) {
                        continue;
                    }
                    if (id == 0x1699) {
                        continue;
                    }
                    cc = 0x165C;
                    if (id == cc) {
                        continue;
                    }
                    cc = 0x1612;
                    if (id == cc) {
                        continue;
                    }
                    cc = 0x16FA;
                    if (id == cc) {
                        continue;
                    }
                    cc = 0x16CB;
                    if (id == cc) {
                        continue;
                    }
                    if (m->mode_flags & 2) {
                        continue;
                    }
                    q = moby_damage_record(m);
                    if (q == 0 || q->riftable == 0) {
                        continue;
                    }
                    zf = 0.0f;
                    if (!(zf < q->health)) {
                        continue;
                    }
                    if (rand_below(0x12) == 0) {
                        *(vu0_q *)&f[2] = ((RiftFireFlashDrawTbl *)(*tbl))->unk_10;
                        lightning_bolt_spawn(*tbl, 0x800530, &f[2], self, 0);
                    }
                }
            }
        }
        target = state->target;
        if (target == 0) {
            s32 found;
                        found = ball_damage((&self->position), 1, state->scale + 9.0f, (void *)(s32)hero.body_moby, 0);
            for (k2 = 0; k2 < found; k2++) {
                struct Moby *m;
                struct MobyClass *cls;
                s32 id, cc;
                struct DamageRecord *q;
                m = ball_touched_mobys[k2];
                if (m == 0) {
                    continue;
                }
                cls = (struct MobyClass *)m->pclass;
                if (cls == 0 || cls->kind != 5) {
                    if (!moby_is_class_500_to_540(m)) {
                        continue;
                    }
                    m = ball_touched_mobys[k2];
                    cc = 0x1F8;
                } else {
                    cc = 0x1F8;
                }
                id = m->oclass;
                if (id == cc) {
                    continue;
                }
                if (id == 0x1699 || id == 0x165C || id == 0x1612 || id == 0x16FA ||
                    id == 0x16CB) {
                    continue;
                }
                if (m->mode_flags & 2) {
                    continue;
                }
                q = moby_damage_record(m);
                if (((struct Moby *)ball_touched_mobys[k2])->oclass == 0x1BF5 && q != 0) {
                    f32 d = q->health;
                    if (0.0f < d &&
                        d <= ((weapon_table_l01 + item_weapon_rows[0x5F])->damage * state->scale) * 2.0f) {
                        q->swallowed = 1;
                        return;
                    }
                }
                if (moby_is_class_500_to_540(ball_touched_mobys[k2])) {
                    state->target = ball_touched_mobys[k2];
                    f[2] = state->velocity;
                    vec_scale(&f[2], &f[2], 3.0f);
                    f[2].w = 5627.9248046875f;
                    damage_info_fill(&f[3], self, 0x10000, 1.0f, &f[2]);
                    ((HitInfo *)&f[3])->unk_19 = 1;
                    ((HitInfo *)&f[3])->oclass = (u16)self->oclass;
                    ((HitInfo *)&f[3])->unk_18 = 0;
                    ball_damage(ball_touched_mobys[k2] + 0x10, 0, 1.0f, self, &f[3]);
                    return;
                }
                if (q == 0 || q->riftable == 0) {
                    continue;
                }
                if (!(0.0f < q->health) || q->swallowed != 0) {
                    continue;
                }
                if (!(q->health <= ((weapon_table_l01 + item_weapon_rows[0x5F])->damage * state->scale) * 2.0f)) {
                    continue;
                }
                {
                    u8 **joint_list = moby_linked_moby_ref(ball_touched_mobys[k2]);
                    if (joint_list != 0) {
                        u8 **list = joint_list;
                        for (ie = 0; ie < 4; ie++, list++) {
                            if (*list != 0) {
                                struct DamageRecord *r = moby_damage_record(*list);
                                if (r != 0) {
                                    r->swallowed = 1;
                                }
                            }
                        }
                    }
                }
                rift_target_take((struct Moby *)self, (struct Moby *)ball_touched_mobys[k2]);
                if (state->target != ball_touched_mobys[k2]) {
                    return;
                }
                f[2] = state->velocity;
                vec_scale(&f[2], &f[2], 3.0f);
                f[2].w = 5627.9248046875f;
                damage_info_fill(&f[3], self, 0x10000, 0.0f, &f[2]);
                ((HitInfo *)&f[3])->unk_19 = 1;
                ((HitInfo *)&f[3])->oclass = (u16)self->oclass;
                ((HitInfo *)&f[3])->unk_18 = 0;
                ball_damage(ball_touched_mobys[k2] + 0x10, 0, 1.0f, self, &f[3]);
                return;
            }
            return;
        }
        {
        struct DamageRecord *target_record = moby_damage_record(target);
        if (target_record == 0) {
            state->target = 0;
            return;
        }
        if (target_record->swallowed != 0) {
            state->target = 0;
            return;
        }
        }
        /* The held enemy and up to four mobys listed with it are pulled toward the rift while
           spinning and shrinking. */
        ((struct Moby *)state->target)->mode_flags |= 2;
        vec_spring(state->target + 0x10, (&self->position), state->rate,
                          state->unk_90 * state->scale * 1.5f * 0.0004000000189989805f,
                          state->unk_90 * state->scale * 1.5f * 0.0004000000189989805f,
                          state->unk_90 * state->scale * 1.5f * 0.020000001415610313f);
        {
        u8 **joint_mobys = moby_linked_moby_ref(state->target);
        if (joint_mobys != 0) {
            u8 **tbl = joint_mobys;
            for (if_ = 0; if_ < 4; if_++, tbl++) {
                if (*tbl != 0) {
                    vec_spring(*tbl + 0x10, (&self->position), state->rate2,
                                      state->unk_90 * state->scale * 1.5f * 0.0004000000189989805f,
                                      state->unk_90 * state->scale * 1.5f * 0.0004000000189989805f,
                                      state->unk_90 * state->scale * 1.5f * 0.020000001415610313f);
                    ((struct RiftTbl *)*tbl)->angle3 = angle_add(((struct RiftTbl *)*tbl)->angle3, 0.30000001192092896f);
                    ((struct RiftTbl *)*tbl)->angle = angle_add(((struct RiftTbl *)*tbl)->angle, 0.10000000149011612f);
                    ((struct RiftTbl *)*tbl)->angle2 = angle_add(((struct RiftTbl *)*tbl)->angle2, -0.20000000298023224f);
                    ((struct RiftTbl *)*tbl)->unk_2C = ((struct RiftTbl *)*tbl)->unk_2C * 0.9519999623298645f;
                    mat3_from_euler_vu0(*tbl + 0xC0, *tbl + 0xF0);
                }
            }
        }
        }
        if (state->counter < 30) {
            ((struct Moby *)state->target)->scale = ((struct Moby *)state->target)->scale * 0.9900000095367432f;
            state->counter++;
        }
        ((struct Moby *)state->target)->rotation.z = angle_add(((struct Moby *)state->target)->rotation.z, 0.30000001192092896f);
        ((struct Moby *)state->target)->rotation.x = angle_add(((struct Moby *)state->target)->rotation.x, 0.10000000149011612f);
        ((struct Moby *)state->target)->rotation.y = angle_add(((struct Moby *)state->target)->rotation.y, -0.20000000298023224f);
        mat3_from_euler_vu0(state->target + 0xC0, state->target + 0xF0);
        moby_update_bounds(state->target);
        if (!(vec_distance(state->target + 0x10, (&self->position)) < 0.10000000149011612f)) {
            return;
        }
        ((struct Moby *)state->target)->mode_flags &= 0xFFFD;
        q = moby_damage_record(state->target);
        if (q != 0) {
            if (challenge_current_index < 0x29) {
                if (challenge_current_index != 9) {
                    n = challenge_kill_bolts();
                    xp = item_xp;
                    xp->unk_17C += n;
                }
            } else {
                if (challenge_current_index != 9) {
                    struct ItemXpRecord *xp_high;
                    xp_high = item_xp;
                    xp_high->unk_17C += ((struct Moby *)state->target)->xp;
                }
            }
            moby_play_sound(2, 0, self);
            q->unk_2E = 1;
        }
        if (moby_is_class_500_to_540(state->target)) {
            p = state->target;
            qzero(&p->rotation);
            p->hit = 0xFF;
            p->scale = p->pclass->scale;
            ((RiftUpdateVars *)p->pvar)->unk_12C = 0;
            crate_deactivate(p);
        }
        state->target = 0;
        for (ig = 0; ig < 3; ig++) {
            struct Particle *p;
            p = particle_spawn_sprite((&self->position), &zero_vector, 0x11, 0x204080, 5, 0, 0x7F,
                                  state->scale * 3.5f * 210000.0f,
                                  state->scale * 0.20000000298023224f * 210000.0f, 0.0f, 6);
            if (p != 0) {
                p->texture = *particle_type_textures[0x59];
            }
        }
        return;
    case 3: {
        u8 *held_target = state->target;
        if (held_target != 0) {
            if (2500.0f < vec_distance_squared((f32 *)(held_target + 0x10), &self->position.x)) {
                ((struct Moby *)state->target)->mode_flags &= 0xFFFD;
                {
                struct DamageRecord *held_record = moby_damage_record(state->target);
                if (held_record != 0) {
                    held_record->swallowed = 1;
                }
                }
            } else {
                self->state = 2;
                state->timer = 0;
            }
        }
        if (++state->timer < 18) {
            draw_callback_add(rift_close_draw, self);
            return;
        }
        }
        break;
    case 4: {
        /* z is set only when a target is held; the sound call below is reached only when none is
         * (that branch resets the timer, so the < 18 test returns), so z is read unset there. Retail
         * schedules the call's second argument as a register that dies, which a literal 0 does not
         * give. Precedent for passing an unset local to a call: rac2's matched func_003116E8
         * (rac2 src/game/0030F7B0.c) passes the unset `member` on its group == 255 path. */
        s32 z;
        if (state->target != 0) {
            self->state = 2;
            state->timer = z = 0;
        }
        if (++state->timer < 18) {
            goto callback;
        }
        moby_play_sound(1, z, self);
        }
        break;
    default:
        return;
    }

    if (state->entry != -1) {
        sound_entry = sound_slots_base + state->entry * 0x80;
        if (sound_entry->owner == self && sound_entry->state != 0) {
            sound_stop(state->entry);
        }
    }
    state->entry = -1;
    rift_slot_remove(self);
destroy:
    projectile_curve_release(state->effect);
    moby_remove(self);
    return;

callback:
    draw_callback_add(rift_close_draw, self);
}
/* localdecomp:end func_L01_003749E8 */

LINKER_REMNANT("asm/levels", func_L01_00376170);
