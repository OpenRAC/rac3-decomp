#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/hero_types.h"

extern u8 hero_value_decode_table_us[];
extern s32 pad_pressed_within(s32, s32, void *, void *);
extern s32 hero_held_item_mp(void *);

/* localdecomp:start func_L39_0062B258 */


extern u8 hero_value_spare_handle_us[];
extern u32 mp_menu_frame_count_us;
__asm__(".extern D_001DA8E8_sda_0062B258, 8");
extern f32 D_001DA8E8_sda_0062B258[][4] __attribute__((section(".sdata")));
extern f32 hero_gait_speeds_mp_us[][4] __attribute__((section(".sdata")));
extern s32 D_L39_00246258_0062B258[][2] __attribute__((section(".sdata")));

extern void hero_anim_set_mp(void *, s32, s32, s32, f32);

/* An unused handle reads as 0. */
static __inline__ s32 Dec_0062DA30(u8 *q) {
    HeroGaitDecodeBuffer buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Tests whether a protected 32-bit value equals v. */
static __inline__ s32 DecEq_0062DA30(u8 *q, s32 v) {
    return Dec_0062DA30(q) == v;
}

/* Tests whether a protected 32-bit value is above v. */
static __inline__ s32 DecGt_0062DA30(u8 *q, s32 v) {
    return Dec_0062DA30(q) > v;
}

static __inline__ void Prep_0062DA30(u8 *q) {
    s32 t;
    if (*q == 0) {
        *q = ++hero_value_decode_table_us[0];
    } else {
        t = *q;
        *q = hero_value_spare_handle_us[0];
        hero_value_spare_handle_us[0] = t;
    }
}

static __inline__ void Set_0062DA30(u8 *q, s32 v) {
    u8 *hk = q;
    HeroGaitDecodeBuffer buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_0062DA30(q);
    key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[0] = (u32)q ^ key;
    buf.w[1] = v ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* Updates the hero's walking animation: the backpedal sequence while strafing backwards,
   otherwise one of two gaits chosen by speed (keeping the stride's phase when switching), and
   sets the animation speed from his speed. */
void hero_walk_anim_update_mp_us(HeroWalkAnimView *s) {
    s32 c;
    s32 cur;
    s32 t;
    s32 x;
    u8 *p;

    if (s->lockon_strafing != 0 ||
        (s->look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, s->unk_2534) != 0 &&
         hero_held_item_mp(s) != 10)) {
        if (!DecEq_0062DA30(&s->state, 16) && s->lockon_strafe_back != 0) {
            if (s->body_moby->cur_seq != 0x14) {
                hero_anim_set_mp(s, 0x14, 0, 0, 11.0f);
            }
            s->anim_speed = s->ground_speed * 25.0f;
            if (s->anim_speed < 0.7f) {
                s->anim_speed = 0.7f;
            }
            if (s->anim_speed > 2.2f) {
                s->anim_speed = 2.2f;
            }
            return;
        }
    }
    if (s->body_moby->cur_seq == 0x14) {
        hero_anim_set_mp(s, Dec_0062DA30(p = &s->unk_19E5) + 3, 0, 0, 7.0f);
    } else if (s->substate_frames >= 5 && s->run_start_blending == 0) {
        c = s->ground_speed < D_001DA8E8_sda_0062B258[Dec_0062DA30(&s->unk_19E5)][0] * 0.01666666753590107f;
        p = &s->unk_19E5;
        if (c || hero_gait_speeds_mp_us[Dec_0062DA30(&s->unk_19E5)][0] * 0.01666666753590107f < s->ground_speed) {
            if (s->substate_frames >= 5 && s->run_start_blending == 0) {
                cur = Dec_0062DA30(&s->unk_19E5);
                if (c) {
                    while (s->ground_speed < D_001DA8E8_sda_0062B258[Dec_0062DA30(&s->unk_19E5)][0] * 0.01666666753590107f) {
                        Set_0062DA30(p, Dec_0062DA30(&s->unk_19E5) - 1);
                    }
                } else {
                    while (hero_gait_speeds_mp_us[Dec_0062DA30(&s->unk_19E5)][0] * 0.01666666753590107f < s->ground_speed) {
                        Set_0062DA30(p, Dec_0062DA30(&s->unk_19E5) + 1);
                    }
                }
                if (Dec_0062DA30(&s->unk_19E5) < 0) {
                    Set_0062DA30(&s->unk_19E5, 0);
                }
                if (DecGt_0062DA30(&s->unk_19E5, 1)) {
                    Set_0062DA30(&s->unk_19E5, 1);
                }
                if (cur != Dec_0062DA30(&s->unk_19E5)) {
                    t = *(D_L39_00246258_0062B258[cur] + Dec_0062DA30(&s->unk_19E5));
                    x = s->body_moby->cur_key * ((HeroMobyClassView *)s->body_moby->pclass)->e[Dec_0062DA30(&s->unk_19E5) + 3]->unk_10 /
                        ((HeroMobyClassView *)s->body_moby->pclass)->e[cur + 3]->unk_10;
                    hero_anim_set_mp(s, Dec_0062DA30(&s->unk_19E5) + 3,
                                      (x + t) % ((HeroMobyClassView *)s->body_moby->pclass)->e[Dec_0062DA30(&s->unk_19E5) + 3]->unk_10, 0, 8.0f);
                }
            }
        }
    }
    switch (Dec_0062DA30(&s->unk_19E5)) {
    case 0:
        s->anim_speed = s->ground_speed * 157.0f;
        if (s->anim_speed < 0.6f) {
            s->anim_speed = 0.6f;
        }
        if (s->anim_speed > 4.0f) {
            s->anim_speed = 4.0f;
        }
        break;
    case 1:
        s->anim_speed = s->ground_speed * 13.0f;
        if (s->anim_speed < 0.6f) {
            s->anim_speed = 0.6f;
        }
        if (s->anim_speed > 2.2f) {
            s->anim_speed = 2.2f;
        }
        break;
    }
}
/* localdecomp:end func_L39_0062B258 */
