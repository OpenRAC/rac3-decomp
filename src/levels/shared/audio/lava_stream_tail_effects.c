#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "pvars/shared_audio.h"
#include "structs/moby.h"
#include "structs/weapon.h"

/* localdecomp:start func_L01_00304AA0 */
extern u8 *lava_stream_points;
__asm__(".extern D_L01_001DC5C4, 4");
extern u8 lava_gun_weapon_row[];
extern struct WeaponRow weapon_table_l01[];
extern s32 random_next(void);
extern void lava_point_smoke_spawn(void *, void *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void particle_spawn_cold_splash(void *, void *, s32, f32, s32, s16, s32);
extern void particle_spawn_spark(void *, void *, s32, f32, f32);
/* Adds occasional effects at the second-oldest point of the Lava Gun's stream: smoke, and a
   spark, or from level 4 (V5) a cold splash. */
void lava_stream_tail_effects(struct Moby *self) {
    struct LavaVars *pvars = self->pvar;
    s32 point;
    point = pvars->newest_point - (pvars->point_count - 2);
    if (point <= -1) {
        point = point + 0x23;
    }
    if (random_next() % 7 == 0) {
        lava_point_smoke_spawn(self, lava_stream_points + (point << 6));
    }
    if (random_next() % 0x16 == 0) {
        if ((&weapon_table_l01[lava_gun_weapon_row[0]])->level >= 4) {
            if ((random_next() & 1) != 0) {
                particle_spawn_cold_splash(lava_stream_points + (point << 6), lava_stream_points + (point << 6) + 0x10, (rand_int(0x40, 0x64) << 16) | 0x64004040, rand_range(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (rand_int(0x14, 0x50) * 5 + 2) / 6, 0);
            }
        } else {
            particle_spawn_spark(lava_stream_points + (point << 6), lava_stream_points + (point << 6) + 0x10, 0, -1.0f, 0.0f);
        }
    }
}
/* localdecomp:end func_L01_00304AA0 */
