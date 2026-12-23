#include "common.h"

typedef int Quad_3B4FB0 __attribute__((mode(TI)));
typedef struct Vars_3B4FB0 {
    s32 w0;
    f32 f4;
    s32 w8;
    s32 wC;
    s32 w10;
    s32 w14;
    s32 w18;
} Vars_3B4FB0;
typedef struct Rec_3B4FB0 {
    u8 pad0[0x10];
    f32 e10[4];
    f32 e20[4];
    Quad_3B4FB0 pos;
    u8 pad40[0x40];
} Rec_3B4FB0;

/* localdecomp:start func_L11_003B4870 */
#include "vu0.h"

typedef struct Vars_3B4870 {
    s32 cuboid_index;
    f32 alpha;
    s32 charge_frames;
    s32 triggered;
    f32 angle;
    s32 sound_slot;
    s32 charge_time;
    u8 rgb[4];
    s32 pad20;
    s32 off_group;
    s32 on_group;
} Vars_3B4870;

typedef struct Snd_3B4870 {
    u8 pad0[0xD0];
    u8 active;
    u8 padD1[0xB];
    u8 *owner;
} Snd_3B4870;

extern u8 D_L11_001E15C0[];
extern u8 *D_L11_001DEF00;
__asm__(".extern D_L11_001DEF00, 16");
extern u8 D_001A4C60[];
extern u8 D_001A30B0[];
extern void func_L11_003B4FB0(void *);
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_L01_004561B8(void *);
extern void func_003A4F28(s32);
extern s32 func_L01_00456250(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_00456500(void *, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L03_003A51E0_003B4870(vu0_v4 *, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void func_L01_004048D0_003B4870(void *, void *);
extern void func_L03_003A5388_003B4870(void *);

/* Update of an effect volume tied to a cuboid that cycles between charging (state 3), active
   (state 2) and off (state 1), driven by its own timer, its trigger flag and two optional shape
   groups the hero can enter. It spawns sparkle particles that fade with the hero's distance and
   facing, and plays the matching sounds. */
void func_L11_003B4870(u8 *moby) {
    Vars_3B4870 *pvars = *(Vars_3B4870 **)(moby + 0x68);
    s32 charge_colour;
    s32 active_colour;
    f32 intensity;
    s32 particle_count;
    vu0_v4 pos;
    vu0_v4 tgt;
    vu0_v4 vel;
    vu0_v4 r;

    active_colour = 0x80000000 | (pvars->rgb[2] << 16) | (pvars->rgb[1] << 8) | pvars->rgb[0];
    charge_colour = 0x60000000 | ((pvars->rgb[2] + 32) << 16) | ((pvars->rgb[1] + 32) << 8) | (pvars->rgb[0] + 32);
    if (moby[0x20] == 0) {
        func_L11_003B4FB0(moby);
    }
    if (moby[0x95] == 0) {
        return;
    }
    intensity = 0.0f;
    if (moby[0x20] != 1) {
        f32 dist;
        vec_sub_ab(&pos, moby + 0x10, D_L11_001E15C0 + 0x140);
        dist = func_L01_0040E548(moby + 0x10, D_001A4C60);
        if (dist < 2304.0f) {
            u8 *hero = D_L11_001E15C0;
            if (*(f32 *)(hero + 0x160) * pos.x + *(f32 *)(hero + 0x164) * pos.y > 0.0f) {
                intensity = 1.0f - (dist - 576.0f) / 1728.0f;
                /* MAX(MIN(fade, 1), 0), expanded */
                intensity = ((intensity > 1.0f ? 1.0f : intensity) < 0.0f) ? 0.0f : (intensity > 1.0f ? 1.0f : intensity);
            }
        }
    }
    switch (moby[0x20]) {
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            s32 h = pvars->sound_slot;
            if (h >= 0 && ((Snd_3B4870 *)(D_001A30B0 + h * 128))->owner == moby) {
                func_003A4F28(h);
            }
            pvars->sound_slot = -1;
        }
        if (pvars->charge_time == -1) {
            return;
        }
        pvars->alpha = (pvars->alpha - 0.1f < 0.0f) ? 0.0f : pvars->alpha - 0.1f; /* MAX(alpha - 0.1, 0) */
        pvars->charge_frames = 0;
        if (pvars->triggered == 0 || func_L01_00456250(moby) == 0) {
            func_L01_004450F0(moby, 3, -1);
        }
        if (pvars->off_group != -1 && func_L01_00456500(D_001A4C60, pvars->off_group) != 0) {
            pvars->triggered = 0;
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 2:
        func_L01_004561B8(moby);
        {
            s32 h = pvars->sound_slot;
            if (h == -1 || ((Snd_3B4870 *)(D_001A30B0 + h * 128))->owner != moby) {
                pvars->sound_slot = func_003A52A0(1, 4, moby);
            }
        }
        pvars->alpha = (pvars->alpha + 0.05f > 1.0f) ? 1.0f : pvars->alpha + 0.05f; /* MIN(alpha + 0.05, 1) */
        pvars->charge_frames = pvars->charge_time;
        if (pvars->triggered > 0 || func_L01_00456250(moby) > 0) {
            func_L01_004450F0(moby, 1, -1);
        }
        if (pvars->on_group != -1 && func_L01_00456500(D_001A4C60, pvars->on_group) != 0) {
            pvars->triggered = 1;
            func_L01_004450F0(moby, 1, -1);
        }
        particle_count = (s32)(intensity * 10.0f);
        {
            s32 i;
            for (i = 0; i < particle_count; i++) {
                f32 s;
                func_L03_003A51E0_003B4870(&pos, pvars->cuboid_index);
                *(vu0_q *)&tgt = *(vu0_q *)(D_L11_001DEF00 + pvars->cuboid_index * 128 + 0x30);
                vec_sub_ab(&r, &tgt, &pos);
                vel = r;
                s = func_003824E0(0.0f, 0.2f);
                func_0038CE20(&vel, &vel, s * func_003824E0(0.0f, 0.1f));
                s = func_003824E0(0.5f, 1.0f);
                func_L01_0046B458(&pos, 0x28, 0.1f, s, active_colour, 0, func_00382498(-10, 10), &vel, 0.0f, 0);
            }
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            s32 h = pvars->sound_slot;
            if (h >= 0) {
                if (h != -1) {
                    Snd_3B4870 *e = (Snd_3B4870 *)(D_001A30B0 + h * 128);
                    if (e->owner == moby && e->active != 0) {
                        func_003A4F28(h);
                    }
                }
                pvars->sound_slot = -1;
            }
            pvars->sound_slot = func_003A52A0(0, 0, moby);
        }
        pvars->alpha = 0.0f;
        pvars->charge_frames++;
        if (pvars->charge_frames >= pvars->charge_time) {
            pvars->sound_slot = -1;
            func_L01_004450F0(moby, 2, -1);
        }
        if (pvars->triggered > 0 || func_L01_00456250(moby) > 0) {
            s32 h = pvars->sound_slot;
            if (h >= 0) {
                if (h != -1) {
                    Snd_3B4870 *e = (Snd_3B4870 *)(D_001A30B0 + h * 128);
                    if (e->owner == moby && e->active != 0) {
                        func_003A4F28(h);
                    }
                }
                pvars->sound_slot = -1;
            }
            func_L01_004450F0(moby, 1, -1);
        }
        particle_count = (s32)(intensity * ((f32)(pvars->charge_frames * 10) * 0.5f / (pvars->charge_time != 0 ? (f32)pvars->charge_time : 3.0f)));
        {
            s32 i;
            for (i = 0; i < particle_count; i++) {
                s32 life;
                f32 s;
                func_L03_003A51E0_003B4870(&pos, pvars->cuboid_index);
                qzero(&tgt);
                life = func_00382498(20, 30);
                s = func_003824E0(0.3f, 0.8f);
                func_L01_0046B458(&pos, life, 0.08f, s, charge_colour, 0, func_00382498(-6, 6), &tgt, 0.0f, 0);
            }
        }
        break;
    }
    pvars->angle += 0.05235988f;
    if (pvars->angle >= 3.1415927f) {
        pvars->angle -= 6.2831855f;
    }
    if (pvars->alpha > 0.0f) {
        func_L01_004048D0_003B4870(func_L03_003A5388_003B4870, moby);
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    } else {
        *(s32 *)(moby + 0x98) = 0;
    }
}
/* localdecomp:end func_L11_003B4870 */
