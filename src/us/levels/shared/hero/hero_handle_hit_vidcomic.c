#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_004B7C30 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 *target;
    u32 flags;
    u8 kind;
    u8 pad29[3];
    f32 amount;
    u32 flags30;
    u8 pad34[4];
    u8 *moby;
    u8 pad3C[4];
} S_004BB918;
extern struct Hero hero_us;
extern s32 D_L30_001D6694_004B7C30;
__asm__(".extern D_L30_001D6694_004B7C30, 16");
extern S_004BB918 D_L30_001ED280_004B7C30[];
extern u8 player_bolts_us[];
extern s16 armor_worn_us[];
extern vu0_v4 hero_position_us;
extern vu0_v4 hero_intended_velocity_us[];
extern s32 challenge_mode_active(void);
extern f32 shield_charger_points_get(void);
extern f32 shield_charger_absorb_us(f32);
extern f32 hero_armor_damage_factor(s32);
extern void hero_sounds_stop(void);
extern void hero_point_local_us(s32, s32, f32, f32, f32);
extern s32 hero_change_state_vidcomic_us(s32, s32);
extern struct Moby *damage_queue_get(void *, u32, s32);
extern void hero_damage_us(int);
extern s32 rumble_start_id(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void hero_adjust_knockback(s32, s32, f32, f32);
extern void hero_scale_up_component(s32, s32, f32);
extern void hero_anim_set(s32, s32, f32);

/* Handles a hit queued on the hero's body: lets shields and armor reduce it, then, when react is
   set, changes state and knocks him back by body kind, otherwise only starts the invulnerability
   timer. Returns 1 when the hit is taken, 0 when there is none or it is ignored. */
s32 hero_handle_hit_vidcomic_us(s32 a0) {
    vu0_v4 buf;
    S_004BB918 *e;
    struct Moby *p;
    s32 hit;
    s32 n;
    s32 snd;

    if (hero_us.state_type == 0x14 || hero_us.state_type == 7) {
        return 0;
    }
    if (hero_us.state == 0x74) {
        return 0;
    }
    if (hero_us.state == 0x31 || hero_us.invulnerable_frames != 0 || D_L30_001D6694_004B7C30 != 0) {
        return 0;
    }
    hero_us.attacker = 0;
    if (hero_us.body_moby->hit == 0xFF) {
        return 0;
    }
    e = &D_L30_001ED280_004B7C30[hero_us.body_moby->hit];
    if (e->moby != (u8 *)hero_us.body_moby) {
        return 0;
    }
    if (!(e->flags & 9)) {
        return 0;
    }
    if (hero_us.giant_clank != 0) {
        return 0;
    }
    if (e->amount != 0.0f && challenge_mode_active() != 0 && hero_us.body_kind != 5) {
        player_bolts_us[0x5A] = 0;
        player_bolts_us[0x5B] = 0;
    }
    if (shield_charger_points_get() != 0.0f && hero_us.body_kind == 0 && !(e->flags & 0x20000000)) {
        e->amount = shield_charger_absorb_us(e->amount);
        if (e->amount == 0.0f) {
            return 0;
        }
    }
    if ((e->flags & 0x20000000) && hero_us.body_kind == 0) {
        n = armor_worn_us[0];
        if (n > 4) {
            n = 4;
        }
        if (n < 0) {
            n = 0;
        }
        e->amount = e->amount / hero_armor_damage_factor(n);
    }
    hero_us.attacker = e->target;
    if (hero_us.state_type == 0xF) {
        hero_us.pending_hit = e;
        hero_us.grind_hit = 1;
        return 0;
    }
    if (hero_us.body_kind == 5 && hero_us.state_type == 6 && !(e->flags & 0x30000) &&
        hero_us.state_timer < 0x14) {
        return 0;
    }
    if (a0 != 0) {
        hero_sounds_stop();
        hit = 0;
        if (e->flags30 & 1) {
            buf = e->pos;
            if (e->pos.w == 5627.925f) {
                hit = 1;
            }
        } else if (e->target != 0) {
            vec_sub_ba(&buf, &hero_position_us, e->target + 0x10);
        } else {
            hero_point_local_us((s32)&buf, 0, -1.0f, 0.0f, 0.0f);
        }
        switch (hero_us.body_kind) {
        case 0:
            p = hero_us.attacker;
            if (p != 0 && (p->oclass == 0x4EB || p->oclass == 0x558 ||
                           p->oclass == 0x1C5F)) {
                hero_change_state_vidcomic_us(0x82, 1);
                return 1;
            }
            if ((hero_us.state == 1 || hero_us.state == 0x1D ||
                 hero_us.look_cam_mode == 2) && !(e->flags & 8)) {
                p = damage_queue_get(hero_us.body_moby, 1, 0);
                if (p != 0) {
                    hero_damage_us(((struct MobyHit *)p)->damage);
                }
                if (hero_us.health == 0) {
                    hero_change_state_vidcomic_us(0x16, 1);
                } else {
                    rumble_start_id(0x12, 0);
                }
                hero_us.invulnerable_frames = 0x4D;
                if (hero_us.unk_21C == 0) {
                    hero_us.unk_21C = 0x12;
                }
                hero_play_sound(0x14, 0);
                return 0;
            }
            if (hero_us.state_type == 0x12) {
                hero_change_state_vidcomic_us(0x77, 1);
            } else if (hero_us.state_type == 0x11) {
                hero_change_state_vidcomic_us(0x78, 1);
            } else if (e->flags & 8) {
                hero_change_state_vidcomic_us(0x91, 1);
            } else {
                hero_change_state_vidcomic_us(0x16, 1);
            }
            if (hero_us.state == 0x91) {
                qzero(&buf);
            } else {
                hero_adjust_knockback((s32)&buf, hit, hero_us.walk_slow_flag ? 0.0f : 0.055000003427267075f, 0.028333336114883423f);
                if (hit && e->kind == 4) {
                    hero_scale_up_component((s32)&buf, (s32)&buf, 2.0f);
                }
            }
            break;
        case 1:
            hero_change_state_vidcomic_us(0x42, 1);
            hero_adjust_knockback((s32)&buf, hit, 0.050000004f, 0.050000004f);
            break;
        case 5:
            if (e->flags & 0x100000) {
                p = damage_queue_get(hero_us.body_moby, 0x100001, 0);
                if (p != 0) {
                    hero_damage_us(((struct MobyHit *)p)->damage);
                } else {
                    hero_damage_us(1);
                }
                hero_us.invulnerable_frames = 120;
                if (hero_us.health > 0) {
                    hero_change_state_vidcomic_us(0xAC, 1);
                } else {
                    hero_change_state_vidcomic_us(0x9F, 0);
                    hero_anim_set(0x28, 0x46, 7.0f);
                }
            } else {
                hero_us.invulnerable_frames = 120;
                hero_change_state_vidcomic_us(0x9E, 1);
                hero_adjust_knockback((s32)&buf, hit, 0.03333333507180214f, 0.01666666753590107f);
            }
            rumble_start_id(0x12, 0);
            break;
        case 3:
            hero_change_state_vidcomic_us(0x55, 1);
            hero_adjust_knockback((s32)&buf, hit, 0.0833333358168602f, 0.04000000283122063f);
            break;
        }
        vec_add_ab(&hero_intended_velocity_us[0], &hero_intended_velocity_us[0], &buf);
        vec_add_ab(&hero_intended_velocity_us[2], &hero_intended_velocity_us[2], &buf);
    } else {
        if (hero_us.invulnerable_frames != 0) {
            return 1;
        }
        p = damage_queue_get(hero_us.body_moby, 1, 0);
        if (p != 0) {
            hero_damage_us(((struct MobyHit *)p)->damage);
        } else {
            hero_damage_us(1);
        }
        hero_us.invulnerable_frames = 0x4D;
    }
    return 1;
}
/* localdecomp:end func_L30_004B7C30 */
