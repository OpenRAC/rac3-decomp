#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} Vec_00349D18;
typedef struct {
    u8 pad[0x68];
    Vec_00349D18 *w68;
} Obj_00349D18;

extern f32 vidcomic_target_height_margin;
extern float vidcomic_hazard_damage;
extern float vidcomic_hazard_radius;
extern u8 zero_vector_vidcomic_boss[8];
extern void vidcomic_ball_damage(s32, u8 *, s32, s32, s32, s32, float, float);

/* localdecomp:start func_L31_0034A740 */
#include "vu0.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0034A740;
typedef struct {
    u8 pad0[0xAA];
    s16 xAA;
} VidcomicThrowerHitSource;
typedef struct {
    u8 pad0[0x10];
    V4_0034A740 x10;
    VidcomicThrowerHitSource *x20;
    u8 pad24[0x2C - 0x24];
    f32 x2C;
} VidcomicThrowerHit;
typedef struct {
    f32 x0;
    u8 pad4[0x40 - 0x4];
    u8 x40[7];
    u8 x47;
    u8 pad48[0x60 - 0x48];
    V4_0034A740 x60;
    u8 pad70[0x74 - 0x70];
    s32 x74;
    u8 pad78[0x80 - 0x78];
    void *x80;
    u8 pad84[0xA0 - 0x84];
    u8 xA0[0x80];
    u8 x120[0x10];
} VidcomicThrowerUpkeepVars;
typedef struct {
    u8 pad0[0x10];
    V4_0034A740 pos;
    u8 x20;
    u8 pad21[0x68 - 0x21];
    VidcomicThrowerUpkeepVars *vars;
    u8 pad6C[0xA8 - 0x6C];
    u8 xA8;
} VidcomicThrowerUpkeepMoby;

__asm__(".extern D_L31_001DD1A0, 4");
__asm__(".extern D_L31_001DD19C, 4");
__asm__(".extern D_L31_001DD164, 4");
__asm__(".extern D_L31_001DD160, 4");
__asm__(".extern D_L31_001DD178, 4");
__asm__(".extern D_L31_001DD150, 4");
__asm__(".extern D_L31_001DD140, 4");
extern f32 vidcomic_thrower_joint4_gain;
extern f32 vidcomic_thrower_joint4_damping;
extern f32 vidcomic_thrower_joint5_gain;
extern f32 vidcomic_thrower_joint5_damping;
extern f32 vidcomic_thrower_push_size;
extern f32 vidcomic_thrower_death_knockback;
extern f32 vidcomic_thrower_hurt_knockback;
extern s32 hero_moby[];
extern VidcomicThrowerHit *damage_queue_get(void *, s32, s32);
extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern void vidcomic_shot_remove(void *);
extern void moby_hit_flash_start_front(void *, void *);
extern void moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void vidcomic_thrower_set_state(VidcomicThrowerUpkeepMoby *, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void vidcomic_push_hero_out(void *, f32, f32);

/* Per-frame upkeep of the throwing enemy: applies hits (class 0x15C6 kills at once) with
   knockback, cancels a held throw, drives its joint layers and pushes the hero out of its body. */
void vidcomic_thrower_upkeep(VidcomicThrowerUpkeepMoby *moby) {
    VidcomicThrowerUpkeepVars *vars = moby->vars;
    VidcomicThrowerHit *hit = damage_queue_get(moby, 0x10000, 0);
    V4_0034A740 knockback;

    timer_tick(&vars->x74);
    moby_colour_pulse_update(moby, vars->x40);
    if (hit != 0) {
        moby->xA8 = 0xFF;
        if (hit->x2C > 0.0f && moby->x20 != 0x42 && moby->x20 != 1 && vars->x74 == 0) {
            if (vars->x80 != 0) {
                vidcomic_shot_remove(vars->x80);
                vars->x80 = 0;
            }
            if (hit->x20 != 0 && hit->x20->xAA == 0x15C6) {
                vars->x0 = 0.0f;
            } else {
                vars->x0 -= hit->x2C;
            }
            vars->x74 = 12;
            vars->x47 = 0xFF;
            moby_hit_flash_start_front(moby, vars->x40);
            moby_play_sound(5, 0, moby);
            if (vars->x0 <= 0.0f) {
                if ((s32)hit->x20 == hero_moby[0]) {
                    moby_play_sound(4, 0, moby);
                    vec_set_length(&knockback, &hit->x10, vidcomic_thrower_death_knockback);
                    vec_add_ab(&vars->x60, &vars->x60, &knockback);
                }
                vidcomic_thrower_set_state(moby, 1);
            } else {
                if ((s32)hit->x20 == hero_moby[0]) {
                    moby_play_sound(4, 0, moby);
                    vec_set_length(&knockback, &hit->x10, vidcomic_thrower_hurt_knockback);
                    vec_add_ab(&vars->x60, &vars->x60, &knockback);
                }
                vidcomic_thrower_set_state(moby, 4);
            }
        }
    }
    joint_layer_drive(moby, vars->xA0, 4, vidcomic_thrower_joint4_gain, vidcomic_thrower_joint4_damping);
    joint_layer_drive(moby, vars->x120, 5, vidcomic_thrower_joint5_gain, vidcomic_thrower_joint5_damping);
    if (moby->x20 != 0x42 && moby->x20 != 1) {
        vidcomic_push_hero_out(&moby->pos, vidcomic_thrower_push_size, vidcomic_thrower_push_size);
    }
}
/* localdecomp:end func_L31_0034A740 */
