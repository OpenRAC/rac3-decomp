#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "common.h"
#include "structs/enemy.h"
#include "structs/effects_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_0038EF90 */
#include "vu0.h"
__asm__(".extern D_L01_001D7BE0, 4");
extern s32 challenge_current_index_us;
extern s32 level_current_us;
__asm__(".extern D_001D545C, 4");
extern s32 D_001D545C_0038EF90;
__asm__(".extern D_001D545C_0038EF90, 16");
__asm__(".extern D_L01_001DAA74, 4");
extern f32 challenge_mode_bolt_scale_alt_us;
extern struct Hero hero_us;
extern u8 item_weapon_rows_us[];
extern u8 weapon_table_l01_us[];

extern u8 *ball_touched_mobys_us[];
extern u8 item_xp_us[0x100];
extern u8 player_bolts_us[0x80];
extern u8 story_flags_us[];
extern u8 moby_kill_counts_us[];
extern u8 kill_bolt_pct_table_flagged_us[] __attribute__((section(".sdata")));
extern u8 kill_bolt_pct_table_us[] __attribute__((section(".sdata")));
extern f32 challenge_mode_bolt_scale_by_level_us[];
extern s32 level_custom_gravity_us;
__asm__(".extern D_L01_001D673C, 16");
extern s32 hero_ground_carry_check(void);
/* Update of the Infecto-Bomb's burst. On its first frame it damages the enemies within 5 units,
   probably marking them as infected, awards the weapon XP and starts the effects; after that it
   throws bubbles and gas (with rings at three timer values) until its timer runs out. */
void infecto_burst_update_us(struct Moby *obj) {
    extern void gravity_up(void *, void *);
    extern void vec_reflect(void *, void *, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void infecto_burst_start_fx_us(struct Moby *obj, f32 *dir1, f32 *dir2);
    extern s32 ball_damage_us(void *, s32, f32, void *, void *);
    extern struct DamageRecord *moby_damage_record_us(void *);
    extern s32 moby_is_class_500_to_540_us(void *);
    extern s32 challenge_kill_bolts(void);
    extern s32 moby_bolt_pct(u8 *, s32, s32);
    extern s32 challenge_mode_active(void);
    extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern void moby_set_state(void *, s32, s32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern s32 rand_int_us(s32, s32);
    extern s32 rand_below_us(s32);
    extern u8 *fx_ring_spawn_level(void *, s32, f32, f32);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern struct Particle *particle_spawn_bubble_us(void *, void *, f32, f32, s32);
    extern struct Particle *particle_spawn_gas_cloud(void *, u32, u32, f32, f32, s32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern s32 timer_tick_us(void *);
    extern void moby_remove_us(struct Moby *);
    InfectoBurstStartFxView a, c, b;
    struct InfectoBurstVars *vars = obj->pvar;
    s32 i;
    struct Particle *p;
    switch (obj->state) {
    case 0: {
        s32 n;
        gravity_up(&obj->position, &a);
        vec_reflect(&c, vars, &a);
        vec_set_length_us(&c, &c, 0.033333335f);
        infecto_burst_start_fx_us(obj, (f32 *)&c, (f32 *)&a);
        n = ball_damage_us(&obj->position, 0, 5.0f, obj, 0);
        {
            s32 j;
            for (j = 0; j < n; j++) {
                struct Moby *t;
                struct DamageRecord *info = moby_damage_record_us(ball_touched_mobys_us[j]);
                struct Hero *hero = &hero_us;
                u8 *w = item_weapon_rows_us;
                struct ItemXpRecord *stats = item_xp_us;
                f32 k600 = 600.0f;
                s32 h;
                if (info == 0) continue;
                if (ball_touched_mobys_us[j] == 0) continue;
                if (((struct Moby *)ball_touched_mobys_us[j])->pclass == 0) continue;
                if ((*(u8 **)&((struct Moby *)ball_touched_mobys_us[j])->pclass)[0x46] != 5) continue;
                if (ball_touched_mobys_us[j] == (u8 *)hero->body_moby) continue;
                h = ((struct Moby *)ball_touched_mobys_us[j])->oclass;
                if (h == 0x188A) continue;
                if (h == 0x1886) continue;
                if (moby_is_class_500_to_540_us(ball_touched_mobys_us[j]) != 0) continue;
                t = (struct Moby *)ball_touched_mobys_us[j];
                info->infected = 1;
                {
                    f32 gun = ((WeaponTableRow *)(w[0x37] * 0xF0 + weapon_table_l01_us))->gun;
                    info->infection_timer = (s32)(gun / info->health * k600);
                }
                if (info->infection_ended != 0) continue;
                h = t->oclass;
                if (h == 0x19DF || h == 0x19F1 || h == 0x1BC5 || h == 0x1A18 || h == 0x1A1C ||
                    h == 0x1A1F || h == 0x1A13 || h == 0x1666 || h == 0x1AFD || h == 0x1A0A ||
                    h == 0x16CB || h == 0x1BD9) continue;
                if ((u32)challenge_current_index_us < 0x29) {
                    if (challenge_current_index_us == 9) continue;
                    stats->unk_DC += challenge_kill_bolts();
                } else {
                    s32 q, idx2, r, bt;
                    struct Moby *t2;
                    if (challenge_current_index_us == 9) continue;
                    { struct PlayerBolt *g = player_bolts_us; q = (g->unk_38 + 0x31) / 0x32; }
                    t2 = ball_touched_mobys_us[j];
                    idx2 = (((s32)(t2->uid << 16)) >> 17) + (D_001D545C_0038EF90 << 10);
                    bt = moby_kill_counts_us[idx2];
                    if ((t2->uid & 1) ? ((bt >> 4) & 8) : (bt & 8)) {
                        s32 y = (s16)t2->uid;
                        r = moby_bolt_pct(kill_bolt_pct_table_flagged_us, t2->xp, y);
                    } else {
                        s32 y = (s16)t2->uid;
                        r = moby_bolt_pct(kill_bolt_pct_table_us, t2->xp, y);
                    }
                    r <<= hero->bolt_mult_exp;
                    if (challenge_mode_active() != 0) {
                        s32 mm = level_current_us;
                        s32 t = (s32)((f32)r * ((mm == 7 && story_flags_us[0x7B] != 0) ? challenge_mode_bolt_scale_alt_us : challenge_mode_bolt_scale_by_level_us[mm]));
                        r = t;
                    }
                    stats->unk_DC += r + q;
                }
            }
        }
        ball_damage_pushed(obj, &obj->position, 0x8000000, 0, 1, 0, 2.5f, 1.0f, 1.0f);
        moby_set_state(obj, 1, -1);
        break;
    }
    case 1: {
        s32 k;
        s32 type = vars->timer;
        if (type == 69 || type == 65 || type == 60) {
            f32 r = rand_range_us(3.5f, 4.5f);
            u8 *q = fx_ring_spawn_level(&obj->position, 5, r, 1.05f);
            if (q != 0) moby_set_colour(q, 0x52, 0xD1, 5);
        }
        for (k = 0; k < 2; k++) {
            f32 sp;
            struct Hero *hero = &hero_us;
            gravity_up(&obj->position, &a);
            vec_set_length_us(&a, &a, -1.0f);
            vec_add_ba(&a, &obj->position, &a);
            *(vu0_q *)&b = 0;
            b.f[0] = rand_range_us(-1.1f, 1.1f);
            b.f[1] = rand_range_us(-1.1f, 1.1f);
            b.f[2] = rand_range_us(0.5f, 1.0f);
            c = b;
            vec_set_length_us(&c, &c, rand_range_us(0.00333333365f, 0.010000001f));
            sp = rand_range_us(0.05f, 0.15f);
            p = particle_spawn_bubble_us(&a, &c, sp * 210000.0f, hero->pos.z + 1.0f, (s32)0x8810D162);
            if (p != 0) p->blend = rand_below_us(3) ? 0x48 : 0x44;
        }
        if (level_custom_gravity_us == 0 && hero_ground_carry_check() == 0) {
            /* The original branches back on i >= 0 after decrementing from zero.
               RAC2 uses the same one-pass particle loop in src/pal/levels/shared/L00_00390F48.c. */
            i = 0;
            do {
                f32 angle = rand_angle_us();
                f32 radius = rand_range_us(0.0f, 2.5f);
                f32 size = rand_range_us(0.0f, 1.5f);
                f32 life = rand_range_us(3.0f, 5.0f);
                s32 alpha = rand_int_us(100, 160);
                a.f[0] = fast_cos_us(angle) * radius;
                a.f[1] = fast_sin_us(angle) * radius;
                a.f[2] = 0.0f;
                vec_add_ba(&a, &a, &obj->position);
                p = particle_spawn_gas_cloud(&a, 0x5005D152, 0x5D152, size, life, alpha);
                if (p != 0) p->blend = rand_below_us(3) ? 0x48 : 0x44;
                i--;
            } while (i >= 0);
        }
        if (timer_tick_us(&vars->timer) != 0) moby_remove_us(obj);
        break;
    }
    }
}
/* localdecomp:end func_L01_0038EF90 */
