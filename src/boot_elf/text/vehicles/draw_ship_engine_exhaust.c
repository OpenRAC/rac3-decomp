#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/vehicles/draw_ship_engine_exhaust.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

typedef int Q_3BA9A0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BA9A0;
typedef struct { f32 x, y; } ShipExhaustUv;
typedef struct { f32 v[3]; } ShipExhaustVertex;
typedef struct { u8 pad[8]; u8 b8; } ShipExhaustGlow;
extern s32 ship_exhaust_cycle_frames;
extern s32 ship_exhaust_puff_count;
extern s32 ship_exhaust_jet_vector;
extern s32 ship_exhaust_color_start;
extern s32 ship_exhaust_color_end;
extern s32 ship_exhaust_quad_corners;
extern f32 ship_exhaust_puff_growth;
extern s32 ship_exhaust_quad_uvs;
extern f32 ship_exhaust_haze_shift;
extern f32 ship_exhaust_haze_shift_max;
extern s32 ship_exhaust_haze_color_start;
extern s32 ship_exhaust_haze_color_end;
extern s32 ship_exhaust_haze_uv_offsets;
extern s32 D_001D8F00_003C0268;
extern V4_3BA9A0 ship_exhaust_nozzle_offsets[];
extern ShipExhaustGlow *ship_engine_state;
extern ShipExhaustUv D_001DA390_003C0268;
extern s32 D_001DA348_003C0268;
extern s32 D_001DA378_003C0268;
extern V4_3BA9A0 overlay_camera_matrix[];
extern V4_3BA9A0 camera_eye_position[];
extern s32 level_frame_counter;
extern f32 ship_distance_fade;
extern void moby_joint_matrix();
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip_vu1_setup(void);
extern s32 rand_below();
extern void vec4_transform();
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void copy_memory_aligned();
extern long fx_tex0(s32);
extern void fx_strip();
extern f32 vec_distance(void *, void *);
/* localdecomp:start func_003C0268 */
__asm__(".extern D_001D8ED8, 4");
__asm__(".extern D_001D8EDC, 4");
__asm__(".extern D_001D8EF0, 4");
__asm__(".extern D_001D8EC0, 4");
__asm__(".extern D_001D8EC4, 4");
__asm__(".extern D_001D8F10, 4");
__asm__(".extern D_001D8EE0, 4");
__asm__(".extern D_001D8F50, 4");
__asm__(".extern D_001D8ED0, 4");
__asm__(".extern D_001D8ED4, 4");
__asm__(".extern D_001D8EC8, 4");
__asm__(".extern D_001D8ECC, 4");
__asm__(".extern D_001D8F70, 4");
extern s32 ship_exhaust_cycle_frames;
extern s32 ship_exhaust_puff_count;
extern s32 ship_exhaust_jet_vector;
extern s32 ship_exhaust_color_start;
extern s32 ship_exhaust_color_end;
extern s32 ship_exhaust_quad_corners;
extern f32 ship_exhaust_puff_growth;
extern s32 ship_exhaust_quad_uvs;
extern f32 ship_exhaust_haze_shift;
extern f32 ship_exhaust_haze_shift_max;
extern s32 ship_exhaust_haze_color_start;
extern s32 ship_exhaust_haze_color_end;
extern s32 ship_exhaust_haze_uv_offsets;
extern s32 D_001D8F00_003C0268;
extern V4_3BA9A0 ship_exhaust_nozzle_offsets[];
extern ShipExhaustGlow *ship_engine_state;
extern ShipExhaustUv D_001DA390_003C0268;
extern s32 D_001DA348_003C0268;
extern s32 D_001DA378_003C0268;
extern V4_3BA9A0 overlay_camera_matrix[];
extern V4_3BA9A0 camera_eye_position[];
extern s32 level_frame_counter;
extern f32 ship_distance_fade;
extern void moby_joint_matrix();
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_strip_vu1_setup(void);
extern s32 rand_below();
extern void vec4_transform();
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_scale(f32 *, void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void copy_memory_aligned();
extern long fx_tex0(s32);
extern void fx_strip();
extern f32 vec_distance(void *, void *);
extern void world_to_screen_uv();
/* Draws the exhaust of a moby's six engine nozzles: a series of puffs per nozzle drifting along
   the jet, each drawn as a colored quad and then as a second quad with screen-space texture
   coordinates, probably a heat haze. Also gives each glow particle a random rotation. */
void draw_ship_engine_exhaust(void *moby) {
    V4_3BA9A0 nozzle_pos, m10, m20, puff_pos;
    V4_3BA9A0 corners[4];
    V4_3BA9A0 moby_matrix[4];
    s32 phase_frame;
    V4_3BA9A0 *nozzle;
    ShipExhaustUv *dst;
    f32 max_shift;
    s32 frames_per_puff;
    f32 shift;
    s32 i;
    s32 j;
    s32 k;
    ShipExhaustGlow **glow_table;
    f32 s;
    s32 r;
    s32 color;
    f32 age;
    glow_table = &ship_engine_state;
    packet_set_gs_register(8, 5);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(0x47, 0x513F1);
    fx_strip_vu1_setup();
    frames_per_puff = ship_exhaust_cycle_frames / ship_exhaust_puff_count;
    phase_frame = (level_frame_counter + frames_per_puff) % ship_exhaust_cycle_frames;
    phase_frame = level_frame_counter + phase_frame / frames_per_puff * frames_per_puff;
    moby_joint_matrix((u8 *)moby, 0, (u8 *)moby_matrix);
    for (i = 0; i < 6; i++) {
        r = (u8)rand_below(0xFF);
        (*(ShipExhaustGlow **)((u32)glow_table + (i << 2) + 4))->b8 = r;
        vec4_transform(&nozzle_pos, &ship_exhaust_nozzle_offsets[i], moby_matrix);
        for (j = 0; j < ship_exhaust_puff_count; j++) {
            nozzle = &ship_exhaust_nozzle_offsets[i];
            age = (f32)((phase_frame + ship_exhaust_cycle_frames / ship_exhaust_puff_count * j) % ship_exhaust_cycle_frames) / (f32)ship_exhaust_cycle_frames;
            if (0.0f < nozzle->y) vec_rotate_by_matrix(&m10, &ship_exhaust_jet_vector, moby_matrix);
            else vec_rotate_by_matrix(&m10, &D_001D8F00_003C0268, moby_matrix);
            vec_scale((f32 *)&m10, &m10, age);
            vec_add_ab(&puff_pos, &nozzle_pos, &m10);
            shift = 1.0f;
            color = colour_lerp(ship_exhaust_color_start, ship_exhaust_color_end, age);
            for (k = 0; k < 4; k++) {
                V4_3BA9A0 *pm = &((V4_3BA9A0 *)&ship_exhaust_quad_corners)[k];
                s32 *pf = &(&D_001DA378_003C0268)[k];
                ShipExhaustVertex *pc = &((ShipExhaustVertex *)&D_001DA348_003C0268)[k];
                *pf = color;
                m20 = *pm;
                s = ship_exhaust_puff_growth * age + shift;
                m20.y *= s;
                m20.z *= s;
                vec_rotate_by_matrix(&corners[k], &m20, overlay_camera_matrix);
                vec_scale((f32 *)&corners[k], &corners[k], ship_distance_fade);
                vec_add_ab(&corners[k], &corners[k], &puff_pos);
                copy_memory_aligned(pc, &corners[k], 0xC);
                dst = &(&D_001DA390_003C0268)[k];
                {
                    f32 *a = (f32 *)&((ShipExhaustUv *)&ship_exhaust_quad_uvs)[k], *b = (f32 *)dst;
                    s32 c;
                    for (c = 1; c != -1; c--) *b++ = *a++;
                }
            }
            packet_set_gs_register(6, fx_tex0(0x16));
            packet_set_gs_register(0x42, 0x800000006AUL);
            fx_strip(4, &D_001DA348_003C0268, &D_001DA378_003C0268, &D_001DA390_003C0268, 1);
            shift = ship_exhaust_haze_shift * (1.0f / (vec_distance(&puff_pos, camera_eye_position) + 1.0f));
            max_shift = ship_exhaust_haze_shift_max;
            if (max_shift < shift) shift = max_shift;
            else if (shift < -max_shift) shift = -max_shift;
            color = colour_lerp(ship_exhaust_haze_color_start, ship_exhaust_haze_color_end, age);
            for (k = 0; k < 4; k++) {
                (&D_001DA378_003C0268)[k] = color;
                world_to_screen_uv(&corners[k], &(&D_001DA390_003C0268)[k], &((f32 *)&D_001DA390_003C0268 + 1)[k * 2]);
                (&D_001DA390_003C0268)[k].x += ((ShipExhaustUv *)&ship_exhaust_haze_uv_offsets)[k].x * shift;
                ((f32 *)&D_001DA390_003C0268 + 1)[k * 2] += ((ShipExhaustUv *)((f32 *)&ship_exhaust_haze_uv_offsets + 1))[k].x * shift;
            }
            packet_set_gs_register(6, fx_tex0(-1));
            packet_set_gs_register(0x42, 0x8000000054UL);
            fx_strip(4, &D_001DA348_003C0268, &D_001DA378_003C0268, &D_001DA390_003C0268, 1);
        }
    }
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_003C0268 */
