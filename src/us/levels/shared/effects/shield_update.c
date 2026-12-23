#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00341910 (src/levels/shared/L01_00340670.c).
 * Particle lifetimes and timer values are in 60 Hz frames. */
/* localdecomp:start func_L01_003410E8 */
#include "vu0.h"

typedef struct {
    u8 a, b;
    u8 pad2[238];
} WeaponRow;
extern vu0_q hero_position_us;
extern vu0_v4 D_L01_001E2A40_003410E8;
extern void fe_func_003C2880(void *);
extern void fe_func_0038CE20(void *, void *, f32);
extern void draw_callback2_add(void (*)(u8 *), char *);
extern s32 fe_func_0038DBD8(s32, s32, f32);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_003824E0(f32, f32);
extern u8 *shield_charger_fire_us(s32);

typedef struct {
    f32 last;
    s16 age;
    s16 pad6;
    s32 color;
    s32 slot;
    f32 f10;
    s32 flag14;
    s16 timers[4];
    u8 *targets[4];
} ShieldVars;
typedef struct {
    s16 h0;
    u8 b2, b3;
    u8 *p4;
    u8 pad8[8];
    f32 off[3];
} ShieldSparkleFollow;
typedef struct {
    u8 b0, b1, b2, b3;
    u32 c4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    f32 pos[4];
    ShieldSparkleFollow q;
} ShieldSparkle;
typedef struct {
    u8 a, b;
    u8 pad2[0x6A];
    f32 damage;
} ShieldWeaponDamageRow;
typedef struct {
    vu0_v4 dir;
    u8 *source;
    s32 flags;
    u8 kind;
    u8 sub;
    u16 id;
    f32 damage;
    s32 one;
} ShieldZapHit;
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
extern u8 hero_us[];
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
/* the head copy as an inline helper, as the matched L39 sibling's vcopy_005635D0. */
static __inline__ void vcopy_003410E8(vu0_v4 *d, vu0_v4 *v)
{
    *d = *v;
}
void shield_draw(u8 *self);
static __inline__ void stop_003410E8(u8 *self, ShieldVars *v)
{
    extern void fe_func_003A4F28(s32);
    if (v->slot != -1) {
        u8 *rec = sound_slots_base_us + (v->slot << 7);
        if (*(u8 **)(rec + 0xDC) == self && rec[0xD0] != 0)
            fe_func_003A4F28(v->slot);
    }
    v->slot = -1;
}
void shield_update_us(u8 *self)
{
    extern s32 fe_func_003A52A0(s32, s32, void *);
    extern void shield_charger_tick(void);
    extern void shield_charger_clear(void);
    extern s32 sound_slot_active_for_moby(u8 *, s32);
    /* As in `shield_charger_fire_us`, five levels call the second copy of this getter. */
    extern f32 func_L01_004C5828_003410E8(void);
    extern s32 shield_holds(f32 t);
    extern s32 fe_func_0038CB00(void *);
    extern s32 fe_func_0038CAD0(void *);
    extern void fe_func_003C2F58(s32 a, s32 b, void *c);
    extern f32 fe_func_00382538(void);
    extern void fe_func_00382760(f32 * out, f32 length, f32 a, f32 b);
    extern ShieldSparkle *particle_spawn_follow_sparkle(void *, s32, s32, s32);
    extern s32 timer_tick_seconds(void *);
    extern s32 fe_func_003D4D00(f32, void *, s32, void *, s32);
    extern f32 *fe_func_00382348(void *);
    extern void fe_func_0038CF68(void *out, void *in, f32 s);
    extern void damage_queue(void *, void *);
    extern void shield_zap_sparkles_us(vu0_q * at, s32 colour);
    extern s32 lightning_bolt_spawn_us(void *, s32, void *, s32, s32);
    extern void fe_func_00382580(void *, f32, f32);
    extern void fe_func_0038D890(void *, void *, void *, f32);
    extern u8 *particle_type_textures_us[];
    vu0_v4 tmp, v10, p;
    ShieldVars *v;
    s32 level, j, last, col;
    f32 t;
    u8 *base;

    v = *(ShieldVars **)(self + 0x68);
    if (game_mode_current_us != 0)
        return;
    *(vu0_q *)(self + 0x10) = hero_position_us;
    shield_charger_tick();
    if (game_mode_current_us == 0 && *(s32 *)((u8 *)&hero_position_us + 0x2544) != 0x74) {
        if (sound_slot_active_for_moby(self, v->slot) == 0)
            v->slot = fe_func_003A52A0(3, 4, self);
    } else if (sound_slot_active_for_moby(self, v->slot) != 0) {
        stop_003410E8(self, v);
    }
    level = (weapon_table_l01_us + item_weapon_rows_us[0x16])->b;
    if (level >= 4 && *(s16 *)(self + 0xAA) == 0xA5C && func_L01_004C5828_003410E8() == 0.0f) {
        s32 saved = D_L01_001DD2D8_003410E8;
        D_L01_001DD2D8_003410E8 = 0;
        if (shield_charger_fire_us(level)) {
            stop_003410E8(self, v);
            fe_func_003A52A0(2, 0, self);
            D_L01_001DD2D8_003410E8 = 0;
            fe_func_003C2880(self);
            return;
        }
        D_L01_001DD2D8_003410E8 = saved;
    }
    t = func_L01_004C5828_003410E8();
    if (shield_holds(t) == 0 || shield_bolts_fired_us == 0x28) {
        stop_003410E8(self, v);
        shield_bolts_fired_us = 0;
        shield_charger_clear();
        fe_func_003A52A0(2, 0, self);
        D_L01_001DD2D8_003410E8 = 0;
        fe_func_003C2880(self);
        return;
    }
    if (t != v->last) {
        u8 *pd = item_xp_us;
        *(s32 *)(pd + 0x58) += (s32)fabs_asm(v->last - t) << 5;
        v->last = t;
        v->age = D_L01_001DD2D4_003410E8;
    }
    {
        f32 ratio = (f32)v->age / (f32)(D_L01_001DD2D4_003410E8);
        /* one fe_func_0038DBD8 call per arm, as rac2's ctx->colour = FastTweenColor(...) in each arm; cross-jumping
           merges them into retail's single call. */
        if (level >= 4) {
            v->color = fe_func_0038DBD8(0xA06565, 0x3030A0, ratio);
        } else if (level == 3) {
            v->color = fe_func_0038DBD8(0x905020, 0x2040A0, ratio);
        } else if (level == 2) {
            v->color = fe_func_0038DBD8(0x205020, 0x3030A0, ratio);
        } else if (level == 1) {
            v->color = fe_func_0038DBD8(0x204090, 0xA04020, ratio);
        } else {
            v->color = fe_func_0038DBD8(0x202090, 0xA02020, ratio);
        }
    }
    fe_func_0038CB00(&v->age);
    col = 0x4080FF;
    {
        base = hero_us;
        fe_func_0038CE20(&tmp, *(u8 **)(base + 0x25C0) + 0xE0, 0.75f);
        vec_add_ab(self + 0x10, base + 0x80, &tmp);
        fe_func_003C2F58(*(s32 *)(base + 0x25C0), 10, &v10);
    }
    if (level >= 2)
        col = 0xFF8040;
    for (j = 0; j < 8; j++) {
        if (shield_sparkle_particles_us[j] == 0) {
            s32 life;
            ShieldSparkle *o;
            life = fe_func_00382498(shield_sparkle_life_min_us, shield_sparkle_life_max_us);
            fe_func_00382760((f32 *)&p, shield_trail_radius_us, fe_func_00382538(), fe_func_00382538());
            vec_add_ab(&p, &p, &v10);
            o = (ShieldSparkle *)(shield_sparkle_particles_us[j] = (s32)particle_spawn_follow_sparkle(&p, life, 2, 1));
            if (o) {
                ShieldSparkleFollow *q = &o->q;
                q->off[0] = o->pos[0] - *(f32 *)(self + 0x10);
                q->off[1] = o->pos[1] - *(f32 *)(self + 0x14);
                q->off[2] = o->pos[2] - *(f32 *)(self + 0x18);
                q->p4 = self;
                o->c4 = D_L01_001DD2C4_003410E8 | col;
                o->fC = D_L01_001DD2C0_003410E8 * 210000.0f;
                o->b2 = particle_type_textures_us[D_L01_001DD2C8_003410E8][1];
                shield_sparkle_timers_us[j] = life;
            }
            o = particle_spawn_follow_sparkle(&p, life, 2, 1);
            if (o) {
                ShieldSparkleFollow *q = &o->q;
                q->off[0] = o->pos[0] - *(f32 *)(self + 0x10);
                q->off[1] = o->pos[1] - *(f32 *)(self + 0x14);
                q->off[2] = o->pos[2] - *(f32 *)(self + 0x18);
                q->p4 = self;
                o->c4 = 0x307F7F7F;
                o->fC = D_L01_001DD2C0_003410E8 * 210000.0f * 0.3f;
                o->b2 = particle_type_textures_us[D_L01_001DD2C8_003410E8][1];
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
            if (fe_func_0038CB00(&v->timers[i])) {
                v->targets[i] = 0;
                last = i;
            }
        }
    }
    if (timer_tick_seconds(&v->f10) && level < 4) {
        ShieldZapHit dmg;
        vu0_v4 tmp2, q;
        s32 i, n;
        u8 *obj;
        f32 *r;
        u8 *cam = hero_us;
        n = fe_func_003D4D00(shield_shell_scale_us * 0.3f, self + 0x10, 1, *(void **)(cam + 0x25C0), 0);
        if (n) {
            dmg.flags = 0x10000;
            dmg.one = 1;
            dmg.dir.w = 5627.9248f;
            dmg.kind = 3;
            dmg.damage = ((ShieldWeaponDamageRow *)(weapon_table_l01_us + item_weapon_rows_us[0x16]))->damage;
            dmg.sub = 2;
            dmg.id = *(u16 *)(self + 0xAA);
            dmg.source = self;
            for (i = 0; i < n; i++) {
                obj = ball_touched_mobys_us[i];
                if (obj[0x31] == 0 || obj == 0 || obj[0x20] == 0xFE || obj[0x20] == 0xFD ||
                    *(u8 **)(obj + 0x24) == 0 || (*(u8 **)(obj + 0x24))[0x46] != 5)
                    continue;
                r = fe_func_00382348(obj);
                if (r != 0) {
                    if (*r <= 0.0f)
                        continue;
                    fe_func_0038CE20(&tmp2, self + 0xE0, r[4]);
                    vec_add_ab(&p, obj + 0x10, &tmp2);
                } else {
                    *(vu0_q *)&p = *(vu0_q *)(obj + 0x10);
                }
                vec_sub_ab(&dmg, &p, self + 0x10);
                fe_func_0038CF68(&dmg, &dmg, 1.0f);
                damage_queue(obj, &dmg);
                fe_func_0038CE20(&tmp2, &dmg, shield_shell_scale_us * 0.3f);
                vec_add_ba(&q, self + 0x10, &tmp2);
                shield_zap_sparkles_us((vu0_q *)&q, v->color);
                v->f10 = 0.5f;
            }
        }
    }
    if (game_mode_current_us == 0 && level >= 4 && v->flag14 == 0) {
        base = hero_us;
        if (base[0x25ED] == 0 && *(s32 *)(base + 0x1220) >= 0x17) {
            s32 i, n;
            u8 *obj;
            f32 *r;
            n = fe_func_003D4D00(D_L01_001DD298_003410E8, self + 0x10, 1, *(void **)(base + 0x25C0), 0);
            if (n)
                for (i = 0; i < n; i++) {
                    s32 idx;
                    s32 k;
                    obj = ball_touched_mobys_us[i];
                    if (obj[0x31] == 0 || obj == 0 || obj[0x20] == 0xFE || obj[0x20] == 0xFD ||
                        *(u8 **)(obj + 0x24) == 0 || (*(u8 **)(obj + 0x24))[0x46] != 5)
                        continue;
                    r = fe_func_00382348(obj);
                    if (r != 0 && *r <= 0.0f)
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
                        fe_func_003A52A0(5, 0, self);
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
            if (fe_func_0038CB00(&D_L01_001E1A10_003410E8[i]))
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
                fe_func_00382580(&dir, D_L01_001DD2CC_003410E8, D_L01_001DD2CC_003410E8);
                vcopy_003410E8(&shield_arc_points_us[i][0], &p);
                shield_arc_points_us[i][0].w = 0.04f;
                for (j = 1; j < 10; j++) {
                    vec_sub_ab(&rel, &shield_arc_points_us[i][j - 1], &D_L01_001E2A40_003410E8);
                    fe_func_0038D890(&dir, &dir, &rel, fe_func_003824E0(0.08726646f, 1.3089969f) * sign);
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
