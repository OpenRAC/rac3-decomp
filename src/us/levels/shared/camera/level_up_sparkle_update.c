#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D4828 (src/levels/shared/L01_003D0D48.c). */
#include "common.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
#include "vu0.h"
#include "structs/hero.h"
extern u8 hero_position_us[];
extern u8 hero_position_us[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
typedef struct { u8 p0[1]; u8 b1; u8 p2[0xEE]; } R_003D3100;
extern R_003D3100 weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"

/* localdecomp:start func_L01_003D2DC8 */
#include "vu0.h"
extern u8 hero_position_us[];
extern u8 *hydra_glow_textures_us __attribute__((section(".data")));
extern u8 item_weapon_rows_us[];
extern s32 weapon_upgrade_flags_us[] __attribute__((section(".sdata")));
void level_up_sparkle_update(u8 *m) {
    extern u8 zero_vector_us_l01;
    extern s32 func_0037E1D8(s32);
    extern f32 rand_range_signed(f32, f32);
    extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void func_0037E2F0(void *, f32, f32);
    extern void func_00388830(vu0_v4 *, vu0_v4 *, f32);
    extern u8 *particle_spawn_ray_us(void *, void *, s32, f32);
    extern f32 func_00388800(void *, void *);
    extern s32 weapon_max_level(s32);
    extern void weapon_upgrade_start(s32, s32);
    extern void weapon_level_message(s32);
    extern void weapon_level_up(s32, s32);
    extern void weapon_upgrade_fx_spawn(void);
    extern void func_003BD360(u8 *);
    vu0_v4 pos, jitter, origin, delta;
    u8 *effect;
    s32 state, n;
    R_003D3100 *table;
    f32 duration = 105000.0f;
    if (*(u8 **)(m+0xB8))
        *(u128_t *)(m+0x10) = *(u128_t *)(*(u8 **)(m+0xB8)+0x10);
    *(u128_t *)&pos = *(u128_t *)(m+0x10);
    pos.z += 0.5f;
    if (func_0037E1D8(2)) {
        effect = particle_spawn_ember_us(&pos, &zero_vector_us_l01, 15, 6, 0x409020,
            (s32)rand_range_signed(1.0f,-1.0f),420000.0f,500.0f,1.0f,0.0f,0.0f);
        if (effect) effect[2] = hydra_glow_textures_us[1];
    }
    jitter.x = pos.x + rand_range_signed(0.0f,0.04f);
    jitter.y = pos.y + rand_range_signed(0.0f,0.04f);
    jitter.z = pos.z + rand_range_signed(0.0f,0.04f);
    effect = particle_spawn_ember_us(&jitter,&zero_vector_us_l01,15,127,0x408020,
        (s32)rand_range_signed(1.0f,-1.0f),duration*2.4f,500.0f,1.0f,0.0f,0.0f);
    if (effect) {
        effect[3] = func_0037E1D8(2) ? 72 : 68;
        effect[2] = hydra_glow_textures_us[0];
    }
    func_0037E2F0(&origin,0.025f,0.15f);
    vec_add_ab(&origin,&origin,&pos);
    vec_sub_ab(&delta,&pos,&origin);
    func_00388830(&delta,&delta,0.0125000011f);
    particle_spawn_ray_us(&origin,&delta,15,1.0f);
    if (m[0xBC] && func_00388800(m+0x10,hero_position_us)<10.0f) {
        state = *(s32 *)(hero_position_us+0x11A8);
        if (state != 9) {
            n = weapon_max_level(state);
            table = weapon_table_l01_us;
            if (table[item_weapon_rows_us[state]].b1 != n) {
                if (table[item_weapon_rows_us[state]].b1 == n-1 && state != 127) {
                    weapon_upgrade_flags_us[1] = 1;
                    weapon_upgrade_start(state,*(s16 *)((u8 *)&table[item_weapon_rows_us[state]] + 0x46));
                    weapon_level_message(*(s16 *)((u8 *)&table[item_weapon_rows_us[state]] + 0x46));
                    weapon_upgrade_flags_us[1] = 0;
                } else {
                    weapon_level_up(state,0);
                    weapon_level_message(state);
                    weapon_upgrade_fx_spawn();
                }
                func_003BD360(m);
            }
        }
    }
}
/* localdecomp:end func_L01_003D2DC8 */
