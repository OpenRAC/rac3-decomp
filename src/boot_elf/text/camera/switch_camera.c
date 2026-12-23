#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/switch_camera.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 382780.c's earlier functions (tools/port_from_us.py) */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_37E0F0;
typedef int Q_37E0F0 __attribute__((mode(TI)));
extern u8 *level_cuboids;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 func_0013D3E0(void);
extern s32 func_0013D3E0(void);
extern s32 func_13D3E0(void);
extern s32 func_0013D3E0(void);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; u16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } E_0037E568;
extern E_0037E568 camera_views_00382BF0[];
typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; s16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } E_0037E630;
extern E_0037E630 camera_views_00382CB8[];
extern f32 render_view_fov_tangent[];
extern void camera_angle_spring(f32 *, f32, f32, f32, f32, f32);
extern s32 timer_tick_short(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 cosine_ease(f32, f32, f32);
extern void view_projection_setup();
void copy_qwords(void *, void *, s32);
typedef struct { u8 pad0[0x50]; void *f50; u8 pad54[0x460 - 0x54]; } CameraViewSlot;
extern CameraViewSlot camera_views[];
extern u8 camera_snapshots[];
extern u8 camera_snapshot_pvars[];
extern s32 camera_callback_counts[2];
extern void (*camera_view_callbacks[2])(s32);
extern void angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
s32 func_00381C88(void *, s32, s32, s32);
extern void moby_remove(s32 p);
extern u8 camera_view_hero_tracks[];
typedef struct { s32 a, b, c, d, e; } CameraClassHandlers;
extern CameraClassHandlers camera_type_table[];

/* localdecomp:start func_003831F0 */
typedef int u128_37EB68 __attribute__((mode(TI)));
typedef struct { u8 p0[0x2B8]; f32 f2B8; u8 p2BC[0xC]; f32 f2C8; u8 p2CC[0x58]; s32 f324; u8 p328[0x138]; } E_37EB68;
extern E_37EB68 camera_views_003831F0[];
extern u8 *level_cameras;
extern u8 camera_pvar_buffers[];
extern void snapshot_camera(s32);
extern void front_camera_class_init(u8 *);
/* Makes camera the active camera of its view. How it takes over depends on the outgoing camera's
   request and the new camera's blend setting: a cut, a timed blend, or starting from the old
   camera's orientation and position. A nonzero force_cut forces the cut. */
void camera_switch(u8 *camera, s32 force_cut) {
    s32 view_index = *(s32 *)(camera + 0x94);
    s32 view_slot = view_index;
    u8 *view = (u8 *)camera_views_003831F0 + view_index * 0x460;
    u8 *previous = *(u8 **)(view + 0x50);
    s32 transition = *(s16 *)(previous + 0x7E);
    u8 *settings;
    s32 blend_mode;
    s32 pvar_offset;
    f32 blend_speed;
    if (force_cut != 0 || *(s32 *)(view + 0x458) > 0) transition = 4;
    settings = *(u8 **)((u8 *)((*(s16 *)(camera + 0x84) << 5) + (s32)level_cameras) + 0x1C);
    blend_mode = 0;
    if (settings != 0) blend_mode = settings[0x1D];
    if (transition == 4) {
        *(s16 *)(view + 0x2A0) = 0;
        *(s16 *)(camera + 0x8E) = 1;
    } else if (transition == 2 || blend_mode == 1 || blend_mode == 5) {
        if (blend_mode == 1) {
            blend_speed = *(f32 *)(camera + 0x78);
            view[0x2A3] = 0;
            if (0.0f < blend_speed) {
                ((E_37EB68 *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->f2C8 = blend_speed;
                ((E_37EB68 *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->f2B8 = blend_speed;
            } else {
                ((E_37EB68 *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->f2C8 = 0.018f;
                ((E_37EB68 *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->f2B8 = 0.018f;
            }
        } else if (blend_mode == 5) {
            blend_speed = *(f32 *)(camera + 0x78);
            view[0x2A3] = 2;
            if (0.0f < blend_speed) {
                ((E_37EB68 *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->f324 = blend_speed;
            } else {
                ((E_37EB68 *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->f324 = 0x28;
            }
        }
        if (*(s16 *)(view + 0x2A0) == 0) {
            *(s16 *)(view + 0x2A0) = 1;
        } else {
            *(s16 *)(view + 0x2A0) = 2;
        }
    } else if (*(s16 *)(previous + 0x7E) == 3 || *(s16 *)(previous + 0x7E) == 5 || blend_mode == 3 || blend_mode == 6) {
        *(u128_37EB68 *)(camera + 0x30) = *(u128_37EB68 *)(previous + 0x30);
        *(u128_37EB68 *)(camera + 0x00) = *(u128_37EB68 *)(previous + 0x00);
        *(u128_37EB68 *)(camera + 0x10) = *(u128_37EB68 *)(previous + 0x10);
        *(u128_37EB68 *)(camera + 0x20) = *(u128_37EB68 *)(previous + 0x20);
        camera[0x7D] = 2;
        if (*(s16 *)(previous + 0x7E) == 5 || blend_mode == 6) {
            blend_speed = *(f32 *)(camera + 0x78);
            view[0x2A3] = 0;
            if (0.0f < blend_speed) {
                ((E_37EB68 *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->f2C8 = blend_speed;
                ((E_37EB68 *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->f2B8 = blend_speed;
            } else {
                ((E_37EB68 *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->f2C8 = 0.018f;
                ((E_37EB68 *)((u8 *)camera_views_003831F0 + view_slot * 0x460))->f2B8 = 0.018f;
            }
        }
    } else {
        *(s16 *)(camera + 0x8E) = 1;
    }
    pvar_offset = view_slot * 0x780;
    *(s16 *)(previous + 0x7E) = 0;
    previous[0x7D] = 0;
    *(s16 *)(previous + 0x8E) = 0;
    *(u8 **)(view + 0x54) = previous;
    copy_qwords(camera_pvar_buffers + pvar_offset, camera_pvar_buffers - 0x280 + pvar_offset, 0x280);
    *(u8 **)(*(u8 **)(view + 0x54) + 0x70) = camera_pvar_buffers + pvar_offset;
    *(u8 **)(view + 0x50) = camera;
    *(u8 **)(camera + 0x70) = camera_pvar_buffers - 0x280 + pvar_offset;
    /* From here on the variable refers to the new camera. */
    previous = camera;
    *(s32 *)(view + 0x454) = 0;
    front_camera_class_init(previous);
    snapshot_camera(view_index);
    *(u128_37EB68 *)view = *(u128_37EB68 *)(previous + 0x30);
    {
        f32 *src = (f32 *)(previous + 0x30);
        f32 *dst = (f32 *)(previous + 0x64);
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
    }
}
/* localdecomp:end func_003831F0 */

/* localdecomp:start func_00383508 */
typedef struct { u8 p0[0xC]; s32 fC; u8 p10[0x24 - 0x10]; s32 f24; } CameraActivationVars;
typedef struct { u8 p0[0x1C]; CameraActivationVars *f1C; } LevelCameraRecord;
typedef struct { u8 p0[0x5D0]; s32 f5D0; u8 p5D4[0x5E0 - 0x5D4]; s32 f5E0; u8 p5E4[0x690 - 0x5E4]; s32 f690; u8 p694[0x6A0 - 0x694]; s32 f6A0; u8 p6A4[0x25CC - 0x6A4]; s32 f25CC; } A_37EE80;
typedef struct { u8 p0[0x24C]; s32 f24C; u8 p250[0x460 - 0x250]; } E_37EE80;
extern u8 *level_cameras_00383508;
typedef struct { u8 p0[0x10]; s32 f10; u8 p14[0xC]; } G2_37EE80;
extern G2_37EE80 *D_001D9E50;
extern A_37EE80 hero;
extern E_37EE80 camera_views_00383508[];
extern u8 camera_view_hero_infos[];
extern s32 point_in_cuboid(void *, s32, s32);
/* Decides whether a camera may take over a view from the current one, using its type's own check
   and then its activation rule (priority at +0x7C, a trigger cuboid, or hero state). Returns 1
   if it may. */
s32 camera_mode_eligible(s32 view_index, u8 *camera, u8 *current) {
    u8 *rule = camera + 0x74;
    s32 (*type_check)(u8 *, u8 *);
    s32 verdict;
    if (camera[0x7C] == 0) return 0;
    type_check = (s32 (*)(u8 *, u8 *))camera_type_table[*(s16 *)(camera + 0x8C)].b;
    if (type_check != 0) {
        verdict = type_check(camera, current);
        if (verdict == -1) return 0;
        if (verdict == 1) return 1;
    }
    switch (*(s32 *)rule) {
    case 1:
    case 2:
        if (rule[9] == 0) break;
    case 0:
        if (current == 0) return 1;
        if (*(s16 *)(current + 0x7E) != 0) return 1;
        if (rule[8] > current[0x7C]) return 1;
        break;
    case 4: {
        CameraActivationVars *e = ((LevelCameraRecord *)(level_cameras_00383508 + *(s16 *)(camera + 0x84) * 32))->f1C;
        if (current != 0 && *(s16 *)(current + 0x7E) == 0 && !(rule[8] > current[0x7C])) break;
        { u8 *p = camera_view_hero_infos + view_index * 0x460; if (point_in_cuboid(p + 0x40, e->fC, 0) != 0) return 1; }
        break;
    }
    case 7: {
        s32 kind = *(s16 *)(camera + 0x86);
        CameraActivationVars *e;
        s32 a5, a7, k;
        if (kind != ((E_37EE80 *)(view_index * 0x460 + (s32)camera_views_00383508))->f24C) break;

        if (*(s16 *)(current + 0x7E) == 0 && !(rule[8] > current[0x7C])) break;
        if (kind != 3) return 1;
        e = ((LevelCameraRecord *)((s32)level_cameras_00383508 + (*(s16 *)(camera + 0x84) << 5)))->f1C;
        if (hero.f25CC == 0x1A) {
            a5 = hero.f690;
            a7 = hero.f6A0;
        } else {
            a5 = hero.f5D0;
            a7 = hero.f5E0;
        }
        k = e->f24;
        if (k < 0) return 1;
        if (a5 != D_001D9E50[k].f10) break;
        if (a7 == 0) return 1;
        break;
    }
    }
    return 0;
}
/* localdecomp:end func_00383508 */

extern CameraClassHandlers camera_type_table[];
/* localdecomp:start func_00383718 */
/* Calls the camera type's first per-frame handler, if it has one. */
void front_camera_class_pre_update(u8 *camera) {
    void (*handler)(u8 *) = (void (*)(u8 *))camera_type_table[*(s16 *)(camera + 0x8C)].e;
    if (handler != 0) {
        handler(camera);
    }
}
/* localdecomp:end func_00383718 */

/* localdecomp:start func_00383760 */
extern u8 D_00222A10_00383760[];
extern u8 D_001D9B10_00383760[8];
extern void front_camera_class_pre_update(u8 *);
extern s32 camera_mode_eligible(s32, u8 *, u8 *);
extern void camera_switch(u8 *, s32);
extern void func_00383128(s32, void *);
extern void run_camera_callbacks(s32);
/* Runs one frame of camera view a0: pre-updates the current camera, switches to any of the 48
   camera slots that may take over, updates it, stores its position and runs the view's queued
   callbacks. Returns -1. */
s32 camera_select(s32 view_index) {
    s32 changed = 0;
    s32 i;
    u8 *current = (u8 *)((CameraViewSlot *)(view_index * 0x460 + (s32)camera_views))->f50;
    u8 *candidate;
    u8 *slot_in_use;
    void (*handler)(u8 *);
    f32 *src;
    f32 *dst;
    front_camera_class_pre_update(current);
    candidate = (u8 *)(view_index * 0x2100 + (s32)D_00222A10_00383760);
    slot_in_use = (u8 *)(view_index * 0x30 + (s32)D_001D9B10_00383760);
    for (i = 0; i < 48; i++) {
        if (*slot_in_use != 0 && candidate != current && camera_mode_eligible(view_index, candidate, current) != 0) {
            current = candidate;
            changed = 1;
        }
        candidate += 0xB0;
        slot_in_use++;
    }
    if (changed != 0) {
        camera_switch(current, 0);
    }
    handler = (void (*)(u8 *))camera_type_table[*(s16 *)(current + 0x8C)].d;
    func_00383128(view_index, current);
    if (handler != 0) {
        handler(current);
    }
    src = (f32 *)(current + 0x30);
    dst = (f32 *)(current + 0x64);
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    run_camera_callbacks(view_index);
    return -1;
}
/* localdecomp:end func_00383760 */

/* localdecomp:start func_003838B0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_37F228;
typedef int Q_37F228 __attribute__((mode(TI)));
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(s32 a, s32 b, f32 x);
/* Expresses the offset from b to a as angles: out[0] is the yaw from forward c around up n
   (signed using d4), out[1] the pitch above that heading, and out[2] the distance. */
void camera_blend_orbit_setup(f32 *out, V_37F228 *target, V_37F228 *origin, V_37F228 *forward, V_37F228 *side, V_37F228 *up) {
    V_37F228 offset, vertical, flat, unit, heading;
    f32 dot, length, angle, half_pi;
    {
        Q_37F228 x, y;
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*origin));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*target));
        __asm__("vsub.xyz %0, %0, %1" : "+j"(x) : "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(offset) : "j"(x));
    }
    dot = vec3_dot(&offset, up);
    vec_set_length((s32)&vertical, (s32)up, dot);
    {
        Q_37F228 x, y;
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(offset));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(vertical));
        __asm__("vsub.xyz %0, %0, %1" : "+j"(x) : "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(flat) : "j"(x));
    }
    dot = vec3_dot(forward, &flat);
    length = vec_length(&flat);
    if (length == 0.0f) length = 0.0001f;
    half_pi = 1.5707964f;
    angle = half_pi - fast_asin(dot / length);
    vec_set_length((s32)&unit, (s32)&flat, 1.0f);
    if (vec3_dot(side, &unit) < 0.0f) angle = -angle;
    out[0] = angle;
    vec_rotate_axis(&heading, forward, up, angle);
    dot = vec3_dot(&heading, &offset);
    length = vec_length(&offset);
    if (length == 0.0f) length = 0.0001f;
    half_pi = half_pi - fast_asin(dot / length);
    vec_set_length((s32)&unit, (s32)&offset, 1.0f);
    angle = -half_pi;
    if (vec3_dot(up, &unit) < 0.0f) angle = half_pi;
    out[1] = angle;
    out[2] = vec_length(&offset);
}
/* localdecomp:end func_003838B0 */
