#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_0036D5A0 */
typedef struct {
    /* 0x00 */ u8 pad_0;
    /* 0x01 */ u8 kind;
    /* 0x02 */ u8 pad_2[0x50 - 2];
    /* 0x50 */ f32 rate;
    /* 0x54 */ u8 pad_54[0xF0 - 0x54];
} AnnihilatorWeaponRow;
extern struct Hero D_001A4BE0_0036E578;
extern struct Pad *hero_pad_us;
extern u8 item_flags_us[];
extern u8 item_weapon_rows_us[];
extern struct CollResult coll_result_us;
extern s32 game_mode_current_us;
extern s32 D_L01_001E1DA4_0036D5A0;
extern u8 annihilator_rumble_pattern_us[];
extern AnnihilatorWeaponRow D_L01_002C5640_0036E578[];
extern u8 *ball_touched_mobys_us[];
extern struct LightSlots light_slots_us[];
extern vu0_v4 D_L01_001E2A40_0036E578;



/* Update for the Annihilator. Finds a target with the aim assist and locks on once it has stayed
   the same for a few frames, fires missiles at the weapon's rate, and runs the muzzle light and
   rumble. */
void annihilator_update_us(struct Moby *self)
{
    extern void annihilator_muzzle_smoke_us(struct Moby *);
    extern void annihilator_muzzle_us(struct Moby *);
    extern void vec_scale_us(void *, void *, f32);
    extern f32 angle_add_us(f32, f32);
    extern void moby_point_position_us(void *, s32, void *);
    extern s32 timer_tick_seconds(void *);
    extern void hero_change_state_us(s32, s32);
    extern void moby_anim_blend_flags(struct Moby *, s32, s32, s32, s32);
    extern u32 crosshair_colour_us(f32, f32);
    extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern struct AnnihilatorTarget *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern struct DamageRecord *moby_damage_record_us(void *);
    extern s32 timer_tick_us(void *);
    extern f32 vec_distance_us(void *, void *);
    extern void target_mark_draw(void *, void *, s32);
    extern void moby_anim_blend_us(void *, s32, s32, s32);
    extern s32 ammo_use(s32, s32);
    extern s32 ball_damage_us(void *, s32, void *, s32, f32);
    extern s32 moby_is_class_500_to_540_us(void *);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern void hero_fire_anim_us(s32);
    extern s32 rumble_start(void *, s32);
    extern s32 ammo_get(s32);
    extern void rumble_stop(s32, s32);
    extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
    extern void timer_tick_short_us(void *);
    extern void light_remove(s32);
    extern void annihilator_fire(struct Moby *);
    struct AnnihilatorVars *v;
    struct Moby *target;
    struct DamageRecord *info;
    struct AnnihilatorTarget *c;
    s32 i;
    s32 n;
    s32 can_fire;
    f32 d;
    f32 cone;
    f32 cone2;
    f32 cr;
    f32 cg;
    f32 cb;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 w;
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 off2;

    v = self->pvar;
    if (self->state == 0) {
        self->state = 1;
        v->light = -1;
        v->lock_wait = 5;
        v->rumble = -1;
        v->flash = 0;
        v->target = 0;
        v->last = 0;
        v->aiming = 0;
    }
    if ((D_L01_002C5640_0036E578 + item_weapon_rows_us[0x3F])->kind >= 2)
        item_flags_us[0x3F] |= 2;
    if ((D_L01_002C5640_0036E578 + item_weapon_rows_us[0x3F])->kind >= 3)
        item_flags_us[0x3F] |= 0x20;
    annihilator_muzzle_smoke_us(self);
    timer_tick_seconds(&v->timer);
    if (D_001A4BE0_0036E578.state == 1)
        hero_change_state_us(0x1D, 1);
    if (self->prev_seq == self->cur_seq && (self->anim_flags & 2))
        moby_anim_blend_flags(self, 1, 0, 2, 0);
    if (D_001A4BE0_0036E578.lockon_target != 0)
        D_001A4BE0_0036E578.aimed_target = D_001A4BE0_0036E578.lockon_target;
    {
        u8 kind = (D_L01_002C5640_0036E578 + item_weapon_rows_us[0x3F])->kind;
        if (kind == 2)
            self->bangles = 3;
        else if (kind == 1)
            self->bangles = kind;
        else if (kind >= 3)
            self->bangles = 7;
    }
    if ((D_001A4BE0_0036E578.state == 0x1D && (D_001A4BE0_0036E578.body_moby->mode_flags & 1)) ||
        D_001A4BE0_0036E578.look_cam_mode != 0) {
        if (v->aiming == 0) {
            v->target = 0;
            v->lock_wait = 5;
        }
        v->aiming = 1;
        reticle_marker_add(0, self, crosshair_colour_us(0.97f, 150.0f), 0, 0x44, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f,
                          40.0f, 40.0f);
        cone = cone2 = DEG_TO_RAD(4.0f);
        if (D_001A4BE0_0036E578.gun_points_up != 0 && D_001A4BE0_0036E578.look_cam_mode != 2) {
            vec_scale_us(&a, &self->matrix[1], -1.0f);
        } else {
            vu0_v4 *p = &D_001A4BE0_0036E578.aim_matrix[3];
            a = *p;
        }
        vec_scale_us(&b, &D_001A4BE0_0036E578.body_moby->matrix[2], 0.75f);
        vec_add_ab(&b, &D_001A4BE0_0036E578.pos, &b);
    } else {
        D_001A4BE0_0036E578.crosshair_phase = 0;
        D_001A4BE0_0036E578.crosshair_alpha = 0;
        v->aiming = 0;
        cone = DEG_TO_RAD(18.0f);
        cone2 = DEG_TO_RAD(17.0f);
        if (D_001A4BE0_0036E578.gun_points_up != 0 && D_001A4BE0_0036E578.look_cam_mode != 2) {
            vec_scale_us(&a, &self->matrix[1], -1.0f);
        } else {
            vu0_v4 *p = &D_001A4BE0_0036E578.aim_matrix[3];
            a = *p;
        }
        vec_scale_us(&b, &D_001A4BE0_0036E578.body_moby->matrix[2], 0.75f);
        vec_add_ab(&b, &D_001A4BE0_0036E578.pos, &b);
    }
    target = gun_target(&b, &a, cone, cone2, 30.0f, cone, cone, 1);
    if (v->target != 0) {
        info = moby_damage_record_us(v->target);
        c = v->target;
        if (c == 0 || c->unk_20 == 0xFE || c->unk_20 == 0xFD || c->unk_24 == 0 ||
            ((struct MobyClass *)c->unk_24)->kind != 5 || (info != 0 && *(f32 *)info <= 0.0f) || c->unk_31 == 0 ||
            D_001A4BE0_0036E578.gun_points_up != 0) {
            v->target = 0;
            v->lock_wait = 5;
        } else if (target != v->target) {
            if (timer_tick_us(&v->lose_wait) != 0) {
                v->target = 0;
                v->lock_wait = 5;
            }
        } else {
            v->lose_wait = 5;
            if (D_001A4BE0_0036E578.look_cam_mode == 0) {
                d = vec_distance_us(&D_L01_001E2A40_0036E578, &target->position) / 150.0f;
                target_mark_draw(&w, target, 0);
                v->spin = angle_add_us(v->spin, DEG_TO_RAD(2.0f));
                reticle_marker_add(0, self, 0xFF0FFF0F, &w, 0x26, -1, 4, fabs_asm(0.9f - d * 0.65f), -v->spin, 90.0f,
                                  0.5f, 0.5f, 40.0f, 40.0f);
            }
            D_001A4BE0_0036E578.aimed_target = target;
        }
    } else if (target == v->last) {
        if (timer_tick_us(&v->lock_wait) != 0) {
            v->target = target;
            v->lose_wait = 5;
            {
                struct DamageRecord *ri = moby_damage_record_us(target);
                if (ri == 0)
                    v->radius = 0.1f;
                else
                    v->radius = ri->aim_height;
            }
        }
    } else {
        v->lock_wait = 5;
    }
    v->last = target;
    target = v->target;
    can_fire = 1;
    if (D_001A4BE0_0036E578.state == 0x1D) {
        if (timer_tick_us(&D_001A4BE0_0036E578.aim_fire_delay) == 0)
            can_fire = 0;
    } else {
        D_001A4BE0_0036E578.aim_fire_delay = 40;
    }
    if (game_mode_current_us != 2 && v->timer == 0.0f && D_001A4BE0_0036E578.no_firing == 0 && self->prev_seq < 2 &&
        D_001A4BE0_0036E578.item_slots[0].ticks >= 28 &&
        ((hero_pad_us->held & D_001A4BE0_0036E578.item_slots[0].fire_button) ||
         ((hero_pad_us->held & 8) && D_001A4BE0_0036E578.state == 0x1D)) &&
        can_fire) {
        if (self->cur_seq == 0)
            moby_anim_blend_us(self, 1, 0, 4);
        if (ammo_use(-1, 1)) {
            D_L01_001E1DA4_0036D5A0 = 1;
            if (target == 0) {
                vec_scale_us(&pos, &self->matrix[1], -1.0f);
                vec_add_ab(&pos, &pos, &self->position);
                vec_scale_us(&off, self->matrix, 0.275f);
                vec_add_ab(&pos, &pos, &off);
                n = ball_damage_us(&pos, 1, D_001A4BE0_0036E578.body_moby, 0, 1.0f);
                if (n != 0) {
                    for (i = 0; i < n; i++) {
                        struct Moby *m = ball_touched_mobys_us[i];
                        struct DamageRecord *mi = moby_damage_record_us(m);
                        u8 *t;
                        if (m->in_view != 0 && m->draw_dist > 0 && m != 0 && m->state != 0xFE &&
                            m->state != 0xFD && m->oclass != 0xC87 && m->oclass != 0xECC &&
                            m->oclass != 0x1D61 && m->oclass != 0x1BAE && mi != 0 &&
                            (0.0f < *(f32 *)mi || moby_is_class_500_to_540_us(m) != 0)) {
                            t = m->pclass;
                            if (t == 0 || t[0x46] != 5) {
                                target = coll_result_us.moby;
                                v->target = target;
                                break;
                            }
                        }
                    }
                }
            }
            v->flash = 15;
            annihilator_muzzle_us(self);
            moby_play_sound_us(0, 0, self);
            annihilator_fire(self);
            hero_fire_anim_us(-1);
            moby_anim_blend_us(self, 2, 0, 0);
            if ((D_L01_002C5640_0036E578 + item_weapon_rows_us[0x3F])->kind >= 4)
                self->anim_speed = 2.0f;
            v->rumble = rumble_start(annihilator_rumble_pattern_us, 0);
            v->timer = 1.0f / (D_L01_002C5640_0036E578 + item_weapon_rows_us[0x3F])->rate;
        } else if ((hero_pad_us->pressed & D_001A4BE0_0036E578.item_slots[0].fire_button) || D_L01_001E1DA4_0036D5A0 == 1) {
            moby_play_sound_us(1, 0, self);
            D_L01_001E1DA4_0036D5A0 = 0;
        }
        if (!(((hero_pad_us->held & D_001A4BE0_0036E578.item_slots[0].fire_button) ||
               ((hero_pad_us->held & 8) && D_001A4BE0_0036E578.state == 0x1D)) &&
              ammo_get(-1) && D_001A4BE0_0036E578.firing != 0) &&
            v->rumble >= 0) {
            rumble_stop(v->rumble, 0);
            v->rumble = -1;
        }
    }
    if (self->prev_seq != 2 && v->flash > 0) {
        n = v->flash;
        if (n > 12) {
            f32 t = (f32)(15 - n);
#ifdef VERSION_KR
            cr = t * 0.33333334f;
            cg = t * (0.8f / 3.0f);
#else
            cg = t * (48.0f / 60.0f) * 0.33333334f;
            cr = t * 0.33333334f;
#endif
            cb = t * 0.5f * 0.33333334f;
        } else {
            f32 t = (f32)n;
#ifdef VERSION_KR
            cr = t * 0.0833333358f;
            cg = t * (0.8f / 12.0f);
#else
            cg = t * (48.0f / 60.0f) * 0.0833333358f;
            cr = t * 0.0833333358f;
#endif
            cb = t * 0.5f * 0.0833333358f;
        }
        if (D_001A4BE0_0036E578.gun_points_up != 0) {
            vec_scale_us(&off, &self->matrix[1], -1.0f);
            moby_point_position_us(self, 0, &pos);
        } else {
            off = D_001A4BE0_0036E578.aim_matrix[3];
            moby_point_position_us(self, 0, &pos);
        }
        vec_add_ab(&pos, &pos, &off);
        vec_scale_us(&off2, &D_001A4BE0_0036E578.body_moby->matrix[2], 0.3f);
        vec_add_ab(&pos, &pos, &off2);
        if (v->light == -1) {
            v->light = light_add_floats(&pos, 8.0f, 0.0f, cr, cg, cb);
        } else {
            struct LightSlots *l = &light_slots_us[v->light];
            *(vu0_v4 *)&l->pos = pos;
            l->w = 8.0f;
            l->red = cr;
            l->green = cg;
            l->blue = cb;
        }
        timer_tick_short_us(&v->flash);
    } else if (v->light != -1) {
        light_remove(v->light);
        v->light = -1;
        v->flash = 0;
    }
    if (self->cur_seq == 2) {
        if (v->light != -1)
            light_remove(v->light);
        v->light = -1;
        v->flash = 0;
    }
}
/* localdecomp:end func_L01_0036D5A0 */
