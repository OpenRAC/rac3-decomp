#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/hero_types.h"
extern void hero_turn_towards_mp_us(void *, s32, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void hero_apply_gravity_mp(void *, void *, void *, f32);
extern f32 hero_up_component_mp(u8 *, f32 *);
extern f32 approach_float_us(f32 *, f32, f32);

/* localdecomp:start func_L39_0064B448 */
#include "vu0.h"


typedef struct {
    u8 unk_00[0x18];
    s32 unk_18;
    u8 unk_1C[0x2C - 0x1C];
} HeroAttackTiming;


extern HeroAttackTiming D_L39_0047A968_0064B448[];
extern u8 hero_weapon_bits_decode_table_us[];
extern u8 hero_value_decode_table_us[];
extern u8 hero_value_spare_handle_us[];
extern u32 mp_menu_frame_count_us;

extern f32 hero_flat_length_mp(void *, void *);
extern void hero_approach_speed_mp(void *, f32, f32);
extern void hero_set_flat_length_mp(void *, void *, void *, f32);
extern void hero_auto_aim_mp(void *, f32, f32, f32);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage_us(void *, s32, void *, void *, f32);
extern s32 hero_anim_passed_frame_mp(void *, f32);
extern s32 rumble_start_id(s32, s32);
extern void hero_set_up_component_mp(void *, void *, void *, f32);

/* State handler for hero state 0x14, a leaping melee attack: lunges towards the target or along
   the facing, damages what is in front, shakes the pad and, with the upgraded weapon, starts an
   extra effect at frame 25.7. Then drives the rise and the fall by the state timer. */
void hero_state_jump_attack_mp_us(HeroMp *p)
{
    s32 flag;
    f32 d;
    f32 k;
    s32 w;
    f32 lim;
    s32 lo;
    s32 hi;

    if (p->unk_61C != 0 || p->unk_628 < (f32)D_L39_0047A968_0064B448[p->unk_107C].unk_18) {
        p->unk_469 = 2;
    }
    p->unk_FB0 = 0.0f;
    flag = 0;
    if ((p->unk_370 & 0xFFFF0000000000) != 0 || p->unk_379 != 0 || 4.0f < p->unk_2AC) {
        flag = 1;
    }
    if (p->unk_1064 != 0) {
        {
            u8 tmp[16] __attribute__((aligned(16)));
            u8 v[16] __attribute__((aligned(16)));

            vec_sub_ab(tmp, p->unk_1064 + 0x10, p->unk_A0);
            d = hero_flat_length_mp(p, tmp);
            if ((2.0f < d && d < 5.0f) || flag) {
                p->unk_FB0 = 0.07500000298023224f;
            }
            hero_approach_speed_mp(p, 0.0069444444961845875f, 0.0069444444961845875f);
            vec_set_length_us(v, p->unk_20, p->unk_FB4);
            hero_set_flat_length_mp(p, p->dir, p->dir, 0.0f);
            vec_add_ab(p->dir, p->dir, v);
        }
    } else {
        if (flag && p->unk_2F0 < 0x46) {
            p->unk_FB0 = 0.07500000298023224f;
        }
        hero_approach_speed_mp(p, 0.004166666883975267f, 0.004166666883975267f);
        hero_set_flat_length_mp(p, p->dir, p->dir, p->unk_FB4);
    }
    if (p->unk_1068 != 0 || p->unk_1064 != 0) {
        p->unk_FD0 = p->unk_106C;
        p->unk_FC0 = p->unk_1040;
        hero_turn_towards_mp_us(p, 0, 0.05000000074505806f, 0.20000000298023224f, 0.28216156363487244f);
    } else if (p->unk_628 < 25.0f) {
        hero_auto_aim_mp(p, 8.0f, 1.04719758f, 1.04719758f);
    }
    k = 0.12833333015441895f;
    if (2.25f < p->unk_2AC) {
        k = 0.06416666507720947f;
    } else if (1.8f < p->unk_2AC) {
        k = 0.0898333266377449f;
    }
    if (p->unk_61C == 0 && 23.5f < p->unk_628 && p->unk_148 < 0.0f && p->unk_2DE != 0) {
        {
            u8 pos[16] __attribute__((aligned(16)));
            u8 v[16] __attribute__((aligned(16)));
            HeroStateJumpAttackDamageRecord hit;

            *(vu0_q *)pos = *(vu0_q *)p->unk_A0;
            hero_raise_along_up(p, pos, pos, -0.5f);
            vec_set_length_us(v, p->unk_20, 2.0f);
            damage_info_fill(&hit, p->unk_2524, 0x10000, 2.0f, v);
            hit.unk_0C = 5627.9248f;
            hit.unk_19 = 1;
            hit.unk_1A = 0x47;
            hit.unk_18 = 0;
            ball_damage_us(pos, 0x10, p->unk_2524, &hit, 0.4f);
        }
    }
    if (hero_anim_passed_frame_mp(p, 25.7f) != 0) {
        u16 bits;

        rumble_start_id(0x19, p->unk_2534);
        p->unk_32E = 0x32;
        {
            u8 *q = &p->unk_1A40;

            if (*q == 0) {
                bits = 0;
            } else {
                HeroUpdateStateHeroValueDecodeBuffer buf;
                u32 a;
                u32 b;
                s32 n;
                s32 kk;
                s32 m;
                s32 i;
                u8 *dd;

                n = *q;
                kk = ((u32)q - n) & 7;
                m = n + 1;
                dd = buf.b;
                for (i = 0; i < 24; i += 3) {
                    *dd++ = hero_weapon_bits_decode_table_us[((kk + i) & 7) * 209 + m];
                }
                a = buf.w[0] ^ (u32)q;
                b = buf.w[1] ^ a;
                buf.w[0] = a;
                buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
                bits = buf.h[2];
            }
        }
        if ((s16)bits < 0) {
            p->unk_2530->unk_40 = 0.1f;
            p->unk_2530->unk_48 = 0x1E;
            p->unk_2530->unk_2C = 0;
            {
                u8 *q = &p->unk_319;
                s16 v = 0x23;
                u8 *hk = q;
                HeroUpdateStateHeroValueDecodeBuffer buf;
                u32 key;
                s32 kk;
                s32 m;
                s32 i;
                s32 t;
                u8 *dd;

                if (*q == 0) {
                    *q = ++hero_value_decode_table_us[0];
                } else {
                    t = *q;
                    *q = hero_value_spare_handle_us[0];
                    hero_value_spare_handle_us[0] = t;
                }
                key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
                kk = ((u32)q - *q) & 7;
                buf.h[2] = v;
                buf.w[0] = (u32)q ^ key;
                buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
                m = *q + 1;
                dd = buf.b;
                for (i = 0; i < 24; i += 3) {
                    hero_value_decode_table_us[m + ((kk + i) & 7) * 255] = *dd++;
                }
            }
        }
    }
    w = p->unk_2F0;
    lo = 9;
    hi = 14;
    if (w < lo) {
        f32 f;

        f = hero_up_component_mp((u8 *)p, (f32 *)p->dir);
        approach_float_us(&f, k, 0.0416666679084301f);
        hero_set_up_component_mp(p, p->dir, p->dir, f);
    } else if (w > hi) {
        hero_apply_gravity_mp(p, p->dir, p->dir, 0.03611111268401146f);
        if (hero_up_component_mp((u8 *)p, (f32 *)p->dir) < 0.0f) {
            p->unk_1080 = 1.0f;
        }
        lim = -0.6166666746139526f;
        if (hero_up_component_mp((u8 *)p, (f32 *)p->dir) < lim) {
            hero_set_up_component_mp(p, p->dir, p->dir, lim);
        }
    }
}
/* localdecomp:end func_L39_0064B448 */
