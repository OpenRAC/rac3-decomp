#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/particle.h"
extern u8 hero_position_us[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/veldin_records.h"
#include "structs/weapon.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L01_003D2DC8 */
#include "vu0.h"
extern u8 *hydra_glow_textures_us __attribute__((section(".data")));
extern s32 weapon_upgrade_flags_us[] __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} LevelUpSparkleRecordUnkB8;

/* Follows its owner, sparking. When +0xBC is set and the hero comes within 10, it raises the
   hero's held item one level (with the upgrade sequence for the last level) and removes itself.
   */
void level_up_sparkle_update_us(struct LevelUpSparkleRecord *m) {
    extern u8 zero_vector_us_l01;
    extern s32 rand_below_us(s32);
    extern f32 rand_range_signed_us(f32, f32);
    extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void rand_direction_us(void *, f32, f32);
    extern void vec_set_length_us(vu0_v4 *, vu0_v4 *, f32);
    extern struct Particle *particle_spawn_ray_us(void *, void *, s32, f32);
    extern f32 vec_distance_xy_us(void *, void *);
    extern s32 weapon_max_level(s32);
    extern void weapon_upgrade_start(s32, s32);
    extern void weapon_level_message(s32);
    extern void weapon_level_up(s32, s32);
    extern void weapon_upgrade_fx_spawn(void);
    extern void moby_remove_us(struct LevelUpSparkleRecord *);
    vu0_v4 pos, jitter, origin, delta;
    struct Particle *effect;
    s32 state, n;
    struct WeaponRow *table;
    f32 duration = 105000.0f;
    if (m->parent)
        *(vu0_q *)&m->pos = ((LevelUpSparkleRecordUnkB8 *)m->parent)->unk_10;
    pos = m->pos;
    pos.z += 0.5f;
    if (rand_below_us(2)) {
        effect = particle_spawn_ember_us(&pos, &zero_vector_us_l01, 15, 6, 0x409020,
            (s32)rand_range_signed_us(1.0f,-1.0f),420000.0f,500.0f,1.0f,0.0f,0.0f);
        if (effect) effect->texture = hydra_glow_textures_us[1];
    }
    jitter.x = pos.x + rand_range_signed_us(0.0f,0.04f);
    jitter.y = pos.y + rand_range_signed_us(0.0f,0.04f);
    jitter.z = pos.z + rand_range_signed_us(0.0f,0.04f);
    effect = particle_spawn_ember_us(&jitter,&zero_vector_us_l01,15,127,0x408020,
        (s32)rand_range_signed_us(1.0f,-1.0f),duration*2.4f,500.0f,1.0f,0.0f,0.0f);
    if (effect) {
        effect->blend = rand_below_us(2) ? 72 : 68;
        effect->texture = hydra_glow_textures_us[0];
    }
    rand_direction_us(&origin,0.025f,0.15f);
    vec_add_ab(&origin,&origin,&pos);
    vec_sub_ab(&delta,&pos,&origin);
    vec_set_length_us(&delta,&delta,0.0125000011f);
    particle_spawn_ray_us(&origin,&delta,15,1.0f);
    if (m->class_byte && vec_distance_xy_us(&m->pos,hero_position_us)<10.0f) {
        state = ((struct HeroPosition *)hero_position_us)->unk_11A8;
        if (state != 9) {
            n = weapon_max_level(state);
            table = weapon_table_l01_us;
            if (table[item_weapon_rows_us[state]].level != n) {
                if (table[item_weapon_rows_us[state]].level == n-1 && state != 127) {
                    weapon_upgrade_flags_us[1] = 1;
                    weapon_upgrade_start(state,(&table[item_weapon_rows_us[state]])->next_row);
                    weapon_level_message((&table[item_weapon_rows_us[state]])->next_row);
                    weapon_upgrade_flags_us[1] = 0;
                } else {
                    weapon_level_up(state,0);
                    weapon_level_message(state);
                    weapon_upgrade_fx_spawn();
                }
                moby_remove_us(m);
            }
        }
    }
}
/* localdecomp:end func_L01_003D2DC8 */
