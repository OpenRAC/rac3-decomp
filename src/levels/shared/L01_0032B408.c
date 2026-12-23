#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0032B408 */
typedef struct {
    vu0_v4 start; vu0_v4 pos; vu0_v4 vel; void *target; void *ignore; s32 ignore_count; f32 radius; f32 bounce_keep; f32 f44;
    s32 w48; s32 w4C; s32 w50; s32 material; s32 w58; f32 f5C;
} Desc_0032B408;
typedef struct { s32 w0; s32 w4; } W2_0032B408;
extern s32 D_L01_001DCE4C;
__asm__(".extern D_L01_001DCE4C, 4");
extern f32 D_L01_001DCE30;
__asm__(".extern D_L01_001DCE30, 4");
extern f32 D_L01_001DCE38;
__asm__(".extern D_L01_001DCE38, 4");
extern s32 D_L01_001E1090;
__asm__(".extern D_L01_001E1090, 4");
extern s32 D_L01_001E1098;
extern u8 *D_L01_001DAFEC;
extern s32 D_001A71A4[];
extern vu0_v4 D_001A4C60;
typedef struct { u8 pad[0x100]; s32 w100[0x40]; } W100_0032B408;
extern W100_0032B408 D_L01_00276E60_0032B408;
extern u8 *D_L01_00278350[];
typedef struct { f32 x, y, z; } V3_0032B408;
extern V3_0032B408 D_L01_002784E0[];
extern void func_L01_004C7D98(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D810(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_L01_004C8688(s32, void *, s32);
extern void func_L01_004C7D40_0032B408(void *, f32, void *);
extern s32 func_L01_004C7E70(void *, s32);
extern s32 func_L01_004CB2D8(void);
extern void func_L01_004CAB30(void *, void *);
extern s32 func_L01_004CB018(s32);
extern void func_L01_004C67A0(void *, s32, u32, f32, f32, f32, f32);
extern void *func_L01_003016B0(void *, s32, f32, f32);
extern s32 func_L01_004CADE8(void *, void *);
extern void func_L01_0032CA80(void);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00444F38(void *, s32, s32, s32, s32);
extern void func_L01_004C8668(s32);
extern void func_0038D5B0(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern f32 func_L01_004395E0(void *);
extern void func_L01_0032BF70(u8 *);
extern void func_L01_0032C220(u8 *);
extern void func_L01_0032C390(u8 *);
extern s32 func_L01_004C85C8(void *, s32, f32, f32, f32);
extern void func_L01_0032BCB0(u8 *);
extern void func_L01_0032BDD8(u8 *);
extern void func_L01_0044BB30(void *, void *, s32, f32, f32);
extern void func_L01_004C81A8(s32);
extern s32 func_L01_004C80F8(void *, s32);
extern void func_L01_004CAE60(void *, s32);
extern void func_003C2880(void *);
extern void func_L01_0032C5D0(void *);
extern s32 func_L01_0040E050(void *);
extern s32 func_0038CAD0(void *);
extern void func_L01_0032CB38(void *);
extern void func_L01_0032BE90(u8 *);
extern void func_L01_0032BEF0(u8 *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_0032E2B0(u8 *);
extern void func_L01_0032CF48();
extern void func_L01_00404A10(void *, void *);
extern void func_0038D000(void *, void *, void *);

/* Copies x, y and z of a vector into a three-float slot. */
static __inline__ void set_v3_0032B408(V3_0032B408 *dst, vu0_v4 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Loads a three-float slot into a vector with w set to 0. */
static __inline__ void get_v3_0032B408(vu0_v4 *dst, V3_0032B408 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = 0.0f;
}

/* Update of the Miniturret turret. State 1 flies the thrown turret until it lands (7 sinks in
   liquid, 8 destroys it); 2 deploys, 3 looks for a target, 4 aims and fires, 5 folds up, 6 waits
   to be one of the active turrets, 8 blows it up and 9 removes it once no shots are left in
   flight. */
void func_L01_0032B408(u8 *moby) {
    vu0_v4 old_position;
    W2_0032B408 ignored_classes;
    vu0_v4 gravity_up;
    vu0_v4 barrel_axis;
    vu0_v4 tilt_quat;
    vu0_v4 tilt_axis;
    vu0_v4 tilt_matrix[3];
    Desc_0032B408 sweep;
    vu0_v4 platform_offset;
    vu0_v4 platform_inverse[4];
    u8 *vars;
    s32 sweep_result;
    s32 n;
    f32 half_angle;
    u8 *hit;
    s32 class_id;
    f32 half;
    s32 one;
    s32 two;
    u8 *pos;
    s32 surface_class;

    vars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
        /* Each turret takes the next of 100 slots that remember the moving platform it stands
           on. */
        n = D_L01_001DCE4C;
        *(s32 *)(vars + 0x6C) = n;
        D_L01_001DCE4C = (n + 1) % 100;
        *(s32 *)(moby + 0x98) = 0;
    case 1:
        pos = moby + 0x10;
        func_L01_004C7D98(pos, &gravity_up);
        half = 0.5f;
        func_0038CF68(&barrel_axis, moby + 0xE0, 1.0f);
        one = 1;
        func_0038CE90(&tilt_axis, &barrel_axis, &gravity_up);
        two = 2;
        half_angle = func_0038CE68(&barrel_axis, &gravity_up) * half;
        func_0038CE20(&tilt_quat, &tilt_axis, func_0038D0B0(half_angle));
        tilt_quat.w = func_0038D098(half_angle);
        func_0038D810(&tilt_quat, tilt_matrix);
        func_0038D5F0(moby + 0xC0, tilt_matrix, moby + 0xC0);
        old_position = *(vu0_v4 *)(moby + 0x10);
        vec_add_ab(moby + 0x10, moby + 0x10, vars);
        func_L01_004C8688(*(s8 *)(vars + 0x4F), vars, 0);
        func_L01_004C7D40_0032B408(pos, D_L01_001DCE30 * 0.00040000002f, vars);
        ignored_classes.w0 = 0;
        ignored_classes.w4 = 0xC5A;
        sweep.start = old_position;
        sweep.pos = *(vu0_v4 *)(moby + 0x10);
        sweep.vel = *(vu0_v4 *)vars;
        sweep.target = moby;
        sweep.ignore = &ignored_classes;
        sweep.ignore_count = two;
        sweep.radius = 0.1f;
        sweep.bounce_keep = D_L01_001DCE38;
        sweep.f44 = 0.5555556f;
        sweep.w48 = 0;
        sweep.w4C = 0;
        sweep.w58 = one;
        sweep.w50 = one;
        sweep.f5C = 0.074f;
        sweep_result = func_L01_004C7E70(&sweep, -1);
        *(vu0_v4 *)(moby + 0x10) = sweep.pos;
        *(vu0_v4 *)vars = sweep.vel;
        if (func_L01_004CB2D8()) {
            func_L01_004CAB30(pos, pos);
        }
        if (sweep_result == two) {
            if (sweep.target != 0) {
                class_id = *(s16 *)((u8 *)sweep.target + 0xAA);
                if (class_id == 0xCB || class_id == 0x1366 || class_id == 0x1367) {
                    goto bounce;
                }
            }
            qzero(vars);
            hit = (u8 *)sweep.target;
            *(u8 **)(vars + 0x70) = hit;
            if (hit != 0) {
                *(f32 *)(vars + 0x74) = *(f32 *)(hit + 0x10);
                *(f32 *)(vars + 0x78) = *(f32 *)(hit + 0x14);
                *(f32 *)(vars + 0x7C) = *(f32 *)(hit + 0x18);
            }
            surface_class = func_L01_004CB018(sweep.material);
            if (surface_class == sweep_result) {
                *(f32 *)(vars + 8) = -0.030000001f;
                moby[0x20] = 7;
                if (sweep.material == 0) {
                    u8 *splash_ring;
                    func_L01_004C67A0((void *)D_L01_001E1090, D_L01_001E1098, 1, *(f32 *)(moby + 0x10), *(f32 *)(moby + 0x14), half, -0.35f);
                    splash_ring = func_L01_003016B0(pos, 3, 2.0f, 1.025f);
                    if (splash_ring != 0) {
                        splash_ring[0x23] = 0x70;
                    }
                }
            } else if (surface_class == one) {
                moby[0x20] = 8;
            } else {
                vars[0x4E] = func_L01_004CADE8(&D_L01_00276E60_0032B408, moby);
                func_L01_0032CA80();
                if (D_L01_00276E60_0032B408.w100[(s8)vars[0x4E]] != 0) {
                    moby[0x20] = sweep_result;
                    func_003A52A0(1, 0, moby);
                    func_L01_00444F38(moby, 1, 0, 0, 0);
                } else {
                    moby[0x20] = 6;
                }
            }
            func_L01_004C8668(*(s8 *)(vars + 0x4F));
            D_L01_00278350[*(s32 *)(vars + 0x6C)] = D_L01_001DAFEC;
            if (D_L01_001DAFEC != 0) {
                vec_sub_ab(&platform_offset, moby + 0x10, D_L01_001DAFEC + 0x10);
                func_0038D5B0(platform_inverse, D_L01_00278350[*(s32 *)(vars + 0x6C)] + 0xC0);
                func_0038D028(&platform_offset, &platform_offset, platform_inverse);
                set_v3_0032B408(&D_L01_002784E0[*(s32 *)(vars + 0x6C)], &platform_offset);
            }
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
        break;
    bounce:
        func_0038CE20(vars, vars, 1.1f);
        break;
    case 2:
        if (6.0f <= func_L01_004395E0(moby)) {
            func_L01_00444F38(moby, 2, 0, 0, 0);
            moby[0x20] = 3;
        }
        break;
    case 3:
        func_L01_0032BF70(moby);
        goto tail34;
    case 4:
        func_L01_0032C220(moby);
        func_L01_0032C390(moby);
    tail34:
        hit = *(u8 **)(vars + 0x70);
        if (hit != 0) {
            if (hit[0x20] == 0xFE) {
                goto reset;
            }
            if (hit[0x20] == 0xFD) {
            reset:
                *(s32 *)(moby + 0x98) = 0;
                vars[0x4F] = func_L01_004C85C8(moby, 0, 1.0f, 1.0f, 1.0f);
                moby[0x20] = 1;
                *(s32 *)(vars + 0x70) = 0;
            }
        }
        break;
    case 5:
        if (func_L01_004395E0(moby) <= 1.21f) {
            func_L01_00444F38(moby, 0, 0, 0, 0);
            moby[0x20] = 6;
            *(f32 *)(moby + 0x48) = 1.0f;
        }
        break;
    case 6:
        if (D_L01_00276E60_0032B408.w100[(s8)vars[0x4E]] != 0) {
            moby[0x20] = 2;
            func_003A52A0(1, 0, moby);
            func_L01_00444F38(moby, 1, 0, 0, 0);
            *(s32 *)(vars + 0x48) = func_L01_004C80F8(moby, 0);
        }
        break;
    case 7:
        func_L01_0032BCB0(moby);
        func_L01_0032BDD8(moby);
        break;
    case 8:
        func_003A52A0(3, 0, moby);
        func_L01_0044BB30(moby, moby + 0x10, -1, 0.5f, 13.0f);
        moby[0x20] = 9;
        *(u16 *)(moby + 0x34) |= 0x41;
        break;
    case 9:
        if (*(s16 *)(vars + 0x66) == 0) {
            if (*(s32 *)(vars + 0x48) != -1) {
                func_L01_004C81A8(*(s32 *)(vars + 0x48));
            }
            if ((s8)vars[0x4E] != -1) {
                func_L01_004CAE60(&D_L01_00276E60_0032B408, (s8)vars[0x4E]);
            }
            func_003C2880(moby);
            return;
        }
        break;
    }
    if (moby[0x20] >= 2) {
        if (D_L01_00278350[*(s32 *)(vars + 0x6C)] != 0) {
            /* Ride the platform: rebuild the world position from the offset saved at landing. */
            get_v3_0032B408(&gravity_up, &D_L01_002784E0[*(s32 *)(vars + 0x6C)]);
            func_0038D000(&gravity_up, &gravity_up, D_L01_00278350[*(s32 *)(vars + 0x6C)] + 0xC0);
            vec_add_ab(moby + 0x10, D_L01_00278350[*(s32 *)(vars + 0x6C)] + 0x10, &gravity_up);
        }
    }
    if ((u8)(moby[0x20] - 3) < 2) {
        func_L01_0032C5D0(moby);
    }
    func_L01_0040E050(vars + 0x5C);
    if (func_0038CAD0(vars + 0x40) != 0 || D_001A71A4[0] == 0x74) {
        if (moby[0x20] != 9) {
            moby[0x20] = 8;
        }
    }
    func_L01_0032CB38(moby);
    if ((u8)(moby[0x20] - 3) < 2) {
        func_L01_0032BE90(moby);
        if (D_L01_00276E60_0032B408.w100[(s8)vars[0x4E]] == 0) {
            func_L01_00444F38(moby, 1, 9, 0, 0);
            *(f32 *)(moby + 0x48) = -1.0f;
            moby[0x20] = 5;
            func_L01_004C81A8(*(s32 *)(vars + 0x48));
            *(s32 *)(vars + 0x48) = -1;
            *(s16 *)(vars + 0x4C) = 1;
            *(s32 *)(vars + 0x50) = 0;
            *(s32 *)(vars + 0x44) = 0;
            *(s32 *)(vars + 0x68) = 0;
            *(vu0_v4 *)(vars + 0x30) = *(vu0_v4 *)(vars + 0x10);
            *(vu0_v4 *)(vars + 0x20) = *(vu0_v4 *)(vars + 0x10);
        }
    }
    if (moby[0x20] < 8) {
        if (*(s32 *)(vars + 0x70) != 0) {
            func_L01_0032BEF0(moby);
        }
    }
    if (900.0f < func_L01_0040E548(moby + 0x10, &D_001A4C60)) {
        func_L01_0032E2B0(moby);
    }
    func_L01_00404A10(func_L01_0032CF48, moby);
}
/* localdecomp:end func_L01_0032B408 */

/* localdecomp:start func_L01_0032BCB0 */
typedef int s128 __attribute__((mode(TI)));

extern f32 D_L01_001DCE30;
__asm__(".extern D_L01_001DCE30, 4");
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
typedef struct {
    u8 pad0[0x100];
    s32 w100[0x40];
} T_0032BCB0;
extern T_0032BCB0 D_L01_00276E60;
extern void func_L01_004C7D40(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_004CADE8(void *, void *);
extern void func_L01_0032CA80(void);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00444F38(void *, s32, s32, s32, s32);

/* Moves a Miniturret sinking in liquid with a tenth of the normal gravity and switches to state
   8 when it hits something. On level 0x1C it instead rejoins the turret list and deploys or
   waits there. */
void func_L01_0032BCB0(u8 *moby) {
    f32 old_position[4] __attribute__((aligned(16)));
    u8 *vars;

    *(s128 *)old_position = *(s128 *)(moby + 0x10);
    vars = *(u8 **)(moby + 0x68);
    vec_add_ab(moby + 0x10, moby + 0x10, vars);
    func_L01_004C7D40(moby + 0x10, vars, D_L01_001DCE30 * 0.00040000002f * 0.1f);
    if (func_003D3CB0(old_position, moby + 0x10, 0x10, moby, 0) != 0) {
        moby[0x20] = 8;
        if (D_001D545C == 0x1C) {
            vars[0x4E] = func_L01_004CADE8(&D_L01_00276E60, moby);
            func_L01_0032CA80();
            if (D_L01_00276E60.w100[(s8)vars[0x4E]] != 0) {
                moby[0x20] = 2;
                func_003A52A0(1, 0, moby);
                func_L01_00444F38(moby, 1, 0, 0, 0);
            } else {
                moby[0x20] = 6;
            }
        }
    }
}
/* localdecomp:end func_L01_0032BCB0 */

/* localdecomp:start func_L01_0032BDD8 */
/* from the NTSC-U draft of func_L01_0032B970 (nonmatching/levels/func_L01_0032BDD8.c) */
/* log: draft with PAL catalogue names (func_00382468, func_003C3EC8, func_0038CE20, func_003824E0, func_L01_00468678) -> MATCH under the file's @ps2as line */
extern s32 func_00382468(s32);
extern f32 func_003C3EC8(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_L01_00468678(void *, void *, f32, f32, s32);

/* Spawns a bubble at a sinking Miniturret, on about one call in four. */
void func_L01_0032BDD8(u8 *moby) {
    f32 velocity[4];
    f32 surface_height;
    u8 *vars = *(u8 **)(moby + 0x68);

    if (func_00382468(4) != 0) {
        return;
    }
    surface_height = func_003C3EC8(moby + 0x10, velocity);
    func_0038CE20(velocity, vars, 0.25f);
    func_L01_00468678(moby + 0x10, velocity, func_003824E0(0.05f, 0.1f) * 210000.0f, surface_height, 0x88A0A0A0);
}
/* localdecomp:end func_L01_0032BDD8 */

/* localdecomp:start func_L01_0032BE90 */
extern void func_003C2F58(void *, s32, void *);
extern s32 func_L01_003FB640(f32 *, s32, u8 *, f32);
extern s32 D_L01_001EAA1C_0032BE90[];

/* Destroys the Miniturret (state 8) when a small sphere at its joint point 0 is pushed out of
   collision and D_L01_001EAA1C is positive. */
void func_L01_0032BE90(u8 *moby) {
    f32 point[4];

    func_003C2F58(moby, 0, point);
    if (func_L01_003FB640(point, 2, moby, 0.2f) && D_L01_001EAA1C_0032BE90[0] > 0) {
        moby[32] = 8;
    }
}
/* localdecomp:end func_L01_0032BE90 */

/* localdecomp:start func_L01_0032BEF0 */
extern void func_L01_0044C638(void *, s32, void *, void *, void *, void *);
extern void func_003C3D30(void *, s32, s32, f32);
extern s32 D_001D545C;
extern s32 D_L01_001EAA18[];

/* Carries the Miniturret along with the moby it landed on (pvars +0x70). On level 7 it also lets
   go when the ground probe below finds no moby. */
void func_L01_0032BEF0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    func_L01_0044C638(moby, *(s32 *)(vars + 0x70), moby + 0x10, moby + 0xF0, moby + 0x10, moby + 0xF0);
    if (D_001D545C == 7) {
        func_003C3D30(moby + 0x10, 0, 0, 0.5f);
        if (D_L01_001EAA18[0] == 0) {
            *(s32 *)(vars + 0x70) = 0;
        }
    }
}
/* localdecomp:end func_L01_0032BEF0 */

/* localdecomp:start func_L01_0032BF70 */
typedef struct { s32 w[9]; } Params_0032BF70;
typedef struct { f32 x, y, z, w; } Vec_0032BF70;
typedef struct {
    u8 p0[0x10];
    vu0_q q10;
    Vec_0032BF70 v20;
    vu0_q q30;
    u8 p40[0xC];
    s16 h4C;
    u8 p4E[6];
    s32 w54;
    u8 p58[4];
    s32 w5C;
    u8 *w60;
    u8 p64[4];
    u8 *w68;
} S_0032BF70;
extern Params_0032BF70 D_L01_001DCE50;
extern u8 D_L01_001DAFF0;
__asm__(".extern D_L01_001DAFF0, 16");
extern f32 D_L01_001DCE44;
__asm__(".extern D_L01_001DCE44, 4");
extern void func_L01_004C7D98(void *, void *);
extern void func_003C2F58(void *, s32, void *);
extern u8 *func_L01_004501E8(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C48A8(void *, void *);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_00382760(void *, f32, f32, f32);

/* Searches for a target for the Miniturret; on finding one it starts firing (state 4). Without
   one, each time the current turn has finished it picks a new random direction to sweep towards. */
void func_L01_0032BF70(u8 *moby) {
    S_0032BF70 *vars = *(S_0032BF70 **)(moby + 0x68);
    vu0_v4 gravity_up;
    vu0_v4 muzzle;
    vu0_v4 angles;
    vu0_v4 axis;
    vu0_v4 tail;
    vu0_v4 basis[4];
    Vec_0032BF70 aim_hit;
    f32 yaw;
    f32 pitch;

    func_L01_004C7D98(moby + 0x10, &gravity_up);
    func_003C2F58(moby, 0, &muzzle);
    if (vars->w68 == 0) {
        *(Params_0032BF70 *)&angles = D_L01_001DCE50;
        if (D_L01_001DAFF0 != 0) {
            vars->w68 = func_L01_004501E8(&muzzle, moby + 0xC0, 6.2831855f, 6.2831855f, 35.0f, &aim_hit, 0, 0, 0, 0.0f, 0.0f, 0, &angles, 1, -1, 0);
        } else {
            vars->w68 = func_L01_004501E8(&muzzle, moby + 0xC0, 6.2831855f, 6.2831855f, D_L01_001DCE44, &aim_hit, 0, 0, 0, 0.0f, 0.0f, 1, &angles, 1, -1, 1);
        }
        if (vars->w68 != 0) {
            u8 *target = vars->w68;

            if (*(u8 **)(target + 0x24) != 0 && (*(u8 **)(target + 0x24))[0x46] == 0x16) {
                vars->w60 = target;
            }
            moby[0x20] = 4;
            vars->w5C = 0;
        }
    }
    if (vars->h4C != 0 || vars->w68 != 0) {
        if (vars->w68 == 0) {
            *(vu0_q *)&axis = 0;
            axis.z = 1.0f;
            basis[0] = *(vu0_v4 *)&vars->q30;
            func_0038CE90(&basis[1], &basis[0], &axis);
            func_0038CF68(&basis[1], &basis[1], 1.0f);
            func_0038CE90(&basis[2], &basis[1], &basis[0]);
            basis[3].x = 0.0f;
            basis[3].y = 0.0f;
            basis[3].z = 0.0f;
            basis[3].w = 1.0f;
            func_003C48A8(&basis[0], &angles);
            pitch = func_L01_00443A18(0.7853982f, 1.5707964f);
            yaw = func_0038DAB8(angles.z, pitch);
            pitch = func_003824E0(-0.1f, 0.45f);
            func_00382760(&vars->v20, 1.0f, yaw, pitch);
        }
        vars->h4C = 0;
        vars->w54 = 0;
        vars->q10 = vars->q30;
    }
}
/* localdecomp:end func_L01_0032BF70 */

/* localdecomp:start func_L01_0032C220 */
extern void *func_00382348(void *);
extern void func_L01_004C7D98(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0040EE50(void *, void *);
extern void func_0038D000(void *, void *, void *);

/* Aims the Miniturret at its target: stores the direction from joint point 0 to the target, in
   the turret's own frame, as the direction to turn to. Drops back to state 3 when the target is
   gone or no longer targetable. */
void func_L01_0032C220(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *damage_record;
    u8 *target;
    vu0_v4 aim_point;
    vu0_v4 gravity_up;
    vu0_v4 muzzle;
    vu0_v4 offset;
    vu0_v4 inverse[3];
    vu0_q qa, qb, qr;
    f32 scale;

    damage_record = func_00382348(*(void **)(vars + 0x68));
    func_L01_004C7D98(moby + 0x10, &gravity_up);
    *(vu0_q *)&aim_point = *(vu0_q *)(*(u8 **)(vars + 0x68) + 0x10);
    if (damage_record != 0) {
        func_0038CE20(&offset, *(u8 **)(vars + 0x68) + 0xE0, *(f32 *)(damage_record + 0x10));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(aim_point));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(offset));
    } else {
        *(vu0_q *)&aim_point = *(vu0_q *)(*(u8 **)(*(u8 **)(vars + 0x68) + 0x24) + 0x30);
        /* Without a damage record, aim at the center of the target class's sphere, scaled by the
           moby's scale. */
        scale = *(f32 *)(*(u8 **)(vars + 0x68) + 0x2C) * 0.0009765625f;
        func_0038CE20(&aim_point, &aim_point, scale);
        aim_point.w = aim_point.w * scale;
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(aim_point));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(*(u8 **)(vars + 0x68) + 0x10)));
    }
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(aim_point) : "j"(qr));
    target = *(u8 **)(vars + 0x68);
    if (target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD || (*(u16 *)(target + 0x34) & 0x1000) == 0) {
        moby[0x20] = 3;
        *(s32 *)(vars + 0x68) = 0;
    } else {
        vars += 0x20;
        func_003C2F58(moby, 0, &muzzle);
        vec_sub_ab(&offset, &aim_point, &muzzle);
        func_0038CF68(vars, &offset, 1.0f);
        func_L01_0040EE50(inverse, moby + 0xC0);
        func_0038D000(vars, vars, inverse);
    }
}
/* localdecomp:end func_L01_0032C220 */

/* localdecomp:start func_L01_0032C390 */
typedef struct { u8 pad[0x15]; u8 index; } State_0032C390;
typedef struct { u8 pad[0x4C]; f32 speed, fire_rate; u8 tail[0x9C]; } Row_0032C390;
extern State_0032C390 D_001425C0;
extern Row_0032C390 D_L01_002C5600[];
extern s32 D_L01_001DCE48;
__asm__(".extern D_L01_001DCE48, 4");
extern void func_L01_004CABD8(void *, void *, void *);
extern void func_L01_0032CAA0(void *, void *);
extern s32 func_003C4B50(void *);


/* Fires one Miniturret shot at the target once the fire delay has run out and the turn is nearly
   done: plays the sound, restarts the idle and muzzle flash timers, uses up ammo and destroys
   the turret when none is left. */
void func_L01_0032C390(u8 *moby) {
    vu0_v4 gravity_up, aim_point, shot_velocity, muzzle, offset;
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *damage_record;
    f32 sphere_scale;
    func_003C2F58(moby, 1, &muzzle);
    func_L01_004C7D98(moby + 0x10, &gravity_up);
    if (*(f32 *)(vars + 0x5C) == 0.0f && *(s32 *)(vars + 0x50) && *(u8 **)(vars + 0x68)) {
        damage_record = func_00382348(*(u8 **)(vars + 0x68));
        aim_point = *(vu0_v4 *)(*(u8 **)(vars + 0x68) + 0x10);
        if (damage_record) {
            func_0038CE20(&offset, *(u8 **)(vars + 0x68) + 0xE0, *(f32 *)(damage_record + 0x10));
            vec_add_ab(&aim_point, &aim_point, &offset);
        } else {
            aim_point = *(vu0_v4 *)(*(u8 **)(*(u8 **)(vars + 0x68) + 0x24) + 0x30);
            sphere_scale = *(f32 *)(*(u8 **)(vars + 0x68) + 0x2C) * 0.0009765625f;
            func_0038CE20(&aim_point, &aim_point, sphere_scale);
            aim_point.w *= sphere_scale;
            vec_add_ab(&aim_point, *(u8 **)(vars + 0x68) + 0x10, &aim_point);
        }
        vec_sub_ab(&shot_velocity, &aim_point, &muzzle);
        func_0038CF68(&shot_velocity, &shot_velocity, D_001425C0.index[D_L01_002C5600].speed * 0.020000001f);
        func_L01_004CABD8(&shot_velocity, &shot_velocity, &muzzle);
        func_L01_0032CAA0(moby, &shot_velocity);
        func_003A52A0(0, 0, moby);
        *(s32 *)(vars + 0x40) = (D_L01_001DCE48 * 5 + 2) / 6;
        *(s32 *)(vars + 0x44) = 5;
        if (!func_003C4B50(*(u8 **)(vars + 0x68))) (*(u16 *)(vars + 0x64))--;
        if (*(s16 *)(vars + 0x64) <= 0) moby[0x20] = 8;
        *(f32 *)(vars + 0x5C) = 1.0f / D_L01_002C5600[D_001425C0.index].fire_rate;
    }
}
/* localdecomp:end func_L01_0032C390 */
