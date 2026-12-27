#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L31_0034A740 */
#include "vu0.h"
typedef struct {
    u8 pad0[0xAA];
    s16 unk_AA;
} VidcomicThrowerHitSource;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 unk_10;
    VidcomicThrowerHitSource *unk_20;
    u8 pad24[0x2C - 0x24];
    f32 unk_2C;
} VidcomicThrowerHit;
typedef struct {
    f32 unk_00;
    u8 pad4[0x40 - 0x4];
    u8 pulse[7];
    u8 unk_47;
    u8 pad48[0x60 - 0x48];
    vu0_v4 unk_60;
    u8 pad70[0x74 - 0x70];
    s32 unk_74;
    u8 pad78[0x80 - 0x78];
    void *moby;
    u8 pad84[0xA0 - 0x84];
    u8 layer[0x80];
    u8 layer2[0x10];
} VidcomicThrowerUpkeepVars;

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
extern void vidcomic_thrower_set_state(struct Moby *, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void vidcomic_push_hero_out(void *, f32, f32);

/* Per-frame upkeep of the throwing enemy: applies hits (class 0x15C6 kills at once) with
   knockback, cancels a held throw, drives its joint layers and pushes the hero out of its body. */
void vidcomic_thrower_upkeep(struct Moby *moby) {
    VidcomicThrowerUpkeepVars *vars = moby->pvar;
    VidcomicThrowerHit *hit = damage_queue_get(moby, 0x10000, 0);
    vu0_v4 knockback;

    timer_tick(&vars->unk_74);
    moby_colour_pulse_update(moby, vars->pulse);
    if (hit != 0) {
        moby->hit = 0xFF;
        if (hit->unk_2C > 0.0f && moby->state != 0x42 && moby->state != 1 && vars->unk_74 == 0) {
            if (vars->moby != 0) {
                vidcomic_shot_remove(vars->moby);
                vars->moby = 0;
            }
            if (hit->unk_20 != 0 && hit->unk_20->unk_AA == 0x15C6) {
                vars->unk_00 = 0.0f;
            } else {
                vars->unk_00 -= hit->unk_2C;
            }
            vars->unk_74 = 12;
            vars->unk_47 = 0xFF;
            moby_hit_flash_start_front(moby, vars->pulse);
            moby_play_sound(5, 0, moby);
            if (vars->unk_00 <= 0.0f) {
                if ((s32)hit->unk_20 == hero_moby[0]) {
                    moby_play_sound(4, 0, moby);
                    vec_set_length(&knockback, &hit->unk_10, vidcomic_thrower_death_knockback);
                    vec_add_ab(&vars->unk_60, &vars->unk_60, &knockback);
                }
                vidcomic_thrower_set_state(moby, 1);
            } else {
                if ((s32)hit->unk_20 == hero_moby[0]) {
                    moby_play_sound(4, 0, moby);
                    vec_set_length(&knockback, &hit->unk_10, vidcomic_thrower_hurt_knockback);
                    vec_add_ab(&vars->unk_60, &vars->unk_60, &knockback);
                }
                vidcomic_thrower_set_state(moby, 4);
            }
        }
    }
    joint_layer_drive(moby, vars->layer, 4, vidcomic_thrower_joint4_gain, vidcomic_thrower_joint4_damping);
    joint_layer_drive(moby, vars->layer2, 5, vidcomic_thrower_joint5_gain, vidcomic_thrower_joint5_damping);
    if (moby->state != 0x42 && moby->state != 1) {
        vidcomic_push_hero_out(&moby->position, vidcomic_thrower_push_size, vidcomic_thrower_push_size);
    }
}
/* localdecomp:end func_L31_0034A740 */
