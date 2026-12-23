#include "common.h"

/* localdecomp:start func_L02_003A0EE8 */
#include "vu0.h"
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");

typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A0EE8;
typedef struct {
    s32 shape_group;
    u8 variant;
    u8 splashed;
    s16 f6;
    f32 gravity;
    s32 sound_slot;
    V4_3A0EE8 velocity;
    s32 remove_timer;
    f32 radius;
    f32 spin_speed;
    s16 collision_delay;
    s16 bounces_left;
} Vars_3A0EE8;
typedef struct Self_3A0EE8 {
    u8 pad0[0x10];
    V4_3A0EE8 pos;
    u8 state;
    u8 pad21[3];
    struct { u8 pad[0x10]; s32 f10; } *f24;
    u8 pad28[0x40];
    Vars_3A0EE8 *vars;
    u8 pad6C[0x2C];
    s32 f98;
    u8 pad9C[0xE];
    u16 fAA;
    u8 padAC[0x44];
    f32 fF0;
    u8 padF4[4];
    f32 fF8;
} Self_3A0EE8;
typedef struct { u8 pad0[0x18]; u8 f18; u8 f19; u16 f1A; u8 pad1C[4]; } Info_3A0EE8;
typedef struct {
    u8 pad0[0x1DC]; s16 f1DC; u8 pad1DE[0x15E]; f32 f33C; u8 pad340[0x2E]; s16 f36E;
    u8 pad370[0x2250]; s32 f25C0; s32 f25C4; u8 pad25C8[0x288]; s32 f2850;
} G_3A0EE8;
typedef struct { u8 pad[0x20]; f32 f20; u8 pad24[4]; s32 f28; s32 f2C; } T_3A0EE8;
typedef struct { u8 pad[0xAA]; s16 fAA; } Obj_3A0EE8;
typedef union { V4_3A0EE8 v[2]; Info_3A0EE8 i; } A_3A0EE8;

struct O_3A2320;
extern void func_L02_003A2320(struct O_3A2320 *);
extern s32 func_L01_00456500(void *, s32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_0038CB00(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_L01_0040E790(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_0038CF00(void *, void *);
extern void func_L01_004471A8(void *, f32);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L01_0041A4F0(void);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_00446748(void *, void *, s32, f32);
extern void func_L01_00446978(void *, void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_003A4F28(s32);
extern s32 func_L01_004AA710(void *, s32);
extern void func_003C4C18(void *, f32);
extern void *func_L01_003016B0(void *, s32, f32, f32);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern u8 *func_L01_00468A68(void *, void *, s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);

extern u8 D_001A4C60[];
extern u8 D_001A30B0[];
extern G_3A0EE8 D_001A4BE0;
extern V4_3A0EE8 D_L02_001E8040[];
extern T_3A0EE8 D_L02_001E1300;
extern Obj_3A0EE8 *D_L02_001E8058[];
extern Obj_3A0EE8 *D_L02_001EC0C0[];
extern f32 D_L02_002EF1F0[];
extern u8 *D_L02_0021E0D8[];
extern s32 D_001D545C_sda;

/* Update of the Florana hazard (class 0x1976) that falls, bounces and throws flames. State 1
   waits for the hero to enter its shape group, state 2 flies and counts down its bounces, state
   3 carries on after them, state 4 falls away (splashing once below height 21) and state 5
   removes it. In states 2 and 3 it damages what it touches. */
void func_L02_003A0EE8(Self_3A0EE8 *self) {
    Vars_3A0EE8 *vars;
    V4_3A0EE8 old_position;
    A_3A0EE8 scratch;
    V4_3A0EE8 temp_vec;
    V4_3A0EE8 push;
    u8 *effect;
    f32 flame_size;
    f32 ground_z;
    s32 i;
    s32 target_count;
    s32 hurt_something;
    s32 coll_flags;
    s32 flame_count;
    s32 k;

    func_L02_003A2320((struct O_3A2320 *)self);
    vars = self->vars;
    switch (self->state) {
    case 1:
        if (vars->shape_group != -1 && func_L01_00456500(D_001A4C60, vars->shape_group) != 0) {
            self->state = 2;
        }
        break;
    case 2:
        old_position = self->pos;
        vars->velocity.z -= vars->gravity;
        vec_add_ab(&self->pos, &self->pos, &vars->velocity);
        self->fF0 = func_0038DAB8(self->fF0, vars->spin_speed);
        if (vars->f6 == 1) self->fF8 = 2.3561945f;
        if (self->pos.x < 2.0f || self->pos.x > 1021.0f || self->pos.y < 2.0f || self->pos.y > 1021.0f
            || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        if (func_0038CB00(&vars->collision_delay) != 0
            && (func_003D3CB0(&old_position, &self->pos, 2, self, 0) != 0
                || func_L01_003FB640(&self->pos, 2, self, vars->radius) != 0)) {
            V4_3A0EE8 *contact;
            if (vars->variant != 0) {
                func_L01_0040E790(&vars->velocity, &vars->velocity, &D_L02_001E8040[4]);
                vars->spin_speed = func_0038CEA8(&vars->velocity);
            } else {
                func_L01_0040E790(&vars->velocity, &vars->velocity, &D_L02_001E8040[4]);
                vars->velocity.z *= 0.7f;
                vars->velocity.y *= 1.15f;
                vars->velocity.x = 0.0f;
                vars->spin_speed = func_0038CEA8(&vars->velocity) * 0.6f;
                if (vars->velocity.y < -0.120000005f) vars->velocity.y = -0.18f;
                if (vars->spin_speed > 1.32f) vars->spin_speed = 1.32f;
            }
            /* Entry 2 of this collision result block is the contact point and entry 4 the
               surface normal. */
            contact = &D_L02_001E8040[2];
            scratch.v[0] = *contact;
            scratch.v[0].z += 0.15f;
            flame_count = vars->bounces_left * 6;
            for (i = 0; i < flame_count; i++) {
                f32 flame_size = func_003824E0(0.3f, 0.6f) * 210000.0f;
                u8 *effect;
                scratch.v[1].x = func_L01_00443A18(0.0f, 0.020000001f);
                scratch.v[1].y = func_L01_00443A18(0.0f, 0.020000001f);
                scratch.v[1].z = func_003824E0(0.25f, 0.8f) * 0.020000001f;
                temp_vec = scratch.v[0];
                temp_vec.x += func_L01_00443A18(0.0f, 0.6f);
                temp_vec.y += func_L01_00443A18(0.0f, 0.6f);
                temp_vec.z += func_L01_00443A18(0.0f, 0.2f);
                effect = func_L01_0046FB40(&temp_vec, &scratch.v[1], (func_00382498(35, 60) * 5 + 2) / 6, 0x128090A0,
                                       func_00382468(2) != 0 ? 1 : -1, 0x32, 0, flame_size, flame_size, 0.0f, 0);
                if (effect != 0) {
                    effect[2] = D_L02_0021E0D8[23][0];
                    effect[3] = 0x44;
                }
                if (vars->variant != 0) {
                    self->state = 3;
                    vars->velocity.z = 0.0f;
                    self->pos.z = D_L02_001E8040[2].z + 0.98f;
                    vars->gravity = 0.008f;
                }
            }
            func_003A52A0(0, 0, self);
            {
            f32 dd = func_0038CF00(&self->pos, D_001A4C60);
            f32 e = ((f32)vars->bounces_left * dd == 0.0f) ? 1.0f : 0.5f / dd;
            D_L02_001E1300.f20 = e;
            }
            D_L02_001E1300.f28 = 0x15;
            D_L02_001E1300.f2C = 0;
            if (--vars->bounces_left == 0) self->state = 3;
        }
        func_L01_004471A8(self, vars->f6 == 0 ? 0.7f : 1.1f);
        hurt_something = 0;
        target_count = func_003D4D00(&self->pos, 0, self, 0, vars->f6 == 0 ? 0.8f : 1.1f);
        if (target_count != 0) {
            s32 j;
            for (j = 0; j < target_count; j++) {
                if (D_L02_001EC0C0[j]->fAA != 0x18C2) {
                    if (D_L02_001EC0C0[j]->fAA == 0) {
                        if (D_001A4BE0.f36E != 0 && D_001A4BE0.f33C > 0.5f) {
                            push = vars->velocity;
                            func_0038CE20(&push, &push, 3.0f);
                            push.w = 5627.9248f;
                            self->f98 = self->f24->f10;
                            func_L01_00446760(&scratch, self, 1, func_L01_0041A4F0() != 0 ? D_L02_002EF1F0[D_001D545C] : 1.0f, &push);
                        } else if (D_001A4BE0.f25C4 != 0x91 && D_001A4BE0.f2850 != 0) {
                            if (D_001A4BE0.f1DC == 0) {
                                self->f98 = 0;
                                func_L01_00446748(&scratch, self, 8,
                                                  func_L01_0041A4F0() != 0 ? D_L02_002EF1F0[D_001D545C_sda] : 1.0f);
                                hurt_something = 1;
                            } else {
                                D_001A4BE0.f1DC = 0;
                                self->f98 = 0;
                                func_L01_00446748(&scratch, self, 8, 0.0f);
                                hurt_something = 1;
                            }
                        }
                    } else {
                        push = vars->velocity;
                        func_0038CE20(&push, &push, 3.0f);
                        push.w = 5627.9248f;
                        self->f98 = self->f24->f10;
                        func_L01_00446760(&scratch, self, 0x10000, func_L01_0041A4F0() != 0 ? D_L02_002EF1F0[D_001D545C] : 1.0f, &push);
                        hurt_something = 1;
                    }
                    scratch.i.f19 = 1;
                    scratch.i.f1A = self->fAA;
                    scratch.i.f18 = 0;
                    func_L01_00446978(D_L02_001EC0C0[j], &scratch);
                }
            }
        }
        if (hurt_something != 0) {
            if ((s32)D_L02_001E8058[0] != D_001A4BE0.f25C0 || D_001A4BE0.f1DC == 0) {
                func_003A52A0(2, 0, self);
            }
        }
        if ((vars->f6 == 0 && self->pos.y < 248.0f) || self->pos.z <= 22.0f) {
            self->state = 4;
            if (vars->sound_slot != -1) {
                u8 *e = D_001A30B0 + (vars->sound_slot << 7);
                if (*(void **)(e + 0xDC) == self && e[0xD0] != 0) func_003A4F28(vars->sound_slot);
            }
            vars->sound_slot = -1;
            self->f98 = self->f24->f10;
        }
        break;
    case 3:
        old_position = self->pos;
        vars->velocity.z -= vars->gravity;
        vec_add_ab(&self->pos, &self->pos, &vars->velocity);
        self->fF0 = func_0038DAB8(self->fF0, vars->spin_speed);
        if (vars->f6 == 1) self->fF8 = 2.3561945f;
        if (self->pos.x < 2.0f || self->pos.x > 1021.0f || self->pos.y < 2.0f || self->pos.y > 1021.0f
            || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        if (func_L01_004AA710(self, vars->sound_slot) == 0) vars->sound_slot = func_003A52A0(1, 4, self);
        if (func_0038CB00(&vars->collision_delay) != 0
            && (func_003D3CB0(&old_position, &self->pos, 2, self, 0) != 0
                || func_L01_003FB640(&self->pos, 2, self, vars->radius) != 0)) {
            V4_3A0EE8 *contact;
            f32 flame_size;
            u8 *effect;
            if (vars->variant != 0) {
                if (D_L02_001E8058[0] != 0 && D_L02_001E8058[0]->fAA == 0x18C2) {
                    self->pos.z += 0.2f;
                } else {
                    func_L01_0040E790(&vars->velocity, &vars->velocity, &D_L02_001E8040[4]);
                    vars->spin_speed = func_0038CEA8(&vars->velocity);
                    if (vars->velocity.z > 0.0f) vars->velocity.z = 0.0f;
                }
            } else {
                func_L01_0040E790(&vars->velocity, &vars->velocity, &D_L02_001E8040[4]);
                vars->velocity.z *= 0.15999997f;
                vars->velocity.y *= 1.18f;
                vars->velocity.x = 0.0f;
                vars->spin_speed = func_0038CEA8(&vars->velocity) * 0.52f;
                if (vars->velocity.y < -0.120000005f) vars->velocity.y = -0.18f;
                if (vars->spin_speed > 1.32f) vars->spin_speed = 1.32f;
            }
            contact = &D_L02_001E8040[2];
            scratch.v[0] = *contact;
            func_003C4C18(&scratch.v[0], 0.2f);
            *(u128_t *)&temp_vec = 0;
            temp_vec.z = func_003824E0(0.05f, 0.5f) * 0.020000001f;
            scratch.v[1] = temp_vec;
            flame_size = func_003824E0(0.7f, 1.0f) * 210000.0f;
            effect = func_L01_0046FB40(&scratch.v[0], &scratch.v[1], (func_00382498(35, 60) * 5 + 2) / 6, 0x128090A0,
                                   func_00382468(2) != 0 ? 1 : -1, 0x32, 0, flame_size, flame_size, 0.0f, 0);
            if (effect != 0) {
                effect[2] = D_L02_0021E0D8[23][0];
                effect[3] = 0x44;
            }
            if (vars->variant != 0) self->pos.z = contact->z + 0.98f;
        }
        func_L01_004471A8(self, vars->f6 == 0 ? 0.7f : 1.1f);
        hurt_something = 0;
        target_count = func_003D4D00(&self->pos, 0, self, 0, vars->f6 == 0 ? 0.8f : 1.1f);
        if (target_count != 0) {
            s32 j;
            for (j = 0; j < target_count; j++) {
                if (D_L02_001EC0C0[j]->fAA != 0x18C2) {
                    if (D_L02_001EC0C0[j]->fAA == 0) {
                        if (D_001A4BE0.f36E != 0 && D_001A4BE0.f33C > 0.5f) {
                            push = vars->velocity;
                            func_0038CE20(&push, &push, 3.0f);
                            push.w = 5627.9248f;
                            self->f98 = self->f24->f10;
                            func_L01_00446760(&scratch, self, 1, func_L01_0041A4F0() != 0 ? D_L02_002EF1F0[D_001D545C] : 1.0f, &push);
                        } else if (D_001A4BE0.f25C4 != 0x91 && D_001A4BE0.f2850 != 0) {
                            if (D_001A4BE0.f1DC == 0) {
                                self->f98 = 0;
                                func_L01_00446748(&scratch, self, 8,
                                                  func_L01_0041A4F0() != 0 ? D_L02_002EF1F0[D_001D545C_sda] : 1.0f);
                                hurt_something = 1;
                            } else {
                                D_001A4BE0.f1DC = 0;
                                self->f98 = 0;
                                func_L01_00446748(&scratch, self, 8, 0.0f);
                                hurt_something = 1;
                            }
                        }
                    } else {
                        push = vars->velocity;
                        func_0038CE20(&push, &push, 3.0f);
                        push.w = 5627.9248f;
                        self->f98 = self->f24->f10;
                        func_L01_00446760(&scratch, self, 0x10000, func_L01_0041A4F0() != 0 ? D_L02_002EF1F0[D_001D545C] : 1.0f, &push);
                        hurt_something = 1;
                    }
                    scratch.i.f19 = 1;
                    scratch.i.f1A = self->fAA;
                    scratch.i.f18 = 0;
                    func_L01_00446978(D_L02_001EC0C0[j], &scratch);
                }
            }
        }
        if (hurt_something != 0) {
            if ((s32)D_L02_001E8058[0] != D_001A4BE0.f25C0 || D_001A4BE0.f1DC == 0) {
                func_003A52A0(2, 0, self);
            }
        }
        if ((vars->f6 == 0 && self->pos.y < 248.0f) || (ground_z = func_003C3D30(&self->pos, 0, 0, 0.5f), self->pos.z + 20.0f < ground_z)
            || self->pos.z <= 22.0f) {
            self->state = 4;
            if (vars->sound_slot != -1) {
                u8 *e = D_001A30B0 + (vars->sound_slot << 7);
                if (*(void **)(e + 0xDC) == self && e[0xD0] != 0) func_003A4F28(vars->sound_slot);
            }
            vars->sound_slot = -1;
            self->f98 = self->f24->f10;
        }
        break;
    case 4:
        old_position = self->pos;
        vars->velocity.z -= vars->gravity;
        vec_add_ab(&self->pos, &self->pos, &vars->velocity);
        self->fF0 = func_0038DAB8(self->fF0, vars->spin_speed);
        if (vars->f6 == 1) self->fF8 = 2.3561945f;
        coll_flags = self->pos.z <= 22.0f ? 0xB20 : 0;
        if (func_0038CB00(&vars->collision_delay) != 0
            && (func_003D3CB0(&old_position, &self->pos, coll_flags, self, 0) != 0
                || func_L01_003FB640(&self->pos, coll_flags, self, vars->radius) != 0)) {
            f32 flame_size;
            u8 *effect;
            func_L01_0040E790(&vars->velocity, &vars->velocity, &D_L02_001E8040[4]);
            vars->velocity.x *= 0.88f;
            vars->velocity.y *= 0.88f;
            scratch.v[0] = D_L02_001E8040[2];
            func_003C4C18(&scratch.v[0], 0.2f);
            *(u128_t *)&temp_vec = 0;
            temp_vec.z = func_003824E0(0.05f, 0.5f) * 0.020000001f;
            scratch.v[1] = temp_vec;
            flame_size = func_003824E0(0.3f, 1.0f) * 210000.0f;
            effect = func_L01_0046FB40(&scratch.v[0], &scratch.v[1], (func_00382498(35, 60) * 5 + 2) / 6, 0x128090A0,
                                   func_00382468(2) == 0 ? -1 : 1, 0x10, 0, flame_size, flame_size, 0.0f, 0);
            if (effect != 0) {
                effect[2] = D_L02_0021E0D8[23][0];
                effect[3] = 0x44;
            }
            func_003A52A0(0, 0, self);
        }
        if (vars->splashed == 0) {
            if (self->pos.z < 21.0f) {
                effect = func_L01_003016B0(&self->pos, 9, vars->f6 == 1 ? 2.5f : 2.0f, 1.1f);
                if (effect != 0) func_L01_0043B9E8(effect, 0x7F, 0x30, 0x1F);
                for (k = 0; k < 20; k++) {
                    f32 angle = func_00382538();
                    f32 dd = func_003824E0(0.0f, 0.060000002f);
                    u8 *r;
                    scratch.v[0].x = func_0038D098(angle) * dd;
                    scratch.v[0].y = func_0038D0B0(angle) * dd;
                    scratch.v[0].z = func_003824E0(0.060000002f, 0.16000001f);
                    r = func_L01_00468A68(&self->pos, &scratch.v[0], func_00382468(2), func_00382498(90, 120));
                    if (r != 0) r[2] = D_L02_0021E0D8[91][0];
                }
                vars->splashed = 1;
            }
        }
        if (func_0038CAD0(&vars->remove_timer) != 0 || self->pos.z < 17.0f || self->pos.x < 2.0f || self->pos.x > 1021.0f
            || self->pos.y < 2.0f || self->pos.y > 1021.0f || self->pos.z < 2.0f || self->pos.z > 1021.0f) {
            self->state = 5;
        }
        break;
    case 5:
        func_003C2880(self);
        break;
    }
}
/* localdecomp:end func_L02_003A0EE8 */

/* localdecomp:start func_L02_003A2320 */
typedef struct P_3A2320 {
    u8 pad0[8]; float gravity; u8 padC[0x14];
    s32 remove_timer; float radius; float spin_speed; s16 collision_delay; s16 bounces_left;
} P_3A2320;
typedef struct O_3A2320 {
    u8 pad0[0x20]; u8 f20; u8 pad21[0x13]; u16 f34; u8 pad36[0x32]; P_3A2320 *p;
} O_3A2320;
extern float func_003824E0(float a, float b);

/* Initialises a hazard still in state 0: random spin speed, radius, gravity, 50 frames without
   collision, 7 bounces, a 100-frame removal timer, then state 1. */
void func_L02_003A2320(O_3A2320 *moby) {
    P_3A2320 *pvars;
    if (moby->f20 == 0) {
        pvars = moby->p;
        pvars->spin_speed = func_003824E0(0.031415928f, 0.12566371f);
        pvars->remove_timer = 100;
        pvars->radius = 0.65f;
        pvars->collision_delay = 0x32;
        pvars->gravity = 0.00392f;
        pvars->bounces_left = 7;
        moby->f20 = 1;
        moby->f34 |= 0x808;
    }
}
/* localdecomp:end func_L02_003A2320 */

/* localdecomp:start func_L02_003A23C8 */
typedef struct V4_3A23C8 { float x, y, z, w; } __attribute__((aligned(16))) V4_3A23C8;
typedef struct P_3A23C8 {
    u8 pad0[4]; u8 variant; u8 pad5; s16 f6; float gravity; u8 padC[0x14];
    s32 remove_timer; float radius; float spin_speed; s16 collision_delay; s16 bounces_left;
} P_3A23C8;
typedef struct O_3A23C8 {
    u8 pad0[0x10]; V4_3A23C8 v; u8 f20; u8 pad21[0xB]; float f2C; u8 f30; u8 f31; s16 f32;
    u8 pad34[0x34]; P_3A23C8 *p;
} O_3A23C8;
extern O_3A23C8 *func_003C24B0(int a, int b);
extern float func_003824E0(float a, float b);
extern void func_003C7C38(O_3A23C8 *o);

/* Spawns a hazard (class 0x1976) already in state 2 at one of three fixed points. arg1 picks
   which of two sets of points and, when 1, a larger version (radius 0.98, scale x 1.5). */
void func_L02_003A23C8(int spot, int variant) {
    O_3A23C8 *moby;
    P_3A23C8 *pvars;
    V4_3A23C8 position;
    moby = func_003C24B0(0x1976, 0x80);
    if (moby != 0) {
        pvars = moby->p;
        pvars->spin_speed = func_003824E0(0.031415928f, 0.12566371f);
        pvars->remove_timer = 100;
        pvars->radius = (variant == 0) ? 0.65f : 0.98f;
        pvars->collision_delay = 0x32;
        pvars->bounces_left = 7;
        pvars->gravity = 0.00392f;
        pvars->variant = variant;
        pvars->f6 = variant;
        if (variant == 1) moby->f2C *= 1.5f;
        moby->f30 = 0xFF;
        moby->f32 = 0xFF;
        moby->f20 = 2;
        moby->f31 = 1;
        switch (spot) {
        case 0:
            if (variant == 0) { position.x = 139.304f; position.y = 288.992f; position.z = 42.556f; position.w = 0; }
            else { position.x = 225.54f; position.y = 211.71f; position.z = 54.05f; position.w = 0; }
            break;
        case 1:
            if (variant == 0) { position.x = 141.0f; position.y = 289.023f; position.z = 42.592f; position.w = 0; }
            else { position.x = 223.19f; position.y = 213.85f; position.z = 54.05f; position.w = 0; }
            break;
        case 2:
            if (variant == 0) { position.x = 142.685f; position.y = 288.919f; position.z = 42.61f; position.w = 0; }
            else { position.x = 221.01f; position.y = 215.79f; position.z = 54.05f; position.w = 0; }
            break;
        }
        moby->v = position;
        func_003C7C38(moby);
    }
}
/* localdecomp:end func_L02_003A23C8 */

/* localdecomp:start func_L02_003A2620 */
typedef struct S_3A2620 {
    u16 period;
    s16 timer;
    s16 last_spot;
    s16 variant;
    u8 pad[4];
    s32 shape_group;
} S_3A2620;
typedef struct T_3A2620 {
    u8 pad[0x20];
    u8 state;
    u8 pad2[0x47];
    S_3A2620 *p;
} T_3A2620;
extern u8 D_001A4C60[];
extern void func_L02_003A2708(void *arg0);
extern int func_L01_00456500(void *a, int b);
extern int func_0038CB00(void *a);
extern int func_00382468(int a);
extern void func_L02_003A23C8(int a, int b);

/* Update of the hazard spawner: while the hero is inside its shape group, each time its timer
   runs out it spawns a hazard at one of three points, never the same point twice running. */
void func_L02_003A2620(T_3A2620 *moby) {
    S_3A2620 *spawner;
    int spot;
    int state;
    func_L02_003A2708(moby);
    spawner = moby->p;
    state = moby->state;
    if (state != 2) {
        if (state < 3) {
            if (state == 1) {
                if (spawner->shape_group != -1) {
                    if (func_L01_00456500(D_001A4C60, spawner->shape_group) != 0) {
                        moby->state = 2;
                    }
                }
            }
        }
    } else {
        if (func_L01_00456500(D_001A4C60, spawner->shape_group) == 0) {
            moby->state = 1;
        } else if (func_0038CB00(&spawner->timer) != 0) {
            do {
                spot = func_00382468(3);
            } while (spot == spawner->last_spot);
            func_L02_003A23C8(spot, spawner->variant);
            spawner->timer = spawner->period;
            spawner->last_spot = spot;
        }
    }
}
/* localdecomp:end func_L02_003A2620 */

/* localdecomp:start func_L02_003A2708 */
/* Initialises the hazard spawner on its first frame: clears the last spawn point (-1) and moves
   to state 1. */
void func_L02_003A2708(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x20)) == 0) {
        *(s16 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 4) = -1;
        *(u8 *)((u8 *)moby + 0x20) = 1U;
    }
}
/* localdecomp:end func_L02_003A2708 */
