#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_002F88E0 (src/levels/shared/L01_002F7800.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    float scale;
    float f4;
    float f8;
    float pitch;
    float f;
    float speed;
    s32 bolts;
} BoltCoinKind;
extern const BoltCoinKind bolt_coin_kinds_us[];
extern u8 *moby_array_end_veldin_us;

/* localdecomp:start func_L01_002F8918 */
extern s32 player_bolts_us[];
extern s32 bolt_drop_counts_toward_rate_us;
extern u8 *moby_array_end_veldin_us;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_001D545C_sda;
extern s32 bolt_rate_bolts_us[];
typedef struct { u8 pad[24]; s32 val; } Row_88E0;
typedef struct { Row_88E0 arr[10]; } Tbl_88E0;
typedef struct {
    u8 pad[0xAA];
    u16 f_AA;
} BoltCoinClassView;
void bolt_pickup_collect_us(u8 *m) {
    extern s32 bolt_coin_kind(BoltCoinClassView *);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E1D8(s32);
    extern void func_003DFF90(s32);
    extern void vec_random_direction_length(f32 *, f32, f32);
    extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, f32 *, s32, f32, f32, f32);
    f32 direction[4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    Tbl_88E0 *t = (Tbl_88E0 *)bolt_coin_kinds_us;
    u8 *vars = *(u8 **)(m + 0x68);
    s32 n;
    s32 increment;
    f32 scale;
    increment = t->arr[bolt_coin_kind((void *)m)].val;
    player_bolts_us[0] += increment;
    if ((vars[0x6D] & 2) || (bolt_drop_counts_toward_rate_us && m < moby_array_end_veldin_us)) {
        bolt_rate_bolts_us[D_001D545C_sda] += increment;
    }
    func_003DFF90(180);
    vec_random_direction_length(direction, 0.0116666667f, 0.0166666675f);
    func_003886E8(position, direction, 10.0f);
    vec_add_ba(position, position, m + 0x10);
    n = func_0037E1D8(2);
    if (n == 0) n--;
    scale = func_0037E250(0.4f, 0.5f);
    particle_spawn_sparkle(position, 25, 0x7F207F7F, 0, n, direction, 0, scale * 0.2f, scale, 0.0f);
    particle_spawn_sparkle(position, 25, 0x7F7F7F7F, 1, -n, direction, 0, scale * 0.14f, scale * 0.7f, 0.0f);
}
/* localdecomp:end func_L01_002F8918 */
