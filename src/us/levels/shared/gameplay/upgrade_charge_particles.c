#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004CA478 (src/levels/shared/L01_004C6618.c). */
#include "common.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_004C4AD8;
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern u8 zero_vector_us_l01[8];
#include "vu0.h"
typedef struct {
    s16 state;
    s16 timer;
    f32 step;
    s16 item;
    s16 item2;
    u8 flag0C;
    u8 flag0D;
    s16 flag0E;
    u8 pad10[0x20];
    u8 *moby;
    u8 flag34;
    u8 flag35;
    s16 fade;
} Ctl_004C99F8;
extern Ctl_004C99F8 weapon_upgrade_state_us __attribute__((section(".sdata")));
#include "vu0.h"
extern Vec4_004C4AD8 D_L01_001E2A40_004C6840[];

/* localdecomp:start func_L01_004C6840 */
#include "vu0.h"
extern Vec4_004C4AD8 D_L01_001E2A40_004C6840[];
extern f32 upgrade_particle_scale_us;
__asm__(".extern D_L01_001DB068, 4");
extern u8 zero_vector_us_l01[8];
extern u8 *sparkle_textures_us[];
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
void upgrade_charge_particles_us(void *arg) {
    extern void func_003886E8(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void func_003886C0(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    Vec4_004C4AD8 temp, far, near, pos;
    u8 *p;
    s32 phase = weapon_upgrade_state_us.flag34;
    f32 scale;
    func_003886E8(&temp, &D_L01_001E2A40_004C6840[2], 9.0f);
    vec_add_ba(&far, &D_L01_001E2A40_004C6840[0], &temp);
    func_003886E8(&temp, &D_L01_001E2A40_004C6840[2], 0.1f);
    vec_add_ab(&near, &D_L01_001E2A40_004C6840[0], &temp);
    func_003886C0(&pos, &near, &far, (f32)weapon_upgrade_state_us.timer * weapon_upgrade_state_us.step);
    scale = upgrade_particle_scale_us * 210000.0f;
    p = particle_spawn_flame(&pos, zero_vector_us_l01, 4, 0x804020, phase, 127, 127, scale, scale, 0.0f, 0);
    if (p != 0) {
        u8 type;
        p[0] = 255;
        type = *sparkle_textures_us[0];
        p[9] = 64;
        p[2] = type;
    }
    phase = (phase + 128) % 255;
    p = particle_spawn_flame(&pos, zero_vector_us_l01, 4, 0x804020, phase, 127, 127, scale, scale, 0.0f, 0);
    if (p != 0) {
        u8 type;
        p[0] = 255;
        type = *sparkle_textures_us[0];
        p[9] = 64;
        p[2] = type;
    }
    scale *= 0.5f;
    p = particle_spawn_flame(&pos, zero_vector_us_l01, 4, 0xBFBFBF, phase, 127, 127, scale, scale, 0.0f, 0);
    if (p != 0) {
        u8 type;
        p[0] = 255;
        type = *sparkle_textures_us[0];
        p[9] = 64;
        p[2] = type;
    }
    weapon_upgrade_state_us.flag34++;
}
/* localdecomp:end func_L01_004C6840 */
