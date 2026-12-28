#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L01_0030E7F8 */
extern s32 game_mode_current_us;
extern s32 D_L01_001DFBC0_0030E7F8;
extern s32 D_L01_001E17A8_0030E7F8;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern s32 item_ammo_us[];
extern s32 hero_moby[];
extern u8 hero_position_us[];
extern s32 game_mode_in_cutscene(void);
extern void debris_moby_physics(void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 lensq_cc2e8(void *);
extern s32 ammo_pickup_collect_test(void *, s32);
extern void ammo_add(s32, s32);
extern void hud_message_count(s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 spheres_intersect(void *, s32);
extern void moby_remove_us(void *);
extern void approach_float_us(void *, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec3_cross_us(void *, void *, void *);
extern f32 vec_length_us(void *);
extern void front_mat3_from_quat_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern void quaternion_from_axis_sine_us(f32, void *, void *);

/* Update of an ammo pickup. State 0 finds which item it refills from the moby's class, state 1
   drops and bounces it until the hero collects it (adding the rounds, showing the message and
   playing the sound), and state 2 flies it to the hero while it shrinks, then removes it. */
void ammo_pickup_update_us(struct Moby *self)
{
    struct AmmoPickupVars *p;
    vu0_v4 a;
    vu0_v4 b10;
    vu0_v4 c20;
    vu0_v4 d30;
    vu0_v4 e40;
    vu0_v4 f50;
    vu0_v4 g60;
    vu0_v4 h70;
    vu0_v4 i80;
    f32 s;
    f32 dist;
    s32 i;
    s32 idx;
    s32 old;
    s32 diff;
    s32 hit;
    s32 nb;
    struct HeroPositionRecord *hero;
    u8 *hv;
    s32 *up;
    s32 ia;
    s32 dd;
    u32 bb;
    struct WeaponRow *re;
    f32 sq;
    f32 tgt;
    f32 len;
    s32 spare[8];

    p = self->pvar;
    if (game_mode_current_us == 2) {
        self->in_view = 0;
        self->mode_flags |= 1;
    } else if (game_mode_in_cutscene() == 0) {
        self->in_view = 1;
        self->mode_flags &= 0xFFFE;
    }
    switch (self->state) {
    case 0:
        self->state = 1;
        for (i = 0; i < 0x9C; i++) {
            re = weapon_table_l01_us + item_weapon_rows_us[i];
            if (*(s16 *)&re->ammo_model == self->oclass) {
                p->item = i;
            }
        }
        break;
    case 1:
        hit = 0;
        if (p->unk_79 >= 10 && (D_L01_001DFBC0_0030E7F8 & 0xF) != (((s32)self >> 8) & 0xF)) {
            hit = 0;
        } else {
            if (p->unk_5C == 3 && (D_L01_001DFBC0_0030E7F8 & 0xF) == (((s32)self >> 8) & 0xF)) {
                qzero(p);
                __asm__("sqc2 vf0, %0" : "=m"(p->unk_10));
                p->unk_5C = 0;
            }
            a = p->unk_00;
            debris_moby_physics(self);
            sq = p->move_limit_sq;
            sq = sq + sq;
            dist = vec_distance_squared(&a, p);
            sq = sq * sq;
            if (sq < dist) {
                hit = 1;
            }
            if (lensq_cc2e8(p) < 2.77777826e-06f) {
                if (lensq_cc2e8(&p->unk_10) < 9.00000032e-06f) {
                    p->unk_79 = p->unk_79 + 1;
                } else {
                    p->unk_79 = 0;
                }
            } else {
                p->unk_79 = 0;
            }
        }
        if (ammo_pickup_collect_test(self, hit) != 0) {
            idx = p->item;
            up = &item_ammo_us[idx];
            old = *up;
            ammo_add(idx, p->rounds);
            if (old < *up) {
                diff = *up - old;
                if (diff == 1) {
                    re = weapon_table_l01_us + item_weapon_rows_us[idx];
                    ia = *(s16 *)&re->ammo_text_one;
                } else {
                    re = weapon_table_l01_us + item_weapon_rows_us[idx];
                    ia = *(s16 *)&re->ammo_text_many;
                }
                hud_message_count(ia, diff, -1, 0);
            }
            moby_set_state(self, 2, -1);
            qzero(p);
            dd = D_L01_001DFBC0_0030E7F8 - D_L01_001E17A8_0030E7F8;
            p->unk_70 = 0.13333334f;
            if (abs_asm(dd) >= 11) {
                moby_play_sound_us(0, 0, self);
                D_L01_001E17A8_0030E7F8 = D_L01_001DFBC0_0030E7F8;
            }
        }
        break;
    case 2:
        hero = hero_position_us;
        vec_sub_ab(&a, &self->position, hero);
        vec_rotate_by_matrix_us(&a, &a, (u8 *)hero - 0x40);
        tgt = 8.0f;
        if (0.0f < a.z) {
            tgt = 0.0f;
        }
        approach_float_us(&p->unk_70, tgt, 0.00666666683f);
        vec_set_length_us(&b10, (u8 *)hero - 0x60, p->unk_70);
        {
            vu0_q qs;
            __asm__("lqc2 $vf1, %1\n"
                    "lqc2 %0, %2\n"
                    "vadd.xyz %0, %0, $vf1\n"
                    : "=j"(qs)
                    : "m"(b10), "m"(self->position)
                    : "vf1");
            __asm__("sqc2 %1, %0" : "=m"(self->position) : "j"(qs));
        }
        vec_add_ba(&self->position, &self->position, &hero->unk_D0);
        len = vec_length_us(p);
        approach_float_us(&len, 1.06666672f, 0.00666666683f);
        vec_sub_ab(&c20, &hero->position, &self->position);
        dist = vec_length_us(&c20) / len;
        if (dist < 30.0f) {
            approach_float_us(&self->scale, 0.0f, self->pclass->scale / 30.0f);
        }
        if (self->scale == 0.0f || dist <= 1.0f) {
            moby_remove_us(self);
            return;
        }
        vec_set_length_us(p, &c20, len);
        vec_add_ab(&self->position, &self->position, p);
        vec3_cross_us(&d30, (u8 *)hero - 0x60, p);
        quaternion_from_axis_sine_us(DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME, &d30, &d30);
        h70 = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
        h70.z = 0.3f;
        vec_rotate_by_matrix_us(&e40, &h70, self->matrix);
        front_mat3_from_quat_us(&d30, &i80);
        matrix_multiply_us(self->matrix, &i80, self->matrix);
        vec_rotate_by_matrix_us(&f50, &h70, self->matrix);
        vec_sub_ba(&g60, &f50, &e40);
        vec_sub_ba(&self->position, &self->position, &g60);
        break;
    default:
        break;
    }
    if (self->state == 1 && spheres_intersect(self, hero_moby[0]) != 0) {
        bb = self->opacity;
        self->opacity = bb < 0x25 ? 0x24 : bb - 4;
    } else {
        bb = self->opacity;
        self->opacity = bb < 0x7C ? bb + 4 : 0x80;
    }
    if ((s8)self->opacity >= 0) {
        self->mode_flags |= 0x2000;
    } else {
        self->mode_flags &= 0xDFFF;
    }
}
/* localdecomp:end func_L01_0030E7F8 */
