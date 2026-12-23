#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_0039C888 (src/levels/03_starship_phoenix/L03_0039C888.c) */
/* localdecomp:start func_L03_0039B188 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 item_owned_1e_us[]; __asm__(".extern D_00142CBE, 16");
extern u8 story_flag_0b_us[]; __asm__(".extern D_001426EB, 16");
extern s32 D_001D6694_sda_0039B188; __asm__(".extern D_001D6694_sda_0039B188, 4");
extern f32 D_001DE3C0_sda[2]; __asm__(".extern D_001DE3C0_sda, 8");
extern f32 D_001DE3C8_sda[2]; __asm__(".extern D_001DE3C8_sda, 8");
extern u8 hero_position_us[];
extern u128_t *D_L03_0021D940_0039B188[]; __asm__(".extern D_L03_0021D940_0039B188, 16");
extern void phoenix_follower_init_us();
extern void func_003BD360();
extern s32 game_mode_in_cutscene();
extern void phoenix_follower_events_update_us();
extern f32 func_00388800();
extern void walker_step_in_place();
extern s32 func_00388398();
extern s32 func_0037E208();
extern s32 func_0037E1D8();
extern void func_003BE4F0();
extern void moby_set_state();
extern s32 point_in_shape_group();
extern void nav_goal_update_us();
extern void phoenix_follower_walk_to();
extern void phoenix_follower_run_start_us();
extern void walker_step_facing_point();
extern void phoenix_follower_idle_start_us();
extern void phoenix_follower_walk_start_us();
extern f32 dist2_xy();
extern f32 moby_anim_frame_number();
extern f32 func_003893C8(f32, f32);
extern f32 func_00389380(f32, f32);
extern s32 func_003883C8();
extern s32 moby_state_entered();

typedef struct PhoenixFollowerMoby PhoenixFollowerMoby;
typedef struct PhoenixFollowerPvars PhoenixFollowerPvars;
struct PhoenixFollowerPvars {
    u8 p0[0x120]; u8 x120[0x80]; u8 x1A0[0x174]; s32 x314; u8 p318[4]; s32 x31C; u8 p320[0x10];
    f32 x330; f32 x334; s16 x338; s16 x33A; s16 x33C; s16 x33E; s32 x340;
};
struct PhoenixFollowerMoby {
    u8 p0[0x10]; u8 x10[8]; f32 x18; u8 p1C[4]; u8 x20; u8 p21[0xF]; u8 x30; u8 x31; u8 p32[2]; u16 x34;
    u8 p36[0xC]; u8 x42; u8 x43; u8 p44[0x1C]; u8 x60; u8 p61[7]; PhoenixFollowerPvars *x68; u8 p6C[0x8C]; f32 xF8;
};

/* Updates an enemy moby's AI state machine: tracks the distance to the hero, picks idle animations
 * with random timers, and switches between approaching, retreating and following a patrol table. */
void phoenix_follower_update_us(PhoenixFollowerMoby *a) {
    PhoenixFollowerPvars *p;
    /* q0-q2 are copies of p that copy propagation removes again. They are kept because they change the size of
       the gcse hash table (253 -> 255 buckets), which orders the pseudos of the PRE copies and so decides
       which of them gets $s3 and which $s4. */
    PhoenixFollowerPvars *q0;
    PhoenixFollowerPvars *q1;
    PhoenixFollowerPvars *q2;
    f32 f;
    int r;
    phoenix_follower_init_us(a);
    if (item_owned_1e_us[0] != 0) {
        func_003BD360(a);
        return;
    }
    if (D_001D6694_sda_0039B188 == 2) {
        a->x31 = 0;
        a->x34 |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        a->x31 = 1;
        a->x34 &= 0xFFFE;
    }
    phoenix_follower_events_update_us(a);
    p = a->x68;
    q0 = p;
    q1 = p;
    q2 = p;
    f = func_00388800(a->x10, hero_position_us);
    switch (a->x20) {
    case 1:
        walker_step_in_place(a);
        if (func_00388398(&q0->x340)) {
            q0->x340 = func_0037E208(600, 900);
            if (func_0037E1D8(2)) {
                if (a->x43 != 8) func_003BE4F0(a, 8, 0, 10);
            } else {
                if (a->x43 != 3) func_003BE4F0(a, 3, 0, 10);
            }
            moby_set_state(a, 4, -1);
        }
        if (f > 10.0f) {
            if (point_in_shape_group(hero_position_us, q0->x31C) == 0) {
                if (f >= 18.0f) {
                    phoenix_follower_run_start_us(a, q0);
                } else {
                    phoenix_follower_walk_start_us(a, q0);
                }
            }
        }
        break;
    case 4:
    case 5:
        if (a->x60 & 2) {
            phoenix_follower_idle_start_us(a, p);
        }
        break;
    case 3:
        nav_goal_update_us(a, q1->x120, 0, 0);
        phoenix_follower_walk_to(a, q1->x120, q1);
        if (f < 6.0f || point_in_shape_group(hero_position_us, q1->x31C) != 0) {
            phoenix_follower_idle_start_us(a, q1);
        } else if (f > 20.0f) {
            phoenix_follower_run_start_us(a, q1);
        }
        break;
    case 2:
        nav_goal_update_us(a, q2->x120, 0, 0);
        walker_step_facing_point(a, q2->x120);
        if (f < 4.0f || point_in_shape_group(hero_position_us, q2->x31C) != 0) {
            phoenix_follower_idle_start_us(a, q2);
        } else if (f < 16.0f) {
            phoenix_follower_walk_start_us(a, q2);
        }
        break;
    case 6: {
        u128_t *tab = D_L03_0021D940_0039B188[q2->x314];
        u128_t v = tab[q2->x338 + 1];
        phoenix_follower_walk_to(a, &v, q2);
        if (story_flag_0b_us[0] == 0 && func_0037E1D8(0x2D0) == 0) {
            if (func_0037E1D8(2)) {
                if (a->x43 != 3) func_003BE4F0(a, 3, 0, 3);
            } else {
                if (a->x43 != 8) func_003BE4F0(a, 8, 0, 3);
            }
            moby_set_state(a, 10, -1);
        } else {
            f = dist2_xy(a->x10, (u8 *)tab + ((q2->x338 << 4) + 0x10));
            if (f < 0.0001f) {
                u128_t *t2 = D_L03_0021D940_0039B188[q2->x314];
                u16 s = q2->x338;
                q2->x33E = s;
                q2->x338 = s + (u16)q2->x33A;
                if (q2->x338 >= *(s32 *)t2) {
                    int n = *(u16 *)t2 - 2;
                    q2->x33A = -1;
                    q2->x338 = n;
                }
                if (q2->x338 < 0) {
                    q2->x338 = 1;
                    q2->x33A = 1;
                }
                if (q2->x33E < 2) {
                    if (func_0037E1D8(4) == 0) {
                        q2->x330 = a->x18;
                        q2->x334 = 0;
                        if (a->x43 != 4) func_003BE4F0(a, 4, 0, 3);
                        moby_set_state(a, 7, -1);
                    }
                }
            }
        }
        break;
    }
    case 7:
        if (a->x42 == 4 && moby_anim_frame_number(a) > 8.0f) {
            int i = p->x33E;
            p->x334 += (D_001DE3C0_sda[i] - p->x334) * 0.15f;
            a->xF8 = func_00389380(a->xF8, func_003893C8(D_001DE3C8_sda[i], a->xF8) * 0.1f);
            a->x18 = p->x330 + p->x334;
        }
        if (a->x60 & 2) {
            p->x33C = func_0037E208(60, 120);
            if (a->x43 != 5) func_003BE4F0(a, 5, 0, 3);
            moby_set_state(a, 8, -1);
        }
        break;
    case 8:
        if (func_003883C8(&p->x33C)) {
            if (a->x43 != 6) func_003BE4F0(a, 6, 0, 3);
            moby_set_state(a, 9, -1);
        }
        break;
    case 9:
        if (a->x42 == 6 && moby_anim_frame_number(a) > 1.0f) {
            p->x334 = p->x334 * 0.8f;
            a->x18 = p->x330 + p->x334;
        }
        if (a->x60 & 2) {
            if (a->x43 != 1) func_003BE4F0(a, 1, 0, 3);
            moby_set_state(a, 6, -1);
        }
        break;
    case 10:
    case 11:
        if (a->x60 & 2) {
            if (a->x43 != 1) func_003BE4F0(a, 1, 0, 3);
            moby_set_state(a, 6, -1);
        }
        break;
    case 12:
        if (moby_state_entered(a)) {
            p->x340 = func_0037E208(0x1C2, 0x384);
        }
        if (func_00388398(&p->x340)) {
            if (a->x43 != 9) func_003BE4F0(a, 9, 0, 15);
            moby_set_state(a, 13, -1);
        }
        break;
    case 13:
        if (a->x60 & 2) {
            if (a->x43 != 7) func_003BE4F0(a, 7, 0, 15);
            moby_set_state(a, 12, -1);
        }
        break;
    }
    moby_look_at_update(a, p->x1A0, 2, 4, a->x20 == 1 || a->x20 == 12);
}
/* localdecomp:end func_L03_0039B188 */
