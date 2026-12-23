#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/water_plane_draw.h"

typedef struct {
    u8 b[16];
} B_003F3C60;
typedef struct {
    u8 pad[0x88];
    s32 tbl[1];
} TeamCodeTable;

typedef struct GuberMessage {
    u8 p0[8];
    s32 type;
    s32 wC;
    s32 time;
    s32 w14;
    s32 data[4];
    u8 p28[0x84 - 0x28];
    struct GuberMessage *next;
} GuberMessage;
typedef struct { s32 w[4]; } B_003F4080;
typedef struct { u8 pad[0x128]; s32 w128; } MpNetworkState;
typedef struct { f32 x, y, z, w; } V_003F4080;
typedef struct { u8 p0[0xD0]; u8 on; u8 pD1[0xDC - 0xD1]; u8 *owner; } MpSoundSlot;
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
} WaterPlaneVars;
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
} WaterCameraView;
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
extern WaterCameraView camera_view;
__asm__(".extern D_L40_002412DC, 16");
extern s32 mp_map_id;
extern P_003F2E88 water_strip_positions[];
extern s32 water_strip_colors[];
extern T_003F2E88 water_strip_uvs[];
extern P_003F2E88 water_tile_positions[];
extern s32 water_tile_colors[];
extern T_003F2E88 water_tile_uvs[];
typedef struct {
    f32 x, y;
} F2_003F2E88;
extern F2_003F2E88 water_plane_scroll_offsets_003F2E88[2] __attribute__((section(".sdata")));
extern f32 water_plane_height;
extern f32 D_001DB7B0_sda[2] __attribute__((section(".sdata")));
__asm__(".extern D_001DB7B0_sda, 8");
extern void packet_set_gs_register(s32, unsigned long);
extern unsigned long texture_tex0_get(s32);
extern void fx_strip_vu1_setup(void);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void vec_scale(void *, void *, f32);
extern void fx_strip(s32, void *, void *, void *, s32);
extern f32 vec_length_xy(void *);

/* water_plane_draw: draw callback of a large scrolling liquid plane (a flat water or lava surface around the arena): first a gradient strip of 6 quads in front of the camera
 * (colours pVar +0x00/+0x04, offset +0x28), then two layers of a 4 x 4 tile grid (tile size +0x18, textures +0x1C + 100 and +101) whose UVs scroll with `water_plane_scroll_offsets` and whose
 * vertex colours fade from +0x0C to +0x10 with the distance from the camera. It builds the quads in the arrays `water_strip_positions` to `water_tile_uvs` and sends them with fx_strip.
 * @param moby the plane moby */
void water_plane_draw(u8 *moby) {
    WaterPlaneVars *pvars;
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

    pvars = *(WaterPlaneVars **)(moby + 0x68);
    save238 = D_L40_00259900.f238;
    save23C = D_L40_00259900.f23C;
    packet_set_gs_register(0x42, 0x3200000044UL);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    if (pvars->w38 != 0) {
        packet_set_gs_register(0x47, 0x5310B);
    } else {
        packet_set_gs_register(0x47, 0x513F1);
    }
    packet_set_gs_register(6, texture_tex0_get(0x16));
    fx_strip_vu1_setup();
    axis_x.x = 1.0f;
    axis_x.y = 0.0f;
    axis_x.z = 0.0f;
    axis_x.w = 1.0f;
    vec_rotate_by_matrix(&axis_x, &axis_x, camera_view.mtx);
    axis_y.x = 0.0f;
    axis_y.y = 1.0f;
    axis_y.z = 0.0f;
    axis_y.w = 1.0f;
    vec_rotate_by_matrix(&axis_y, &axis_y, camera_view.mtx);
    axis_z.x = 0.0f;
    axis_z.y = 0.0f;
    axis_z.z = 1.0f;
    axis_z.w = 1.0f;
    vec_rotate_by_matrix(&axis_z, &axis_z, camera_view.mtx);
    if (fabs_asm(axis_z.z) < fabs_asm(axis_y.z)) {
        axis_y = axis_z;
    }
    if (mp_map_id != 13) {
        axis_x.z = 0.0f;
    }
    vec_set_length(&axis_x, &axis_x, 1.0f);
    if (mp_map_id != 13) {
        axis_y.z = 0.0f;
    }
    vec_set_length(&axis_y, &axis_y, 1.0f);
    vec_set_length(&t0, &axis_x, -75.0f);
    vec_set_length(&t1, &axis_y, -87.0f);
    vec_add_ba(&corners[0], &t0, &t1);
    vec_set_length(&t1, &axis_y, 87.0f);
    vec_add_ba(&corners[2], &t0, &t1);
    vec_set_length(&t0, &axis_x, pvars->strip_offset);
    vec_set_length(&t1, &axis_y, -750.0f);
    vec_add_ba(&corners[1], &t0, &t1);
    vec_set_length(&t1, &axis_y, 750.0f);
    vec_add_ab(&corners[3], &t0, &t1);
    for (i = 0; i < 4; i++) {
        vec_add_ab(&corners[i], &corners[i], &camera_view.pos);
        corners[i].z = water_plane_height;
    }
    vec_sub_ba(&edge_a, &corners[1], &corners[0]);
    vec_sub_ab(&edge_b, &corners[3], &corners[2]);
    for (i = 0; i < 12; i += 2) {
        f = i;
        f /= 10.0f;
        color = colour_lerp(pvars->c0, pvars->c4, f);
        vec_scale(&t0, &edge_a, f);
        vec_add_ab(&t0, &t0, &corners[0]);
        water_strip_colors[i] = color;
        water_strip_uvs[i].u = 0.0f;
        water_strip_uvs[i].v = 0.0f;
        water_strip_positions[i].x = t0.x;
        water_strip_positions[i].y = t0.y;
        water_strip_positions[i].z = t0.z;
        vec_scale(&t0, &edge_b, f);
        vec_add_ab(&t0, &t0, &corners[2]);
        water_strip_colors[i + 1] = color;
        water_strip_uvs[i + 1].u = 0.0f;
        water_strip_uvs[i + 1].v = 0.0f;
        water_strip_positions[i + 1].x = t0.x;
        water_strip_positions[i + 1].y = t0.y;
        water_strip_positions[i + 1].z = t0.z;
    }
    fx_strip(12, water_strip_positions, water_strip_colors, water_strip_uvs, 1);

    gs_regs.f78 = texture_tex0_get(0x16);
    gs_regs.f80 = 0xFF9000000260UL;
    gs_regs.f70 = 0;
    gs_regs.f88 = 0x8000000044UL;
    packet_set_gs_register(0x42, 0x8000000048UL);
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(0x47, 0x513F1);
    near_color = pvars->cC;
    far_color = pvars->c10;
    near_color = colour_lerp(0, near_color, 1.0f);
    far_color = colour_lerp(0, far_color, 1.0f);
    for (j = 0; j < 2; j++) {
        packet_set_gs_register(6, texture_tex0_get(pvars->texture_base + 100 + j));
        for (y = pvars->tile_size * -2.0f; y < pvars->tile_size + pvars->tile_size; y += pvars->tile_size) {
            vertex_count = 0;
            for (x = pvars->tile_size * -2.0f; x < pvars->tile_size + pvars->tile_size; x += pvars->tile_size) {
                f32 layer_number = (f32)(j + 1);
                f32 layer_lift;
                f32 uv_scale = D_001DB7B0_sda[j];
                f32 scroll_u = water_plane_scroll_offsets_003F2E88[j].x;
                f32 scroll_v = water_plane_scroll_offsets_003F2E88[j].y;

                i = vertex_count;
                water_tile_uvs[i].u = x / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_u;
                water_tile_uvs[i].v = y / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_v;
                water_tile_positions[i].x = x + camera_view.pos.x + 1.0f;
                water_tile_positions[i].y = y + camera_view.pos.y + 1.0f;
                layer_lift = layer_number;
                layer_lift *= 0.05f;
                water_tile_positions[i].z = water_plane_height + layer_lift;
                i++;
                water_tile_uvs[i].u = x / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_u;
                water_tile_uvs[i].v = (y + pvars->tile_size) / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_v;
                water_tile_positions[i].x = x + camera_view.pos.x + 1.0f;
                water_tile_positions[i].y = (y + pvars->tile_size) + camera_view.pos.y + 1.0f;
                water_tile_positions[i].z = water_plane_height + layer_lift;
                i++;
                water_tile_uvs[i].u = (x + pvars->tile_size) / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_u;
                water_tile_uvs[i].v = y / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_v;
                water_tile_positions[i].x = (x + pvars->tile_size) + camera_view.pos.x + 1.0f;
                water_tile_positions[i].y = y + camera_view.pos.y + 1.0f;
                water_tile_positions[i].z = water_plane_height + layer_lift;
                i++;
                water_tile_uvs[i].u = (x + pvars->tile_size) / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_u;
                water_tile_uvs[i].v = (y + pvars->tile_size) / (pvars->tile_size + pvars->tile_size) * uv_scale + scroll_v;
                water_tile_positions[i].x = (x + pvars->tile_size) + camera_view.pos.x + 1.0f;
                water_tile_positions[i].y = (y + pvars->tile_size) + camera_view.pos.y + 1.0f;
                water_tile_positions[i].z = water_plane_height + layer_lift;
                for (i = vertex_count; i < vertex_count + 4; i++) {
                    t0.x = water_tile_positions[i].x - camera_view.pos.x;
                    t0.y = water_tile_positions[i].y - camera_view.pos.y;
                    t0.z = water_tile_positions[i].z - camera_view.pos.z;
                    t0.w = 1.0f;
                    f = vec_length_xy(&t0) / (pvars->tile_size + pvars->tile_size);
                    if (f > 1.0f) {
                        f = 1.0f;
                    }
                    water_tile_colors[i] = colour_lerp(near_color, far_color, f);
                }
                vertex_count += 4;
            }
            fx_strip(vertex_count, water_tile_positions, water_tile_colors, water_tile_uvs, 1);
        }
    }
    D_L40_00259900.f238 = save238;
    D_L40_00259900.f23C = save23C;
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L40_003F2E88 */

/* localdecomp:start func_L40_003F3828 */
#include "vu0.h"

typedef struct {
    f32 x, y;
} WaterScrollOffset;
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

extern s32 water_plane_active_id __attribute__((section(".data")));
extern vu0_v4 camera_position;
extern vu0_v4 D_001DE050_sda __attribute__((section(".sdata")));
__asm__(".extern D_001DE050_sda, 8");
extern f32 water_plane_base_height_sda;
extern WaterScrollOffset water_plane_scroll_offsets[2] __attribute__((section(".sdata")));
extern WaterScrollOffset water_plane_scroll_drift[2] __attribute__((section(".sdata")));
extern f32 water_plane_height;
extern f32 water_plane_base_height;
extern f32 *water_plane_height_ptr;
extern s32 frame_counter;
extern f32 D_L40_0024119C;
extern f32 D_001DB7B0_sda[2] __attribute__((section(".sdata")));
__asm__(".extern D_001DB7B0_sda, 8");
extern WaterScrollOffset water_plane_scroll_drift_sda[2] __attribute__((section(".sdata")));
__asm__(".extern D_001DB7C0_sda, 8");
extern void water_plane_draw();
extern void vec_scale(void *, void *, f32);
extern f32 fast_sin(f32);
extern void draw_callback3_add(void *, void *);
extern void draw_callback2_add(void *, void *);

/* water_plane_update: update of the liquid plane: on the first frame sets it up; later it moves the two scroll offsets (`water_plane_scroll_offsets`) with the camera's movement and a constant drift,
 * bobs the plane height `water_plane_height` with a sine of the frame counter, and queues water_plane_draw as a draw callback (the third list when pVar +0x38 is set).
 * Only runs for the plane whose id (pVar +0x30) is the current one, `water_plane_active_id`.
 * @param moby the plane moby */
void water_plane_update(u8 *moby) {
    S_003F3828 *pvars;
    vu0_v4 camera_move;
    vu0_v4 scroll_step;
    f32 *scroll_u;
    f32 *scroll_v;
    s32 i;
    f32 t;

    pvars = *(S_003F3828 **)(moby + 0x68);
    if (water_plane_active_id != pvars->plane_id) {
        return;
    }
    if (moby[0x20] == 0) {
        moby[0x20] = 1;
        moby[0x30] = 0xFF;
        for (i = 0; i < 2; i++) {
            water_plane_scroll_offsets[i].x = 0.0f;
            water_plane_scroll_offsets[i].y = 0.0f;
        }
        D_001DE050_sda = camera_position;
        water_plane_base_height_sda = pvars->f14;
        return;
    }
    t = pvars->f14;
    vec_sub_ab(&camera_move, &camera_position, &D_001DE050_sda);
    D_001DE050_sda = camera_position;
    water_plane_base_height_sda = t;
    if (!(pvars->min_camera_z < camera_position.z)) {
        return;
    }
    scroll_v = &water_plane_scroll_offsets[0].y;
    scroll_u = &water_plane_scroll_offsets[0].x;
    for (i = 0; i < 2; i++) {
        vec_scale(&scroll_step, &camera_move, (D_001DB7B0_sda[i] + D_001DB7B0_sda[i]) / (pvars->tile_size * 5.0f));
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
    t = fast_sin((f32)(frame_counter % 360) * 0.017444445f - 3.14f);
    water_plane_height_ptr = &water_plane_height;
    water_plane_height = water_plane_base_height + t * pvars->bob_amplitude;
    for (i = 0; i < 2; i++) {
        water_plane_scroll_offsets[i].x += water_plane_scroll_drift_sda[i].x * D_L40_0024119C;
        if (water_plane_scroll_offsets[i].x > 1.0f) {
            water_plane_scroll_offsets[i].x -= 1.0f;
        }
        if (water_plane_scroll_offsets[i].x < -1.0f) {
            water_plane_scroll_offsets[i].x += 1.0f;
        }
        water_plane_scroll_offsets[i].y += water_plane_scroll_drift[i].y * D_L40_0024119C;
        if (water_plane_scroll_offsets[i].y > 1.0f) {
            water_plane_scroll_offsets[i].y -= 1.0f;
        }
        if (water_plane_scroll_offsets[i].y < -1.0f) {
            water_plane_scroll_offsets[i].y += 1.0f;
        }
    }
    if (pvars->use_third_list != 0) {
        draw_callback3_add(water_plane_draw, moby);
    } else {
        draw_callback2_add(water_plane_draw, moby);
    }
}
/* localdecomp:end func_L40_003F3828 */

/* localdecomp:start func_L40_003F3C60 */
#include "vu0.h"


extern s32 net_time[];
extern s32 frame_counter;
extern TeamCodeTable *team_code_table __attribute__((section(".data")));
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header(s32, s32, s32, s32, u8 *);
extern f32 rand_angle_mp(void);
extern f32 rand_range_mp(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_distance_xy(void *, void *);
extern s32 anim_frame_reached(void *, f32);
extern s32 func_L40_0053E1A8(void *, s32, s32, s32, f32, f32, f32);
extern u8 *func_L40_0053E760(s32, void *, s32, s32);

/* shock_droid_net_think: the Shock Droid's network think: mode 1 picks a wander spot every 0xA8 frames (a random point within 3 of home, sent as kind 0) and looks for a target (target_find, range 28; kind 1 and mode 4);
 * mode 4 keeps it, re-searching when the target is gone, and sends kind 2 (give up) when the target is out of range (35) or after its shot animation; mode 10 is a cooldown of 0xA8 frames.
 * @param moby the droid */
void shock_droid_net_think(u8 *moby) {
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
            angle = rand_angle_mp();
            radius = rand_range_mp(zero, 3.0f);
            point.x = fast_cos(angle) * radius;
            point.y = fast_sin(angle) * radius;
            point.z = zero;
            vec_add_ab(pvars + 0x220, pvars + 0x1F0, &point);
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            cursor = msg + net_msg_header(1, uid, net_time[0] + 0x1F4, 0, msg);
            *(B_003F3C60 *)cursor = *(B_003F3C60 *)(pvars + 0x220);
            cursor += 0x10;
            *(s32 *)msg = cursor - msg;
        }
        *(s32 *)(pvars + 0x2C0) = func_L40_0053E1A8(moby, team_code_table->tbl[*(s32 *)(pvars + 0x2AC)], 0, 0, 28.0f, -1.0f, 3.0f);
        if (*(s32 *)(pvars + 0x2C0) == -1) {
            return;
        }
        msg = net_msg_alloc();
        if (msg == 0) {
            return;
        }
        cursor = msg + net_msg_header(1, uid, net_time[0] + 0x1F4, 1, msg);
        *(s32 *)cursor = *(s32 *)(pvars + 0x2C0);
        cursor += 4;
        *(s32 *)msg = cursor - msg;
        *(s32 *)(pvars + 0x2A4) = 4;
        break;
    }
    case 4:
        if (func_L40_0053E760(*(s32 *)(pvars + 0x2C0), &point, -1, 0) == 0 &&
            (frame_counter & 0x3F) == (((s32)moby >> 8) & 0x3F)) {
            target = func_L40_0053E1A8(moby, team_code_table->tbl[*(s32 *)(pvars + 0x2AC)], 0, 0, 28.0f, -1.0f, 3.0f);
            *(s32 *)(pvars + 0x2C0) = target;
            if (target != -1) {
                msg = net_msg_alloc();
                if (msg == 0) {
                    return;
                }
                cursor = msg + net_msg_header(1, uid, net_time[0] + 0x1F4, 1, msg);
                *(s32 *)cursor = *(s32 *)(pvars + 0x2C0);
                cursor += 4;
                *(s32 *)msg = cursor - msg;
                *(s32 *)(pvars + 0x2A4) = step;
            } else {
                msg = net_msg_alloc();
                if (msg == 0) {
                    return;
                }
                *(s32 *)msg = net_msg_header(1, uid, net_time[0] + 0x1F4, 2, msg);
                *(s32 *)(pvars + 0x2A4) = 1;
            }
            return;
        }
        if (moby[0x20] == 4 && anim_frame_reached(moby, 14.0f) != 0) {
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            *(s32 *)msg = net_msg_header(1, uid, net_time[0] + 0x1F4, 2, msg);
            *(s32 *)(pvars + 0x2A4) = 10;
            return;
        }
        if (vec_distance_xy(&point, pvars + 0x1F0) > 35.0f) {
            msg = net_msg_alloc();
            if (msg == 0) {
                return;
            }
            target = net_msg_header(1, uid, net_time[0] + 0x1F4, 2, msg);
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
extern MpNetworkState mp_network_state;

extern R_1FE020 mp_sound_state[];
__asm__(".extern D_L40_00242930, 16");
extern V_003F4080 ranger_debris_pieces __attribute__((section(".sdata")));
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern u32 moby_guber_kind(u8 *);
extern s32 moby_guber_take_ownership(u8 *, s32);
extern s32 moby_guber_give_away(u8 *, s32, s32);
extern u8*func_L40_0053E760(s32, void*, s32, s32);
extern u8 *hero_local_get(s32);
extern void sound_stop_mp(s32);
extern void moby_guber_destroy(u8 *);
extern void moby_sounds_stop_mp(void *, s32);
extern GuberMessage *net_msg_recv_free(GuberMessage *, GuberMessage **);
extern void spawn_explosion_effects_mp(u8 *, void *, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                              f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                              s32 h, s32 k);

/* shock_droid_net_messages: processes the Shock Droid's queued network messages once they are due. Type 1: kind 0 walk to a spot (state 7), kind 1 attack a target UID (state 2), kind 2 hover (state 3),
 * kind 3 fire (state 4). Type 2: destroy it with an explosion and debris, stop its sound slot and remove it. Finally resolves the target's position into pVar +0x2D0.
 * @param unit unused first argument
 * @param moby the droid */
void shock_droid_net_messages(s32 unit, u8 *moby) {
    u8 *guber = *(u8 **)(moby + 0x90);
    GuberMessage *msg = *(GuberMessage **)(guber + 0x38);
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 *header;
    s32 i;
    u8 *player;

    while (msg != 0) {
        header = &msg->type;
        if (header[2] > mp_network_state.w128) {
            msg = msg->next;
            continue;
        }
        switch (msg->type) {
        case 1:
            switch (header[3]) {
            case 0:
                moby_set_state(moby, 7, -1);
                if (moby[0x43] != 2) {
                    moby_anim_blend(moby, 2, 0, 6);
                }
                *(B_003F4080 *)(pvars + 0x220) = *(B_003F4080 *)msg->data;
                msg = net_msg_recv_free(msg, (GuberMessage **)(guber + 0x38));
                continue;
            case 2:
                *(f32 *)(pvars + 0x230) = 0.8f;
                *(f32 *)(pvars + 0x238) = 0.5f;
                if (moby[0x43] != 2) {
                    moby_anim_blend(moby, 2, 0, 3);
                }
                moby_set_state(moby, 3, -1);
                if (moby_guber_kind(moby) == 0) {
                    *(s32 *)(pvars + 0x2A4) = 1;
                }
                msg = net_msg_recv_free(msg, (GuberMessage **)(guber + 0x38));
                continue;
            case 3:
                moby_set_state(moby, 4, -1);
                if (moby[0x43] != 3) {
                    moby_anim_blend(moby, 3, 0, 3);
                }
                if (moby_guber_kind(moby) == 0) {
                    *(s32 *)(pvars + 0x2A4) = 10;
                }
                msg = net_msg_recv_free(msg, (GuberMessage **)(guber + 0x38));
                continue;
            case 1:
                moby_set_state(moby, 2, -1);
                *(f32 *)(pvars + 0x230) = 0.8f;
                *(f32 *)(pvars + 0x238) = 0.1f;
                if (moby[0x43] != 2) {
                    moby_anim_blend(moby, 2, 0, 6);
                }
                *(s32 *)(pvars + 0x2E0) = msg->data[0];
                if (moby_guber_kind(moby) == 0) {
                    *(s32 *)(pvars + 0x2A4) = 4;
                    *(s32 *)(pvars + 0x2C0) = *(s32 *)(pvars + 0x2E0);
                }
                msg = net_msg_recv_free(msg, (GuberMessage **)(guber + 0x38));
                if (*(s32 *)(pvars + 0x2E0) != -1) {
                    for (i = 0; i < 4; i++) {
                        player = hero_local_get(i);
                        if (*(s32 *)player == *(s32 *)(pvars + 0x2E0)) {
                            moby_guber_take_ownership(moby, header[2]);
                        }
                    }
                    if (i == 8) {
                        moby_guber_give_away(moby, **(s32 **)(player + 0x2558), header[2]);
                    }
                }
                continue;
            default:
                msg = net_msg_recv_free(msg, (GuberMessage **)(guber + 0x38));
                continue;
            }
            break;
        case 2: {
            s32 sound_slot = *(s32 *)(pvars + 0x2CC);
            if (sound_slot != -1) {
                if (((MpSoundSlot *)&mp_sound_state[sound_slot])->owner == moby && ((MpSoundSlot *)&mp_sound_state[sound_slot])->on) {
                    sound_stop_mp(sound_slot);
                }
            }
            *(s32 *)(pvars + 0x2CC) = -1;
            spawn_explosion_effects_mp(moby, pvars + 0x2B0, moby + 0x10, 5, 2, 4, 2.0f, 0.0f, 2.0f, 1.0f, 9.0f, 1.0f, 0.0f, -1, 0, 1, -1, 0, 0x1010001);
            func_L01_00451FE0(moby, 15, &ranger_debris_pieces, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_guber_destroy(moby);
            moby_set_state(moby, 0x25, -1);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(moby, 1);
            return;
        }
        default:
            break;
        }
        msg = net_msg_recv_free(msg, (GuberMessage **)(guber + 0x38));
    }
    if (*(s32 *)(pvars + 0x2E0) != 0) {
        func_L40_0053E760(*(s32 *)(pvars + 0x2E0), pvars + 0x2D0, -1, 0);
    }
}
/* localdecomp:end func_L40_003F4080 */
