#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/variants/levels/shared/moby/moby_explosion_effects.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} RailMemberVars;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    RailMemberVars *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} RailMemberMoby;
typedef struct { u8 b[256]; } C_3B9B00;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} RailMemberVars1D94;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    RailMemberVars1D94 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} RailMemberMoby1D94;
typedef struct { u8 b[256]; } C_3B9D08;
typedef struct {
    u8 pad0[28];
    f32 f28;
    u8 pad1[104];
    f32 f136;
    u8 pad2[28];
    s32 i168;
    u8 pad3[4];
    u8 v176[16];
} RailMemberVars1C87;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 b33;
    u8 pad1[15];
    u8 b49;
    u8 pad2[2];
    u16 h52;
    u8 pad3[50];
    RailMemberVars1C87 *vars;
    u8 pad4[62];
    s16 oclass;
    u8 pad5[84];
} RailMemberMoby1C87;
typedef struct {
    u8 pad0[28];
    f32 f28;
    u8 pad1[104];
    f32 f136;
    u8 pad2[28];
    s32 i168;
    u8 pad3[4];
    u8 v176[16];
} RailMemberVars1A78;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 b33;
    u8 pad1[15];
    u8 b49;
    u8 pad2[2];
    u16 h52;
    u8 pad3[50];
    RailMemberVars1A78 *vars;
    u8 pad4[62];
    s16 oclass;
    u8 pad5[84];
} RailMemberMoby1A78;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} RailMemberVars1C46;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    RailMemberVars1C46 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} RailMemberMoby1C46;
typedef struct { u8 b[256]; } C_3BA2E8;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} RailMemberVars127D;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    RailMemberVars127D *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} RailMemberMoby127D;
typedef struct { u8 b[256]; } C_3BA4F0;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x88 - 0x20];
    f32 f88;
    u8 pad8C[0xA8 - 0x8C];
    int iA8;
    u8 padAC[0xB0 - 0xAC];
    u8 bB0[1];
} RailMemberVars1C4D;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 b21;
    u8 pad22[0x31 - 0x22];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    RailMemberVars1C4D *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} RailMemberMoby1C4D;
typedef struct { u8 b[256]; } C_3BA6D0;
typedef struct {
    u8 pad0[28];
    f32 phase;
    u8 pad20[136 - 32];
    f32 size;
    u8 pad8C[168 - 140];
    s32 range;
    u8 padAC[4];
    u8 trail0[32];
    u8 trail1[32];
} RailMemberVars1290;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 group;
    u8 pad22[49 - 34];
    u8 visible;
    u8 pad32[2];
    u16 flags;
    u8 pad36[104 - 54];
    RailMemberVars1290 *vars;
    u8 pad6C[170 - 108];
    s16 oclass;
    u8 padAC[84];
} RailMemberMoby1290;
typedef struct {
    u8 pad[0x1C];
    f32 f1C;
    u8 pad2[0x88 - 0x20];
    f32 f88;
    u8 pad3[0xA8 - 0x8C];
    int xA8;
    u8 pad4[0xB0 - 0xAC];
    u8 xB0[4];
} S_3BAAD8v;
typedef struct {
    u8 pad[0x20];
    u8 b20;
    u8 b21;
    u8 pad2[0x31 - 0x22];
    u8 b31;
    u8 pad3[0x34 - 0x32];
    u16 h34;
    u8 pad4[0x68 - 0x36];
    S_3BAAD8v *v;
    u8 pad5[0xAA - 0x6C];
    s16 hAA;
} S_3BAAD8m;

typedef struct {
    u8 pad[0x24];
    f32 f24;
} RailMobyClass;
typedef struct {
    u8 pad[0xC];
    s32 iC;
    u8 pad2[0xAC - 0x10];
    s16 hAC;
} RailGroupVars;
typedef struct {
    u8 pad[0x20];
    u8 b20;
    u8 b21;
    u8 pad2[0x24 - 0x22];
    RailMobyClass *p24;
    u8 pad3[0x2C - 0x28];
    f32 f2C;
    u8 pad4[0x34 - 0x30];
    u16 h34;
    u8 pad5[0x68 - 0x36];
    RailGroupVars *v;
    u8 pad6[0xAA - 0x6C];
    s16 hAA;
} RailGroupMoby;

typedef struct {
    u8 pad0[0x84];
    s16 h84;
    u8 pad86[0x9C - 0x86];
    s32 i9C;
} RailBlinkVars;
typedef struct {
    u8 pad0[0x68];
    RailBlinkVars *vars;
    u8 pad6C[0x78 - 0x6C];
    s32 i78;
    u8 pad7C[0xAA - 0x7C];
    s16 hAA;
} RailBlinkMoby;


/* localdecomp:start func_L01_003BC530 */
extern void (**class_vtable_get(s32, s32, s32))(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern u8 camera_transform[];
extern u8 D_L01_002BB070[];

/* Moby update by state. State 0 passes the moby and the block D_L01_002BB070 to entry 0 of class
   0x194C's function table, then goes to state 1, which stops its sounds and sets mode bits
   (probably switching it off). State 2 probes the ground under it while it is visible and the
   camera is within 32 units. State 3 counts 501 frames and then goes back to state 1. */
void func_L01_003BC530(u8 *moby) {
    void (**interface)(void *, void *);
    s32 frames;

    switch (moby[0x20]) {
    case 0:
        interface = class_vtable_get(0x194C, 0, 4);
        if (interface != 0) {
            (*interface)(moby, D_L01_002BB070);
        }
        goto call;
    case 1:
        goto body;
    case 2:
        if (moby[0x31] != 0) {
            if (vec_distance_squared(camera_transform, moby + 0x10) < 1024.0f) {
                moby_ground_probe(moby);
                moby[0x6F] = 0x1E;
            }
        }
        break;
    case 3:
        frames = *(u16 *)(moby + 0x96) + 1;
        *(u16 *)(moby + 0x96) = frames;
        if ((u16)frames < 0x1F5) {
            break;
        }
    call:
        moby_set_state(moby, 1, -1);
    body:
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
        *(u16 *)(moby + 0x34) |= 2;
        break;
    }
}
/* localdecomp:end func_L01_003BC530 */

/* localdecomp:start func_L01_003BC658 */
/* Returns D_L01_002BB070, the block that the state-0 setup above passes to class 0x194C. */
u8 *func_L01_003BC658(void) {
    return D_L01_002BB070;
}
/* localdecomp:end func_L01_003BC658 */

/* localdecomp:start func_L01_003BC668 */
extern u8 zero_vector[8];
extern u8 *moby_get_walker(void *);
extern void explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_break_apart(void *m, s32 a, void *b, s32 c, s32 d, f32 x0, f32 x1, f32 x2, f32 x3, f32 x4, u8 e, f32 x5, f32 x6, s32 f, s32 g);
extern s32 moby_play_sound(s32, s32, void *);

/* Destruction effects for the moby: an explosion at its position, a call to `moby_break_apart`
   (probably throwing its pieces) with the walker's current step as their velocity, or zero if it
   is not a walker, and its class sound 3. */
void moby_explosion_effects(u8 *moby) {
    vu0_q velocity;
    vu0_q *velocity_ptr;
    u8 *walker;

    velocity_ptr = &velocity;
    velocity = *(vu0_q *)zero_vector;
    walker = moby_get_walker(moby);
    if (walker != 0) {
        velocity = *(vu0_q *)(walker + 0xA0);
    }
    explosion_spawn(moby + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.5f, 0.0f, 0.0f, 2.0f, 1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    moby_break_apart(moby, 0x1FFF, velocity_ptr, 1, 0x14, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
    moby_play_sound(3, 0, moby);
}
/* localdecomp:end func_L01_003BC668 */

/* localdecomp:start func_L01_003BC7D0 */
extern void moby_remove(void *);
extern s32 target_arrow_target_in_view(void *, void *);
extern f32 angle_add(f32, f32);
extern void draw_callback_add(void *, void *);
extern void target_arrow_draw(u8 *);
extern f32 target_arrow_fade_step;
__asm__(".extern D_L01_001DE9AC, 4");
extern f32 target_arrow_spin_step;
__asm__(".extern D_L01_001DE9B4, 4");
extern f32 target_arrow_blend_rate;
__asm__(".extern D_L01_001DE9C4, 4");
extern f32 target_arrow_blend_min_step;
__asm__(".extern D_L01_001DE9C8, 4");

/* Update of what is probably an arrow that points at a target. Fades it in, or out and removes
   the moby once the flag at pvars +0x14 is set; eases the blend at pvars +0x18 towards 1 while
   the target is wholly in view and towards 0 otherwise; spins the moby about its x axis and
   queues its draw callback. */
void target_arrow_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 fade;
    f32 fade_step;

    if (*(s32 *)(pvars + 0x14) != 0) {
        fade_step = target_arrow_fade_step;
        *(f32 *)(pvars + 0x10) = *(f32 *)(pvars + 0x10) - fade_step;
        if (*(f32 *)(pvars + 0x10) < fade_step) {
            moby_remove(moby);
            return;
        }
    } else if (*(f32 *)(pvars + 0x10) < 1.0f) {
        fade = *(f32 *)(pvars + 0x10) + target_arrow_fade_step;
        *(f32 *)(pvars + 0x10) = fade;
        if (1.0f < fade) {
            *(f32 *)(pvars + 0x10) = 1.0f;
        }
    }
    if (target_arrow_target_in_view(moby, pvars) != 0) {
        *(f32 *)(pvars + 0x18) = *(f32 *)(pvars + 0x18) + ((1.0f - *(f32 *)(pvars + 0x18)) * target_arrow_blend_rate + target_arrow_blend_min_step);
    } else {
        *(f32 *)(pvars + 0x18) = *(f32 *)(pvars + 0x18) - (*(f32 *)(pvars + 0x18) * target_arrow_blend_rate + target_arrow_blend_min_step);
    }
    if (*(f32 *)(pvars + 0x18) > 1.0f) {
        *(f32 *)(pvars + 0x18) = 1.0f;
    } else if (*(f32 *)(pvars + 0x18) < 0.0f) {
        *(f32 *)(pvars + 0x18) = 0.0f;
    }
    *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), target_arrow_spin_step);
    draw_callback_add(target_arrow_draw, moby);
}
/* localdecomp:end func_L01_003BC7D0 */

/* localdecomp:start func_L01_003BC920 */
extern f32 vec_distance(void *, void *);
extern s32 sphere_frustum_classify(void *, f32);
extern u8 camera_position[];
extern f32 target_arrow_point_w_base;
__asm__(".extern D_L01_001DE9B8, 4");
extern f32 target_arrow_point_w_per_unit;
__asm__(".extern D_L01_001DE9BC, 4");
extern f32 target_arrow_view_radius;
__asm__(".extern D_L01_001DE9C0, 4");

/* Sets the target point's w (+0xC) from its distance to the camera (a base plus a per-unit
   amount), then returns 1 if a sphere of radius `target_arrow_view_radius` about the point is wholly inside
   the view. */
s32 target_arrow_target_in_view(void *moby, void *target) {
    f32 distance = vec_distance(target, camera_position);
    f32 radius = target_arrow_view_radius;
    *(f32 *)((u8 *)target + 0xC) = target_arrow_point_w_base + distance * target_arrow_point_w_per_unit;
    return sphere_frustum_classify(target, radius) == 1;
}
/* localdecomp:end func_L01_003BC920 */

/* localdecomp:start func_L01_003BC978 */
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(f32, void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_from_angles(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void packet_set_gs_register(s32, unsigned long);
extern long fx_tex0(s32);
extern void fx_strip_vu1_setup(void);
extern void fx_strip(s32, void *, void *, void *, s32);
extern u8 camera_forward[];
__asm__(".extern D_L01_001DE990, 8");
extern u8 target_arrow_screen_offset;
__asm__(".extern D_L01_001DE9E0, 8");
extern u8 target_arrow_strip8_uvs;
extern u8 target_arrow_strip8_verts[];
extern u8 target_arrow_strip15_verts[];
extern u8 target_arrow_strip15_uvs[];
extern f32 target_arrow_vertex_buffer[];
extern s32 target_arrow_vertex_colors;
__asm__(".extern D_L01_001E2178, 64");
extern u8 game_camera[];
extern u8 hero[];
__asm__(".extern D_L01_001DE980, 4");
extern f32 target_arrow_length_scale;
__asm__(".extern D_L01_001DE984, 4");
extern f32 target_arrow_width_scale;
__asm__(".extern D_L01_001DE9A0, 4");
extern f32 target_arrow_camera_distance;
__asm__(".extern D_L01_001DE9A4, 4");
extern f32 target_arrow_screen_scale;
__asm__(".extern D_L01_001DE9A8, 4");
extern f32 target_arrow_pointing_scale;
__asm__(".extern D_L01_001DE9CC, 4");
extern f32 target_arrow_pitch_scale;
__asm__(".extern D_L01_001DE9D0, 4");
extern f32 target_arrow_pointing_pitch;
__asm__(".extern D_L01_001DE9D4, 4");
extern s32 target_arrow_texture;

/* Draw callback of the arrow. Places the moby at a fixed distance from the camera, blending from
   a fixed spot on screen (blend 0) to the direction of the target (blend 1), scales it by the
   fade, turns it to face from the hero to the target, then builds its matrix and draws two
   textured strips. */
void target_arrow_draw(u8 *moby) {
    f32 screen_point[4];
    f32 target_point[4];
    f32 offset[4];
    f32 arrow_pos[4];
    f32 vertex[4];
    f32 row_x[4];
    f32 row_y[4];
    f32 row_z[4];
    f32 row_pos[4];
    u8 *pvars;
    f32 scale;
    f32 fade;
    f32 blend;
    f32 pitch;
    f32 g;
    f32 min_scale;
    s32 i;
    u8 *view_data;
    s32 count_a;
    s32 count_b;
    u8 *verts_a;
    u8 *verts_b;
    u8 *uvs_a;
    u8 *uvs_b;
    f32 *o;
    s32 *color_ptr;
    s32 color;
    f32 x;
    f32 y;
    f32 z;
    u8 *s;

    pvars = *(u8 **)(moby + 0x68);
    view_data = game_camera;
    vec_rotate_by_matrix(offset, &target_arrow_screen_offset, camera_forward);
    vec_set_length(target_arrow_camera_distance, screen_point, offset);
    vec_add_ab(screen_point, screen_point, (camera_forward - 0x20));
    vec_sub_ba(offset, pvars, (camera_forward - 0x20));
    vec_set_length(target_arrow_camera_distance, target_point, offset);
    vec_add_ab(target_point, target_point, (camera_forward - 0x20));
    vec_sub_ba(offset, target_point, screen_point);
    vec_scale(arrow_pos, offset, *(f32 *)(pvars + 0x18));
    vec_add_ba(arrow_pos, arrow_pos, screen_point);
    vec_sub_ba(offset, arrow_pos, (camera_forward - 0x20));
    vec_set_length(target_arrow_camera_distance, arrow_pos, offset);
    vec_add_ab(arrow_pos, arrow_pos, (camera_forward - 0x20));
    fade = *(f32 *)(pvars + 0x10);
    blend = *(f32 *)(pvars + 0x18);
    min_scale = fade * target_arrow_screen_scale;
    scale = fade * target_arrow_pointing_scale;
    scale -= min_scale;
    scale *= blend;
    scale += min_scale;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * scale;
    vec_sub_ba(offset, pvars, hero + 0x80);
    *(f32 *)(moby + 0xF8) = fast_atan2(offset[0], offset[1]);
    pitch = angle_between(*(f32 *)(moby + 0xF8), *(f32 *)(camera_forward - 8));
    pitch -= 1.5707964f;
    pitch *= 0.63661975f;
    pitch *= target_arrow_pitch_scale;
    *(f32 *)(moby + 0xF4) = (target_arrow_pointing_pitch - pitch) * *(f32 *)(pvars + 0x18) + pitch;
    mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
    vec_scale(offset, moby + 0xC0, (*(f32 *)(pvars + 0x18) * 0.5f + 0.5f) * scale * target_arrow_length_scale);
    vec_sub_ab(arrow_pos, arrow_pos, offset);
    matrix_from_angles(row_x, moby + 0xF0);
    vec_scale(row_x, row_x, target_arrow_length_scale * scale);
    vec_scale(row_y, row_y, target_arrow_width_scale * scale);
    vec_scale(row_z, row_z, target_arrow_width_scale * scale);
    *(vu0_q *)row_pos = *(vu0_q *)arrow_pos;
    row_pos[3] = 1.0f;
    packet_set_gs_register(8, 0);
    packet_set_gs_register(0x14, 0xFF9000000260UL);
    packet_set_gs_register(0x47, 0x5360B);
    packet_set_gs_register(6, fx_tex0(target_arrow_texture));
    packet_set_gs_register(0x42, 0x8000000044UL);
    fx_strip_vu1_setup();
    /* Give all 16 vertex colors the same value. */
    color_ptr = &target_arrow_vertex_colors + 15;
    color = 0x411465B7;
    for (i = 15; i >= 0; i--) {
        *color_ptr = color;
        color_ptr--;
    }
    /* The order of the two strips depends on whether the arrow points away from the camera (yaws
       within 90 degrees), probably so the nearer one is drawn last. */
    if (angle_between(*(f32 *)(moby + 0xF8), *(f32 *)(view_data + 0x158)) < 1.5707964f) {
        uvs_a = &target_arrow_strip8_uvs;
        verts_a = target_arrow_strip8_verts;
        count_a = 8;
        verts_b = target_arrow_strip15_verts;
        count_b = 15;
        uvs_b = target_arrow_strip15_uvs;
    } else {
        uvs_b = &target_arrow_strip8_uvs;
        verts_a = target_arrow_strip15_verts;
        count_a = 15;
        uvs_a = target_arrow_strip15_uvs;
        count_b = 8;
        verts_b = target_arrow_strip8_verts;
    }
    for (i = 0; i < count_a; i++) {
        vec4_transform(vertex, verts_a + i * 0x10, row_x);
        x = vertex[0];
        y = vertex[1];
        z = vertex[2];
        target_arrow_vertex_buffer[i * 3] = x;
        target_arrow_vertex_buffer[i * 3 + 1] = y;
        target_arrow_vertex_buffer[i * 3 + 2] = z;
    }
    fx_strip(count_a, target_arrow_vertex_buffer, &target_arrow_vertex_colors, uvs_a, 1);
    for (i = 0; i < count_b; i++) {
        vec4_transform(vertex, verts_b + i * 0x10, row_x);
        x = vertex[0];
        y = vertex[1];
        z = vertex[2];
        target_arrow_vertex_buffer[i * 3] = x;
        target_arrow_vertex_buffer[i * 3 + 1] = y;
        target_arrow_vertex_buffer[i * 3 + 2] = z;
    }
    fx_strip(count_b, target_arrow_vertex_buffer, &target_arrow_vertex_colors, uvs_b, 1);
}
/* localdecomp:end func_L01_003BC978 */
