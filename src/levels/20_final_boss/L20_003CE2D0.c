#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L20_003CE2D0 */
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} Q_003CE2D0;
extern f32 D_L20_001E2E80[];
__asm__(".extern D_L20_001E2E80, 16");
extern vu0_v4 D_001A4EC0;
extern vu0_v4 D_L20_001D7C50[4];
extern s32 D_L20_001DEB00;
__asm__(".extern D_L20_001DEB00, 4");
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003A9440(s32, unsigned long);
extern void func_003D2DA0(void *, s32, s32);
extern void func_00389478(void *, f32 *, f32 *);

/* Adapted from the repository's matched func_L20_003E6150 family member. */
/* Draws a camera-facing quad of the given size at the moby, pulled 0.05 toward the camera, in
   two passes: a textured one, then one whose texture coordinates are the corners' screen
   positions (probably a distortion of what is behind it). */
void func_L20_003CE2D0(u8 *moby, f32 size) {
    Q_003CE2D0 quad;
    vu0_v4 to_camera;
    vu0_v4 side;
    vu0_v4 up;
    vu0_v4 center;
    vu0_v4 pull;
    vu0_v4 c[3];
    s32 i;
    s32 j;

    func_003D93B0(&quad, D_L20_001DEB00, 1, 0x80);
    quad.gif = (0x8000L << 24) | 0x4A;
    center = *(vu0_v4 *)(moby + 0x10);
    quad.col[3] = 0x80808080;
    quad.col[2] = 0x80808080;
    quad.col[1] = 0x80808080;
    quad.col[0] = 0x80808080;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    vec_sub_ab(&to_camera, D_L20_001E2E80, &center);
    func_0038CF68(&to_camera, &to_camera, 1.0f);
    func_0038CE90(&side, &to_camera, &D_001A4EC0);
    func_0038CF68(&side, &side, 1.0f);
    func_0038CE90(&up, &side, &to_camera);
    func_0038CE20(&pull, &to_camera, 0.05f);
    vec_add_ab(&center, &center, &pull);
    for (i = 0; i < 4; i++) {
        func_0038CE20(&quad.v[i], &D_L20_001D7C50[i], size);
        func_0038D028(&quad.v[i], &quad.v[i], &to_camera);
    }
    func_003A9440(0x47, 0x31001);
    func_003D2DA0(&quad, 0, 0);
    for (j = 0; j < 4; j++) {
        func_00389478(&quad.v[j], &quad.uv[j][0], &quad.uv[j][1]);
    }
    func_003D93B0(&quad, -1, 1, 0x80);
    quad.gif = (0x8000L << 22) | 0x54;
    func_003D2DA0(&quad, 0, 0);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L20_003CE2D0 */

/* localdecomp:start func_L20_003CE4F8 */
typedef struct {
    vu0_v4 points[32];
    vu0_v4 velocities[32];
    vu0_v4 fork_points[4][4];
    vu0_v4 fork_velocities[4][4];
    f32 angles[3];
} Rope_003CE4F8;

typedef struct {
    u8 pad0[8];
    s32 lifetime;
    u8 padC[0x22 - 0xC];
    s16 timer;
    s32 color;
    u8 fork_start[4];
    u8 pad2C[4];
    Rope_003CE4F8 r[2];
} V_003CE4F8;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x68 - 0x20];
    void *pvar;
    u8 pad6C[0xF0 - 0x6C];
    f32 rot[3];
} M_003CE4F8;

extern s32 D_L20_001DEB70;
extern s32 D_L20_001DEB74;
extern f32 D_L20_001DEB48;
extern f32 D_L20_001DEB4C;
extern s32 D_L20_001DEB54;
extern s32 D_L20_001DEB58;
extern f32 D_L20_001DEB60;
extern s32 D_L20_001DEB68;
extern s32 D_L20_001DEB6C;
__asm__(".extern D_L20_001DEB70, 4");
__asm__(".extern D_L20_001DEB74, 4");
__asm__(".extern D_L20_001DEB48, 4");
__asm__(".extern D_L20_001DEB4C, 4");
__asm__(".extern D_L20_001DEB54, 4");
__asm__(".extern D_L20_001DEB58, 4");
__asm__(".extern D_L20_001DEB60, 4");
__asm__(".extern D_L20_001DEB68, 4");
__asm__(".extern D_L20_001DEB6C, 4");
extern f32 D_L20_001E2E00[];
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00443B88(void *, f32, f32);
extern f32 func_0038CF38(f32 *, f32 *);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_00382538(void);
extern void func_0038D328(void *, void *);
extern s32 func_00382468(s32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Copies one quadword vector. */
static __inline__ void copy_003CE4F8(vu0_v4 *dest, vu0_v4 *src) {
    *dest = *src;
}

/* Builds a pair of lightning bolts in the moby's pvars from the same random base points, with a
   random lifetime, and, if the camera is at least 4 units away, spawns glow particles along
   each, turned by the moby's angles with some random spread. */
void func_L20_003CE4F8(u8 *moby) {
    vu0_v4 raw_points[32];
    vu0_v4 raw_velocities[32];
    V_003CE4F8 *pvars;
    s32 lifetime;
    f32 length;

    ((M_003CE4F8 *)moby)->pos.w = 1.0f;
    pvars = ((M_003CE4F8 *)moby)->pvar;
    lifetime = func_00382498((D_L20_001DEB70 * 5 + 2) / 6, (D_L20_001DEB74 * 5 + 2) / 6);
    pvars->timer = lifetime;
    pvars->lifetime = pvars->timer;
    length = func_003824E0(4.0f, 5.0f);
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            f32 along = (f32)i / 31.0f;

            along = (0.5f - along) * length;
            if (i < 3 || i > 28) {
                qzero(&raw_points[i]);
                qzero(&raw_velocities[i]);
            } else {
                func_L01_00443B88(&raw_points[i], 0.0f, D_L20_001DEB48);
                func_L01_00443B88(&raw_velocities[i], 0.0f, D_L20_001DEB4C * 0.020000001f);
            }
            raw_points[i].w = 1.0f;
            raw_points[i].y += along;
        }
    }
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            if (i == 0 || i == 31) {
                copy_003CE4F8(&pvars->r[0].points[i], &raw_points[i]);
                copy_003CE4F8(&pvars->r[0].velocities[i], &raw_velocities[i]);
            } else {
                vu0_v4 sum;
                vec_add_ab(&sum, &raw_points[i - 1], &raw_points[i]);
                vec_add_ab(&sum, &sum, &raw_points[i + 1]);
                func_0038CE20(&pvars->r[0].points[i], &sum, 0.333f);
                vec_add_ab(&sum, &raw_velocities[i - 1], &raw_velocities[i]);
                vec_add_ab(&sum, &sum, &raw_velocities[i + 1]);
                func_0038CE20(&pvars->r[0].velocities[i], &sum, 0.333f);
            }
        }
    }
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            if (i == 0 || i == 31) {
                copy_003CE4F8(&pvars->r[1].points[i], &raw_points[i]);
                copy_003CE4F8(&pvars->r[1].velocities[i], &raw_velocities[i]);
            } else {
                vu0_v4 sum;
                vec_add_ab(&sum, &raw_points[i - 1], &raw_points[i]);
                vec_add_ab(&sum, &sum, &raw_points[i + 1]);
                func_0038CE20(&pvars->r[1].points[i], &sum, 0.333f);
                vec_add_ab(&sum, &raw_velocities[i - 1], &raw_velocities[i]);
                vec_add_ab(&sum, &sum, &raw_velocities[i + 1]);
                func_0038CE20(&pvars->r[1].velocities[i], &sum, 0.333f);
            }
        }
    }
    {
        s32 fork = 0;

        while (fork < 4) {
            vu0_v4 direction;
            s32 fork_start;
            s32 segment;

            func_L01_00443B88(&direction, D_L20_001DEB48, D_L20_001DEB48);
            fork_start = (s32)func_003824E0((f32)fork * 6.0f, (f32)(fork + 1) * 6.0f) + 4;
            pvars->fork_start[fork] = fork_start;
            copy_003CE4F8(&pvars->r[0].fork_points[0][fork], &pvars->r[0].points[fork_start]);
            copy_003CE4F8(&pvars->r[0].fork_velocities[0][fork], &pvars->r[0].velocities[fork_start]);
            for (segment = 1; segment < 4; segment++) {
                vu0_v4 jitter;
                func_L01_00443B88(&jitter, 0.1f, 0.1f);
                func_L01_00443B88(&pvars->r[0].fork_velocities[segment][fork], 0.0f, D_L20_001DEB4C * 0.020000001f);
                vec_add_ab(&pvars->r[0].fork_points[segment][fork], &pvars->r[0].fork_points[segment - 1][fork], &direction);
                vec_add_ab(&pvars->r[0].fork_points[segment][fork], &pvars->r[0].fork_points[segment][fork], &jitter);
            }
            fork++;
        }
    }
    {
        s32 fork = 0;

        while (fork < 4) {
            vu0_v4 direction;
            s32 fork_start;
            s32 segment;

            func_L01_00443B88(&direction, D_L20_001DEB48, D_L20_001DEB48);
            fork_start = (s32)func_003824E0((f32)fork * 6.0f, (f32)(fork + 1) * 6.0f) + 4;
            pvars->fork_start[fork] = fork_start;
            copy_003CE4F8(&pvars->r[1].fork_points[0][fork], &pvars->r[1].points[fork_start]);
            copy_003CE4F8(&pvars->r[1].fork_velocities[0][fork], &pvars->r[1].velocities[fork_start]);
            for (segment = 1; segment < 4; segment++) {
                vu0_v4 jitter;
                func_L01_00443B88(&jitter, 0.1f, 0.1f);
                func_L01_00443B88(&pvars->r[1].fork_velocities[segment][fork], 0.0f, D_L20_001DEB4C * 0.020000001f);
                vec_add_ab(&pvars->r[1].fork_points[segment][fork], &pvars->r[1].fork_points[segment - 1][fork], &direction);
                vec_add_ab(&pvars->r[1].fork_points[segment][fork], &pvars->r[1].fork_points[segment][fork], &jitter);
            }
            fork++;
        }
    }
    {
        f32 camera_distance = func_0038CF38((f32 *)(moby + 0x10), D_L20_001E2E00);

        if (camera_distance >= 4.0f) {
            vu0_v4 matrix[4];
            vu0_v4 world_pos;
            vu0_v4 velocity;

            pvars->r[0].angles[2] = ((M_003CE4F8 *)moby)->rot[2];
            pvars->r[0].angles[1] = ((M_003CE4F8 *)moby)->rot[1];
            pvars->r[0].angles[1] += func_L01_00443A18(0.0f, 30.0f) * 0.017453292f;
            /* Random roll. */
            pvars->r[0].angles[0] = func_00382538();
            func_0038D328(matrix, pvars->r[0].angles);
            copy_003CE4F8(&matrix[3], &((M_003CE4F8 *)moby)->pos);
            {
                s32 i;

                for (i = 0; i < 32; i += 8) {
                    s32 color;

                    func_0038D028(&world_pos, &pvars->r[0].points[i], matrix);
                    copy_003CE4F8(&velocity, &pvars->r[0].velocities[i]);
                    velocity.w = D_L20_001DEB60;
                    color = func_00382468(2) ? D_L20_001DEB68 : D_L20_001DEB6C;
                    func_L01_00463378(&world_pos, &velocity, &velocity, D_L20_001DEB54, D_L20_001DEB58, i >> 1, 0xF,
                        ((func_00382468(10) + 20) * 5 + 2) / 6, color);
                }
            }
            {
                s32 i;

                for (i = 0; i < 2; i++) {
                    s32 color;

                    func_0038D028(&world_pos, &pvars->r[0].fork_points[3][i], matrix);
                    copy_003CE4F8(&velocity, &pvars->r[0].fork_velocities[3][i]);
                    velocity.w = D_L20_001DEB60;
                    color = func_00382468(2) ? D_L20_001DEB68 : D_L20_001DEB6C;
                    func_L01_00463378(&world_pos, &velocity, &velocity, D_L20_001DEB54, D_L20_001DEB58, pvars->fork_start[i] >> 1, 0xF,
                        ((func_00382468(10) + 20) * 5 + 2) / 6, D_L20_001DEB6C);
                }
            }
        }
    }
    {
        f32 camera_distance = func_0038CF38((f32 *)(moby + 0x10), D_L20_001E2E00);

        if (camera_distance >= 4.0f) {
            vu0_v4 matrix[4];
            vu0_v4 world_pos;
            vu0_v4 velocity;

            pvars->r[1].angles[2] = ((M_003CE4F8 *)moby)->rot[2];
            pvars->r[1].angles[1] = ((M_003CE4F8 *)moby)->rot[1];
            pvars->r[1].angles[1] += func_L01_00443A18(0.0f, 30.0f) * 0.017453292f;
            pvars->r[1].angles[0] = func_00382538();
            func_0038D328(matrix, pvars->r[1].angles);
            copy_003CE4F8(&matrix[3], &((M_003CE4F8 *)moby)->pos);
            {
                s32 i;

                for (i = 0; i < 32; i += 8) {
                    s32 color;

                    func_0038D028(&world_pos, &pvars->r[1].points[i], matrix);
                    copy_003CE4F8(&velocity, &pvars->r[1].velocities[i]);
                    velocity.w = D_L20_001DEB60;
                    color = func_00382468(2) ? D_L20_001DEB68 : D_L20_001DEB6C;
                    func_L01_00463378(&world_pos, &velocity, &velocity, D_L20_001DEB54, D_L20_001DEB58, i >> 1, 0xF,
                        ((func_00382468(10) + 20) * 5 + 2) / 6, color);
                }
            }
            {
                s32 i;

                for (i = 0; i < 2; i++) {
                    s32 color;

                    func_0038D028(&world_pos, &pvars->r[1].fork_points[3][i], matrix);
                    copy_003CE4F8(&velocity, &pvars->r[1].fork_velocities[3][i]);
                    velocity.w = D_L20_001DEB60;
                    color = func_00382468(2) ? D_L20_001DEB68 : D_L20_001DEB6C;
                    func_L01_00463378(&world_pos, &velocity, &velocity, D_L20_001DEB54, D_L20_001DEB58, pvars->fork_start[i] >> 1, 0xF,
                        ((func_00382468(10) + 20) * 5 + 2) / 6, D_L20_001DEB6C);
                }
            }
        }
    }
}
/* localdecomp:end func_L20_003CE4F8 */

/* localdecomp:start func_L20_003CEEB0 */
typedef struct {
    u8 pad0[8];
    s32 lifetime;
    u8 padC[0x22-0xC];
    s16 timer;
    s32 color;
    u8 fork_start[4];
    u8 pad2C[4];
    vu0_v4 points[4];
    vu0_v4 inner_points[32];
    vu0_v4 inner_velocities[28];
    vu0_v4 fork_points[4][4];
    vu0_v4 fork_velocities[4][4];
    u8 pad630[0x10];
    vu0_v4 points2[4];
    vu0_v4 inner_points2[32];
    vu0_v4 inner_velocities2[28];
    vu0_v4 fork_points2[4][4];
    vu0_v4 fork_velocities2[4][4];
} V_003CEEB0;

extern s32 D_L20_001DEB78;
extern s32 D_L20_001DEB7C;
extern s32 D_L20_001DEB1C;
extern s32 D_L20_001DEB20;
extern s32 D_L20_001DEB24;
__asm__(".extern D_L20_001DEB78, 4");
__asm__(".extern D_L20_001DEB7C, 4");
__asm__(".extern D_L20_001DEB1C, 4");
__asm__(".extern D_L20_001DEB20, 4");
__asm__(".extern D_L20_001DEB24, 4");
extern s32 func_0038DBD8(s32, s32, f32);

/* Advances the pair of lightning bolts by one frame: drifts their points and forks and sets
   their shared color from the timer, fading through three stages. */
void func_L20_003CEEB0(u8 *moby) {
    V_003CEEB0 *pvars = *(V_003CEEB0 **)(moby + 0x68);
    s32 i;
    s32 segment;
    s32 fork;
    s32 fork2;

    /* The timer is counted down here and again for the second bolt, so it loses two a frame. */
    if (pvars->timer != 0) {
        pvars->timer--;
        for (i = 0; i < 23; i++) {
            vec_add_ab(&pvars->inner_points[i], &pvars->inner_points[i], &pvars->inner_velocities[i]);
        }
        for (i = 0; (f32)i < 4.0f; i++) {
            for (segment = 1; segment < 4; segment++) {
                vec_add_ab(&pvars->fork_points[segment][i], &pvars->fork_points[segment][i], &pvars->fork_velocities[segment][i]);
            }
        }
        for (fork = 0; fork < 4; fork++) {
            *(vu0_q *)&pvars->fork_points[0][fork] = *(vu0_q *)&pvars->points[pvars->fork_start[fork]];
        }
    }
    if (D_L20_001DEB78 < pvars->timer) {
        pvars->color = func_0038DBD8(D_L20_001DEB20, D_L20_001DEB1C,
            (f32)(pvars->timer - D_L20_001DEB78) / (f32)(pvars->lifetime - D_L20_001DEB78));
    } else if (D_L20_001DEB7C < pvars->timer) {
        pvars->color = func_0038DBD8(D_L20_001DEB24, D_L20_001DEB20,
            (f32)(pvars->timer - D_L20_001DEB7C) / (f32)(D_L20_001DEB78 - D_L20_001DEB7C));
    } else {
        pvars->color = 0;
    }
    if (pvars->timer != 0) {
        pvars->timer--;
        for (i = 0; i < 23; i++) {
            vec_add_ab(&pvars->inner_points2[i], &pvars->inner_points2[i], &pvars->inner_velocities2[i]);
        }
        for (i = 0; (f32)i < 4.0f; i++) {
            for (segment = 1; segment < 4; segment++) {
                vec_add_ab(&pvars->fork_points2[segment][i], &pvars->fork_points2[segment][i], &pvars->fork_velocities2[segment][i]);
            }
        }
        for (fork2 = 0; fork2 < 4; fork2++) {
            *(vu0_q *)&pvars->fork_points2[0][fork2] = *(vu0_q *)&pvars->points2[pvars->fork_start[fork2]];
        }
    }
}
/* localdecomp:end func_L20_003CEEB0 */
