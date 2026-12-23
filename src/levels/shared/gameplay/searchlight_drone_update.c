#include "common.h"

/* localdecomp:start func_L19_003AAEA0 */
#include "vu0.h"

typedef struct M_003AAEA0 {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 p21[0x21];
    u8 b42;
    u8 b43;
    u8 p44[0x1C];
    u8 b60;
    u8 p61[7];
    void *w68;
    u8 p6C[0x29];
    u8 b95;
    u8 p96[0x14];
    s16 hAA;
} M_003AAEA0;

typedef struct {
    u8 p0[0xA4];
    f32 fA4;
    u8 pA8[0x188];
    M_003AAEA0 *target;
    s16 target_found;
    u8 p236[0xA];
    s32 lights_on;
    s32 path_index;
    f32 f248;
    s32 shot_pending;
    f32 f250;
    f32 f254;
    f32 hover_height;
    u8 p25C[8];
    s32 end_point;
    s32 path_point;
    f32 path_speed;
    s32 fire_timer;
    s32 glow_on;
    s32 sound_slot;
    s32 cooldown;
    u8 p280[8];
    f32 ground_z;
    u8 p28C[4];
    u8 x290[0x20];
    u8 x2B0[4];
} V_003AAEA0;

typedef struct {
    s32 n;
    s32 pad[3];
    vu0_v4 pt[1];
} P_003AAEA0;

extern u8 D_001A30B0[];
extern P_003AAEA0 *D_L19_0021D500[];
extern s32 D_L19_001DE564;
extern s32 D_L19_001DE560;
extern f32 D_L19_001DE558;
__asm__(".extern D_L19_001DE564, 4");
__asm__(".extern D_L19_001DE560, 4");
__asm__(".extern D_L19_001DE558, 4");

extern s32 func_L01_0044C108(void *);
extern s32 func_L19_003AB7D0();
extern void func_003C2880(void *);
extern s32 func_L01_004561E0(void *);
extern s32 func_L01_004561B8(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern void func_0038D750(void *, s32, f32);
extern u8 *func_00382348(void *);
extern void func_L01_0045A748(void *, void *);
extern f32 func_0038CED8(void *);
extern void func_003C41A0(f32 *, f32, f32 *, f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0045AA30(void *, void *);
extern f32 func_0038D160(f32, f32);
extern s32 func_L01_0045BD10(void *, f32);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_0045A898(void *, void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_0038CAD0(void *);
extern f32 func_L01_004395E0(void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CE20(void *, void *, f32);
extern char *func_L19_003B8260(s32, void *, void *, s32, s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00404808(void *, void *);
extern void func_L19_003ABBD8(void *);
extern void func_L19_003ABAE8(void *);

/* Update of a hovering searchlight enemy. It patrols a path or returns to its starting point,
   deploys when it has a target, keeps its distance to it and fires pairs of shots from joints 6
   and 7, then retracts. It also holds its hover height above the ground and queues its effects. */
void func_L19_003AAEA0(M_003AAEA0 *moby) {
    V_003AAEA0 *pvars;
    vu0_v4 goal;
    vu0_v4 move;
    vu0_v4 mtx[4];
    vu0_v4 shot_velocity;
    f32 speed;
    u8 *sound;
    s32 sound_slot;

    if (func_L01_0044C108(&moby->pos) == 0) {
        return;
    }
    pvars = moby->w68;
    if (func_L19_003AB7D0(moby) != 0) {
        func_003C2880(moby);
        return;
    }
    /* The sub-state is the alert level (1 watching, 2 engaged); the state further down is what
       it is doing. */
    switch (moby->b95) {
    case 1:
        if (func_L01_004561E0(moby) != 0) {
            if (moby->b43 != 0) {
                func_003C3A10(moby, 0, 0, 5);
            }
            sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                sound = D_001A30B0 + (sound_slot << 7);
                if (*(void **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    func_003A4F28(sound_slot);
                }
            }
            pvars->sound_slot = -1;
        }
        {
            s32 h2 = pvars->sound_slot;
            u8 *e2;
            if (h2 == -1 || (e2 = D_001A30B0 + (h2 << 7), *(void **)(e2 + 0xDC) != moby) || e2[0xD0] == 0) {
                pvars->sound_slot = func_003A52A0(0, 4, moby);
            }
        }
        if (pvars->cooldown > 0) {
            pvars->target_found = 0;
            pvars->target = 0;
        }
        if (pvars->target_found == 1) {
            pvars->cooldown = 500;
            func_L01_004450F0(moby, 3, 2);
        }
        func_L01_00448890(&pvars->f254, 1.5707964f, &pvars->f250, 0.00062831858f, 0.00062831858f, 0.031415928f, 0);
        func_0038D750(pvars->x2B0, 1, pvars->f254);
        break;
    case 2:
        if (func_L01_004561E0(moby) != 0) {
            sound_slot = pvars->sound_slot;
            if (sound_slot != -1) {
                sound = D_001A30B0 + (sound_slot << 7);
                if (*(void **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    func_003A4F28(sound_slot);
                }
            }
            pvars->sound_slot = -1;
        }
        {
            s32 h2 = pvars->sound_slot;
            u8 *e2;
            if (h2 == -1 || (e2 = D_001A30B0 + (h2 << 7), *(void **)(e2 + 0xDC) != moby) || e2[0xD0] == 0) {
                pvars->sound_slot = func_003A52A0(2, 4, moby);
            }
        }
        if (pvars->target != 0) {
            u8 *p = func_00382348(pvars->target);
            if (p != 0) {
                p[0x31] = 0xFF;
            }
        }
        if (pvars->target_found == 0 || pvars->cooldown == 0) {
            pvars->cooldown = 500;
            func_L01_004450F0(moby, 4, 1);
        }
        break;
    case 3:
        break;
    }

    switch (moby->b20) {
    case 1:
        func_L01_004561B8(moby);
        if (pvars->path_index >= 0) {
            func_L01_004450F0(moby, 2, -1);
        } else {
            func_L01_0045A748(moby, pvars->x290);
        }
        break;
    case 2: {
        P_003AAEA0 *spline = D_L19_0021D500[pvars->path_index];
        s32 direction = (pvars->end_point < pvars->path_point) ? -1 : 1;
        s32 next_point = pvars->path_point + direction;
        f32 distance_left;
        goal = *(spline->pt + next_point);
        vec_sub_ba(&move, &goal, &moby->pos);
        distance_left = func_0038CED8(&move);
        speed = 0.0f;
        func_003C41A0(&speed, distance_left, &pvars->path_speed, 0.0024f, 0.0024f, 0.060000002f);
        func_0038CF68(&move, &move, speed);
        func_L01_0045AA30(moby, &move);
        func_L01_0045BD10(moby, func_0038D160(move.x, move.y));
        vec_sub_ba(&move, &moby->pos, &goal);
        if (distance_left < speed || func_0038CED8(&move) < pvars->fA4) {
            pvars->path_point = next_point;
            if ((direction > 0 && next_point >= spline->n - 1) || (direction < 0 && next_point <= 0)) {
                speed = 0.0f;
                pvars->end_point = (direction > 0) ? 0 : spline->n - 1;
            }
        }
        break;
    }
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            pvars->glow_on = 1;
            if (moby->b43 != 1) {
                func_003C3A10(moby, 1, 0, 5);
            }
        } else if (moby->b60 & 2) {
            pvars->lights_on = 1;
            func_L01_004450F0(moby, 5, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            pvars->glow_on = 0;
            if (moby->b43 != 5) {
                func_003C3A10(moby, 5, 0, 5);
            }
        } else if (moby->b60 & 2) {
            pvars->lights_on = 0;
            func_L01_004450F0(moby, 1, 1);
        }
        break;
    case 5:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->b43 != 2) {
                func_003C3A10(moby, 2, 0, 5);
            }
            pvars->fire_timer = D_L19_001DE564;
        }
        if (func_0038CF38(&moby->pos, &pvars->target->pos) > 8.0f) {
            func_L01_004450F0(moby, 6, -1);
        }
        func_L01_0045A898(moby, &moby->pos, func_0038D160(pvars->target->pos.x - moby->pos.x, pvars->target->pos.y - moby->pos.y));
        func_003C2F58(moby, 0, &goal);
        {
            f32 d = func_0038CF38(&goal, &pvars->target->pos);
            f32 ang = -func_0038D160(d, pvars->target->pos.z - goal.z);
            func_L01_00448890(&pvars->f254, ang, &pvars->f250, 0.00062831858f, 0.00062831858f, 0.031415928f, 0);
        }
        func_0038D750(pvars->x2B0, 1, pvars->f254);
        if (func_0038CAD0(&pvars->fire_timer) != 0) {
            func_003C3A10(moby, 3, 0, 5);
            pvars->shot_pending = 1;
            pvars->fire_timer = D_L19_001DE564;
        }
        if (pvars->shot_pending != 0 && func_L01_004395E0(moby) > (f32)D_L19_001DE560) {
            s32 i;
            pvars->shot_pending = 0;
            /* One shot from each of two joints; the kind of shot depends on the target's class. */
            for (i = 6; i < 8; i++) {
                s32 t;
                s32 k;
                func_003C2EC0(moby, i, mtx);
                vec_sub_ba(&goal, &pvars->target->pos, &moby->pos);
                func_0038CE20(&goal, &goal, 1.1f);
                vec_add_ba(&move, &moby->pos, &goal);
                move.z += 0.3f;
                vec_sub_ab(&shot_velocity, &move, &mtx[3]);
                func_0038CF68(&shot_velocity, &shot_velocity, D_L19_001DE558);
                t = pvars->target->hAA;
                k = 0;
                if (t == 0x57) {
                    k = 1;
                }
                if (t == 0x1AA0) {
                    k = 2;
                }
                if (t == 0x1BD3) {
                    k = 2;
                }
                func_L19_003B8260((s32)moby, &mtx[3], &shot_velocity, (s32)pvars->target, 100, k);
            }
        }
        if (moby->b42 == 3 && (moby->b60 & 2) && moby->b43 != 2) {
            func_003C3A10(moby, 2, 0, 5);
        }
        break;
    case 6:
        func_L01_0045A748(moby, &pvars->target->pos);
        if (func_0038CF38(&moby->pos, &pvars->target->pos) < 8.0f) {
            func_L01_004450F0(moby, 5, -1);
        }
        break;
    case 7:
        break;
    }

    goal = moby->pos;
    func_003C41A0(&goal.z, pvars->ground_z + pvars->hover_height + func_003824E0(-0.1f, 0.1f), &pvars->f248, 0.0016000001f, 0.0016000001f, 0.040000003f);
    vec_sub_ab(&move, &goal, &moby->pos);
    func_L01_0045AA30(moby, &move);
    func_L01_00404808(func_L19_003ABBD8, moby);
    func_L19_003ABAE8(moby);
}
/* localdecomp:end func_L19_003AAEA0 */
