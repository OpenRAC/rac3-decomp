#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

typedef struct Vars_3E9BA8 {
    f32 roll_a;
    f32 roll_b;
    u8 pad8[0x2C - 0x8];
    f32 beam_length;
    u8 pad30[0xC50 - 0x30];
    vu0_v4 beams[12];
    f32 beam_spin[12];
    f32 beam_scroll;
} Vars_3E9BA8;

/* localdecomp:start func_L20_003E9AC0 */
extern f32 func_0038CF38(f32 *, f32 *);
extern f32 D_L20_001E2E80[];
__asm__(".extern D_L20_001E2E80, 16");
extern f32 func_003C4138(f32 *, f32, f32);
extern f32 D_L20_001DF210;
__asm__(".extern D_L20_001DF210, 4");
extern void func_L20_003E8288(u8 *a0, f32 size);
extern f32 D_L20_001DF178;
__asm__(".extern D_L20_001DF178, 4");
extern s32 D_L20_001DF170;
__asm__(".extern D_L20_001DF170, 4");
extern s32 D_L20_001DF174;
__asm__(".extern D_L20_001DF174, 4");
extern f32 D_L20_001DF17C;
__asm__(".extern D_L20_001DF17C, 4");
extern f32 D_L20_001DF180;
__asm__(".extern D_L20_001DF180, 4");
extern f32 D_L20_001DF184;
__asm__(".extern D_L20_001DF184, 4");
extern u32 D_L20_001DF188;
__asm__(".extern D_L20_001DF188, 4");
extern u32 D_L20_001DF18C;
__asm__(".extern D_L20_001DF18C, 4");
extern f32 D_L20_001DF220;
__asm__(".extern D_L20_001DF220, 4");
extern s32 D_L20_001DF218;
__asm__(".extern D_L20_001DF218, 4");
extern s32 D_L20_001DF21C;
__asm__(".extern D_L20_001DF21C, 4");
extern f32 D_L20_001DF224;
__asm__(".extern D_L20_001DF224, 4");
extern f32 D_L20_001DF228;
__asm__(".extern D_L20_001DF228, 4");
extern f32 D_L20_001DF22C;
__asm__(".extern D_L20_001DF22C, 4");
extern u32 D_L20_001DF230;
__asm__(".extern D_L20_001DF230, 4");
extern u32 D_L20_001DF234;
__asm__(".extern D_L20_001DF234, 4");
extern f32 D_L20_001DF23C;
__asm__(".extern D_L20_001DF23C, 4");
extern f32 D_L20_001DF240;
__asm__(".extern D_L20_001DF240, 4");
extern s32 D_L20_001D66B0;
__asm__(".extern D_L20_001D66B0, 16");
extern void func_L01_00404808(void (*)(void *), void *);

/* Draw callback of the green energy orb: eases the warp quad's size according to the camera's
   flat distance (0 within 1 unit, 0.5 up to 2, otherwise 2) and draws it. */
void func_L20_003E9AC0(u8 *moby) {
    f32 camera_distance = func_0038CF38((f32 *)(moby + 0x10), D_L20_001E2E80);
    if (camera_distance <= 2.0f && 1.0f < camera_distance) {
        func_003C4138(&D_L20_001DF210, 0.5f, 0.2f);
    } else if (camera_distance <= 1.0f) {
        func_003C4138(&D_L20_001DF210, 0.0f, 0.2f);
    } else {
        func_003C4138(&D_L20_001DF210, 2.0f, 0.1f);
    }
    func_L20_003E8288(moby, D_L20_001DF210);
}
/* localdecomp:end func_L20_003E9AC0 */

/* localdecomp:start func_L20_003E9BA8 */
/* PAL port of the NTSC-U match src/us/levels/func_L20_003E7C98.c */
#include "vu0.h"

extern f32 D_L20_001DF220;
__asm__(".extern D_L20_001DF220, 4");
extern s32 D_L20_001DF218;
__asm__(".extern D_L20_001DF218, 4");
extern s32 D_L20_001DF21C;
__asm__(".extern D_L20_001DF21C, 4");
extern f32 D_L20_001DF224;
__asm__(".extern D_L20_001DF224, 4");
extern f32 D_L20_001DF228;
__asm__(".extern D_L20_001DF228, 4");
extern f32 D_L20_001DF22C;
__asm__(".extern D_L20_001DF22C, 4");
extern u32 D_L20_001DF230;
__asm__(".extern D_L20_001DF230, 4");
extern u32 D_L20_001DF234;
__asm__(".extern D_L20_001DF234, 4");
extern u8 D_L20_001E2E00[];
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_003D9508(void *v, s32 id, u32 col, s32 e, f32 a, f32 b, f32 c);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0040A8C0(u128_t *a, u128_t *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3, f32 e, f32 f, f32 g);

/* Draw callback of the green energy orb: three camera-facing glow quads with a pulsing color,
   and twelve beams from its center that turn about the line to the camera and lengthen up to 2.5
   units. */
void func_L20_003E9BA8(u8 *moby) {
    vu0_v4 to_camera;
    vu0_v4 beam_end;
    vu0_v4 beam_start;
    Vars_3E9BA8 *pvars;
    s32 i;
    s32 color;

    pvars = *(Vars_3E9BA8 **)(moby + 0x68);
    color = func_0038DBD8(D_L20_001DF218, D_L20_001DF21C, func_0038D0B0(D_L20_001DF220) * 0.5f + 0.5f);
    D_L20_001DF220 = func_0038DAB8(D_L20_001DF220, func_003824E0(D_L20_001DF224, D_L20_001DF228) * 0.017453292f * 0.020000001f);
    func_003D9508(moby + 0x10, 0x43, color, 1, 2.25f, -0.1f, pvars->roll_a);
    func_003D9508(moby + 0x10, 0x31, 0x7FFFFFFF, 1, 1.0f, 0.0f, -pvars->roll_b);
    func_003D9508(moby + 0x10, 0x4B, 0xDFFFFFFF, 3, 2.0f, 0.025f, -pvars->roll_a);
    for (i = 0; i < 12; i++) {
        vec_sub_ab(&to_camera, &D_L20_001E2E00, moby + 0x10);
        func_0038D890(&pvars->beams[i], &pvars->beams[i], &to_camera, pvars->beam_spin[i]);
        pvars->beam_length = pvars->beam_length + 0.03f;
        if (pvars->beam_length > 2.5f) {
            pvars->beam_length = 2.5f;
        }
        func_0038CF68(&pvars->beams[i], &pvars->beams[i], pvars->beam_length);
        vec_add_ab(&beam_end, &pvars->beams[i], moby + 0x10);
        beam_start = *(vu0_v4 *)(moby + 0x10);
        func_L01_0040A8C0(&beam_end, &beam_start, 0x12, 1, D_L20_001DF230, D_L20_001DF230, D_L20_001DF234, D_L20_001DF234, D_L20_001DF22C, 3.0f, pvars->beam_scroll);
    }
    pvars->beam_scroll = pvars->beam_scroll - func_003824E0(0.025f, 0.035f);
    if (pvars->beam_scroll <= -8.0f) {
        pvars->beam_scroll = pvars->beam_scroll + 8.0f;
    }
}
/* localdecomp:end func_L20_003E9BA8 */

/* localdecomp:start func_L20_003E9E38 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003E9E38;

typedef struct {
    f32 roll_a;                     /* 0x000 */
    f32 roll_b;                     /* 0x004 */
    u8 pad8[0xC - 0x8];
    f32 fC;                         /* 0x00C */
    u8 pad10[0x14 - 0x10];
    s16 rebuild_time;               /* 0x014 */
    s16 repeat;                     /* 0x016 */
    s16 h18;                        /* 0x018 */
    s16 h1A;                        /* 0x01A */
    s32 first_time;                 /* 0x01C */
    s16 timer;                      /* 0x020 */
    s16 bolt_frames_left;           /* 0x022 */
    u8 pad24[0x2C - 0x24];
    f32 beam_length;                        /* 0x02C */
    u8 pad30[0xC50 - 0x30];
    V4_003E9E38 beams[12];          /* 0xC50 */
    f32 beam_spin[12];              /* 0xD10 */
} S_003E9E38;

extern f32 func_0038DAB8(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_00382538(void);
extern s32 func_0038CB00(void *);
extern void func_00382580(void *, f32, f32);
extern u8 *func_L01_004735F0(void *, void *, s32, f32);
extern void func_L01_00404A10(void *, void *);
extern void func_L20_003E84B0(u8 *);
extern void func_L20_003E8E68(u8 *m);
extern void func_L20_003E90C0(u8 *);
extern void func_L20_003E9BA8(u8 *obj);
extern void func_L20_003E9AC0(u8 *p);
__asm__(".extern D_L20_001E2E00, 16");
extern s32 D_L20_001DF20C;
__asm__(".extern D_L20_001DF20C, 4");

/* d.xyz = qa - *b, with qa already in a VU0 register */
static __inline__ void sub_003E9E38(void *dst, vu0_q a_quad, void *b_ptr) {
    vu0_q b_quad, result;
    __asm__("lqc2 %0, %1" : "=j"(b_quad) : "m"(*(vu0_v4 *)b_ptr));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(result) : "j"(a_quad), "j"(b_quad));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dst) : "j"(result));
}

/* Update of the green energy orb: like the red orb's (func_L20_003E7D00) but it fires nothing
   and has no lifetime limit of its own. Rebuilds its lightning on a timer, sheds green and white
   rays into its center and registers its draw callbacks. */
void func_L20_003E9E38(u8 *moby) {
    S_003E9E38 *pvars = *(S_003E9E38 **)(moby + 0x68);
    V4_003E9E38 point;
    V4_003E9E38 dir;
    s32 i;
    s32 j;
    s32 k;
    u8 *particle;
    u8 state;

    pvars->roll_a = func_0038DAB8(pvars->roll_a, 0.03490659f);
    pvars->roll_b = func_0038DAB8(pvars->roll_b, 0.10471976f);
    state = moby[0x20];
    switch (state) {
    case 0:
        for (i = 0; i < 12; i++) {
            pvars->beam_spin[i] = func_003824E0(0.017453294f, 0.05235988f);
            pvars->beam_length = 2.0f;
            point.x = func_0038D098(*(f32 *)(moby + 0xF8));
            point.y = func_0038D0B0(*(f32 *)(moby + 0xF8));
            point.z = 0.0f;
            vec_sub_ab(&dir, ((f32 *)&D_L20_001E2E00), moby + 0x10);
            func_0038CF68(&dir, &dir, 1.0f);
            func_0038CE90(&pvars->beams[i], &point, &dir);
            func_0038CF68(&pvars->beams[i], &pvars->beams[i], pvars->beam_length);
            func_0038D890(&pvars->beams[i], &pvars->beams[i], &dir, func_00382538());
        }
        func_L20_003E84B0(moby);
        pvars->timer = (pvars->first_time * 5 + 2) / 6;
        moby[0x20] = 2;
        pvars->fC = 2.5f;
        pvars->h18 = 1;
        pvars->h1A = 1;
        break;
    case 2:
        if (func_0038CB00(&pvars->timer) != 0) {
            moby[0x20] = 3;
            pvars->timer = (pvars->rebuild_time * 5 + 2) / 6;
            func_L20_003E84B0(moby);
        }
        break;
    case 3:
        if (func_0038CB00(&pvars->timer) != 0) {
            if (pvars->repeat != 0) {
                moby[0x20] = 2;
                pvars->timer = 4;
            } else {
                pvars->timer = 4;
            }
        } else if (pvars->bolt_frames_left == 0) {
            func_L20_003E84B0(moby);
        }
        break;
    }
    for (j = 0; j < 1; j++) {
        vu0_q qp;

        func_00382580(&point, 0.025f, 0.15f);
        vec_add_ba(&point, &point, moby + 0x10);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)(moby + 0x10)));
        sub_003E9E38(&dir, qp, &point);
        func_0038CF68(&dir, &dir, 0.015000001f);
        particle = func_L01_004735F0(&point, &dir, 0xC, 3.0f);
        if (particle != 0) {
            *(u32 *)(particle + 4) = 0xFF20FF20;
        }
    }
    for (k = 0; k < 1; k++) {
        vu0_q qp;

        func_00382580(&point, 0.025f, 0.15f);
        vec_add_ba(&point, &point, moby + 0x10);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)(moby + 0x10)));
        sub_003E9E38(&dir, qp, &point);
        func_0038CF68(&dir, &dir, 0.015000001f);
        particle = func_L01_004735F0(&point, &dir, 0xC, 1.5f);
        if (particle != 0) {
            *(u32 *)(particle + 4) = 0x7FFFFFFF;
        }
    }
    func_L01_00404A10(func_L20_003E9AC0, moby);
    func_L01_00404A10(func_L20_003E9BA8, moby);
    if (pvars->bolt_frames_left != 0) {
        func_L20_003E8E68(moby);
        if (D_L20_001DF20C < pvars->bolt_frames_left) {
            func_L01_00404A10(func_L20_003E90C0, moby);
        }
    }
}
/* localdecomp:end func_L20_003E9E38 */

/* localdecomp:start func_L20_003EA258 */
/* PAL port of the NTSC-U match src/us/levels/func_L20_003E8318.c */
#include "vu0.h"

extern f32 D_L20_001DF23C;
__asm__(".extern D_L20_001DF23C, 4");
extern f32 D_L20_001DF240;
__asm__(".extern D_L20_001DF240, 4");
extern s32 D_L20_001D66B0;
__asm__(".extern D_L20_001D66B0, 16");
extern void func_L20_003EA488(void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_003C2880(void *);
extern void func_L01_00404808(void (*)(void *), void *);
extern u8 *func_00382348(s32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);

/* Update of the expanding shockwave ring (probably the one func_L20_003EAA70 spawns). Each frame
   it grows the radius, removes the moby past the maximum, and otherwise registers the draw
   callback and collides twelve chords of the circle with a damage record. */
void func_L20_003EA258(u8 *moby) {
    u8 damage_info[0x30];
    vu0_v4 prev_point;
    vu0_v4 point;
    u8 *pvars;
    u8 *owner_record;
    f32 angle;
    f32 step;
    f32 damage;
    s32 i;

    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        *(vu0_q *)pvars = *(vu0_q *)(moby + 0x10);
        moby[0x20] = 3;
        *(s32 *)(pvars + 0x18) = 17;
        break;
    case 3:
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
        if (*(f32 *)(pvars + 0x1C) > D_L20_001DF23C) {
            func_003C2880(moby);
            return;
        }
        func_L01_00404808(func_L20_003EA488, moby);
        step = D_L20_001DF240 * 0.020000001f;
        *(f32 *)(pvars + 0x1C) = *(f32 *)(pvars + 0x1C) + step;
        *(f32 *)(pvars + 0x20) = *(f32 *)(pvars + 0x20) + step;
        damage = 2.0f;
        if (*(s32 *)(moby + 0xB8) != 0) {
            owner_record = func_00382348(*(s32 *)(moby + 0xB8));
            if (owner_record != 0) {
                damage = (f32)owner_record[0x16];
            }
        }
        func_L01_00446760(damage_info, moby, 0x08000001, damage, &D_L20_001D66B0);
        angle = 0.0f;
        prev_point.x = func_0038D098(angle) * *(f32 *)(pvars + 0x1C);
        prev_point.y = func_0038D0B0(angle) * *(f32 *)(pvars + 0x1C);
        prev_point.z = 0.0f;
        angle = 0.5235988f;
        vec_add_ba(&prev_point, &prev_point, moby + 0x10);
        for (i = 11; i >= 0; i--) {
            point.x = func_0038D098(angle) * *(f32 *)(pvars + 0x1C);
            point.y = func_0038D0B0(angle) * *(f32 *)(pvars + 0x1C);
            point.z = 0.0f;
            vec_add_ba(&point, &point, moby + 0x10);
            func_003D3CB0(&prev_point, &point, 9, moby, damage_info);
            angle = func_0038DAB8(angle, 0.5235988f);
            prev_point = point;
        }
        break;
    }
}
/* localdecomp:end func_L20_003EA258 */

/* localdecomp:start func_L20_003EA488 */
/* Three quads rotate through 24 steps, first with a fading colour and then
 * with a fixed colour. Each pass has its own quad index. The draw mode,
 * blend and FIX arguments follow the pattern in func_L20_003E90C0. */
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} Q_003EA488;
/* Two interleaved UV columns. The assembler uses the size hint for
 * the first column while the compiler addresses the second via $gp. */
extern f32 D_L20_001DF23C;
/* The unsuffixed names also refer to different NTSC-U globals. */
extern s32 D_L20_001DF244_003EA488, D_L20_001DF24C_003EA488;
extern s32 D_L20_001DF248, D_L20_001DF250, D_L20_001DF254;
extern f32 D_L20_001DF258;
extern f32 D_L20_001DF260[];
__asm__(".extern D_L20_001DF260, 4");
extern f32 D_L20_001DF264[] __attribute__((section(".sdata")));
__asm__(".extern D_L20_001DF23C, 4");
__asm__(".extern D_L20_001DF244_003EA488, 4");
__asm__(".extern D_L20_001DF248, 4");
__asm__(".extern D_L20_001DF24C_003EA488, 4");
__asm__(".extern D_L20_001DF250, 4");
__asm__(".extern D_L20_001DF254, 4");
__asm__(".extern D_L20_001DF258, 4");

void func_L20_003EA488(void *moby_ptr) {
    void func_0038D570(void *, void *);
    void func_0038D328(void *, void *);
    unsigned long func_00389598(s32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    void func_0038D5F0(void *, void *, void *);
    extern void func_003D2DA0(void *, void *, s32);
    extern void func_003D93B0(void *, s32, s32, s32);
    Q_003EA488 quads[3];
    vu0_v4 matrix[4], step_matrix[4];
    vu0_v4 step_angles, edge_start, edge_end;
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 fade, phase;
    s32 i, j, k, step, color, quad_index;
    s32 mode = 1;
    s32 blend = 3;
    s32 fix = 0x80;

    *(vu0_q *)&step_angles = 0;
    step_angles.z = 0.2617994f;
    func_0038D570(matrix, *(u8 **)(moby + 0xB8) + 0xC0);
    *(vu0_q *)&matrix[3] = *(vu0_q *)(moby + 0x10);
    matrix[3].w = 1.0f;
    func_0038D328(step_matrix, &step_angles);
    fade = (D_L20_001DF23C - *(f32 *)(pvars + 0x1C)) * 0.5f;
    phase = *(f32 *)(pvars + 0x20) - (s32)*(f32 *)(pvars + 0x20);
    if (fade > 1.0f) fade = 1.0f;
    else if (fade < 0.0f) fade = 0.0f;
    for (i = 0; i < 3; i++) {
        f32 angle, nextAngle, radius, off;
        quads[i].u78 = func_00389598(D_L20_001DF24C_003EA488);
        quads[i].u80 = 0xFF9000000260UL;
        quads[i].u70 = 5;
        quads[i].gif = ((unsigned long)D_L20_001DF250 << 2) | ((unsigned long)D_L20_001DF254 << 6) | (0x8000UL << 24);
        radius = *(f32 *)(pvars + 0x1C) - i * 0.05f;
        angle = i * 0.08726646f;
        nextAngle = func_0038DAB8(angle, 0.2617994f);
        edge_start.x = func_0038D098(angle) * radius;
        edge_start.y = func_0038D0B0(angle) * radius;
        edge_start.z = 0;
        edge_start.w = 1;
        edge_end.x = func_0038D098(nextAngle) * radius;
        edge_end.y = func_0038D0B0(nextAngle) * radius;
        edge_end.z = 0;
        edge_end.w = 1;
        off = phase * (D_L20_001DF258 + func_L01_00443A18(0.2f, 0.6f));
        *(vu0_q *)&quads[i].v[0] = *(vu0_q *)&edge_start;
        quads[i].v[0].z = off;
        *(vu0_q *)&quads[i].v[1] = *(vu0_q *)&edge_start;
        quads[i].v[1].z = -off;
        *(vu0_q *)&quads[i].v[2] = *(vu0_q *)&edge_end;
        quads[i].v[2].z = off;
        *(vu0_q *)&quads[i].v[3] = *(vu0_q *)&edge_end;
        quads[i].v[3].z = -off;
        color = func_0038DBD8(D_L20_001DF248, D_L20_001DF244_003EA488, (1.0f - phase) * fade);
        for (j = 0; j < 4; j++) {
            quads[i].col[j] = color;
            quads[i].uv[j][0] = D_L20_001DF260[j * 2];
            quads[i].uv[j][1] = D_L20_001DF264[j * 2];
        }
        phase = phase >= 0.666f ? phase + -0.666f : phase + 0.333f;
    }

    for (step = 0; step < 24; step++) {
        func_0038D5F0(matrix, matrix, step_matrix);
        func_003D2DA0(&quads[0], matrix, mode);
        func_003D2DA0(&quads[1], matrix, mode);
        func_003D2DA0(&quads[2], matrix, mode);
    }

    for (quad_index = 0; quad_index < 3; quad_index++) {
        f32 angle, nextAngle, radius, off;
        func_003D93B0(&quads[quad_index], D_L20_001DF24C_003EA488, blend, fix);
        radius = *(f32 *)(pvars + 0x1C) - quad_index * 0.05f;
        angle = quad_index * 0.08726646f;
        nextAngle = func_0038DAB8(angle, 0.2617994f);
        edge_start.x = func_0038D098(angle) * radius;
        edge_start.y = func_0038D0B0(angle) * radius;
        edge_start.z = 0;
        edge_start.w = 1;
        edge_end.x = func_0038D098(nextAngle) * radius;
        edge_end.y = func_0038D0B0(nextAngle) * radius;
        edge_end.z = 0;
        edge_end.w = 1;
        off = phase * 0.75f;
        *(vu0_q *)&quads[quad_index].v[0] = *(vu0_q *)&edge_start;
        quads[quad_index].v[0].z = off;
        *(vu0_q *)&quads[quad_index].v[1] = *(vu0_q *)&edge_start;
        quads[quad_index].v[1].z = -off;
        *(vu0_q *)&quads[quad_index].v[2] = *(vu0_q *)&edge_end;
        quads[quad_index].v[2].z = off;
        *(vu0_q *)&quads[quad_index].v[3] = *(vu0_q *)&edge_end;
        quads[quad_index].v[3].z = -off;
        for (k = 0; k < 4; k++) {
            quads[quad_index].col[k] = 0x7F7F7F7F;
            quads[quad_index].uv[k][0] = D_L20_001DF260[k * 2];
            quads[quad_index].uv[k][1] = D_L20_001DF264[k * 2];
        }
        phase = phase >= 0.666f ? phase + -0.666f : phase + 0.333f;
    }

    for (step = 0; step < 24; step++) {
        func_0038D5F0(matrix, matrix, step_matrix);
        func_003D2DA0(&quads[0], matrix, mode);
        func_003D2DA0(&quads[1], matrix, mode);
        func_003D2DA0(&quads[2], matrix, mode);
    }
}
/* localdecomp:end func_L20_003EA488 */

/* localdecomp:start func_L20_003EAA70 */
typedef struct M_003EAA70 {
    u8 pad0[0x10];
    vu0_q pos;                      /* 0x10 */
    s8 state;                       /* 0x20 */
    u8 pad21[0x2C - 0x21];
    f32 scale;                      /* 0x2C */
    u8 b30;                         /* 0x30 */
    u8 b31;                         /* 0x31 */
    u16 h32;                        /* 0x32 */
    u8 pad34[0x38 - 0x34];
    unsigned long d38;              /* 0x38 */
    u8 pad40[0x68 - 0x40];
    void *pvar;                     /* 0x68 */
    u8 pad6C[0xB8 - 0x6C];
    struct M_003EAA70 *parent;      /* 0xB8 */
    u8 padBC[0xF8 - 0xBC];
    f32 rotz;                       /* 0xF8 */
} M_003EAA70;

typedef struct {
    vu0_q pos;                      /* 0x00 */
    u8 pad10[0x18 - 0x10];
    s32 i18;                        /* 0x18 */
    f32 f1C;                        /* 0x1C */
    u8 pad20[0x30 - 0x20];
    vu0_q dir;                      /* 0x30 */
} V_003EAA70;

extern u8 *func_003C24B0(s32, s32);
extern f32 func_0038D160(f32, f32);
extern u8 *func_00382348(s32);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);
extern void func_L01_00446780(void *, void *, f32, s32, f32, f32, s32, s32, s32);

/* Spawns a shockwave ring (class 0x1D26) at `pos` for `parent`, with radius 2, and hits what is
   within 2 units at once. Returns the moby, or 0 if none was free. */
M_003EAA70 *func_L20_003EAA70(M_003EAA70 *parent, f32 *dir, vu0_q *pos) {
    M_003EAA70 *moby = (M_003EAA70 *)func_003C24B0(0x1D26, 0x40);

    if (moby != 0) {
        V_003EAA70 *pvars;
        u8 *owner_record;
        f32 damage;

        moby->b30 = parent->b30;
        moby->parent = parent;
        moby->h32 = parent->h32;
        moby->b31 = 1;
        moby->state = 0;
        pvars = moby->pvar;
        moby->d38 = parent->d38;
        damage = 2.0f;
        moby->scale = moby->scale * 0.5f;
        moby->pos = *pos;
        pvars->dir = *(vu0_q *)dir;
        moby->rotz = func_0038D160(dir[0], dir[1]);
        pvars->pos = moby->pos;
        moby->state = 3;
        pvars->i18 = 0x11;
        if (moby->parent != 0) {
            owner_record = func_00382348((s32)moby->parent);
            if (owner_record != 0) {
                damage = owner_record[0x16];
            }
        }
        func_L01_004AAC98(0x12, 0, moby, 0x1AFD);
        func_L01_00446780(moby, &moby->pos, 2.0f, 1, damage, 1.0f, 0, 1, 0);
        pvars->f1C = 2.0f;
    }
    return moby;
}
/* localdecomp:end func_L20_003EAA70 */

/* localdecomp:start func_L20_003EABD8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003EABD8;
typedef struct {
    u8 p0[0x10];
    V4_003EABD8 pos;
    u8 state;
    u8 p21[3];
    u8 *cls;
    u8 p28[8];      /* 0x2C: scale, written through an offset (see the log) */
    u8 p30[4];
    u16 flags;
    u8 p36[0x32];
    u8 *vars;
    u8 p6C[0x2C];
    s32 w98;
    u8 p9C[0xE];
    s16 oclass;
    u8 pAC[0xC];
    u8 *owner;
    u8 pBC[4];
    u8 mtx[0x30];
    f32 rot[4];
} M_003EABD8;
typedef struct {
    V4_003EABD8 v;
    u8 p10[8];
    u8 b18;
    u8 b19;
    s16 h1A;
    u8 p1C[4];
    s32 w20;
    u8 p24[0xC];
} S_003EABD8;

extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0044C280(void *, void *, void *, s32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_L20_003EB4E0(void *pv, void *qv);
extern void func_003C2880(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00404808(void (*)(void *), void *);
extern void func_L20_003EBA98(void);
extern s32 func_L01_004561B8(void *);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_004CB320(void);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern void func_L01_004CB358(void);
extern s32 func_L01_003FB640(void *, s32, f32, void *);
extern s32 func_003D4D00(void *, s32, f32, void *, void *);
extern void func_L01_00456230(void *, s32);
extern void *func_L20_003EE6E8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_0038D308(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L20_003EB838(u8 *arg0, u8 *arg1);
extern s32 D_L20_001DF280;
__asm__(".extern D_L20_001DF280, 4");
extern f32 D_L20_001DF294;
__asm__(".extern D_L20_001DF294, 4");
extern s32 D_L20_001DF284;
__asm__(".extern D_L20_001DF284, 4");
extern s32 D_L20_001DF288;
__asm__(".extern D_L20_001DF288, 4");
extern s32 D_L20_001DF28C;
__asm__(".extern D_L20_001DF28C, 4");
extern s32 D_L20_001DF290;
__asm__(".extern D_L20_001DF290, 4");
extern f32 D_L20_001DF298;
__asm__(".extern D_L20_001DF298, 4");
extern f32 D_L20_001DF29C;
__asm__(".extern D_L20_001DF29C, 4");
extern f32 D_L20_001DF2A0;
__asm__(".extern D_L20_001DF2A0, 4");
extern f32 D_L20_001DF2A4;
__asm__(".extern D_L20_001DF2A4, 4");
extern f32 D_L20_001DF2A8;
__asm__(".extern D_L20_001DF2A8, 4");
extern f32 D_L20_001DF2AC;
__asm__(".extern D_L20_001DF2AC, 4");
extern f32 D_L20_001DF2B0;
__asm__(".extern D_L20_001DF2B0, 4");
extern s32 D_L20_001DF2B4;
__asm__(".extern D_L20_001DF2B4, 4");
extern s16 D_L20_001DF2C0;
__asm__(".extern D_L20_001DF2C0, 16");
extern s16 D_L20_001DF2C2;
__asm__(".extern D_L20_001DF2C2, 16");
extern u8 D_L20_001D9BA0[];
extern u8 *D_L20_001E9BD8[];
extern s32 D_L20_001EDC40[];
extern u8 D_001A4BE0[];

/* Update of the drop missile. It climbs, picks a spot near the hero, marks it, then falls onto
   it from above and explodes on hitting anything or when its time runs out; after that it is
   removed. Flags the owner if the blast reached the hero. */
void func_L20_003EABD8(M_003EABD8 *moby) {
    u8 *pvars = moby->vars;
    V4_003EABD8 next_pos;
    S_003EABD8 damage_info;
    V4_003EABD8 heading;
    f32 t;
    f32 k;
    f32 gravity;
    s32 hit;
    s32 hit_count;
    s32 i;
    void *o;
    u8 *hit_moby;

    /* pvars: +0x0 frame timer, +0x4 damage, +0x8 launch speed, +0x10 velocity, +0x20 target
       point, +0x30 exhaust trail. States: 1 climb, 2 pick a target, 3-4 mark it, 5 fall, 6
       finished. */
    switch (moby->state) {
    case 1:
        k = (f32)*(s32 *)pvars / (f32)D_L20_001DF280;
        *(f32 *)((u8 *)moby + 0x2C) = *(f32 *)(moby->cls + 0x24) * D_L20_001DF294 * k;
        *(s16 *)(pvars + 0x38) = (f32)D_L20_001DF2C0 * k;
        *(s16 *)(pvars + 0x3A) = (f32)D_L20_001DF2C2 * k;
        func_0038CF68(&heading, pvars + 0x10, 1.0f);
        func_L01_0044C280(&heading, &heading, D_L20_001D9BA0, 1, D_L20_001DF2A0);
        func_0038CF68(pvars + 0x10, &heading, func_0038CEA8(pvars + 0x10));
        moby->rot[2] = func_0038D160(*(f32 *)(pvars + 0x10), *(f32 *)(pvars + 0x14));
        moby->rot[1] = -func_0038D160(func_0038CED8(pvars + 0x10), *(f32 *)(pvars + 0x18));
        vec_add_ba(&next_pos, &moby->pos, pvars + 0x10);
        moby->rot[0] = func_0038DAB8(moby->rot[0], D_L20_001DF2A4);
        func_0038D308(moby->mtx, moby->rot);
        moby->pos = next_pos;
        func_L20_003EB838((u8 *)moby, pvars);
        if (func_0038CAD0(pvars)) {
            func_L01_004450F0(moby, 2, -1);
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            moby->w98 = 0;
            func_L01_004AA7E8(moby, 1);
            *(s32 *)pvars = D_L20_001DF284;
        }
        break;
    case 2:
        if (func_0038CAD0(pvars)) {
            func_L01_004450F0(moby, 3, -1);
            if (func_L20_003EB4E0(moby, pvars) == 0) {
                func_003C2880(moby);
                return;
            }
            *(s32 *)pvars = D_L20_001DF288;
            func_003A52A0(1, 0, moby);
        }
        break;
    case 3:
        func_L01_00404808(func_L20_003EBA98, moby);
        if (func_0038CAD0(pvars)) {
            func_L01_004450F0(moby, 4, -1);
            *(s32 *)pvars = D_L20_001DF28C;
        }
        break;
    case 4:
        func_L01_00404808(func_L20_003EBA98, moby);
        if (func_0038CAD0(pvars)) {
            u8 *c;
            u8 *vel = pvars + 0x10;
            func_L01_004450F0(moby, 5, -1);
            moby->flags &= ~0x41;
            c = moby->cls;
            moby->flags |= *(u16 *)(c + 0x44) & 0x1000;
            moby->w98 = *(s32 *)(c + 0x10);
            qzero(vel);
            *(f32 *)(pvars + 0x18) = -*(f32 *)(pvars + 0x8);
            moby->rot[2] = func_0038D160(*(f32 *)(pvars + 0x10), *(f32 *)(pvars + 0x14));
            moby->rot[1] = -func_0038D160(func_0038CED8(vel), *(f32 *)(pvars + 0x18));
            func_0038D308(moby->mtx, moby->rot);
            *(vu0_q *)&moby->pos = *(vu0_q *)(pvars + 0x20);
            moby->pos.z += D_L20_001DF2A8;
            *(s32 *)pvars = D_L20_001DF290;
        }
        break;
    case 5:
        if (func_L01_004561B8(moby)) {
            *(f32 *)(pvars + 0x40) = 0.0f;
            *(f32 *)(pvars + 0x44) = 0.0f;
        }
        if (*(s32 *)pvars < 0x11) {
            *(f32 *)(pvars + 0x40) -= 0.05f;
            if (*(f32 *)(pvars + 0x40) < 0.0f) {
                *(f32 *)(pvars + 0x40) = 0.0f;
            }
        } else {
            *(f32 *)(pvars + 0x40) += 0.05f;
            *(f32 *)(pvars + 0x44) += 0.15f;
            if (1.0f < *(f32 *)(pvars + 0x40)) {
                *(f32 *)(pvars + 0x40) = 1.0f;
            }
        }
        if (2.5f < *(f32 *)(pvars + 0x44)) {
            *(f32 *)(pvars + 0x44) = 2.5f;
        }
        func_L01_00404808(func_L20_003EBA98, moby);
        k = *(f32 *)((u8 *)moby + 0x2C) / *(f32 *)(moby->cls + 0x24) + D_L20_001DF2AC * D_L20_001DF294;
        if (D_L20_001DF294 < k) {
            k = D_L20_001DF294;
        }
        t = 1.0f / D_L20_001DF294;
        gravity = D_L20_001DF2B0 * 0.00040000002f;
        *(f32 *)((u8 *)moby + 0x2C) = *(f32 *)(moby->cls + 0x24) * k;
        k = k * t;
        *(s16 *)(pvars + 0x38) = (f32)D_L20_001DF2C0 * k;
        *(s16 *)(pvars + 0x3A) = (f32)D_L20_001DF2C2 * k;
        vec_add_ba(&next_pos, &moby->pos, pvars + 0x10);
        *(f32 *)(pvars + 0x18) -= gravity;
        func_L01_00446760(&damage_info, moby->owner, 0x8000001, *(f32 *)(pvars + 0x4), pvars + 0x10);
        damage_info.h1A = moby->oclass;
        vec_sub_ab(&damage_info.v, &moby->pos, moby->owner + 0x10);
        damage_info.v.z = 0.0f;
        func_0038CF68(&damage_info.v, &damage_info.v, 2.0000002f);
        damage_info.b18 = 3;
        damage_info.v.w = 5627.925f;
        damage_info.w20 |= 1;
        o = moby->owner;
        func_L01_004CB320();
        hit = func_003D3CB0(&moby->pos, &next_pos, 0, o, &damage_info);
        if (hit) {
            hit_moby = D_L20_001E9BD8[0];
            if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
                hit_moby[0x20] = 4;
            }
        }
        func_L01_004CB358();
        if (hit || func_L01_003FB640(&moby->pos, 1, D_L20_001DF298, moby->owner) ||
            func_0038CAD0(pvars)) {
            hit_count = func_003D4D00(&moby->pos, 0, D_L20_001DF29C, moby->owner, &damage_info);
            for (i = 0; i < hit_count; i++) {
                s32 *l = D_L20_001EDC40;
                u8 *h = D_001A4BE0;
                if (l[i] == *(s32 *)(h + 0x25C0)) {
                    func_L01_00456230(moby->owner, 1);
                }
            }
            func_003A52A0(0, 0, moby);
            func_L20_003EE6E8(&moby->pos, 1, 0xF, 10, 10, 10, 0x19, 0, 0.75f, 0.0f, 0.0f, 0.0f,
                              0, 1, 0, 0, 0, 0, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby->flags = (moby->flags | 0x41) & ~0x1000;
            moby->w98 = 0;
            func_L01_004AA7E8(moby, 1);
            func_L01_004450F0(moby, 6, -1);
            return;
        }
        moby->pos = next_pos;
        func_L20_003EB838((u8 *)moby, pvars);
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            *(s32 *)pvars = D_L20_001DF2B4;
        }
        if (func_0038CAD0(pvars)) {
            func_003C2880(moby);
        }
        break;
    }
}
/* localdecomp:end func_L20_003EABD8 */

/* localdecomp:start func_L20_003EB388 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003EB388;
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_0044A7D0(u8 *);
extern f32 func_0038CEA8(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_00382538(void);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_0038D308(void *, void *);
extern void func_0038CC88(void *, void *, s32);
extern void func_003C7C38(void *);
extern s32 D_L20_001DF280;
__asm__(".extern D_L20_001DF280, 4");
extern f32 D_L20_001DF294;
__asm__(".extern D_L20_001DF294, 4");
extern u32 D_L20_001DF2B8[2];
__asm__(".extern D_L20_001DF2B8, 8");

/* Spawns a drop missile (class 0x1D37) at `pos` with initial velocity `dir` and the given
   damage; `aim_at_hero` is stored as a negative damage, which the target picker reads. Returns
   the moby, or 0 if none was free. */
u8 *func_L20_003EB388(void *owner, V4_003EB388 *pos, f32 *dir, f32 damage, s32 aim_at_hero) {
    u8 *moby = func_003C24B0(0x1D37, 0x50);
    u8 *pvars;

    if (moby != 0) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        *(void **)(moby + 0xB8) = owner;
        moby[0x20] = 0;
        pvars = *(u8 **)(moby + 0x68);
        func_L01_0044A7D0(moby);
        *(V4_003EB388 *)(moby + 0x10) = *pos;
        *(V4_003EB388 *)(pvars + 0x10) = *(V4_003EB388 *)dir;
        *(f32 *)(pvars + 0x8) = func_0038CEA8(dir);
        *(f32 *)(pvars + 0x4) = damage;
        if (aim_at_hero) {
            *(f32 *)(pvars + 0x4) = -damage;
        }
        func_L01_004450F0(moby, 1, -1);
        *(s32 *)pvars = D_L20_001DF280;
        *(u16 *)(moby + 0x34) |= 0x100;
        *(f32 *)(moby + 0xF0) = func_00382538();
        *(f32 *)(moby + 0xF8) = func_0038D160(dir[0], dir[1]);
        *(f32 *)(moby + 0xF4) = -func_0038D160(func_0038CED8(dir), dir[2]);
        func_0038D308(moby + 0xC0, moby + 0xF0);
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * D_L20_001DF294;
        func_0038CC88(pvars + 0x30, D_L20_001DF2B8, 0x10);
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L20_003EB388 */

/* localdecomp:start func_L20_003EB4E0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003EB4E0;

extern u8 D_001A4BE0[];
extern V4_003EB4E0 D_001A4CB0;
extern V4_003EB4E0 D_L20_001E9BE0;
extern f32 D_L20_001DF2CC;
__asm__(".extern D_L20_001DF2CC, 4");
extern f32 D_L20_001DF2D0;
__asm__(".extern D_L20_001DF2D0, 4");
extern s32 D_L20_001DF2D4;
__asm__(".extern D_L20_001DF2D4, 4");
extern f32 D_L20_001DF2D8;
__asm__(".extern D_L20_001DF2D8, 4");
extern f32 D_L20_001DF2DC;
__asm__(".extern D_L20_001DF2DC, 4");
extern f32 D_L20_001DF2E0;
__asm__(".extern D_L20_001DF2E0, 4");
extern f32 D_L20_001DF2E4;
__asm__(".extern D_L20_001DF2E4, 4");
extern f32 D_L20_001DF2E8;
__asm__(".extern D_L20_001DF2E8, 4");
extern f32 D_L20_001DF2EC;
__asm__(".extern D_L20_001DF2EC, 4");

extern f32 func_L01_0040E570(void *, void *);
extern f32 func_L04_00455AF8(void *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_00382538(void);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);

/* d.xyz = qa + *b, with qa already in a VU0 register */
static __inline__ void add_003EB4E0(void *dst, vu0_q a_quad, void *b_ptr) {
    vu0_q b_quad, result;
    __asm__("lqc2 %0, %1" : "=j"(b_quad) : "m"(*(vu0_v4 *)b_ptr));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(result) : "j"(a_quad), "j"(b_quad));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dst) : "j"(result));
}

/* Chooses where the drop missile will land and stores it in pvars +0x20, raised a little above
   the ground. With the negative-damage flag set it first tries the hero's own position;
   otherwise it tries random points around or just behind the hero, skipping those too close to
   the owner. Returns 1 if a point was stored, else 0. */
s32 func_L20_003EB4E0(void *moby_ptr, void *pvars_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars = pvars_ptr;
    V4_003EB4E0 target;
    V4_003EB4E0 to_target;
    V4_003EB4E0 best;
    V4_003EB4E0 behind_hero;
    vu0_q hero_pos_quad;
    vu0_q target_quad;
    s32 i;
    u8 *hero_moby;
    f32 spread;
    f32 owner_distance_sq;

    if (*(f32 *)(pvars + 0x4) < 0.0f) {
        *(f32 *)(pvars + 0x4) = -*(f32 *)(pvars + 0x4);
        target = D_001A4CB0;
        owner_distance_sq = func_L01_0040E570(*(u8 **)(moby + 0xB8) + 0x10, &target);
        if (D_L20_001DF2D8 * D_L20_001DF2D8 < owner_distance_sq) {
            target.z += 0.5f;
            owner_distance_sq = func_L04_00455AF8(&target);
            if (D_001A4CB0.z + 64.0f <= owner_distance_sq) {
                target.z = func_003C3D30(&target, 0, 0, 0.0f);
                *(vu0_q *)(pvars + 0x20) = *(vu0_q *)&target;
                *(f32 *)(pvars + 0x28) += D_L20_001DF2D0;
                return 1;
            }
        }
    }
    best.z = -1.0f;
    for (i = 0; i < D_L20_001DF2D4; i++) {
        u8 *hero = D_001A4BE0;

        hero_moby = *(u8 **)(hero + 0x25C0);
        if (hero_moby != 0) {
            f32 r;
            f32 ang;

            func_0038CF68(&behind_hero, hero_moby + 0xC0, -D_L20_001DF2E4);
            r = func_003824E0(0.0f, D_L20_001DF2E0);
            spread = D_L20_001DF2DC * 0.017453292f;
            ang = func_0038DAB8(*(f32 *)(hero_moby + 0xF8), func_003824E0(-spread, spread));
            target.x = func_0038D098(ang) * r;
            target.y = func_0038D0B0(ang) * r;
            target.z = 0.0f;
            __asm__("lqc2 %0, %1" : "=j"(hero_pos_quad) : "m"(*(vu0_v4 *)(hero + 0xD0)));
            vec_add_ba(&target, &behind_hero, &target);
            add_003EB4E0(&target, hero_pos_quad, &target);
        } else {
            f32 ang = func_00382538();

            target.x = func_0038D098(ang) * D_L20_001DF2E8;
            target.y = func_0038D0B0(ang) * D_L20_001DF2E8;
            target.z = 0.0f;
            __asm__("lqc2 %0, %1" : "=j"(target_quad) : "m"(*(vu0_v4 *)&target));
            add_003EB4E0(&target, target_quad, hero + 0xD0);
        }
        if (!(func_L01_0040E570(*(u8 **)(moby + 0xB8) + 0x10, &target) < D_L20_001DF2D8 * D_L20_001DF2D8)) {
            if (func_003D3CB0(&D_001A4CB0, &target, 2, 0, 0) != 0) {
                vec_sub_ba(&to_target, &target, &D_001A4CB0);
                func_0038CF68(&target, &to_target, -D_L20_001DF2CC);
                vec_add_ab(&target, &target, &D_L20_001E9BE0);
            }
            target.z = func_003C3D30(&target, 0, 0, 0.0f);
            if (D_L20_001DF2EC < *(f32 *)(hero + 0xD8) - target.z && best.z < target.z) {
                best = target;
            }
            *(vu0_q *)(pvars + 0x20) = *(vu0_q *)&target;
            *(f32 *)(pvars + 0x28) += D_L20_001DF2D0;
            return 1;
        }
    }
    if (0.0f <= best.z) {
        *(vu0_q *)(pvars + 0x20) = *(vu0_q *)&best;
        *(f32 *)(pvars + 0x28) += D_L20_001DF2D0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L20_003EB4E0 */

/* localdecomp:start func_L20_003EB838 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { V4 d; f32 k0, k1, k2; } Loc38;

extern f32 func_003824E0(f32, f32);
extern s32 D_L20_001DFD40;
extern void func_L01_0046E078(void *a0, void *a1, void *a2, void *a3, s32 a4);

/* Every fourth frame, spawns an exhaust jet for the drop missile, thrown back against its
   velocity with a little random spread. */
void func_L20_003EB838(u8 *moby, u8 *pvars) {
    Loc38 jet;

    jet.k0 = func_003824E0(-1.0f, -0.9f) * *(f32 *)(pvars + 0x8);
    jet.k1 = func_003824E0(-0.05f, 0.05f) * *(f32 *)(pvars + 0x8);
    jet.k2 = func_003824E0(-0.05f, 0.05f) * *(f32 *)(pvars + 0x8);
    vec_sub_ab(&jet.d, moby + 0x10, pvars + 0x10);
    if ((D_L20_001DFD40 & 3) == (((s32)moby >> 8) & 3)) {
        func_L01_0046E078(moby, &jet.d, &jet.k0, pvars + 0x30, 1);
    }
}
/* localdecomp:end func_L20_003EB838 */
