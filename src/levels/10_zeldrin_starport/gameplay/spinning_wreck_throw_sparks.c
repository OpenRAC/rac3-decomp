#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/zeldrin_starport_records.h"
#include "structs/sound.h"
#include "structs/globals_movie.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L10_003C7C28 */
__asm__(".extern D_L10_001DE91C, 4");
extern f32 spinning_breakable_forward_turn_step;
extern u8 sound_slots_base[];
extern u8 zero_vector_zeldrin[8];
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern f32 angle_wrap_front(f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void moby_remove(void *);

/* Update for a spinning breakable: keeps a looping sound and turns about its second axis with
   increasing angle. On damage it stops the sound, throws debris, leaves a class 0x1EC9 moby in
   its place and removes itself. */
void spinning_breakable_forward_update(struct Moby *moby) {
    struct SpinningBreakableVars *pvars = moby->pvar;
    s32 sound_slot;
    struct SoundSlot *slot;

    {
        s32 k = pvars->sound_slot;
        if (k == -1 || (slot = (struct SoundSlot *)(sound_slots_base + (k << 7)))->owner != moby || slot->state == 0) {
            pvars->sound_slot = moby_play_sound(1, 4, moby);
        }
    }
    moby->rotation.y = angle_wrap_front(moby->rotation.y + spinning_breakable_forward_turn_step);
    if (damage_queue_get(moby, -1, 0) != 0) {
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            slot = (struct SoundSlot *)(sound_slots_base + (sound_slot << 7));
            if (slot->owner == moby && slot->state != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound_slot = -1;
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0x1F, zero_vector_zeldrin, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        *(s32 *)&moby->rotation.x = 0;
        *(s32 *)&moby->rotation.z = 0;
        moby_spawn_at_moby(moby, 0x1EC9, 0);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L10_003C7C28 */

/* localdecomp:start func_L10_003C7DA0 */
__asm__(".extern D_L10_001DE920, 4");
extern f32 spinning_breakable_reverse_turn_step;

/* Update for a spinning breakable: keeps a looping sound and turns about its second axis with
   decreasing angle. On damage it stops the sound, throws debris, leaves a class 0x1ECA moby in
   its place and removes itself. */
void spinning_breakable_reverse_update(struct Moby *moby) {
    struct SpinningBreakableVars *pvars = moby->pvar;
    s32 sound_slot;
    struct SoundSlot *slot;

    {
        s32 k = pvars->sound_slot;
        if (k == -1 || (slot = (struct SoundSlot *)(sound_slots_base + (k << 7)))->owner != moby || slot->state == 0) {
            pvars->sound_slot = moby_play_sound(1, 4, moby);
        }
    }
    moby->rotation.y = angle_wrap_front(moby->rotation.y - spinning_breakable_reverse_turn_step);
    if (damage_queue_get(moby, -1, 0) != 0) {
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            slot = (struct SoundSlot *)(sound_slots_base + (sound_slot << 7));
            if (slot->owner == moby && slot->state != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound_slot = -1;
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0x1F, zero_vector_zeldrin, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        *(s32 *)&moby->rotation.x = 0;
        *(s32 *)&moby->rotation.z = 0;
        moby_spawn_at_moby(moby, 0x1ECA, 0);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L10_003C7DA0 */

/* localdecomp:start func_L10_003C7F18 */
__asm__(".extern D_L10_001DE924, 4");
__asm__(".extern D_L10_001DE928, 4");
__asm__(".extern D_L10_001DE92C, 4");
extern f32 spinning_debris_spark_jitter;
extern f32 spinning_debris_spark_speed;
extern f32 spinning_debris_spark_gravity;
extern f32 rand_range(f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void rand_direction(void *, f32, f32);
extern void vec_scale(void *, void *, f32);
extern void particle_spawn_glare(void *, void *, s32, f32);

/* Throws two glare particles from the moby along the direction at pvars+0, turned by a random
   angle of up to 45 degrees about the moby's second axis and jittered. */
void spinning_wreck_throw_sparks(struct Moby *moby) {
    struct SpinningWreckThrowSparksVars *pvars = moby->pvar;
    vu0_v4 direction;
    vu0_v4 origin;
    vu0_v4 velocity;
    s32 i;
    f32 angle;

    angle = rand_range(0.7853982f, -0.7853982f);
    vec_rotate_axis(&direction, pvars, &moby->matrix[1], angle);
    origin = *(vu0_v4 *)&moby->position;
    for (i = 0; i < 2; i++) {
        rand_direction(&velocity, spinning_debris_spark_jitter, spinning_debris_spark_jitter);
        vec_add_ab(&velocity, &velocity, &direction);
        vec_scale(&velocity, &velocity, rand_range(spinning_debris_spark_speed * 0.75f, spinning_debris_spark_speed * 1.25f) * 0.020000001f);
        particle_spawn_glare(&origin, &velocity, 0x32, spinning_debris_spark_gravity * 0.00040000002f);
    }
}
/* localdecomp:end func_L10_003C7F18 */

/* localdecomp:start func_L10_003C8048 */
__asm__(".extern D_L10_001DE930, 4");
__asm__(".extern D_L10_001DE934, 4");
__asm__(".extern D_L10_001DE938, 4");
extern f32 spinning_debris_forward_turn_step;
extern s32 spinning_debris_forward_spark_cooldown;
extern s32 spinning_debris_forward_spark_chance;
extern u8 hero_position[];
extern f32 vec3_dot(void *, void *);
extern s32 rand_int(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick(void *);
extern void bolts_drop_level(void *, s32, f32);
extern s32 rand_below(s32);
extern void spinning_wreck_throw_sparks(struct Moby *);

/* Update for a short-lived spinning object: picks a spark direction facing the hero's side, then
   tumbles about its second axis with increasing angle, slowing as its 200 to 400 frame life (at
   60 Hz) runs out and throwing sparks early on. Drops bolts when the time is up. */
void spinning_debris_forward_update(struct Moby *moby) {
    struct SpinningVars *pvars = moby->pvar;
    vu0_v4 to_hero;
    s32 duration;
    f32 remaining;

    switch (moby->state) {
    case 0:
        vec_sub_ba(&to_hero, hero_position, &moby->position);
        if (vec3_dot(&to_hero, &moby->matrix[2]) > 0.0f) {
            *(vu0_v4 *)&pvars->unk_00 = *(vu0_v4 *)&moby->matrix[2];
        } else {
            vec_scale(pvars, &moby->matrix[2], -1.0f);
        }
        duration = rand_int(200, 400);
        pvars->timer2 = 0;
        pvars->duration = duration;
        pvars->timer = (duration * 5 + 2) / 6;
        pvars->unk_18 = rand_range(0.68f, 0.72000003f);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (timer_tick(&pvars->timer) != 0) {
            bolts_drop_level(moby, 1, 0.0f);
            moby_set_state(moby, 2, -1);
        }
        if (timer_tick(&pvars->timer2) != 0) {
            remaining = (f32)pvars->timer / (f32)((pvars->duration * 5 + 2) / 6);
            if (pvars->unk_18 < remaining && rand_below(spinning_debris_forward_spark_chance) == 0) {
                pvars->timer2 = (spinning_debris_forward_spark_cooldown * 5 + 2) / 6;
                spinning_wreck_throw_sparks(moby);
            }
            moby->rotation.y = angle_wrap_front(moby->rotation.y + spinning_debris_forward_turn_step * remaining);
        }
        break;
    }
    moby->hit = 0xFF;
}
/* localdecomp:end func_L10_003C8048 */

/* localdecomp:start func_L10_003C8238 */
__asm__(".extern D_L10_001DE93C, 4");
__asm__(".extern D_L10_001DE940, 4");
__asm__(".extern D_L10_001DE944, 4");
extern f32 spinning_debris_reverse_turn_step;
extern s32 spinning_debris_reverse_spark_cooldown;
extern s32 spinning_debris_reverse_spark_chance;

/* Update for a short-lived spinning object: picks a spark direction facing the hero's side, then
   tumbles about its second axis with decreasing angle, slowing as its 200 to 400 frame life (at
   60 Hz) runs out and throwing sparks early on. Drops bolts when the time is up. */
void spinning_debris_reverse_update(struct Moby *moby) {
    struct SpinningVars *pvars = moby->pvar;
    vu0_v4 to_hero;
    s32 duration;
    f32 remaining;

    switch (moby->state) {
    case 0:
        vec_sub_ba(&to_hero, hero_position, &moby->position);
        if (vec3_dot(&to_hero, &moby->matrix[2]) > 0.0f) {
            *(vu0_v4 *)&pvars->unk_00 = *(vu0_v4 *)&moby->matrix[2];
        } else {
            vec_scale(pvars, &moby->matrix[2], -1.0f);
        }
        duration = rand_int(200, 400);
        pvars->timer2 = 0;
        pvars->duration = duration;
        pvars->timer = (duration * 5 + 2) / 6;
        pvars->unk_18 = rand_range(0.68f, 0.72000003f);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (timer_tick(&pvars->timer) != 0) {
            bolts_drop_level(moby, 1, 0.0f);
            moby_set_state(moby, 2, -1);
        }
        if (timer_tick(&pvars->timer2) != 0) {
            remaining = (f32)pvars->timer / (f32)((pvars->duration * 5 + 2) / 6);
            if (pvars->unk_18 < remaining && rand_below(spinning_debris_reverse_spark_chance) == 0) {
                pvars->timer2 = (spinning_debris_reverse_spark_cooldown * 5 + 2) / 6;
                spinning_wreck_throw_sparks(moby);
            }
            moby->rotation.y = angle_wrap_front(moby->rotation.y - spinning_debris_reverse_turn_step * remaining);
        }
        break;
    }
    moby->hit = 0xFF;
}
/* localdecomp:end func_L10_003C8238 */

/* localdecomp:start func_L10_003C8428 */
#include "vu0.h"
__asm__(".extern D_L10_001DE948, 4");
__asm__(".extern D_L10_001DE94C, 4");
__asm__(".extern D_L10_001DE950, 4");
__asm__(".extern D_L10_001DE954, 4");
extern f32 exploding_breakable_point_x_starport;
extern f32 exploding_breakable_point_y_starport;
extern f32 exploding_breakable_point_z_starport;
extern f32 exploding_breakable_explosion_scale_starport;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Update for a breakable prop: on damage it throws debris, sprays particles from a point on it,
   sets off a small explosion, drops bolts and removes itself. */
void exploding_breakable_starport_update(struct Moby *moby) {
    vu0_v4 offset;
    vu0_v4 temp;
    vu0_q zero;

    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 7, zero_vector_zeldrin, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        zero = 0;
        *(vu0_q *)&temp = zero;
        temp.x = exploding_breakable_point_x_starport;
        temp.y = exploding_breakable_point_y_starport;
        temp.z = exploding_breakable_point_z_starport;
        offset = temp;
        vec_scale(&offset, &offset, 6.016847f);
        *(vu0_q *)&temp = zero;
        temp.z = -0.14000002f;
        moby_particle_spray(moby, &offset, 0.1f, &temp, 0x14, 0, 0, 0.18000001f, moby->scale * 9.02527f, 20.0f, 1.0f);
        vec_scale(&offset, &offset, moby->scale);
        vec_rotate_by_matrix(&offset, &offset, moby->matrix);
        vec_add_ab(&offset, &offset, &moby->position);
        explosion_spawn(&offset, 0, 0, 0, 0, 2, 5, 0, exploding_breakable_explosion_scale_starport * 6.016847f * moby->scale, 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L10_003C8428 */

/* localdecomp:start func_L10_003C8698 */
extern s32 game_mode_starport;
extern CutscenePlayback cutscene_scene;
extern f32 angle_add(f32, f32);

/* In game mode 2 (probably a cutscene), turns the moby during frames 276 to 300 of cutscene 2.
   In other modes it clears the moby's hidden bits and restores its mode bit and collision from
   its class. */
void cutscene_turning_moby_update(struct Moby *moby) {
    s32 mode = game_mode_starport;
    struct MobyClass *moby_class;

    if (mode == 2) {
        if (cutscene_scene.slot == mode && (u32)(cutscene_scene.frame - 0x114) < 0x19) {
            moby->rotation.z = angle_add(moby->rotation.z, 0.12566371f);
        }
    } else {
        moby_class = moby->pclass;
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby_class->mode_flags & 0x1000;
        moby->collision = moby_class->collision;
    }
}
/* localdecomp:end func_L10_003C8698 */
