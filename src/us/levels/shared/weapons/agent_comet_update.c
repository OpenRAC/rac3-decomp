#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_weapons_records.h"
#include "common.h"

typedef union {
    vu0_q q;
    f32 f[4];
} AgentCometUpdateQuadwordVector;

extern void fe_func_0038CE20(f32 *, f32 *, f32);
#include "vu0.h"
extern void vec_set_length_us(void *dst, void *src, f32 scale);
extern void vec_copy_unless_flag(void *, void *);
extern s32 fe_func_0038CAD0(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void weapon_acid_mod_us(void *, s32, s32);
extern void damage_queue(void *, void *);
extern s32 entity_slot_is_held(s32, s32);
extern void moby_remove_us(u8 *);
extern u8 *hero_moby[];
extern void mat3_from_euler_vu0_us(u8 *, u8 *);
extern void vec_set_length_us(void *out, void *in, f32 length);
extern void fe_func_0038CE90(f32 *, f32 *, f32 *);
#include "vu0.h"
#include "vu0.h"
extern s32 D_L01_001DE004_00392F08, D_L01_001DE008_00392F08, D_L01_001DE00C_00392F08, D_L01_001DE010_00392F08, D_L01_001DE014_00392F08, D_L01_001DE018_00392F08, D_L01_001DE01C_00392F08;
#include "vu0.h"
extern s32 D_L01_001DE004_00393150, D_L01_001DE008_00393150, D_L01_001DE00C_00393150, D_L01_001DE010_00393150, D_L01_001DE014_00393150, D_L01_001DE018_00393150, D_L01_001DE01C_00393150;
#include "vu0.h"
extern s32 D_L01_001DE024_00393390, D_L01_001DE028_00393390, D_L01_001DE02C_00393390, D_L01_001DE030_00393390, D_L01_001DE034_00393390, D_L01_001DE038_00393390, D_L01_001DE03C_00393390;
extern f32 D_L01_001DE040_00393390, D_L01_001DDFF8_00393390, D_L01_001DDFFC_00393390;
#include "vu0.h"
extern s32 D_L01_001DE044_003937E8, D_L01_001DE048_003937E8, D_L01_001DE04C_003937E8, D_L01_001DE050_003937E8, D_L01_001DE054_003937E8, D_L01_001DE058_003937E8, D_L01_001DE05C_003937E8;
extern f32 D_L01_001DE060_003937E8, D_L01_001DDFFC_003937E8;
#include "vu0.h"
extern s32 random_next_us(void);
#include "vu0.h"
typedef vu0_v4 V_00393EF8;
typedef vu0_q Q_00393EF8;
extern int fe_func_00382498(int,int);
extern float rand_angle_us(void),rand_range_us(float,float),func_L01_00443A18(float,float);
extern void vec_rotate_axis_us(void *,void *,void *,float),vec_set_length_us(void *,void *,float);
#include "vu0.h"
#include "vu0.h"
extern void vec_set_length_us(void *dst, void *src, f32 s);
extern f32 rand_angle_us(void);
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_render.h"
#include "structs/weapon.h"
#include "structs/weapons_types.h"
extern f32 rand_range_us(f32 a, f32 b);
extern s32 fe_func_00382468(s32 a);
extern s32 fe_func_00382498(s32 a, s32 b);


/* localdecomp:start func_L01_00394068 */
#include "vu0.h"
typedef struct {
    vu0_v4 vel;                 /* 0x00 */
    vu0_v4 trail[3];            /* 0x10 */
    vu0_v4 normal;              /* 0x40 */
    s32 timer;                  /* 0x50 */
    f32 angle;                    /* 0x54 */
    f32 angle2;                    /* 0x58 */
    s32 unk_5C;
    s32 slot;                    /* 0x60 */
    s32 class_id;                    /* 0x64 */
    s32 effect;                 /* 0x68 */
    s32 stuck;                  /* 0x6C */
    s32 mode;                   /* 0x70 */
    void *target;               /* 0x74 */
} AgentCometVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;                 /* 0x10 */
    u8 state;                   /* 0x20 */
    u8 pad21[0x2C - 0x21];
    f32 scale;                    /* 0x2C */
    u8 pad30[4];
    u16 flags;                  /* 0x34 */
    u8 pad36[0x68 - 0x36];
    AgentCometVars *vars;            /* 0x68 */
    u8 pad6C[0x78 - 0x6C];
    s32 color;                  /* 0x78 */
    u8 pad7C[0xB8 - 0x7C];
    s32 parent;                    /* 0xB8 */
    u8 padBC[4];
    u8 matrix[0x10];               /* 0xC0 */
} AgentCometMoby;
extern struct CollResult coll_result_us;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern u8 zero_vector_us_l01;
extern f32 agent_comet_gravity_us;
__asm__(".extern D_L01_001DE104, 4");
extern void agent_comet_draw_callback(void *);
extern void projectile_curve_update(s32, void *, s32);
extern void target_mark_draw(void *, void *, s32);
extern void projectile_gravity(void *, void *, f32);
extern void aim_bend_to_point(void *, void *, f32, f32, f32);
extern void projectile_curve_release(s32);
extern void draw_callback_add(void *, void *);
extern f32 vec_length_us();
extern void fe_func_0038CDF8(void *, void *, void *, f32);
extern f32 angle_add_us(f32, f32);
extern struct Hero D_001A4BE0_003954E0;
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void ball_damage_pushed(void *, void *, f32, f32, f32, s32, s32, s32, s32);
extern void explosion_spawn_us(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
extern void comet_end_fx_us(void *, s32, void *, void *, f32);
extern u8 *particle_spawn_smoke_us(void *, s32, void *, u32, f32, f32, f32, f32, s32);
extern void particle_spawn_packed_frames_us(void *, void *, void *, s32, s32, s32, s32, s32, f32, s32, s32);
extern void agent_comet_glow_draw(void *, u32, f32, s32, f32, s32, s32, void *);

/* Update of the agents' comet. In flight it falls, homes on its target and trails smoke and
   sparks; on hitting something or a moby it deals damage and explodes, then lingers as a glow for
   15 frames before it is deleted. */
void agent_comet_update_us(AgentCometMoby *self) {
    AgentCometVars *st = self->vars;
    struct AgentCometRecord *obj;
    vu0_v4 *pos2;
    vu0_v4 old;         /* 0x90 */
    vu0_v4 to;          /* 0xA0 */
    vu0_v4 step;        /* 0xB0 */
    union { vu0_v4 v; s32 i[4]; } c0;  /* 0xC0 */
    vu0_v4 d0;          /* 0xD0 */
    CometHitRecord info;/* 0xE0 */
    vu0_v4 v110;        /* 0x110 */
    s32 i, k, n, g, hitp;
    f32 f;
    struct AgentCometRecord3 *p;
    struct AgentCometParticleData *q;

    if (self->state != 0) {
        vec_copy_unless_flag(&self->pos, &self->pos);
        for (i = 0; i < 3; i++) {
            vec_copy_unless_flag(&st->trail[i], &st->trail[i]);
        }
    }

    switch (self->state) {
    case 0:
        for (i = 0; i < 3; i++) {
            st->trail[i] = self->pos;
        }
        self->state = 1;
        if (D_001A4BE0_003954E0.look_cam_mode != 0) {
            aim_bend_to_point(st, &self->pos, vec_length_us(st), 30.0f, 1.39626336f);
        }
    case 1:

        {
            vu0_v4 *pos = &self->pos;
            old = *pos;
        }
        projectile_curve_update(st->effect, st, 0);
        vec_add_ab(&self->pos, &self->pos, &st->vel);
        if (st->target != 0) {
            target_mark_draw(&c0.v, st->target, 0);
            vec_sub_ba(&to, &c0.v, &self->pos);
            vec_set_length_us(&step, &to, 0.300000012f);
            vec_add_ab(&self->pos, &self->pos, &step);
        }
        vec_copy_unless_flag(&self->pos, &self->pos);
        projectile_gravity(&self->pos, st, agent_comet_gravity_us * 0.000277777785f);
        for (i = 2; i > 0; i--) {
            fe_func_0038CDF8(&st->trail[i], &st->trail[i], &st->trail[i - 1], 0.200000003f);
        }
        st->trail[0] = self->pos;
        st->angle = angle_add_us(st->angle, st->angle2);
        qzero(&to);
        to.y = st->angle * 0.5f;
        to.x = st->angle * 0.25f;
        to.z = st->angle * 0.375f;
        mat3_from_euler_vu0_us(self->matrix, (u8 *)&to);
        g = fe_func_00382498(0x7F, 0xFF);
        self->color = ((g << 16) + (g << 8) + g) | 0x7F000000;
        fe_func_0038CE20((f32 *)&step, (f32 *)st, -0.125f);
        if (random_next_us() % 10 == 0) {
            qzero(&d0);
            c0.v.x = self->pos.x + rand_range_us(-0.150000006f, 0.150000006f);
            c0.v.y = self->pos.y + rand_range_us(-0.150000006f, 0.150000006f);
            c0.v.z = self->pos.z + rand_range_us(-0.150000006f, 0.150000006f);
            d0.x = rand_range_us(-0.0250000004f, 0.0250000004f);
            d0.y = rand_range_us(-0.0250000004f, 0.0250000004f);
            d0.z = rand_range_us(0.0f, 0.0250000004f);
            vec_set_length_us(&d0, &d0, 0.0500000007f);
            particle_spawn_spark_us(&c0.v, &d0, 0, -1.0f, 0.0f);
        }
        if (fe_func_0038CAD0(&st->timer) != 0) {
            goto destroy;
        }
        if (coll_line_us(&old, &self->pos, 0, self, 0) != 0) {
            hitp = 1;
        } else {
            hitp = coll_sphere_push(&self->pos, 0, self, 0.0500000007f) != 0;
        }
        if (hitp) {
            obj = coll_result_us.moby;
            if (obj != 0) {
                if ((obj->unk_30 & 0x500000000000UL) && obj != hero_moby[0]
                    && obj->unk_AA != 0x5C9) {
                    vec_sub_ba(&c0.v, &obj->unk_10, hero_moby[0] + 0x10);
                    vec_set_length_us(&c0.v, &c0.v, 1.0f);
                    vec_set_length_us(&info, &info, 1.0f);
                    damage_info_fill(&info, self, 0x1110000, (weapon_table_l01_us + item_weapon_rows_us[0x87])->damage, &c0.v);
                    info.dir = c0.v;
                    info.dir.w = 5627.9248f;
                    info.kind = 5;
                    info.unk_20 = 1;
                    info.one = 1;
                    info.type = coll_result_us.moby->oclass;
                    damage_queue((u8 *)coll_result_us.moby, &info);
                    weapon_acid_mod_us((u8 *)coll_result_us.moby, 0x87, self->parent);
                    d0 = ((struct Moby *)coll_result_us.moby)->position;
                    self->pos = coll_result_us.pos;
                    self->state = 2;
                    d0.z += 5.0f;
                    c0.v = d0;
                    c0.v.z -= 10.0f;
                    if (st->mode != 0) {
                        ball_damage_pushed(self, &self->pos, 2.0f, (weapon_table_l01_us + item_weapon_rows_us[0x57])->damage, 1.0f, 0x10000, 0, 1, 0);
                        explosion_spawn_us(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, 0.0f, 2.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    } else {
                        explosion_spawn_us(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, (weapon_table_l01_us + item_weapon_rows_us[0x87])->damage, 3.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    }
                    self->flags |= 0x41;
                    *(vu0_q *)&st->normal = *(vu0_q *)&coll_result_us.normal;
                    st->stuck = 1;
                    for (i = 0; i < 3; i++) {
                        vec_set_length_us(&v110, &coll_result_us.normal, rand_range_us(0.166666672f, 0.333333343f));
                        v110.x += rand_range_us(-0.150000006f, 0.150000006f);
                        v110.y += rand_range_us(-0.150000006f, 0.150000006f);
                        v110.z += rand_range_us(-0.150000006f, 0.150000006f);
                        vec_set_length_us(&v110, &v110, rand_range_us(0.0333333351f, 0.100000009f));
                        particle_spawn_spark_us(&self->pos, &v110, 0, -1.0f, 0.0f);
                    }
                } else {
                    *(vu0_q *)&self->pos = *(vu0_q *)&coll_result_us.pos;
                    self->state = 2;
                    if (st->mode != 0) {
                        ball_damage_pushed(self, &self->pos, 2.0f, (weapon_table_l01_us + item_weapon_rows_us[0x57])->damage, 1.0f, 0x10000, 0, 1, 0);
                        explosion_spawn_us(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, 0.0f, 2.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    } else {
                        explosion_spawn_us(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, (weapon_table_l01_us + item_weapon_rows_us[0x8B])->damage, 3.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    }
                    self->flags |= 0x41;
                    *(vu0_q *)&st->normal = *(vu0_q *)&coll_result_us.normal;
                    for (i = 0; i < 6; i++) {
                        vec_set_length_us(&c0.v, &coll_result_us.normal, rand_range_us(0.166666672f, 0.333333343f));
                        c0.v.x += rand_range_us(-0.150000006f, 0.150000006f);
                        c0.v.y += rand_range_us(-0.150000006f, 0.150000006f);
                        c0.v.z += rand_range_us(-0.150000006f, 0.150000006f);
                        vec_set_length_us(&c0.v, &c0.v, rand_range_us(0.0333333351f, 0.100000009f));
                        particle_spawn_spark_us(&self->pos, &c0.v, 0, -1.0f, 0.0f);
                    }
                }
            } else {
                self->pos = coll_result_us.pos;
                self->state = 2;
                if (st->mode != 0) {
                    ball_damage_pushed(self, &self->pos, 2.0f, (weapon_table_l01_us + item_weapon_rows_us[0x57])->damage, 1.0f, 0x10000, 0, 1, 0);
                    explosion_spawn_us(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, 0.0f, 2.0f,
                        1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                } else {
                    explosion_spawn_us(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, (weapon_table_l01_us + item_weapon_rows_us[0x8B])->damage, 3.0f,
                        1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                }
                self->flags |= 0x41;
                *(vu0_q *)&st->normal = *(vu0_q *)&coll_result_us.normal;
                for (i = 0; i < 6; i++) {
                    vec_set_length_us(&c0.v, &coll_result_us.normal, rand_range_us(0.166666672f, 0.333333343f));
                    c0.v.x += rand_range_us(-0.150000006f, 0.150000006f);
                    c0.v.y += rand_range_us(-0.150000006f, 0.150000006f);
                    c0.v.z += rand_range_us(-0.150000006f, 0.150000006f);
                    vec_set_length_us(&c0.v, &c0.v, rand_range_us(0.0333333351f, 0.100000009f));
                    particle_spawn_spark_us(&self->pos, &c0.v, 0, -1.0f, 0.0f);
                }
            }
            st->timer = 15;
            comet_end_fx_us(self, 15, &self->pos, &coll_result_us.normal, 0.0833333358f);
        }
        break;
    case 2: {
        f32 f1, f2, f3, f4;
        c0.i[0] = 0x44;
        c0.i[1] = 0x48;
        vec_set_length_us(&d0, st, 3.0f);
        pos2 = &self->pos;
        vec_add_ab(&d0, &d0, pos2);
        fe_func_0038CE90((f32 *)&info, (f32 *)pos2, (f32 *)&d0);
        vec_set_length_us(&info, &info, 2.0f);
        vec_rotate_axis_us(&info, &info, st, rand_angle_us());
        f1 = rand_range_us(0.00833333377f, 0.0500000045f);
        particle_spawn_packed_frames_us(pos2, st, &info, c0.i[random_next_us() % 2], fe_func_00382498(0x1e, 0x32), 0, 0, 0, f1, 0, 0);
        f2 = rand_range_us(0.75f, 1.20000005f);
        agent_comet_glow_draw(pos2, 0x103080, f2, fe_func_00382498(0x3F, 0x5F), rand_angle_us(), 11, 2, st);
        f3 = rand_range_us(0.75f, 1.20000005f) * 0.75f;
        agent_comet_glow_draw(pos2, 0x103080, f3, fe_func_00382498(0x4F, 0x6F), rand_angle_us(), 11, 2, st);
        f4 = rand_range_us(0.75f, 1.20000005f) * 0.5f;
        agent_comet_glow_draw(pos2, 0x103080, f4, fe_func_00382498(0x5F, 0x7F), rand_angle_us(), 11, 2, st);
        if (fe_func_0038CAD0(&st->timer) != 0) {
            goto destroy;
        }
        if (st->stuck == 0) {
            for (i = 2; i > 0; i--) {
                fe_func_0038CDF8(&st->trail[i], &st->trail[i], &st->trail[i - 1], 0.200000003f);
            }
        } else {
            for (i = 2; i > 0; i--) {
                fe_func_0038CDF8(&st->trail[i], &st->trail[i], &st->trail[i - 1], 0.5f);
            }
        }
        *(vu0_q *)&st->trail[0] = *(vu0_q *)&self->pos;
        self->scale += 0.000500000024f;
        }
        break;
    case 5:
        goto destroy;
    }

    if (self->state == 1) {
        for (k = 0; k < 4; k++) {
            n = fe_func_00382468(5);
            p = particle_spawn_smoke_us(&self->pos, fe_func_00382468(2) == 0 ? n : -n, &zero_vector_us_l01, 0x7F204080, 0.200000003f, 1.0f, 0.899999976f, 210000.0f, 1);
            q = (u8 *)p + 0x20;
            if (p != 0) {
                p->unk_0A = 5;
                p->unk_09 = 0x44;
                q->unk_04 = 2;
                q->unk_0A = 0x30;
                q->unk_0B = (u8)p->unk_0A;
            }
        }
        for (k = 0; k < 3; k++) {
            n = fe_func_00382468(3);
            p = particle_spawn_smoke_us(&self->pos, fe_func_00382468(2) == 0 ? n : -n, &zero_vector_us_l01, 0x7F4080FF, 0.0500000007f, 1.0f, 0.899999976f, 157500.0f, 1);
            q = (u8 *)p + 0x20;
            if (p != 0) {
                p->unk_0A = 2;
                p->unk_09 = 0x44;
                q->unk_04 = 2;
                q->unk_0A = 0x40;
                q->unk_0B = (u8)p->unk_0A;
            }
        }
        for (k = 0; k < 2; k++) {
            n = fe_func_00382468(3);
            p = particle_spawn_smoke_us(&self->pos, fe_func_00382468(2) == 0 ? n : -n, &zero_vector_us_l01, 0x7FFFFFFF, 0.0500000007f, 1.0f, 0.899999976f, 105000.0f, 1);
            q = (u8 *)p + 0x20;
            if (p != 0) {
                p->unk_0A = 2;
                p->unk_09 = 0x44;
                q->unk_04 = 2;
                q->unk_0A = 0x60;
                q->unk_0B = (u8)p->unk_0A;
            }
        }
    }
    if (entity_slot_is_held(st->class_id, st->slot) == 0) {
destroy:
        projectile_curve_release(st->effect);
        moby_remove_us((u8 *)self);
    } else {
        draw_callback_add(agent_comet_draw_callback, self);
    }
}
/* localdecomp:end func_L01_00394068 */
