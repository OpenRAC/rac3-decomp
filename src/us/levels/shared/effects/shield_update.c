#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/sound.h"
#include "structs/effects_types.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `shield_update` in src/levels/shared/effects/ribbon_glow_draw.c: particle
 * lifetimes and timer values are in 60 Hz frames.
 */
/* localdecomp:start func_L01_003410E8 */
#include "vu0.h"

typedef struct {
    u8 a, b;
    u8 pad2[238];
} WeaponRow;
extern vu0_q hero_position_us;
extern vu0_v4 D_L01_001E2A40_003410E8;
extern void moby_remove_us(void *);
extern void fe_func_0038CE20(void *, void *, f32);
extern void draw_callback2_add(void (*)(u8 *), char *);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 fe_func_00382498(s32, s32);
extern f32 rand_range_us(f32, f32);
extern u8 *shield_charger_fire_us(s32);

typedef struct {
    f32 last;
    s16 age;
    s16 pad6;
    s32 color;
    s32 slot;
    f32 unk_10;
    s32 flag14;
    s16 timers[4];
    u8 *targets[4];
} ShieldVars;
__asm__(".extern D_L01_001DD280, 4");
__asm__(".extern D_L01_001DD288, 4");
__asm__(".extern D_L01_001DD298_003410E8, 4");
__asm__(".extern D_L01_001DD29C, 4");
__asm__(".extern D_L01_001DD2A0, 4");
__asm__(".extern D_L01_001DD2B8, 4");
__asm__(".extern D_L01_001DD2BC, 4");
__asm__(".extern D_L01_001DD2C0_003410E8, 4");
__asm__(".extern D_L01_001DD2C4_003410E8, 4");
__asm__(".extern D_L01_001DD2C8_003410E8, 4");
__asm__(".extern D_L01_001DD2CC_003410E8, 4");
__asm__(".extern D_L01_001DD2D4_003410E8, 4");
__asm__(".extern D_L01_001DD2D8_003410E8, 4");
extern s32 game_mode_current_us;
extern s32 shield_sparkle_size;
extern f32 shield_shell_scale_us;
extern f32 D_L01_001DD298_003410E8;
extern s32 shield_bolts_fired_us;
extern f32 shield_trail_radius_us;
extern s32 shield_sparkle_life_min_us;
extern s32 shield_sparkle_life_max_us;
extern f32 D_L01_001DD2C0_003410E8;
extern u32 D_L01_001DD2C4_003410E8;
extern s32 D_L01_001DD2C8_003410E8;
extern f32 D_L01_001DD2CC_003410E8;
extern s32 D_L01_001DD2D4_003410E8;
extern s32 D_L01_001DD2D8_003410E8;
extern struct Hero hero_us;
extern u8 item_weapon_rows_us[];
extern WeaponRow weapon_table_l01_us[];
extern u8 sound_slots_base_us[];
extern u8 item_xp_us[];
/* .sdata: rac2's MACRO_ADDR (retail's unsplit la), as this file's `shield_sparkle_particles_us`. */
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern u8 *ball_touched_mobys_us[];
extern s32 shield_sparkle_particles_us[] __attribute__((section(".sdata")));
extern s32 shield_sparkle_timers_us[] __attribute__((section(".sdata")));
extern s16 D_L01_001E1A10_003410E8[] __attribute__((section(".sdata")));
extern s16 D_L01_001E1A20_003410E8[] __attribute__((section(".sdata")));
extern s16 shield_arc_lifetimes_us[] __attribute__((section(".sdata")));
extern vu0_v4 shield_arc_points_us[][10];

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2544];
    /* 0x2544 */ s32 unk_2544;
} ShieldUpdateHeroPosition;

/* the head copy as an inline helper, as the matched L39 sibling's vcopy_005635D0. */
static __inline__ void vcopy_003410E8(vu0_v4 *d, vu0_v4 *v)
{
    *d = *v;
}
void shield_draw(u8 *self);
static __inline__ void stop_003410E8(u8 *self, ShieldVars *v)
{
    extern void sound_stop_us(s32);
    if (v->slot != -1) {
        struct SoundSlot *rec = sound_slots_base_us + (v->slot << 7);
        if (rec->owner == self && rec->state != 0)
            sound_stop_us(v->slot);
    }
    v->slot = -1;
}
/* Update of the shield: keeps it on the hero, runs its hum, turns lost shield points into weapon
   XP and a color flash, and removes it when it runs out. It damages enemies that touch it below
   level 4 and fires lightning bolts at nearby ones from level 4, and refreshes its sparkles and
   arcs. */
void shield_update_us(struct Moby *self)
{
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern void shield_charger_tick(void);
    extern void shield_charger_clear(void);
    extern s32 sound_slot_active_for_moby(struct Moby *, s32);
    /* As in `shield_charger_fire_us`, five levels call the second copy of this getter. */
    extern f32 func_L01_004C5828_003410E8(void);
    extern s32 shield_holds(f32 t);
    extern s32 timer_tick_short_us(void *);
    extern s32 fe_func_0038CAD0(void *);
    extern void moby_point_position_us(s32 a, s32 b, void *c);
    extern f32 rand_angle_us(void);
    extern void fe_func_00382760(f32 * out, f32 length, f32 a, f32 b);
    extern ShieldSparkle *particle_spawn_follow_sparkle(void *, s32, s32, s32);
    extern s32 timer_tick_seconds(void *);
    extern s32 ball_damage_us(f32, void *, s32, void *, s32);
    extern struct DamageRecord *moby_damage_record_us(void *);
    extern void vec_set_length_us(void *out, void *in, f32 s);
    extern void damage_queue(void *, void *);
    extern void shield_zap_sparkles_us(vu0_q * at, s32 colour);
    extern s32 lightning_bolt_spawn_us(void *, s32, void *, s32, s32);
    extern void rand_direction_us(void *, f32, f32);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern u8 *particle_type_textures_us[];
    vu0_v4 tmp, v10, p;
    ShieldVars *v;
    s32 level, j, last, col;
    f32 t;
    struct Hero *base;

    v = self->pvar;
    if (game_mode_current_us != 0)
        return;
    *(vu0_q *)&self->position = hero_position_us;
    shield_charger_tick();
    if (game_mode_current_us == 0 && ((ShieldUpdateHeroPosition *)(&hero_position_us))->unk_2544 != 0x74) {
        if (sound_slot_active_for_moby(self, v->slot) == 0)
            v->slot = moby_play_sound_us(3, 4, self);
    } else if (sound_slot_active_for_moby(self, v->slot) != 0) {
        stop_003410E8(self, v);
    }
    level = (weapon_table_l01_us + item_weapon_rows_us[0x16])->b;
    if (level >= 4 && self->oclass == 0xA5C && func_L01_004C5828_003410E8() == 0.0f) {
        s32 saved = D_L01_001DD2D8_003410E8;
        D_L01_001DD2D8_003410E8 = 0;
        if (shield_charger_fire_us(level)) {
            stop_003410E8(self, v);
            moby_play_sound_us(2, 0, self);
            D_L01_001DD2D8_003410E8 = 0;
            moby_remove_us(self);
            return;
        }
        D_L01_001DD2D8_003410E8 = saved;
    }
    t = func_L01_004C5828_003410E8();
    if (shield_holds(t) == 0 || shield_bolts_fired_us == 0x28) {
        stop_003410E8(self, v);
        shield_bolts_fired_us = 0;
        shield_charger_clear();
        moby_play_sound_us(2, 0, self);
        D_L01_001DD2D8_003410E8 = 0;
        moby_remove_us(self);
        return;
    }
    if (t != v->last) {
        struct ItemXpRecord *pd = item_xp_us;
        pd->unk_58 += (s32)fabs_asm(v->last - t) << 5;
        v->last = t;
        v->age = D_L01_001DD2D4_003410E8;
    }
    {
        f32 ratio = (f32)v->age / (f32)(D_L01_001DD2D4_003410E8);
        /* one colour_lerp_us call per arm, as rac2's ctx->colour = FastTweenColor(...) in each arm; cross-jumping
           merges them into retail's single call. */
        if (level >= 4) {
            v->color = colour_lerp_us(0xA06565, 0x3030A0, ratio);
        } else if (level == 3) {
            v->color = colour_lerp_us(0x905020, 0x2040A0, ratio);
        } else if (level == 2) {
            v->color = colour_lerp_us(0x205020, 0x3030A0, ratio);
        } else if (level == 1) {
            v->color = colour_lerp_us(0x204090, 0xA04020, ratio);
        } else {
            v->color = colour_lerp_us(0x202090, 0xA02020, ratio);
        }
    }
    timer_tick_short_us(&v->age);
    col = 0x4080FF;
    {
        base = &hero_us;
        fe_func_0038CE20(&tmp, &base->body_moby->matrix[2], 0.75f);
        vec_add_ab(&self->position, &base->pos, &tmp);
        moby_point_position_us((s32)base->body_moby, 10, &v10);
    }
    if (level >= 2)
        col = 0xFF8040;
    for (j = 0; j < 8; j++) {
        if (shield_sparkle_particles_us[j] == 0) {
            s32 life;
            ShieldSparkle *o;
            life = fe_func_00382498(shield_sparkle_life_min_us, shield_sparkle_life_max_us);
            fe_func_00382760((f32 *)&p, shield_trail_radius_us, rand_angle_us(), rand_angle_us());
            vec_add_ab(&p, &p, &v10);
            o = (ShieldSparkle *)(shield_sparkle_particles_us[j] = (s32)particle_spawn_follow_sparkle(&p, life, 2, 1));
            if (o) {
                ShieldSparkleFollow *q = &o->hit_pos;
                q->off[0] = o->pos[0] - self->position.x;
                q->off[1] = o->pos[1] - self->position.y;
                q->off[2] = o->pos[2] - self->position.z;
                q->owner = self;
                o->color = D_L01_001DD2C4_003410E8 | col;
                o->size = D_L01_001DD2C0_003410E8 * 210000.0f;
                o->unk_02 = particle_type_textures_us[D_L01_001DD2C8_003410E8][1];
                shield_sparkle_timers_us[j] = life;
            }
            o = particle_spawn_follow_sparkle(&p, life, 2, 1);
            if (o) {
                ShieldSparkleFollow *q = &o->hit_pos;
                q->off[0] = o->pos[0] - self->position.x;
                q->off[1] = o->pos[1] - self->position.y;
                q->off[2] = o->pos[2] - self->position.z;
                q->owner = self;
                o->color = 0x307F7F7F;
                o->size = D_L01_001DD2C0_003410E8 * 210000.0f * 0.3f;
                o->unk_02 = particle_type_textures_us[D_L01_001DD2C8_003410E8][1];
            }
        } else if (fe_func_0038CAD0(&shield_sparkle_timers_us[j])) {
            shield_sparkle_particles_us[j] = 0;
        }
    }
    fe_func_0038CAD0(&v->flag14);
    last = 0;
    {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (timer_tick_short_us(&v->timers[i])) {
                v->targets[i] = 0;
                last = i;
            }
        }
    }
    if (timer_tick_seconds(&v->unk_10) && level < 4) {
        ShieldZapHit dmg;
        vu0_v4 tmp2, q;
        s32 i, n;
        struct Moby *obj;
        struct DamageRecord *r;
        struct Hero *cam = &hero_us;
        n = ball_damage_us(shield_shell_scale_us * 0.3f, &self->position, 1, cam->body_moby, 0);
        if (n) {
            dmg.flags = 0x10000;
            dmg.one = 1;
            dmg.dir.w = 5627.9248f;
            dmg.kind = 3;
            dmg.damage = ((ShieldWeaponDamageRow *)(weapon_table_l01_us + item_weapon_rows_us[0x16]))->damage;
            dmg.sub = 2;
            dmg.oclass = (u16)self->oclass;
            dmg.source = self;
            for (i = 0; i < n; i++) {
                obj = ball_touched_mobys_us[i];
                if (obj->in_view == 0 || obj == 0 || obj->state == 0xFE || obj->state == 0xFD ||
                    (u8 *)obj->pclass == 0 || obj->pclass->kind != 5)
                    continue;
                r = moby_damage_record_us(obj);
                if (r != 0) {
                    if (r->health <= 0.0f)
                        continue;
                    fe_func_0038CE20(&tmp2, &self->matrix[2], r->aim_height);
                    vec_add_ab(&p, &obj->position, &tmp2);
                } else {
                    p = obj->position;
                }
                vec_sub_ab(&dmg, &p, &self->position);
                vec_set_length_us(&dmg, &dmg, 1.0f);
                damage_queue(obj, &dmg);
                fe_func_0038CE20(&tmp2, &dmg, shield_shell_scale_us * 0.3f);
                vec_add_ba(&q, &self->position, &tmp2);
                shield_zap_sparkles_us((vu0_q *)&q, v->color);
                v->unk_10 = 0.5f;
            }
        }
    }
    if (game_mode_current_us == 0 && level >= 4 && v->flag14 == 0) {
        base = &hero_us;
        if (base->no_firing == 0 && base->item_slots[0].ticks >= 0x17) {
            s32 i, n;
            struct Moby *obj;
            struct DamageRecord *r;
            n = ball_damage_us(D_L01_001DD298_003410E8, &self->position, 1, (void *)base->body_moby, 0);
            if (n)
                for (i = 0; i < n; i++) {
                    s32 idx;
                    s32 k;
                    obj = ball_touched_mobys_us[i];
                    if (obj->in_view == 0 || obj == 0 || obj->state == 0xFE || obj->state == 0xFD ||
                        (u8 *)obj->pclass == 0 || obj->pclass->kind != 5)
                        continue;
                    r = moby_damage_record_us(obj);
                    if (r != 0 && r->health <= 0.0f)
                        continue;
                    idx = -1;
                    /* v->targets[k] through the byte offset k << 2, as rac2's func_PAL_L00_003C7B10 (retail forms v + (k << 2) first). */
                    for (k = 0; k < 4 && ball_touched_mobys_us[i] != ((u8 **)((char *)v + (k << 2)))[8]; k++) {
                        if (((u8 **)((char *)v + (k << 2)))[8] == 0)
                            idx = k;
                    }
                    if (k != 4)
                        continue;
                    if (idx < 0)
                        break;
                    v->targets[idx] = ball_touched_mobys_us[i];
                    if (lightning_bolt_spawn_us(v->targets[idx], shield_sparkle_size, zero_vector_us_l01, 0, 0)) {
                        shield_bolts_fired_us++;
                        moby_play_sound_us(5, 0, self);
                        v->timers[last] = fe_func_00382498(0x14, 0x3C);
                    }
                    break;
                }
        }
    }
    p = v10;
    {
        s32 i;
        for (i = 0; i < 5; i++) {
            if (timer_tick_short_us(&D_L01_001E1A10_003410E8[i]))
                D_L01_001E1A10_003410E8[i] = 0;
            if (D_L01_001E1A10_003410E8[i] == 0) {
                vu0_v4 dir, rel;
                s32 j, life;
                f32 sign;
                life = fe_func_00382498(3, 0x2D);
                sign = 1.0f;
                D_L01_001E1A10_003410E8[i] = life;
                shield_arc_lifetimes_us[i] = life;
                D_L01_001E1A20_003410E8[i] = 0x40;
                rand_direction_us(&dir, D_L01_001DD2CC_003410E8, D_L01_001DD2CC_003410E8);
                vcopy_003410E8(&shield_arc_points_us[i][0], &p);
                shield_arc_points_us[i][0].w = 0.04f;
                for (j = 1; j < 10; j++) {
                    vec_sub_ab(&rel, &shield_arc_points_us[i][j - 1], &D_L01_001E2A40_003410E8);
                    vec_rotate_axis_us(&dir, &dir, &rel, rand_range_us(DEG_TO_RAD(5.0f), DEG_TO_RAD(75.0f)) * sign);
                    sign = -sign;
                    vec_add_ab(&shield_arc_points_us[i][j], &shield_arc_points_us[i][j - 1], &dir);
                    shield_arc_points_us[i][j].w = 0.04f;
                }
            }
        }
    }
    draw_callback2_add(shield_draw, (char *)self);
}
/* localdecomp:end func_L01_003410E8 */
