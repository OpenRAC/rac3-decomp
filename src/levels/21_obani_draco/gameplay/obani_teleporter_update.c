#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L21_003AEB70 */
#include "vu0.h"

extern s32 game_mode_current_splitters;
extern u8 *obani_teleporter_hit_mobys[];
extern u8 hero[];
extern u8 zero_vector_phoenix_attack;
extern s32 obani_teleporter_init(u8 *);
extern void obani_teleporter_perceive(u8 *);
extern void obani_teleporter_reset(void *);
extern void obani_teleporter_square_draw(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 game_mode_in_cutscene(void);
extern s32 moby_state_entered(void *);
extern s32 rand_int(s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern void walker_step_weaving(void *, void *, f32);
extern s32 timer_tick_short(void *);
extern void draw_callback_add(void *, void *);
extern f32 moby_anim_frame_number(void *);
extern void vec_set_length(void *, void *, f32);
extern void walker_move_by(void *, void *);
extern s32 lerp_int(s32, s32, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_below(s32);
extern void particle_spawn_drift(void *, void *, s32, s32, f32, u8, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_debris_throw(void *, s32, void *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void boss_fight_line_start(s32, s32, s32);
extern void death_list_add(void *, s32, void *);
extern void obani_boss_keep_in_arena(void *, void *, s32);
void moby_set_state(s32, s32, s32);

static __inline__ void syncvis_003AEB70(u8 *m)
{
    u8 *c = *(u8 **)(m + 0x24);
    *(u16 *)(m + 0x34) &= ~0x41;
    *(u16 *)(m + 0x34) |= *(u16 *)(c + 0x44) & 0x1000;
    *(s32 *)(m + 0x98) = *(s32 *)(c + 0x10);
}

/* Update of an enemy that teleports, fading out (state 7) and back in (state 8) in a burst of
   pink and purple particles. Its other states idle, attack, jump back, wait before picking a
   state by substate, and take knockback or die in an explosion. */
void obani_teleporter_update(u8 *moby)
{
    u8 *pvars;
    vu0_v4 start_pos;
    vu0_v4 a;
    vu0_v4 v;
    s32 i;
    s32 count;
    s32 r;
    f32 f;

    if (obani_teleporter_init(moby) != 0) {
        return;
    }
    if (moby[0x95] != 4) {
        if (game_mode_current_splitters == 2) {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
            return;
        }
        if (game_mode_in_cutscene() == 0) {
            syncvis_003AEB70(moby);
        }
    }
    /* Senses, damage and targeting. */
    obani_teleporter_perceive(moby);
    start_pos = *(vu0_v4 *)(moby + 0x10);
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 2:
    case 3:
        if (moby_state_entered(moby) != 0 || (moby[0x60] & 2)) {
            moby_anim_blend(moby, rand_int(1, 2), 0, 8);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(pvars + 0x1C8) &= ~0x10;
            walker_set_params(moby, 0.0048f, 0.080000006f, 0.0050265486f, 0.50265485f);
            *(f32 *)(pvars + 0x30C) = rand_range_signed(25.0f, 50.0f) * 0.017453292f;
            count = rand_int(2, 8);
            *(s16 *)(pvars + 0x304) = 0;
            *(s16 *)(pvars + 0x306) = (f32)count * 50.0f;
            moby_anim_blend(moby, 4, 0, 4);
        }
        if (moby[0x43] == 4 && (moby[0x60] & 2)) {
            moby_anim_blend(moby, 5, 0, 0);
        } else if (moby[0x43] == 5) {
            count = ball_damage_pushed_at_joint(moby, 0, 0.3f, pvars[0x5F] ? 0x10000 : 1, (f32)pvars[0x44], 1.0f, 0, 1, 0);
            if (pvars[0x5F] != 0) {
                s32 j;
                for (j = 0; j < count; j++) {
                    if (*(s16 *)(obani_teleporter_hit_mobys[j] + 0xAA) == *(s16 *)(moby + 0xAA)) {
                        *(s16 *)(pvars + 0x304) = 1;
                    }
                }
            } else {
                s32 j;
                for (j = 0; j < count; j++) {
                    u8 *e = obani_teleporter_hit_mobys[j];
                    u8 *g = hero;
                    if (e == *(u8 **)(g + 0x25C0)) {
                        *(s16 *)(pvars + 0x304) = 1;
                    }
                }
            }
            walker_step_weaving(moby, pvars + 0xB0, *(f32 *)(pvars + 0x30C));
            if (timer_tick_short(pvars + 0x306) != 0) {
                *(f32 *)(pvars + 0x30C) = rand_range_signed(25.0f, 50.0f) * 0.017453292f;
                *(s16 *)(pvars + 0x306) = (f32)rand_int(2, 8) * 50.0f;
            }
            draw_callback_add(obani_teleporter_square_draw, moby);
            if (*(s16 *)(pvars + 0x304) != 0 && (moby[0x60] & 2)) {
                moby_anim_blend(moby, 6, 0, 0);
            }
        } else if (moby[0x43] == 6) {
            if (moby[0x60] & 2) {
                *(s16 *)(pvars + 0x304) = 0;
                moby_set_state((s32)moby, 5, -1);
            }
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            *(s32 *)(pvars + 0x1C8) &= ~0x10;
            moby_anim_blend(moby, 8, 0, 0);
        }
        f = moby_anim_frame_number(moby);
        if (8.0f < f && f < 18.0f) {
            vu0_q q1, q2;
            vec_set_length(&a, moby + 0xC0, 0.16f);
            __asm__("lqc2 %0, %1" : "=j"(q1) : "m"(a));
            __asm__("vsub.xyz %0, $vf0, %1" : "=j"(q2) : "j"(q1));
            __asm__("sqc2 %1, %0" : "=m"(a) : "j"(q2));
            walker_move_by(moby, &a);
            break;
        }
        if (moby[0x60] & 2) {
            moby_set_state((s32)moby, 4, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            *(s16 *)(pvars + 0x306) = 100;
            *(s32 *)(pvars + 0x1C8) &= ~0x10;
            moby_anim_blend(moby, 0, 0, 0);
        }
        if (timer_tick_short(pvars + 0x306) != 0) {
            if (moby[0x95] == 0) {
                moby_set_state((s32)moby, 2, -1);
            } else if (moby[0x95] == 1) {
                moby_set_state((s32)moby, 3, -1);
            } else if (moby[0x95] == 2) {
                moby_set_state((s32)moby, 4, -1);
            }
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            *(s16 *)(pvars + 0x306) = 25;
            *(f32 *)(pvars + 0x308) = 0.04f;
            *(u16 *)(moby + 0x34) |= 0x808;
            pvars[0xE2] = pvars[0xE1] = 0xFF;
            moby_anim_blend(moby, 3, 0, 0);
        }
        syncvis_003AEB70(moby);
        if (timer_tick_short(pvars + 0x306) != 0) {
            moby[0x23] = 0x80;
            pvars[0xE1] = 7;
            pvars[0xE2] = 9;
            {
                s8 t = pvars[0x301];
                if (t == 2) {
                    pvars[0x300] = t;
                } else if (t == 3) {
                    pvars[0x300] = t;
                }
            }
            moby_set_state((s32)moby, 2, 0);
            break;
        }
        moby[0x23] = lerp_int(0x80, 0, (f32)*(s16 *)(pvars + 0x306) * *(f32 *)(pvars + 0x308));
        for (i = 0; i < 5; i++) {
            f32 ang, r, sc;
            s32 col, k;
            vu0_q qa, qb, qr;
            qzero(&v);
            col = 0xFFE01FC8;
            v.z = rand_range(3.0f, 4.0f) * 0.020000001f;
            ang = rand_angle();
            r = rand_range(0.25f, 0.5f);
            a.x = fast_cos(ang) * r;
            a.y = fast_sin(ang) * r;
            a.z = 0.0f;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(moby + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(a));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(a) : "j"(qr));
            k = (rand_int(0x1E, 0x3C) * 5 + 2) / 6;
            sc = rand_range(0.1f, 0.3f);
            if (rand_below(2) != 0) {
                col = 0xFFDE5CED;
            }
            particle_spawn_drift(&a, &v, col, k, sc, rand_below(0xFF), 0, 0x40, 0);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            *(s16 *)(pvars + 0x306) = 25;
            *(f32 *)(pvars + 0x308) = 0.04f;
            *(u16 *)(moby + 0x34) |= 0x808;
            pvars[0xE2] = pvars[0xE1] = 0xFF;
            moby_anim_blend(moby, 3, 0, 8);
        }
        if (timer_tick_short(pvars + 0x306) != 0) {
            moby[0x23] = 0;
            pvars[0xE1] = 7;
            pvars[0xE2] = 9;
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
            {
                s8 t = pvars[0x301];
                if (t == 0) {
                    pvars[0x300] = t;
                } else if (t == 1) {
                    pvars[0x300] = t;
                }
            }
            moby_set_state((s32)moby, 1, 4);
            break;
        }
        moby[0x23] = lerp_int(0, 0x80, (f32)*(s16 *)(pvars + 0x306) * *(f32 *)(pvars + 0x308));
        for (i = 0; i < 5; i++) {
            f32 ang, r, sc;
            s32 col, k;
            vu0_q qa, qb, qr;
            qzero(&v);
            col = 0xFFE01FC8;
            v.z = rand_range(3.0f, 4.0f) * 0.020000001f;
            ang = rand_angle();
            r = rand_range(0.25f, 0.5f);
            a.x = fast_cos(ang) * r;
            a.y = fast_sin(ang) * r;
            a.z = 0.0f;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(moby + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(a));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(a) : "j"(qr));
            k = (rand_int(0x1E, 0x3C) * 5 + 2) / 6;
            sc = rand_range(0.1f, 0.3f);
            if (rand_below(2) != 0) {
                col = 0xFFDE5CED;
            }
            particle_spawn_drift(&a, &v, col, k, sc, rand_below(0xFF), 0, 0x40, 0);
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            moby_play_sound(1, 0, moby);
        }
        r = enemy_knockback_update(moby, pvars + 0xD0);
        if ((r & 1) || *(f32 *)(pvars + 0x30) <= 0.0f) {
            moby_debris_throw(moby, 0x7F, &zero_vector_phoenix_attack, 4, 2, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0.5f);
            explosion_spawn(moby + 0x10, 0, 0xA, 0, 0, 0, 0xF, 2, 1.0f, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 1, 0, 0, 0, 0xF7388E, 0xF70063, 0xFF407F, 0xFF0020, 0xFF008F, 0xFF3064,
                0x7FFF60A0, 0x28FF0000, 0xFF3064, 0);
            if (rand_below(5) == 0) {
                boss_fight_line_start(*(s32 *)(moby + 0xB8), 3, 0);
            }
            *(u16 *)(moby + 0x34) &= ~0x808;
            death_list_add(moby, 6, obani_teleporter_reset);
            break;
        }
        if (r & 2) {
            moby_anim_blend(moby, 0, 0, 0);
            if (moby[0x95] == 0) {
                moby_set_state((s32)moby, 2, -1);
            } else if (moby[0x95] == 1) {
                moby_set_state((s32)moby, 3, -1);
            } else if (moby[0x95] == 2) {
                moby_set_state((s32)moby, 4, -1);
            }
        }
        break;
    }
    if (moby[0x95] == 2) {
        obani_boss_keep_in_arena(moby, &start_pos, moby[0x20] == 9);
    }
}
/* localdecomp:end func_L21_003AEB70 */

/* localdecomp:start func_L21_003AF758 */
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void obani_teleporter_reset(void *);

/* On the first frame (state 0), sets up the enemy's pvars (health 25 if none is set, movement
   and effect settings), resets it and returns 1. Returns 0 on later frames. */
s32 obani_teleporter_init(u8 *moby) {
    u8 *pvars;
    if (moby[0x20] != 0) {
        return 0;
    }
    pvars = *(u8 **)(moby + 0x68);
    *(s16 *)(pvars + 0x108) = 0;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    *(f32 *)(pvars + 0x100) = 0.5f;
    *(f32 *)(pvars + 0x104) = 0.5f;
    pvars[0xE0] = 9;
    pvars[0xE1] = 7;
    *(f32 *)(pvars + 0x10C) = 0.15f;
    pvars[0x118] = 0xFF;
    pvars[0xE2] = 9;
    pvars[0xE6] = 10;
    *(f32 *)(pvars + 0xEC) = 0.3f;
    *(f32 *)(pvars + 0xF0) = 1.2f / 60.0f;
    *(f32 *)(pvars + 0xF4) = 0.6f / 60.0f;
    *(f32 *)(pvars + 0xF8) = 0.014f;
    *(f32 *)(pvars + 0xFC) = 0.8f / 1000.0f;
    pvars[0x14B] = 0xFF;
    pvars[0x147] = 0;
    pvars[0x148] = 0;
    pvars[0x149] = 0;
    pvars[0x14A] = 0;
    pvars[0x142] = 0;
    pvars[0x143] = 0;
    *(f32 *)(pvars + 0x110) = *(f32 *)(moby + 0x18) - 10.0f;
    *(f32 *)(pvars + 0x12C) = 0.8f;
    *(f32 *)(pvars + 0x128) = 0.4f;
    *(f32 *)(pvars + 0x190) = 0.1f;
    *(f32 *)(pvars + 0x194) = 0.2f;
    *(f32 *)(pvars + 0x180) = 1.0f;
    *(f32 *)(pvars + 0x198) = 2.0f;
    *(f32 *)(pvars + 0x19C) = 2.0f;
    *(f32 *)(pvars + 0x1A0) = 1.3089969f;
    *(f32 *)(pvars + 0x1C0) = 3.1415927f;
    *(f32 *)(pvars + 0x1BC) = 0.00392f;
    *(f32 *)(pvars + 0x1C4) = 1.0f;
    *(f32 *)(pvars + 0x40) = 1.0f;
    pvars[0x3E] = 1;
    pvars[0x39] = 0;
    pvars[0x3F] = 0;
    pvars[0x64] = 0;
    pvars[0x5F] = 0;
    if (*(s16 *)(pvars + 0x34) == 0 || *(f32 *)(pvars + 0x30) <= 0.0f) {
        *(s16 *)(pvars + 0x34) = 25;
        *(f32 *)(pvars + 0x30) = 25.0f;
    }
    if (pvars[0x44] == 0) {
        pvars[0x44] = 2;
    }
    pvars[0x58] = 0x28;
    pvars[0x5A] = 0x60;
    if (moby[0x43] != 0) {
        moby_anim_blend(moby, 0, 0, 0);
    }
    obani_teleporter_reset(moby);
    return 1;
}
/* localdecomp:end func_L21_003AF758 */
