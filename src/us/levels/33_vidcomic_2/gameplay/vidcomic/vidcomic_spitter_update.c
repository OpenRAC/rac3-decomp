#include "common.h"
#include "names/us/levels/level_33.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L33_0034D838 (src/levels/33_vidcomic_2/L33_0034D190.c) */
#include "vu0.h"
extern f32 func_0037E250(f32, f32);
extern void func_00389158(void *, void *, void *, f32);
extern s32 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
typedef struct { u8 pad[0x25C0]; void *f25C0; } S_1A4BE0_0034D190;
extern S_1A4BE0_0034D190 hero_us;
extern f32 D_L33_001DD7F8_0034CC38;

/* localdecomp:start func_L33_0034CC38 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0034D838;

typedef struct {
    u8 pad0[0x60];
    f32 f60;
    u8 pad64[4];
    f32 f68;
    u8 pad6C[0x14];
    V_0034D838 v80;
    s32 f90;
    s32 f94;
    s32 f98;
    s32 f9C;
    u8 padA0[4];
    s32 fA4;
    s32 fA8;
    f32 fAC;
    s32 fB0;
    u8 padB4[4];
    f32 fB8;
    f32 fBC;
    u8 padC0[4];
    s32 fC4;
} SpitterVars;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} SpitterClassRef;

typedef struct {
    u8 pad0[0x10];
    V_0034D838 pos;
    u8 state;
    u8 pad21[3];
    SpitterClassRef *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0x12];
    f32 f48;
    u8 pad4C[0x14];
    u8 flags;
    u8 pad61[7];
    SpitterVars *vars;
    u8 pad6C[0x2C];
    s32 f98;
    u8 pad9C[0x24];
    V_0034D838 vC0;
    V_0034D838 vD0;
    u8 padE0[0x18];
    f32 fF8;
} SpitterMoby;

extern s32 vidcomic_is_facing_hero(void *, f32, f32, f32);
extern s32 vidcomic_snap_to_ground(void *, void *, s32, f32);
extern void vidcomic_turn_to_hero(f32, f32, f32, f32, f32, f32);
extern void moby_turn_to_side(f32, f32, f32, f32, f32, f32, f32);
extern void vidcomic_steer_towards_x(void *, void *, f32, f32, f32, f32, f32);
extern s32 sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void particle_emitter_update(void *, void *);
extern void cuboid_xz_bounds(void *, f32 *, f32 *, f32 *, f32 *);
extern s32 moby_jump_anim_update(u8 *, f32 *, f32, f32, f32, f32, f32, f32, f32);
extern void *vidcomic_glob_spawn_us(void *, void *, void *, s32, f32, f32, f32, f32, f32, s32);
void vidcomic_glob_set_split(u8 *, f32, f32, s32, s32, s32, f32, f32, f32);
void vidcomic_spitter_init(u8 *);
void vidcomic_spitter_set_state(u8 *, s32);
void vidcomic_spitter_take_hits(u8 *);
extern s32 moby_state_entered(void *);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 moby_is_triggered(void *);
extern void moby_sounds_stop(void *, s32);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_00389410(f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_003887C8(void *, void *);
extern s32 func_00388398(void *);
extern void func_003886E8(void *, void *, f32);
extern void func_00389158(void *, void *, void *, f32);
extern s32 func_0037E0F0(void *, s32, s32);
extern void func_0037E2F0(void *, f32, f32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_003BEB48(f32, f32, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern void func_003BDA38(void *, s32, void *);
extern void func_003BD360(void *);

typedef struct {
    u8 pad0[0x80];
    f32 pos[4];
    u8 pad90[0x10];
} SpitterHeroView;

extern f32 hero_position_us[];
extern u8 sound_slots_base_us[];
extern u8 *cuboid_table_base_us;
typedef struct {
    u8 pad0[0x88];
    u8 *p88;
    u8 pad8C[0x1A4 - 0x8C];
    u8 *p1A4;
} SpitterSpriteTable;

extern SpitterSpriteTable D_L33_0021F618;
extern u8 D_L33_001D66B0_0034CC38[8];
typedef struct {
    u8 pad0[8];
    f32 f8;
    u8 padC[4];
} H_0034D838;

typedef struct {
    u8 obj[0x10];
    s32 val;
} E_0034D838;

extern H_0034D838 D_L33_001E1820_0034CC38 __attribute__((section(".sdata")));
extern E_0034D838 D_L33_001E1850_0034CC38 __attribute__((section(".sdata")));

extern f32 D_L33_001DD5C0_0034CC38;
__asm__(".extern D_L33_001DD5C0_0034CC38, 4");
extern f32 vidcomic_spitter_yaw_facing_pos_x_us;
__asm__(".extern D_L33_001DD5C4, 4");
extern f32 D_L33_001DD5D0_0034CC38;
__asm__(".extern D_L33_001DD5D0_0034CC38, 4");
extern f32 D_L33_001DD5D4_0034CC38;
__asm__(".extern D_L33_001DD5D4_0034CC38, 4");
extern f32 vidcomic_spitter_death_hold_frame_us;
__asm__(".extern D_L33_001DD5E4, 4");
extern f32 vidcomic_spitter_death_rise_frame_us;
__asm__(".extern D_L33_001DD5E8, 4");
extern f32 D_L33_001DD5F0_0034CC38;
__asm__(".extern D_L33_001DD5F0_0034CC38, 4");
extern f32 D_L33_001DD5F4_0034CC38;
__asm__(".extern D_L33_001DD5F4_0034CC38, 4");
extern f32 D_L33_001DD5F8_0034CC38;
__asm__(".extern D_L33_001DD5F8_0034CC38, 4");
extern f32 D_L33_001DD60C_0034CC38;
__asm__(".extern D_L33_001DD60C_0034CC38, 4");
extern f32 D_L33_001DD610_0034CC38;
__asm__(".extern D_L33_001DD610_0034CC38, 4");
extern f32 D_L33_001DD614_0034CC38;
__asm__(".extern D_L33_001DD614_0034CC38, 4");
extern f32 D_L33_001DD618_0034CC38;
__asm__(".extern D_L33_001DD618_0034CC38, 4");
extern f32 vidcomic_spitter_hit_hold_frame_us;
__asm__(".extern D_L33_001DD62C, 4");
extern f32 D_L33_001DD630_0034CC38;
__asm__(".extern D_L33_001DD630_0034CC38, 4");
extern f32 D_L33_001DD638_0034CC38;
__asm__(".extern D_L33_001DD638_0034CC38, 4");
extern f32 vidcomic_spitter_hit_fall_gravity_us;
__asm__(".extern D_L33_001DD63C, 4");
extern f32 vidcomic_spitter_hit_rise_gravity_us;
__asm__(".extern D_L33_001DD640, 4");
extern f32 vidcomic_spitter_patrol_step_us;
__asm__(".extern D_L33_001DD64C, 4");
extern f32 vidcomic_spitter_walk_accel_us;
__asm__(".extern D_L33_001DD654, 4");
extern f32 vidcomic_spitter_walk_anim_speed_scale_us;
__asm__(".extern D_L33_001DD658, 4");
extern f32 vidcomic_spitter_body_radius_us;
__asm__(".extern D_L33_001DD65C, 4");
extern f32 vidcomic_spitter_walk_speed_us;
__asm__(".extern D_L33_001DD660, 4");
extern f32 vidcomic_spitter_walk_friction_us;
__asm__(".extern D_L33_001DD664, 4");
extern f32 vidcomic_spitter_hidden_damping_us;
__asm__(".extern D_L33_001DD670, 4");
extern s32 D_L33_001DD7A0_0034CC38;
__asm__(".extern D_L33_001DD7A0_0034CC38, 4");
extern s32 D_L33_001DD7A4_0034CC38;
__asm__(".extern D_L33_001DD7A4_0034CC38, 4");
extern f32 D_L33_001DD7A8_0034CC38;
__asm__(".extern D_L33_001DD7A8_0034CC38, 4");
extern f32 D_L33_001DD7AC_0034CC38;
__asm__(".extern D_L33_001DD7AC_0034CC38, 4");
extern f32 D_L33_001DD7B0_0034CC38;
__asm__(".extern D_L33_001DD7B0_0034CC38, 4");
extern f32 D_L33_001DD7BC_0034CC38;
__asm__(".extern D_L33_001DD7BC_0034CC38, 4");
extern f32 D_L33_001DD7C0_0034CC38;
__asm__(".extern D_L33_001DD7C0_0034CC38, 4");
extern s32 vidcomic_spitter_spray_interval_us;
__asm__(".extern D_L33_001DD7C4, 4");
extern f32 D_L33_001DD7C8_0034CC38;
__asm__(".extern D_L33_001DD7C8_0034CC38, 4");
extern f32 D_L33_001DD7CC_0034CC38;
__asm__(".extern D_L33_001DD7CC_0034CC38, 4");
extern f32 D_L33_001DD7D0_0034CC38;
__asm__(".extern D_L33_001DD7D0_0034CC38, 4");
extern f32 D_L33_001DD7D4_0034CC38;
__asm__(".extern D_L33_001DD7D4_0034CC38, 4");
extern f32 vidcomic_spitter_split_speed_scale_us;
__asm__(".extern D_L33_001DD7D8, 4");
extern f32 D_L33_001DD7DC_0034CC38;
__asm__(".extern D_L33_001DD7DC_0034CC38, 4");
extern s32 D_L33_001DD7E0_0034CC38;
__asm__(".extern D_L33_001DD7E0_0034CC38, 4");
extern s32 D_L33_001DD7E4_0034CC38;
__asm__(".extern D_L33_001DD7E4_0034CC38, 4");
extern f32 vidcomic_spitter_split_radius_us;
__asm__(".extern D_L33_001DD7E8, 4");
extern f32 vidcomic_spitter_split_size_us;
__asm__(".extern D_L33_001DD7EC, 4");
extern f32 vidcomic_spitter_split_spread_us;
__asm__(".extern D_L33_001DD7F0, 4");
extern f32 vidcomic_spitter_spray_speed_us;
__asm__(".extern D_L33_001DD7F4, 4");
extern f32 D_L33_001DD7F8_0034CC38;
__asm__(".extern D_L33_001DD7F8_0034CC38, 4");
extern f32 D_L33_001DD7FC_0034CC38;
__asm__(".extern D_L33_001DD7FC_0034CC38, 4");
extern f32 vidcomic_spitter_death_drop_speed_us;
__asm__(".extern D_L33_001DD800, 4");

void vidcomic_spitter_update(SpitterMoby *p) {
    SpitterVars *s = p->vars;
    f32 rateB = D_L33_001DD7AC_0034CC38 * s->fAC / D_L33_001DD7B0_0034CC38;
    f32 rateA = vidcomic_spitter_walk_anim_speed_scale_us * fabs_asm(s->f60) / vidcomic_spitter_walk_speed_us;
    s32 facing = vidcomic_is_facing_hero(p, D_L33_001DD5C0_0034CC38, vidcomic_spitter_yaw_facing_pos_x_us, D_L33_001DD60C_0034CC38) != 0;
    s32 left;
    s32 inZ;
    s32 inX;
    s32 seen;
    s32 ground;
    u8 *e;
    u8 *r;
    s32 v;
    s32 w;
    s32 i;
    u8 *o;
    f32 side;
    f32 spd;
    f32 a;
    f32 b;
    V_0034D838 v10;
    V_0034D838 v20;
    V_0034D838 v30;
    V_0034D838 v40;
    V_0034D838 v50;
    f32 x;
    f32 x2;
    f32 e2;
    f32 r2;
    f32 m2;
    f32 z;
    f32 lo;
    f32 hi;

    a = fabs_asm(func_003893C8(D_L33_001DD5C0_0034CC38, p->fF8));
    left = 1;
    if (!(a < fabs_asm(func_003893C8(vidcomic_spitter_yaw_facing_pos_x_us, p->fF8)))) {
        left = 0;
    }
    inZ = 0;
    if (((SpitterHeroView *)&hero_us)->pos[2] < s->fBC + p->pos.z) {
        if (p->pos.z - s->fBC < ((SpitterHeroView *)&hero_us)->pos[2]) {
            inZ = 1;
        }
    }
    inX = fabs_asm(((SpitterHeroView *)&hero_us)->pos[0] - p->pos.x) < s->fB8;
    seen = 0;
    if (s->f90 == -1 || func_0037E0F0(((SpitterHeroView *)&hero_us)->pos, s->f90, 0) != 0) {
        seen = 1;
    }
    ground = vidcomic_snap_to_ground(p, &p->pos, 0, vidcomic_spitter_body_radius_us) != 0;

    switch (p->state) {
    case 1:
        D_L33_001E1820_0034CC38.f8 = 0.0f < s->f68 ? D_L33_001DD5F8_0034CC38 : D_L33_001DD5F4_0034CC38;
        if (moby_state_entered(p)) {
            *(vu0_q *)&s->v80 = *(vu0_q *)&p->vC0;
            s->v80.w = p->pos.z + 2.4f;
            sphere_move_collide(p, &p->pos, &s->f60, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us,
                              D_L33_001DD610_0034CC38, 0.0f, 0.0f, D_L33_001DD5F0_0034CC38, 1, 1, 1, 1);
        }
        v10 = p->pos;
        z = v10.z;
        if (z < s->v80.w) {
            z = s->v80.w - 0.08f;
        }
        v10.z = z;
        func_003886E8(&v20, &p->vD0, -1.0f);
        func_00389158(&s->v80, &s->v80, &v20, D_L33_001DD7FC_0034CC38);
        func_003886E8(&v30, &s->v80, D_L33_001DD7F8_0034CC38 * 0.01666666753590107f);
        vidcomic_spitter_splatter((u8 *)p, (vu0_v4 *)&v10, (vu0_v4 *)&v30);
        s->v80.w = v10.z;
        sphere_move_collide(p, &p->pos, &s->f60, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us,
                          D_L33_001DD610_0034CC38, 0.0f, 0.0f, D_L33_001DD5F0_0034CC38, 1, 1, 1, 1);
        moby_jump_anim_update((u8 *)p, &p->pos.x, vidcomic_spitter_body_radius_us, s->f68, D_L33_001DD5F8_0034CC38, vidcomic_spitter_death_rise_frame_us,
                          vidcomic_spitter_death_hold_frame_us, D_L33_001DD5F4_0034CC38, -1.0f);
        if (!(p->flags & 2)) {
            break;
        }
        for (i = 0; i < 30; i++) {
            func_0037E2F0(&v50, vidcomic_spitter_death_drop_speed_us * 0.5f * 0.01666666753590107f, vidcomic_spitter_death_drop_speed_us * 0.01666666753590107f);
            v50.y = -fabs_asm(v50.y);
            v50.z += vidcomic_spitter_death_drop_speed_us * 0.4f * 0.01666666753590107f;
            func_0037E2F0(&v40, 0.0f, 0.0133333345875144f);
            vec_add_ab(&v40, &v40, &p->pos);
            o = particle_spawn_spinning_sprite(&v40, &v50, 0x1E, func_0037E208(-3, 3), 0x7F05A182, 0x1005A182, 0,
                                  252000.02f, 42000.0f, 20.0f);
            if (o != 0) {
                o[3] = func_0037E1D8(2) ? 0x48 : 0x44;
                o[2] = func_0037E1D8(2) ? *D_L33_0021F618.p1A4 : *D_L33_0021F618.p88;
            }
        }
        func_L01_0044ED60(p, 0xFF, D_L33_001D66B0_0034CC38, 2.5f, 5.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23,
                          1.0f, 1.0f, 0, 3);
        func_0039FE80(9, 0, p);
        func_003BD360(p);
        return;
    case 2:
        sphere_move_collide(p, &p->pos, &s->f60, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us,
                          D_L33_001DD610_0034CC38, ground ? 0.0f : vidcomic_spitter_walk_speed_us, 0.0f, vidcomic_spitter_walk_friction_us, 1, 1, 1, 0);
        if (!ground) {
            break;
        }
        if (facing && inX && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 3);
        } else if (seen && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 9);
        } else {
            vidcomic_spitter_set_state((u8 *)p, 7);
        }
        break;
    case 3:
        if (moby_state_entered(p)) {
            if (s->fB0 > 0) {
                s->fA8 = s->fB0;
            } else {
                s->fA8 = D_L33_001DD7A0_0034CC38;
            }
            func_0039FE80(8, 0, p);
        }
        particle_emitter_update(D_L33_001E1850_0034CC38.obj, p);
        if (!ground) {
            vidcomic_spitter_set_state((u8 *)p, 2);
        }
        if (func_00388398(&s->fA8)) {
            vidcomic_spitter_set_state((u8 *)p, 5);
        }
        break;
    case 4:
        if (!ground) {
            vidcomic_spitter_set_state((u8 *)p, 2);
        }
        if (facing && inX && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 3);
        } else if (p->flags & 2) {
            if (seen && inZ) {
                vidcomic_spitter_set_state((u8 *)p, 9);
            } else {
                vidcomic_spitter_set_state((u8 *)p, 7);
            }
        }
        break;
    case 5:
        if (moby_state_entered(p)) {
            s->fA8 = -1;
            s->fA4 = 1;
            s->fAC = 0.0f;
        }
        if (anim_frame_reached_us(p, D_L33_001DD614_0034CC38)) {
            p->f48 = 0.0f;
            s->fA8 = D_L33_001DD7A4_0034CC38;
        }
        if (s->fA8 >= 0) {
            if (func_00388398(&s->fA8)) {
                p->f48 = 1.0f;
                v = s->fC4;
                if (v != -1 && (e = sound_slots_base_us + v * 128, *(u8 **)(e + 0xDC) == (u8 *)p) && e[0xD0] != 0) {
                    func_0039FB08(v);
                }
                s->fC4 = -1;
            } else if (s->fA8 % vidcomic_spitter_spray_interval_us == 0) {
                w = s->fC4;
                if (w == -1 || (e = sound_slots_base_us + w * 128, *(u8 **)(e + 0xDC) != (u8 *)p) || e[0xD0] == 0) {
                    s->fC4 = func_0039FE80(0, 4, p);
                }
                func_003BDA38(p, 1, &v10);
                if (fabs_asm(func_003893C8(D_L33_001DD5C0_0034CC38, p->fF8)) <
                    fabs_asm(func_003893C8(vidcomic_spitter_yaw_facing_pos_x_us, p->fF8))) {
                    a = 3.1415927f;
                    v20.x = func_00388960(a) * vidcomic_spitter_spray_speed_us;
                    v20.z = func_00388978(a) * vidcomic_spitter_spray_speed_us;
                    v20.y = 0.0f;
                } else {
                    a = 0.0f;
                    v20.x = func_00388960(a) * vidcomic_spitter_spray_speed_us;
                    v20.z = func_00388978(a) * vidcomic_spitter_spray_speed_us;
                    v20.y = 0.0f;
                }
                a = func_003BEB48(D_L33_001DD7C0_0034CC38, D_L33_001DD7BC_0034CC38, (f32)s->fA8 / (f32)D_L33_001DD7A4_0034CC38);
                b = func_003BEB48(D_L33_001DD7D0_0034CC38, D_L33_001DD7D4_0034CC38, (f32)s->fA8 / (f32)D_L33_001DD7A4_0034CC38);
                r = vidcomic_glob_spawn_us(&v10, &v20, p, 0, a, 0.0f, D_L33_001DD7C8_0034CC38, b, D_L33_001DD7CC_0034CC38, s->fA4);
                s->fA4 = 0;
                if (r != 0) {
                    vidcomic_glob_set_split(r, vidcomic_spitter_split_speed_scale_us, D_L33_001DD7DC_0034CC38, D_L33_001DD7E0_0034CC38, D_L33_001DD7E4_0034CC38, 0x174B,
                                      vidcomic_spitter_split_radius_us, vidcomic_spitter_split_size_us, vidcomic_spitter_split_spread_us);
                }
            }
        }
        ((void (*)(void *, void *, f32, f32, f32, f32, f32, f32))vidcomic_turn_to_hero)(
            p, &s->fAC, D_L33_001DD5C0_0034CC38, vidcomic_spitter_yaw_facing_pos_x_us, D_L33_001DD7B0_0034CC38, D_L33_001DD7A8_0034CC38, D_L33_001DD7A8_0034CC38, D_L33_001DD60C_0034CC38);
        if (!ground) {
            vidcomic_spitter_set_state((u8 *)p, 2);
        }
        if (!(p->flags & 2)) {
            break;
        }
        if (facing && inX && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 3);
        } else if (seen && !facing && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 9);
        } else {
            vidcomic_spitter_set_state((u8 *)p, 4);
        }
        break;
    case 6:
        D_L33_001E1820_0034CC38.f8 = 0.0f < s->f68 ? vidcomic_spitter_hit_rise_gravity_us : vidcomic_spitter_hit_fall_gravity_us;
        if (moby_state_entered(p)) {
            sphere_move_collide(p, &p->pos, &s->f60, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us,
                              D_L33_001DD610_0034CC38, 0.0f, 0.0f, D_L33_001DD638_0034CC38, 1, 1, 1, 1);
        }
        sphere_move_collide(p, &p->pos, &s->f60, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us,
                          D_L33_001DD610_0034CC38, 0.0f, 0.0f, D_L33_001DD638_0034CC38, 1, 1, 1, 1);
        moby_jump_anim_update((u8 *)p, &p->pos.x, vidcomic_spitter_body_radius_us, s->f68, vidcomic_spitter_hit_rise_gravity_us, D_L33_001DD630_0034CC38,
                          vidcomic_spitter_hit_hold_frame_us, vidcomic_spitter_hit_fall_gravity_us, -1.0f);
        if (!(p->flags & 2)) {
            break;
        }
        D_L33_001E1820_0034CC38.f8 = D_L33_001DD618_0034CC38;
        if (ground) {
            if (facing && inX && inZ) {
                vidcomic_spitter_set_state((u8 *)p, 3);
            } else if (seen && inZ) {
                vidcomic_spitter_set_state((u8 *)p, 9);
            } else {
                vidcomic_spitter_set_state((u8 *)p, 7);
            }
        } else {
            vidcomic_spitter_set_state((u8 *)p, 2);
        }
        break;
    case 7:
        if (!ground) {
            vidcomic_spitter_set_state((u8 *)p, 2);
        } else if (facing && inX && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 3);
        } else if (seen && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 9);
        } else if (p->flags & 2) {
            vidcomic_spitter_set_state((u8 *)p, 8);
        }
        break;
    case 8:
        side = s->v80.x < p->pos.x ? D_L33_001DD5C0_0034CC38 : vidcomic_spitter_yaw_facing_pos_x_us;
        if (moby_state_entered(p)) {
            s->fAC = 0.0f;
            *(vu0_q *)&s->v80 = *(vu0_q *)&p->pos;
            w = s->f94;
            if (w == -1) {
                x = s->v80.x;
                if (left) {
                    s->v80.x = x + vidcomic_spitter_patrol_step_us;
                } else {
                    s->v80.x = x - vidcomic_spitter_patrol_step_us;
                }
            } else {
                cuboid_xz_bounds(cuboid_table_base_us + w * 128, &lo, &hi, 0, 0);
                x2 = s->v80.x;
                if (left) {
                    e2 = hi;
                    s->v80.x = x2 + func_003BEB48(p->pos.x, e2, func_0037E250(0.4f, 0.8f));
                } else {
                    e2 = lo;
                    s->v80.x = x2 + func_003BEB48(e2, p->pos.x, func_0037E250(0.4f, 0.8f));
                }
            }
        }
        if (!((s32 (*)(void *, void *, f32, f32, f32, f32, f32, f32, f32))moby_turn_to_side)(
                p, &s->fAC, s->v80.x, D_L33_001DD5C0_0034CC38, vidcomic_spitter_yaw_facing_pos_x_us, D_L33_001DD7B0_0034CC38, D_L33_001DD7A8_0034CC38,
                D_L33_001DD7A8_0034CC38, D_L33_001DD60C_0034CC38)) {
            f32 c = func_00388960(func_00389410(func_003893C8(
                s->v80.x < p->pos.x ? D_L33_001DD5C0_0034CC38 : vidcomic_spitter_yaw_facing_pos_x_us, p->fF8)));
            if (c < 0.0f) {
                c = 0.0f;
            }
            spd = vidcomic_spitter_walk_speed_us * fabs_asm(c);
        } else {
            spd = vidcomic_spitter_walk_speed_us;
        }
        vidcomic_steer_towards_x(p, &s->f60, s->v80.x, 0.0f, spd, vidcomic_spitter_walk_accel_us, vidcomic_spitter_walk_accel_us);
        sphere_move_collide(p, &p->pos, &s->f60, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us,
                          D_L33_001DD610_0034CC38, spd, 0.0f, vidcomic_spitter_walk_friction_us, 1, 1, 1, 0);
        r2 = fabs_asm(func_003893C8(p->fF8, side));
        m2 = func_003BEB48(rateA, rateB, r2 / fabs_asm(func_003893C8(D_L33_001DD5C0_0034CC38, vidcomic_spitter_yaw_facing_pos_x_us)));
        p->f48 = m2;
        if (m2 < D_L33_001DD5D0_0034CC38) {
            p->f48 = D_L33_001DD5D0_0034CC38;
        }
        if (!ground) {
            vidcomic_spitter_set_state((u8 *)p, 2);
        } else if (facing && inX && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 3);
        } else if (seen && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 9);
        } else if (func_003887C8(&s->v80, &p->pos) < D_L33_001DD5D4_0034CC38) {
            vidcomic_spitter_set_state((u8 *)p, 7);
        }
        break;
    case 0:
        vidcomic_spitter_init((u8 *)p);
        vidcomic_spitter_set_state((u8 *)p, 10);
        break;
    case 9:
        side = ((SpitterHeroView *)&hero_us)->pos[0] < p->pos.x ? D_L33_001DD5C0_0034CC38 : vidcomic_spitter_yaw_facing_pos_x_us;
        if (moby_state_entered(p)) {
            s->fAC = 0.0f;
        }
        if (!((s32 (*)(void *, void *, f32, f32, f32, f32, f32, f32))vidcomic_turn_to_hero)(
                p, &s->fAC, D_L33_001DD5C0_0034CC38, vidcomic_spitter_yaw_facing_pos_x_us, D_L33_001DD7B0_0034CC38, D_L33_001DD7A8_0034CC38, D_L33_001DD7A8_0034CC38,
                D_L33_001DD60C_0034CC38)) {
            f32 c = func_00388960(func_00389410(func_003893C8(
                ((SpitterHeroView *)&hero_us)->pos[0] < p->pos.x ? D_L33_001DD5C0_0034CC38 : vidcomic_spitter_yaw_facing_pos_x_us,
                p->fF8)));
            if (c < 0.0f) {
                c = 0.0f;
            }
            spd = vidcomic_spitter_walk_speed_us * fabs_asm(c);
        } else {
            spd = vidcomic_spitter_walk_speed_us;
        }
        vidcomic_steer_towards_x(p, &s->f60, ((SpitterHeroView *)&hero_us)->pos[0], 0.0f, spd, vidcomic_spitter_walk_accel_us, vidcomic_spitter_walk_accel_us);
        sphere_move_collide(p, &p->pos, &s->f60, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us,
                          D_L33_001DD610_0034CC38, spd, 0.0f, vidcomic_spitter_walk_friction_us, 1, 1, 1, 0);
        r2 = fabs_asm(func_003893C8(p->fF8, side));
        m2 = func_003BEB48(rateA, rateB, r2 / fabs_asm(func_003893C8(D_L33_001DD5C0_0034CC38, vidcomic_spitter_yaw_facing_pos_x_us)));
        p->f48 = m2;
        if (m2 < D_L33_001DD5D0_0034CC38) {
            p->f48 = D_L33_001DD5D0_0034CC38;
        }
        if (!ground) {
            vidcomic_spitter_set_state((u8 *)p, 2);
        } else if (facing && inX && inZ) {
            vidcomic_spitter_set_state((u8 *)p, 3);
        } else if (!seen || (inX && !inZ)) {
            vidcomic_spitter_set_state((u8 *)p, 7);
        }
        break;
    case 10:
        if (moby_state_entered(p) && s->f9C != 0) {
            p->f98 = 0;
            p->f34 = (p->f34 | 0x41) & ~0x1000;
            moby_sounds_stop(p, 1);
        }
        if (s->f9C == 0) {
            sphere_move_collide(p, &p->pos, &s->f60, &D_L33_001E1820_0034CC38, vidcomic_spitter_body_radius_us, vidcomic_spitter_body_radius_us, 1.0f,
                              0.0f, vidcomic_spitter_hidden_damping_us, 0.0f, 1, 1, 0, 0);
        }
        if ((s->f98 == -1 && func_0037E0F0(hero_position_us, s->f90, 0)) ||
            func_0037E0F0(hero_position_us, s->f98, 0)) {
            if (s->f9C != 0) {
                if (!moby_is_triggered(p)) {
                    break;
                }
                if (s->f9C != 0) {
                    SpitterClassRef *q;
                    p->f34 &= 0xFFBE;
                    q = p->f24;
                    p->f34 |= q->f44 & 0x1000;
                    p->f98 = q->f10;
                }
            }
            vidcomic_spitter_set_state((u8 *)p, 7);
        }
        break;
    }
    vidcomic_spitter_take_hits((u8 *)p);
}
/* localdecomp:end func_L33_0034CC38 */
