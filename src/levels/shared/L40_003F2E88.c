#include "common.h"

typedef struct {
    u8 b[16];
} B_003F3C60;
typedef struct {
    u8 pad[0x88];
    s32 tbl[1];
} T_003F3C60;

typedef struct N_003F4080 {
    u8 p0[8];
    s32 type;
    s32 wC;
    s32 time;
    s32 w14;
    s32 data[4];
    u8 p28[0x84 - 0x28];
    struct N_003F4080 *next;
} N_003F4080;
typedef struct { s32 w[4]; } B_003F4080;
typedef struct { u8 pad[0x128]; s32 w128; } G_003F4080;
typedef struct { f32 x, y, z, w; } V_003F4080;
typedef struct { u8 p0[0xD0]; u8 on; u8 pD1[0xDC - 0xD1]; u8 *owner; } S_1FE020;
typedef struct { u8 b[0x80]; } R_1FE020;

/* localdecomp:start func_L40_003F2E88 */
#include "vu0.h"

typedef struct {
    s32 c0;
    s32 c4;
    u8 pad08[4];
    s32 cC;
    s32 c10;
    u8 pad14[4];
    f32 tile_size;
    s32 texture_base;
    u8 pad20[8];
    f32 strip_offset;
    u8 pad2C[0x38 - 0x2C];
    s32 w38;
} S_003F2E88;
typedef struct {
    u8 pad[0x238];
    f32 f238;
    f32 f23C;
} R_003F2E88;
typedef struct {
    u8 pad[0x140];
    vu0_v4 pos;
    u8 pad150[0x10];
    f32 mtx[4][4];
} C_003F2E88;
typedef struct {
    f32 x, y, z;
} P_003F2E88;
typedef struct {
    f32 u, v;
} T_003F2E88;
typedef struct {
    vu0_v4 v[4];
    s32 col[4];
    f32 uv[4][2];
    long f70, f78, f80, f88;
} Q_003F2E88;

extern R_003F2E88 D_L40_00259900;
extern C_003F2E88 D_L40_00249E00;
__asm__(".extern D_L40_002412DC, 16");
extern s32 D_L40_002412DC;
extern P_003F2E88 D_L40_0038E9E0[];
extern s32 D_L40_0038ECE0[];
extern T_003F2E88 D_L40_0038F1E0[];
extern P_003F2E88 D_L40_0038EDE0[];
extern s32 D_L40_0038F0E0[];
extern T_003F2E88 D_L40_0038F3E0[];
typedef struct {
    f32 x, y;
} F2_003F2E88;
extern F2_003F2E88 D_L40_00249770_003F2E88[2] __attribute__((section(".sdata")));
extern f32 D_L40_00249780;
extern f32 D_001DB7B0_sda[2] __attribute__((section(".sdata")));
__asm__(".extern D_001DB7B0_sda, 8");
extern void func_003A9440(s32, unsigned long);
extern unsigned long func_L39_00589890(s32);
extern void func_0038C750(void);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D3A24(s32, void *, void *, void *, s32);
extern f32 func_0038CED8(void *);

/* water_plane_draw: draw callback of a large scrolling liquid plane (a flat water or lava surface around the arena): first a gradient strip of 6 quads in front of the camera
 * (colours pVar +0x00/+0x04, offset +0x28), then two layers of a 4 x 4 tile grid (tile size +0x18, textures +0x1C + 100 and +101) whose UVs scroll with D_L40_00249770 and whose
 * vertex colours fade from +0x0C to +0x10 with the distance from the camera. It builds the quads in the arrays D_L40_0038E9E0 to D_L40_0038F3E0 and sends them with fx_strip.
 * @param moby the plane moby */
void func_L40_003F2E88(u8 *moby) {
    S_003F2E88 *pvars;
    vu0_v4 t0;
    vu0_v4 t1;
    vu0_v4 axis_x;
    vu0_v4 axis_y;
    vu0_v4 axis_z;
    vu0_v4 corners[4];
    vu0_v4 edge_a;
    vu0_v4 edge_b;
    Q_003F2E88 gs_regs;
    f32 save238;
    f32 save23C;
    s32 i;
    s32 j;
    s32 vertex_count;
    s32 color;
    s32 near_color;
    s32 far_color;
    f32 f;
    f32 x;
    f32 y;

    pvars = *(S_003F2E88 **)(moby + 0x68);
    save238 = D_L40_00259900.f238;
    save23C = D_L40_00259900.f23C;
    func_003A9440(0x42, 0x3200000044UL);
    func_003A9440(8, 0);
    func_003A9440(0x14, 0xFF9000000260UL);
    if (pvars->w38 != 0) {
        func_003A9440(0x47, 0x5310B);
    } else {
        func_003A9440(0x47, 0x513F1);
    }
    func_003A9440(6, func_L39_00589890(0x16));
    func_0038C750();
    axis_x.x = 1.0f;
    axis_x.y = 0.0f;
    axis_x.z = 0.0f;
    axis_x.w = 1.0f;
    func_0038D000(&axis_x, &axis_x, D_L40_00249E00.mtx);
    axis_y.x = 0.0f;
    axis_y.y = 1.0f;
    axis_y.z = 0.0f;
    axis_y.w = 1.0f;
    func_0038D000(&axis_y, &axis_y, D_L40_00249E00.mtx);
    axis_z.x = 0.0f;
    axis_z.y = 0.0f;
    axis_z.z = 1.0f;
    axis_z.w = 1.0f;
    func_0038D000(&axis_z, &axis_z, D_L40_00249E00.mtx);
    if (fabs_asm(axis_z.z) < fabs_asm(axis_y.z)) {
        axis_y = axis_z;
    }
    if (D_L40_002412DC != 13) {
        axis_x.z = 0.0f;
    }
    func_0038CF68(&axis_x, &axis_x, 1.0f);
    if (D_L40_002412DC != 13) {
        axis_y.z = 0.0f;
    }
    func_0038CF68(&axis_y, &axis_y, 1.0f);
    func_0038CF68(&t0, &axis_x, -75.0f);
    func_0038CF68(&t1, &axis_y, -87.0f);
    vec_add_ba(&corners[0], &t0, &t1);
    func_0038CF68(&t1, &axis_y, 87.0f);
    vec_add_ba(&corners[2], &t0, &t1);
    func_0038CF68(&t0, &axis_x, pvars->strip_offset);
    func_0038CF68(&t1, &axis_y, -750.0f);
    vec_add_ba(&corners[1], &t0, &t1);
    func_0038CF68(&t1, &axis_y, 750.0f);
    vec_add_ab(&corners[3], &t0, &t1);
    for (i = 0; i < 4; i++) {
        vec_add_ab(&corners[i], &corners[i], &D_L40_00249E00.pos);
        corners[i].z = D_L40_00249780;
    }
    vec_sub_ba(&edge_a, &corners[1], &corners[0]);
    vec_sub_ab(&edge_b, &corners[3], &corners[2]);
    for (i = 0; i < 12; i += 2) {
        f = i;
        f /= 10.0f;
        color = func_0038DBD8(pvars->c0, pvars->c4, f);
        func_0038CE20(&t0, &edge_a, f);
        vec_add_ab(&t0, &t0, &corners[0]);
        D_L40_0038ECE0[i] = color;
        D_L40_0038F1E0[i].u = 0.0f;
        D_L40_0038F1E0[i].v = 0.0f;
        D_L40_0038E9E0[i].x = t0.x;
        D_L40_0038E9E0[i].y = t0.y;
        D_L40_0038E9E0[i].z = t0.z;
        func_0038CE20(&t0, &edge_b, f);
        vec_add_ab(&t0, &t0, &corners[2]);
        D_L40_0038ECE0[i + 1] = color;
        D_L40_0038F1E0[i + 1].u = 0.0f;
        D_L40_0038F1E0[i + 1].v = 0.0f;
        D_L40_0038E9E0[i + 1].x = t0.x;
        D_L40_0038E9E0[i + 1].y = t0.y;
        D_L40_0038E9E0[i + 1].z = t0.z;
    }
    func_003D3A24(12, D_L40_0038E9E0, D_L40_0038ECE0, D_L40_0038F1E0, 1);

    gs_regs.f78 = func_L39_00589890(0x16);
    gs_regs.f80 = 0xFF9000000260UL;
    gs_regs.f70 = 0;
    gs_regs.f88 = 0x8000000044UL;
    func_003A9440(0x42, 0x8000000048UL);
    func_003A9440(8, 0);
    func_003A9440(0x14, 0xFF9000000260UL);
    func_003A9440(0x47, 0x513F1);
    near_color = pvars->cC;
    far_color = pvars->c10;
    near_color = func_0038DBD8(0, near_color, 1.0f);
    far_color = func_0038DBD8(0, far_color, 1.0f);
    for (j = 0; j < 2; j++) {
        func_003A9440(6, func_L39_00589890(pvars->texture_base + 100 + j));
        for (y = pvars->tile_size * -2.0f; y < pvars->tile_size + pvars->tile_size; y += pvars->tile_size) {
            vertex_count = 0;
            for (x = pvars->tile_size * -2.0f; x < pvars->tile_size + pvars->tile_size; x += pvars->tile_size) {
                f32 layer_number = (f32)(j + 1);
                f32 layer_lift;
                f32 uv_scale = D_001DB7B0_sda[j];
                f32 scroll_u = D_L40_00249770_003F2E88[j].x;
                f32 scroll_v = D_L40_00249770_003F2E88[j].y;

                i = vertex_count;
                D_L40_0038F3E0[i].u = x / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_u;
                D_L40_0038F3E0[i].v = y / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_v;
                D_L40_0038EDE0[i].x = x + D_L40_00249E00.pos.x + 1.0f;
                D_L40_0038EDE0[i].y = y + D_L40_00249E00.pos.y + 1.0f;
                layer_lift = layer_number;
                layer_lift *= 0.05f;
                D_L40_0038EDE0[i].z = D_L40_00249780 + layer_lift;
                i++;
                D_L40_0038F3E0[i].u = x / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_u;
                D_L40_0038F3E0[i].v = (y + pvars->tile_size) / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_v;
                D_L40_0038EDE0[i].x = x + D_L40_00249E00.pos.x + 1.0f;
                D_L40_0038EDE0[i].y = (y + pvars->tile_size) + D_L40_00249E00.pos.y + 1.0f;
                D_L40_0038EDE0[i].z = D_L40_00249780 + layer_lift;
                i++;
                D_L40_0038F3E0[i].u = (x + pvars->tile_size) / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_u;
                D_L40_0038F3E0[i].v = y / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_v;
                D_L40_0038EDE0[i].x = (x + pvars->tile_size) + D_L40_00249E00.pos.x + 1.0f;
                D_L40_0038EDE0[i].y = y + D_L40_00249E00.pos.y + 1.0f;
                D_L40_0038EDE0[i].z = D_L40_00249780 + layer_lift;
                i++;
                D_L40_0038F3E0[i].u = (x + pvars->tile_size) / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_u;
                D_L40_0038F3E0[i].v = (y + pvars->tile_size) / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_v;
                D_L40_0038EDE0[i].x = (x + pvars->tile_size) + D_L40_00249E00.pos.x + 1.0f;
                D_L40_0038EDE0[i].y = (y + pvars->tile_size) + D_L40_00249E00.pos.y + 1.0f;
                D_L40_0038EDE0[i].z = D_L40_00249780 + layer_lift;
                for (i = vertex_count; i < vertex_count + 4; i++) {
                    t0.x = D_L40_0038EDE0[i].x - D_L40_00249E00.pos.x;
                    t0.y = D_L40_0038EDE0[i].y - D_L40_00249E00.pos.y;
                    t0.z = D_L40_0038EDE0[i].z - D_L40_00249E00.pos.z;
                    t0.w = 1.0f;
                    f = func_0038CED8(&t0) / (pvars->tile_size + pvars->tile_size);
                    if (f > 1.0f) {
                        f = 1.0f;
                    }
                    D_L40_0038F0E0[i] = func_0038DBD8(near_color, far_color, f);
                }
                vertex_count += 4;
            }
            func_003D3A24(vertex_count, D_L40_0038EDE0, D_L40_0038F0E0, D_L40_0038F3E0, 1);
        }
    }
    D_L40_00259900.f238 = save238;
    D_L40_00259900.f23C = save23C;
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L40_003F2E88 */

/* localdecomp:start func_L40_003F3828 */
#include "vu0.h"

typedef struct {
    f32 x, y;
} F2_003F3828;
typedef struct {
    u8 pad0[0x14];
    f32 f14;
    f32 tile_size;
    u8 pad1C[4];
    f32 min_camera_z;
    u8 pad24[0x30 - 0x24];
    s32 plane_id;
    f32 bob_amplitude;
    s32 use_third_list;
} S_003F3828;

extern s32 D_L40_00264E00 __attribute__((section(".data")));
extern vu0_v4 D_L40_00249F40;
extern vu0_v4 D_001DE050_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DE050_sda, 8");
extern f32 D_001DE074_sda;
extern F2_003F3828 D_L40_00249770[2] __attribute__((section(".sdata")));
extern F2_003F3828 D_L40_00246ED0[2] __attribute__((section(".sdata")));
extern f32 D_L40_00249780;
extern f32 D_L40_00249784;
extern f32 *D_L40_00243264;
extern s32 D_L40_0024112C;
extern f32 D_L40_0024119C;
extern f32 D_001DB7B0_sda[2] __attribute__((section(".sdata")));
__asm__(".extern D_001DB7B0_sda, 8");
extern F2_003F3828 D_001DB7C0_sda[2] __attribute__((section(".sdata")));
__asm__(".extern D_001DB7C0_sda, 8");
extern void func_L40_003F2E88();
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_004048D0(void *, void *);
extern void func_L01_00404808(void *, void *);

/* water_plane_update: update of the liquid plane: on the first frame sets it up; later it moves the two scroll offsets (D_L40_00249770) with the camera's movement and a constant drift,
 * bobs the plane height D_L40_00249780 with a sine of the frame counter, and queues water_plane_draw as a draw callback (the third list when pVar +0x38 is set).
 * Only runs for the plane whose id (pVar +0x30) is the current one, D_L40_00264E00.
 * @param moby the plane moby */
void func_L40_003F3828(u8 *moby) {
    S_003F3828 *pvars;
    vu0_v4 camera_move;
    vu0_v4 scroll_step;
    f32 *scroll_u;
    f32 *scroll_v;
    s32 i;
    f32 t;

    pvars = *(S_003F3828 **)(moby + 0x68);
    if (D_L40_00264E00 != pvars->plane_id) {
        return;
    }
    if (moby[0x20] == 0) {
        moby[0x20] = 1;
        moby[0x30] = 0xFF;
        for (i = 0; i < 2; i++) {
            D_L40_00249770[i].x = 0.0f;
            D_L40_00249770[i].y = 0.0f;
        }
        D_001DE050_sda = D_L40_00249F40;
        D_001DE074_sda = pvars->f14;
        return;
    }
    t = pvars->f14;
    vec_sub_ab(&camera_move, &D_L40_00249F40, &D_001DE050_sda);
    D_001DE050_sda = D_L40_00249F40;
    D_001DE074_sda = t;
    if (!(pvars->min_camera_z < D_L40_00249F40.z)) {
        return;
    }
    scroll_v = &D_L40_00249770[0].y;
    scroll_u = &D_L40_00249770[0].x;
    for (i = 0; i < 2; i++) {
        func_0038CE20(&scroll_step, &camera_move, (D_001DB7B0_sda[i] + D_001DB7B0_sda[i]) / (pvars->tile_size * 5.0f));
        if (scroll_step.x > 1.0f || scroll_step.x < 1.0f) {
            scroll_step.x = scroll_step.x - (f32)(s32)scroll_step.x;
        }
        if (scroll_step.y > 1.0f || scroll_step.y < 1.0f) {
            scroll_step.y = scroll_step.y - (f32)(s32)scroll_step.y;
        }
        scroll_u[i * 2] += scroll_step.x;
        scroll_v[i * 2] += scroll_step.y;
        if (scroll_u[i * 2] > 1.0f) {
            scroll_u[i * 2] -= 1.0f;
        }
        if (scroll_u[i * 2] < -1.0f) {
            scroll_u[i * 2] += 1.0f;
        }
        if (scroll_v[i * 2] > 1.0f) {
            scroll_v[i * 2] -= 1.0f;
        }
        if (scroll_v[i * 2] < -1.0f) {
            scroll_v[i * 2] += 1.0f;
        }
    }
    t = func_0038D0B0((f32)(D_L40_0024112C % 360) * 0.017444445f - 3.14f);
    D_L40_00243264 = &D_L40_00249780;
    D_L40_00249780 = D_L40_00249784 + t * pvars->bob_amplitude;
    for (i = 0; i < 2; i++) {
        D_L40_00249770[i].x += D_001DB7C0_sda[i].x * D_L40_0024119C;
        if (D_L40_00249770[i].x > 1.0f) {
            D_L40_00249770[i].x -= 1.0f;
        }
        if (D_L40_00249770[i].x < -1.0f) {
            D_L40_00249770[i].x += 1.0f;
        }
        D_L40_00249770[i].y += D_L40_00246ED0[i].y * D_L40_0024119C;
        if (D_L40_00249770[i].y > 1.0f) {
            D_L40_00249770[i].y -= 1.0f;
        }
        if (D_L40_00249770[i].y < -1.0f) {
            D_L40_00249770[i].y += 1.0f;
        }
    }
    if (pvars->use_third_list != 0) {
        func_L01_004048D0(func_L40_003F2E88, moby);
    } else {
        func_L01_00404808(func_L40_003F2E88, moby);
    }
}
/* localdecomp:end func_L40_003F3828 */

/* localdecomp:start func_L40_003F3C60 */
#include "vu0.h"


extern s32 D_001A5DF8[];
extern s32 D_L40_0024112C;
extern T_003F3C60 *D_L40_0035746C __attribute__((section(".data")));
extern u8 *func_L39_0066C2B8(void);
extern s32 func_L39_0066C280(s32, s32, s32, s32, u8 *);
extern f32 func_L39_005B44C8(void);
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CF38(void *, void *);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_L40_0053E1A8(void *, s32, s32, s32, f32, f32, f32);
extern u8 *func_L40_0053E760(s32, void *, s32, s32);

/* shock_droid_net_think: the Shock Droid's network think: mode 1 picks a wander spot every 0xA8 frames (a random point within 3 of home, sent as kind 0) and looks for a target (target_find, range 28; kind 1 and mode 4);
 * mode 4 keeps it, re-searching when the target is gone, and sends kind 2 (give up) when the target is out of range (35) or after its shot animation; mode 10 is a cooldown of 0xA8 frames.
 * @param moby the droid */
void func_L40_003F3C60(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 uid = **(s32 **)(moby + 0x90);
    s32 step;
    u8 *msg;
    u8 *cursor;
    s32 target;
    vu0_v4 point;

    if (*(s32 *)(pvars + 0x2A4) == 0) {
        *(s32 *)(pvars + 0x2A4) = 1;
    }
    step = *(s32 *)(pvars + 0x2A4);
    switch (step) {
    case 1: {
        if (++*(s32 *)(pvars + 0x2A8) >= 0xA8) {
            f32 zero = 0.0f;
            f32 angle;
            f32 radius;
            *(s32 *)(pvars + 0x2A8) = 0;
            angle = func_L39_005B44C8();
            radius = func_L39_005B4410(zero, 3.0f);
            point.x = func_0038D098(angle) * radius;
            point.y = func_0038D0B0(angle) * radius;
            point.z = zero;
            vec_add_ab(pvars + 0x220, pvars + 0x1F0, &point);
            msg = func_L39_0066C2B8();
            if (msg == 0) {
                return;
            }
            cursor = msg + func_L39_0066C280(1, uid, D_001A5DF8[0] + 0x1F4, 0, msg);
            *(B_003F3C60 *)cursor = *(B_003F3C60 *)(pvars + 0x220);
            cursor += 0x10;
            *(s32 *)msg = cursor - msg;
        }
        *(s32 *)(pvars + 0x2C0) = func_L40_0053E1A8(moby, D_L40_0035746C->tbl[*(s32 *)(pvars + 0x2AC)], 0, 0, 28.0f, -1.0f, 3.0f);
        if (*(s32 *)(pvars + 0x2C0) == -1) {
            return;
        }
        msg = func_L39_0066C2B8();
        if (msg == 0) {
            return;
        }
        cursor = msg + func_L39_0066C280(1, uid, D_001A5DF8[0] + 0x1F4, 1, msg);
        *(s32 *)cursor = *(s32 *)(pvars + 0x2C0);
        cursor += 4;
        *(s32 *)msg = cursor - msg;
        *(s32 *)(pvars + 0x2A4) = 4;
        break;
    }
    case 4:
        if (func_L40_0053E760(*(s32 *)(pvars + 0x2C0), &point, -1, 0) == 0 &&
            (D_L40_0024112C & 0x3F) == (((s32)moby >> 8) & 0x3F)) {
            target = func_L40_0053E1A8(moby, D_L40_0035746C->tbl[*(s32 *)(pvars + 0x2AC)], 0, 0, 28.0f, -1.0f, 3.0f);
            *(s32 *)(pvars + 0x2C0) = target;
            if (target != -1) {
                msg = func_L39_0066C2B8();
                if (msg == 0) {
                    return;
                }
                cursor = msg + func_L39_0066C280(1, uid, D_001A5DF8[0] + 0x1F4, 1, msg);
                *(s32 *)cursor = *(s32 *)(pvars + 0x2C0);
                cursor += 4;
                *(s32 *)msg = cursor - msg;
                *(s32 *)(pvars + 0x2A4) = step;
            } else {
                msg = func_L39_0066C2B8();
                if (msg == 0) {
                    return;
                }
                *(s32 *)msg = func_L39_0066C280(1, uid, D_001A5DF8[0] + 0x1F4, 2, msg);
                *(s32 *)(pvars + 0x2A4) = 1;
            }
            return;
        }
        if (moby[0x20] == 4 && func_L01_0044E1B8(moby, 14.0f) != 0) {
            msg = func_L39_0066C2B8();
            if (msg == 0) {
                return;
            }
            *(s32 *)msg = func_L39_0066C280(1, uid, D_001A5DF8[0] + 0x1F4, 2, msg);
            *(s32 *)(pvars + 0x2A4) = 10;
            return;
        }
        if (func_0038CF38(&point, pvars + 0x1F0) > 35.0f) {
            msg = func_L39_0066C2B8();
            if (msg == 0) {
                return;
            }
            target = func_L39_0066C280(1, uid, D_001A5DF8[0] + 0x1F4, 2, msg);
            *(s32 *)(pvars + 0x2A4) = 10;
            *(s32 *)msg = target;
        }
        break;
    case 10:
        if (*(s32 *)(pvars + 0x2C4) >= 0xA8) {
            *(s32 *)(pvars + 0x2C4) = 0;
            *(s32 *)(pvars + 0x2A4) = 1;
        } else {
            *(s32 *)(pvars + 0x2C4) = *(s32 *)(pvars + 0x2C4) + 1;
        }
        break;
    }
}
/* localdecomp:end func_L40_003F3C60 */

/* localdecomp:start func_L40_003F4080 */
extern G_003F4080 D_1A5CD0;

extern R_1FE020 D_1FE020[];
__asm__(".extern D_L40_00242930, 16");
extern V_003F4080 D_L40_00242930 __attribute__((section(".sdata")));
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern u32 func_L40_0053F018(u8 *);
extern s32 func_L40_0053F038(u8 *, s32);
extern s32 func_L40_0053F068(u8 *, s32, s32);
extern u8*func_L40_0053E760(s32, void*, s32, s32);
extern u8 *func_L39_0061BF38(s32);
extern void func_L39_005F3088(s32);
extern void func_L40_0053F6E0(u8 *);
extern void func_L39_005F2FF8(void *, s32);
extern N_003F4080 *func_L39_0066C3C8(N_003F4080 *, N_003F4080 **);
extern void func_L39_005B8978(u8 *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);

/* shock_droid_net_messages: processes the Shock Droid's queued network messages once they are due. Type 1: kind 0 walk to a spot (state 7), kind 1 attack a target UID (state 2), kind 2 hover (state 3),
 * kind 3 fire (state 4). Type 2: destroy it with an explosion and debris, stop its sound slot and remove it. Finally resolves the target's position into pVar +0x2D0.
 * @param unit unused first argument
 * @param moby the droid */
void func_L40_003F4080(s32 unit, u8 *moby) {
    u8 *guber = *(u8 **)(moby + 0x90);
    N_003F4080 *msg = *(N_003F4080 **)(guber + 0x38);
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 *header;
    s32 i;
    u8 *player;

    while (msg != 0) {
        header = &msg->type;
        if (header[2] > D_1A5CD0.w128) {
            msg = msg->next;
            continue;
        }
        switch (msg->type) {
        case 1:
            switch (header[3]) {
            case 0:
                func_L01_004450F0(moby, 7, -1);
                if (moby[0x43] != 2) {
                    func_003C3A10(moby, 2, 0, 6);
                }
                *(B_003F4080 *)(pvars + 0x220) = *(B_003F4080 *)msg->data;
                msg = func_L39_0066C3C8(msg, (N_003F4080 **)(guber + 0x38));
                continue;
            case 2:
                *(f32 *)(pvars + 0x230) = 0.8f;
                *(f32 *)(pvars + 0x238) = 0.5f;
                if (moby[0x43] != 2) {
                    func_003C3A10(moby, 2, 0, 3);
                }
                func_L01_004450F0(moby, 3, -1);
                if (func_L40_0053F018(moby) == 0) {
                    *(s32 *)(pvars + 0x2A4) = 1;
                }
                msg = func_L39_0066C3C8(msg, (N_003F4080 **)(guber + 0x38));
                continue;
            case 3:
                func_L01_004450F0(moby, 4, -1);
                if (moby[0x43] != 3) {
                    func_003C3A10(moby, 3, 0, 3);
                }
                if (func_L40_0053F018(moby) == 0) {
                    *(s32 *)(pvars + 0x2A4) = 10;
                }
                msg = func_L39_0066C3C8(msg, (N_003F4080 **)(guber + 0x38));
                continue;
            case 1:
                func_L01_004450F0(moby, 2, -1);
                *(f32 *)(pvars + 0x230) = 0.8f;
                *(f32 *)(pvars + 0x238) = 0.1f;
                if (moby[0x43] != 2) {
                    func_003C3A10(moby, 2, 0, 6);
                }
                *(s32 *)(pvars + 0x2E0) = msg->data[0];
                if (func_L40_0053F018(moby) == 0) {
                    *(s32 *)(pvars + 0x2A4) = 4;
                    *(s32 *)(pvars + 0x2C0) = *(s32 *)(pvars + 0x2E0);
                }
                msg = func_L39_0066C3C8(msg, (N_003F4080 **)(guber + 0x38));
                if (*(s32 *)(pvars + 0x2E0) != -1) {
                    for (i = 0; i < 4; i++) {
                        player = func_L39_0061BF38(i);
                        if (*(s32 *)player == *(s32 *)(pvars + 0x2E0)) {
                            func_L40_0053F038(moby, header[2]);
                        }
                    }
                    if (i == 8) {
                        func_L40_0053F068(moby, **(s32 **)(player + 0x2558), header[2]);
                    }
                }
                continue;
            default:
                msg = func_L39_0066C3C8(msg, (N_003F4080 **)(guber + 0x38));
                continue;
            }
            break;
        case 2: {
            s32 sound_slot = *(s32 *)(pvars + 0x2CC);
            if (sound_slot != -1) {
                if (((S_1FE020 *)&D_1FE020[sound_slot])->owner == moby && ((S_1FE020 *)&D_1FE020[sound_slot])->on) {
                    func_L39_005F3088(sound_slot);
                }
            }
            *(s32 *)(pvars + 0x2CC) = -1;
            func_L39_005B8978(moby, pvars + 0x2B0, moby + 0x10, 5, 2, 4, 2.0f, 0.0f, 2.0f, 1.0f, 9.0f, 1.0f, 0.0f, -1, 0, 1, -1, 0, 0x1010001);
            func_L01_00451FE0(moby, 15, &D_L40_00242930, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            func_L40_0053F6E0(moby);
            func_L01_004450F0(moby, 0x25, -1);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            func_L39_005F2FF8(moby, 1);
            return;
        }
        default:
            break;
        }
        msg = func_L39_0066C3C8(msg, (N_003F4080 **)(guber + 0x38));
    }
    if (*(s32 *)(pvars + 0x2E0) != 0) {
        func_L40_0053E760(*(s32 *)(pvars + 0x2E0), pvars + 0x2D0, -1, 0);
    }
}
/* localdecomp:end func_L40_003F4080 */
