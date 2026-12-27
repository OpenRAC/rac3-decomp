#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_audio.h"
#include "structs/moby.h"
#include "structs/weapon.h"

/* localdecomp:start func_L01_00304888 */
extern u8 *lava_stream_points_us;
__asm__(".extern D_L01_001DC604, 4");
extern u8 lava_gun_weapon_row_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern s32 random_next_us(void);
extern void lava_point_smoke_spawn(void *, void *);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void particle_spawn_cold_splash(void *, void *, s32, f32, s32, s16, s32);
extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
/* Adds occasional effects at the second-oldest point of the Lava Gun's stream: smoke, and a
   spark, or from level 4 (V5) a cold splash. */
void lava_stream_tail_effects_us(struct Moby *self) {
    struct LavaVars *s = self->pvar;
    s32 idx;
    idx = s->newest_point - (s->point_count - 2);
    if (idx <= -1) {
        idx = idx + 0x23;
    }
    if (random_next_us() % 7 == 0) {
        lava_point_smoke_spawn(self, lava_stream_points_us + (idx << 6));
    }
    if (random_next_us() % 0x16 == 0) {
        if ((&weapon_table_l01_us[lava_gun_weapon_row_us[0]])->level >= 4) {
            if ((random_next_us() & 1) != 0) {
                particle_spawn_cold_splash(lava_stream_points_us + (idx << 6), lava_stream_points_us + (idx << 6) + 0x10, (rand_int_us(0x40, 0x64) << 16) | 0x64004040, rand_range_us(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, rand_int_us(0x14, 0x50), 0);
            }
        } else {
            particle_spawn_spark_us(lava_stream_points_us + (idx << 6), lava_stream_points_us + (idx << 6) + 0x10, 0, -1.0f, 0.0f);
        }
    }
}
/* localdecomp:end func_L01_00304888 */
