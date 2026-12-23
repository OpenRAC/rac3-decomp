#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_003041A0 */
typedef struct {
    u8 p0[1];
    u8 b1;
    u8 p2[0x6A];
    f32 f6C;
    u8 p70[0x80];
} RecF0_003041A0;
typedef struct {
    vu0_v4 v;
    u8 p10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 p1C[4];
    s32 w20;
} Hit_003041A0;
typedef struct {
    u8 p0[0x30];
    s32 w30;
    u8 p34[0xC];
} Ent40A_003041A0;
typedef struct {
    u8 p0[0x38];
    s32 curve_slot;
    u8 p3C[4];
} Ent40B_003041A0;
typedef struct {
    u8 p0[0x514];
    s32 active;
    u8 p518[0x530 - 0x518];
} Ent530_003041A0;
typedef struct {
    u8 p0[0x80];
} Row80_003041A0;
typedef struct {
    vu0_q q0;
    vu0_q q10;
    u8 p20[0x14];
    s32 entity_slot;
    s32 sound_slot;
    s32 next_point;
    s32 ring_full;
    s32 point_count;
    s32 newest_point;
    u8 p4C[4];
    f32 strength;
    s32 strength_rate;
    f32 scroll_1;
    f32 scroll_2;
    s32 frames_held;
    s32 w64;
    s32 sound_cooldown;
} V_003041A0;
typedef struct {
    u8 p0[0xBD8];
    s32 wBD8;
    u8 pBDC[0x1210 - 0xBDC];
    s32 w1210;
    u8 p1214[0x1224 - 0x1214];
    s32 w1224;
    u8 p1228[0x1430 - 0x1228];
    u8 *target;
    u8 p1434[0x25C0 - 0x1434];
    u8 *moby;
    s32 w25C4;
    u8 p25C8[0x25ED - 0x25C8];
    u8 b25ED;
    u8 p25EE[0x28BC - 0x25EE];
    s32 w28BC;
} G_003041A0;
typedef struct {
    u8 p0[0x1A0];
    s32 buttons_held;
    s32 buttons_pressed;
} H_003041A0;
extern u8 D_001425C0[];
extern u8 D_00142A60[];
extern RecF0_003041A0 D_L01_002C5600[];
extern G_003041A0 D_001A4BE0;
extern Row80_003041A0 D_001A30B0[];
extern H_003041A0 *D_001D52FC;
extern s32 D_L01_001D673C;
extern s32 D_L01_001D6694;
extern u8 *D_L01_001EEA80[];
extern Ent40A_003041A0 *D_L01_001DC5C0;
extern Ent40B_003041A0 *D_L01_001DC5C4;
extern Ent530_003041A0 *D_L01_001DC5C8;
__asm__(".extern D_L01_001DC5C0, 4");
__asm__(".extern D_L01_001DC5C4, 4");
__asm__(".extern D_L01_001DC5C8, 4");
extern s32 func_0038CAD0(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern s32 func_L01_004572B0(void *, s32, void *);
extern u8 *func_L01_00457480(s32, s32);
extern s32 func_L01_00304A58(s32);
extern void func_L01_004C8668(s32);
extern void func_L01_004482A0(void *, void *, f32, f32, f32, f32);
extern void func_L01_005118D0(s32, s32);
extern s32 func_L01_005119E0(s32);
extern s32 func_L01_004AA710(void *, s32);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_00446978(void *, void *);
extern void func_L01_005003D0(s32, s32);
extern void func_L01_00457588(void *, void *, void *, f32);
extern void func_L01_003057A0(void *, void *, void *, s32);
extern void func_L01_00304C48(void *);
extern void func_L01_00304AA0(void *);
extern void func_L01_003068B8(void *);
extern void func_L01_00404A10_003041A0(void *, void *);
extern void func_L01_00305AB8(void *);

/* Update of the Lava Gun: while the fire button is held and there is ammo, the stream's strength
   springs up, ammo drains, a damage ball acts at the nozzle and a stream point is added each
   frame, aimed along the barrel or at the lock-on target. It also sets up the stream and pool
   arrays on its first frame and registers the draw callback. */
void func_L01_003041A0(u8 *moby) {
    vu0_v4 velocity;
    vu0_v4 direction;
    Hit_003041A0 hit;
    s32 out;
    s32 j;
    s32 hit_count;
    u8 *matrix;
    V_003041A0 *pvars;
    Ent40B_003041A0 *point;
    u8 *row;
    s32 i;
    s32 can_fire;
    s32 sound_slot;

    i = 0;
    pvars = *(V_003041A0 **)(moby + 0x68);
    func_0038CAD0(&pvars->sound_cooldown);
    if ((D_L01_002C5600 + D_001425C0[0x11])->b1 >= 2) {
        D_00142A60[0x11] |= 0x20;
    }
    if (D_001A4BE0.w1224 == 3) {
        if (D_L01_001DC5C4 != 0) {
            for (; i < 0x23; i++) {
                point = &D_L01_001DC5C4[i];
                if (point->curve_slot >= 0) {
                    func_L01_004C8668(point->curve_slot);
                    point->curve_slot = -1;
                }
            }
        }
    }
    if (moby[0x20] == 0) {
        pvars->entity_slot = func_L01_004572B0(moby, 0, &out);
        D_L01_001DC5C8 = (Ent530_003041A0 *)func_L01_00457480(*(s16 *)(moby + 0xAA), pvars->entity_slot);
        D_L01_001DC5C0 = (Ent40A_003041A0 *)func_L01_00304A58((s32)D_L01_001DC5C8 + 0x33E0);
        D_L01_001DC5C4 = (Ent40B_003041A0 *)func_L01_00304A58((s32)D_L01_001DC5C0 + 0x1F40);
        for (i = 0; i < 0x7D; i++) {
            D_L01_001DC5C0[i].w30 = 1;
        }
        for (i = 0; i < 10; i++) {
            D_L01_001DC5C8[i].active = 0;
        }
        for (i = 0; i < 0x23; i++) {
            D_L01_001DC5C4[i].curve_slot = -1;
        }
        pvars->next_point = 0;
        pvars->newest_point = 0;
        pvars->ring_full = 0;
        pvars->point_count = 0;
        pvars->strength_rate = 0;
        pvars->strength = 0;
        pvars->scroll_1 = 0;
        pvars->scroll_2 = 0;
        pvars->frames_held = 0;
        pvars->w64 = 0;
        moby[0x20] = 1;
        pvars->sound_slot = -1;
    }
    if (D_001A4BE0.w1224 == 3) {
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            row = (u8 *)&D_001A30B0[sound_slot];
            if (*(u8 **)(row + 0xDC) == moby && row[0xD0] != 0) {
                func_003A4F28(sound_slot);
            }
        }
        pvars->sound_slot = -1;
        return;
    }
    func_003C2F58(moby, 0, pvars);
    can_fire = 1;
    if (D_001A4BE0.w25C4 == 0x1D) {
        if (func_0038CAD0(&D_001A4BE0.w28BC) == 0) {
            can_fire = 0;
        }
    } else {
        D_001A4BE0.w28BC = 0x21;
    }
    if ((D_001D52FC->buttons_held & D_001A4BE0.w1210) != 0 && can_fire != 0 && func_L01_005119E0(-1) != 0 &&
        D_001A4BE0.b25ED == 0) {
        func_L01_004482A0(&pvars->strength, &pvars->strength_rate, 10.0f, 0.009000001f, 0.0024f, 12.0f);
        if (pvars->frames_held % 10 == 0) {
            func_L01_005118D0(-1, 1);
        }
        pvars->frames_held = pvars->frames_held + 1;
        if (func_L01_004AA710(moby, pvars->sound_slot) == 0) {
            pvars->sound_slot = func_003A52A0(0, 4, moby);
        }
        hit_count = func_003D4D00(pvars, 0x10, moby, 0, 0.5f);
        if (hit_count != 0 && pvars->sound_cooldown == 0) {
            if ((D_L01_002C5600 + D_001425C0[0x11])->b1 >= 4) {
                pvars->sound_cooldown = 7;
                func_L01_004AAC98(1, 0, moby, 0xC59);
            } else {
                pvars->sound_cooldown = 7;
                func_L01_004AAC98(1, 0, moby, 0x5C9);
            }
        }
        matrix = moby + 0xC0;
        for (j = 0; j < hit_count; j++) {
            if (D_L01_001EEA80[j] != D_001A4BE0.moby) {
                vec_sub_ab(&direction, D_L01_001EEA80[j] + 0x10, moby + 0x10);
                func_0038CF68(&direction, &direction, 1.0f);
                func_0038CF68(&hit, &hit, 1.0f);
                if ((D_L01_002C5600 + D_001425C0[0x11])->b1 >= 4) {
                    func_L01_00446760(&hit, moby, 0x11010000, (D_L01_002C5600 + D_001425C0[0x11])->f6C, &direction);
                } else {
                    func_L01_00446760(&hit, moby, 0x01110000, (D_L01_002C5600 + D_001425C0[0x11])->f6C, &direction);
                }
                hit.v = *(vu0_v4 *)&direction;
                hit.v.w = 5627.925f;
                hit.w20 = 1;
                hit.b18 = 9;
                hit.b19 = 1;
                hit.h1A = *(u16 *)(D_L01_001EEA80[j] + 0xAA);
                func_L01_00446978(D_L01_001EEA80[j], &hit);
                if (pvars->sound_cooldown == 0) {
                    if ((D_L01_002C5600 + D_001425C0[0x11])->b1 >= 4) {
                        pvars->sound_cooldown = 7;
                        func_L01_004AAC98(1, 0, moby, 0xC59);
                    } else {
                        pvars->sound_cooldown = 7;
                        func_L01_004AAC98(1, 0, moby, 0x5C9);
                    }
                }
            }
        }
    } else {
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            row = (u8 *)&D_001A30B0[sound_slot];
            if (*(u8 **)(row + 0xDC) == moby && row[0xD0] != 0) {
                func_003A4F28(sound_slot);
            }
        }
        pvars->sound_slot = -1;
        if ((D_001D52FC->buttons_pressed & D_001A4BE0.w1210) != 0 && func_L01_005119E0(-1) == 0 && D_001A4BE0.b25ED == 0) {
            func_003A52A0(2, 0, moby);
        }
        matrix = moby + 0xC0;
        func_L01_004482A0(&pvars->strength, &pvars->strength_rate, 0.0f, 0.072000004f, 0.012f, 0.15f);
        pvars->frames_held = 0;
    }
    if (D_001A4BE0.w25C4 == 1) {
        func_L01_005003D0(0x1D, 1);
    }
    func_003C2F58(moby, 0, pvars);
    qzero(&velocity);
    velocity.y = -1.0f;
    func_0038D000(&velocity, &velocity, matrix);
    velocity.z = velocity.z + 0.02f;
    func_0038CF68(&velocity, &velocity, pvars->strength * 0.05f);
    if (D_001A4BE0.target != 0) {
        D_001A4BE0.wBD8 = (s32)D_001A4BE0.target;
        func_L01_00457588(D_001A4BE0.target, pvars, &velocity, pvars->strength * 0.05f);
        if (D_L01_001D673C != 0) {
            func_0038CE20(&direction, moby + 0xE0, 0.02f);
            vec_add_ab(&velocity, &velocity, &direction);
        } else {
            velocity.z = velocity.z + 0.02f;
        }
    }
    pvars->q10 = pvars->q0;
    if (D_001A4BE0.w25C4 != 0) {
        func_0038D890(&velocity, &velocity, D_001A4BE0.moby + 0xD0, -0.09817477f);
    }
    if (pvars->strength != 0.0f) {
        func_L01_003057A0(moby, pvars, &velocity, 0x21);
    }
    pvars->scroll_1 = pvars->scroll_1 - 0.1f;
    if (pvars->scroll_1 <= -8.0f) {
        pvars->scroll_1 = pvars->scroll_1 + 8.0f;
    }
    pvars->scroll_2 = pvars->scroll_2 - 0.025f;
    if (pvars->scroll_2 <= -8.0f) {
        pvars->scroll_2 = pvars->scroll_2 + 8.0f;
    }
    if (pvars->strength != 0.0f) {
        func_L01_00304C48(moby);
        func_L01_00304AA0(moby);
    } else {
        pvars->point_count = 0;
        pvars->next_point = 0;
        pvars->newest_point = 0;
        pvars->ring_full = 0;
    }
    func_L01_003068B8(moby);
    if (D_L01_001D6694 != 2 && moby[0x31] != 0) {
        func_L01_00404A10_003041A0(func_L01_00305AB8, moby);
    }
}
/* localdecomp:end func_L01_003041A0 */
