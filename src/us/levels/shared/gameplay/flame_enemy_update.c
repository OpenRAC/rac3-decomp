#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_0034FC78 (src/levels/shared/L07_0034FC78.c) */
typedef struct {
    u8 pad00[0x10];
    f32 pos[4];
    u8 b20;
    u8 pad21[0x21];
    u8 b42;
    u8 b43;
    u8 pad44[0x24];
    struct FlameEnemyVars *d;
    u8 pad6C[0x29];
    u8 b95;
    u16 h96;
} FlameEnemyMoby;
typedef struct FlameEnemyVars {
    u8 pad00[0x44];
    u8 b44;
    u8 b45;
    u8 pad46[0x160 - 0x46];
    u8 a160[0xC0];
    f32 v220[4];
    u8 pad230[0x298 - 0x230];
    s32 i298;
    u8 pad29C[2];
    s16 h29E;
    s32 i2A0;
    s32 i2A4;
    u8 pad2A8[4];
    s32 i2AC;
    u8 pad2B0[0x3B4 - 0x2B0];
    s32 i3B4;
    u8 pad3B8[0x444 - 0x3B8];
    s32 i444;
    u8 pad448[4];
    s32 i44C;
    u8 pad450[4];
    s32 i454;
    s32 i458;
} FlameEnemyVars;
typedef struct {
    s32 n;
} FlameEnemyPath;
typedef struct {
    u8 pad00[0x20];
    f32 f20;
    u8 pad24[4];
    s32 i28;
    s32 i2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 i48;
} FlameEnemyCamera;
typedef struct {
    u8 pad00[0x5C];
    u8 *p5C;
} FlameEnemyTextureTable;

/* localdecomp:start func_L07_0034EFD8 */
/* `flame_enemy_update_us` (levels 07, 16). Case 3's 0x32 store goes through $a3 because sched1 issues the
   `moby_break_apart` argument moves before it: D_L07_001D66B0_0034EFD8 is an 8-byte object, so its address is
   one `la` (adjacent lui/addiu) instead of a split %hi that took an ALU slot. The trailing stub call
   names its level-07 place: the catalogue pairs the 8-byte stub copies of levels 07 and 16 the other
   way round (level 16 calls the copy it files under func_L01_00356C90). */
#include "vu0.h"


extern u8 sound_slots_base_us[];
extern s32 level_current_us;
extern FlameEnemyPath *D_L07_0021D2C0_0034EFD8[];
extern FlameEnemyCamera D_L07_001E1EC0_0034EFD8;
extern u8 D_L07_001D66B0_0034EFD8[8];
extern FlameEnemyTextureTable D_L07_0021EC98_0034EFD8;

extern void flame_enemy_upkeep_us(void *);
extern s32 moby_substate_entered(void *);
extern s32 func_0037E1D8(s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 func_003883C8(void *);
extern s32 func_00388398(void *);
extern void walker_set_path(void *, void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 func_0039FE80(s32, s32, void *);
extern void explosion_mini_spawn(f32, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_break_apart(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                              f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern void moby_killed_us(void *, s32, s32);
extern void func_003BD360(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 walker_follow_path_by_index(void *, s32);
extern void func_0039FB08(s32);
extern f32 func_00388800(void *, void *);
extern void func_003BD9A0(void *, s32, void *);
extern void func_003BDA38(void *, s32, void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_0037E250(f32, f32);
extern s32 ball_damage_pushed(void *, void *, f32, f32, s32, f32, s32, s32, s32);
extern void func_003BF6A8(void *, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 glow_shot_spawn(void *, void *, void *, s32, s32, s32, f32, f32, f32);
extern void flame_enemy_aim_update(void *);
extern void func_L01_0034F5E8_0034EFD8(void *);

void flame_enemy_update_us(FlameEnemyMoby *self) {
    FlameEnemyVars *d;
    vu0_v4 buf[4];
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    s32 flag;
    s32 id;
    s32 r;
    s32 cnt0;
    s32 cnt1;
    s32 k;
    s32 k4;
    FlameEnemyPath *p;
    u8 *e;
    u8 *q;

    d = self->d;
    flame_enemy_upkeep_us(self);
    switch (self->b95) {
    case 0:
        if (moby_substate_entered(self)) {
            d->h29E = func_0037E1D8(30);
        }
        if (d->i44C == -1) {
            flag = 1;
        } else {
            r = moby_group_count(d->i44C, -1, 1);
            flag = 1;
            if (r) flag = 0;
        }
        if (d->i2A0 == 1 && func_003883C8(&d->h29E) && flag) {
            if (d->i2AC != -1) {
                p = D_L07_0021D2C0_0034EFD8[d->i2AC];
                walker_set_path(self, p, p->n - 1, 0);
            }
            if (self->b43 != 2) {
                func_003BE4F0(self, 2, 0, 10);
            }
            moby_set_state(self, 3, 2);
        } else if (d->i2A4 != 0) {
            moby_set_state(self, 2, 1);
            d->i2A4 = 0;
            if (d->i298 < 300) {
                d->i298 = func_0037E208(0x1E0, 0x258);
            }
        }
        break;
    case 1:
        if (d->i3B4 == 1 || d->i2A0 == 1) {
            if (d->i2AC != -1) {
                p = D_L07_0021D2C0_0034EFD8[d->i2AC];
                walker_set_path(self, p, p->n - 1, 0);
            }
            moby_set_state(self, 3, 2);
        }
        break;
    case 2:
        if (d->i2A0 != 1 && d->i3B4 != 1) {
            moby_set_state(self, 2, 1);
            d->i298 = func_0037E208(0x244, 0x258);
        }
        break;
    case 3:
        r = enemy_knockback_update(self, d->a160);
        if (r & 1) {
            func_0039FE80(4, 0, self);
            explosion_mini_spawn(1.0f, self->pos, 0, 0x2D, 0x28, 0x28, 0x28, 0x2D, 1, 1, 1);
            D_L07_001E1EC0_0034EFD8.f40 = 0.1f;
            D_L07_001E1EC0_0034EFD8.i48 = 0x5A;
            D_L07_001E1EC0_0034EFD8.f20 = 0.2f;
            D_L07_001E1EC0_0034EFD8.i28 = 0x3C;
            D_L07_001E1EC0_0034EFD8.i2C = 0;
            moby_break_apart(self, 0x3FF, D_L07_001D66B0_0034EFD8, 3, 0x28, 1.5f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
            moby_killed_us(self, 0, 3);
            func_003BD360(self);
            return;
        }
        if (r & 2) {
            if (d->i2A0 == 1 || d->i3B4 == 1) {
                if (self->b43 != 2) {
                    func_003BE4F0(self, 2, 0, 10);
                }
                moby_set_state(self, 3, 2);
            } else {
                moby_set_state(self, 2, 1);
                d->i298 = func_0037E208(0x244, 0x258);
            }
        } else {
            if (moby_state_entered(self)) {
                func_0039FE80(3, 0, self);
            }
        }
        break;
    }

    switch (self->b20) {
    case 1:
    case 2:
        break;
    case 3:
        if (moby_state_entered(self)) {
            if (d->i444 == -1 || *(void **)((e = sound_slots_base_us + (d->i444 << 7)) + 0xDC) != self || e[0xD0] == 0) {
                d->i444 = func_0039FE80(2, 4, self);
            }
        }
        id = d->i2AC;
        if (id != -1 && walker_follow_path_by_index(self, id)) {
            if (d->i444 != -1) {
                e = sound_slots_base_us + (d->i444 << 7);
                if (*(void **)(e + 0xDC) == self && e[0xD0] != 0) {
                    func_0039FB08(d->i444);
                }
            }
            d->i444 = -1;
            moby_set_state(self, 4, -1);
            p = D_L07_0021D2C0_0034EFD8[d->i2AC];
            walker_set_path(self, p, 0, p->n - 1);
        }
        if (func_00388800(self->pos, d->v220) < 12.0f) {
            d->i458 = 0;
            if (self->b43 != 2) {
                func_003BE4F0(self, 2, 0, 10);
            }
            func_003BD9A0(self, 3, buf);
            v50 = buf[1];
            v60 = buf[3];
            func_00388830(&v70, &v50, -0.85f);
            func_00388830(&v80, &v50, -2.6f);
            func_00388830(&v90, &v50, -5.0f);
            func_00388830(&vA0, &v50, -7.5f);
            vec_add_ba(&v70, &v70, &v60);
            vec_add_ba(&v80, &v80, &v60);
            vec_add_ba(&v90, &v90, &v60);
            vec_add_ab(&vA0, &vA0, &v60);
            v70.z -= 0.1f;
            v80.z -= 0.1f;
            func_00388830(&vB0, &buf[1], -(func_0037E250(15.0f, 25.0f) * 0.016666668f));
            ball_damage_pushed(self, &v70, 0.5f, (f32)d->b44, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v80, 0.75f, (f32)d->b44, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v90, 1.25f, (f32)d->b44, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &vA0, 1.25f, (f32)d->b44, 1, 1.0f, 0, 1, 0);
            for (cnt0 = 0; cnt0 < 3; cnt0++) {
                func_003BF6A8(&v60, 0.1f);
                func_003BF6A8(&vB0, 0.02f);
                particle_spawn_flame(&v60, &vB0, 0x19, 0x808080, 0x1E, 0x7F, 0x20, 0,
                                  func_0037E250(0.4f, 0.6f) * 210000.0f,
                                  func_0037E250(1.0f, 1.5f) * 210000.0f,
                                  rand_range_signed(0.0f, 0.002f));
            }
            for (k = 0; k < 3; k++) {
                func_003BF6A8(&v60, 0.1f);
                func_003BF6A8(&vB0, 0.02f);
                q = particle_spawn_flame(&v60, &vB0, 0x19, 0x800000, 0x1E, 0x7F, 0x60, 0,
                                      func_0037E250(0.4f, 0.6f) * 210000.0f,
                                      func_0037E250(1.0f, 1.5f) * 210000.0f,
                                      rand_range_signed(0.0f, 0.002f));
                if (q != 0) {
                    q[2] = *D_L07_0021EC98_0034EFD8.p5C;
                }
            }
        } else {
            if (d->i444 != -1) {
                e = sound_slots_base_us + (d->i444 << 7);
                if (*(void **)(e + 0xDC) == self && e[0xD0] != 0) {
                    func_0039FB08(d->i444);
                }
            }
            d->i444 = -1;
            if (func_00388398(&d->i454)) {
                if (self->b43 != 1) {
                    func_003BE4F0(self, 1, 0, 10);
                }
            } else {
                if (self->b43 != 0) {
                    func_003BE4F0(self, 0, 0, 10);
                }
            }
            if (anim_frame_reached_us(self, 0.5f) && self->b42 == 1) {
                func_003BDA38(self, 4, buf);
                vec_sub_ba(&buf[1], d->v220, &buf[0]);
                func_00388830(&buf[1], &buf[1], 0.7500000596f);
                func_0039FE80(5, 0, self);
                glow_shot_spawn(self, &buf[0], &buf[1], 1, 0xB4, 0, (f32)d->b45, 2.0f, 0.0f);
                d->i454 = 0x2D;
                if (level_current_us == 7) {
                    d->i458++;
                    if (d->i458 >= 10) {
                        d->i458 = 0x5A;
                    } else {
                        d->i458 = 0x2D;
                    }
                }
            }
        }
        break;
    case 4:
        if (moby_state_entered(self)) {
            if (d->i444 == -1 || *(void **)((e = sound_slots_base_us + (d->i444 << 7)) + 0xDC) != self || e[0xD0] == 0) {
                d->i444 = func_0039FE80(2, 4, self);
            }
        }
        id = d->i2AC;
        if (id != -1 && walker_follow_path_by_index(self, id)) {
            p = D_L07_0021D2C0_0034EFD8[d->i2AC];
            walker_set_path(self, p, p->n - 1, 0);
            if (d->i444 != -1) {
                e = sound_slots_base_us + (d->i444 << 7);
                if (*(void **)(e + 0xDC) == self && e[0xD0] != 0) {
                    func_0039FB08(d->i444);
                }
            }
            d->i444 = -1;
            moby_set_state(self, 3, -1);
        }
        if (func_00388800(self->pos, d->v220) < 7.0f) {
            if (self->b43 != 2) {
                func_003BE4F0(self, 2, 0, 10);
            }
            func_003BD9A0(self, 3, buf);
            v50 = buf[1];
            v60 = buf[3];
            func_00388830(&v70, &v50, -0.85f);
            func_00388830(&v80, &v50, -2.6f);
            func_00388830(&v90, &v50, -5.0f);
            func_00388830(&vA0, &v50, -7.5f);
            vec_add_ba(&v70, &v70, &v60);
            vec_add_ba(&v80, &v80, &v60);
            vec_add_ba(&v90, &v90, &v60);
            vec_add_ab(&vA0, &vA0, &v60);
            v70.z -= 0.1f;
            v80.z -= 0.1f;
            func_00388830(&vB0, &buf[1], -(func_0037E250(15.0f, 25.0f) * 0.016666668f));
            ball_damage_pushed(self, &v70, 0.5f, (f32)d->b44, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v80, 0.75f, (f32)d->b44, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &v90, 1.25f, (f32)d->b44, 1, 1.0f, 0, 1, 0);
            ball_damage_pushed(self, &vA0, 1.25f, (f32)d->b44, 1, 1.0f, 0, 1, 0);
            for (cnt1 = 0; cnt1 < 3; cnt1++) {
                func_003BF6A8(&v60, 0.1f);
                func_003BF6A8(&vB0, 0.02f);
                particle_spawn_flame(&v60, &vB0, 0x19, 0x808080, 0x1E, 0x7F, 0x20, 0,
                                  func_0037E250(0.4f, 0.6f) * 210000.0f,
                                  func_0037E250(1.0f, 1.5f) * 210000.0f,
                                  rand_range_signed(0.0f, 0.002f));
            }
            for (k4 = 0; k4 < 3; k4++) {
                func_003BF6A8(&v60, 0.1f);
                func_003BF6A8(&vB0, 0.02f);
                q = particle_spawn_flame(&v60, &vB0, 0x19, 0x800000, 0x1E, 0x7F, 0x60, 0,
                                      func_0037E250(0.4f, 0.6f) * 210000.0f,
                                      func_0037E250(1.0f, 1.5f) * 210000.0f,
                                      rand_range_signed(0.0f, 0.002f));
                if (q != 0) {
                    q[2] = *D_L07_0021EC98_0034EFD8.p5C;
                }
            }
        } else {
            if (d->i444 != -1) {
                e = sound_slots_base_us + (d->i444 << 7);
                if (*(void **)(e + 0xDC) == self && e[0xD0] != 0) {
                    func_0039FB08(d->i444);
                }
            }
            d->i444 = -1;
            if (func_00388398(&d->i454)) {
                if (self->b43 != 1) {
                    func_003BE4F0(self, 1, 0, 10);
                }
            } else {
                if (self->b43 != 0) {
                    func_003BE4F0(self, 0, 0, 10);
                }
            }
            if (anim_frame_reached_us(self, 0.5f) && self->b42 == 1) {
                func_003BDA38(self, 4, buf);
                vec_sub_ba(&buf[1], d->v220, &buf[0]);
                func_00388830(&buf[1], &buf[1], 0.7500000596f);
                func_0039FE80(5, 0, self);
                glow_shot_spawn(self, &buf[0], &buf[1], 1, 0xB4, 0, (f32)d->b45, 2.0f, 0.0f);
                d->i454 = 0x2D;
            }
        }
        break;
    case 5:
        id = d->i2AC;
        if (id != -1) {
            walker_follow_path_by_index(self, id);
        }
        if (self->h96 > 0xB4) {
            if (self->b43 != 2) {
                func_003BE4F0(self, 2, 0, 10);
            }
            moby_set_state(self, 3, -1);
        }
        break;
    }
    flame_enemy_aim_update(self);
    func_L01_0034F5E8_0034EFD8(self);
}
/* localdecomp:end func_L07_0034EFD8 */
