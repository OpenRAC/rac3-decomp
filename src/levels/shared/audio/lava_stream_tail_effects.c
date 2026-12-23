#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00304AA0 */
typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0xEE];
} Row_00304AA0;
extern u8 *lava_stream_points;
__asm__(".extern D_L01_001DC5C4, 4");
extern u8 lava_gun_weapon_row[];
extern Row_00304AA0 weapon_table_l01[];
extern s32 func_0013D3E0(void);
extern void lava_point_smoke_spawn(void *, void *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void func_L01_004739D8(void *, void *, s32, f32, s32, s16, s32);
extern void particle_spawn_spark(void *, void *, s32, f32, f32);
/* Adds occasional effects at the second-oldest point of the Lava Gun's stream: smoke, and a
   spark, or from level 4 (V5) a cold splash. */
void lava_stream_tail_effects(u8 *self) {
    u8 *pvars = *(u8 **)(self + 0x68);
    s32 point;
    point = *(s32 *)(pvars + 0x48) - (*(s32 *)(pvars + 0x44) - 2);
    if (point <= -1) {
        point = point + 0x23;
    }
    if (func_0013D3E0() % 7 == 0) {
        lava_point_smoke_spawn(self, lava_stream_points + (point << 6));
    }
    if (func_0013D3E0() % 0x16 == 0) {
        if ((&weapon_table_l01[lava_gun_weapon_row[0]])->b1 >= 4) {
            if ((func_0013D3E0() & 1) != 0) {
                func_L01_004739D8(lava_stream_points + (point << 6), lava_stream_points + (point << 6) + 0x10, (rand_int(0x40, 0x64) << 16) | 0x64004040, rand_range(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (rand_int(0x14, 0x50) * 5 + 2) / 6, 0);
            }
        } else {
            particle_spawn_spark(lava_stream_points + (point << 6), lava_stream_points + (point << 6) + 0x10, 0, -1.0f, 0.0f);
        }
    }
}
/* localdecomp:end func_L01_00304AA0 */
