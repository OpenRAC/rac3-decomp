#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_002F8F20 (src/levels/shared/L01_002F7800.c). */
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
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_002F8F60 */
#include "vu0.h"
typedef struct {
    u8 pad[0x3C];
    s32 bolts;              /* 0x3C: the bolt count */
} PlayerBoltStats;
extern vu0_v4 D_L01_001E2A40_002F8F60;   /* the camera position */
extern PlayerBoltStats player_bolts_us;
extern u8 *hero_moby[];
/* the moby at the root of a chain of parents (0xB8) */
static __inline__ u8 *root_002F8F20(u8 *moby) {
    while (*(u8 **)(moby + 0xB8)) moby = *(u8 **)(moby + 0xB8);
    return moby;
}
/* bolt_coin_spawn: spawns a coin moby worth value bolts (its class by value) at position, moving
   with velocity, spun toward its parent; 64 u or more from the camera it banks the bolts instead */
u8 *bolt_coin_spawn_us(u8 *parent, vu0_q *position, vu0_q *velocity, s32 flags, s32 value, s32 counts) {
    extern f32 vec_distance_squared(void *, void *);
    extern u8 *func_003BCFB0(s32, s32);
    extern void bolt_coin_spin_init(void);
    extern void moby_set_state(void *, s32, s32);
    extern s32 bolt_coin_kind();
    extern void func_00388BD0(void *, void *);
    extern void moby_set_colour_packed(u8 *, u32);
    extern void func_003C1A60(u8 *, s32 *, s32 *, s32 *);
    extern void func_003C1A40(u8 *, s32, s32, s32, s32);
    extern void moby_set_colour(u8 *, s32, s32, s32);
    extern s32 func_0037E1D8(s32);
    extern f32 func_0037E250(f32, f32);
    extern void func_00388758(void *, void *, void *);
    extern void func_00388830(void *, void *, f32);
    extern void func_003BF2F8(void *, void *, f32);
    extern s32 bolt_coin_start_collect_us(u8 *, u8 *, s32, f32, f32);
    extern void func_003C26C8(u8 *);
    vu0_v4 axis, toward;
    s32 r, g, b;
    s32 type;
    u8 *coin, *vars, *root;
    f32 spin, angle;
    if (vec_distance_squared(position, &D_L01_001E2A40_002F8F60) >= 4096.0f) {
        player_bolts_us.bolts += value;
        return 0;
    }
    if (value >= 30000) type = 0x1BA5;
    else if (value >= 10000) type = 0x1D5D;
    else if (value >= 3000) type = 0x1D5C;
    else if (value >= 1000) type = 0x13;
    else if (value >= 500) type = 0x12;
    else if (value >= 100) type = 0x11;
    else if (value >= 50) type = 0x10;
    else if (value >= 20) type = 0xF;
    else if (value >= 50) type = 0xE; /* never true: retail tests 50 again here (slti 0x32; movz) */
    else type = 0xD;
    coin = func_003BCFB0(type, 0x80);
    if (coin == 0) return 0;
    bolt_coin_spin_init();
    vars = *(u8 **)(coin + 0x68);
    vars[0x6D] = 0;
    if (counts) vars[0x6D] = 2;
    if (!parent) root = 0;
    else root = root_002F8F20(parent);
    *(u8 **)(coin + 0xB8) = root;
    coin[0x63] = 10;
    coin[0x30] = 64;
    *(s16 *)(coin + 0x32) = 64;
    coin[0x31] = 1;
    moby_set_state(coin, 1, -1);
    *(u16 *)(coin + 0x34) |= 0x100;
    *(f32 *)(coin + 0x2C) = *(f32 *)(*(u8 **)(coin + 0x24) + 0x24) *
        *(f32 *)&bolt_coin_kinds_us[bolt_coin_kind(coin)];
    func_00388BD0(coin + 0xC0, coin + 0xF0);
    moby_set_colour_packed(coin, 0x80181010);
    func_003C1A60(coin, &r, &g, &b);
    func_003C1A40(coin, 0, 13, 0, 0);
    moby_set_colour(coin, r, g, b);
    *(vu0_q *)(coin + 0x10) = *position;
    *(vu0_q *)(vars + 0x30) = *velocity;
    if (func_0037E1D8(2)) vars[0x6D] |= 1;
    *(f32 *)(vars + 0x78) = *(f32 *)(coin + 0x18);
    spin = func_0037E250(0.0f, 0.209439531f);
    vec_sub_ba(&toward, parent + 0x10, coin + 0x10);
    func_00388758(&axis, vars + 0x30, &toward);
    func_00388830(vars + 0x20, &axis, 1.0f);
    func_003BF2F8(vars + 0x20, vars + 0x20, spin);
    if (flags & 2) {
        angle = 0.0f;
        if (flags & 0x10) angle = func_0037E250(-0.5235987901687622f, 0.5235987901687622f);
        bolt_coin_start_collect_us(coin, hero_moby[0], 0, angle, 0.0f);
    }
    func_003C26C8(coin);
    return coin;
}
/* localdecomp:end func_L01_002F8F60 */
