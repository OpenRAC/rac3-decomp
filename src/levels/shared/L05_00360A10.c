#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_00360A10 */
extern f32 func_0038CF00(void *, void *);
extern u8 D_001A4C60[];
extern u8 *D_L05_001DFC80;

/* Says which end of the platform's run the hero is nearer: 1 the start, 0 the far end (cuboid at
   pvars+0x90, or pvars+0xAC above the moby), 2 if it has neither. */
s32 func_L05_00360A10(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 side;
    if (*(s32 *)(pvars + 0x90) != -1) {
        f32 start_distance = func_0038CF00(D_001A4C60, pvars + 0x70);
        f32 end_distance = func_0038CF00(D_001A4C60, D_L05_001DFC80 + (*(s32 *)(pvars + 0x90) << 7) + 0x30);
        side = 0;
        if (!(end_distance < start_distance)) {
            side = 1;
        }
        return side;
    }
    if (*(f32 *)(pvars + 0xAC) == 0.0f) {
        return 2;
    }
    side = 0;
    if (!(fabs_asm(*(f32 *)(D_001A4C60 + 8) - (*(f32 *)(moby + 0x18) + *(f32 *)(pvars + 0xAC))) < fabs_asm(*(f32 *)(D_001A4C60 + 8) - *(f32 *)(moby + 0x18)))) {
        side = 1;
    }
    return side;
}
/* localdecomp:end func_L05_00360A10 */

/* localdecomp:start func_L05_00360AE0 */
typedef struct B_360AE0 {
    u8 pad0[0x30];
    vu0_v4 v30;
    u8 pad40[0x2c];
    u32 f6C;
    vu0_v4 start_pos;
    vu0_v4 start_rot;
    s32 end_cuboid;
    f32 travel_frames;
    f32 progress;
    s16 f9C;
    u8 starts_at_end;
    u8 one_way;
    s8 anim_at_start;
    s8 anim_leave_start;
    s8 anim_at_end;
    s8 anim_leave_end;
    u8 triggered;
    u8 rider_frames;
    u8 sound_index;
    u8 sound_looped;
    s32 sound_handle;
    f32 fAC;
    f32 fB0;
    f32 fB4;
    f32 fB8;
    f32 fBC;
    f32 last_z;
    s32 pulse_timer;
} B_360AE0;

typedef struct O_360AE0 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x13];
    u16 flags;
    u8 pad36[0xc];
    u8 f42;
    u8 f43;
    u8 pad44[4];
    s32 f48;
    u8 pad4c[0x14];
    u8 f60;
    u8 pad61[7];
    B_360AE0 *pvars;
    u8 pad6c[0xc];
    s32 f78;
    u8 pad7c[0x74];
    vu0_v4 rot;
} O_360AE0;

typedef struct G_360AE0 {
    u8 pad0[0x35C];
    O_360AE0 *f35C;
    s32 f360;
    u8 pad364[10];
    s16 f36E;
} G_360AE0;
extern G_360AE0 D_001A4BE0_360AE0;
__asm__(".extern D_001A4BE0_360AE0, 16");
typedef struct M_360AE0 {
    u8 pad0[0xD0];
    u8 fD0;
    u8 padD1[0xB];
    void *fDC;
    u8 padE0[0x20];
} M_360AE0;
extern u8 D_001A30B0[];
extern u8 D_001A4C60[];
extern u8 *D_L05_001DFC80;
extern u8 *D_L05_001DFC80_00360AE0;
__asm__(".extern D_L05_001DFC80_00360AE0, 4");

extern void func_L05_00361498(u8 *);
extern void func_L05_003615D8(u8 *);
extern void func_L05_00361718(u8 *);
extern void func_L05_00451150(void *, s32);
extern void func_L05_004512F8(void *, void *, void *, s32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3938(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038CAD0(void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_0044EAE0(void *, void *, void *, f32, f32, f32);
extern void func_L01_0044EBA0(void *, void *, void *, f32, f32, f32);
extern void func_003C4DA8(void *, void *, void *, void *);
extern void func_L01_00404808(void *, void *);

/* Update for a moving platform that travels between its start and a destination cuboid. It
   leaves when the hero rides it for 8 frames, triggers it or is nearer the other end, pauses if
   the hero is just underneath, and stays put for good after one trip if it is one-way. */
void func_L05_00360AE0(O_360AE0 *self) {
    B_360AE0 *pvars = self->pvars;
    vu0_v4 prev_pos = self->pos;
    vu0_v4 prev_rot = self->rot;
    vu0_v4 movement;
    s32 anim_ready;
    s32 hero_underneath;
    s32 hero_at_other_end;

    if (D_001A4BE0_360AE0.f35C == self && D_001A4BE0_360AE0.f360 >= 2 && D_001A4BE0_360AE0.f36E <= 0) {
        pvars->rider_frames = pvars->rider_frames + 1;
    } else if (D_001A4BE0_360AE0.f35C != self && pvars->rider_frames != 0) {
        pvars->rider_frames = pvars->rider_frames - 1;
    }
    if (pvars->rider_frames >= 9) {
        pvars->rider_frames = 8;
    }
    switch (self->state) {
    case 0:
        if (pvars->end_cuboid == -1 && pvars->anim_at_start == -1) {
            self->flags |= 2;
            func_L01_004450F0(self, 6, -1);
            return;
        }
        pvars->progress = 0.0f;
        pvars->f6C |= 1;
        pvars->start_pos = self->pos;
        pvars->start_rot = self->rot;
        func_L05_00451150(self, pvars->f9C);
        pvars->triggered = 0;
        if (pvars->starts_at_end != 0) {
            if (pvars->end_cuboid != -1) {
                *(vu0_q *)&self->pos = *(vu0_q *)(D_L05_001DFC80_00360AE0 + pvars->end_cuboid * 128 + 0x30);
                *(vu0_q *)&self->rot = *(vu0_q *)(D_L05_001DFC80 + pvars->end_cuboid * 128 + 0x70);
            }
            if (pvars->anim_at_end != -1) {
                func_003C3938(self, pvars->anim_at_end, 0);
            }
            func_L01_004450F0(self, 3, -1);
            pvars->fB0 = 0.0f;
            pvars->fB4 = 0.0f;
            pvars->fB8 = 0.0f;
            pvars->fBC = 0.0f;
        } else {
            if (pvars->anim_at_start != -1) {
                func_003C3938(self, pvars->anim_at_start, 0);
            }
            func_L01_004450F0(self, 1, -1);
        }
        pvars->last_z = self->pos.z;
        break;
    case 1:
        anim_ready = 1;
        if (self->f60 & 2) {
            if (pvars->anim_at_start != -1 && self->f43 != pvars->anim_at_start) {
                func_003C3A10(self, pvars->anim_at_start, 0, 5);
            } else {
                self->f48 = 0;
            }
        }
        if (pvars->anim_at_start != -1 && self->f42 != pvars->anim_at_start) {
            anim_ready = 0;
        }
        hero_at_other_end = func_L05_00360A10((u8 *)self) == 0;
        if (anim_ready && pvars->triggered == 0 && (func_L01_00456250(self) != 0 || hero_at_other_end || pvars->rider_frames >= 8)) {
            pvars->triggered = 1;
            if (pvars->anim_leave_start != -1 && self->f43 != pvars->anim_leave_start) {
                func_003C3A10(self, pvars->anim_leave_start, 0, 5);
            }
            func_L01_004450F0(self, 2, -1);
        } else if (func_L01_00456250(self) == 0 && pvars->rider_frames == 0) {
            pvars->triggered = 0;
        }
        func_L05_003615D8((u8 *)self);
        break;
    case 2:
        if (func_L01_004561B8(self) != 0) {
            if (pvars->sound_looped != 0) {
                pvars->sound_handle = func_003A52A0(pvars->sound_index, 4, self);
            } else {
                func_003A52A0(pvars->sound_index, 0, self);
            }
        }
        hero_underneath = 0;
        if (*(f32 *)(D_L05_001DFC80 + (pvars->end_cuboid << 7) + 0x38) <= self->pos.z) {
            if (func_0038CF38(&self->pos, D_001A4C60) < 3.5f) {
                if (*(f32 *)(D_001A4C60 + 8) < self->pos.z) {
                    if (self->pos.z < *(f32 *)(D_001A4C60 + 8) + 3.0f) {
                        hero_underneath = 1;
                    }
                }
            }
        }
        if (hero_underneath == 0) {
            /* The travel time is stored in 60 Hz frames and converted to 50 Hz here. */
            pvars->progress = pvars->progress + 1.0f / ((pvars->travel_frames * 5.0f + 2.0f) / 6.0f);
            if (pvars->progress > 1.0f) {
                pvars->progress = 1.0f;
            }
            func_L05_004512F8(self, &pvars->start_pos, &pvars->start_rot, pvars->end_cuboid, (1.0f - func_0038D098(pvars->progress * 3.14159274f)) * 0.5f);
            if (self->f60 & 2) {
                if (pvars->anim_at_end != -1 && self->f43 != pvars->anim_at_end) {
                    func_003C3A10(self, pvars->anim_at_end, 0, 5);
                } else {
                    self->f48 = 0;
                }
            }
        }
        pvars->last_z = self->pos.z;
        if (pvars->progress >= 1.0f) {
            if (pvars->sound_looped != 0) {
                if (pvars->sound_handle != -1) {
                    if (((M_360AE0 *)(D_001A30B0 + (pvars->sound_handle << 7)))->fDC == self && ((M_360AE0 *)(D_001A30B0 + (pvars->sound_handle << 7)))->fD0 != 0) {
                        func_003A4F28(pvars->sound_handle);
                    }
                }
                pvars->sound_handle = -1;
            }
            pvars->progress = 1.0f;
            if (pvars->one_way != 0) {
                func_L01_004450F0(self, 5, -1);
            } else {
                func_L01_004450F0(self, 3, -1);
            }
        }
        break;
    case 3:
        anim_ready = 1;
        if (self->f60 & 2) {
            if (pvars->anim_at_end != -1 && self->f43 != pvars->anim_at_end) {
                func_003C3A10(self, pvars->anim_at_end, 0, 5);
            } else {
                self->f48 = 0;
            }
        }
        if (pvars->anim_at_end != -1 && self->f42 != pvars->anim_at_end) {
            anim_ready = 0;
        }
        hero_at_other_end = func_L05_00360A10((u8 *)self) == 1;
        if (anim_ready && pvars->triggered == 0 && (func_L01_00456250(self) != 0 || hero_at_other_end || pvars->rider_frames >= 8)) {
            pvars->triggered = 1;
            if (pvars->anim_leave_end != -1 && self->f43 != pvars->anim_leave_end) {
                func_003C3A10(self, pvars->anim_leave_end, 0, 5);
            }
            func_L01_004450F0(self, 4, -1);
        } else if (func_L01_00456250(self) == 0 && pvars->rider_frames == 0) {
            pvars->triggered = 0;
        }
        break;
    case 4:
        if (func_L01_004561B8(self) != 0) {
            if (pvars->sound_looped != 0) {
                pvars->sound_handle = func_003A52A0(pvars->sound_index, 4, self);
            } else {
                func_003A52A0(pvars->sound_index, 0, self);
            }
        }
        hero_underneath = 0;
        if (pvars->last_z >= pvars->start_pos.z) {
            if (func_0038CF38(&self->pos, D_001A4C60) < 3.5f) {
                if (*(f32 *)(D_001A4C60 + 8) < pvars->last_z) {
                    if (pvars->last_z < *(f32 *)(D_001A4C60 + 8) + 3.0f) {
                        hero_underneath = 1;
                    }
                }
            }
        }
        if (hero_underneath == 0) {
            pvars->progress = pvars->progress - 1.0f / ((pvars->travel_frames * 5.0f + 2.0f) / 6.0f);
            if (pvars->progress < 0.0f) {
                pvars->progress = 0.0f;
            }
            func_L05_004512F8(self, &pvars->start_pos, &pvars->start_rot, pvars->end_cuboid, (1.0f - func_0038D098(pvars->progress * 3.14159274f)) * 0.5f);
            pvars->last_z = self->pos.z;
            if (self->f60 & 2) {
                if (pvars->anim_at_start != -1 && self->f43 != pvars->anim_at_start) {
                    func_003C3A10(self, pvars->anim_at_start, 0, 5);
                } else {
                    self->f48 = 0;
                }
            }
        }
        if (pvars->progress <= 0.0f) {
            if (pvars->sound_looped != 0) {
                if (pvars->sound_handle != -1) {
                    if (((M_360AE0 *)(D_001A30B0 + (pvars->sound_handle << 7)))->fDC == self && ((M_360AE0 *)(D_001A30B0 + (pvars->sound_handle << 7)))->fD0 != 0) {
                        func_003A4F28(pvars->sound_handle);
                    }
                }
                pvars->sound_handle = -1;
            }
            if (pvars->one_way != 0) {
                func_L01_004450F0(self, 5, -1);
            } else {
                func_L01_004450F0(self, 1, -1);
            }
        }
        break;
    case 5:
        self->flags |= 2;
        break;
    }
    func_L01_0044EAE0(self, &pvars->fB0, &pvars->fB4, 0.1f, 0.05f, pvars->last_z);
    func_L01_0044EBA0(self, &pvars->fB8, &pvars->fBC, 0.05f, 0.02f, 0.02f);
    if (self->state < 5) {
        vec_sub_ba(&movement, &self->pos, &prev_pos);
        func_003C4DA8(&pvars->v30, &movement, &prev_rot, &self->rot);
    }
    if (func_0038CAD0(&pvars->pulse_timer) != 0) {
        pvars->pulse_timer = 50;
    }
    self->f78 = func_0038DBD8(0x80B0B000, 0x80303000, func_0038D0B0((f32)pvars->pulse_timer * 6.2831855f / 50.0f) * 0.5f + 0.5f);
    func_L05_00361498((u8 *)self);
    func_L01_00404808(func_L05_00361718, self);
}
/* localdecomp:end func_L05_00360AE0 */

/* localdecomp:start func_L05_00361498 */
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4C18(void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern u8 *func_L05_00468EA8(void *, void *, void *, s32, s32);
extern vu0_v4 D_L05_001E2680;
__asm__(".extern D_L05_001DD8A0, 8");
extern u8 D_L05_001DD8A0[8];
__asm__(".extern D_L05_001DD8E0, 8");
extern u8 D_L05_001DD8E0[8];
__asm__(".extern D_L05_001DD8B8, 4");
extern s32 D_L05_001DD8B8;
__asm__(".extern D_L05_001DD8BC, 4");
extern f32 D_L05_001DD8BC;
__asm__(".extern D_L05_001DD8C0, 4");
extern f32 D_L05_001DD8C0;
__asm__(".extern D_L05_001DD8C4, 4");
extern f32 D_L05_001DD8C4;
__asm__(".extern D_L05_001DD8C8, 4");
extern f32 D_L05_001DD8C8;
__asm__(".extern D_L05_001DD8CC, 4");
extern f32 D_L05_001DD8CC;
__asm__(".extern D_L05_001DD8D0, 4");
extern f32 D_L05_001DD8D0;

/* Spawns a puff of particles at a fixed offset from the moby, nudged toward the camera, with
   small random velocities. */
void func_L05_00361498(u8 *moby) {
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 to_camera;
    s32 i;

    *(vu0_q *)&velocity = 0;
    func_0038D000(&pos, D_L05_001DD8E0, moby + 0xC0);
    vec_add_ba(&pos, moby + 0x10, &pos);
    vec_sub_ab(&to_camera, &D_L05_001E2680, &pos);
    func_0038CF68(&to_camera, &to_camera, D_L05_001DD8D0);
    vec_add_ab(&pos, &pos, &to_camera);
    for (i = 0; i < D_L05_001DD8B8; i++) {
        func_003C4C18(&pos, D_L05_001DD8BC);
        velocity.x = func_003824E0(D_L05_001DD8C0, D_L05_001DD8C4) * 0.020000001f;
        velocity.y = func_003824E0(D_L05_001DD8C0, D_L05_001DD8C4) * 0.020000001f;
        velocity.z = func_003824E0(D_L05_001DD8C8, D_L05_001DD8CC) * 0.020000001f;
        func_L05_00468EA8(&pos, &velocity, D_L05_001DD8A0, func_00382468(2), func_00382468(3) - 1);
    }
}
/* localdecomp:end func_L05_00361498 */

/* localdecomp:start func_L05_003615D8 */
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4C18(void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern u8 *func_L05_00468EA8(void *, void *, void *, s32, s32);
extern vu0_v4 D_L05_001E2680;
__asm__(".extern D_L05_001DD910, 8");
extern u8 D_L05_001DD910[8];
__asm__(".extern D_L05_001DD950, 8");
extern u8 D_L05_001DD950[8];
__asm__(".extern D_L05_001DD928, 4");
extern s32 D_L05_001DD928;
__asm__(".extern D_L05_001DD92C, 4");
extern f32 D_L05_001DD92C;
__asm__(".extern D_L05_001DD930, 4");
extern f32 D_L05_001DD930;
__asm__(".extern D_L05_001DD934, 4");
extern f32 D_L05_001DD934;
__asm__(".extern D_L05_001DD938, 4");
extern f32 D_L05_001DD938;
__asm__(".extern D_L05_001DD93C, 4");
extern f32 D_L05_001DD93C;
__asm__(".extern D_L05_001DD940, 4");
extern f32 D_L05_001DD940;

/* Like func_L05_00361498, with its own offset and tuning values: spawns randomly drifting
   particles at a point on the moby. */
void func_L05_003615D8(u8 *moby) {
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 to_camera;
    s32 i;

    *(vu0_q *)&velocity = 0;
    func_0038D000(&pos, D_L05_001DD950, moby + 0xC0);
    vec_add_ba(&pos, moby + 0x10, &pos);
    vec_sub_ab(&to_camera, &D_L05_001E2680, &pos);
    func_0038CF68(&to_camera, &to_camera, D_L05_001DD940);
    vec_add_ab(&pos, &pos, &to_camera);
    for (i = 0; i < D_L05_001DD928; i++) {
        func_003C4C18(&pos, D_L05_001DD92C);
        velocity.x = func_003824E0(D_L05_001DD930, D_L05_001DD934) * 0.020000001f;
        velocity.y = func_003824E0(D_L05_001DD930, D_L05_001DD934) * 0.020000001f;
        velocity.z = func_003824E0(D_L05_001DD938, D_L05_001DD93C) * 0.020000001f;
        func_L05_00468EA8(&pos, &velocity, D_L05_001DD910, func_00382468(2), func_00382468(3) - 1);
    }
}
/* localdecomp:end func_L05_003615D8 */

/* localdecomp:start func_L05_00361718 */
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003C5458(void *, s32, f32, f32);
extern vu0_v4 D_L05_001E2680;
extern u8 D_L05_001DD970[8];
__asm__(".extern D_L05_001DD970, 8");
extern f32 D_L05_001DD980;
__asm__(".extern D_L05_001DD980, 4");
extern s32 D_L05_001DD988;
__asm__(".extern D_L05_001DD988, 4");
extern s32 D_L05_001DD984;
__asm__(".extern D_L05_001DD984, 4");
extern f32 D_L05_001DD964;
__asm__(".extern D_L05_001DD964, 4");
extern f32 D_L05_001DD960;
__asm__(".extern D_L05_001DD960, 4");

/* Draw callback: draws a glow at an offset from the moby when its reversed axis at +0xE0
   (probably down) points toward the camera, brighter the more directly it does. */
void func_L05_00361718(u8 *moby) {
    vu0_v4 pos;
    vu0_v4 to_camera;
    vu0_v4 facing;
    f32 dot;
    func_0038D000(&pos, D_L05_001DD970, moby + 0xC0);
    vec_add_ba(&pos, moby + 0x10, &pos);
    vec_sub_ab(&to_camera, &D_L05_001E2680, &pos);
    func_0038CF68(&to_camera, &to_camera, 1.0f);
    func_0038CE20(&facing, moby + 0xE0, -1.0f);
    dot = func_0038CE68(&to_camera, &facing);
    if (D_L05_001DD980 < dot) {
        dot = dot * dot;
        func_003C5458(&pos, func_0038DBD8(D_L05_001DD988, D_L05_001DD984, dot), D_L05_001DD964, D_L05_001DD960);
    }
}
/* localdecomp:end func_L05_00361718 */
