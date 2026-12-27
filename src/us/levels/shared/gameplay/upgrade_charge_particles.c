#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/particle.h"
extern u8 zero_vector_us_l01[8];
#include "vu0.h"
extern struct WeaponUpgradeState weapon_upgrade_state_us __attribute__((section(".sdata")));
#include "vu0.h"
#include "structs/globals_gameplay.h"
extern vu0_v4 D_L01_001E2A40_004C6840[];

/* localdecomp:start func_L01_004C6840 */
#include "vu0.h"
extern f32 upgrade_particle_scale_us;
__asm__(".extern D_L01_001DB068, 4");
extern u8 *sparkle_textures_us[];
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
/* Spawns the upgrade sequence's charging particles along a line in front of the camera, drawing
   closer to it as the timer runs out. */
void upgrade_charge_particles_us(void *arg) {
    extern void vec_scale_us(vu0_v4 *, vu0_v4 *, f32);
    extern void vec3_lerp_us(vu0_v4 *, vu0_v4 *, vu0_v4 *, f32);
    vu0_v4 temp, far, near, pos;
    struct Particle *p;
    s32 phase = weapon_upgrade_state_us.flag34;
    f32 scale;
    vec_scale_us(&temp, &D_L01_001E2A40_004C6840[2], 9.0f);
    vec_add_ba(&far, &D_L01_001E2A40_004C6840[0], &temp);
    vec_scale_us(&temp, &D_L01_001E2A40_004C6840[2], 0.1f);
    vec_add_ab(&near, &D_L01_001E2A40_004C6840[0], &temp);
    vec3_lerp_us(&pos, &near, &far, (f32)weapon_upgrade_state_us.timer * weapon_upgrade_state_us.step);
    scale = upgrade_particle_scale_us * 210000.0f;
    p = particle_spawn_flame(&pos, zero_vector_us_l01, 4, 0x804020, phase, 127, 127, scale, scale, 0.0f, 0);
    if (p != 0) {
        u8 type;
        p->type = 255;
        type = *sparkle_textures_us[0];
        p->draw_range = 64;
        p->texture = type;
    }
    phase = (phase + 128) % 255;
    p = particle_spawn_flame(&pos, zero_vector_us_l01, 4, 0x804020, phase, 127, 127, scale, scale, 0.0f, 0);
    if (p != 0) {
        u8 type;
        p->type = 255;
        type = *sparkle_textures_us[0];
        p->draw_range = 64;
        p->texture = type;
    }
    scale *= 0.5f;
    p = particle_spawn_flame(&pos, zero_vector_us_l01, 4, 0xBFBFBF, phase, 127, 127, scale, scale, 0.0f, 0);
    if (p != 0) {
        u8 type;
        p->type = 255;
        type = *sparkle_textures_us[0];
        p->draw_range = 64;
        p->texture = type;
    }
    weapon_upgrade_state_us.flag34++;
}
/* localdecomp:end func_L01_004C6840 */
