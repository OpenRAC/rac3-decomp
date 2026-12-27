#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/level_40.h"

/* localdecomp:start func_U_L40_0042C490 */
typedef int u128_0042CE98 __attribute__((mode(TI)));

typedef struct V4_0042CE98 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0042CE98;

typedef struct S2_0042CE98 {
    f32 angle;
    f32 angle2;
    f32 angle3;
    f32 unk_0C;
    s32 unk_10;
    f32 unk_14;
    u8 pad18[0x1C - 0x18];
    s32 unk_1C;
    u8 pad20[0x30 - 0x20];
    V4_0042CE98 unk_30;
} S2_0042CE98;

typedef struct Moby_0042CE98 {
    u8 pad0[0x10];
    V4_0042CE98 pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 update_dist;
    u8 in_view;
    u16 f32;
    u8 pad34[0x68 - 0x34];
    S2_0042CE98 *pvar;
    u8 pad6C[0xB8 - 0x6C];
    void *parent;
    u8 padBC[0xF0 - 0xBC];
    f32 angle;
    f32 angle2;
    f32 angle3;
} Moby_0042CE98;

extern s32 shock_bolt_lifetime_ticks_us;
__asm__(".extern D_L40_00247AA0, 4");
extern s16 shock_bolt_light_slots_us[] __attribute__((section(".sdata")));
extern s16 D_L40_00249B50[] __attribute__((section(".sdata")));

extern u8 *moby_spawn_us(s32, s32);
extern f32 rand_angle_mp_us(void);

/*
 * Spawns a Shock Droid's bolt moby (class 0x1B3A) at position, owned by the shooter, aimed at
 * target_pos: it lives (`shock_bolt_lifetime`) frames, gets random spin angles, a damage value and
 * flags, and resets the three light slots `node_capture_counts`. Declared void elsewhere; retail returns
 * the new moby.
 * @return the bolt moby, or 0.
 */
void *shock_bolt_spawn_us(void *pos, void *parent, s32 a2, void *home, s32 a4, f32 f) {
    Moby_0042CE98 *m;
    S2_0042CE98 *v;
    s32 n;
    s32 i;

    m = (Moby_0042CE98 *)moby_spawn_us(0x1B3A, 0x80);
    if (m != 0) {
        m->update_dist = 0xFF;
        m->f32 = 0xFF;
        m->in_view = 1;
        m->state = 0;
        m->parent = parent;
        v = m->pvar;
        *(u128_0042CE98 *)&v->unk_30 = *(u128_0042CE98 *)home;
        *(u128_0042CE98 *)&m->pos = *(u128_0042CE98 *)pos;
        n = shock_bolt_lifetime_ticks_us;
        v->unk_1C = a4;
        v->unk_10 = n;
        v->unk_14 = 1.0f / n;
        m->angle = rand_angle_mp_us();
        m->angle2 = rand_angle_mp_us();
        m->angle3 = rand_angle_mp_us();
        v->angle = rand_angle_mp_us();
        v->angle2 = rand_angle_mp_us();
        v->angle3 = rand_angle_mp_us();
        m->parent = parent;
        v->unk_0C = f;
        for (i = 0; i < 3; i++) {
            shock_bolt_light_slots_us[i] = -1;
            D_L40_00249B50[i] = 0x18;
        }
        m->state = 0;
    }
    return m;
}
/* localdecomp:end func_U_L40_0042C490 */
