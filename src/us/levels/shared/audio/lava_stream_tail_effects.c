#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00304AA0 (src/levels/shared/L01_00304AA0.c) */
/* localdecomp:start func_L01_00304888 */
typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0xEE];
} Row_00304AA0;
extern u8 *lava_stream_points_us;
__asm__(".extern D_L01_001DC604, 4");
extern u8 lava_gun_weapon_row_us[];
extern Row_00304AA0 weapon_table_l01_us[];
extern s32 func_0013D3E0(void);
extern void lava_point_smoke_spawn(void *, void *);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern void func_L01_00470258(void *, void *, s32, f32, s32, s16, s32);
extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
void lava_stream_tail_effects(u8 *self) {
    u8 *s = *(u8 **)(self + 0x68);
    s32 idx;
    idx = *(s32 *)(s + 0x48) - (*(s32 *)(s + 0x44) - 2);
    if (idx <= -1) {
        idx = idx + 0x23;
    }
    if (func_0013D3E0() % 7 == 0) {
        lava_point_smoke_spawn(self, lava_stream_points_us + (idx << 6));
    }
    if (func_0013D3E0() % 0x16 == 0) {
        if ((&weapon_table_l01_us[lava_gun_weapon_row_us[0]])->b1 >= 4) {
            if ((func_0013D3E0() & 1) != 0) {
                func_L01_00470258(lava_stream_points_us + (idx << 6), lava_stream_points_us + (idx << 6) + 0x10, (func_0037E208(0x40, 0x64) << 16) | 0x64004040, func_0037E250(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, func_0037E208(0x14, 0x50), 0);
            }
        } else {
            particle_spawn_spark_us(lava_stream_points_us + (idx << 6), lava_stream_points_us + (idx << 6) + 0x10, 0, -1.0f, 0.0f);
        }
    }
}
/* localdecomp:end func_L01_00304888 */
