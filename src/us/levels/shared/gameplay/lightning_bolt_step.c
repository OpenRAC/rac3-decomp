#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0034EAA0 (src/levels/shared/L01_0034D2F0.c). */
#include "common.h"
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L01_0034DFD0 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_0034EAA0;
typedef struct {
    Vec_0034EAA0 direction;
    u8 *source;
    u32 flags;
    u8 kind, subtype;
    u16 class_id;
    f32 damage;
    s32 enabled;
} LightningBoltHit;
typedef struct { u8 pad[0x6C]; f32 damage; u8 tail[0x80]; } LightningWeaponRow;
extern LightningWeaponRow weapon_table_l01_us[];
static __inline__ LightningWeaponRow *row_0034EAA0(u32 base, s32 index) {
    return (LightningWeaponRow *)(base + index * sizeof(LightningWeaponRow));
}
extern u8 item_weapon_rows_us[];
extern u8 zero_vector_us_l01[8];
extern f32 lightning_bolt_jitter_min_us;
__asm__(".extern D_L01_001DD450, 4");
extern f32 lightning_bolt_jitter_max_us;
__asm__(".extern D_L01_001DD454, 4");
extern f32 lightning_bolt_short_wave_amplitude_us;
__asm__(".extern D_L01_001DD458, 4");
extern f32 lightning_bolt_short_wave_speed_degrees_us;
__asm__(".extern D_L01_001DD45C, 4");
extern f32 lightning_bolt_long_wave_speed_us;
__asm__(".extern D_L01_001DD460, 4");
extern f32 lightning_bolt_long_wave_point_step_us;
__asm__(".extern D_L01_001DD464, 4");
extern f32 lightning_bolt_long_swell_speed_us;
__asm__(".extern D_L01_001DD468, 4");
extern f32 lightning_bolt_long_swell_point_step_us;
__asm__(".extern D_L01_001DD46C, 4");
extern f32 lightning_bolt_long_height_amplitude_us;
__asm__(".extern D_L01_001DD470, 4");
extern f32 lightning_bolt_long_side_amplitude_us;
__asm__(".extern D_L01_001DD474, 4");
void lightning_bolt_step_us(u8 *obj) {
    extern f32 func_003887C8(void *, void *);
    extern s32 func_003883C8(void *);
    extern void func_00388830(void *, void *, f32);
    extern void damage_queue(void *, void *);
    extern f32 func_00389380(f32, f32);
    extern f32 func_003893C8(f32, f32);
    extern f32 angle_wrap(f32);
    extern f32 func_00388978(f32);
    extern f32 func_00388960(f32);
    extern f32 rand_range_signed(f32, f32);
    extern void draw_callback_add(void (*)(u8 *), u8 *);
    extern void lightning_bolt_draw_us(u8 *);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern s32 func_0037E208(s32, s32);
    extern s32 func_0037E1D8(s32);
    extern void func_0037E4B8(void *, f32, f32, f32);
    extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);
    LightningBoltHit hit;
    u8 *state = *(u8 **)(obj + 0x68);
    f32 distance = func_003887C8(obj + 0x10, state + 0x30);
    f32 step, z, phase, phase2, height, wave, noise;
    f32 speed, yaw, pitch, size;
    s32 i, spin;
    if (*(s16 *)(state + 0x1C) && func_003883C8(state + 0x1C)) {
        if (*(void **)(state + 0x20)) {
            hit.flags = 0x01010000;
            hit.enabled = 1;
            hit.source = obj;
            vec_sub_ba(&hit.direction, state + 0x30, obj + 0x10);
            func_00388830(&hit.direction, &hit.direction, 1.0f);
            hit.direction.w = 5627.9248046875f;
            hit.kind = 3;
            hit.subtype = 2;
            hit.class_id = *(u16 *)(obj + 0xAA);
            hit.damage = row_0034EAA0((u32)weapon_table_l01_us, item_weapon_rows_us[0x16])->damage;
            if (*(u8 **)(state + 0x40)) {
                s32 kind = *(s16 *)(*(u8 **)(state + 0x40) + 0xAA);
                if (kind == 0x184E) {
                    hit.damage = row_0034EAA0((u32)weapon_table_l01_us, item_weapon_rows_us[0x47])->damage * 0.5f;
                    hit.class_id = *(u16 *)(*(u8 **)(state + 0x40) + 0xAA);
                    hit.source = *(u8 **)(state + 0x40);
                    hit.flags = 0x00410000;
                    func_00388830(&hit.direction, &hit.direction, 0.5f);
                } else if (kind == 0x186D) {
                    hit.damage = row_0034EAA0((u32)weapon_table_l01_us, item_weapon_rows_us[0x67])->damage;
                    hit.class_id = *(u16 *)(*(u8 **)(state + 0x40) + 0xAA);
                    hit.source = *(u8 **)(state + 0x40);
                    hit.flags = 0x00410000;
                    func_00388830(&hit.direction, &hit.direction, 0.5f);
                } else if (kind == 0x186B) {
                    hit.damage = row_0034EAA0((u32)weapon_table_l01_us, item_weapon_rows_us[0x5F])->damage * 0.1f;
                    hit.class_id = *(u16 *)(*(u8 **)(state + 0x40) + 0xAA);
                    hit.source = *(u8 **)(state + 0x40);
                    hit.flags = 0x00410000;
                    func_00388830(&hit.direction, &hit.direction, 0.5f);
                }
            }
            damage_queue(*(void **)(state + 0x20), &hit);
        }
    }
    step = (distance + (0.01f - distance) * ((f32)*(s16 *)(state + 0x1C) / 6.0f)) / 10.0f;
    {
    f32 r;
    f32 d;
    r = func_00389380(*(f32 *)(state + 8), lightning_bolt_short_wave_speed_degrees_us * 0.01745329238474369f);
    d = lightning_bolt_long_wave_speed_us;
    *(f32 *)(state + 8) = r;
    r = func_003893C8(*(f32 *)(state + 0xC), d);
    d = lightning_bolt_long_swell_speed_us;
    *(f32 *)(state + 0xC) = r;
    *(f32 *)(state + 0x10) = func_00389380(*(f32 *)(state + 0x10), d);
    }
    {
    s32 j;
    for (j = 0; j < 10; j++) {
        f32 index = (f32)j;
        z = lightning_bolt_short_wave_amplitude_us;
        if (j == 0 || j == 9) z = 0.0f;
        else {
            z *= func_00388978(angle_wrap(*(f32 *)(state + 8) + index * 0.6283185482025146f));
            z += rand_range_signed(0.0f, lightning_bolt_jitter_max_us);
        }
        *(f32 *)(*(u8 **)state + j * 16 + 8) = z;
        *(s32 *)(*(u8 **)state + j * 16 + 4) = 0;
        *(f32 *)(*(u8 **)state + j * 16) = step * index;
        *(f32 *)(*(u8 **)state + j * 16 + 12) = 1.0f;
    }
    }
    for (i = 0; i < 19; i++) {
        f32 index = (f32)i;
        {
            f32 offset = index * lightning_bolt_long_wave_point_step_us;
            *(s32 *)(*(u8 **)(state + 4) + i * 16 + 8) = 0;
            phase = angle_wrap(*(f32 *)(state + 0xC) + offset);
        }
        phase2 = angle_wrap(*(f32 *)(state + 0x10) + index * lightning_bolt_long_swell_point_step_us);
        height = lightning_bolt_long_height_amplitude_us * func_00388978(phase2);
        wave = func_00388978(phase);
        noise = rand_range_signed(lightning_bolt_jitter_min_us, lightning_bolt_jitter_max_us);
        z = height * wave + noise;
        *(f32 *)(*(u8 **)(state + 4) + i * 16 + 8) += z;
        *(f32 *)(*(u8 **)(state + 4) + i * 16 + 4) = lightning_bolt_long_side_amplitude_us * func_00388960(phase);
        *(f32 *)(*(u8 **)(state + 4) + i * 16) = step * index;
        *(f32 *)(*(u8 **)(state + 4) + i * 16 + 12) = 1.0f;
    }
    draw_callback_add(lightning_bolt_draw_us, obj);
    if (*(s16 *)(state + 0x1C) <= 0) {
        f32 speed_scale = 0.016666668f;
        {
        s32 j;
        for (j = 4; j >= 0; j--) {
            speed = func_0037E250(1.0f, 6.0f) * 0.016666668f;
            yaw = func_0037E2A8();
            pitch = func_0037E2A8();
            func_0037E4B8(&hit.direction, speed, yaw, pitch);
            spin = func_0037E208(1, 4);
            if (func_0037E1D8(2)) spin = -spin;
            size = func_0037E250(0.4f, 0.8f);
            {
            particle_spawn_sparkle(state + 0x30, 15, size * 0.3f, size, *(u32 *)(state + 0x24) | 0x7F000000, 0, spin, &hit.direction, 0.0f, 0);
            }
            particle_spawn_sparkle(state + 0x30, 15, size * 0.15f, size * 0.5f, 0x307F7F7F, 0, -spin, &hit.direction, 0.0f, 0);
        }
        }
        spin = func_0037E208(1, 8);
        if (func_0037E1D8(2)) spin = -spin;
        {
        f32 final_size = func_0037E250(0.15f, 3.0f);
        particle_spawn_sparkle(state + 0x30, 12, final_size * 0.1f, final_size, *(u32 *)(state + 0x24) | 0x7F000000, 0, spin, zero_vector_us_l01, 0.0f, 0);
        }
    }
}
/* localdecomp:end func_L01_0034DFD0 */
