#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/projectile_1c33_update.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C87A8 */
extern void projectile_1c33_draw(u8 *a0);
extern void projectile_1c33_collide(u8 *, void *);
extern s32 timer_tick(void *);
extern void projectile_1c33_emit_trail(void *);
extern void moby_remove(void *);
extern void draw_callback_add(void *, void *);

/* Update for the class 0x1C33 projectile: moves it by its velocity, checks for hits, emits a
   trail and removes it when its lifetime runs out. It also queues its draw callback. */
void projectile_1c33_update(u8 *moby) {
    u8 *pvars;
    vu0_v4 previous_position;

    moby[0x31] = 0;
    *(u16 *)(moby + 0x34) |= 1;
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
    case 1:
        *(vu0_q *)&previous_position = *(vu0_q *)(moby + 0x10);
        vec_add_ba(moby + 0x10, pvars, moby + 0x10);
        projectile_1c33_collide(moby, &previous_position);
        if (timer_tick(pvars + 0x20)) {
            moby[0x20] = 2;
        }
        projectile_1c33_emit_trail(moby + 0x10);
        break;
    case 2:
        moby_remove(moby);
        return;
    }
    draw_callback_add(projectile_1c33_draw, moby);
}
/* localdecomp:end func_L05_003C87A8 */

/* localdecomp:start func_L05_003C8890 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3C8890;
extern void gravity_direction(void *, void *, s32);
extern u8 *moby_spawn(s32, s32);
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
u8 *projectile_1c33_spawn(void *owner, void *target, void *position, void *velocity, f32 damage)
{
    V_3C8890 up;
    V_3C8890 unit_velocity;
    u8 *shot;
    u8 *pvars;
    f32 angle;
    s32 i;

    gravity_direction(position, &up, 1);
    shot = moby_spawn(0x1C33, 0x80);
    if (shot != 0) {
        pvars = *(u8 **)(shot + 0x68);
        *(u16 *)(shot + 0x34) |= 0x100;
        *(s32 *)(pvars + 0x20) = 0xFA;
        shot[0x30] = 0xFF;
        *(s16 *)(shot + 0x32) = 0xFF;
        *(f32 *)(shot + 0x2C) = 0.003f;
        shot[0x20] = 0;
        *(u128_t *)(shot + 0x10) = *(u128_t *)position;
        *(u128_t *)pvars = *(u128_t *)velocity;
        *(void **)(pvars + 0x34) = target;
        vec_random_direction_length(pvars + 0x10, 0.2f, 1.0f);
        angle = rand_range(-1000.0f, 1000.0f) * 0.017453292f * 0.020000001f;
        vec_set_length(pvars + 0x10, pvars + 0x10, fast_sin(angle));
        *(f32 *)(pvars + 0x1C) = fast_cos(angle);
        *(f32 *)(pvars + 0x2C) = damage;
        *(s32 *)(pvars + 0x28) = 0;
        *(s32 *)(pvars + 0x24) = 0;
        vec_set_length(&unit_velocity, velocity, 1.0f);
        *(V_3C8890 *)(shot + 0xC0) = unit_velocity;
        vec3_cross(shot + 0xD0, shot + 0xC0, &up);
        vec_set_length(shot + 0xD0, shot + 0xD0, 1.0f);
        vec3_cross(shot + 0xE0, shot + 0xD0, shot + 0xC0);
        *(f32 *)(shot + 0xCC) = *(f32 *)(shot + 0xDC) = *(f32 *)(shot + 0xEC) = 0.0f;
        *(void **)(pvars + 0x30) = owner;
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
void projectile_1c33_collide(u8 *moby, void *previous_position) {
    u8 *pvars;
    u8 *hit_moby;
    s32 hit;
    u8 *position;

    position = moby + 0x10;
    pvars = *(u8 **)(moby + 0x68);
    moby_list_coll_on();
    hit = coll_line(previous_position, position, 0, moby, 0);
    if (hit != 0) {
        hit_moby = coll_hit_moby[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    moby_list_coll_off();
    if (hit != 0) {
        bolt_shot_impact_effect(moby + 0x10, 10, 3, 0, moby);
        hit_moby = coll_hit_moby[0];
        if (hit_moby != 0 && hit_moby != *(u8 **)(pvars + 0x30) && (*(u16 *)(hit_moby + 0x34) & 0x4000) &&
            (*(s16 *)(hit_moby + 0xAA) != *(s16 *)(*(u8 **)(pvars + 0x30) + 0xAA) || hit_moby == *(u8 **)(pvars + 0x34))) {
            if (level_current != 0x14) {
                damage_queue_add_unpushed(hit_moby, moby, 0x10001, moby + 0x10, *(f32 *)(pvars + 0x2C));
            } else {
                damage_queue_add_unpushed(hit_moby, moby, 1, moby + 0x10, *(f32 *)(pvars + 0x2C));
            }
        } else {
            moby_play_sound(0, 0, moby);
        }
        moby[0x20] = 2;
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
void projectile_1c33_draw(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 scroll;
    s32 i;
    scroll = *(f32 *)(pvars + 0x24) - 0.1f;
    *(f32 *)(pvars + 0x24) = scroll;
    if (scroll <= -8.0f) {
        *(f32 *)(pvars + 0x24) = scroll + 8.0f;
    }
    *(f32 *)(pvars + 0x28) = *(f32 *)(pvars + 0x28) + vec_length(pvars);
    for (i = 0; i < 2; i++) {
        fx_billboard(moby + 0x10, projectile_1c33_glow_textures[i], projectile_1c33_glow_colors[i], projectile_1c33_glow_blends[i], projectile_1c33_glow_sizes[i], 0.0f, rand_angle());
    }
}
/* localdecomp:end func_L05_003C8CE8 */
