#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x10];
    u8 x10;
    u8 pad11[0x1F];
    f32 x30;
    f32 x34;
    s16 x38;
    u8 pad3A[0x2];
    f32 x3C;
    u8 pad40[0x8];
    u8 x48;
    u8 pad49[0xE0 - 0x49];
} WaveEnemyHitBlock;
typedef struct {
    u8 x0[0x10];
    u8 x10[0x30];
} WaveEnemyJointLayer;
typedef struct {
    u8 pad0[0x30];
    f32 x30;
    s16 x34;
    u8 pad36[0x3A];
    f32 x70;
    f32 x74;
    f32 x78;
    f32 x7C;
    f32 x80;
    u8 pad84[0x18];
    s32 x9C;
    f32 xA0;
    f32 xA4;
    s32 xA8;
    u8 padAC[0xB4];
    WaveEnemyHitBlock x160;
    s32 x240;
    f32 x244;
    s32 x248;
    s32 x24C;
    s32 x250;
    f32 x254;
    u8 pad258[0x4];
    f32 x25C;
    WaveEnemyJointLayer x260;
    s32 x2A0;
    s32 x2A4;
    u8 pad2A8[0x4];
    s32 x2AC;
    u8 x2B0[16];
    f32 x2C0[4];
    u8 x2D0[16];
} WaveEnemyVars;
typedef struct { f32 v[4]; } __attribute__((aligned(16))) V4_3A4460;
typedef struct {
    u8 p0[0x80];
    V4_3A4460 v80;
    V4_3A4460 v90;
    u8 pA0[0x40];
    V4_3A4460 vE0;
} WaveEnemyHeroView;
typedef struct { u8 pad0[0x12]; s16 count; u8 pad14[0xC]; s32 *ids; u8 pad24[0xC]; } WaveSpawnPath;
typedef struct { s32 count; u8 pad4[0x1C]; WaveSpawnPath paths[1]; } WaveSpawnPathTable;
typedef struct { u8 pad0[0x30]; V4_3A4460 pos; u8 pad40[0x40]; } WaveSpawnCuboid;

extern s32 D_L23_001DE0D8_003A2CA8;
extern s32 D_L23_001DE0DC_003A2CA8;
extern f32 D_L23_001DE0E0_003A2CA8;

/* localdecomp:start func_L23_003A2CA8 */
#include "common.h"
#include "vu0.h"


extern WaveEnemyHeroView hero_us;
extern s32 hero_moby[];
extern s32 frame_counter_holostar;
extern u8 *holostar_boss_moby;
extern u8 *D_L23_001DE2D0_3A4460;
__asm__(".extern D_L23_001DE2D0_3A4460, 4");
extern f32 wave_enemy_fire_anim_frame_us;
__asm__(".extern D_L23_001DE070, 4");
extern f32 wave_enemy_walk_speed_us;
__asm__(".extern D_L23_001DE074, 4");
extern f32 D_L23_001DE078_003A2CA8;
__asm__(".extern D_L23_001DE078_003A2CA8, 4");
extern f32 D_L23_001DE07C_003A2CA8;
__asm__(".extern D_L23_001DE07C_003A2CA8, 4");
extern f32 D_L23_001DE080_003A2CA8;
__asm__(".extern D_L23_001DE080_003A2CA8, 4");
extern f32 D_L23_001DE084_003A2CA8;
__asm__(".extern D_L23_001DE084_003A2CA8, 4");
extern f32 D_L23_001DE088_003A2CA8;
__asm__(".extern D_L23_001DE088_003A2CA8, 4");
extern f32 D_L23_001DE08C_003A2CA8;
__asm__(".extern D_L23_001DE08C_003A2CA8, 4");
extern f32 D_L23_001DE090_003A2CA8;
__asm__(".extern D_L23_001DE090_003A2CA8, 4");
extern f32 D_L23_001DE094_003A2CA8;
__asm__(".extern D_L23_001DE094_003A2CA8, 4");
extern f32 D_L23_001DE098_003A2CA8;
__asm__(".extern D_L23_001DE098_003A2CA8, 4");
extern f32 wave_spawn_hero_distance_min_us;
__asm__(".extern D_L23_001DE0B0, 4");
extern f32 wave_spawn_front_distance_min_us;
__asm__(".extern D_L23_001DE0B4, 4");
extern s32 D_L23_001DE0D0_003A2CA8;
__asm__(".extern D_L23_001DE0D0_003A2CA8, 4");
extern s32 D_L23_001DE0D8_003A2CA8;
__asm__(".extern D_L23_001DE0D8_003A2CA8, 4");
extern s32 D_L23_001DE0DC_003A2CA8;
__asm__(".extern D_L23_001DE0DC_003A2CA8, 4");
extern f32 D_L23_001DE0E0_003A2CA8;
__asm__(".extern D_L23_001DE0E0_003A2CA8, 4");
extern s32 wave_enemy_alive_count_us;
__asm__(".extern D_L23_001DE0D4, 4");
extern s32 D_L23_001DE0E4_003A2CA8;
__asm__(".extern D_L23_001DE0E4_003A2CA8, 4");
extern s32 D_L23_001DE0E8_003A2CA8;
__asm__(".extern D_L23_001DE0E8_003A2CA8, 4");
extern WaveSpawnPathTable *area_table_holostar_us;
__asm__(".extern D_L23_001DEDCC, 16");
extern WaveSpawnCuboid *cuboid_array_holostar_us;
__asm__(".extern D_L23_001DF2C0, 16");
extern u8 *moby_array_holostar_us;
__asm__(".extern D_L23_001DF1DC, 16");
extern s32 moby_group_count_holostar_us;
__asm__(".extern D_L23_001DF218, 16");
extern u16 *moby_groups_holostar_us[];
extern s32 level_chunk_is_current_at(void *);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern void moby_sounds_stop(void *, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void moby_set_state(u8 *, s32, s32);
extern f32 dist2_xy(void *, void *);
extern void StepAngleTowardTarget(f32 *, s32, f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern void func_003BEB58(void *, void *, void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern s32 func_0037E0F0(void *, s32, s32);
extern f32 func_00389468(f32, f32);
extern f32 func_003893C8(f32, f32);
extern void wave_enemy_die(void *);
extern void wave_enemy_walk(u8 *, f32 *, f32, f32);
extern void wave_enemy_fire(void *, void *);
extern void wave_enemy_post_update(void *);
extern void wave_enemy_upkeep(u8 *);

void wave_enemy_update_us(u8 *m)
{
    WaveEnemyVars *v;
    s32 r;
    f32 d;
    f32 range;
    s32 ok;
    s32 keep;
    s32 start;
    WaveSpawnPath *path;
    WaveSpawnCuboid *node;
    u16 *p;
    u8 *o;
    s32 id;
    f32 t[4];
    u128_t b[2];
    f32 a;
    f32 ang;

    if (level_chunk_is_current_at(m + 0x10) == 0) {
        return;
    }
    v = *(WaveEnemyVars **)(m + 0x68);
    wave_enemy_upkeep(m);
    switch (m[0x95]) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        if (moby_substate_entered(m) != 0) {
            *(s32 *)(m + 0x98) = 0;
            *(u16 *)(m + 0x34) = (*(u16 *)(m + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
        }
        break;
    }
    switch (m[0x20]) {
    case 1:
        if (moby_state_entered(m) != 0) {
            if (m[0x43] != 0) {
                func_003BE4F0(m, 0, 0, 0x14);
            }
        }
        if (v->x240 == 0) {
            v->x254 = func_0037E250(-3.1415927f, 3.1415927f);
            v->x240 = func_0037E208(0x3C, 240);
        }
        if (!(*(f32 *)(*(u8 **)(holostar_boss_moby + 0x68) + 0x30) <= 0.0f) && v->x24C != 0) {
            if ((frame_counter_holostar & 0x3F) == (((s32)m >> 8) & 0x3F)) {
                *(u128_t *)v->x2C0 = *(u128_t *)&hero_us.v80;
                v->x254 = func_00388A28(hero_us.v80.v[0] - *(f32 *)(m + 0x10), hero_us.v80.v[1] - *(f32 *)(m + 0x14));
            }
            wave_enemy_walk(m, v->x2C0, v->x254, wave_enemy_walk_speed_us);
        } else {
            wave_enemy_walk(m, v->x2C0, v->x254, wave_enemy_walk_speed_us);
        }
        {
            f32 dist = dist2_xy(m + 0x10, &hero_us.v80);
            if (!(*(f32 *)(*(u8 **)(holostar_boss_moby + 0x68) + 0x30) <= 0.0f) && dist < D_L23_001DE080_003A2CA8) {
                moby_set_state(m, 2, 1);
            }
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
            if (m[0x43] != 0) {
                func_003BE4F0(m, 0, 0, 0x14);
            }
            v->x250 = hero_moby[0];
        }
        if ((frame_counter_holostar & 0x1F) == (((s32)m >> 8) & 0x1F)) {
            *(u128_t *)v->x2C0 = *(u128_t *)&hero_us.v80;
            v->x254 = func_00388A28(hero_us.v80.v[0] - *(f32 *)(m + 0x10), hero_us.v80.v[1] - *(f32 *)(m + 0x14));
            t[0] = func_00388960(v->x254) * (D_L23_001DE094_003A2CA8 - 1.0f);
            t[1] = func_00388978(v->x254) * (D_L23_001DE094_003A2CA8 - 1.0f);
            t[2] = 0;
            vec_sub_ab(v->x2C0, v->x2C0, t);
        }
        wave_enemy_walk(m, v->x2C0, v->x254, D_L23_001DE078_003A2CA8);
        moby_set_state(m, 3, 2);
        break;
    case 3:
        if (moby_state_entered(m) != 0) {
            if (m[0x43] != 0) {
                func_003BE4F0(m, 0, 0, 0xA);
            }
        }
        if ((frame_counter_holostar & 7) == (((s32)m >> 8) & 7)) {
            v->x2C0[0] = func_00388960(hero_us.v90.v[2] + v->x244) * D_L23_001DE084_003A2CA8;
            v->x2C0[1] = func_00388978(hero_us.v90.v[2] + v->x244) * D_L23_001DE084_003A2CA8;
            v->x2C0[2] = 0;
            vec_add_ab(v->x2C0, v->x2C0, &hero_us.v80);
            v->x254 = func_00388A28(hero_us.v80.v[0] - *(f32 *)(m + 0x10), hero_us.v80.v[1] - *(f32 *)(m + 0x14));
        }
        wave_enemy_walk(m, v->x2C0, v->x254, D_L23_001DE07C_003A2CA8);
        {
            f32 dist;

            dist = dist2_xy(m + 0x10, &hero_us.v80);
            if (dist < D_L23_001DE090_003A2CA8) {
                moby_set_state(m, 4, -1);
            } else if (D_L23_001DE098_003A2CA8 < dist) {
                moby_set_state(m, 2, 1);
            }
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            if (m[0x43] != 0) {
                func_003BE4F0(m, 0, 0, 0xA);
            }
        }
        if ((frame_counter_holostar & 7) == (((s32)m >> 8) & 7)) {
            *(u128_t *)v->x2C0 = *(u128_t *)&hero_us.v80;
            v->x254 = func_00388A28(hero_us.v80.v[0] - *(f32 *)(m + 0x10), hero_us.v80.v[1] - *(f32 *)(m + 0x14));
            t[0] = func_00388960(v->x254) * D_L23_001DE094_003A2CA8;
            t[1] = func_00388978(v->x254) * D_L23_001DE094_003A2CA8;
            t[2] = 0;
            vec_sub_ab(v->x2C0, v->x2C0, t);
        }
        wave_enemy_walk(m, v->x2C0, v->x254, wave_enemy_walk_speed_us);
        {
            f32 dist;

            dist = dist2_xy(m + 0x10, &hero_us.v80);
            if (D_L23_001DE098_003A2CA8 < dist) {
                moby_set_state(m, 2, 1);
            } else if (D_L23_001DE090_003A2CA8 < dist) {
                moby_set_state(m, 4, -1);
            }
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            if (m[0x43] != 0) {
                func_003BE4F0(m, 0, 0, 0xA);
            }
        }
        keep = 0;
        d = dist2_xy(m + 0x10, &hero_us.v80);
        if (D_L23_001DE0D0_003A2CA8 < 9 && d < D_L23_001DE098_003A2CA8 && D_L23_001DE088_003A2CA8 < d) {
            if (func_00389468(*(f32 *)(m + 0xF8), func_00388A28(hero_us.v80.v[0] - *(f32 *)(m + 0x10), hero_us.v80.v[1] - *(f32 *)(m + 0x14))) < 0.5235988f) {
                keep = 1;
            }
        }
        if ((frame_counter_holostar & 7) == (((s32)m >> 8) & 7)) {
            a = func_00388A28(*(f32 *)(m + 0x10) - hero_us.v80.v[0], *(f32 *)(m + 0x14) - hero_us.v80.v[1]);
            StepAngleTowardTarget(&a, 0, hero_us.v90.v[2] + v->x244, 0.34906584f);
            v->x2C0[0] = func_00388960(a) * D_L23_001DE08C_003A2CA8;
            v->x2C0[1] = func_00388978(a) * D_L23_001DE08C_003A2CA8;
            v->x2C0[2] = 0;
            vec_add_ab(v->x2C0, v->x2C0, &hero_us.v80);
            v->x254 = func_00388A28(hero_us.v80.v[0] - *(f32 *)(m + 0x10), hero_us.v80.v[1] - *(f32 *)(m + 0x14));
        }
        wave_enemy_walk(m, v->x2C0, v->x254, wave_enemy_walk_speed_us);
        if (keep == 0) {
            if (1.0f < D_L23_001DE0E0_003A2CA8 && d < D_L23_001DE088_003A2CA8) {
                moby_set_state(m, 5, -1);
            } else {
                moby_set_state(m, 2, 1);
            }
        }
        if (anim_frame_reached_us(m, wave_enemy_fire_anim_frame_us) != 0) {
            b[0] = *(u128_t *)&hero_us.v80;
            b[1] = *(u128_t *)&hero_us.vE0;
            func_003BEB58(t, &b[0], &b[1], func_0037E250(0.4f, 1.2f));
            wave_enemy_fire(m, t);
        }
        break;
    case 6:
        r = enemy_knockback_update(m, &v->x160);
        if (r & 1) {
            wave_enemy_die(m);
        } else if (r & 2) {
            moby_set_state(m, 2, 1);
        }
        wave_enemy_walk(m, (f32 *)(m + 0x10), *(f32 *)(m + 0xF8), D_L23_001DE07C_003A2CA8);
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            wave_enemy_alive_count_us = wave_enemy_alive_count_us - 1 < 0 ? 0 : wave_enemy_alive_count_us - 1;
        }
        if (wave_enemy_alive_count_us < D_L23_001DE0DC_003A2CA8 && D_L23_001DE0D8_003A2CA8 != 0 && D_L23_001DE0E8_003A2CA8 <= frame_counter_holostar) {
            if (D_L23_001DE0E0_003A2CA8 <= 1.0f) {
                D_L23_001DE0E8_003A2CA8 = frame_counter_holostar + 0x3C;
            }
            v->x24C = 1.0f <= D_L23_001DE0E0_003A2CA8;
            moby_set_state(m, 8, -1);
        }
        break;
    case 8:
        path = &area_table_holostar_us->paths[v->x248];
        start = D_L23_001DE0E4_003A2CA8;
        do {
            id = path->ids[D_L23_001DE0E4_003A2CA8];
            node = &cuboid_array_holostar_us[id];
            D_L23_001DE0E4_003A2CA8++;
            if (D_L23_001DE0E4_003A2CA8 >= path->count) {
                D_L23_001DE0E4_003A2CA8 = 0;
            }
            ok = 1;
            range = dist2_xy(&node->pos, &hero_us.v80);
            if (range < wave_spawn_hero_distance_min_us) {
                ok = 0;
            }
            ang = func_00388A28(node->pos.v[0] - hero_us.v80.v[0], node->pos.v[1] - hero_us.v80.v[1]);
            if (range < wave_spawn_front_distance_min_us) {
                if (fabs_asm(func_003893C8(hero_us.v90.v[2], ang)) < 0.785398f) {
                    ok = 0;
                }
            }
            p = moby_groups_holostar_us[m[0x21]];
            while (m[0x21] != 0xFF && m[0x21] <= moby_group_count_holostar_us && p != 0 &&
                   ((s16)p[-1] >= 0 || p == moby_groups_holostar_us[m[0x21]])) {
                o = moby_array_holostar_us + ((*p & 0x7FFF) << 8);
                if (o == 0) {
                    break;
                }
                if (o != m && (*(u16 *)(o + 0x34) & 1) == 0) {
                    if (func_0037E0F0(o + 0x10, id, 0) != 0) {
                        ok = 0;
                        break;
                    }
                }
                p++;
            }
            if (ok != 0) {
                *(u128_t *)v->x2C0 = *(u128_t *)(m + 0x10) = *(u128_t *)v->x2B0 = *(u128_t *)&node->pos;
                ((V4_3A4460 *)(m + 0x10))->v[2] = func_003BE7F0(m + 0x10, 0, 0, 0.5f) + v->x70;
                wave_enemy_alive_count_us += 1;
                if (D_L23_001DE0D8_003A2CA8 > 0) {
                    D_L23_001DE0D8_003A2CA8 -= 1;
                }
                v->x160.x38 = 0;
                *(u16 *)(m + 0x34) &= 0xFFBE;
                *(u16 *)(m + 0x34) |= *(u16 *)(*(u8 **)(m + 0x24) + 0x44) & 0x1000;
                *(s32 *)(m + 0x98) = *(s32 *)(*(u8 **)(m + 0x24) + 0x10);
                moby_set_state(m, 1, 0);
                break;
            }
        } while (D_L23_001DE0E4_003A2CA8 != start);
        break;
    }
    wave_enemy_post_update(m);
}
/* localdecomp:end func_L23_003A2CA8 */
