#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003EFDE0 (src/levels/shared/L40_003EFDE0.c) */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct Moby Moby;
struct Moby {
    u8 pad0[0x10];
    Vec4 pos;
    u8 field_20;
    u8 pad21[0x47];
    void *pVar;
};

/* localdecomp:start func_L40_003EF938 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    Vec4 pts[1];
} SquadBotPath;
typedef struct {
    void *x;
    u8 pad4[0x14];
    s32 f18;
} S90_003EFDE0;
typedef struct {
    u8 pad0[0x24];
    f32 scale;
} MobyClassScaleView;
typedef struct {
    u8 pad0[0x24];
    MobyClassScaleView *cls;
    u8 pad28[4];
    f32 scale;
    u8 pad30[0x60];
    S90_003EFDE0 *p90;
} SquadBotMobyView;

extern f32 squad_bot_scale_us;
extern f32 squad_bot_fire_anim_frame_us;
extern s32 D_L40_00246F0C_003EF938;
extern s32 squad_bot_shot_first_color_us;
extern s32 squad_bot_shot_first_color_team0_us;
extern s32 squad_bot_shot_first_color_team1_us;
extern s32 squad_bot_shot_second_color_us;
extern s32 squad_bot_shot_second_color_team0_us;
extern s32 squad_bot_shot_second_color_team1_us;
extern f32 D_L40_00246FBC;
extern f32 D_L40_00246FC0;
extern f32 squad_bot_follow_min_distance_us;
extern f32 squad_bot_death_fall_speed_us;
extern Moby *local_hero_moby_us;
__asm__(".extern D_L40_00246F98, 4");
__asm__(".extern D_L40_00246F8C, 4");
__asm__(".extern D_L40_00246F0C_003EF938, 4");
__asm__(".extern D_L40_00246FA4, 4");
__asm__(".extern D_L40_00246FA8, 4");
__asm__(".extern D_L40_00246FAC, 4");
__asm__(".extern D_L40_00246FB0, 4");
__asm__(".extern D_L40_00246FB4, 4");
__asm__(".extern D_L40_00246FB8, 4");
__asm__(".extern D_L40_00246FBC, 4");
__asm__(".extern D_L40_00246FC0, 4");
__asm__(".extern D_L40_00246F1C, 4");
__asm__(".extern D_L40_00246FA0, 4");
__asm__(".extern D_L40_002485EC, 4");
extern Vec4 ranger_aim_offset_axis_us __attribute__((section(".sdata")));
extern SquadBotPath *D_L40_0028FF00[];
extern Vec4 coll_line_hit_point_us;
extern s32 net_time_us __attribute__((section(".data")));

extern void squad_bot_die_effects(Moby *);
extern void net_msg_send_destroy_us(void *);
extern void moby_guber_destroy_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void squad_leader_prune_dead(Moby *);
extern s32 squad_bot_pre_update(Moby *, s32);
extern void squad_bot_emit_exhaust(u8 *, u8 *);
extern void squad_bot_set_team_colour(u8 *m, s32 a1);
extern s32 moby_state_entered(void *);
extern f32 func_00388A28(f32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern void func_003BDA38(void *, s32, void *);
extern u8 *func_0037E0B8(s32);
extern void func_00388830(void *, void *, f32);
extern void bolt_spawn_mp(Moby *, Vec4 *, Vec4 *, s32, s32, f32, f32, f32);
extern f32 func_00388800(void *, void *);
extern void squad_bot_steer_to(u8 *, u8 *, f32);
extern void ranger_bot_height_spring(Moby *);
extern s32 walker_step_in_place(void *);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_step(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 moby_guber_kind(void *);
extern void *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, void *, s32, void *, void *);
extern s32 func_L01_0032FE90_003EF938(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void squad_bot_hop_velocity(u8 *);
extern void ranger_bot_check_players_near(Moby *, void *);
extern void moby_sounds_stop_mp(void *, s32);
extern void squad_bot_idle_animation(u8 *a0);
extern void moby_anim_blend_if_changed(u8 *, s32, s32, s32);
extern void func_003BE4F0(u8 *, s32, s32, s32);
extern void moby_state_age_tick(void *);

void squad_bot_update_us(Moby *self) {
    u8 *v;
    u8 *m;
    void *x;
    S90_003EFDE0 *p90;
    u8 st;
    s32 k;
    s32 old;
    f32 ang;
    f32 z;
    f32 step;
    Vec4 save;
    Vec4 *pos;
    Vec4 a;
    Vec4 b;
    Vec4 c;
    Vec4 d;

    if (self == 0) {
        return;
    }
    v = self->pVar;
    p90 = ((SquadBotMobyView *)self)->p90;
    x = p90->x;
    p90->f18 = *(s32 *)(v + 0x2C0);
    ((SquadBotMobyView *)self)->scale = ((SquadBotMobyView *)self)->cls->scale * squad_bot_scale_us;

    if (v[0x3E] == 2) {
        squad_bot_die_effects(self);
        net_msg_send_destroy_us(x);
        moby_guber_destroy_us(self);
        moby_set_state(self, 0x25, -1);
        *(s32 *)((u8 *)self + 0x98) = 0;
        *(u16 *)((u8 *)self + 0x34) = (*(u16 *)((u8 *)self + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(self, 1);
        return;
    }
    if (*(s32 *)(v + 0x264) == 0x539) {
        squad_leader_prune_dead(self);
        if (*(s32 *)(v + 0x2FC) == 1) {
            squad_bot_die_effects(self);
            moby_guber_destroy_us(self);
            moby_set_state(self, 0x25, -1);
            *(s32 *)((u8 *)self + 0x98) = 0;
            *(u16 *)((u8 *)self + 0x34) = (*(u16 *)((u8 *)self + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            return;
        }
    }
    if (squad_bot_pre_update(self, (s32)x) != 0) {
        return;
    }
    if (self->field_20 == 0xFD || self->field_20 == 0xFE || self->field_20 == 0x25) {
        return;
    }
    squad_bot_emit_exhaust((u8 *)self, v);
    {
        f32 px = self->pos.x;
        if (!(px < 0.0f || self->pos.y < 0.0f)) {
            self->pos.x = px;
        } else {
            st = 0;
        }
    }
    squad_bot_set_team_colour((u8 *)self, *(s32 *)(v + 0x2C0));
    st = self->field_20;
    save = self->pos;
    k = 0x50;
    *(u16 *)((u8 *)self + 0x32) = k;
    *((u8 *)self + 0x30) = k;

    switch (st) {
    case 12:
        if (moby_state_entered(self) != 0) {
            moby_anim_blend_if_changed((u8 *)self, 6, 0, 10);
        }
        if (*(s16 *)(v + 0x234) == 1) {
            angle_spring((u8 *)self + 0xF8, func_00388A28(*(f32 *)(v + 0x220) - self->pos.x, *(f32 *)(v + 0x224) - self->pos.y), v + 0x274, 0.0069813174f, 0.00058177643f, 0.41887906f, 0);
            if (anim_frame_reached_us(self, squad_bot_fire_anim_frame_us) != 0) {
                if (*(s32 *)(v + 0x264) != 0x539) {
                    s32 s;
                    s32 k0;
                    s32 k1;
                    func_003BDA38(self, D_L40_00246F0C_003EF938, &a);
                    c = *(Vec4 *)(v + 0x220);
                    if (*(s32 *)(v + 0x230) != 0) {
                        m = func_0037E0B8(*(s32 *)(v + 0x230));
                        if (m != 0) {
                            func_00388830(&d, &ranger_aim_offset_axis_us, *(f32 *)(m + 0x10));
                            vec_add_ab(&c, &c, &d);
                        }
                    }
                    vec_sub_ab(&b, &c, &a);
                    func_00388830(&b, &b, 1.0f);
                    s = *(s32 *)(v + 0x2C0);
                    k0 = squad_bot_shot_first_color_us;
                    k1 = squad_bot_shot_second_color_us;
                    if (s == 0) {
                        k0 = squad_bot_shot_first_color_team0_us;
                        k1 = squad_bot_shot_second_color_team0_us;
                    } else if (s == 1) {
                        k0 = squad_bot_shot_first_color_team1_us;
                        k1 = squad_bot_shot_second_color_team1_us;
                    }
                    bolt_spawn_mp(self, &a, &b, k0, k1, 2.0f, D_L40_00246FBC, D_L40_00246FC0);
                }
                moby_set_state(self, 0xD, -1);
            }
            if (v[0x33D] == 1 && *(s32 *)(v + 0x2B8) != -1) {
                SquadBotPath *path = D_L40_0028FF00[*(s32 *)(v + 0x2B8)];
                if (!(0.2f < func_00388800(&self->pos, &path->pts[*(s32 *)(v + 0x280)]))) {
                    if (*((u8 *)self + 0x43) != 6) {
                        func_003BE4F0((u8 *)self, 6, 0, 10);
                    }
                }
            }
        } else {
            moby_anim_blend_if_changed((u8 *)self, 0, 0, 10);
        }
        if (*(u16 *)((u8 *)self + 0x96) >= 0x3D) {
            moby_set_state(self, 0xD, -1);
        }
        if (*(s32 *)(v + 0x354) == 1) {
            s32 old = *(s32 *)(v + 0xA8);
            *(s32 *)(v + 0xA8) = old | 0x10;
            squad_bot_steer_to((u8 *)self, v + 0x2E0, *(f32 *)(v + 0x350));
            *(s32 *)(v + 0xA8) = old;
            ranger_bot_height_spring(self);
        }
        walker_step_in_place(self);
        break;
    case 13:
        if (moby_state_entered(self) != 0) {
            if (*(s16 *)(v + 0x234) == 1) {
                func_003BE4F0((u8 *)self, 7, 0, 0x14);
            } else {
                func_003BE4F0((u8 *)self, 0, 0, 10);
            }
        } else if (*((u8 *)self + 0x60) & 2) {
            if (*((u8 *)self + 0x42) == 7) {
                func_003BE4F0((u8 *)self, 5, 0, 0x14);
            } else if (*((u8 *)self + 0x42) == 5) {
                moby_set_state(self, 0xC, -1);
            }
        }
        if (*(u16 *)((u8 *)self + 0x96) >= 0x4C) {
            moby_set_state(self, 0xC, -1);
        }
        if (v[0x33D] == 1 && *(s32 *)(v + 0x2B8) != -1) {
            SquadBotPath *path = D_L40_0028FF00[*(s32 *)(v + 0x2B8)];
            if (!(0.2f < func_00388800(&self->pos, &path->pts[*(s32 *)(v + 0x280)]))) {
                if (*((u8 *)self + 0x43) != 6) {
                    func_003BE4F0((u8 *)self, 6, 0, 10);
                }
            }
        }
        if (*(s32 *)(v + 0x354) == 1) {
            s32 old = *(s32 *)(v + 0xA8);
            *(s32 *)(v + 0xA8) = old | 0x10;
            squad_bot_steer_to((u8 *)self, v + 0x2E0, *(f32 *)(v + 0x350));
            *(s32 *)(v + 0xA8) = old;
            ranger_bot_height_spring(self);
        }
        break;
    case 23:
        if (moby_state_entered(self) != 0) {
            func_003BE4F0((u8 *)self, 0, 0, 0x14);
        }
        *(s32 *)(v + 0xA8) |= 5;
        if (*(s32 *)(v + 0x264) == 0x539) {
            if (*(s32 *)(v + 0x354) != 0) {
                Vec4 *pos = &self->pos;
                u8 *dst = v + 0x2E0;
                if (func_00388800(pos, dst) > squad_bot_follow_min_distance_us) {
                    s32 old = *(s32 *)(v + 0xA8);
                    *(s32 *)(v + 0xA8) = old | 0x10;
                    squad_bot_steer_to((u8 *)self, dst, *(f32 *)(v + 0x350));
                    *(s32 *)(v + 0xA8) = old;
                    if (func_00388800(pos, dst) > *(f32 *)(v + 0xA4) * 2.0f) {
                        angle_spring((u8 *)self + 0xF8, *(f32 *)(v + 0x350), v + 0x274, 0.0017453293f, 0.0017453293f, 0.104719765f, 0);
                    }
                }
            }
        } else {
            a = self->pos;
            pos = &self->pos;
            if (*(s32 *)(v + 0x354) != 0) {
                u8 *dst = v + 0x2E0;
                s32 old = *(s32 *)(v + 0xA8);
                *(s32 *)(v + 0xA8) = old | 0x10;
                squad_bot_steer_to((u8 *)self, dst, *(f32 *)(v + 0x350));
                *(s32 *)(v + 0xA8) = old;
                if (func_00388800(pos, dst) > *(f32 *)(v + 0xA4) * 2.0f) {
                    angle_spring((u8 *)self + 0xF8, *(f32 *)(v + 0x350), v + 0x274, 0.0017453293f, 0.0017453293f, 0.104719765f, 0);
                }
            }
        }
        ranger_bot_height_spring(self);
        break;
    case 25: {
        Vec4 *pp;
        a = self->pos;
        pp = &self->pos;
        if (moby_state_entered(self) != 0) {
            func_003BE4F0((u8 *)self, 0, 0, 0x14);
            *(s32 *)(v + 0x2CC) = 0;
        }
        if (*(s32 *)(v + 0x264) == 0x539) {
            if (*(s32 *)(v + 0x354) != 0) {
                u8 *dst = v + 0x2E0;
                if (func_00388800(pp, dst) > squad_bot_follow_min_distance_us) {
                    squad_bot_steer_to((u8 *)self, dst, *(f32 *)(v + 0x350));
                    goto moved;
                }
            }
        } else if (*(s32 *)(v + 0x354) != 0) {
            squad_bot_steer_to((u8 *)self, v + 0x2E0, *(f32 *)(v + 0x350));
            goto moved;
        }
        qzero(v + 0x110);
moved:
        ranger_bot_height_spring(self);
    }
    case 1:
        if (moby_state_entered(self) != 0 || (*((u8 *)self + 0x42) >= 2 && *((u8 *)self + 0x43) >= 2)) {
            moby_anim_blend_if_changed((u8 *)self, 0, 0, 0x14);
        }
        break;
    case 3:
        if (*(s32 *)((u8 *)self + 0x28) != 0 || self == local_hero_moby_us) {
            walker_set_params(self, 0.0013888889f, 0.06666667f, 0.41887906f, 0.41887906f);
            vec_sub_ba(&c, v + 0x390, &self->pos);
            b = c;
            a = c;
            ang = func_00388A28(*(f32 *)(v + 0x390) - self->pos.x, *(f32 *)(v + 0x394) - self->pos.y);
            old = *(s32 *)(v + 0xA8);
            *(s32 *)(v + 0xA8) = old | 0x14;
            walker_step(self, v + 0x390, ang);
            if (self->pos.z < *(f32 *)(v + 0x100) + 0.5f) {
                self->pos.z = *(f32 *)(v + 0x100) + 0.5f;
            }
            angle_spring((u8 *)self + 0xF8, ang, v + 0x274, 0.0069813174f, 0.0069813174f, 0.17453294f, 0);
            if (self->pos.z < *(f32 *)(v + 0x398)) {
                self->pos.z += 0.16666667f;
            }
            *(s32 *)(v + 0xA8) = old;
        }
        break;
    case 22:
        if (moby_state_entered(self) != 0 && *((u8 *)self + 0x43) != 8) {
            func_003BE4F0((u8 *)self, 8, 0, 10);
        }
        if (*(s32 *)(v + 0x354) != 0) {
            Vec4 *pos = &self->pos;
            u8 *dst = v + 0x2E0;
            if (func_00388800(pos, dst) > squad_bot_follow_min_distance_us) {
                s32 old = *(s32 *)(v + 0xA8);
                *(s32 *)(v + 0xA8) = old | 0x10;
                squad_bot_steer_to((u8 *)self, dst, *(f32 *)(v + 0x350));
                *(s32 *)(v + 0xA8) = old;
                if (func_00388800(pos, dst) > *(f32 *)(v + 0xA4) * 2.0f) {
                    angle_spring((u8 *)self + 0xF8, *(f32 *)(v + 0x350), v + 0x274, 0.0017453293f, 0.0017453293f, 0.104719765f, 0);
                }
            }
        }
        if (*((u8 *)self + 0x60) & 2) {
            if (*(s32 *)(v + 0x308) == -1 || *(s32 *)(v + 0x308) == 0) {
                if (*(s32 *)(v + 0x29C) != 0) {
                    moby_set_state(self, 0x17, -1);
                } else {
                    moby_set_state(self, 1, -1);
                }
            } else {
                moby_set_state(self, 0xC, -1);
            }
        }
        break;
    case 28:
        if (moby_state_entered(self) != 0) {
            f32 h;
            if (*((u8 *)self + 0x43) != 9) {
                func_003BE4F0((u8 *)self, 9, 0, 10);
            }
            b = self->pos;
            a = self->pos;
            b.z += 1.0f;
            a.z -= 4.0f;
            if (func_003CE740(&b, &a, 0, self, 0) != 0) {
                h = coll_line_hit_point_us.z;
            } else if (*(s32 *)(v + 0x2C0) == -1) {
                h = self->pos.z;
            } else {
                h = a.z;
            }
            *(f32 *)(v + 0x260) = h;
            if (moby_guber_kind(self) != 0) {
                s32 *n = net_msg_alloc();
                if (n == 0) {
                    return;
                }
                *n = net_msg_header_us(2, x, net_time_us, x, n);
            }
        }
        z = self->pos.z;
        if (*(f32 *)(v + 0x260) < z) {
            step = squad_bot_death_fall_speed_us * 0.016666668f;
            if (step < z - *(f32 *)(v + 0x260)) {
                self->pos.z = z - step;
            }
        }
        if (*((u8 *)self + 0x60) & 2) {
            u8 *e;
            squad_bot_die_effects(self);
            moby_guber_destroy_us(self);
            e = (u8 *)func_L01_0032FE90_003EF938(&self->pos, 0, 5, 5, 5, 10, 10, 3, 1.0f, 0.0f, 0.0f, 2.0f,
                                       0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                                       0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            if (e != 0) {
                *(Moby **)(e + 0xB8) = self;
            }
            moby_set_state(self, 0x25, -1);
            *(s32 *)((u8 *)self + 0x98) = 0;
            *(u16 *)((u8 *)self + 0x34) = (*(u16 *)((u8 *)self + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            return;
        }
        break;
    case 24:
        squad_bot_hop_velocity((u8 *)self);
        break;
    }

    if (v[0x33D] == 1 && *(s32 *)(v + 0x2B8) == -1) {
        ranger_bot_check_players_near(self, x);
    }
    moby_state_age_tick(self);
    if (self->pos.x < 10.0f || self->pos.y < 10.0f || self->pos.z < 10.0f) {
        if (self->field_20 != 0x1C) {
            net_msg_send_destroy_us(x);
        }
    }
    if (*(s32 *)(v + 0x264) == 0x539) {
        *(s32 *)((u8 *)self + 0x98) = 0;
        *(u16 *)((u8 *)self + 0x34) = (*(u16 *)((u8 *)self + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(self, 1);
        return;
    }
    squad_bot_idle_animation((u8 *)self);
}
/* localdecomp:end func_L40_003EF938 */
