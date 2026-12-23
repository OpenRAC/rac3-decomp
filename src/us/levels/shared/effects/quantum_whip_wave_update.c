#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D8298 (src/levels/shared/L01_003D7168.c). */
#include "common.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_003D6740 */
extern f32 quantum_wave_particle_rise_speed_us, quantum_wave_particle_jitter_us;
__asm__(".extern D_L01_001DF4EC, 4");
__asm__(".extern D_L01_001DF4F0, 4");
extern u8 *particle_type_textures_us[];
extern u8 item_weapon_rows_us[];
extern u8 sound_slots_base_us[];

typedef struct {
    u8 pad0[0x6C];
    f32 damage;
    u8 pad70[0x80];
} WaveWeaponRowView;
extern WaveWeaponRowView weapon_table_l01_us[];

typedef struct {
    u8 pad0[0xD0];
    u8 active;
    u8 padD1[11];
    u8 *owner;
} WaveSoundSlotView;

typedef struct {
    vu0_v4 velocity;
    s32 pad10;
    s32 time;
    s32 pad18;
    s32 attachment;
    u8 pad20[12];
    s32 sound;
} QuantumWaveUpdateVars;

void quantum_whip_wave_update_us(u8 *obj) {
    extern void projectile_curve_update(s32, void *, void *);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern void func_003BDA38(u8 *, s32, f32 *);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern f32 rand_range_signed(f32, f32);
    extern void func_003886C0(void *, void *, void *, f32);
    extern void func_003886E8(void *, void *, f32);
    extern void func_003BF6A8(void *, f32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void damage_info_fill(void *, u8 *, s32, f32, void *);
    extern s32 func_003CE740(void *, void *, s32, u8 *, void *);
    extern s32 func_0039FE80(s32, s32, u8 *);
    extern void func_0039FB08(s32);
    extern s32 func_00388398(void *);
    extern void projectile_curve_release(s32);
    extern void func_003BD360(u8 *);
    extern void draw_callback_add(void *, s32);
    extern void cutting_wave_draw();
    f32 previous[4] __attribute__((aligned(16)));
    f32 start[4] __attribute__((aligned(16)));
    f32 end[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    u8 hit[0x30];
    QuantumWaveUpdateVars *state = *(QuantumWaveUpdateVars **)(obj + 0x68);
    u8 *particle;
    s32 joint, count, next;
    WaveSoundSlotView *record;

    *(u128_t *)previous = *(u128_t *)(obj + 0x10);
    projectile_curve_update(state->attachment, state, 0);
    vec_add_ab(obj + 0x10, state, obj + 0x10);
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(obj + 0x10, obj + 0x10);
    }

    if (state->time < 30) {
        for (joint = 0; joint < 6; joint++) {
            func_003BDA38(obj, joint, start);
            next = joint + 1;
            func_003BDA38(obj, next, end);
            count = 0;
            do {
                func_003886C0(point, start, end, func_0037E250(0.0f, 1.0f));
                func_003886E8(velocity, state, -0.0333333351f);
                func_003BF6A8(velocity, quantum_wave_particle_jitter_us * 0.0166666675f);
                velocity[2] += quantum_wave_particle_rise_speed_us * 0.0166666675f;

                particle = particle_spawn_sprite(point, velocity, (func_0037E208(3, 6)), 0,
                                            (s32)rand_range_signed(2.0f, 3.0f), 127, 127,
                                            func_0037E250(0.8f, 0.4f) * 210000.0f, 21000.0f, 0.0f, 6);
                if (particle) {
                    particle[3] = 0x44;
                    particle[2] = particle_type_textures_us[0x35][0];
                }
                particle = particle_spawn_sprite(point, velocity, (func_0037E208(3, 6)), 0x7C0030,
                                            (s32)rand_range_signed(2.0f, 3.0f), 48, 48,
                                            func_0037E250(0.8f, 0.4f) * 210000.0f * 1.35f, 21000.0f, 0.0f, 0);
                if (particle) {
                    particle[3] = 0x44;
                    particle[2] = particle_type_textures_us[0x35][0];
                }
                count--;
            } while (count >= 0);
        }
    }

    *(u128_t *)start = *(u128_t *)state;
    func_003886E8(start, start, 1.75f);
    start[3] = 5627.9248046875f;
    damage_info_fill(hit, obj, 0x210000, (item_weapon_rows_us[0x7F] + weapon_table_l01_us)->damage, start);
    hit[0x19] = 1;
    *(u16 *)(hit + 0x1A) = *(u16 *)(obj + 0xAA);
    hit[0x18] = 0;
    func_003BDA38(obj, 0, end);
    func_003BDA38(obj, 6, point);
    func_003CE740(end, point, 0, obj, hit);

    if (state->sound == -1 ||
        (record = (WaveSoundSlotView *)(sound_slots_base_us + (state->sound << 7)),
         record->owner != obj || !record->active)) {
        state->sound = func_0039FE80(0, 4, obj);
    }
    if (func_00388398(&state->time)) {
        if (state->sound != -1) {
            record = (WaveSoundSlotView *)(sound_slots_base_us + (state->sound << 7));
            if (record->owner == obj && record->active) {
                func_0039FB08(state->sound);
            }
        }
        state->sound = -1;
        projectile_curve_release(state->attachment);
        func_003BD360(obj);
    } else if (obj && obj[0x20] != 254 && obj[0x20] != 253) {
        if (!(*(u16 *)(obj + 0x34) & 2)) {
            draw_callback_add(cutting_wave_draw, (s32)obj);
        }
    }
}
/* localdecomp:end func_L01_003D6740 */
