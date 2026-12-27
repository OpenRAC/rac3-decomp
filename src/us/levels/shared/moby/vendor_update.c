#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/pad.h"
#include "structs/moby_types.h"
extern void moby_remove_us(struct Moby *a0);
extern void moby_remove_us(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);


/* localdecomp:start func_L01_00336750 */
#include "vu0.h"
extern struct Hero hero_us;
extern f32 hero_position_us[];
extern s32 D_001D545C_sda;
extern struct Pad *hero_pad_us;
extern s32 level_custom_gravity_us;
extern s32 game_mode_current_us;
extern s32 D_L01_001DFBC0_00336750;
extern u16 vendor_help_record_level2_us[];
extern u16 vendor_help_record_level14_us[];
extern u16 vendor_help_record_level22_us[];
extern u16 vendor_help_record_level19_us[];
extern u8 D_00142CB0[];
extern u8 D_00142CB6[];
extern u8 D_00142CB3[];
extern s32 help_state_us[];
extern u8 vendor_open_requested_us[];
extern s32 message_slots_us[];
extern f32 vendor_pulse_phase_us;
__asm__(".extern D_L01_001DCFC8, 4");
extern f32 vendor_joint_angle_a_us;
__asm__(".extern D_L01_001DCFC0, 4");
extern f32 vendor_joint_angle_b_us;
__asm__(".extern D_L01_001DCFC4, 4");
extern s32 game_mode_requested_us;
__asm__(".extern D_L01_001D6690, 4");
/* Update of the vendor (probably): creates its child moby, opens when the hero is within 16 units
   and closes beyond 18, shows the first-visit help messages and the button prompt, and on the
   triangle press enters game mode 5 (the vendor menu). Vars +0x94 is the vendor's type; type 3
   stays hidden below the floor. */
void vendor_update_us(struct Moby *m)
{
    extern s32 colour_lerp_us(f32, u32, u32);
    extern s32 ring_item_pulse_color(s32, s32, s32, s32);
    extern s32 challenge_mode_active(void);
    extern void moby_remove_us(struct Moby *);
    extern u8 *moby_spawn_us(s32, u8 *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void joint_layer_hook(void *, s32, void *);
    extern void moby_update_bounds_us(void *);
    extern f32 vec_distance_xy_us(void *, void *);
    extern void skin_unlock_earned(void);
    extern void level_vendor_seen_set(s32, s32);
    extern void help_show(s32, s32);
    extern void draw_callback_add(void (*)(u8 *), struct Moby *);
    extern void vendor_draw(u8 *);
    extern void quat_from_axis_rotation_us(void *, s32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 angle_between_us(f32, f32);
    extern void moby_set_state(struct Moby *, s32, s32);
    extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
    extern s32 hero_camera_allowed(void);
    extern s32 func_0039BEC0_00336750(s32, s32, void *, s32, s32);
    struct VendorVars *p = m->pvar;
    struct Moby *child;
    OrderStartChaseMobyVendorVars *vars;
    vu0_v4 tmp;
    f32 f, f1v, f2v, f4v, dist, dz, ang, ft, fx, fa;
    struct MobyClass *q;
    struct Hero *gp;
    s32 r, i, a, b, c, x, y, y2, code, d673;
    u32 col;

    vendor_pulse_phase_us += 0.05f;
    ft = 0.5f;
    if (3.14f < vendor_pulse_phase_us) vendor_pulse_phase_us = -3.14f;
    r = colour_lerp_us(ft, 0x802299DE, 0);
    col = 0x802299DE;
    if (p->kind == 2) {
        r = 0x101;
        col = 0x8080;
    }
    m->glow_color = ring_item_pulse_color(((D_L01_001DFBC0_00336750 & 0x3F)), 0x3f, r, col);
    if (p->child != 0) {
        ((struct Moby *)p->child)->glow_color = col | 0x80000000;
    }
    switch (m->state) {
    case 0:
        if (p->unk_98 != 0 && challenge_mode_active() == 0) {
            moby_remove_us(m);
            return;
        }
        m->state = 1;
        vars = (OrderStartChaseMobyVendorVars *)p;
        p->unk_00 = 0;
        p->unk_04 = 0;
        vars->child = moby_spawn_us(0x477, (u8 *)0x80);
        d673 = level_custom_gravity_us;
        ((struct Moby *)vars->child)->mode_flags |= 0x12;
        ((struct Moby *)p->child)->draw_dist = 0x40;
        ((struct Moby *)p->child)->position.x = m->position.x;
        ((struct Moby *)p->child)->position.y = m->position.y;
        ((struct Moby *)p->child)->position.z = m->position.z + 1.95f;
        m->mode_flags |= 0x10;
        if (d673 != 0) {
            tmp = *(vu0_v4 *)&m->matrix[2];
            vec_set_length_us(&tmp, &tmp, 1.95f);
            /* Add the scaled offset to the parent's position on VU0. */
            __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(tmp) : "m"(*(vu0_v4 *)&m->position), "m"(tmp) : "vf1", "vf2");
            ((struct Moby *)p->child)->position = tmp;
            ((struct Moby *)p->child)->rotation = *(vu0_v4 *)&m->rotation;
        }
        if (p->kind == 3) {
            ((struct Moby *)p->child)->position.z -= 30.0f;
            m->mode_flags |= 0x80;
        }
        ((struct Moby *) p->child)->metal_dist = 0x20;
        p->unk_90 = 0.3f;
        for (i = 0; i < 2; i++) {
            joint_layer_hook(p->child, i, (u8 *)p->unk_10 + i * 0x40);
        }
        moby_update_bounds_us(p->child);
        return;
    case 1:
        f1v = p->unk_90;
        if (0.0f < f1v) p->unk_90 = f1v - 0.1f;
        ((struct Moby *)p->child)->collision = 0;
        if (p->unk_90 <= 0.0f) {
            ((struct Moby *)p->child)->mode_flags |= 1;
        }
        if ((D_L01_001DFBC0_00336750 & 7) == 0) {
            if (vec_distance_xy_us(&m->position, hero_position_us) <= 16.0f) {
                f = m->position.z;
                if (fabs_asm(f - hero_position_us[2]) <= 8.0f) {
                    if (!(f + 1.0f < hero_position_us[2]) || !(vec_distance_xy_us(&m->position, hero_position_us) < 0.8f)) {
                        m->state = 2;
                        ((struct Moby *)p->child)->mode_flags &= 0xFFFE;
                        if (p->kind == 2) skin_unlock_earned();
                        level_vendor_seen_set(D_001D545C_sda, p->kind);
                    }
                }
            }
        }
        if (p->kind == 3) return;
        draw_callback_add(vendor_draw, m);
        quat_from_axis_rotation_us(p->unk_20, 2, vendor_joint_angle_a_us);
        quat_from_axis_rotation_us(p->unk_60, 2, vendor_joint_angle_b_us);
        vendor_joint_angle_a_us = angle_add_us(vendor_joint_angle_a_us, 0.01f);
        ft = angle_add_us(vendor_joint_angle_b_us, -0.02f);
        child = p->child;
        fa = p->unk_90;
        q = child->pclass;
        vendor_joint_angle_b_us = ft;
        fa = fa * q->scale;
        child->scale = fa * 2.0f;
        moby_update_bounds_us(p->child);
        return;
    case 2:
        dist = vec_distance_xy_us(&m->position, hero_position_us);
        f2v = p->unk_90;
        dz = fabs_asm(m->position.z - hero_position_us[2]);
        if (f2v < 1.0f) p->unk_90 = f2v + 0.1f;
        ((struct Moby *)p->child)->mode_flags &= 0xFFFE;
        ((struct Moby *) p->child)->in_view = 1;
        if (D_001D545C_sda == 2 && vendor_help_record_level2_us[0] == 0 && challenge_mode_active() != 0) {
            help_show(0x1041, 0xB0);
        } else if (D_001D545C_sda == 0xE && vendor_help_record_level14_us[0] == 0 && D_00142CB0[0] == 0) {
            help_show(0x13C4, 0xF8);
        } else if (D_001D545C_sda == 0x16 && vendor_help_record_level22_us[0] == 0 && D_00142CB6[0] == 0) {
            help_show(0x13C2, 0xF6);
        } else if (D_001D545C_sda == 0x13 && vendor_help_record_level19_us[0] == 0 && D_00142CB3[0] == 0) {
            help_show(0x13C3, 0xF7);
        }
        f = vec_distance_xy_us(&m->position, hero_position_us);
        if (f < 1.08f) {
            ((struct Moby *)p->child)->collision = 0;
        } else {
            ((struct Moby *)p->child)->collision = ((struct MobyClass *)((struct Moby *)p->child)->pclass)->collision;
        }
        if (m->position.z + 1.0f < hero_us.pos.z) {
            if (vec_distance_xy_us(&m->position, &hero_us.pos.x) < 0.8f) moby_set_state(m, 1, -1);
        }
        if ((D_L01_001DFBC0_00336750 & 7) == 0) {
            if (18.0f < dist || 10.0f < dz) {
                m->state = 1;
                return;
            }
        }
        if (p->kind != 3) {
            draw_callback_add(vendor_draw, m);
            quat_from_axis_rotation_us(p->unk_20, 2, vendor_joint_angle_a_us);
            quat_from_axis_rotation_us(p->unk_60, 2, vendor_joint_angle_b_us);
            vendor_joint_angle_a_us = angle_add_us(vendor_joint_angle_a_us, 0.01f);
            ft = angle_add_us(vendor_joint_angle_b_us, -0.02f);
            child = p->child;
            fa = p->unk_90;
            q = child->pclass;
            vendor_joint_angle_b_us = ft;
            fa = fa * q->scale;
            child->scale = fa * 2.0f;
            moby_update_bounds_us(p->child);
        }
        a = 1;
        b = 1;
        x = hero_us.state_type;
        if (x != 0) {
            y = hero_us.state;
            if (y != 3) {
                if (y != 4) {
                    if (x != 1) {
                        a = 0;
                        b = 0;
                    }
                }
            }
        }
        y2 = hero_us.state;
        if (y2 == 0x1C || y2 == 0x31) {
            a = 0;
            b = 0;
        }
        if (hero_us.body_kind != 0) {
            a = 0;
            b = 0;
        } else if (hero_us.guise_timer != 0) {
            a = 0;
            b = 0;
        } else if (game_mode_current_us == 1) {
            a = 0;
            b = 0;
        } else if (game_mode_current_us == 2) {
            a = 0;
            b = 0;
        } else if (game_mode_requested_us == 1) {
            a = 0;
            b = 0;
        } else if (game_mode_requested_us == 2) {
            a = 0;
            b = 0;
        }
        if (4.0f < dist) {
            a = 0;
            b = 0;
        } else if (2.0f < dz) {
            a = 0;
            b = 0;
        }
        gp = &hero_us;
        ang = fast_atan2_us(m->position.x - gp->pos.x,
                            m->position.y - gp->pos.y);
        ang = angle_between_us(gp->rot.z, ang);
        if (1.5707964f < ang) {
            a = 0;
            b = 0;
        }
        if (help_state_us[0] != 0 || help_state_us[9] != -1) {
            a = 0;
            b = 0;
        }
        c = 0;
        if (vendor_open_requested_us[0] != 0) {
            m->state = 4;
            return;
        }
        if (b != 0) {
            code = 0x856;
            if (p->kind == 2) code = 0x8BB;
            else if (p->kind == 4) code = 0x8BC;
            c = message_slot_show(0, 1, code, 1, 0, 0, 0) != 0;
        }
        if (!(hero_pad_us->pressed & 0x10)) return;
        if (a == 0) return;
        if (c == 0) return;
        m->state = 4;
        message_slots_us[0] = 5;
        message_slots_us[2] = 10;
        return;
    case 4:
        message_slots_us[0] = 5;
        message_slots_us[2] = 10;
        f4v = p->unk_90;
        if (0.0f < f4v) p->unk_90 = f4v - 0.1f;
        if (p->unk_90 <= 0.0f) {
            ((struct Moby *)p->child)->mode_flags |= 1;
            if (hero_camera_allowed() == 0) {
                func_0039BEC0_00336750(5, 1, m, 0, 0);
                m->state = 3;
            } else {
                func_0039BEC0_00336750(5, 1, 0, 0, 0);
                m->state = 2;
            }
            return;
        }
        if (p->kind == 3) return;
        draw_callback_add(vendor_draw, m);
        quat_from_axis_rotation_us(p->unk_20, 2, vendor_joint_angle_a_us);
        quat_from_axis_rotation_us(p->unk_60, 2, vendor_joint_angle_b_us);
        vendor_joint_angle_a_us = angle_add_us(vendor_joint_angle_a_us, 0.01f);
        ft = angle_add_us(vendor_joint_angle_b_us, -0.02f);
        child = p->child;
        fa = p->unk_90;
        q = child->pclass;
        vendor_joint_angle_b_us = ft;
        fa = fa * q->scale;
        child->scale = fa * 2.0f;
        moby_update_bounds_us(p->child);
        return;
    case 3:
    default:
        return;
    }
}
/* localdecomp:end func_L01_00336750 */
