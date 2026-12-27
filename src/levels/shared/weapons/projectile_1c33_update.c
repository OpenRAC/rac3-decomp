#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/projectile_1c33_update.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C87A8 */
extern void projectile_1c33_draw(struct Moby *a0);
extern void projectile_1c33_collide(struct Moby *, void *);
extern s32 timer_tick(void *);
extern void projectile_1c33_emit_trail(void *);
extern void moby_remove(void *);
extern void draw_callback_add(void *, void *);

/* Update for the class 0x1C33 projectile: moves it by its velocity, checks for hits, emits a
   trail and removes it when its lifetime runs out. It also queues its draw callback. */
void projectile_1c33_update(struct Moby *moby) {
    struct Projectile1c33Vars *pvars;
    vu0_v4 previous_position;

    moby->in_view = 0;
    moby->mode_flags |= 1;
    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        moby->state = 1;
    case 1:
        previous_position = moby->position;
        vec_add_ba(&moby->position, pvars, &moby->position);
        projectile_1c33_collide(moby, &previous_position);
        if (timer_tick(&pvars->timer)) {
            moby->state = 2;
        }
        projectile_1c33_emit_trail(&moby->position);
        break;
    case 2:
        moby_remove(moby);
        return;
    }
    draw_callback_add(projectile_1c33_draw, moby);
}
/* localdecomp:end func_L05_003C87A8 */

/* localdecomp:start func_L05_003C8890 */
extern void gravity_direction(void *, void *, s32);
extern struct Moby *moby_spawn(s32, s32);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 rand_range(f32, f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern void vec3_cross(void *, void *, void *);
extern void particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void particle_spawn_burst(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern u8 zero_vector_phoenix_attack;
__asm__(".extern D_L05_001DEC70_003C8890, 8");
extern s32 D_L05_001DEC70_003C8890[2];
__asm__(".extern D_L05_001DEC90_003C8890, 8");
extern f32 D_L05_001DEC90_003C8890[2];
__asm__(".extern D_L05_001DECB0_003C8890, 8");
extern f32 D_L05_001DECB0_003C8890[2];
__asm__(".extern D_L05_001DECD0_003C8890, 8");
extern s32 D_L05_001DECD0_003C8890[2];

/* Spawns a class 0x1C33 projectile at a position with a velocity, owner, intended target and
   damage amount, with muzzle particles. Returns the new moby, or 0. */
struct Moby *projectile_1c33_spawn(void *owner, void *target, void *position, void *velocity, f32 damage)
{
    vu0_v4 up;
    vu0_v4 unit_velocity;
    struct Moby *shot;
    struct Projectile1c33Vars *pvars;
    f32 angle;
    s32 i;

    gravity_direction(position, &up, 1);
    shot = moby_spawn(0x1C33, 0x80);
    if (shot != 0) {
        pvars = shot->pvar;
        shot->mode_flags |= 0x100;
        pvars->timer = 0xFA;
        shot->update_dist = 0xFF;
        shot->draw_dist = 0xFF;
        shot->scale = 0.003f;
        shot->state = 0;
        *(vu0_q *)&shot->position = *(vu0_q *)position;
        *(vu0_q *)&pvars->unk_00 = *(vu0_q *)velocity;
        pvars->target = target;
        vec_random_direction_length(&pvars->unk_10, 0.2f, 1.0f);
        angle = rand_range(-1000.0f, 1000.0f) * 0.017453292f * 0.020000001f;
        vec_set_length(&pvars->unk_10, &pvars->unk_10, fast_sin(angle));
        pvars->unk_10.w = fast_cos(angle);
        pvars->damage = damage;
        pvars->unk_28 = 0;
        pvars->unk_24 = 0;
        vec_set_length(&unit_velocity, velocity, 1.0f);
        *(vu0_v4 *)&shot->matrix[0] = unit_velocity;
        vec3_cross(&shot->matrix[1], shot->matrix, &up);
        vec_set_length(&shot->matrix[1], &shot->matrix[1], 1.0f);
        vec3_cross(&shot->matrix[2], &shot->matrix[1], shot->matrix);
        shot->matrix[0].w = shot->matrix[1].w = shot->matrix[2].w = 0.0f;
        pvars->owner = owner;
        for (i = 0; i < 4; i++) {
            particle_spawn_sparkle(position, 0xC, D_L05_001DEC90_003C8890[i], D_L05_001DECB0_003C8890[i], D_L05_001DEC70_003C8890[i], 2, 1, &zero_vector_phoenix_attack, 0.0f, 1);
        }
        for (; i < 7; i++) {
            particle_spawn_burst(position, 0x11, D_L05_001DEC90_003C8890[i], D_L05_001DECB0_003C8890[i], D_L05_001DEC70_003C8890[i], 2, 2, &zero_vector_phoenix_attack, 0, D_L05_001DECD0_003C8890[i - 4], 6, 1);
        }
    }
    return shot;
}
/* localdecomp:end func_L05_003C8890 */

/* localdecomp:start func_L05_003C8B78 */
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void bolt_shot_impact_effect(void *, s32, s32, s32, void *);
extern void damage_queue_add_unpushed(void *, void *, s32, void *, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern u8 *coll_hit_moby[];
extern s32 level_current;

/* Checks the projectile's path since the previous position. On a hit it damages a valid moby
   (flag 0x4000, not the owner, and of another class unless it is the intended target), otherwise
   plays a sound, and switches the projectile to its removal state. */
void projectile_1c33_collide(struct Moby *moby, void *previous_position) {
    struct Projectile1c33Vars *pvars;
    struct Moby *hit_moby;
    s32 hit;
    u8 *position;

    position = &moby->position;
    pvars = moby->pvar;
    moby_list_coll_on();
    hit = coll_line(previous_position, position, 0, moby, 0);
    if (hit != 0) {
        hit_moby = coll_hit_moby[0];
        if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
            hit_moby->state = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        bolt_shot_impact_effect(&moby->position, 10, 3, 0, moby);
        hit_moby = coll_hit_moby[0];
        if (hit_moby != 0 && hit_moby != &pvars->owner->bsphere && (hit_moby->mode_flags & 0x4000) &&
            (hit_moby->oclass != pvars->owner->oclass || hit_moby == pvars->target)) {
            if (level_current != 0x14) {
                damage_queue_add_unpushed(hit_moby, moby, 0x10001, &moby->position, pvars->damage);
            } else {
                damage_queue_add_unpushed(hit_moby, moby, 1, &moby->position, pvars->damage);
            }
        } else {
            moby_play_sound(0, 0, moby);
        }
        moby->state = 2;
    }
}
/* localdecomp:end func_L05_003C8B78 */

/* localdecomp:start func_L05_003C8CE8 */
extern f32 vec_length(void *);
extern f32 rand_angle(void);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
__asm__(".extern D_L05_001DECE0, 8");
extern f32 projectile_1c33_glow_sizes[2];
__asm__(".extern D_L05_001DECF0, 8");
extern s32 projectile_1c33_glow_colors[2];
__asm__(".extern D_L05_001DED00, 8");
extern s32 projectile_1c33_glow_textures[2];
__asm__(".extern D_L05_001DED10, 8");
extern s32 projectile_1c33_glow_blends[2];

/* Draw callback for the class 0x1C33 projectile: scrolls its texture offset, advances an angle
   by the speed and draws two billboards. */
void projectile_1c33_draw(struct Moby *moby) {
    struct Projectile1c332Vars *pvars = moby->pvar;
    f32 scroll;
    s32 i;
    scroll = pvars->scroll - 0.1f;
    pvars->scroll = scroll;
    if (scroll <= -8.0f) {
        pvars->scroll = scroll + 8.0f;
    }
    pvars->unk_28 = pvars->unk_28 + vec_length(pvars);
    for (i = 0; i < 2; i++) {
        fx_billboard(&moby->position, projectile_1c33_glow_textures[i], projectile_1c33_glow_colors[i], projectile_1c33_glow_blends[i], projectile_1c33_glow_sizes[i], 0.0f, rand_angle());
    }
}
/* localdecomp:end func_L05_003C8CE8 */
