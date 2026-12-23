#include "common.h"

/* localdecomp:start func_L07_0030FF28 */
s32 func_0038CAD0(void *);
void func_003C2880(void *);
void func_L01_00404808(void *, void *);
void func_L01_004AA760(s32, void *);
void func_L07_00310160(void *, void *);
extern u8 D_L07_00310558[];

/* Update of the cone-shaped wave attack (class 0xABE): ages it, damages what it reaches and
   queues its draw callback. After 120 frames it starts a 12-frame fade, then stops its sounds
   and removes itself. */
void func_L07_0030FF28(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    *(f32 *)((u8 *)pvars + 0x78) = (f32) ((*(f32 *)((u8 *)pvars + 0x78)) + 1.0f);
    if (((*(s32 *)((u8 *)pvars + 0x74)) != 0) && (func_0038CAD0(pvars + 0x74) != 0)) {
        func_L01_004AA760(0x10, moby);
        func_003C2880(moby);
        return;
    }
    if (((*(f32 *)((u8 *)pvars + 0x78)) > 120.0f) && ((*(s32 *)((u8 *)pvars + 0x74)) == 0)) {
        *(s32 *)((u8 *)pvars + 0x74) = 0xC;
    } else {
        func_L07_00310160(moby, pvars);
    }
    func_L01_00404808(D_L07_00310558, moby);
}
/* localdecomp:end func_L07_0030FF28 */

/* localdecomp:start func_L07_0030FFE8 */
#include "vu0.h"

extern u8 *func_003C24B0(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_004AAC98(s32, s32, void *, s32);

/* Spawns a cone wave (class 0xABE) for parent at pos, raised by 0.5 and heading along the given
   angle, with random jitter values for its draw effect. damage is stored for its hits. Returns
   the moby, or 0. */
u8 *func_L07_0030FFE8(u8 *parent, vu0_q *pos, u8 damage, f32 heading) {
    vu0_v4 position;
    u8 *moby;
    u8 *pvars;
    f32 *jitter;
    s32 i;

    *(vu0_q *)&position = *pos;
    moby = func_003C24B0(0xABE, 0x80);
    if (moby != 0) {
        moby[0x30] = 0x7F;
        *(s16 *)(moby + 0x32) = 0x7F;
        moby[0x31] = 1;
        *(long *)(moby + 0x38) = *(long *)(parent + 0x38);
        pvars = *(u8 **)(moby + 0x68);
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)&position;
        qzero(moby + 0xF0);
        *(f32 *)(moby + 0xF8) = heading;
        *(f32 *)(moby + 0x18) += 0.5f;
        *(f32 *)(pvars + 0x70) = 0.6f;
        *(u8 **)(moby + 0xB8) = parent;
        pvars[0x7C] = damage;
        *(s32 *)(pvars + 0x74) = 0;
        *(s32 *)(pvars + 0x78) = 0;
        jitter = (f32 *)pvars;
        for (i = 0; i < 28; i++) {
            jitter[i] = func_003824E0(-4.0f, 4.0f) * 0.4f / 100.0f;
            if (i == 0 || i == 27) {
                jitter[i] = 0.0f;
            }
        }
        func_L01_004AAC98(0x10, 4, moby, 0x1A1F);
        func_L07_00310160(moby, pvars);
    }
    return moby;
}
/* localdecomp:end func_L07_0030FFE8 */

/* localdecomp:start func_L07_00310160 */
#include "vu0.h"
#include "vu0.h"
typedef struct {
    vu0_v4 dir;
    void *owner;
    s32 flags;
    u8 a;
    u8 b;
    u16 id;
    f32 f;
    s32 g;
} Hit_00310160;
typedef union {
    Hit_00310160 hit;
    vu0_v4 v[4];
} U_00310160;
extern u8 *D_L07_001ECC80[];
typedef struct {
    f32 w[0x1C];
    f32 f70;
    s32 t74;
    f32 f78;
    u8 b7C;
} S_00310160;
typedef struct { u8 p0[0x25C0]; u8 *moby; } H_00310160;
extern H_00310160 D_001A4BE0;
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_00382760(void *, f32, f32, f32);

static inline f32 Angle_00310160(u8 *e, u8 *m) {
    extern f32 func_0038D160(f32, f32);
    return func_0038D160(*(f32 *)(e + 0x10) - *(f32 *)(m + 0x10), *(f32 *)(e + 0x14) - *(f32 *)(m + 0x14));
}

/* Damages the mobys the wave's front has reached: within 42.5 degrees of its heading, from 2
   below to 0.2 above it, and beyond 95% of the current radius (speed times age). Each gets a
   damage record pushing it away. It then traces collision lines along the two halves of the arc;
   the results are not used further. */
void func_L07_00310160(void *moby, void *pvars) {
    extern s32 func_003D4D00(f32, void *, s32, void *, s32);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DBA0(f32, f32);
    extern f32 func_L01_0040E570(void *, void *);
    extern void func_L01_00446978(void *, void *);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_L01_00456230(void *, s32);
    extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
    U_00310160 work;
    u8 *wave = moby;
    S_00310160 *vars = pvars;
    f32 radius;
    f32 height_difference;
    f32 inner_radius;
    f32 push_angle;
    f32 side;
    f32 angle0;
    f32 angle1;
    s32 count;
    s32 i;
    s32 k;
    s32 j;

    radius = vars->f70 * vars->f78;
    if (radius < 0.75f) radius = 0.75f;
    count = func_003D4D00(radius, wave + 0x10, 0x10, *(void **)(wave + 0xB8), 0);
    for (i = 0; i < count; i++) {
        if (D_L07_001ECC80[i] == *(u8 **)(wave + 0xB8)) continue;
        if (vars->f78 > 0.0f) {
            if (0.7417649f < func_0038DBA0(Angle_00310160(D_L07_001ECC80[i], wave),
                                           *(f32 *)(wave + 0xF8))) continue;
            height_difference = *(f32 *)(D_L07_001ECC80[i] + 0x18) - *(f32 *)(wave + 0x18);
            if (0.2f < height_difference) continue;
            if (height_difference < -2.0f) continue;
            inner_radius = radius * 0.95f;
            if (func_L01_0040E570(wave + 0x10, D_L07_001ECC80[i] + 0x10) < inner_radius * inner_radius) continue;
        }
        work.hit.owner = *(void **)(wave + 0xB8);
        work.hit.flags = 0x430001;
        work.hit.f = vars->b7C;
        work.hit.g = 0x430000;
        work.hit.a = 2;
        work.hit.b = 3;
        work.hit.id = *(u16 *)(wave + 0xAA);
        push_angle = Angle_00310160(D_L07_001ECC80[i], wave);
        work.hit.dir.x = func_0038D098(push_angle);
        work.hit.dir.y = func_0038D0B0(push_angle);
        work.hit.dir.z = 1.0f;
        work.hit.dir.w = 5627.9248f;
        if (D_L07_001ECC80[i] == D_001A4BE0.moby) {
            func_L01_00456230(*(void **)(wave + 0xB8), 1);
        }
        func_L01_00446978(D_L07_001ECC80[i], &work.hit);
    }
    for (k = 0; k < 2; k++) {
        side = (k & 1) ? 1.0f : -1.0f;
        j = 0;
        do {
            vu0_q centre, offset;
            angle0 = func_0038DB48(j * side * 0.69813168f / 5.0f);
            angle1 = func_0038DB48((j + 1) * side * 0.69813168f / 5.0f);
            func_00382760(&work.v[0], radius, func_0038DAB8(angle0, *(f32 *)(wave + 0xF8)), -*(f32 *)(wave + 0xF4));
            func_00382760(&work.v[1], radius, func_0038DAB8(angle1, *(f32 *)(wave + 0xF8)), -*(f32 *)(wave + 0xF4));
            __asm__("lqc2 %0, %1" : "=j"(centre) : "m"(*(vu0_v4 *)(wave + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(offset) : "m"(work.v[0]));
            *(vu0_q *)&work.v[3] = centre;
            __asm__("vadd.xyz %0, %1, %2" : "=j"(offset) : "j"(offset), "j"(centre));
            __asm__("sqc2 %1, %0" : "=m"(work.v[0]) : "j"(offset));
            *(vu0_q *)&work.v[2] = offset;
            __asm__("lqc2 %0, %1" : "=j"(centre) : "m"(work.v[1]));
            __asm__("lqc2 %0, %1" : "=j"(offset) : "m"(work.v[3]));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(centre) : "j"(centre), "j"(offset));
            __asm__("sqc2 %1, %0" : "=m"(work.v[1]) : "j"(centre));
            *(vu0_q *)&work.v[2] = centre;
            if (func_003D3CB0(&work.v[0], &work.v[1], 0x12, *(void **)(wave + 0xB8), 0) != 0) {
                func_00382760(&work.v[2], 0.40000004f, *(f32 *)(wave + 0xF8), -*(f32 *)(wave + 0xF4));
            }
            j++;
        } while (j < 5);
    }
}
/* localdecomp:end func_L07_00310160 */

/* localdecomp:start func_L07_00310558 */
#include "vu0.h"
typedef struct {
    f32 w[0x1C];
    f32 f70;
    s32 t74;
    f32 f78;
    u8 b7C;
} S_00310558;
typedef struct {
    vu0_v4 m[4];
    s32 col[4];
    f32 uv[8];
    long x70, x78, x80, x88;
} __attribute__((aligned(16))) Q_00310558;

extern s32 D_L07_001DEF40;
extern f32 func_L01_0040F518(f32, f32);
extern void func_0038D328(void *, void *);
extern long func_00389598(s32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_003D2DA0(void *, void *, s32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_003824E0(f32, f32);

/* Draw callback of the cone wave: draws a curved sheet of 5 by 10 quads at the wave's radius
   with a scrolling texture, fading with the fade timer, then three jittering lines of 28
   segments along the arc. */
void func_L07_00310558(u8 *moby) {
    Q_00310558 quad;
    vu0_v4 matrix[4];
    vu0_v4 angles;
    S_00310558 *pvars;
    f32 radius;
    f32 scroll;
    f32 pitch0, pitch1;
    f32 yaw0, yaw1;
    f32 alpha;
    f32 faded;
    f32 segment_start, segment_end, yaw, pitch, previous_yaw, previous_pitch;
    s32 alpha0, alpha1;
    s32 i, j, k, m;

    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD || *(s16 *)(moby + 0xAA) != 0xABE) {
        return;
    }
    pvars = *(S_00310558 **)(moby + 0x68);
    radius = pvars->f70 * pvars->f78;
    scroll = func_L01_0040F518((f32)D_L07_001DEF40, 25.333334f) / 25.333334f;
    angles = *(vu0_v4 *)(moby + 0xF0);
    angles.x = 0.0f;
    func_0038D328(matrix, &angles);
    matrix[3] = *(vu0_v4 *)(moby + 0x10);
    quad.x78 = func_00389598(0x15);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = 0x8000000048L;
    quad.x70 = 0;
    for (i = 0; i < 5; i++) {
        pitch0 = (f32)i * 0.06981317f / 5.0f - 0.034906585f;
        pitch1 = (f32)(i + 1) * 0.06981317f / 5.0f - 0.034906585f;
        for (j = 0; j < 10; j++) {
            yaw0 = func_0038DB48((f32)j * 1.3962634f / 10.0f) - 0.6981317f;
            yaw1 = func_0038DB48((f32)(j + 1) * 1.3962634f / 10.0f) - 0.6981317f;
            quad.uv[0] = scroll + (func_0038D098(yaw0) + 1.0f) * 0.5f;
            quad.uv[2] = scroll + (func_0038D098(yaw1) + 1.0f) * 0.5f;
            quad.uv[4] = scroll + (func_0038D098(yaw0) + 1.0f) * 0.5f;
            quad.uv[6] = scroll + (func_0038D098(yaw1) + 1.0f) * 0.5f;
            quad.uv[1] = (func_0038D0B0(pitch0) + 1.0f) * 0.5f;
            quad.uv[3] = (func_0038D0B0(pitch0) + 1.0f) * 0.5f;
            quad.uv[5] = (func_0038D0B0(pitch1) + 1.0f) * 0.5f;
            quad.uv[7] = (func_0038D0B0(pitch1) + 1.0f) * 0.5f;
            if (pvars->t74 != 0) {
                alpha = (f32)pvars->t74 / 15.0f * 64.0f;
            } else {
                alpha = 64.0f;
            }
            alpha0 = (s32)(alpha * func_0038D0B0((f32)i * 3.1415927f / 5.0f));
            alpha1 = (s32)(alpha * func_0038D0B0((f32)(i + 1) * 3.1415927f / 5.0f));
            quad.col[0] = j != 0 ? (alpha0 << 24) | 0xA06060 : 0xA06060;
            quad.col[1] = j != 9 ? (alpha0 << 24) | 0xA06060 : 0xA06060;
            quad.col[2] = j != 0 ? (alpha1 << 24) | 0xA06060 : 0xA06060;
            quad.col[3] = j != 9 ? (alpha1 << 24) | 0xA06060 : 0xA06060;
            func_00382760(&quad.m[0], radius, yaw0, pitch0);
            func_00382760(&quad.m[1], radius, yaw1, pitch0);
            func_00382760(&quad.m[2], radius, yaw0, pitch1);
            func_00382760(&quad.m[3], radius, yaw1, pitch1);
            quad.m[0].w = 1.0f;
            quad.m[1].w = 1.0f;
            quad.m[2].w = 1.0f;
            quad.m[3].w = 1.0f;
            func_003D2DA0(&quad, matrix, 0);
        }
    }
    quad.x78 = func_00389598(0xE);
    for (k = 0; k < 3; k++) {
        previous_pitch = previous_yaw = 0.0f;
        for (m = 0; m < 28; m++) {
            segment_start = func_0038DB48((f32)m * 1.3962634f / 28.0f) - 0.6981317f;
            segment_end = func_0038DB48((f32)(m + 1) * 1.3962634f / 28.0f) - 0.6981317f;
            yaw = func_003824E0(segment_start, segment_end);
            if (m == 0) {
                previous_yaw = segment_start;
            } else if (m == 27) {
                yaw = segment_end;
            }
            quad.uv[1] = 0.0f;
            quad.uv[3] = 0.0f;
            quad.uv[5] = 1.0f;
            quad.uv[7] = 1.0f;
            quad.uv[0] = (f32)m / 28.0f;
            quad.uv[4] = (f32)m / 28.0f;
            quad.uv[2] = (f32)(m + 1) / 28.0f;
            quad.uv[6] = (f32)(m + 1) / 28.0f;
            if (pvars->t74 != 0) {
                faded = quad.uv[5] - (f32)pvars->t74 / 15.0f;
            } else {
                faded = quad.uv[1];
            }
            if (faded < 0.0f) {
                faded = 0.0f;
            }
            quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = func_0038DBD8(0x7FC04070, 0xFF0000, faded);
            pitch = pvars->w[m] * 0.017453292f * func_003824E0(-1.0f, 1.0f) * pvars->f78 * 3.0f;
            if (0.027925268f < pitch) {
                pitch = 0.027925268f;
            }
            if (pitch < -0.027925268f) {
                pitch = -0.027925268f;
            }
            if (m == 0) {
                previous_pitch = 0.0f;
            }
            func_00382760(&quad.m[0], radius, previous_yaw, previous_pitch);
            func_00382760(&quad.m[1], radius, yaw, pitch);
            func_00382760(&quad.m[2], radius, previous_yaw, previous_pitch);
            func_00382760(&quad.m[3], radius, yaw, pitch);
            previous_pitch = pitch;
            previous_yaw = yaw;
            quad.m[2].z -= 0.15f;
            quad.m[3].z -= 0.15f;
            quad.m[0].w = 1.0f;
            quad.m[1].w = 1.0f;
            quad.m[2].w = 1.0f;
            quad.m[3].w = 1.0f;
            func_003D2DA0(&quad, matrix, 0);
        }
    }
}
/* localdecomp:end func_L07_00310558 */
