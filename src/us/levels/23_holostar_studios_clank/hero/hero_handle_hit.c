#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"


typedef struct {
    u8 pad_0[0x80];
    Vec4f pos;
    u8 pad_90[0x60];
    Vec4f intended_vel;
    u8 pad_100[0x10];
    Vec4f vel;
    u8 pad_120[0xBC];
    s16 timer_1fc;
    u8 pad_1DE[0x3E];
    s16 x21C;
    u8 pad_21E[0x16];
    s32 giant_clank;
    u8 pad_238[0x3F6];
    s16 x62E;
    u8 pad_630[0x34];
    struct MobyHit *x664;
    u8 pad_668[0xE11];
    u8 walk_slow_flag;
    u8 pad_147A[0x236];
    s32 hero_camera_mode;
    u8 pad_16B4[0x3D0];
    s32 x1A84;
    u8 pad_1A88[0xB38];
    struct Moby *body_moby;
    s32 state;
    u8 pad_25C8[0x4];
    s32 state_type;
    u8 pad_25D0[0x14];
    u8 body_kind;
    u8 pad_25E5[0x223];
    struct Moby *x2808;
    u8 pad_280C[0x44];
    s32 health;
} HeroHitViewHolostar;
extern HeroHitViewHolostar hero_us;

extern s32 game_mode_current_holostar_us;
extern struct MobyHit moby_hit_records_us[];
extern u8 player_bolts_us[];
extern s32 challenge_mode_active(void);
extern f32 shield_charger_points_get(void);
extern f32 shield_charger_absorb_us(f32);
extern f32 hero_armor_damage_factor(s32);
extern void hero_sounds_stop(void);
extern void hero_point_local(void *, s32, f32, f32, f32);
extern s32 hero_change_state_holostar_clank_us(s32, s32);
extern void *damage_queue_get(void *, s32, s32);
extern void hero_damage_us(s32);
extern void rumble_start_id(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void hero_adjust_knockback(void *, s32, f32, f32);
extern void hero_scale_up_component(void *, void *, f32);
extern void charge_shot_cancel(s32);
extern void func_003886E8(void *, void *, f32);

/* localdecomp:start func_L23_004CBD00 */
s32 hero_handle_hit(s32 arg) {
    vu0_v4 v;
    struct MobyHit *o;
    struct Moby *m;
    struct MobyHit *h;
    s32 n;
    s32 fl;
    s32 s;
    f32 f;

    if (hero_us.state_type == 0x14 || hero_us.state_type == 7) {
        return 0;
    }
    if (hero_us.state == 0x74) {
        return 0;
    }
    if (hero_us.state == 0x31) {
        return 0;
    }
    if (hero_us.timer_1fc != 0) {
        return 0;
    }
    if (game_mode_current_holostar_us != 0) {
        return 0;
    }
    hero_us.x2808 = 0;
    if (hero_us.body_moby->hit == 0xFF) {
        return 0;
    }
    o = &moby_hit_records_us[hero_us.body_moby->hit];
    if (o->victim != hero_us.body_moby) {
        return 0;
    }
    if (hero_us.body_kind == 2) {
        if (!(o->flags & 2)) {
            return 0;
        }
    } else if (!(o->flags & 9)) {
        return 0;
    }
    if (hero_us.giant_clank != 0) {
        return 0;
    }
    if (o->damage != 0.0f && challenge_mode_active() != 0 && hero_us.body_kind != 5) {
        player_bolts_us[0x5A] = 0;
        player_bolts_us[0x5B] = 0;
    }
    if (shield_charger_points_get() != 0.0f && hero_us.body_kind == 0 && !(o->flags & 0x20000000)) {
        f = shield_charger_absorb_us(o->damage);
        o->damage = f;
        if (f == 0.0f) {
            return 0;
        }
    }
    if ((o->flags & 0x20000000) && hero_us.body_kind == 0) {
        {
            s32 k = *(s16 *)(player_bolts_us + 0x40);
            if (k >= 5) {
                k = 4;
            }
            if (k < 0) {
                k = 0;
            }
            o->damage = o->damage / hero_armor_damage_factor(k);
        }
    }
    hero_us.x2808 = o->attacker;
    if (hero_us.state_type == 0xF) {
        hero_us.x664 = o;
        hero_us.x62E = 1;
        return 0;
    }
    if (hero_us.body_kind == 2) {
        s32 hp = hero_us.x1A84 - (s32)o->damage;
        hero_us.x1A84 = hp;
        if (hp < 0) {
            hero_us.x1A84 = 0;
        }
    }
    if (arg != 0) {
    hero_sounds_stop();
    fl = 0;
    if (o->pushed & 1) {
        v = *(vu0_v4 *)&o->momentum;
        if (o->momentum.w == 5627.9248f) {
            fl = 1;
        }
    } else if (o->attacker != 0) {
        vec_sub_ba(&v, &hero_us.pos, &o->attacker->position);
    } else {
        hero_point_local(&v, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (hero_us.body_kind) {
    case 0:
        m = hero_us.x2808;
        if (m != 0) {
            s = m->oclass;
            if (s == 0x4EB || s == 0x558 || s == 0x1C5F) {
                hero_change_state_holostar_clank_us(0x82, 1);
                return 1;
            }
        }
        if ((hero_us.state == 1 || hero_us.state == 0x1D ||
             hero_us.hero_camera_mode == 2) && !(o->flags & 8)) {
            h = damage_queue_get(hero_us.body_moby, 1, 0);
            if (h != 0) {
                hero_damage_us((s32)h->damage);
            }
            if (hero_us.health == 0) {
                hero_change_state_holostar_clank_us(0x16, 1);
            } else {
                rumble_start_id(0x12, 0);
            }
            hero_us.timer_1fc = 0x4D;
            if (hero_us.x21C == 0) {
                hero_us.x21C = 0x12;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (hero_us.state_type == 0x12) {
            hero_change_state_holostar_clank_us(0x77, 1);
        } else if (hero_us.state_type == 0x11) {
            hero_change_state_holostar_clank_us(0x78, 1);
        } else if (o->flags & 8) {
            hero_change_state_holostar_clank_us(0x91, 1);
        } else {
            hero_change_state_holostar_clank_us(0x16, 1);
        }
        if (hero_us.state == 0x91) {
            qzero(&v);
            break;
        }
        hero_adjust_knockback(&v, fl, hero_us.walk_slow_flag ? 0.0f : 0.055000003f, 0.028333336f);
        if (fl != 0 && o->unk_28 == 4) {
            hero_scale_up_component(&v, &v, 2.0f);
        }
        break;
    case 1:
        hero_change_state_holostar_clank_us(0x42, 1);
        hero_adjust_knockback(&v, fl, 0.050000004f, 0.050000004f);
        break;
    case 2:
        if ((o->flags & 4) || hero_us.x1A84 <= 0) {
            hero_change_state_holostar_clank_us(0x5D, 1);
            charge_shot_cancel((s32)hero_us.body_moby);
            func_003886E8(&v, &v, 0.095f);
        } else {
            qzero(&v);
        }
        break;
    case 3:
        hero_change_state_holostar_clank_us(0x55, 1);
        hero_adjust_knockback(&v, fl, 0.083333336f, 0.040000003f);
        break;
    }
    vec_add_ba(&hero_us.intended_vel, &hero_us.intended_vel, &v);
    vec_add_ba(&hero_us.vel, &hero_us.vel, &v);
    } else if (hero_us.timer_1fc == 0) {
        h = damage_queue_get(hero_us.body_moby, 1, 0);
        if (h != 0) {
            hero_damage_us((s32)h->damage);
        } else {
            hero_damage_us(1);
        }
        hero_us.timer_1fc = 0x4D;
    }
    return 1;
}
/* localdecomp:end func_L23_004CBD00 */
