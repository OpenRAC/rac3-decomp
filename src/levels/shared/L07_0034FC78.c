#include "common.h"

typedef struct {
    u8 pad00[0x10];
    f32 pos[4];
    u8 state;
    u8 pad21[0x21];
    u8 b42;
    u8 anim_seq;
    u8 pad44[0x24];
    struct Data_0034FC78 *d;
    u8 pad6C[0x29];
    u8 substate;
    u16 state_frames;
} Self_0034FC78;
typedef struct Data_0034FC78 {
    u8 pad00[0x44];
    u8 stream_damage;
    u8 shot_damage;
    u8 pad46[0x160 - 0x46];
    u8 a160[0xC0];
    f32 target_pos[4];
    u8 pad230[0x298 - 0x230];
    s32 i298;
    u8 pad29C[2];
    s16 h29E;
    s32 i2A0;
    s32 i2A4;
    u8 pad2A8[4];
    s32 path_index;
    u8 pad2B0[0x3B4 - 0x2B0];
    s32 i3B4;
    u8 pad3B8[0x444 - 0x3B8];
    s32 sound_slot;
    u8 pad448[4];
    s32 i44C;
    u8 pad450[4];
    s32 shot_cooldown;
    s32 i458;
} Data_0034FC78;
typedef struct {
    u8 pad00[0xD0];
    u8 bD0;
    u8 padD1[0xB];
    void *fDC;
    u8 padE0[0x20];
} Ent_0034FC78;
typedef struct {
    s32 n;
} Node_0034FC78;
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
} Cfg_0034FC78;
typedef struct {
    u8 pad00[0x5C];
    u8 *p5C;
} Tab_0034FC78;

/* localdecomp:start func_L07_0034FC78 */
/* func_L07_0034FC78 (levels 07, 16). Case 3's 0x32 store goes through $a3 because sched1 issues the
   func_L01_00452310 argument moves before it: D_L07_001D66B0 is an 8-byte object, so its address is
   one `la` (adjacent lui/addiu) instead of a split %hi that took an ALU slot. The trailing stub call
   names its level-07 place: the catalogue pairs the 8-byte stub copies of levels 07 and 16 the other
   way round (level 16 calls the copy it files under func_L01_00356C90). */
#include "vu0.h"


extern u8 D_1A30B0[];
extern s32 D_001D545C;
extern Node_0034FC78 *D_L07_0021D2C0[];
extern Cfg_0034FC78 D_L07_001E1EC0;
extern u8 D_L07_001D66B0[8];
extern Tab_0034FC78 D_L07_0021EC98;

extern void func_L07_00350DD8(void *);
extern s32 func_L01_004561E0(void *);
extern s32 func_00382468(s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern s32 func_0038CB00(void *);
extern s32 func_0038CAD0(void *);
extern void func_L01_0045C150(void *, void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_00382498(s32, s32);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L07_0034AC60(f32, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00452310(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2,
                              f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern void func_L01_004443E8(void *, s32, s32);
extern void func_003C2880(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_0045BDE8(void *, s32);
extern void func_003A4F28(s32);
extern f32 func_0038CF38(void *, void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_L01_00446780(void *, void *, f32, f32, s32, f32, s32, s32, s32);
extern void func_003C4C18(void *, f32);
extern f32 func_L01_00443A18(f32, f32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_L07_003E3C90(void *, void *, void *, s32, s32, s32, f32, f32, f32);
extern void func_L07_00351240(void *);
extern void func_L07_00351568(void *);

/* Update of the class 0x161E enemy (probably): patrols and chases along its path, sprays a
   damaging stream of particles when its target is close, otherwise lobs shots, and reacts to
   hits and death. */
void func_L07_0034FC78(Self_0034FC78 *self) {
    Data_0034FC78 *vars;
    vu0_v4 joint_matrix[4];
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    vu0_v4 vA0;
    vu0_v4 vB0;
    s32 group_clear;
    s32 path_index;
    s32 r;
    s32 cnt0;
    s32 cnt1;
    s32 k;
    s32 k4;
    Node_0034FC78 *path;
    u8 *sound_slot;
    u8 *particle;

    vars = self->d;
    func_L07_00350DD8(self);
    switch (self->substate) {
    case 0:
        if (func_L01_004561E0(self)) {
            vars->h29E = func_00382468(30);
        }
        if (vars->i44C == -1) {
            group_clear = 1;
        } else {
            r = func_L01_00445AD0(vars->i44C, -1, 1);
            group_clear = 1;
            if (r) group_clear = 0;
        }
        if (vars->i2A0 == 1 && func_0038CB00(&vars->h29E) && group_clear) {
            if (vars->path_index != -1) {
                path = D_L07_0021D2C0[vars->path_index];
                func_L01_0045C150(self, path, path->n - 1, 0);
            }
            if (self->anim_seq != 2) {
                func_003C3A10(self, 2, 0, 8);
            }
            func_L01_004450F0(self, 3, 2);
        } else if (vars->i2A4 != 0) {
            func_L01_004450F0(self, 2, 1);
            vars->i2A4 = 0;
            if (vars->i298 < 250) {
                vars->i298 = (func_00382498(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (vars->i3B4 == 1 || vars->i2A0 == 1) {
            if (vars->path_index != -1) {
                path = D_L07_0021D2C0[vars->path_index];
                func_L01_0045C150(self, path, path->n - 1, 0);
            }
            func_L01_004450F0(self, 3, 2);
        }
        break;
    case 2:
        if (vars->i2A0 != 1 && vars->i3B4 != 1) {
            func_L01_004450F0(self, 2, 1);
            vars->i298 = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3:
        r = func_L01_00454370(self, vars->a160);
        if (r & 1) {
            func_003A52A0(4, 0, self);
            func_L07_0034AC60(1.0f, self->pos, 0, 0x2D, 0x28, 0x28, 0x28, 0x2D, 1, 1, 1);
            D_L07_001E1EC0.f40 = 0.1f;
            D_L07_001E1EC0.i48 = 0x4B;
            D_L07_001E1EC0.f20 = 0.2f;
            D_L07_001E1EC0.i28 = 0x32;
            D_L07_001E1EC0.i2C = 0;
            func_L01_00452310(self, 0x3FF, D_L07_001D66B0, 3, 0x28, 1.5f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
            func_L01_004443E8(self, 0, 3);
            func_003C2880(self);
            return;
        }
        if (r & 2) {
            if (vars->i2A0 == 1 || vars->i3B4 == 1) {
                if (self->anim_seq != 2) {
                    func_003C3A10(self, 2, 0, 8);
                }
                func_L01_004450F0(self, 3, 2);
            } else {
                func_L01_004450F0(self, 2, 1);
                vars->i298 = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
            }
        } else {
            if (func_L01_004561B8(self)) {
                func_003A52A0(3, 0, self);
            }
        }
        break;
    }

    switch (self->state) {
    case 1:
    case 2:
        break;
    case 3:
        if (func_L01_004561B8(self)) {
            if (vars->sound_slot == -1 || *(void **)((sound_slot = D_1A30B0 + (vars->sound_slot << 7)) + 0xDC) != self || sound_slot[0xD0] == 0) {
                vars->sound_slot = func_003A52A0(2, 4, self);
            }
        }
        path_index = vars->path_index;
        if (path_index != -1 && func_L01_0045BDE8(self, path_index)) {
            if (vars->sound_slot != -1) {
                sound_slot = D_1A30B0 + (vars->sound_slot << 7);
                if (*(void **)(sound_slot + 0xDC) == self && sound_slot[0xD0] != 0) {
                    func_003A4F28(vars->sound_slot);
                }
            }
            vars->sound_slot = -1;
            func_L01_004450F0(self, 4, -1);
            path = D_L07_0021D2C0[vars->path_index];
            func_L01_0045C150(self, path, 0, path->n - 1);
        }
        if (func_0038CF38(self->pos, vars->target_pos) < 12.0f) {
            vars->i458 = 0;
            if (self->anim_seq != 2) {
                func_003C3A10(self, 2, 0, 8);
            }
            func_003C2EC0(self, 3, joint_matrix);
            v50 = joint_matrix[1];
            v60 = joint_matrix[3];
            func_0038CF68(&v70, &v50, -0.85f);
            func_0038CF68(&v80, &v50, -2.6f);
            func_0038CF68(&v90, &v50, -5.0f);
            func_0038CF68(&vA0, &v50, -7.5f);
            vec_add_ba(&v70, &v70, &v60);
            vec_add_ba(&v80, &v80, &v60);
            vec_add_ba(&v90, &v90, &v60);
            vec_add_ab(&vA0, &vA0, &v60);
            v70.z -= 0.1f;
            v80.z -= 0.1f;
            func_0038CF68(&vB0, &joint_matrix[1], -(func_003824E0(15.0f, 25.0f) * 0.0200000007f));
            func_L01_00446780(self, &v70, 0.5f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            func_L01_00446780(self, &v80, 0.75f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            func_L01_00446780(self, &v90, 1.25f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            func_L01_00446780(self, &vA0, 1.25f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            for (cnt0 = 0; cnt0 < 3; cnt0++) {
                func_003C4C18(&v60, 0.1f);
                func_003C4C18(&vB0, 0.02f);
                func_L01_0046FB40(&v60, &vB0, 0x15, 0x808080, 0x1E, 0x7F, 0x20, 0,
                                  func_003824E0(0.4f, 0.6f) * 210000.0f,
                                  func_003824E0(1.0f, 1.5f) * 210000.0f,
                                  func_L01_00443A18(0.0f, 0.002f));
            }
            for (k = 0; k < 3; k++) {
                func_003C4C18(&v60, 0.1f);
                func_003C4C18(&vB0, 0.02f);
                particle = func_L01_0046FB40(&v60, &vB0, 0x15, 0x800000, 0x1E, 0x7F, 0x60, 0,
                                      func_003824E0(0.4f, 0.6f) * 210000.0f,
                                      func_003824E0(1.0f, 1.5f) * 210000.0f,
                                      func_L01_00443A18(0.0f, 0.002f));
                if (particle != 0) {
                    particle[2] = *D_L07_0021EC98.p5C;
                }
            }
        } else {
            if (vars->sound_slot != -1) {
                sound_slot = D_1A30B0 + (vars->sound_slot << 7);
                if (*(void **)(sound_slot + 0xDC) == self && sound_slot[0xD0] != 0) {
                    func_003A4F28(vars->sound_slot);
                }
            }
            vars->sound_slot = -1;
            if (func_0038CAD0(&vars->shot_cooldown)) {
                if (self->anim_seq != 1) {
                    func_003C3A10(self, 1, 0, 8);
                }
            } else {
                if (self->anim_seq != 0) {
                    func_003C3A10(self, 0, 0, 8);
                }
            }
            if (func_L01_0044E1B8(self, 0.5f) && self->b42 == 1) {
                func_003C2F58(self, 4, joint_matrix);
                vec_sub_ba(&joint_matrix[1], vars->target_pos, &joint_matrix[0]);
                func_0038CF68(&joint_matrix[1], &joint_matrix[1], 0.90000004f);
                func_003A52A0(5, 0, self);
                func_L07_003E3C90(self, &joint_matrix[0], &joint_matrix[1], 1, 0x96, 0, (f32)vars->shot_damage, 2.0f, 0.0f);
                vars->shot_cooldown = 0x25;
                if (D_001D545C == 7) {
                    vars->i458++;
                    if (vars->i458 >= 10) {
                        vars->i458 = 0x4B;
                    } else {
                        vars->i458 = 0x25;
                    }
                }
            }
        }
        break;
    case 4:
        if (func_L01_004561B8(self)) {
            if (vars->sound_slot == -1 || *(void **)((sound_slot = D_1A30B0 + (vars->sound_slot << 7)) + 0xDC) != self || sound_slot[0xD0] == 0) {
                vars->sound_slot = func_003A52A0(2, 4, self);
            }
        }
        path_index = vars->path_index;
        if (path_index != -1 && func_L01_0045BDE8(self, path_index)) {
            path = D_L07_0021D2C0[vars->path_index];
            func_L01_0045C150(self, path, path->n - 1, 0);
            if (vars->sound_slot != -1) {
                sound_slot = D_1A30B0 + (vars->sound_slot << 7);
                if (*(void **)(sound_slot + 0xDC) == self && sound_slot[0xD0] != 0) {
                    func_003A4F28(vars->sound_slot);
                }
            }
            vars->sound_slot = -1;
            func_L01_004450F0(self, 3, -1);
        }
        if (func_0038CF38(self->pos, vars->target_pos) < 7.0f) {
            if (self->anim_seq != 2) {
                func_003C3A10(self, 2, 0, 8);
            }
            func_003C2EC0(self, 3, joint_matrix);
            v50 = joint_matrix[1];
            v60 = joint_matrix[3];
            func_0038CF68(&v70, &v50, -0.85f);
            func_0038CF68(&v80, &v50, -2.6f);
            func_0038CF68(&v90, &v50, -5.0f);
            func_0038CF68(&vA0, &v50, -7.5f);
            vec_add_ba(&v70, &v70, &v60);
            vec_add_ba(&v80, &v80, &v60);
            vec_add_ba(&v90, &v90, &v60);
            vec_add_ab(&vA0, &vA0, &v60);
            v70.z -= 0.1f;
            v80.z -= 0.1f;
            func_0038CF68(&vB0, &joint_matrix[1], -(func_003824E0(15.0f, 25.0f) * 0.0200000007f));
            func_L01_00446780(self, &v70, 0.5f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            func_L01_00446780(self, &v80, 0.75f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            func_L01_00446780(self, &v90, 1.25f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            func_L01_00446780(self, &vA0, 1.25f, (f32)vars->stream_damage, 1, 1.0f, 0, 1, 0);
            for (cnt1 = 0; cnt1 < 3; cnt1++) {
                func_003C4C18(&v60, 0.1f);
                func_003C4C18(&vB0, 0.02f);
                func_L01_0046FB40(&v60, &vB0, 0x15, 0x808080, 0x1E, 0x7F, 0x20, 0,
                                  func_003824E0(0.4f, 0.6f) * 210000.0f,
                                  func_003824E0(1.0f, 1.5f) * 210000.0f,
                                  func_L01_00443A18(0.0f, 0.002f));
            }
            for (k4 = 0; k4 < 3; k4++) {
                func_003C4C18(&v60, 0.1f);
                func_003C4C18(&vB0, 0.02f);
                particle = func_L01_0046FB40(&v60, &vB0, 0x15, 0x800000, 0x1E, 0x7F, 0x60, 0,
                                      func_003824E0(0.4f, 0.6f) * 210000.0f,
                                      func_003824E0(1.0f, 1.5f) * 210000.0f,
                                      func_L01_00443A18(0.0f, 0.002f));
                if (particle != 0) {
                    particle[2] = *D_L07_0021EC98.p5C;
                }
            }
        } else {
            if (vars->sound_slot != -1) {
                sound_slot = D_1A30B0 + (vars->sound_slot << 7);
                if (*(void **)(sound_slot + 0xDC) == self && sound_slot[0xD0] != 0) {
                    func_003A4F28(vars->sound_slot);
                }
            }
            vars->sound_slot = -1;
            if (func_0038CAD0(&vars->shot_cooldown)) {
                if (self->anim_seq != 1) {
                    func_003C3A10(self, 1, 0, 8);
                }
            } else {
                if (self->anim_seq != 0) {
                    func_003C3A10(self, 0, 0, 8);
                }
            }
            if (func_L01_0044E1B8(self, 0.5f) && self->b42 == 1) {
                func_003C2F58(self, 4, joint_matrix);
                vec_sub_ba(&joint_matrix[1], vars->target_pos, &joint_matrix[0]);
                func_0038CF68(&joint_matrix[1], &joint_matrix[1], 0.90000004f);
                func_003A52A0(5, 0, self);
                func_L07_003E3C90(self, &joint_matrix[0], &joint_matrix[1], 1, 0x96, 0, (f32)vars->shot_damage, 2.0f, 0.0f);
                vars->shot_cooldown = 0x25;
            }
        }
        break;
    case 5:
        path_index = vars->path_index;
        if (path_index != -1) {
            func_L01_0045BDE8(self, path_index);
        }
        if (self->state_frames > 0xB4) {
            if (self->anim_seq != 2) {
                func_003C3A10(self, 2, 0, 8);
            }
            func_L01_004450F0(self, 3, -1);
        }
        break;
    }
    func_L07_00351240(self);
    func_L07_00351568(self);
}
/* localdecomp:end func_L07_0034FC78 */

/* localdecomp:start func_L07_00350DD8 */
/* from rac2-decomp's func_L16_0040CD88 (store order) */
typedef int u128_00350DD8 __attribute__((mode(TI)));

extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L07_00351148(void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_L07_00351498(void *);
extern s32 func_L01_00456C98(void *, s32, f32, f32, void *, s32, s32, s32, s32, f32, s32, s32, s32);

/* Common per-frame work of this enemy: sets up its pvars on the first frame, probes the ground
   when near the camera, removes it once killed, alerts its group when hit and searches for
   targets. */
void func_L07_00350DD8(void *self) {
    u8 *moby = self;
    u8 *vars;
    f32 speed;

    vars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        speed = *(f32 *)(vars + 0x440);
        *(s32 *)(vars + 0x74) = 0;
        *(s32 *)(vars + 0x9C) = 0;
        vars[0x170] = 6;
        vars[0x1A8] = 3;
        *(f32 *)(vars + 0x19C) = 0.15f;
        *(f32 *)(vars + 0x70) = 1.868f;
        *(f32 *)(vars + 0x190) = 0.5f;
        *(f32 *)(vars + 0x194) = 0.5f;
        *(f32 *)(vars + 0x78) = 0.5f;
        *(f32 *)(vars + 0x7C) = 0.5f;
        *(f32 *)(vars + 0x80) = 3.1415927f;
        *(f32 *)(vars + 0xA0) = 0.5235988f;
        func_L01_0045BD78(moby, (speed + speed) * 0.00040000002f, speed * 0.020000001f, 0.00062831858f, 0.041887905f);
        *(s32 *)(vars + 0xA8) |= 2;
        if (*(s16 *)(vars + 0x34) == 0) {
            *(s16 *)(vars + 0x34) = 1;
            *(f32 *)(vars + 0x30) = 1.0f;
        }
        vars[0x3F] = 0;
        vars[0x3E] = 1;
        vars[0x64] = 0;
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.3f;
        vars[0x58] = 0x12;
        vars[0x5A] = 0x10;
        *(f32 *)(vars + 0x3B8) = *(f32 *)(moby + 0x18);
        *(u128_00350DD8 *)(vars + 0x260) = *(u128_00350DD8 *)(moby + 0x10);
        *(u128_00350DD8 *)(vars + 0x270) = *(u128_00350DD8 *)(moby + 0xF0);
        if (D_001D545C != 0x10) {
            func_L07_00351148(moby);
        } else {
            func_L01_004450F0(moby, 1, 0);
        }
    }
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(&D_L07_001E1EC0, moby + 0x10) < 1024.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x1E;
        }
    }
    if (vars[0x3E] == 2) {
        func_003A52A0(4, 0, moby);
        func_L01_004443E8(moby, 0, 3);
        func_003C2880(moby);
        return;
    }
    if (func_L01_00452FB0(moby, vars + 0x160, 0, 0, 0) != 0) {
        func_L07_00351498(moby);
    }
    *(s32 *)(vars + 0x2A0) = func_L01_00456C98(moby, *(s32 *)(vars + 0x290), *(f32 *)(vars + 0x294), 10.0f, 0, 0, 0, 0, 1, 1.0f, 0, 0, 0);
    *(s32 *)(vars + 0x3B4) = func_L01_00456C98(moby, *(s32 *)(vars + 0x3B0), 0.0f, 10.0f, 0, 0, 0, 0, 1, 1.0f, 0, 0, 0);
    *(f32 *)(moby + 0x18) = *(f32 *)(vars + 0x3B8);
}
/* localdecomp:end func_L07_00350DD8 */
