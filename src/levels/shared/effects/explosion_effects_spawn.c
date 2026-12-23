#include "common.h"

/* localdecomp:start func_L39_0053FC50 */
#include "vu0.h"

typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    f32 f20;
    u8 pad24[4];
    s32 w28;
    s32 w2C;
} E_0053FC50;

extern E_0053FC50 D_L39_0024DE80[];
extern u8 D_L39_00242930[] __attribute__((section(".sdata")));
extern u8 *D_L39_00296818[];
extern s32 func_L39_005BE900(void *, s32, f32);
extern f32 func_0038CF00(void *, void *);
extern void func_L01_0034C300(void *, f32);
extern void func_L39_005B8978(void *, void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_L39_005B4468(f32, f32);
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, s32, f32, void *, u32, s32);
extern s32 func_L39_005B43C8(s32, s32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L39_005BC330(void *, void *, s32);
extern void func_0038CE20(void *, void *, f32);

/* Spawns the particles of a large explosion at a moby: shakes the camera when the spot is in
   view, then spawns smoke, fire and dark smoke around a point halfway to the camera. Detail
   levels 2 to 4 spawn fewer particles. */
void func_L39_0053FC50(u8 *moby, s32 unused, s32 detail) {
    vu0_v4 sphere;
    vu0_v4 to_camera;
    vu0_v4 burst_center;
    vu0_v4 p50;
    vu0_v4 v60;
    vu0_v4 p70;
    vu0_v4 p80;
    f32 camera_yaw;
    s32 count;
    s32 i;
    s32 j;
    s32 m;
    s32 spin;
    vu0_v4 *pos = (vu0_v4 *)(moby + 0x10);

    sphere = *pos;
    sphere.w = 2.0f;
    if (func_L39_005BE900(&sphere, 0, 48.0f) == 1) {
        func_L01_0034C300(*(void **)(moby + 0x68), func_0038CF00(pos, D_L39_0024DE80));
        D_L39_0024DE80[0].w28 = 0x21;
        D_L39_0024DE80[0].f20 = 0.1f;
        D_L39_0024DE80[0].w2C = 0;
    }
    func_L39_005B8978(moby, D_L39_00242930, pos, 0, 0, 0, -1, 0,
                      0.0f, 0.0f, 0.0f, 0.0f, 9.0f, 0.0f, 20.0f, 0, -1, 0, 0x1010001);
    vec_sub_ba(&to_camera, D_L39_0024DE80, pos);
    func_0038CF68(&to_camera, &to_camera, 0.5f);
    vec_add_ab(&burst_center, pos, &to_camera);
    *pos = burst_center;
    camera_yaw = func_0038D160(D_L39_0024DE80[0].pos.x - *(f32 *)(moby + 0x10),
                            D_L39_0024DE80[0].pos.y - *(f32 *)(moby + 0x14));

    count = 20;
    switch (detail) {
    case 2:
        count = 10;
        break;
    case 3:
        count = 5;
        break;
    case 4:
        count = 1;
        break;
    }
    spin = 1;
    for (i = 0; i < count; i++) {
        f32 a;
        f32 b;
        u8 *q;
        p50.x = burst_center.x + func_L39_005B4468(0.0f, 1.0f);
        spin = -spin;
        p50.y = burst_center.y + func_L39_005B4468(0.0f, 1.0f);
        p50.z = burst_center.z + func_L39_005B4468(0.0f, 1.0f);
        a = func_L39_005B4410(0.020000001f, 0.040000003f);
        b = func_L39_005B4468(0.0f, 1.3962634f);
        func_00382760(&v60, a, func_0038DAB8(camera_yaw, func_L39_005B4468(0.0f, 1.5707964f)), b);
        q = func_L01_004669B0(&p50, 0.0f, 1.0f, 1.01f, spin, 315000.0f, &v60, 0x7F60A0FF, 1);
        if (q != 0) {
            s32 r;
            u8 *data;
            r = func_L39_005B43C8(0x28, 0x46);
            q[9] = 0x44;
            *(s16 *)(q + 0xA) = (r * 5 + 2) / 6;
            data = q + 0x20;
            *(s32 *)(data + 4) = 3;
            r = func_L39_005B43C8(1, 10);
            data[0xA] = 0x40;
            *(f32 *)(data + 0x1C) = (r * 5 + 2) / 6;
            data[0xB] = q[0xA];
        }
    }

    count = 32;
    switch (detail) {
    case 2:
        count = 16;
        break;
    case 3:
        count = 8;
        break;
    case 4:
        count = 2;
        break;
    }
    for (j = 0; j < count; j++) {
        s32 k;
        s32 col;
        s32 r;
        f32 sz;
        f32 big;
        f32 sp;
        f32 yaw;
        u8 *q;
        k = func_L39_005B4468(2.0f, 5.0f);
        r = func_L39_005B43C8(0x32, 0x50);
        p50.x = burst_center.x + func_L39_005B4468(0.0f, 0.1f);
        p50.y = burst_center.y + func_L39_005B4468(0.0f, 0.1f);
        p50.z = burst_center.z + func_L39_005B4468(0.0f, 0.1f);
        sz = func_L39_005B4410(0.35f, 0.75f);
        sp = func_L39_005B4410(4.0f, 8.0f);
        yaw = func_0038DAB8(camera_yaw, func_L39_005B4468(0.0f, 1.3962634f));
        sp *= 0.020000001f;
        big = sz * 210000.0f;
        v60.x = func_0038D098(yaw) * sp;
        v60.y = func_0038D0B0(yaw) * sp;
        v60.z = 0.0f;
        v60.z = func_L39_005B4410(0.0f, 12.0f) * 0.020000001f;
        col = (r * 5 + 2) / 6;
        func_L01_0046FB40(&p50, &v60, col, 0x7F7F7F, k, 0x7F, 0x7F, big, 2100.0f, 0.00584f, 1);
        p70.x = p50.x + func_L39_005B4468(0.0f, 0.01f);
        p70.y = p50.y + func_L39_005B4468(0.0f, 0.01f);
        p70.z = p50.z + func_L39_005B4468(0.0f, 0.01f);
        func_L01_0046FB40(&p70, &v60, col, 0x7F7F7F, -k, 0x7F, 0x7F, big, 2100.0f, 0.00584f, 1);
        k *= 2;
        sz *= 6.0f;
        q = func_L01_0046FB40(&p50, &v60, col, 0x202080, -k, 0x30, 0x30, sz * 210000.0f, 4200.0f, 0.00584f, 1);
        if (q != 0) {
            q[2] = *D_L39_00296818[0x35];
        }
    }

    vec_sub_ba(&p50, D_L39_0024DE80, &burst_center);
    func_0038CF68(&p50, &p50, 1.0f);
    vec_add_ab(&burst_center, &burst_center, &p50);

    count = 20;
    switch (detail) {
    case 2:
        count = 10;
        break;
    case 3:
        count = 5;
        break;
    case 4:
        count = 1;
        break;
    }
    for (m = 0; m < count; m++) {
        s32 k;
        s32 r;
        f32 sz;
        u8 *q;
        func_L39_005BC330(&p70, &p70, 0);
        func_0038CE20(&v60, &p70, -(func_L39_005B4410(0.2f, 3.0f) * 0.020000001f));
        r = (func_L39_005B43C8(0x5A, 0xB4) * 5 + 2) / 6;
        k = func_L39_005B4468(1.0f, 2.0f);
        sz = func_L39_005B4410(0.5f, 1.5f) * 210000.0f;
        p80.x = burst_center.x + func_L39_005B4468(0.0f, 0.75f);
        p80.y = burst_center.y + func_L39_005B4468(0.0f, 0.75f);
        p80.z = burst_center.z + func_L39_005B4468(0.0f, 0.75f);
        q = func_L01_004669B0(&p80, 0.0f, 1.0f, 1.01f, k, sz, &v60, 0x7F202020, 1);
        if (q != 0) {
            u8 *data;
            *(s16 *)(q + 0xA) = r;
            q[3] = 0x44;
            q[9] = 0x44;
            data = q + 0x20;
            k = func_L39_005B43C8(7, 0xF);
            *(s32 *)(data + 4) = 3;
            data[0xA] = 0x7F;
            *(f32 *)(data + 0x1C) = (k * 5 + 2) / 6;
            data[0xB] = q[0xA];
        }
    }
}
/* localdecomp:end func_L39_0053FC50 */

/* localdecomp:start func_L39_00540570 */
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} Q_00540570;
typedef struct {
    f32 ang[6];
    u8 pad18[4];
    s16 h1C;
    s16 h1E;
    f32 f20;
    f32 f24;
    s16 h28;
    s16 h2A;
    f32 f2C;
    f32 f30;
    s16 h34;
    s16 h36;
    f32 f38;
    f32 f3C;
} V_00540570;
extern vu0_v4 D_L39_002432B0[4];
extern f32 func_0038CEA8(void *);
extern f32 func_0038CE68(void *, void *);
extern void func_003C4840(void *, void *, f32);
extern void func_0038D850(void *, void *, void *);
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038D028(void *, void *, void *);
extern void func_003D2DA0(void *, s32, s32);
extern f32 func_L01_004451D0(f32, f32, f32, f32, f32);
extern void func_0038CE90(void *, void *, void *);
extern s32 func_0038CB00(void *);
extern void func_003860A8(f32 *, void *);
extern void func_0038D890(void *, void *, void *, f32);

/* Returns the value a fraction t of the way from a to b. */
static __inline__ f32 lerp_00540570(f32 from, f32 to, f32 fraction) {
    return from + (to - from) * fraction;
}

/* Draw callback of an explosion flash: draws layered quads that spin and change size, a lens
   flare when the point is on screen, and a last quad just in front of the camera while its
   counter is set. */
void func_L39_00540570(u8 *moby) {
    Q_00540570 quad;
    vu0_v4 axes[4];
    vu0_v4 view_dir;
    vu0_v4 r;
    vu0_v4 camera_axes[4];
    vu0_v4 cam;
    vu0_v4 t2;
    V_00540570 *pvars;
    f32 distance;
    f32 near_fade;
    f32 dot;
    f32 size;
    f32 t;
    f32 k;
    f32 c;
    s32 color;
    s32 a;
    s32 i;

    vec_sub_ab(&view_dir, moby + 0x10, D_L39_0024DE80);
    pvars = *(V_00540570 **)(moby + 0x68);
    distance = func_0038CEA8(&view_dir);
    if (distance != 0.0f) {
        func_0038CE20(&view_dir, &view_dir, 1.0f / distance);
    }
    near_fade = 1.0f;
    if (distance < 11.0f) {
        if (distance <= 7.0f) {
            near_fade = 0.0f;
        } else {
            near_fade = (distance - 7.0f) * 0.25f;
        }
    }
    dot = func_0038CE68(&view_dir, moby + 0xC0);
    t = pvars->h1C * pvars->f20;
    size = lerp_00540570(20.0f, 2.0f, t);
    if (pvars->h1C < pvars->h28) {
        c = pvars->h1C * pvars->f2C;
        color = (s32)(c * 60.0f * dot * dot) << 24;
    } else {
        color = (s32)(dot * 60.0f * dot) << 24;
    }
    /* 1 */
    if (fabs_asm(pvars->ang[0]) > 1e-5f) {
        func_003C4840(&r, moby + 0xC0, pvars->ang[0]);
        func_0038D850(&axes[1], moby + 0xD0, &r);
        func_0038D850(&axes[2], moby + 0xE0, &r);
    } else {
        axes[1] = *(vu0_v4 *)(moby + 0xD0);
        axes[2] = *(vu0_v4 *)(moby + 0xE0);
    }
    axes[3] = *(vu0_v4 *)(moby + 0x10);
    func_0038CE20(&axes[0], moby + 0xC0, size);
    func_0038CE20(&axes[1], &axes[1], size);
    func_0038CE20(&axes[2], &axes[2], size);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    func_003D93B0(&quad, 0x38, 1, 0x80);
    quad.col[3] = color | 0x7F7F7F;
    quad.col[2] = color | 0x7F7F7F;
    quad.col[1] = color | 0x7F7F7F;
    quad.col[0] = color | 0x7F7F7F;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            func_0038D028(&quad.v[j], &D_L39_002432B0[j], axes);
        }
    }
    func_003D2DA0(&quad, 0, 0);
    /* 2 */
    if (fabs_asm(pvars->ang[0]) > 1e-5f) {
        func_003C4840(&r, moby + 0xC0, -pvars->ang[0]);
        func_0038D850(&axes[1], moby + 0xD0, &r);
        func_0038D850(&axes[2], moby + 0xE0, &r);
    } else {
        axes[1] = *(vu0_v4 *)(moby + 0xD0);
        axes[2] = *(vu0_v4 *)(moby + 0xE0);
    }
    axes[3] = *(vu0_v4 *)(moby + 0x10);
    func_0038CE20(&axes[0], moby + 0xC0, size);
    func_0038CE20(&axes[1], &axes[1], size);
    func_0038CE20(&axes[2], &axes[2], size);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            func_0038D028(&quad.v[j], &D_L39_002432B0[j], axes);
        }
    }
    func_003D2DA0(&quad, 0, 0);
    t = pvars->h1E * pvars->f24;
    size = lerp_00540570(4.0f, 1.0f, t);
    if (pvars->h1E < pvars->h2A) {
        c = func_L01_004451D0(1.0f, 0.0f, 1.0f, 2.0f, pvars->h1E * pvars->f30);
    } else {
        c = 1.0f;
    }
    color = (s32)(c * 255.0f * near_fade);
    a = (s32)(color * 0.2f) << 24;
    color <<= 24;
    quad.col[3] = a | 0xFFFFFF;
    quad.col[2] = a | 0xFFFFFF;
    quad.col[1] = a | 0xFFFFFF;
    quad.col[0] = a | 0xFFFFFF;
    /* 3 */
    if (fabs_asm(pvars->ang[1]) > 1e-5f) {
        func_003C4840(&r, moby + 0xC0, pvars->ang[1]);
        func_0038D850(&axes[1], moby + 0xD0, &r);
        func_0038D850(&axes[2], moby + 0xE0, &r);
    } else {
        axes[1] = *(vu0_v4 *)(moby + 0xD0);
        axes[2] = *(vu0_v4 *)(moby + 0xE0);
    }
    k = size * 1.5f;
    func_0038CE20(&axes[0], moby + 0xC0, k);
    func_0038CE20(&axes[1], &axes[1], k);
    func_0038CE20(&axes[2], &axes[2], k);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            func_0038D028(&quad.v[j], &D_L39_002432B0[j], axes);
        }
    }
    func_003D2DA0(&quad, 0, 0);
    a = (s32)(c * 255.0f * near_fade * 1.5f);
    if (a > 255) {
        a = 255;
    }
    func_003D93B0(&quad, 0x39, 1, 0x80);
    camera_axes[3] = *(vu0_v4 *)(moby + 0x10);
    quad.col[3] = (a << 24) | 0xFFFFFF;
    quad.col[2] = (a << 24) | 0xFFFFFF;
    quad.col[1] = (a << 24) | 0xFFFFFF;
    quad.col[0] = (a << 24) | 0xFFFFFF;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    /* 4 */
    if (fabs_asm(pvars->ang[2]) > 1e-5f) {
        func_003C4840(&r, moby + 0xC0, pvars->ang[2]);
        func_0038D850(&axes[1], moby + 0xD0, &r);
        func_0038D850(&axes[2], moby + 0xE0, &r);
    } else {
        axes[1] = *(vu0_v4 *)(moby + 0xD0);
        axes[2] = *(vu0_v4 *)(moby + 0xE0);
    }
    k = size * 1.25f;
    func_0038CE20(&axes[0], moby + 0xC0, k);
    func_0038CE20(&axes[1], &axes[1], k);
    func_0038CE20(&axes[2], &axes[2], k);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            func_0038D028(&quad.v[j], &D_L39_002432B0[j], axes);
        }
    }
    func_003D2DA0(&quad, 0, 0);
    /* 5 */
    if (fabs_asm(pvars->ang[3]) > 1e-5f) {
        func_003C4840(&r, moby + 0xC0, pvars->ang[3]);
        func_0038D850(&axes[1], moby + 0xD0, &r);
        func_0038D850(&axes[2], moby + 0xE0, &r);
    } else {
        axes[1] = *(vu0_v4 *)(moby + 0xD0);
        axes[2] = *(vu0_v4 *)(moby + 0xE0);
    }
    axes[3] = *(vu0_v4 *)(moby + 0x10);
    func_0038CE20(&axes[0], moby + 0xC0, size);
    func_0038CE20(&axes[1], &axes[1], size);
    func_0038CE20(&axes[2], &axes[2], size);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            func_0038D028(&quad.v[j], &D_L39_002432B0[j], axes);
        }
    }
    func_003D2DA0(&quad, 0, 0);
    quad.col[3] = color | 0xFFFFFF;
    quad.col[2] = color | 0xFFFFFF;
    quad.col[1] = color | 0xFFFFFF;
    quad.col[0] = color | 0xFFFFFF;
    vec_sub_ab(&r, D_L39_0024DE80, moby + 0x10);
    func_0038CF68(&r, &r, 0.25f);
    vec_add_ba(&axes[3], moby + 0x10, &r);
    {
        vu0_v4 *b = camera_axes;
        func_L39_005BC330(&b[3], &cam, 1);
        vec_sub_ba(&b[0], D_L39_0024DE80, &axes[3]);
        func_0038CF68(&b[0], &b[0], 1.0f);
        func_0038CE90(&b[1], &b[0], &cam);
        func_0038CF68(&b[1], &b[1], 1.0f);
        func_0038CE90(&b[2], &b[1], &b[0]);
    }    /* 6 */
    if (fabs_asm(pvars->ang[4]) > 1e-5f) {
        func_003C4840(&t2, &camera_axes[0], pvars->ang[4]);
        func_0038D850(&axes[1], &camera_axes[1], &t2);
        func_0038D850(&axes[2], &camera_axes[2], &t2);
    } else {
        axes[1] = camera_axes[1];
        axes[2] = camera_axes[2];
    }
    func_0038CE20(&axes[0], &camera_axes[0], size);
    func_0038CE20(&axes[1], &axes[1], size);
    func_0038CE20(&axes[2], &axes[2], size);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            func_0038D028(&quad.v[j], &D_L39_002432B0[j], axes);
        }
    }
    func_003D2DA0(&quad, 0, 0);

    /* 7 */
    if (fabs_asm(pvars->ang[5]) > 1e-5f) {
        func_003C4840(&t2, &camera_axes[0], pvars->ang[5]);
        func_0038D850(&axes[1], &camera_axes[1], &t2);
        func_0038D850(&axes[2], &camera_axes[2], &t2);
    } else {
        axes[1] = camera_axes[1];
        axes[2] = camera_axes[2];
    }
    k = size * 0.75f;
    func_0038CE20(&axes[0], &camera_axes[0], k);
    func_0038CE20(&axes[1], &axes[1], k);
    func_0038CE20(&axes[2], &axes[2], k);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            func_0038D028(&quad.v[j], &D_L39_002432B0[j], axes);
        }
    }
    func_003D2DA0(&quad, 0, 0);

    a = (s32)((f32)((color >> 24) & 0xFF) * 0.2f) << 24;
    func_003D93B0(&quad, 0x38, 1, 0x80);
    quad.col[3] = a | 0xFFFFFF;
    quad.col[2] = a | 0xFFFFFF;
    quad.col[1] = a | 0xFFFFFF;
    quad.col[0] = a | 0xFFFFFF;
    /* 8 */
    if (fabs_asm(pvars->ang[1]) > 1e-5f) {
        func_003C4840(&t2, &camera_axes[0], pvars->ang[1]);
        func_0038D850(&axes[1], &camera_axes[1], &t2);
        func_0038D850(&axes[2], &camera_axes[2], &t2);
    } else {
        axes[1] = camera_axes[1];
        axes[2] = camera_axes[2];
    }
    k = size * 1.5f;
    func_0038CE20(&axes[0], &camera_axes[0], k);
    func_0038CE20(&axes[1], &axes[1], k);
    func_0038CE20(&axes[2], &axes[2], k);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            func_0038D028(&quad.v[j], &D_L39_002432B0[j], axes);
        }
    }
    func_003D2DA0(&quad, 0, 0);
    if (func_0038CB00(&pvars->h36) == 0) {
        func_003860A8(&t2.x, moby + 0x10);
        if (28492.0f <= t2.x && t2.x <= 37082.0f && 28492.0f <= t2.y && t2.y <= 37082.0f) {
            vu0_v4 ax;
            f32 w[4];
            vu0_v4 off;
            vu0_v4 sd;
            vu0_v4 o;
            vu0_v4 o2;
            vu0_q pp;
            f32 one;
            f32 W;
            f32 iW;
            f32 rx;
            f32 ry;
            f32 u;
            f32 mn;
            t2.x -= 28492.0f;
            t2.y -= 28492.0f;
            one = 1.0f;
            W = 8590.0f;
            iW = 1.0f / 8590.0f;
            c = pvars->h36 * pvars->f38;
            color = (s32)(c * 64.0f) << 24;
            func_0038D890(&ax, &cam, &view_dir, 0.7853982f);
            func_003D93B0(&quad, 0xB, 1, 0x80);
            quad.u70 = 5;
            quad.uv[0][0] = 0.0f;
            quad.uv[0][1] = 1.0f;
            quad.uv[1][0] = 1.0f;
            quad.uv[1][1] = 1.0f;
            quad.uv[2][0] = 0.0f;
            quad.uv[2][1] = 0.0f;
            quad.uv[3][0] = 1.0f;
            quad.uv[3][1] = 0.0f;
            quad.col[1] = 0x104050;
            quad.col[0] = 0x104050;
            quad.col[3] = color | 0x104050;
            quad.col[2] = color | 0x104050;
            mn = t2.x < t2.y ? t2.x : t2.y;
            u = mn * iW;
            if (u < 0.5f) {
                w[3] = lerp_00540570(0.0f, one, u * 2.0f);
            } else {
                w[3] = lerp_00540570(one, 6.0f, (u - 0.5f) * 2.0f);
            }
            ry = W - t2.y;
            mn = t2.x < ry ? t2.x : ry;
            u = mn * iW;
            if (u < 0.5f) {
                w[2] = lerp_00540570(0.0f, 1.0f, u * 2.0f);
            } else {
                w[2] = lerp_00540570(1.0f, 6.0f, (u - 0.5f) * 2.0f);
            }
            rx = W - t2.x;
            mn = rx < ry ? rx : ry;
            u = mn * iW;
            if (u < 0.5f) {
                w[1] = lerp_00540570(0.0f, 1.0f, u * 2.0f);
            } else {
                w[1] = lerp_00540570(1.0f, 6.0f, (u - 0.5f) * 2.0f);
            }
            mn = rx < t2.y ? rx : t2.y;
            u = mn * iW;
            if (u < 0.5f) {
                w[0] = lerp_00540570(0.0f, 1.0f, u * 2.0f);
            } else {
                w[0] = lerp_00540570(1.0f, 6.0f, (u - 0.5f) * 2.0f);
            }
            func_0038CF68(&off, &view_dir, 2.0f);
            for (i = 0; i < 4; i++) {
                func_0038CF68(&ax, &ax, w[i]);
                func_0038CE90(&sd, &view_dir, &ax);
                func_0038CF68(&sd, &sd, 0.01f);
                vec_add_ba(&o, D_L39_0024DE80, &off);
                vec_sub_ba(&o2, &o, moby + 0x10);
                __asm__("lqc2 %0, %1" : "=j"(pp) : "m"(*(vu0_v4 *)(moby + 0x10)));
                vec_add_ba(&quad.v[0], &o, &sd);
                vec_sub_ab(&quad.v[1], &o, &sd);
                {
                    vu0_q qa, qr;
                    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(ax));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(pp), "j"(qa));
                    __asm__("sqc2 %1, %0" : "=m"(o) : "j"(qr));
                }
                vec_add_ba(&o, &o2, &o);
                func_0038CE20(&sd, &sd, 5.0f);
                vec_add_ab(&quad.v[2], &o, &sd);
                vec_sub_ab(&quad.v[3], &o, &sd);
                func_003D2DA0(&quad, 0, 0);
                if (i < 3) {
                    func_0038D890(&ax, &ax, &view_dir, 1.5707964f);
                }
            }
        }
    }
    if (pvars->h34 != 0) {
        vu0_v4 dd;
        vu0_v4 o;
        vu0_v4 sx;
        vu0_v4 sy;
        vu0_v4 o2;
        c = pvars->h34 * pvars->f3C;
        func_003D93B0(&quad, 0xB, 4, 0x80);
        quad.col[3] = ((s32)(c * 255.0f) << 24) | 0x808080;
        quad.col[2] = ((s32)(c * 255.0f) << 24) | 0x808080;
        quad.col[1] = ((s32)(c * 255.0f) << 24) | 0x808080;
        quad.col[0] = ((s32)(c * 255.0f) << 24) | 0x808080;
        quad.uv[0][0] = 0.0f;
        quad.uv[0][1] = 0.0f;
        quad.uv[1][0] = 0.0f;
        quad.uv[1][1] = 1.0f;
        quad.uv[2][0] = 1.0f;
        quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = 1.0f;
        quad.uv[3][1] = 1.0f;
        vec_sub_ba(&t2, moby + 0x10, D_L39_0024DE80);
        func_0038CF68(&dd, &t2, 0.1f);
        vec_add_ba(&o, D_L39_0024DE80, &dd);
        func_0038CE90(&sx, &t2, &cam);
        func_0038CF68(&sx, &sx, 0.075f);
        func_0038CE90(&sy, &sx, &t2);
        func_0038CF68(&sy, &sy, 0.075f);
        vec_add_ba(&o2, &o, &sy);
        vec_add_ab(&quad.v[0], &o2, &sx);
        vec_sub_ab(&quad.v[1], &o2, &sx);
        vec_sub_ab(&o2, &o, &sy);
        vec_add_ab(&quad.v[2], &o2, &sx);
        vec_sub_ab(&quad.v[3], &o2, &sx);
        func_003D2DA0(&quad, 0, 0);
    }
}
/* localdecomp:end func_L39_00540570 */
