#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001d7c50.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/effects/flux_trail_ribbon_draw.h"

typedef struct {
    char pad0[0x10];
    char pos[0x2];
    s16 active;
    char pad14[0x18 - 0x14];
    f32 roll;
    f32 spin;
    char pad20[0x40 - 0x20];
} Entry;
typedef struct {
    char pad0[0x1A];
    s16 trail_slot;
} Vars;
typedef struct {
    char pad0[0x68];
    Vars *vars;
} Moby;
typedef struct {
    s32 unk0;
    s32 offset;
} Info;
typedef struct {
    u8 pad0[24];
    s32 x18;
    u8 pad1[20];
} S_27F600;
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    u8 f10[16];
} ShockDrawTarget;
typedef struct {
    u8 pad0[24];
    ShockDrawTarget *src;
    u8 pad1C[20];
} ShockDrawSlot;
typedef struct {
    u8 pad0[124];
    s32 f124;
    u8 pad128[8];
    s32 f136;
    u8 pad140[20];
} Sub_0034CC80;
typedef struct {
    u8 pad0[48];
    Sub_0034CC80 sub;
} Entry_0034CC80;
typedef int s128 __attribute__((mode(TI)));

#include "vu0.h"

static __inline__ void qcopy_00348A98(void *dst, void *src) {
    *(vu0_q *)dst = *(vu0_q *)src;
}

/* localdecomp:start func_L01_00348620 */
#include "vu0.h"
typedef struct {
    vu0_v4 vertices[4];
    u32 colors[4];
    f32 uv[4][2];
    long mode, texture, alpha, bits;
} FluxRibbonPacket;
typedef struct { vu0_v4 pos; u8 rest[0x20]; } FluxRibbonPoint;
extern s32 flux_ribbon_core_texture, flux_ribbon_glow_texture;
extern f32 flux_ribbon_u_offset, flux_ribbon_glow_width_scale;
extern u32 flux_ribbon_core_start_color, flux_ribbon_core_end_color, flux_ribbon_glow_start_color, flux_ribbon_glow_end_color;
typedef struct { u8 pad0[0x16B0]; s32 mode; u8 pad16B4[0x25C4-0x16B4]; s32 state; } FluxTrailHero;
extern FluxTrailHero hero_00348620;
extern vu0_v4 camera_position_00348620;
__asm__(".extern D_L01_001DD348, 4");
__asm__(".extern D_L01_001DD34C, 4");
__asm__(".extern D_L01_001DD340, 4");
__asm__(".extern D_L01_001DD33C, 4");
__asm__(".extern D_L01_001DD32C, 4");
__asm__(".extern D_L01_001DD334, 4");
__asm__(".extern D_L01_001DD330, 4");
__asm__(".extern D_L01_001DD338, 4");
/* Draws the ribbon along the shot's point list as two layers of quads, a narrow core and a wider
   glow, each segment turned to face the camera. Alpha comes from pvars +0x22 times +0x24 and is
   halved in hero state 29 or when the hero's word at +0x16B0 is set; the colors blend from the
   start values to the end values along the line. */
void flux_trail_ribbon_draw(u8 *moby)
{
    extern char *entity_slot_data(s32, s32);
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern void fx_quad_draw(void *, s32, s32);
    FluxRibbonPacket core, glow;
    vu0_v4 side, half_width, from_camera, tangent;
    u32 end_core;
    u8 *pvars = *(u8 **)(moby + 0x68);
    FluxRibbonPoint *points;
    f32 alpha_scale, step, t;
    u32 begin_core, begin_glow, end_glow;
    s32 i;

    if (*(s16 *)(pvars + 0x20) < 2 || *(s16 *)(pvars + 0x22) == 0) return;
    points = *(FluxRibbonPoint **)(entity_slot_data(0xC04, *(s16 *)(pvars + 0x1A)) + *(s16 *)(pvars + 0x18) * 4);
    fx_quad_setup(&core, flux_ribbon_core_texture, 1, 0x80);
    core.uv[0][0] = 0.0f;
    core.uv[0][1] = 0.0f;
    core.uv[1][0] = 0.0f;
    core.uv[1][1] = 1.0f;
    core.uv[2][0] = 1.0f;
    core.uv[2][1] = 0.0f;
    core.uv[3][0] = 1.0f;
    core.uv[3][1] = 1.0f;
    core.uv[0][0] = core.uv[1][0] = core.uv[0][0] + flux_ribbon_u_offset;
    core.uv[2][0] = core.uv[3][0] = core.uv[2][0] + flux_ribbon_u_offset;
    fx_quad_setup(&glow, flux_ribbon_glow_texture, 1, 0x80);
    glow.uv[0][0] = 0.0f;
    glow.uv[0][1] = 0.0f;
    glow.uv[1][0] = 0.0f;
    glow.uv[1][1] = 1.0f;
    glow.uv[2][0] = 1.0f;
    glow.uv[2][1] = 0.0f;
    glow.uv[3][0] = 1.0f;
    glow.uv[3][1] = 1.0f;
    glow.uv[0][0] = glow.uv[1][0] = glow.uv[0][0] + flux_ribbon_u_offset;
    glow.uv[2][0] = glow.uv[3][0] = glow.uv[2][0] + flux_ribbon_u_offset;
    alpha_scale = *(s16 *)(pvars + 0x22) * *(f32 *)(pvars + 0x24);
    if (hero_00348620.state == 0x1D || hero_00348620.mode != 0) alpha_scale *= 0.5f;
    {
        f32 f;
        s32 a;
        a = flux_ribbon_core_start_color >> 24;
        f = a;
        f *= alpha_scale;
        a = f;
        begin_core = (a << 24) | (flux_ribbon_core_start_color & 0xFFFFFF);
        a = flux_ribbon_core_end_color >> 24;
        f = a;
        f *= alpha_scale;
        a = f;
        end_core = (a << 24) | (flux_ribbon_core_end_color & 0xFFFFFF);
        a = flux_ribbon_glow_start_color >> 24;
        f = a;
        f *= alpha_scale;
        a = f;
        begin_glow = (a << 24) | (flux_ribbon_glow_start_color & 0xFFFFFF);
        a = flux_ribbon_glow_end_color >> 24;
        f = a;
        f *= alpha_scale;
        a = f;
        end_glow = (a << 24) | (flux_ribbon_glow_end_color & 0xFFFFFF);
    }
    core.colors[0] = core.colors[1] = begin_core;
    glow.colors[0] = glow.colors[1] = begin_glow;
    vec_sub_ba(&from_camera, &points[0], &camera_position_00348620);
    vec_sub_ab(&tangent, &points[1], &points[0]);
    vec3_cross(&side, &tangent, &from_camera);
    vec_set_length(&half_width, &side, points[0].pos.w);
    vec_add_ba(&core.vertices[0], &points[0], &half_width);
    vec_sub_ba(&core.vertices[1], &points[0], &half_width);
    vec_scale((f32 *)&half_width, (f32 *)&half_width, flux_ribbon_glow_width_scale);
    vec_add_ab(&glow.vertices[0], &points[0], &half_width);
    vec_sub_ab(&glow.vertices[1], &points[0], &half_width);
    step = 1.0f / *(s16 *)(pvars + 0x20);
    for (i = 1; i < *(s16 *)(pvars + 0x20); i++) {
        vec_sub_ab(&from_camera, &points[i], &camera_position_00348620);
        vec_sub_ab(&tangent, &points[i], &points[i - 1]);
        vec3_cross(&side, &tangent, &from_camera);
        vec_set_length(&half_width, &side, points[i].pos.w);
        vec_add_ba(&core.vertices[2], &points[i], &half_width);
        vec_sub_ba(&core.vertices[3], &points[i], &half_width);
        vec_scale((f32 *)&half_width, (f32 *)&half_width, flux_ribbon_glow_width_scale);
        vec_add_ba(&glow.vertices[2], &points[i], &half_width);
        vec_sub_ba(&glow.vertices[3], &points[i], &half_width);
        t = i * step;
        core.colors[2] = core.colors[3] = colour_lerp(begin_core, end_core, t);
        glow.colors[2] = glow.colors[3] = colour_lerp(begin_glow, end_glow, t);
        fx_quad_draw(&core, 0, 0);
        fx_quad_draw(&glow, 0, 0);
        *(vu0_q *)&core.vertices[0] = *(vu0_q *)&core.vertices[2];
        *(vu0_q *)&core.vertices[1] = *(vu0_q *)&core.vertices[3];
        *(vu0_q *)&glow.vertices[0] = *(vu0_q *)&glow.vertices[2];
        *(vu0_q *)&glow.vertices[1] = *(vu0_q *)&glow.vertices[3];
        core.colors[0] = core.colors[1] = core.colors[2];
        glow.colors[0] = glow.colors[1] = glow.colors[2];
    }
}
/* localdecomp:end func_L01_00348620 */

/* localdecomp:start func_L01_00348A98 */
#include "vu0.h"
typedef struct { vu0_q a, b; vu0_v4 c; vu0_q d, e; s16 active, life; f32 u, v, per_frame; } Row_00348A98;
extern s32 hero_state[];
extern s32 level_custom_gravity;
extern s32 flux_tube_life;
__asm__(".extern D_L01_001DD36C, 4");
/* Starts the trail tube at index pvars +0x18: three points from the moby's position and the step
   vector at the start of the pvars, the axes its rings are built on, and a life of
   `flux_tube_life` frames scaled by 5/6 (probably for 50 Hz). Does nothing in hero state 29. */
void flux_trail_tube_add(u8 *moby) {
    extern char *entity_slot_data(s32, s32);
    extern Info *entity_slot_header(s32, s32);
    extern void vec_set_length(void *, void *, f32);
    extern void gravity_direction(void *, f32 *, s32);
    extern void vec3_cross(void *, void *, void *);
    vu0_v4 forward, up, side;
    u8 *pvars = *(u8 **)(moby + 0x68);
    Row_00348A98 *trails;
    if (hero_state[0] == 29) return;
    trails = (Row_00348A98 *)(entity_slot_data(0xC04, *(s16 *)(pvars + 0x1A)) + entity_slot_header(0xC04, *(s16 *)(pvars + 0x1A))->unk0);
    vec_set_length(&forward, pvars, 1.0f);
    *(vu0_q *)&up = 0;
    up.z = 1.0f; up.w = 1.0f;
    if (level_custom_gravity) gravity_direction(moby + 0x10, &up.x, 1);
    vec3_cross(&side, &forward, &up);
    vec_set_length(&side, &side, 1.0f);
    vec3_cross(&trails[*(s16 *)(pvars + 0x18)].e, &side, &forward);
    trails[*(s16 *)(pvars + 0x18)].d = *(vu0_q *)&forward;
    trails[*(s16 *)(pvars + 0x18)].a = *(vu0_q *)(moby + 0x10);
    vec_add_ab(&trails[*(s16 *)(pvars + 0x18)].b, moby + 0x10, pvars);
    qcopy_00348A98(&trails[*(s16 *)(pvars + 0x18)].c, &trails[*(s16 *)(pvars + 0x18)].b);
    trails[*(s16 *)(pvars + 0x18)].life = (flux_tube_life * 5 + 2) / 6;
    trails[*(s16 *)(pvars + 0x18)].per_frame = 1.0f / trails[*(s16 *)(pvars + 0x18)].life;
    trails[*(s16 *)(pvars + 0x18)].u = 0;
    trails[*(s16 *)(pvars + 0x18)].v = 0;
    trails[*(s16 *)(pvars + 0x18)].active = 1;
}
/* localdecomp:end func_L01_00348A98 */

/* localdecomp:start func_L01_00348C88 */
#include "vu0.h"
typedef struct { vu0_q a,b; vu0_v4 c; vu0_q d,e; s16 active,life; f32 u,v; s32 tail; } Row_00348C88;
__asm__(".extern D_L01_001DD35C, 4");
__asm__(".extern D_L01_001DD394, 4");
__asm__(".extern D_L01_001DD370, 4");
extern f32 flux_tube_ring_scroll_speed __attribute__((section(".sdata")));
extern f32 flux_tube_glow_scroll_speed __attribute__((section(".sdata")));
extern f32 flux_tube_drift_speed __attribute__((section(".sdata")));
/* Ages the current trail tube by a frame: returns 0 once it is inactive or its life runs out,
   otherwise moves its third point to the moby, scrolls its two texture coordinates (wrapping at
   4), drifts the first two points along the pvars direction and returns 1. */
s32 flux_trail_tube_update(u8 *moby) {
    extern char *entity_slot_data(s32, s32);
    extern Info *entity_slot_header(s32, s32);
    extern s32 timer_tick_short(void *);
    extern void vec_set_length(void *, void *, f32);
    u8 *pvars = *(u8 **)(moby + 0x68);
    Row_00348C88 *trails;
    vu0_v4 drift;
    trails = (Row_00348C88 *)(entity_slot_data(0xC04, *(s16 *)(pvars + 0x1A)) + entity_slot_header(0xC04, *(s16 *)(pvars + 0x1A))->unk0);
    if (!trails[*(s16 *)(pvars + 0x18)].active) return 0;
    if (timer_tick_short(&trails[*(s16 *)(pvars + 0x18)].life)) {
        trails[*(s16 *)(pvars + 0x18)].active = 0;
        return 0;
    }
    *(vu0_q *)((u8 *)&trails[*(s16 *)(pvars + 0x18)] + 0x20) = *(vu0_q *)(moby + 0x10);
    trails[*(s16 *)(pvars + 0x18)].u += flux_tube_ring_scroll_speed;
    if (trails[*(s16 *)(pvars + 0x18)].u >= 4.0f) trails[*(s16 *)(pvars + 0x18)].u -= 4.0f;
    trails[*(s16 *)(pvars + 0x18)].v += flux_tube_glow_scroll_speed;
    if (trails[*(s16 *)(pvars + 0x18)].v >= 4.0f) trails[*(s16 *)(pvars + 0x18)].v -= 4.0f;
    vec_set_length(&drift, pvars, flux_tube_drift_speed * 0.020000001415610313f);
    vec_add_ba(&trails[*(s16 *)(pvars + 0x18)].a, &trails[*(s16 *)(pvars + 0x18)].a, &drift);
    vec_add_ba(&trails[*(s16 *)(pvars + 0x18)].b, &trails[*(s16 *)(pvars + 0x18)].b, &drift);
    return 1;
}
/* localdecomp:end func_L01_00348C88 */

/* localdecomp:start func_L01_00348E30 */
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_00348E30;
typedef struct { Vec_00348E30 a, normal, b, center; } FluxTubeMatrix;
typedef struct { Vec_00348E30 point[3]; Vec_00348E30 a, b; s16 active, life; f32 uv, uv2, fade; } FluxTrailTube;
typedef struct { Vec_00348E30 point[4]; s32 color[4]; f32 uv[4][2]; u8 rest[32]; } FluxTubePacket;
__asm__(".extern D_L01_001DD350, 4");
__asm__(".extern D_L01_001DD354, 4");
__asm__(".extern D_L01_001DD358, 4");
__asm__(".extern D_L01_001DD360, 4");
__asm__(".extern D_L01_001DD364, 4");
__asm__(".extern D_L01_001DD368, 4");
__asm__(".extern D_L01_001DD374, 4");
__asm__(".extern D_L01_001DD378, 4");
__asm__(".extern D_L01_001DD37C, 4");
__asm__(".extern D_L01_001DD380, 4");
__asm__(".extern D_L01_001DD384, 4");
__asm__(".extern D_L01_001DD388, 4");
__asm__(".extern D_L01_001DD38C, 4");
__asm__(".extern D_L01_001DD390, 4");
extern f32 flux_tube_ring_u_span, flux_tube_ring_v_step, flux_tube_ring_radius;
extern s32 flux_tube_ring_rgb, flux_tube_ring_first_color, flux_tube_ring_alpha;
extern f32 flux_tube_ribbon_width;
extern s32 flux_tube_ribbon_first_color, flux_tube_ribbon_rgb, flux_tube_ribbon_alpha;
extern f32 flux_tube_outer_width;
extern s32 flux_tube_outer_first_color, flux_tube_outer_rgb, flux_tube_outer_alpha;
extern Vec_00348E30 flux_tube_ring_points[];
extern Vec_00348E30 camera_position;
/* Draws the three trail tubes of the shot's slot. Each active one gets a tube built from
   20-sided rings around its three points, then two camera-facing ribbons of different textures
   along the same points, all fading with the tube's remaining life. */
void flux_trail_tubes_draw(Moby *moby) {
    extern char *entity_slot_data(s32, s32);
    extern Info *entity_slot_header(s32, s32);
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec4_transform(void *, void *, void *);
    extern void fx_quad_draw(void *, s32, s32);
    extern void vec_set_length(void *, void *, f32);
    FluxTubePacket packet;
    /* The transform reads four contiguous vectors. Its translation is the current trail point. */
    FluxTubeMatrix matrix;
    Vec_00348E30 rings[3][20];
    Vec_00348E30 temp, width;
    Vars *pvars=moby->vars;
    s32 i;
    FluxTrailTube *trails;
    trails=(FluxTrailTube *)(entity_slot_data(0xC04,pvars->trail_slot)+entity_slot_header(0xC04,pvars->trail_slot)->unk0);
    fx_quad_setup(&packet,0x15,0,0x80);
    for(i=0;i<3;i++) {
        if(trails[i].active) {
            s32 j,k;
            s32 color;
            s32 faded;
            f32 fade;
            f32 u,v,ribbon_u;
            matrix.a=trails[i].a;
            matrix.b=trails[i].b;
            vec3_cross(&matrix.normal,&matrix.a,&matrix.b);
            fade=trails[i].life*trails[i].fade;
            color=flux_tube_ring_rgb;
            faded=((s32)(fade*(f32)flux_tube_ring_alpha)<<24)|color;
            packet.color[3]=faded;packet.color[2]=faded;packet.color[1]=faded;packet.color[0]=faded;
            for(k=0;k<3;k++) {
                matrix.center=trails[i].point[k];
                for(j=0;j<20;j++) {
                    vec_scale(temp.v,flux_tube_ring_points[j].v,flux_tube_ring_radius);
                    vec4_transform(&rings[k][j],&temp,&matrix);
                }
            }
            color=flux_tube_ring_first_color;
            u=trails[i].uv;
            for(j=1;j<3;j++) {
                v=0;
                for(k=0;k<20;k++) {
                    qcopy_00348A98(&packet.point[0],&rings[j][k]);
                    qcopy_00348A98(&packet.point[1],&rings[j][(k+1)%20]);
                    qcopy_00348A98(&packet.point[2],&rings[j-1][k]);
                    qcopy_00348A98(&packet.point[3],&rings[j-1][(k+1)%20]);
                    packet.color[2]=color;packet.color[3]=color;
                    packet.uv[0][0]=u;packet.uv[0][1]=v;
                    packet.uv[1][0]=u;packet.uv[1][1]=v+flux_tube_ring_v_step;
                    packet.uv[2][0]=u+flux_tube_ring_u_span;packet.uv[2][1]=v;
                    packet.uv[3][0]=u+flux_tube_ring_u_span;packet.uv[3][1]=v+flux_tube_ring_v_step;
                    v+=flux_tube_ring_v_step;
                    fx_quad_draw(&packet,0,0);
                }
                color=faded;
            }
            fx_quad_setup(&packet,14,1,0x80);
            color=flux_tube_ribbon_rgb;
            faded=((s32)(fade*(f32)flux_tube_ribbon_alpha)<<24)|color;
            packet.color[3]=faded;packet.color[2]=faded;packet.color[1]=faded;packet.color[0]=faded;
            packet.uv[0][0]=0;packet.uv[0][1]=0;
            packet.uv[1][0]=0;packet.uv[1][1]=1;
            packet.uv[2][1]=0;
            packet.uv[3][1]=1;
            packet.uv[2][0]=packet.uv[3][0]=0.5f;
            vec_sub_ab(&temp, &camera_position, &trails[i].point[0]);
            color=flux_tube_ribbon_first_color;
            vec3_cross(&matrix.normal,&matrix.a,&temp);
            vec_set_length(&width,&matrix.normal,flux_tube_ribbon_width);
            for(j=1;j<3;j++) {
                vec_add_ab(&packet.point[0], &trails[i].point[j], &width);
                vec_sub_ab(&packet.point[1], &trails[i].point[j], &width);
                vec_add_ab(&packet.point[2], &trails[i].point[j-1], &width);
                vec_sub_ab(&packet.point[3], &trails[i].point[j-1], &width);
                packet.color[2]=color;packet.color[3]=color;
                fx_quad_draw(&packet,0,0);
                color=faded;
                packet.uv[0][0]=packet.uv[1][0]=packet.uv[2][0];
                packet.uv[2][0]=packet.uv[3][0]=3;
            }
            fx_quad_setup(&packet,23,1,0x80);
            color=flux_tube_outer_rgb;
            faded=((s32)(fade*(f32)flux_tube_outer_alpha)<<24)|color;
            packet.color[3]=faded;packet.color[2]=faded;packet.color[1]=faded;packet.color[0]=faded;
            packet.uv[0][0]=0;packet.uv[0][1]=0;
            packet.uv[1][0]=0;packet.uv[1][1]=1;
            packet.uv[2][0]=1;packet.uv[2][1]=0;
            packet.uv[3][0]=1;packet.uv[3][1]=1;
            ribbon_u=trails[i].uv2;
            packet.uv[2][0]=packet.uv[3][0]=ribbon_u+0.5f;
            color=flux_tube_outer_first_color;
            vec_set_length(&width,&matrix.normal,flux_tube_outer_width);
            for(j=1;j<3;j++) {
                vec_add_ab(&packet.point[0], &trails[i].point[j], &width);
                vec_sub_ab(&packet.point[1], &trails[i].point[j], &width);
                vec_add_ab(&packet.point[2], &trails[i].point[j-1], &width);
                vec_sub_ab(&packet.point[3], &trails[i].point[j-1], &width);
                packet.color[2]=color;packet.color[3]=color;
                fx_quad_draw(&packet,0,0);
                color=faded;
                packet.uv[0][0]=packet.uv[1][0]=packet.uv[2][0];
                packet.uv[2][0]=packet.uv[3][0]=ribbon_u+3;
            }
        }
    }
}
/* localdecomp:end func_L01_00348E30 */

/* localdecomp:start func_L01_003493C8 */
typedef struct {
    f32 pos[4];
    s16 life;     /* 0x10: frames */
    s16 active;   /* 0x12 */
    f32 per_tick; /* 0x14: 1 / life */
    f32 roll;     /* 0x18 */
    f32 spin;     /* 0x1C: radians a frame */
    f32 size_a;   /* 0x20 */
    f32 grow_a;   /* 0x24 */
    f32 size_b;   /* 0x28 */
    f32 grow_b;   /* 0x2C */
    s32 age;      /* 0x30 */
    f32 swing;    /* 0x34: radians a frame */
    f32 x38;
    u8 pad3C[4];
} FluxTrailSprite;

__asm__(".extern D_L01_001DD398, 4");
__asm__(".extern D_L01_001DD39C, 4");
__asm__(".extern D_L01_001DD3A0, 4");
__asm__(".extern D_L01_001DD3A4, 4");
__asm__(".extern D_L01_001DD3A8, 4");
__asm__(".extern D_L01_001DD3AC, 4");
__asm__(".extern D_L01_001DD3B0, 4");
__asm__(".extern D_L01_001DD3B4, 4");
__asm__(".extern D_L01_001DD3C8, 4");
__asm__(".extern D_L01_001DD3CC, 4");
__asm__(".extern D_L01_001DD3D0, 4");
__asm__(".extern D_L01_001DD3D4, 4");
extern s32 flux_sprite_life_min;
extern s32 flux_sprite_life_max;
extern f32 flux_sprite_spin_min;
extern f32 flux_sprite_spin_max;
extern f32 flux_sprite_start_size_min;
extern f32 flux_sprite_start_size_max;
extern f32 flux_sprite_end_size_min;
extern f32 flux_sprite_end_size_max;
extern f32 flux_sprite_swing_min;
extern f32 flux_sprite_swing_max;
extern f32 flux_sprite_wobble_min;
extern f32 flux_sprite_wobble_max;
extern char *entity_slot_data(s32, s32);
extern Info *entity_slot_header(s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);

/* flux_trail_sprite_add: lays one of the Flux Rifle shot's trail sprites (twice a frame from
   V3) at pos, in the first free of the gun's 120: a life of 45-60 frames (`flux_sprite_life_min`,
   `flux_sprite_life_max`) x 5/6 for PAL's 50 Hz, rounded; a random roll, a spin of 1-4 degrees a
   frame either way, sizes 0.3-0.5 growing 0.75-1.25, a swing of 1-2 degrees a frame and
   0.1-0.25 at 0x38. */
void flux_trail_sprite_add(Moby *shot, s128 *pos)
{
    Vars *pvars = shot->vars;
    FluxTrailSprite *sprite;
    s32 i;

    sprite = (FluxTrailSprite *)(entity_slot_data(0xC04, pvars->trail_slot)
                                 + entity_slot_header(0xC04, pvars->trail_slot)->offset);
    for (i = 0; i < 120; i++, sprite++) {
        if (sprite->active == 0) {
            sprite->active = 1;
            *(s128 *)sprite->pos = *pos;
            /* (n * 5 + 2) / 6: n x 50/60, rounded */
            sprite->life = (rand_int(flux_sprite_life_min, flux_sprite_life_max) * 5 + 2) / 6;
            sprite->per_tick = 1.0f / sprite->life;
            sprite->roll = rand_angle();
            sprite->spin = rand_range_signed(flux_sprite_spin_min, flux_sprite_spin_max) * 0.017453292f;
            sprite->size_a = rand_range(flux_sprite_start_size_min, flux_sprite_start_size_max);
            sprite->grow_a = rand_range(flux_sprite_end_size_min, flux_sprite_end_size_max);
            sprite->size_b = rand_range(flux_sprite_start_size_min, flux_sprite_start_size_max);
            sprite->grow_b = rand_range(flux_sprite_end_size_min, flux_sprite_end_size_max);
            sprite->age = 0;
            sprite->swing = rand_range(flux_sprite_swing_min, flux_sprite_swing_max) * 0.017453292f;
            sprite->x38 = rand_range(flux_sprite_wobble_min, flux_sprite_wobble_max);
            return;
        }
    }
}
/* localdecomp:end func_L01_003493C8 */

/* localdecomp:start func_L01_00349538 */




extern char *entity_slot_data(s32, s32);
extern Info *entity_slot_header(s32, s32);
extern s32 timer_tick_short(void *);
extern f32 angle_add(f32, f32);

/* Ages the shot's 120 trail sprites: frees those whose life has run out, turns the rest by their
   spin, and returns how many are still alive. */
s32 flux_trail_sprites_update(Moby *shot) {
    Vars *pvars = shot->vars;
    Entry *sprites;
    s32 i;
    s32 live_count = 0;

    sprites = (Entry *)(entity_slot_data(3076, pvars->trail_slot) + entity_slot_header(3076, pvars->trail_slot)->offset);
    for (i = 0; i < 120; i++) {
        if (sprites[i].active != 0) {
            if (timer_tick_short(sprites[i].pos) != 0) {
                sprites[i].active = 0;
            } else {
                live_count++;
                sprites[i].roll = angle_add(sprites[i].roll, sprites[i].spin);
            }
        }
    }
    return live_count;
}
/* localdecomp:end func_L01_00349538 */

/* localdecomp:start func_L01_003495F0 */
#include "vu0.h"
__asm__(".extern D_L01_001DD3C4, 4");
__asm__(".extern D_L01_001DD3B8, 4");
__asm__(".extern D_L01_001DD3C0, 4");
__asm__(".extern D_L01_001DD3BC, 4");
extern s32 flux_sprite_alpha;
extern f32 flux_sprite_color_rate;
extern s32 flux_sprite_color_low;
extern s32 flux_sprite_color_high;
extern void *flux_sprite_texture;
typedef struct { u8 pad0[0x16B0]; s32 w16B0; u8 pad16B4[0x25C4-0x16B4]; s32 w25C4; } Game_003495F0;
extern Game_003495F0 hero_003495F0;
extern f32 camera_position_003495F0[];
extern s32 level_custom_gravity;
extern f32 billboard_quad_corners[][4];
/* Draws the shot's live trail sprites as camera-facing quads. Size eases between each sprite's
   two values over its life, the color swings with a sine of its age, the sprite wobbles around
   its anchor, and alpha is halved in hero state 29 or when the hero's word at +0x16B0 is set. */
void flux_trail_sprites_draw(Moby *shot) {
    extern char *entity_slot_data(s32, s32);
    extern Info *entity_slot_header(s32, s32);
    extern void fx_quad_setup(void *, void *, s32, s32);
    extern f32 angle_wrap(f32);
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 angle_add(f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void gravity_direction(void *, f32 *, s32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec4_transform(void *, void *, void *);
    extern void fx_quad_draw(void *, s32, s32);
    struct {
        u8 packet[0x40];
        s32 colors[4];
        f32 uv[8];
        u8 pad70[0x20];
        f32 basis[4];
        f32 a[4], b[4], c[4], pos[4], scratch[4], corner[4];
    } __attribute__((aligned(16))) v;
    FluxTrailSprite *sprites;
    FluxTrailSprite *sprite;
    Vars *pvars = shot->vars;
    f32 fade;
    f32 zero;
    s32 i, next, j, color;
    f32 t, x, y, dx, dy, cs, sn, width, height;
    f32 one;
    f32 *quad_vertex;
    f32 *out_vertex;
    sprites = (FluxTrailSprite *)(entity_slot_data(0xC04, pvars->trail_slot) + entity_slot_header(0xC04, pvars->trail_slot)->offset);
    *(s128 *)v.basis = 0;
    v.basis[3] = v.basis[2] = 1.0f;
    fade = (f32)flux_sprite_alpha;
    if (hero_003495F0.w25C4 == 29 || hero_003495F0.w16B0 != 0) fade *= 0.5f;
    fx_quad_setup(&v, flux_sprite_texture, 0, 0x80);
    v.uv[0] = 0.0f;
    v.uv[1] = 0.0f;
    v.uv[2] = 0.0f;
    v.uv[3] = 1.0f;
    v.uv[4] = 1.0f;
    v.uv[5] = 0.0f;
    v.uv[6] = 1.0f;
    v.uv[7] = 1.0f;
    zero = v.uv[0];
    i = 0;
    while (i < 120) {
        sprite = (FluxTrailSprite *)(i * 0x40 + (s32)sprites);
        next = i + 1;
        if (sprite->active != 0) {
            one = 1.0f;
            t = (f32)sprite->life * sprite->per_tick;
            color = (s32)(fade * t) << 24;
            color |= colour_lerp(flux_sprite_color_low, flux_sprite_color_high, fabs_asm(fast_sin(angle_wrap(t * (flux_sprite_color_rate * 3.1415927f)))));
            v.colors[0] = v.colors[1] = v.colors[2] = v.colors[3] = color;
            x = sprite->grow_a + (sprite->size_a - sprite->grow_a) * t;
            y = sprite->grow_b + (sprite->size_b - sprite->grow_b) * t;
            { f32 phase = angle_add(*(f32 *)&sprite->age, sprite->swing); *(f32 *)&sprite->age = phase; }
            dx = sprite->x38 * x * fast_cos(*(f32 *)&sprite->age);
            dy = *(f32 *)((u8 *)sprite + 0x3C) * y * fast_sin(*(f32 *)&sprite->age);
            *(s128 *)v.pos = *(s128 *)sprite->pos;
            vec_sub_ab(v.a, camera_position_003495F0, v.pos);
            vec_set_length(v.a, v.a, one);
            if (level_custom_gravity != 0) gravity_direction(v.pos, v.basis, 1);
            vec3_cross(v.b, v.a, v.basis);
            x += dx;
            width = x;
            y += dy;
            height = y;
            vec_set_length(v.b, v.b, one);
            vec3_cross(v.c, v.b, v.a);
            v.c[3] = zero; v.b[3] = zero; v.a[3] = zero; v.pos[3] = one;
            cs = fast_cos(sprite->roll);
            sn = fast_sin(sprite->roll);
            quad_vertex = billboard_quad_corners[0];
            out_vertex = (f32 *)&v;
            for (j = 3; j >= 0; j--) {
                f32 ty = quad_vertex[1] * width;
                f32 tz = quad_vertex[2] * height;
                f32 w = 1.0f;
                v.corner[3] = w;
                v.scratch[0] = quad_vertex[0];
                v.scratch[1] = ty; v.scratch[2] = tz;
                v.corner[0] = quad_vertex[0];
                v.corner[1] = ty * cs - tz * sn;
                v.corner[2] = ty * sn + tz * cs;
                vec4_transform(out_vertex, v.corner, v.a);
                out_vertex += 4; quad_vertex += 4;
            }
            fx_quad_draw(&v, 0, 0);
        }
        i = next;
    }
}
/* localdecomp:end func_L01_003495F0 */

/* localdecomp:start func_L01_00349998 */
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vector_00349998;
extern u8 camera_transform[];
typedef struct { f32 angle[6]; f32 ground_height; s16 core_frames, life_frames; f32 core_per_frame, life_per_frame; s16 core_fade_frames, glow_fade_frames; f32 core_fade_per_frame, glow_fade_per_frame; s16 flash_frames, ray_frames; f32 ray_per_frame, flash_per_frame; s32 warp_frames; f32 warp_per_frame; u8 pad48[8]; s32 detail_level; } BigBlastPvars;
/* Spawns the big blast moby (class 0xD4E) at position, facing along direction, and fires its
   opening burst. Returns the moby, or 0 if none is free. detail_level 1 is the full effect and
   higher values emit fewer particles; a ground_height of 6 or more units below the blast is
   discarded. The screen flash, rays and frame warp are only set up when the camera can see it. */
u8 *big_blast_spawn(s32 unused, s128 *position, s128 *direction, f32 ground_height, s32 detail_level) {
    extern u8 *moby_spawn(s32, s32);
    extern void gravity_direction(void *, f32 *, s32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern f32 rand_angle(void);
    extern s32 coll_line(void *, void *, s32, s32, s32);
    extern s32 sphere_in_view(void *, s32, f32);
    extern void big_blast_burst(u8 *, f32 *, s32);
    Vector_00349998 basis;
    Vector_00349998 offset;
    Vector_00349998 test;
    u8 *moby = moby_spawn(0xD4E, 0x80);
    BigBlastPvars *blast;
    if (moby != 0) {
        f32 zero = 0.0f;
        moby[0x30] = 255;
        *(s16 *)(moby + 0x32) = 255;
        moby[0x20] = 0;
        blast = *(BigBlastPvars **)(moby + 0x68);
        *(s128 *)(moby + 0x10) = *position;
        *(f32 *)(moby + 0x1C) = 1.0f;
        gravity_direction(moby + 0x10, basis.v, 1);
        *(s128 *)(moby + 0xC0) = *direction;
        vec3_cross(moby + 0xD0, moby + 0xC0, &basis);
        vec_set_length(moby + 0xD0, moby + 0xD0, 1.0f);
        vec3_cross(moby + 0xE0, moby + 0xD0, moby + 0xC0);
        *(f32 *)(moby + 0xEC) = zero;
        *(f32 *)(moby + 0xDC) = zero;
        *(f32 *)(moby + 0xCC) = zero;
        blast->detail_level = detail_level;
        vec_scale(offset.v, (f32 *)(moby + 0xC0), 0.5f);
        vec_add_ab(moby + 0x10, moby + 0x10, &offset);
        if (ground_height != zero && *(f32 *)(moby + 0x18) - ground_height >= 6.0f) ground_height = zero;
        blast->ground_height = ground_height;
        blast->angle[0] = rand_angle();
        blast->angle[1] = rand_angle();
        blast->angle[2] = rand_angle();
        blast->angle[3] = rand_angle();
        blast->angle[4] = rand_angle();
        blast->angle[5] = rand_angle();
        blast->core_frames = 17;
        blast->life_frames = 50;
        blast->core_per_frame = 0.05882352963089943f;
        blast->life_per_frame = 0.019999999552965164f;
        blast->core_fade_frames = 15;
        blast->core_fade_per_frame = 0.06666667014360428f;
        blast->glow_fade_frames = 33;
        blast->glow_fade_per_frame = 0.03030303120613098f;
        if (coll_line(moby + 0x10, camera_transform, 18, 0, 0)) {
            blast->ray_frames = 0;
        } else {
            blast->ray_frames = 13;
            blast->ray_per_frame = 0.07692307978868484f;
            *(s128 *)&test = *(s128 *)(moby + 0x10);
            test.v[3] = 1.0f;
            if (sphere_in_view(&test, 0, 128.0f) == 1) {
                f32 fade_step = 0.3333333432674408f;
                s32 fade_time = 3;
                f32 step = 0.0833333358168602f;
                s32 duration = 13;
                blast->flash_frames = fade_time;
                blast->flash_per_frame = fade_step;
                blast->warp_per_frame = step;
                blast->warp_frames = duration;
            } else {
                blast->flash_frames = 0;
                blast->warp_frames = 0;
            }
        }
        big_blast_burst(moby, basis.v, detail_level);
    }
    return moby;
}
/* localdecomp:end func_L01_00349998 */

/* functional: high. Compiles with the file flags; diff is stack layout and scheduling only; all control flow, constants and call args traced by hand against the asm. */
/* localdecomp:start func_L01_00349C58 */
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_00349C58;
extern u8 zero_vector[] __attribute__((section(".sdata")));
/* Per-frame update of the big blast: eases the fog flash back, spins its six angles, ticks its
   timers and queues its draw, and removes the moby once its timers and fog flash are over. Along
   the way it throws glare streaks in the first frames, a glow trail behind it, and puffs of
   smoke along the ground when it is close above it. */
void big_blast_update(u8 *moby) {
    extern void vec_copy_unless_flag(void *, void *);
    extern void blast_fog_flash_update(u8 *);
    extern f32 angle_add(f32, f32);
    extern s32 timer_tick_short(void *);
    extern s32 timer_tick(void *);
    extern void moby_remove(void *);
    extern void frame_draw_callback_add(void *, void *);
    extern void big_blast_draw_00349C58(u8 *);
    extern f32 rand_range(f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern void quat_rotate_vec(void *, void *, void *);
    extern s32 rand_int(s32, s32);
    extern void carry_position_by_delta(void *, void *, void *);
    extern void *particle_spawn_glare(void *, void *, s32, f32);
    extern f32 rand_angle(void);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern u8 *particle_spawn_glow(void *, void *, s32, s32, f32, s32, s32, f32, s32, s32, s32);
    extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern s32 rand_below(s32);
    u8 *blast = *(u8 **)(moby + 0x68);
    Vec_00349C58 q10, q20, q30, q40, q50, q60;
    s32 state, n, i, j;
    f32 t, d, e, lim, nf, f, vy;

    vec_copy_unless_flag(moby + 0x10, moby + 0x10);
    blast_fog_flash_update(blast);
    *(f32 *)(blast + 0x00) = angle_add(*(f32 *)(blast + 0x00), 0.05235987901687622f);
    *(f32 *)(blast + 0x04) = angle_add(*(f32 *)(blast + 0x04), 0.003490658476948738f);
    *(f32 *)(blast + 0x08) = angle_add(*(f32 *)(blast + 0x08), 0.004363323096185923f);
    *(f32 *)(blast + 0x0C) = angle_add(*(f32 *)(blast + 0x0C), -0.004363323096185923f);
    *(f32 *)(blast + 0x10) = angle_add(*(f32 *)(blast + 0x10), 0.006981316953897476f);
    *(f32 *)(blast + 0x14) = angle_add(*(f32 *)(blast + 0x14), -0.006981316953897476f);
    timer_tick_short(blast + 0x1E);
    timer_tick_short(blast + 0x34);
    timer_tick(blast + 0x40);
    if (timer_tick_short(blast + 0x1C) != 0) {
        if (*(s16 *)(blast + 0x1E) == 0) {
            if (*(s32 *)(blast + 0x4C) == 0) moby_remove(moby);
            return;
        }
    }
    if (*(s32 *)(blast + 0x50) < 4) frame_draw_callback_add((void *)big_blast_draw_00349C58, moby);

    if (*(s16 *)(blast + 0x1E) >= 0x2D) {
        n = 20;
        switch (*(s32 *)(blast + 0x50)) {
        case 2:
            n = 10;
            break;
        case 3:
            n = 5;
            break;
        case 4:
            n = 2;
            break;
        }
        for (i = 0; i < n; i++) {
            f = rand_range(16.0f, 32.0f);
            vec_scale(&q10, moby + 0xC0, f * 0.020000001415610313f);
            t = rand_range_signed(0.2617993950843811f, 1.3962633609771729f);
            d = rand_range_signed(0.2617993950843811f, 1.3962633609771729f);
            quaternion_from_axis_angle(&q30, moby + 0xD0, t);
            quat_rotate_vec(&q20, &q10, &q30);
            quaternion_from_axis_angle(&q30, moby + 0xC0, d);
            quat_rotate_vec(&q20, &q20, &q30);
            j = (rand_int(0x14, 0x28) * 5 + 2) / 6;
            carry_position_by_delta(&q20, &q20, moby + 0x10);
            particle_spawn_glare(moby + 0x10, &q20, j, 0.005840000230818987f);
        }
    }

    if (*(s32 *)(blast + 0x50) < 3 && (u16)(*(u16 *)(blast + 0x1E) - 11) < 0x16) {
        f32 a, b, c;
        a = rand_range(-0.9599310755729675f, -1.3962633609771729f);
        b = rand_angle();
        c = rand_range(0.0f, 0.5f);
        dir_from_angles(&q10, c * 0.020000001415610313f, b, a);
        f = rand_range(0.25f, 0.75f) * 210000.0f;
        vec_scale(&q20, moby + 0xC0, -0.44999998807907104f);
        vec_add_ba(&q20, moby + 0x10, &q20);
        q30.v[0] = q20.v[0] + rand_range_signed(0.0f, 0.25f);
        q30.v[1] = q20.v[1] + rand_range_signed(0.0f, 0.25f);
        q30.v[2] = q20.v[2] + rand_range_signed(0.0f, 0.25f);
        carry_position_by_delta(&q10, &q10, &q30);
        particle_spawn_glow(&q30, &q10, 0x4F93E5FF, 0x102434EE, f, rand_int(0x19, 0x25), 1, 0.5f, -1, -1, 0);
    }

    lim = ((f32)*(s16 *)(blast + 0x1E) * *(f32 *)(blast + 0x24) * -3.0f + 4.0f) * 1.5f;
    vy = *(f32 *)(blast + 0x18);
    e = *(f32 *)(moby + 0x18) - vy;
    if (0.0f < e && e < lim && *(s16 *)(blast + 0x1E) >= 0x16) {
        f32 r = e / lim;
        f32 one = 1.0f;
        s32 c;
        s32 k;
        *(s128 *)&q10 = 0;
        q10.v[2] = one;
        q10.v[3] = one;
        c = (s32)((one - r) * 30.0f);
        r = r * -0.6499999761581421f;
        r = r + 0.75f;
        if (!(0 < c)) c = 1;
        vec3_cross(&q20, &q10, moby + 0xC0);
        nf = (f32)c;
        vec_set_length(&q20, &q20, lim * r);
        *(Vec_00349C58 *)&q30 = *(Vec_00349C58 *)(moby + 0x10);
        q30.v[2] = vy + 0.25f;
        vec_add_ba(&q40, &q30, &q20);
        vec_sub_ab(&q50, &q30, &q20);
        vec_sub_ab(&q60, &q50, &q40);
        vec_scale(&q60, &q60, one / nf);
        switch (*(s32 *)(blast + 0x50)) {
        case 2:
            c = (s32)(nf * 0.6f);
            break;
        case 3:
            c = (s32)(nf * 0.3f);
            break;
        case 4:
            c = (s32)(nf * 0.1f);
            break;
        }
        for (k = 0; k < c; k++) {
            s32 r = rand_below(0x10);
            s32 neg = rand_below(2);
            u8 *o;
            if (neg != 0) r = -r;
            f = rand_range(0.20000000298023224f, 1.5f);
            o = particle_spawn_smoke(&q40, 0.30000001192092896f, 1.0f, 0.8999999761581421f, f * 210000.0f, r, zero_vector, 0x7F204080, 1);
            vec_add_ab(&q40, &q40, &q60);
            if (o != 0) {
                s32 rr;
                u8 *data;
                rr = rand_int(8, 0x19);
                *(s16 *)(o + 0xA) = (rr * 5 + 2) / 6;
                o[9] = 0x44;
                data = o + 0x20;
                *(s32 *)(data + 4) = 2;
                data[0xA] = rand_int(0x50, 0x7F);
                data[0xB] = o[0xA];
            }
        }
    }
}
/* localdecomp:end func_L01_00349C58 */

/* localdecomp:start func_L01_0034A3C8 */
#include "vu0.h"

typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    f32 f20;
    u8 pad24[4];
    s32 w28;
    s32 w2C;
} BigBlastCameraShake;

extern BigBlastCameraShake camera_transform_0034A3C8[] __asm__("D_L01_001E2A40");
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 *particle_type_textures[];
extern s32 sphere_in_view(void *, s32, f32);
extern f32 vec_distance(void *, void *);
extern void blast_fog_flash_start(u8 *, f32);
extern void blast_pieces_spawn(void *, void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, s32, f32, void *, u32, s32);
extern s32 rand_int(s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 hero_gravity_down[];
extern void vec_scale(f32 *, f32 *, f32);

/* The big blast's opening burst: starts a fog flash and camera shake if the point is in view,
   throws blast pieces, pulls the moby half a unit toward the camera and scatters sparks, fire
   and dark smoke around it. detail_level 2 to 4 cuts the particle counts. */
void big_blast_burst(u8 *moby, f32 *basis, s32 detail_level) {
    vu0_v4 sphere;
    vu0_v4 to_camera;
    vu0_v4 center;
    vu0_v4 p50;
    vu0_v4 v60;
    vu0_v4 p70;
    f32 heading;
    s32 count;
    s32 i;
    s32 j;
    s32 m;
    s32 s;
    vu0_v4 *pos = (vu0_v4 *)(moby + 0x10);

    sphere = *pos;
    sphere.w = 2.0f;
    if (sphere_in_view(&sphere, 0, 48.0f) == 1) {
        blast_fog_flash_start(*(u8 **)(moby + 0x68), vec_distance(pos, camera_transform_0034A3C8));
        camera_transform_0034A3C8[0].w28 = 0x21;
        camera_transform_0034A3C8[0].f20 = 0.1f;
        camera_transform_0034A3C8[0].w2C = 0;
    }
    blast_pieces_spawn(moby, zero_vector, pos, 0, 0, 0, -1, 0,
                      0.0f, 0.0f, 0.0f, 0.0f, 9.0f, 0.0f, 20.0f, 0, -1, 0, 0x1010001);
    vec_sub_ba(&to_camera, camera_transform_0034A3C8, pos);
    vec_set_length(&to_camera, &to_camera, 0.5f);
    vec_add_ab(&center, pos, &to_camera);
    *pos = center;
    heading = fast_atan2(camera_transform_0034A3C8[0].pos.x - *(f32 *)(moby + 0x10),
                            camera_transform_0034A3C8[0].pos.y - *(f32 *)(moby + 0x14));

    count = 20;
    switch (detail_level) {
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
    s = 1;
    for (i = 0; i < count; i++) {
        f32 a;
        f32 b;
        u8 *q;
        p50.x = center.x + rand_range_signed(0.0f, 1.0f);
        s = -s;
        p50.y = center.y + rand_range_signed(0.0f, 1.0f);
        p50.z = center.z + rand_range_signed(0.0f, 1.0f);
        a = rand_range(0.020000001f, 0.040000003f);
        b = rand_range_signed(0.0f, 1.3962634f);
        dir_from_angles(&v60, a, angle_add(heading, rand_range_signed(0.0f, 1.5707964f)), b);
        q = particle_spawn_smoke(&p50, 0.0f, 1.0f, 1.01f, s, 315000.0f, &v60, 0x7F60A0FF, 1);
        if (q != 0) {
            s32 r;
            u8 *data;
            r = rand_int(0x28, 0x46);
            q[9] = 0x44;
            *(s16 *)(q + 0xA) = (r * 5 + 2) / 6;
            data = q + 0x20;
            *(s32 *)(data + 4) = 3;
            r = rand_int(1, 10);
            data[0xA] = 0x40;
            *(f32 *)(data + 0x1C) = (r * 5 + 2) / 6;
            data[0xB] = q[0xA];
        }
    }

    count = 32;
    switch (detail_level) {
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
        k = rand_range_signed(2.0f, 5.0f);
        r = rand_int(0x32, 0x50);
        p50.x = center.x + rand_range_signed(0.0f, 0.1f);
        p50.y = center.y + rand_range_signed(0.0f, 0.1f);
        p50.z = center.z + rand_range_signed(0.0f, 0.1f);
        sz = rand_range(0.35f, 0.75f);
        sp = rand_range(4.0f, 8.0f);
        yaw = angle_add(heading, rand_range_signed(0.0f, 1.3962634f));
        sp *= 0.020000001f;
        big = sz * 210000.0f;
        v60.x = fast_cos(yaw) * sp;
        v60.y = fast_sin(yaw) * sp;
        v60.z = 0.0f;
        v60.z = rand_range(0.0f, 12.0f) * 0.020000001f;
        col = (r * 5 + 2) / 6;
        particle_spawn_flame(&p50, &v60, col, 0x7F7F7F, k, 0x7F, 0x7F, big, 2100.0f, 0.00584f, 1);
        p70.x = p50.x + rand_range_signed(0.0f, 0.01f);
        p70.y = p50.y + rand_range_signed(0.0f, 0.01f);
        p70.z = p50.z + rand_range_signed(0.0f, 0.01f);
        particle_spawn_flame(&p70, &v60, col, 0x7F7F7F, -k, 0x7F, 0x7F, big, 2100.0f, 0.00584f, 1);
        k *= 2;
        sz *= 6.0f;
        q = particle_spawn_flame(&p50, &v60, col, 0x202080, -k, 0x30, 0x30, sz * 210000.0f, 4200.0f, 0.00584f, 1);
        if (q != 0) {
            q[2] = *particle_type_textures[0x35];
        }
    }

    vec_sub_ba(&p50, camera_transform_0034A3C8, &center);
    vec_set_length(&p50, &p50, 1.0f);
    vec_add_ab(&center, &center, &p50);

    count = 20;
    switch (detail_level) {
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
        vec_scale(&v60.x, hero_gravity_down, -(rand_range(0.2f, 3.0f) * 0.020000001f));
        r = (rand_int(0x5A, 0xB4) * 5 + 2) / 6;
        k = rand_range_signed(1.0f, 2.0f);
        sz = rand_range(0.5f, 1.5f) * 210000.0f;
        p70.x = center.x + rand_range_signed(0.0f, 0.75f);
        p70.y = center.y + rand_range_signed(0.0f, 0.75f);
        p70.z = center.z + rand_range_signed(0.0f, 0.75f);
        q = particle_spawn_smoke(&p70, 0.0f, 1.0f, 1.01f, k, sz, &v60, 0x7F202020, 1);
        if (q != 0) {
            u8 *data;
            *(s16 *)(q + 0xA) = r;
            q[3] = 0x44;
            q[9] = 0x44;
            data = q + 0x20;
            k = rand_int(7, 0xF);
            *(s32 *)(data + 4) = 3;
            data[0xA] = 0x7F;
            *(f32 *)(data + 0x1C) = (k * 5 + 2) / 6;
            data[0xB] = q[0xA];
        }
    }
}
/* localdecomp:end func_L01_0034A3C8 */

/* localdecomp:start func_L01_0034ACD8 */
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} BigBlastQuad;
typedef struct {
    f32 angle[6];
    u8 pad18[4];
    s16 core_frames;
    s16 life_frames;
    f32 core_per_frame;
    f32 life_per_frame;
    s16 core_fade_frames;
    s16 glow_fade_frames;
    f32 core_fade_per_frame;
    f32 glow_fade_per_frame;
    s16 flash_frames;
    s16 ray_frames;
    f32 ray_per_frame;
    f32 flash_per_frame;
    s32 warp_frames;
    f32 warp_per_frame;
} V_0034ACD8;

static __inline__ f32 lerp_0034ACD8(f32 a, f32 b, f32 t) {
    return a + (b - a) * t;
}

/* Draw callback of the big blast: several layers of spinning quads along its axis and facing the
   camera, fading out within 11 units of the camera; then, while their timers run, four rays
   stretched toward the screen edges, a full white flash and a ring that warps a copy of the
   frame. */
void big_blast_draw(u8 *moby) {
    extern f32 vec_length(void *);
    extern f32 vec3_dot(void *, void *);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern void quat_rotate_vec(void *, void *, void *);
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern void vec4_transform(void *, void *, void *);
    extern void fx_quad_draw(void *, s32, s32);
    extern f32 scalar_cubic(f32, f32, f32, f32, f32);
    extern void vec3_cross(void *, void *, void *);
    extern s32 timer_tick_short(void *);
    extern void world_to_screen(f32 *, void *);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern void packet_set_gs_register(s32, unsigned long);
    extern void world_to_screen_uv(void *, f32 *, f32 *);
    extern unsigned long fx_tex0(s32);
    extern void gravity_direction(void *, f32 *, s32);
    BigBlastQuad quad;
    vu0_v4 m[4];
    vu0_v4 from_camera;
    vu0_v4 r;
    vu0_v4 basis[4];
    vu0_v4 cam;
    vu0_v4 t2;
    V_0034ACD8 *blast;
    f32 distance;
    f32 near_fade;
    f32 facing;
    f32 size;
    f32 t;
    f32 k;
    f32 c;
    s32 alpha;
    s32 i;

    vec_sub_ab(&from_camera, moby + 0x10, camera_transform);
    blast = *(V_0034ACD8 **)(moby + 0x68);
    distance = vec_length(&from_camera);
    if (distance != 0.0f) {
        vec_scale(&from_camera, &from_camera, 1.0f / distance);
    }
    near_fade = 1.0f;
    if (distance < 11.0f) {
        if (distance <= 7.0f) {
            near_fade = 0.0f;
        } else {
            near_fade = (distance - 7.0f) * 0.25f;
        }
    }
    facing = vec3_dot(&from_camera, moby + 0xC0);
    t = blast->core_frames * blast->core_per_frame;
    size = lerp_0034ACD8(20.0f, 2.0f, t);
    {
        s32 col;

        if (blast->core_frames < blast->core_fade_frames) {
            c = blast->core_frames * blast->core_fade_per_frame;
            col = (s32)(c * 60.0f * facing * facing) << 24;
        } else {
            col = (s32)(facing * 60.0f * facing) << 24;
        }
        /* 1 */
        if (fabs_asm(blast->angle[0]) > 1e-5f) {
            quaternion_from_axis_angle(&r, moby + 0xC0, blast->angle[0]);
            quat_rotate_vec(&m[1], moby + 0xD0, &r);
            quat_rotate_vec(&m[2], moby + 0xE0, &r);
        } else {
            m[1] = *(vu0_v4 *)(moby + 0xD0);
            m[2] = *(vu0_v4 *)(moby + 0xE0);
        }
        m[3] = *(vu0_v4 *)(moby + 0x10);
        vec_scale(&m[0], moby + 0xC0, size);
        vec_scale(&m[1], &m[1], size);
        vec_scale(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        fx_quad_setup(&quad, 0x38, 1, 0x80);
        quad.col[3] = col | 0x7F7F7F;
        quad.col[2] = col | 0x7F7F7F;
        quad.col[1] = col | 0x7F7F7F;
        quad.col[0] = col | 0x7F7F7F;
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
                vec4_transform(&quad.v[j], billboard_quad_corners[j], m);
            }
        }
        fx_quad_draw(&quad, 0, 0);
        /* 2 */
        if (fabs_asm(blast->angle[0]) > 1e-5f) {
            quaternion_from_axis_angle(&r, moby + 0xC0, -blast->angle[0]);
            quat_rotate_vec(&m[1], moby + 0xD0, &r);
            quat_rotate_vec(&m[2], moby + 0xE0, &r);
        } else {
            m[1] = *(vu0_v4 *)(moby + 0xD0);
            m[2] = *(vu0_v4 *)(moby + 0xE0);
        }
        m[3] = *(vu0_v4 *)(moby + 0x10);
        vec_scale(&m[0], moby + 0xC0, size);
        vec_scale(&m[1], &m[1], size);
        vec_scale(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                vec4_transform(&quad.v[j], billboard_quad_corners[j], m);
            }
        }
        fx_quad_draw(&quad, 0, 0);
        t = blast->life_frames * blast->life_per_frame;
        size = lerp_0034ACD8(4.0f, 1.0f, t);
        if (blast->life_frames < blast->glow_fade_frames) {
            c = scalar_cubic(1.0f, 0.0f, 1.0f, 2.0f, blast->life_frames * blast->glow_fade_per_frame);
        } else {
            c = 1.0f;
        }
        col = (s32)(c * 255.0f * near_fade);
        alpha = (s32)(col * 0.2f) << 24;
        col <<= 24;
        quad.col[3] = alpha | 0xFFFFFF;
        quad.col[2] = alpha | 0xFFFFFF;
        quad.col[1] = alpha | 0xFFFFFF;
        quad.col[0] = alpha | 0xFFFFFF;
        /* 3 */
        if (fabs_asm(blast->angle[1]) > 1e-5f) {
            quaternion_from_axis_angle(&r, moby + 0xC0, blast->angle[1]);
            quat_rotate_vec(&m[1], moby + 0xD0, &r);
            quat_rotate_vec(&m[2], moby + 0xE0, &r);
        } else {
            m[1] = *(vu0_v4 *)(moby + 0xD0);
            m[2] = *(vu0_v4 *)(moby + 0xE0);
        }
        k = size * 1.5f;
        vec_scale(&m[0], moby + 0xC0, k);
        vec_scale(&m[1], &m[1], k);
        vec_scale(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                vec4_transform(&quad.v[j], billboard_quad_corners[j], m);
            }
        }
        fx_quad_draw(&quad, 0, 0);
        alpha = (s32)(c * 255.0f * near_fade * 1.5f);
        if (alpha > 255) {
            alpha = 255;
        }
        fx_quad_setup(&quad, 0x39, 1, 0x80);
        basis[3] = *(vu0_v4 *)(moby + 0x10);
        quad.col[3] = (alpha << 24) | 0xFFFFFF;
        quad.col[2] = (alpha << 24) | 0xFFFFFF;
        quad.col[1] = (alpha << 24) | 0xFFFFFF;
        quad.col[0] = (alpha << 24) | 0xFFFFFF;
        quad.uv[0][0] = 0.0f;
        quad.uv[0][1] = 0.0f;
        quad.uv[1][0] = 0.0f;
        quad.uv[1][1] = 1.0f;
        quad.uv[2][0] = 1.0f;
        quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = 1.0f;
        quad.uv[3][1] = 1.0f;
        /* 4 */
        if (fabs_asm(blast->angle[2]) > 1e-5f) {
            quaternion_from_axis_angle(&r, moby + 0xC0, blast->angle[2]);
            quat_rotate_vec(&m[1], moby + 0xD0, &r);
            quat_rotate_vec(&m[2], moby + 0xE0, &r);
        } else {
            m[1] = *(vu0_v4 *)(moby + 0xD0);
            m[2] = *(vu0_v4 *)(moby + 0xE0);
        }
        k = size * 1.25f;
        vec_scale(&m[0], moby + 0xC0, k);
        vec_scale(&m[1], &m[1], k);
        vec_scale(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                vec4_transform(&quad.v[j], billboard_quad_corners[j], m);
            }
        }
        fx_quad_draw(&quad, 0, 0);
        /* 5 */
        if (fabs_asm(blast->angle[3]) > 1e-5f) {
            quaternion_from_axis_angle(&r, moby + 0xC0, blast->angle[3]);
            quat_rotate_vec(&m[1], moby + 0xD0, &r);
            quat_rotate_vec(&m[2], moby + 0xE0, &r);
        } else {
            m[1] = *(vu0_v4 *)(moby + 0xD0);
            m[2] = *(vu0_v4 *)(moby + 0xE0);
        }
        m[3] = *(vu0_v4 *)(moby + 0x10);
        vec_scale(&m[0], moby + 0xC0, size);
        vec_scale(&m[1], &m[1], size);
        vec_scale(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                vec4_transform(&quad.v[j], billboard_quad_corners[j], m);
            }
        }
        fx_quad_draw(&quad, 0, 0);
        quad.col[3] = col | 0xFFFFFF;
        quad.col[2] = col | 0xFFFFFF;
        quad.col[1] = col | 0xFFFFFF;
        quad.col[0] = col | 0xFFFFFF;
        vec_sub_ab(&r, camera_transform, moby + 0x10);
        vec_set_length(&r, &r, 0.25f);
        vec_add_ba(&m[3], moby + 0x10, &r);
        {
            vu0_v4 *b = basis;
            gravity_direction(&b[3], &cam.x, 1);
            vec_sub_ba(&b[0], camera_transform, &m[3]);
            vec_set_length(&b[0], &b[0], 1.0f);
            vec3_cross(&b[1], &b[0], &cam);
            vec_set_length(&b[1], &b[1], 1.0f);
            vec3_cross(&b[2], &b[1], &b[0]);
        }    /* 6 */
        if (fabs_asm(blast->angle[4]) > 1e-5f) {
            quaternion_from_axis_angle(&t2, &basis[0], blast->angle[4]);
            quat_rotate_vec(&m[1], &basis[1], &t2);
            quat_rotate_vec(&m[2], &basis[2], &t2);
        } else {
            m[1] = basis[1];
            m[2] = basis[2];
        }
        vec_scale(&m[0], &basis[0], size);
        vec_scale(&m[1], &m[1], size);
        vec_scale(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                vec4_transform(&quad.v[j], billboard_quad_corners[j], m);
            }
        }
        fx_quad_draw(&quad, 0, 0);

        /* 7 */
        if (fabs_asm(blast->angle[5]) > 1e-5f) {
            quaternion_from_axis_angle(&t2, &basis[0], blast->angle[5]);
            quat_rotate_vec(&m[1], &basis[1], &t2);
            quat_rotate_vec(&m[2], &basis[2], &t2);
        } else {
            m[1] = basis[1];
            m[2] = basis[2];
        }
        k = size * 0.75f;
        vec_scale(&m[0], &basis[0], k);
        vec_scale(&m[1], &m[1], k);
        vec_scale(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                vec4_transform(&quad.v[j], billboard_quad_corners[j], m);
            }
        }
        fx_quad_draw(&quad, 0, 0);

        alpha = (s32)((f32)((col >> 24) & 0xFF) * 0.2f) << 24;
        fx_quad_setup(&quad, 0x38, 1, 0x80);
        quad.col[3] = alpha | 0xFFFFFF;
        quad.col[2] = alpha | 0xFFFFFF;
        quad.col[1] = alpha | 0xFFFFFF;
        quad.col[0] = alpha | 0xFFFFFF;
        /* 8 */
        if (fabs_asm(blast->angle[1]) > 1e-5f) {
            quaternion_from_axis_angle(&t2, &basis[0], blast->angle[1]);
            quat_rotate_vec(&m[1], &basis[1], &t2);
            quat_rotate_vec(&m[2], &basis[2], &t2);
        } else {
            m[1] = basis[1];
            m[2] = basis[2];
        }
        k = size * 1.5f;
        vec_scale(&m[0], &basis[0], k);
        vec_scale(&m[1], &m[1], k);
        vec_scale(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                vec4_transform(&quad.v[j], billboard_quad_corners[j], m);
            }
        }
        fx_quad_draw(&quad, 0, 0);
        if (timer_tick_short(&blast->ray_frames) == 0) {
            world_to_screen(&t2.x, moby + 0x10);
            if (28492.0f <= t2.x && t2.x <= 37082.0f && 28492.0f <= t2.y && t2.y <= 37082.0f) {
                vu0_v4 ax;
                f32 w[4];
                vu0_v4 off;
                vu0_v4 sd;
                vu0_v4 o;
                vu0_v4 o2;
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
                c = blast->ray_frames * blast->ray_per_frame;
                col = (s32)(c * 64.0f) << 24;
                vec_rotate_axis(&ax, &cam, &from_camera, 0.7853982f);
                fx_quad_setup(&quad, 0xB, 1, 0x80);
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
                quad.col[3] = col | 0x104050;
                quad.col[2] = col | 0x104050;
                mn = t2.x < t2.y ? t2.x : t2.y;
                u = mn * iW;
                if (u < 0.5f) {
                    w[3] = lerp_0034ACD8(0.0f, one, u * 2.0f);
                } else {
                    w[3] = lerp_0034ACD8(one, 6.0f, (u - 0.5f) * 2.0f);
                }
                ry = W - t2.y;
                mn = t2.x < ry ? t2.x : ry;
                u = mn * iW;
                if (u < 0.5f) {
                    w[2] = lerp_0034ACD8(0.0f, 1.0f, u * 2.0f);
                } else {
                    w[2] = lerp_0034ACD8(1.0f, 6.0f, (u - 0.5f) * 2.0f);
                }
                rx = W - t2.x;
                mn = rx < ry ? rx : ry;
                u = mn * iW;
                if (u < 0.5f) {
                    w[1] = lerp_0034ACD8(0.0f, 1.0f, u * 2.0f);
                } else {
                    w[1] = lerp_0034ACD8(1.0f, 6.0f, (u - 0.5f) * 2.0f);
                }
                mn = rx < t2.y ? rx : t2.y;
                u = mn * iW;
                if (u < 0.5f) {
                    w[0] = lerp_0034ACD8(0.0f, 1.0f, u * 2.0f);
                } else {
                    w[0] = lerp_0034ACD8(1.0f, 6.0f, (u - 0.5f) * 2.0f);
                }
                vec_set_length(&off, &from_camera, 2.0f);
                for (i = 0; i < 4; i++) {
                    vec_set_length(&ax, &ax, w[i]);
                    vec3_cross(&sd, &from_camera, &ax);
                    vec_set_length(&sd, &sd, 0.01f);
                    vec_add_ba(&o, camera_transform, &off);
                    vec_sub_ba(&o2, &o, moby + 0x10);
                    vec_add_ba(&quad.v[0], &o, &sd);
                    vec_sub_ab(&quad.v[1], &o, &sd);
                    vec_add_ab(&o, moby + 0x10, &ax);
                    vec_add_ba(&o, &o2, &o);
                    vec_scale(&sd, &sd, 5.0f);
                    vec_add_ab(&quad.v[2], &o, &sd);
                    vec_sub_ab(&quad.v[3], &o, &sd);
                    fx_quad_draw(&quad, 0, 0);
                    if (i < 3) {
                        vec_rotate_axis(&ax, &ax, &from_camera, 1.5707964f);
                    }
                }
            }
        }
        if (blast->flash_frames != 0) {
          {
            vu0_v4 dd;
            vu0_v4 o;
            vu0_v4 sx;
            vu0_v4 sy;
            vu0_v4 o2;
            c = blast->flash_frames * blast->flash_per_frame;
            fx_quad_setup(&quad, 0xB, 4, 0x80);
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
            vec_sub_ba(&t2, moby + 0x10, camera_transform);
            vec_set_length(&dd, &t2, 0.1f);
            vec_add_ba(&o, camera_transform, &dd);
            vec3_cross(&sx, &t2, &cam);
            vec_set_length(&sx, &sx, 0.075f);
            vec3_cross(&sy, &sx, &t2);
            vec_set_length(&sy, &sy, 0.075f);
            vec_add_ba(&o2, &o, &sy);
            vec_add_ab(&quad.v[0], &o2, &sx);
            vec_sub_ab(&quad.v[1], &o2, &sx);
            vec_sub_ab(&o2, &o, &sy);
            vec_add_ab(&quad.v[2], &o2, &sx);
            vec_sub_ab(&quad.v[3], &o2, &sx);
            fx_quad_draw(&quad, 0, 0);
          }
        }
        if (blast->warp_frames != 0 && blast->warp_frames < 13) {
            vu0_v4 B;
            vu0_v4 C;
            vu0_v4 X;
            vu0_v4 Y;
            vu0_v4 Z;
            vu0_v4 P;
            vu0_v4 D;
            s32 j;
            s32 k;
            s32 cc;
            f32 s;
            f32 tt;
            tt = blast->warp_frames * blast->warp_per_frame;
            s = lerp_0034ACD8(0.5f, 0.0f, tt);
            vec_sub_ba(&t2, moby + 0x10, camera_transform);
            vec_set_length(&t2, &t2, 0.3f);
            vec_add_ba(&B, camera_transform, &t2);
            fx_quad_setup(&quad, 0x36, 1, 0x80);
            quad.gif = 0x800000004AUL;
            C = cam;
            cc = ((s32)(tt * 255.0f) << 24) | 0x808080;
            quad.col[3] = cc;
            quad.col[2] = cc;
            quad.col[1] = cc;
            quad.col[0] = cc;
            quad.uv[0][0] = 0.0f;
            quad.uv[0][1] = 0.0f;
            quad.uv[1][0] = 0.0f;
            quad.uv[1][1] = 1.0f;
            quad.uv[2][0] = 1.0f;
            quad.uv[2][1] = 0.0f;
            quad.uv[3][0] = 1.0f;
            quad.uv[3][1] = 1.0f;
            vec3_cross(&X, &t2, &C);
            vec_set_length(&X, &X, s);
            vec3_cross(&Y, &X, &t2);
            vec_set_length(&Y, &Y, s);
            vec_add_ba(&Z, &B, &Y);
            vec_add_ba(&quad.v[0], &Z, &X);
            vec_sub_ab(&quad.v[1], &Z, &X);
            vec_sub_ba(&Z, &B, &Y);
            vec_add_ab(&quad.v[2], &Z, &X);
            vec_sub_ab(&quad.v[3], &Z, &X);
            packet_set_gs_register(0x47, 0x31001);
            fx_quad_draw(&quad, 0, 0);
            packet_set_gs_register(0x47, 0x33001);
            qzero(&P);
            for (k = 0; k < 4; k++) {
                vec_add_ba(&P, &P, &quad.v[k]);
            }
            vec_scale(&P, &P, 0.25f);
            for (j = 0; j < 4; j++) {
                vec_sub_ba(&D, &quad.v[j], &P);
                vec_scale(&D, &D, 0.8f);
                vec_add_ab(&D, &P, &D);
                world_to_screen_uv(&quad.v[j], &quad.uv[j][0], &quad.uv[j][1]);
                if (quad.uv[j][0] > 0.9f) {
                    quad.uv[j][0] = 0.9f;
                } else if (quad.uv[j][0] < 0.0f) {
                    quad.uv[j][0] = 0.0f;
                }
                if (quad.uv[j][1] > 0.9f) {
                    quad.uv[j][1] = 0.9f;
                } else if (quad.uv[j][1] < 0.0f) {
                    quad.uv[j][1] = 0.0f;
                }
            }
            quad.u78 = fx_tex0(-7);
            quad.u80 = 0xFF9000000260UL;
            quad.gif = 0x8000000054UL;
            quad.u70 = 0;
            fx_quad_draw(&quad, 0, 0);
        }
    }
}
/* localdecomp:end func_L01_0034ACD8 */

/* localdecomp:start func_L01_0034C300 */
typedef struct {
    u8 pad0[0x228];
    s32 w228;
    f32 f22C;
    u8 pad230[8];
    f32 f238;
    f32 f23C;
    u8 pad240[0x10];
    s32 w250;
    s32 w254;
    s32 w258;
} FogFlashView;

extern FogFlashView fog_flash_view_settings;
extern void view_projection_setup(void);

/* Starts a 25-frame white flash of what is probably the level's fog: stores the timer and the
   blast's distance from the camera in pvars and writes the flashed values to the view settings. */
void blast_fog_flash_start(u8 *pvars, f32 camera_distance) {
    *(s32 *)(pvars + 0x4C) = 0x19;
    *(f32 *)(pvars + 0x48) = camera_distance;
    fog_flash_view_settings.f238 = 255.0f;
    fog_flash_view_settings.f22C = camera_distance * 1024.0f * 0.4f;
    fog_flash_view_settings.f23C = 100.0f;
    fog_flash_view_settings.w228 = 0;
    fog_flash_view_settings.w250 = 0xFF;
    fog_flash_view_settings.w254 = 0xFF;
    fog_flash_view_settings.w258 = 0xFF;
    view_projection_setup();
}
/* localdecomp:end func_L01_0034C300 */

/* localdecomp:start func_L01_0034C378 */
extern u8 level_fog_red;
extern u8 level_fog_green;
extern u8 level_fog_blue;
extern f32 level_fog_near_dist;
extern f32 level_fog_far_dist;
extern f32 level_fog_near_intensity;
extern f32 level_fog_far_intensity;
/* While the blast's flash timer runs, blends the probable fog color and near and far values from
   the white flash back to the level's own (`level_fog_red` to `level_fog_far_intensity`) and applies them. */
void blast_fog_flash_update(u8 *pvars)
{
    extern void timer_tick(s32 *);
    extern void view_projection_setup(void);
    f32 t, r, g, b, a, x, y, z;
    if (*(s32 *)(pvars + 0x4C) > 0) {
        timer_tick((s32 *)(pvars + 0x4C));
        t = (f32)*(s32 *)(pvars + 0x4C) / 25.0f;
        r = level_fog_red;
        g = level_fog_green;
        b = level_fog_blue;
        a = level_fog_near_dist;
        x = level_fog_far_dist;
        y = level_fog_near_intensity;
        z = level_fog_far_intensity;
        r += (255.0f - r) * t;
        g += (255.0f - g) * t;
        b += (255.0f - b) * t;
        a += (0.0f - a) * t;
        fog_flash_view_settings.w250 = (s32)r;
        fog_flash_view_settings.w254 = (s32)g;
        fog_flash_view_settings.w258 = (s32)b;
        *(f32 *)&fog_flash_view_settings.w228 = a;
        y += (255.0f - y) * t;
        z += (100.0f - z) * t;
        x += (*(f32 *)(pvars + 0x48) * 1024.0f * 0.4f - x) * t;
        fog_flash_view_settings.f238 = y;
        fog_flash_view_settings.f23C = z;
        fog_flash_view_settings.f22C = x;
        view_projection_setup();
    }
}
/* localdecomp:end func_L01_0034C378 */

/* localdecomp:start func_L01_0034C4E0 */
/* Does nothing. */
void func_L01_0034C4E0(void) {

}
/* localdecomp:end func_L01_0034C4E0 */

/* localdecomp:start func_L01_0034C4E8 */
extern vu0_q hero;
extern S_27F600 shock_mod_slots[];
extern u8 *ball_touched_mobys[];
typedef struct {
    s32 frames_left, base_color, shock_color;
    f32 pulse_phase, arc_damage, arc_interval;
    u8 *target;
    f32 arc_timer;
    s32 gun, tint_delay, f28, f2C;
} Effect_0034C4E8;
/* Update of the shock mod's controller moby, which it keeps at the hero's position. For each of
   the 30 shocked targets it counts down the effect, fires arcs to a nearby enemy every interval,
   adds short crackles on the target and pulses its tint; a finished or dead target gets its
   color back and frees the slot. Then it updates the arcs and queues their draw. */
void shock_mod_tick(u8 *moby) {
    extern f32 angle_add(f32, f32);
    extern s32 timer_tick(void *);
    extern s32 timer_tick_seconds(void *);
    extern s32 ball_damage(void *, s32, f32, void *, void *);
    extern f32 *moby_damage_record(void *);
    extern s32 func_0013D3E0(void);
    extern f32 rand_range(f32, f32);
    extern f32 rand_angle(void);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern s32 rand_int(s32, s32);
    extern void shock_arc_add(void *, void *, void *, void *, void *, s32, s32, s32, void *, f32);
    extern void shock_slot_restore_color(u8 *s);
    extern f32 fast_cos(f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern void moby_set_colour(void *, s32, s32, s32);
    extern void shock_arcs_update(void *);
    extern void shock_mod_draw(s32);
    extern void draw_callback_add(void *, void *);
    vu0_v4 first, second;
    vu0_v4 *pf;
    vu0_v4 *ps;
    s32 i = 0;
    *(vu0_q *)(moby + 0x10) = hero;
    do {
        s32 next = i + 1;
        if (shock_mod_slots[i].x18 != 0) {
            Effect_0034C4E8 *slot = (Effect_0034C4E8 *)&shock_mod_slots[i];
            s32 dead;
            slot->pulse_phase = angle_add(slot->pulse_phase, 0.25132742524147034f);
            dead = 0;
            if (*(s8 *)(slot->target + 0x20) < 0) dead = 1;
            if (*(s32 *)(slot->target + 0x98) == 0) dead = 1;
            if (timer_tick(slot)) dead = 1;
            if (timer_tick_seconds(&slot->arc_timer)) {
                s32 n, j;
                slot->arc_timer = slot->arc_interval;
                n = ball_damage(slot->target + 0x10, 0, 8.0f, slot->target, 0);
                for (j = 0; j < n; j++) {
                    u8 *target = ball_touched_mobys[j];
                    f32 *damage = moby_damage_record(target);
                    if ((*(u16 *)(target + 0x34) & 0x1000) && target != 0 && target[0x20] != 0xFE && target[0x20] != 0xFD && target[0x31] != 0 && !(*(u16 *)(target + 0x34) & 2) && (*(u8 **)(target + 0x24))[0x46] == 5 && *(s16 *)(target + 0xAA) != 0x1AE6 && damage && damage[0] > 0.0f) {
                        pf = &first;
                        qzero(&first);
                        shock_arc_add(moby, slot->target, target, pf, pf, 1, 10, 30, slot, slot->arc_damage);
                        shock_arc_add(moby, slot->target, target, pf, pf, 0, 10, 30, slot, 0.0f);
                        break;
                    }
                }
            }
            if (func_0013D3E0() % 11 == 0) {
                s32 life1, life2;
                ps = &second;
                dir_from_angles(&first, *(f32 *)(slot->target + 0xC) * 0.0009765f * rand_range(0.3f, 0.65f), rand_angle(), rand_angle());
                dir_from_angles(ps, *(f32 *)(slot->target + 0xC) * 0.0009765f * rand_range(0.3f, 0.65f), rand_angle(), rand_angle());
                life1 = rand_int(5, 15);
                life2 = rand_int(15, 30);
                shock_arc_add(moby, slot->target, slot->target, &first, ps, 0, life1, life2, slot, 0.0f);
            }
            if (dead) {
                shock_slot_restore_color((u8 *)slot);
                slot->target = 0;
            } else if (slot->tint_delay == 0) {
                s32 color = colour_lerp(slot->base_color, slot->shock_color, (fast_cos(slot->pulse_phase) + 1.0f) * 0.5f);
                moby_set_colour(slot->target, color & 255, (color >> 8) & 255, (color >> 16) & 255);
            } else slot->tint_delay--;
        }
        i = next;
    } while (i < 30);
    shock_arcs_update(moby);
    draw_callback_add(shock_mod_draw, moby);
}
/* localdecomp:end func_L01_0034C4E8 */

/* localdecomp:start func_L01_0034C910 */
extern void moby_set_colour(void *, s32, s32, s32);

/* Gives a shock slot's target its original color back, and copies that color into the record
   behind its pvars when the moby has flag 0x20. */
void shock_slot_restore_color(u8 *slot) {
    u8 *target;

    moby_set_colour(*(u8 **)(slot + 0x18), slot[4], slot[5], slot[6]);
    target = *(u8 **)(slot + 0x18);
    if (*(u16 *)(target + 0x34) & 0x20) {
        u8 *color_record = *(u8 **)(*(u8 **)(target + 0x68) + 0x10);
        if (color_record != 0 && *(s16 *)color_record != 0) {
            color_record[4] = slot[4];
            color_record[5] = *(s32 *)(slot + 4) >> 8;
            color_record[6] = *(s32 *)(slot + 4) >> 16;
        }
    }
}
/* localdecomp:end func_L01_0034C910 */

/* localdecomp:start func_L01_0034C990 */

extern S_27F600 shock_mod_slots[];

/* Returns the index of the shock slot whose target is id (a moby address), or -1 if that moby is
   not being shocked. */
s32 shock_slot_find(s32 target) {
    s32 slot_index = -1;
    s32 i;

    for (i = 0; i < 30; i++) {
        if (shock_mod_slots[i].x18 == target) {
            slot_index = i;
            break;
        }
    }
    return slot_index;
}
/* localdecomp:end func_L01_0034C990 */

/* localdecomp:start func_L01_0034C9F0 */
typedef struct { u8 active, level; u8 pad2[0x46]; s16 replacement; u8 pad4A[0x22]; f32 damage; u8 pad70[0x80]; } ShockWeaponEntry;
typedef struct { f32 damage, arc_damage; s32 seconds; f32 interval; } Row_0034C9F0;
typedef struct {
    s32 frames_left;
    s32 base_color;
    s32 shock_color;
    f32 pulse_phase;
    f32 arc_damage;
    f32 arc_interval;
    u8 *target;
    s32 arc_timer;
    s32 gun;
    s32 tint_delay;
    u8 pad28[8];
} ShockSlot;
typedef struct {
    s128 position;
    u8 pad10[8];
    u8 kind, active;
    u16 class_id;
    u8 pad1C[4];
    s32 enabled;
    u8 pad24[12];
} ShockHit;
extern ShockWeaponEntry weapon_table_l01[];
extern u8 item_flags[];
extern u8 item_weapon_rows[];
extern s32 held_item[];
extern Row_0034C9F0 shock_mod_stats_0034C9F0[][204];
__asm__(".extern D_L01_001DD3D8, 4");
extern s32 shock_mod_moby;

/* the item (through the `item_weapon_rows` map) is owned and at the given level */
static __inline__ u8 atLevel_0034C9F0(s32 n, s32 level) {
    if (weapon_table_l01[item_weapon_rows[n]].active) {
        if (weapon_table_l01[item_weapon_rows[n]].level == level) return 1;
        return 0;
    }
    return 0;
}
/* the item (through the `item_weapon_rows` map) is owned and at level 3 */
static __inline__ u8 isV3_0034C9F0(s32 n) {
    u8 v3;
    return v3 = weapon_table_l01[item_weapon_rows[n]].active && weapon_table_l01[item_weapon_rows[n]].level == 3;
}
/* Applies a gun's shock mod to a target: if the item has the mod and the target is a live enemy
   not already shocked, deals the first damage and takes a free slot for the arcs that follow,
   finishing the target at once if that damage kills it. Returns 0 when a slot was taken and 1
   otherwise. */
s32 func_L01_0034C9F0(u8 *target, s32 item, s32 gun) {
    extern f32 *moby_damage_record(u8 *);
    extern s32 shock_slot_find(s32);
    extern void get_moby_color(u8 *, s32 *, s32 *, s32 *);
    extern void damage_info_fill(void *, s32, s32, f32, void *);
    extern void damage_queue(u8 *, void *);
    f32 direction[4] __attribute__((aligned(16)));
    ShockHit hit;
    s32 result = 1;
    s32 bank1_level = 2; /* the first item level of the second table bank */
    s32 bank;
    s32 item_row = ((ShockWeaponEntry *)(item * 240 + (u8 *)weapon_table_l01))->replacement;
    unsigned long flags;
    f32 *hit_points;
    s32 i;
    s32 r, g, b;
    s32 held;
    ShockSlot *slot;
    if (item_row == 0) item_row = item;
    flags = item_flags[item_row];
    if (((flags >> 1) & 1) == 0) return 1;
    bank = 0;
    if (atLevel_0034C9F0(item_row, bank1_level) || isV3_0034C9F0(item_row)) bank = 1;
    if ((*(u8 **)(target + 0x24))[0x46] != 5) return 1;
    if ((*(u16 *)(target + 0x34) & 0x1000) == 0) return 1;
    if (*(s8 *)(target + 0x20) < 0) return 1;
    if (*(s32 *)(target + 0x98) == 0) return 1;
    {
        f32 *hp = moby_damage_record(target);
        if (hp == 0) return 1;
        if (*hp <= 0.0f) return 1;
    }
    if (shock_slot_find((s32)target) != -1) return 1;
    held = held_item[0];
    for (i = 0; i < 30; i++) {
        if (shock_mod_slots[i].x18 == 0) {
            u8 *q;
            s32 got;
            slot = (ShockSlot *)&shock_mod_slots[i];
            slot->frames_left = shock_mod_stats_0034C9F0[bank][item].seconds * 50;
            slot->arc_damage = shock_mod_stats_0034C9F0[bank][item].arc_damage;
            if (held == 0x27) slot->arc_damage = ((ShockWeaponEntry *)(item_weapon_rows[0x27] * 240 + (u8 *)weapon_table_l01))->damage * 0.25f;
            else if (held == 0x77) slot->arc_damage = ((ShockWeaponEntry *)(item_weapon_rows[0x77] * 240 + (u8 *)weapon_table_l01))->damage * 0.25f;
            else if (held == 0x2F) slot->arc_damage = ((ShockWeaponEntry *)(item_weapon_rows[0x2F] * 240 + (u8 *)weapon_table_l01))->damage * 0.25f;
            else if (held == 0x15) slot->arc_damage = ((ShockWeaponEntry *)(item_weapon_rows[0x15] * 240 + (u8 *)weapon_table_l01))->damage * 0.25f;
            else if (held == 0x47) slot->arc_damage = ((ShockWeaponEntry *)(item_weapon_rows[0x47] * 240 + (u8 *)weapon_table_l01))->damage * 0.25f;
            slot->arc_interval = (shock_mod_stats_0034C9F0[bank][item].interval * 5.0f + 2.0f) / 6.0f;
            slot->target = target;
            slot->gun = gun;
            slot->arc_timer = 0;
            hit_points = moby_damage_record(target);
            *hit_points -= shock_mod_stats_0034C9F0[bank][item].damage;
            got = 0;
            if (*(u16 *)(slot->target + 0x34) & 0x20) {
                q = *(u8 **)(*(u8 **)(slot->target + 0x68) + 0x10);
                if (q != 0 && *(s16 *)q != 0) {
                    r = q[4]; g = q[5]; b = q[6];
                    got = 1;
                }
            }
            if (!got) get_moby_color(slot->target, &r, &g, &b);
            slot->pulse_phase = 0.0f;
            slot->shock_color = 0xFF0000;
            slot->tint_delay = 1;
            slot->base_color = (b << 16) + (g << 8) + r;
            result = 0;
            if (*hit_points <= slot->pulse_phase && shock_mod_moby != 0) {
                s32 who;
                vec_scale(direction, (f32 *)(slot->target + 0xC0), -1.0f);
                vec_set_length(&hit, &hit, 0.002f);
                who = slot->gun;
                *(s32 *)(shock_mod_moby + 0xB8) = who;
                damage_info_fill(&hit, who, 0x410000, 0.001f, direction);
                hit.position = *(s128 *)direction;
                ((f32 *)&hit)[3] = 5627.9248046875f;
                hit.kind = 5;
                hit.enabled = 1;
                hit.active = 1;
                hit.class_id = *(u16 *)(slot->target + 0xAA);
                damage_queue(slot->target, &hit);
                slot->target = 0;
            }
            break;
        }
    }
    return result;
}
/* localdecomp:end func_L01_0034C9F0 */

/* localdecomp:start func_L01_0034CE70 */
/* `shock_mod_moby_spawn`: first draft, adapted from the rac2 donor */
__asm__(".extern D_L01_001DD3D8, 4");
extern s32 shock_mod_moby;
extern u8 *moby_spawn(s32, s32);

/* Spawns the shock mod's controller moby (class 0x1136) and keeps it in `shock_mod_moby`. Returns
   it, or 0 if none is free. */
void *shock_mod_moby_spawn(void) {
    u8 *moby = moby_spawn(4406, 128);

    if (moby != 0) {
        s32 v = 0xFF;

        shock_mod_moby = (s32)moby;
        moby[0x20] = 1;
        *(u16 *)(moby + 0x32) = v;
        moby[0x30] = v;
    }
    return moby;
}
/* localdecomp:end func_L01_0034CE70 */

/* localdecomp:start func_L01_0034CEB8 */
typedef struct {
    f32 damage;     /* taken at once on the hit */
    f32 arc_damage; /* each arc's */
    s32 seconds;    /* how long the target keeps arcing */
    f32 interval;   /* seconds between arcs */
} ShockModStats;

__asm__(".extern D_L01_001DD3D8, 4");
extern s32 shock_mod_moby;
extern S_27F600 shock_mod_slots[];
extern void *shock_mod_moby_spawn(void);
/* the per-item tables: bank 0, then bank 1 (the gun at V3 or V4) */
extern ShockModStats shock_mod_stats[][204];

/* shock_mod_tables_init: at the level start, empties the shock slots and fills the shock
   mod's per-item tables in two banks; only the Miniturret Glove (0x15, 0xA2) has numbers. */
void shock_mod_tables_init(void)
{
    s32 i;

    for (i = 29; i >= 0; i--) {
        shock_mod_slots[i].x18 = 0;
    }
    shock_mod_moby = 0;
    /* its moby (class 0x1136), which `shock_mod_moby` keeps; called with a 0 it ignores */
    ((void *(*)(s32))shock_mod_moby_spawn)(0);
    for (i = 0; i < 204; i++) {
        shock_mod_stats[0][i].interval = 1.0f;
        shock_mod_stats[1][i].interval = 1.0f;
    }
    /* the Miniturret Glove: 1 at once, arcs of 2, for 3 s (bank 1: 2, 4, 3 s) */
    shock_mod_stats[0][0x15].damage = 1.0f;
    shock_mod_stats[0][0x15].arc_damage = 2.0f;
    shock_mod_stats[0][0x15].seconds = 3;
    shock_mod_stats[0][0xA2].damage = 1.0f;
    shock_mod_stats[0][0xA2].arc_damage = 2.0f;
    shock_mod_stats[0][0xA2].seconds = 3;
    shock_mod_stats[1][0x15].damage = 2.0f;
    shock_mod_stats[1][0x15].arc_damage = 4.0f;
    shock_mod_stats[1][0x15].seconds = 3;
    shock_mod_stats[1][0xA2].damage = 2.0f;
    shock_mod_stats[1][0xA2].arc_damage = 4.0f;
    shock_mod_stats[1][0xA2].seconds = 3;
}
/* localdecomp:end func_L01_0034CEB8 */

/* localdecomp:start func_L01_0034CF88 */
extern S_27F600 shock_mod_slots[];
extern void gravity_direction(void *, f32 *, s32);
extern void vec_scale(f32 *, f32 *, f32);
extern void shock_arcs_draw(s32);
/* Draw callback of the shock mod: works out a point for each shocked target, which nothing then
   reads, and draws the controller's arcs. */
void shock_mod_draw(s32 shock_moby) {
    f32 point[4];
    ShockDrawSlot *slot;
    s32 i;
    f32 k1;
    f32 k2;
    slot = ((ShockDrawSlot *)&shock_mod_slots);
    k1 = 0.000976499985f;
    k2 = 0.850000024f;
    for (i = 0; i < 30; i++, slot++) {
        if (slot->src != 0) {
            gravity_direction(slot->src->f10, point, 1);
            vec_scale(point, point, slot->src->fC * k1 * k2);
            point[0] += slot->src->f0 * k1;
            point[1] += slot->src->f4 * k1;
            point[2] += slot->src->f8 * k1;
        }
    }
    shock_arcs_draw(shock_moby);
}
/* localdecomp:end func_L01_0034CF88 */
