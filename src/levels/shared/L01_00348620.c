#include "common.h"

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
} Src_0034C508;
typedef struct {
    u8 pad0[24];
    Src_0034C508 *src;
    u8 pad1C[20];
} Ent_0034C508;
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
} Packet_00348620;
typedef struct { vu0_v4 pos; u8 rest[0x20]; } Point_00348620;
extern s32 D_L01_001DD348, D_L01_001DD34C;
extern f32 D_L01_001DD340, D_L01_001DD33C;
extern u32 D_L01_001DD32C, D_L01_001DD334, D_L01_001DD330, D_L01_001DD338;
typedef struct { u8 pad0[0x16B0]; s32 mode; u8 pad16B4[0x25C4-0x16B4]; s32 state; } Hero_00348620;
extern Hero_00348620 D_001A4BE0_00348620;
extern vu0_v4 D_L01_001E29C0_00348620;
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
void func_L01_00348620(u8 *moby)
{
    extern char *func_L01_00457480(s32, s32);
    extern void func_003D93B0(void *, s32, s32, s32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    extern void func_003D2DA0(void *, s32, s32);
    Packet_00348620 core, glow;
    vu0_v4 side, half_width, from_camera, tangent;
    u32 end_core;
    u8 *pvars = *(u8 **)(moby + 0x68);
    Point_00348620 *points;
    f32 alpha_scale, step, t;
    u32 begin_core, begin_glow, end_glow;
    s32 i;

    if (*(s16 *)(pvars + 0x20) < 2 || *(s16 *)(pvars + 0x22) == 0) return;
    points = *(Point_00348620 **)(func_L01_00457480(0xC04, *(s16 *)(pvars + 0x1A)) + *(s16 *)(pvars + 0x18) * 4);
    func_003D93B0(&core, D_L01_001DD348, 1, 0x80);
    core.uv[0][0] = 0.0f;
    core.uv[0][1] = 0.0f;
    core.uv[1][0] = 0.0f;
    core.uv[1][1] = 1.0f;
    core.uv[2][0] = 1.0f;
    core.uv[2][1] = 0.0f;
    core.uv[3][0] = 1.0f;
    core.uv[3][1] = 1.0f;
    core.uv[0][0] = core.uv[1][0] = core.uv[0][0] + D_L01_001DD340;
    core.uv[2][0] = core.uv[3][0] = core.uv[2][0] + D_L01_001DD340;
    func_003D93B0(&glow, D_L01_001DD34C, 1, 0x80);
    glow.uv[0][0] = 0.0f;
    glow.uv[0][1] = 0.0f;
    glow.uv[1][0] = 0.0f;
    glow.uv[1][1] = 1.0f;
    glow.uv[2][0] = 1.0f;
    glow.uv[2][1] = 0.0f;
    glow.uv[3][0] = 1.0f;
    glow.uv[3][1] = 1.0f;
    glow.uv[0][0] = glow.uv[1][0] = glow.uv[0][0] + D_L01_001DD340;
    glow.uv[2][0] = glow.uv[3][0] = glow.uv[2][0] + D_L01_001DD340;
    alpha_scale = *(s16 *)(pvars + 0x22) * *(f32 *)(pvars + 0x24);
    if (D_001A4BE0_00348620.state == 0x1D || D_001A4BE0_00348620.mode != 0) alpha_scale *= 0.5f;
    {
        f32 f;
        s32 a;
        a = D_L01_001DD32C >> 24;
        f = a;
        f *= alpha_scale;
        a = f;
        begin_core = (a << 24) | (D_L01_001DD32C & 0xFFFFFF);
        a = D_L01_001DD334 >> 24;
        f = a;
        f *= alpha_scale;
        a = f;
        end_core = (a << 24) | (D_L01_001DD334 & 0xFFFFFF);
        a = D_L01_001DD330 >> 24;
        f = a;
        f *= alpha_scale;
        a = f;
        begin_glow = (a << 24) | (D_L01_001DD330 & 0xFFFFFF);
        a = D_L01_001DD338 >> 24;
        f = a;
        f *= alpha_scale;
        a = f;
        end_glow = (a << 24) | (D_L01_001DD338 & 0xFFFFFF);
    }
    core.colors[0] = core.colors[1] = begin_core;
    glow.colors[0] = glow.colors[1] = begin_glow;
    vec_sub_ba(&from_camera, &points[0], &D_L01_001E29C0_00348620);
    vec_sub_ab(&tangent, &points[1], &points[0]);
    func_0038CE90(&side, &tangent, &from_camera);
    func_0038CF68(&half_width, &side, points[0].pos.w);
    vec_add_ba(&core.vertices[0], &points[0], &half_width);
    vec_sub_ba(&core.vertices[1], &points[0], &half_width);
    func_0038CE20((f32 *)&half_width, (f32 *)&half_width, D_L01_001DD33C);
    vec_add_ab(&glow.vertices[0], &points[0], &half_width);
    vec_sub_ab(&glow.vertices[1], &points[0], &half_width);
    step = 1.0f / *(s16 *)(pvars + 0x20);
    for (i = 1; i < *(s16 *)(pvars + 0x20); i++) {
        vec_sub_ab(&from_camera, &points[i], &D_L01_001E29C0_00348620);
        vec_sub_ab(&tangent, &points[i], &points[i - 1]);
        func_0038CE90(&side, &tangent, &from_camera);
        func_0038CF68(&half_width, &side, points[i].pos.w);
        vec_add_ba(&core.vertices[2], &points[i], &half_width);
        vec_sub_ba(&core.vertices[3], &points[i], &half_width);
        func_0038CE20((f32 *)&half_width, (f32 *)&half_width, D_L01_001DD33C);
        vec_add_ba(&glow.vertices[2], &points[i], &half_width);
        vec_sub_ba(&glow.vertices[3], &points[i], &half_width);
        t = i * step;
        core.colors[2] = core.colors[3] = func_0038DBD8(begin_core, end_core, t);
        glow.colors[2] = glow.colors[3] = func_0038DBD8(begin_glow, end_glow, t);
        func_003D2DA0(&core, 0, 0);
        func_003D2DA0(&glow, 0, 0);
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
extern s32 D_001A71A4[];
extern s32 D_L01_001D673C;
extern s32 D_L01_001DD36C;
__asm__(".extern D_L01_001DD36C, 4");
/* Starts the trail tube at index pvars +0x18: three points from the moby's position and the step
   vector at the start of the pvars, the axes its rings are built on, and a life of
   D_L01_001DD36C frames scaled by 5/6 (probably for 50 Hz). Does nothing in hero state 29. */
void func_L01_00348A98(u8 *moby) {
    extern char *func_L01_00457480(s32, s32);
    extern Info *func_L01_004574B0(s32, s32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_003C5180(void *, f32 *, s32);
    extern void func_0038CE90(void *, void *, void *);
    vu0_v4 forward, up, side;
    u8 *pvars = *(u8 **)(moby + 0x68);
    Row_00348A98 *trails;
    if (D_001A71A4[0] == 29) return;
    trails = (Row_00348A98 *)(func_L01_00457480(0xC04, *(s16 *)(pvars + 0x1A)) + func_L01_004574B0(0xC04, *(s16 *)(pvars + 0x1A))->unk0);
    func_0038CF68(&forward, pvars, 1.0f);
    *(vu0_q *)&up = 0;
    up.z = 1.0f; up.w = 1.0f;
    if (D_L01_001D673C) func_003C5180(moby + 0x10, &up.x, 1);
    func_0038CE90(&side, &forward, &up);
    func_0038CF68(&side, &side, 1.0f);
    func_0038CE90(&trails[*(s16 *)(pvars + 0x18)].e, &side, &forward);
    trails[*(s16 *)(pvars + 0x18)].d = *(vu0_q *)&forward;
    trails[*(s16 *)(pvars + 0x18)].a = *(vu0_q *)(moby + 0x10);
    vec_add_ab(&trails[*(s16 *)(pvars + 0x18)].b, moby + 0x10, pvars);
    qcopy_00348A98(&trails[*(s16 *)(pvars + 0x18)].c, &trails[*(s16 *)(pvars + 0x18)].b);
    trails[*(s16 *)(pvars + 0x18)].life = (D_L01_001DD36C * 5 + 2) / 6;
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
extern f32 D_L01_001DD35C __attribute__((section(".sdata")));
extern f32 D_L01_001DD394 __attribute__((section(".sdata")));
extern f32 D_L01_001DD370 __attribute__((section(".sdata")));
/* Ages the current trail tube by a frame: returns 0 once it is inactive or its life runs out,
   otherwise moves its third point to the moby, scrolls its two texture coordinates (wrapping at
   4), drifts the first two points along the pvars direction and returns 1. */
s32 func_L01_00348C88(u8 *moby) {
    extern char *func_L01_00457480(s32, s32);
    extern Info *func_L01_004574B0(s32, s32);
    extern s32 func_0038CB00(void *);
    extern void func_0038CF68(void *, void *, f32);
    u8 *pvars = *(u8 **)(moby + 0x68);
    Row_00348C88 *trails;
    vu0_v4 drift;
    trails = (Row_00348C88 *)(func_L01_00457480(0xC04, *(s16 *)(pvars + 0x1A)) + func_L01_004574B0(0xC04, *(s16 *)(pvars + 0x1A))->unk0);
    if (!trails[*(s16 *)(pvars + 0x18)].active) return 0;
    if (func_0038CB00(&trails[*(s16 *)(pvars + 0x18)].life)) {
        trails[*(s16 *)(pvars + 0x18)].active = 0;
        return 0;
    }
    *(vu0_q *)((u8 *)&trails[*(s16 *)(pvars + 0x18)] + 0x20) = *(vu0_q *)(moby + 0x10);
    trails[*(s16 *)(pvars + 0x18)].u += D_L01_001DD35C;
    if (trails[*(s16 *)(pvars + 0x18)].u >= 4.0f) trails[*(s16 *)(pvars + 0x18)].u -= 4.0f;
    trails[*(s16 *)(pvars + 0x18)].v += D_L01_001DD394;
    if (trails[*(s16 *)(pvars + 0x18)].v >= 4.0f) trails[*(s16 *)(pvars + 0x18)].v -= 4.0f;
    func_0038CF68(&drift, pvars, D_L01_001DD370 * 0.020000001415610313f);
    vec_add_ba(&trails[*(s16 *)(pvars + 0x18)].a, &trails[*(s16 *)(pvars + 0x18)].a, &drift);
    vec_add_ba(&trails[*(s16 *)(pvars + 0x18)].b, &trails[*(s16 *)(pvars + 0x18)].b, &drift);
    return 1;
}
/* localdecomp:end func_L01_00348C88 */

/* localdecomp:start func_L01_00348E30 */
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_00348E30;
typedef struct { Vec_00348E30 a, normal, b, center; } Matrix_00348E30;
typedef struct { Vec_00348E30 point[3]; Vec_00348E30 a, b; s16 active, life; f32 uv, uv2, fade; } Trail_00348E30;
typedef struct { Vec_00348E30 point[4]; s32 color[4]; f32 uv[4][2]; u8 rest[32]; } Packet_00348E30;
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
extern f32 D_L01_001DD350, D_L01_001DD354, D_L01_001DD358;
extern s32 D_L01_001DD360, D_L01_001DD364, D_L01_001DD368;
extern f32 D_L01_001DD374;
extern s32 D_L01_001DD378, D_L01_001DD37C, D_L01_001DD380;
extern f32 D_L01_001DD384;
extern s32 D_L01_001DD388, D_L01_001DD38C, D_L01_001DD390;
extern Vec_00348E30 D_L01_002B2970[];
extern Vec_00348E30 D_L01_001E29C0;
/* Draws the three trail tubes of the shot's slot. Each active one gets a tube built from
   20-sided rings around its three points, then two camera-facing ribbons of different textures
   along the same points, all fading with the tube's remaining life. */
void func_L01_00348E30(Moby *moby) {
    extern char *func_L01_00457480(s32, s32);
    extern Info *func_L01_004574B0(s32, s32);
    extern void func_003D93B0(void *, s32, s32, s32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038D028(void *, void *, void *);
    extern void func_003D2DA0(void *, s32, s32);
    extern void func_0038CF68(void *, void *, f32);
    Packet_00348E30 packet;
    /* The transform reads four contiguous vectors. Its translation is the current trail point. */
    Matrix_00348E30 matrix;
    Vec_00348E30 rings[3][20];
    Vec_00348E30 temp, width;
    Vars *pvars=moby->vars;
    s32 i;
    Trail_00348E30 *trails;
    trails=(Trail_00348E30 *)(func_L01_00457480(0xC04,pvars->trail_slot)+func_L01_004574B0(0xC04,pvars->trail_slot)->unk0);
    func_003D93B0(&packet,0x15,0,0x80);
    for(i=0;i<3;i++) {
        if(trails[i].active) {
            s32 j,k;
            s32 color;
            s32 faded;
            f32 fade;
            f32 u,v,ribbon_u;
            matrix.a=trails[i].a;
            matrix.b=trails[i].b;
            func_0038CE90(&matrix.normal,&matrix.a,&matrix.b);
            fade=trails[i].life*trails[i].fade;
            color=D_L01_001DD360;
            faded=((s32)(fade*(f32)D_L01_001DD368)<<24)|color;
            packet.color[3]=faded;packet.color[2]=faded;packet.color[1]=faded;packet.color[0]=faded;
            for(k=0;k<3;k++) {
                matrix.center=trails[i].point[k];
                for(j=0;j<20;j++) {
                    func_0038CE20(temp.v,D_L01_002B2970[j].v,D_L01_001DD358);
                    func_0038D028(&rings[k][j],&temp,&matrix);
                }
            }
            color=D_L01_001DD364;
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
                    packet.uv[1][0]=u;packet.uv[1][1]=v+D_L01_001DD354;
                    packet.uv[2][0]=u+D_L01_001DD350;packet.uv[2][1]=v;
                    packet.uv[3][0]=u+D_L01_001DD350;packet.uv[3][1]=v+D_L01_001DD354;
                    v+=D_L01_001DD354;
                    func_003D2DA0(&packet,0,0);
                }
                color=faded;
            }
            func_003D93B0(&packet,14,1,0x80);
            color=D_L01_001DD37C;
            faded=((s32)(fade*(f32)D_L01_001DD380)<<24)|color;
            packet.color[3]=faded;packet.color[2]=faded;packet.color[1]=faded;packet.color[0]=faded;
            packet.uv[0][0]=0;packet.uv[0][1]=0;
            packet.uv[1][0]=0;packet.uv[1][1]=1;
            packet.uv[2][1]=0;
            packet.uv[3][1]=1;
            packet.uv[2][0]=packet.uv[3][0]=0.5f;
            vec_sub_ab(&temp, &D_L01_001E29C0, &trails[i].point[0]);
            color=D_L01_001DD378;
            func_0038CE90(&matrix.normal,&matrix.a,&temp);
            func_0038CF68(&width,&matrix.normal,D_L01_001DD374);
            for(j=1;j<3;j++) {
                vec_add_ab(&packet.point[0], &trails[i].point[j], &width);
                vec_sub_ab(&packet.point[1], &trails[i].point[j], &width);
                vec_add_ab(&packet.point[2], &trails[i].point[j-1], &width);
                vec_sub_ab(&packet.point[3], &trails[i].point[j-1], &width);
                packet.color[2]=color;packet.color[3]=color;
                func_003D2DA0(&packet,0,0);
                color=faded;
                packet.uv[0][0]=packet.uv[1][0]=packet.uv[2][0];
                packet.uv[2][0]=packet.uv[3][0]=3;
            }
            func_003D93B0(&packet,23,1,0x80);
            color=D_L01_001DD38C;
            faded=((s32)(fade*(f32)D_L01_001DD390)<<24)|color;
            packet.color[3]=faded;packet.color[2]=faded;packet.color[1]=faded;packet.color[0]=faded;
            packet.uv[0][0]=0;packet.uv[0][1]=0;
            packet.uv[1][0]=0;packet.uv[1][1]=1;
            packet.uv[2][0]=1;packet.uv[2][1]=0;
            packet.uv[3][0]=1;packet.uv[3][1]=1;
            ribbon_u=trails[i].uv2;
            packet.uv[2][0]=packet.uv[3][0]=ribbon_u+0.5f;
            color=D_L01_001DD388;
            func_0038CF68(&width,&matrix.normal,D_L01_001DD384);
            for(j=1;j<3;j++) {
                vec_add_ab(&packet.point[0], &trails[i].point[j], &width);
                vec_sub_ab(&packet.point[1], &trails[i].point[j], &width);
                vec_add_ab(&packet.point[2], &trails[i].point[j-1], &width);
                vec_sub_ab(&packet.point[3], &trails[i].point[j-1], &width);
                packet.color[2]=color;packet.color[3]=color;
                func_003D2DA0(&packet,0,0);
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
} Sprite_003493C8;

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
extern s32 D_L01_001DD398;
extern s32 D_L01_001DD39C;
extern f32 D_L01_001DD3A0;
extern f32 D_L01_001DD3A4;
extern f32 D_L01_001DD3A8;
extern f32 D_L01_001DD3AC;
extern f32 D_L01_001DD3B0;
extern f32 D_L01_001DD3B4;
extern f32 D_L01_001DD3C8;
extern f32 D_L01_001DD3CC;
extern f32 D_L01_001DD3D0;
extern f32 D_L01_001DD3D4;
extern char *func_L01_00457480(s32, s32);
extern Info *func_L01_004574B0(s32, s32);
extern s32 func_00382498(s32, s32);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);

/* flux_trail_sprite_add: lays one of the Flux Rifle shot's trail sprites (twice a frame from
   V3) at pos, in the first free of the gun's 120: a life of 45-60 frames (D_L01_001DD398,
   D_L01_001DD39C) x 5/6 for PAL's 50 Hz, rounded; a random roll, a spin of 1-4 degrees a
   frame either way, sizes 0.3-0.5 growing 0.75-1.25, a swing of 1-2 degrees a frame and
   0.1-0.25 at 0x38. */
void func_L01_003493C8(Moby *shot, s128 *pos)
{
    Vars *pvars = shot->vars;
    Sprite_003493C8 *sprite;
    s32 i;

    sprite = (Sprite_003493C8 *)(func_L01_00457480(0xC04, pvars->trail_slot)
                                 + func_L01_004574B0(0xC04, pvars->trail_slot)->offset);
    for (i = 0; i < 120; i++, sprite++) {
        if (sprite->active == 0) {
            sprite->active = 1;
            *(s128 *)sprite->pos = *pos;
            /* (n * 5 + 2) / 6: n x 50/60, rounded */
            sprite->life = (func_00382498(D_L01_001DD398, D_L01_001DD39C) * 5 + 2) / 6;
            sprite->per_tick = 1.0f / sprite->life;
            sprite->roll = func_00382538();
            sprite->spin = func_L01_00443A18(D_L01_001DD3A0, D_L01_001DD3A4) * 0.017453292f;
            sprite->size_a = func_003824E0(D_L01_001DD3A8, D_L01_001DD3AC);
            sprite->grow_a = func_003824E0(D_L01_001DD3B0, D_L01_001DD3B4);
            sprite->size_b = func_003824E0(D_L01_001DD3A8, D_L01_001DD3AC);
            sprite->grow_b = func_003824E0(D_L01_001DD3B0, D_L01_001DD3B4);
            sprite->age = 0;
            sprite->swing = func_003824E0(D_L01_001DD3C8, D_L01_001DD3CC) * 0.017453292f;
            sprite->x38 = func_003824E0(D_L01_001DD3D0, D_L01_001DD3D4);
            return;
        }
    }
}
/* localdecomp:end func_L01_003493C8 */

/* localdecomp:start func_L01_00349538 */




extern char *func_L01_00457480(s32, s32);
extern Info *func_L01_004574B0(s32, s32);
extern s32 func_0038CB00(void *);
extern f32 func_0038DAB8(f32, f32);

/* Ages the shot's 120 trail sprites: frees those whose life has run out, turns the rest by their
   spin, and returns how many are still alive. */
s32 func_L01_00349538(Moby *shot) {
    Vars *pvars = shot->vars;
    Entry *sprites;
    s32 i;
    s32 live_count = 0;

    sprites = (Entry *)(func_L01_00457480(3076, pvars->trail_slot) + func_L01_004574B0(3076, pvars->trail_slot)->offset);
    for (i = 0; i < 120; i++) {
        if (sprites[i].active != 0) {
            if (func_0038CB00(sprites[i].pos) != 0) {
                sprites[i].active = 0;
            } else {
                live_count++;
                sprites[i].roll = func_0038DAB8(sprites[i].roll, sprites[i].spin);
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
extern s32 D_L01_001DD3C4;
extern f32 D_L01_001DD3B8;
extern s32 D_L01_001DD3C0;
extern s32 D_L01_001DD3BC;
extern void *D_L01_001E1A04;
typedef struct { u8 pad0[0x16B0]; s32 w16B0; u8 pad16B4[0x25C4-0x16B4]; s32 w25C4; } Game_003495F0;
extern Game_003495F0 D_001A4BE0_003495F0;
extern f32 D_L01_001E29C0_003495F0[];
extern s32 D_L01_001D673C;
extern f32 D_L01_001D7C50[][4];
/* Draws the shot's live trail sprites as camera-facing quads. Size eases between each sprite's
   two values over its life, the color swings with a sine of its age, the sprite wobbles around
   its anchor, and alpha is halved in hero state 29 or when the hero's word at +0x16B0 is set. */
void func_L01_003495F0(Moby *shot) {
    extern char *func_L01_00457480(s32, s32);
    extern Info *func_L01_004574B0(s32, s32);
    extern void func_003D93B0(void *, void *, s32, s32);
    extern f32 func_L01_0044AE78(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038D098(f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_003C5180(void *, f32 *, s32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038D028(void *, void *, void *);
    extern void func_003D2DA0(void *, s32, s32);
    struct {
        u8 packet[0x40];
        s32 colors[4];
        f32 uv[8];
        u8 pad70[0x20];
        f32 basis[4];
        f32 a[4], b[4], c[4], pos[4], scratch[4], corner[4];
    } __attribute__((aligned(16))) v;
    Sprite_003493C8 *sprites;
    Sprite_003493C8 *sprite;
    Vars *pvars = shot->vars;
    f32 fade;
    f32 zero;
    s32 i, next, j, color;
    f32 t, x, y, dx, dy, cs, sn, width, height;
    f32 one;
    f32 *quad_vertex;
    f32 *out_vertex;
    sprites = (Sprite_003493C8 *)(func_L01_00457480(0xC04, pvars->trail_slot) + func_L01_004574B0(0xC04, pvars->trail_slot)->offset);
    *(s128 *)v.basis = 0;
    v.basis[3] = v.basis[2] = 1.0f;
    fade = (f32)D_L01_001DD3C4;
    if (D_001A4BE0_003495F0.w25C4 == 29 || D_001A4BE0_003495F0.w16B0 != 0) fade *= 0.5f;
    func_003D93B0(&v, D_L01_001E1A04, 0, 0x80);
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
        sprite = (Sprite_003493C8 *)(i * 0x40 + (s32)sprites);
        next = i + 1;
        if (sprite->active != 0) {
            one = 1.0f;
            t = (f32)sprite->life * sprite->per_tick;
            color = (s32)(fade * t) << 24;
            color |= func_0038DBD8(D_L01_001DD3C0, D_L01_001DD3BC, fabs_asm(func_0038D0B0(func_L01_0044AE78(t * (D_L01_001DD3B8 * 3.1415927f)))));
            v.colors[0] = v.colors[1] = v.colors[2] = v.colors[3] = color;
            x = sprite->grow_a + (sprite->size_a - sprite->grow_a) * t;
            y = sprite->grow_b + (sprite->size_b - sprite->grow_b) * t;
            { f32 phase = func_0038DAB8(*(f32 *)&sprite->age, sprite->swing); *(f32 *)&sprite->age = phase; }
            dx = sprite->x38 * x * func_0038D098(*(f32 *)&sprite->age);
            dy = *(f32 *)((u8 *)sprite + 0x3C) * y * func_0038D0B0(*(f32 *)&sprite->age);
            *(s128 *)v.pos = *(s128 *)sprite->pos;
            vec_sub_ab(v.a, D_L01_001E29C0_003495F0, v.pos);
            func_0038CF68(v.a, v.a, one);
            if (D_L01_001D673C != 0) func_003C5180(v.pos, v.basis, 1);
            func_0038CE90(v.b, v.a, v.basis);
            x += dx;
            width = x;
            y += dy;
            height = y;
            func_0038CF68(v.b, v.b, one);
            func_0038CE90(v.c, v.b, v.a);
            v.c[3] = zero; v.b[3] = zero; v.a[3] = zero; v.pos[3] = one;
            cs = func_0038D098(sprite->roll);
            sn = func_0038D0B0(sprite->roll);
            quad_vertex = D_L01_001D7C50[0];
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
                func_0038D028(out_vertex, v.corner, v.a);
                out_vertex += 4; quad_vertex += 4;
            }
            func_003D2DA0(&v, 0, 0);
        }
        i = next;
    }
}
/* localdecomp:end func_L01_003495F0 */

/* localdecomp:start func_L01_00349998 */
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vector_00349998;
extern u8 D_L01_001E2A40[];
typedef struct { f32 angle[6]; f32 ground_height; s16 core_frames, life_frames; f32 core_per_frame, life_per_frame; s16 core_fade_frames, glow_fade_frames; f32 core_fade_per_frame, glow_fade_per_frame; s16 flash_frames, ray_frames; f32 ray_per_frame, flash_per_frame; s32 warp_frames; f32 warp_per_frame; u8 pad48[8]; s32 detail_level; } State_00349998;
/* Spawns the big blast moby (class 0xD4E) at position, facing along direction, and fires its
   opening burst. Returns the moby, or 0 if none is free. detail_level 1 is the full effect and
   higher values emit fewer particles; a ground_height of 6 or more units below the blast is
   discarded. The screen flash, rays and frame warp are only set up when the camera can see it. */
u8 *func_L01_00349998(s32 unused, s128 *position, s128 *direction, f32 ground_height, s32 detail_level) {
    extern u8 *func_003C24B0(s32, s32);
    extern void func_003C5180(void *, f32 *, s32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern f32 func_00382538(void);
    extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
    extern s32 func_L01_00459590(void *, s32, f32);
    extern void func_L01_0034A3C8(u8 *, f32 *, s32);
    Vector_00349998 basis;
    Vector_00349998 offset;
    Vector_00349998 test;
    u8 *moby = func_003C24B0(0xD4E, 0x80);
    State_00349998 *blast;
    if (moby != 0) {
        f32 zero = 0.0f;
        moby[0x30] = 255;
        *(s16 *)(moby + 0x32) = 255;
        moby[0x20] = 0;
        blast = *(State_00349998 **)(moby + 0x68);
        *(s128 *)(moby + 0x10) = *position;
        *(f32 *)(moby + 0x1C) = 1.0f;
        func_003C5180(moby + 0x10, basis.v, 1);
        *(s128 *)(moby + 0xC0) = *direction;
        func_0038CE90(moby + 0xD0, moby + 0xC0, &basis);
        func_0038CF68(moby + 0xD0, moby + 0xD0, 1.0f);
        func_0038CE90(moby + 0xE0, moby + 0xD0, moby + 0xC0);
        *(f32 *)(moby + 0xEC) = zero;
        *(f32 *)(moby + 0xDC) = zero;
        *(f32 *)(moby + 0xCC) = zero;
        blast->detail_level = detail_level;
        func_0038CE20(offset.v, (f32 *)(moby + 0xC0), 0.5f);
        vec_add_ab(moby + 0x10, moby + 0x10, &offset);
        if (ground_height != zero && *(f32 *)(moby + 0x18) - ground_height >= 6.0f) ground_height = zero;
        blast->ground_height = ground_height;
        blast->angle[0] = func_00382538();
        blast->angle[1] = func_00382538();
        blast->angle[2] = func_00382538();
        blast->angle[3] = func_00382538();
        blast->angle[4] = func_00382538();
        blast->angle[5] = func_00382538();
        blast->core_frames = 17;
        blast->life_frames = 50;
        blast->core_per_frame = 0.05882352963089943f;
        blast->life_per_frame = 0.019999999552965164f;
        blast->core_fade_frames = 15;
        blast->core_fade_per_frame = 0.06666667014360428f;
        blast->glow_fade_frames = 33;
        blast->glow_fade_per_frame = 0.03030303120613098f;
        if (func_003D3CB0(moby + 0x10, D_L01_001E2A40, 18, 0, 0)) {
            blast->ray_frames = 0;
        } else {
            blast->ray_frames = 13;
            blast->ray_per_frame = 0.07692307978868484f;
            *(s128 *)&test = *(s128 *)(moby + 0x10);
            test.v[3] = 1.0f;
            if (func_L01_00459590(&test, 0, 128.0f) == 1) {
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
        func_L01_0034A3C8(moby, basis.v, detail_level);
    }
    return moby;
}
/* localdecomp:end func_L01_00349998 */

/* functional: high. Compiles with the file flags; diff is stack layout and scheduling only; all control flow, constants and call args traced by hand against the asm. */
/* localdecomp:start func_L01_00349C58 */
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_00349C58;
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
/* Per-frame update of the big blast: eases the fog flash back, spins its six angles, ticks its
   timers and queues its draw, and removes the moby once its timers and fog flash are over. Along
   the way it throws glare streaks in the first frames, a glow trail behind it, and puffs of
   smoke along the ground when it is close above it. */
void func_L01_00349C58(u8 *moby) {
    extern void func_L01_004CAB30(void *, void *);
    extern void func_L01_0034C378(u8 *);
    extern f32 func_0038DAB8(f32, f32);
    extern s32 func_0038CB00(void *);
    extern s32 func_0038CAD0(void *);
    extern void func_003C2880(void *);
    extern void func_L01_00404AD8_00349C58(void *, void *);
    extern void func_L01_0034ACD8_00349C58(u8 *);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern void func_003C4840(void *, void *, f32);
    extern void func_0038D850(void *, void *, void *);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_004CABD8(void *, void *, void *);
    extern void *func_L01_00470668(void *, void *, s32, f32);
    extern f32 func_00382538(void);
    extern void func_00382760(void *, f32, f32, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern u8 *func_L01_004708C8(void *, void *, s32, s32, f32, s32, s32, f32, s32, s32, s32);
    extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern s32 func_00382468(s32);
    u8 *blast = *(u8 **)(moby + 0x68);
    Vec_00349C58 q10, q20, q30, q40, q50, q60;
    s32 state, n, i, j;
    f32 t, d, e, lim, nf, f, vy;

    func_L01_004CAB30(moby + 0x10, moby + 0x10);
    func_L01_0034C378(blast);
    *(f32 *)(blast + 0x00) = func_0038DAB8(*(f32 *)(blast + 0x00), 0.05235987901687622f);
    *(f32 *)(blast + 0x04) = func_0038DAB8(*(f32 *)(blast + 0x04), 0.003490658476948738f);
    *(f32 *)(blast + 0x08) = func_0038DAB8(*(f32 *)(blast + 0x08), 0.004363323096185923f);
    *(f32 *)(blast + 0x0C) = func_0038DAB8(*(f32 *)(blast + 0x0C), -0.004363323096185923f);
    *(f32 *)(blast + 0x10) = func_0038DAB8(*(f32 *)(blast + 0x10), 0.006981316953897476f);
    *(f32 *)(blast + 0x14) = func_0038DAB8(*(f32 *)(blast + 0x14), -0.006981316953897476f);
    func_0038CB00(blast + 0x1E);
    func_0038CB00(blast + 0x34);
    func_0038CAD0(blast + 0x40);
    if (func_0038CB00(blast + 0x1C) != 0) {
        if (*(s16 *)(blast + 0x1E) == 0) {
            if (*(s32 *)(blast + 0x4C) == 0) func_003C2880(moby);
            return;
        }
    }
    if (*(s32 *)(blast + 0x50) < 4) func_L01_00404AD8_00349C58((void *)func_L01_0034ACD8_00349C58, moby);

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
            f = func_003824E0(16.0f, 32.0f);
            func_0038CE20(&q10, moby + 0xC0, f * 0.020000001415610313f);
            t = func_L01_00443A18(0.2617993950843811f, 1.3962633609771729f);
            d = func_L01_00443A18(0.2617993950843811f, 1.3962633609771729f);
            func_003C4840(&q30, moby + 0xD0, t);
            func_0038D850(&q20, &q10, &q30);
            func_003C4840(&q30, moby + 0xC0, d);
            func_0038D850(&q20, &q20, &q30);
            j = (func_00382498(0x14, 0x28) * 5 + 2) / 6;
            func_L01_004CABD8(&q20, &q20, moby + 0x10);
            func_L01_00470668(moby + 0x10, &q20, j, 0.005840000230818987f);
        }
    }

    if (*(s32 *)(blast + 0x50) < 3 && (u16)(*(u16 *)(blast + 0x1E) - 11) < 0x16) {
        f32 a, b, c;
        a = func_003824E0(-0.9599310755729675f, -1.3962633609771729f);
        b = func_00382538();
        c = func_003824E0(0.0f, 0.5f);
        func_00382760(&q10, c * 0.020000001415610313f, b, a);
        f = func_003824E0(0.25f, 0.75f) * 210000.0f;
        func_0038CE20(&q20, moby + 0xC0, -0.44999998807907104f);
        vec_add_ba(&q20, moby + 0x10, &q20);
        q30.v[0] = q20.v[0] + func_L01_00443A18(0.0f, 0.25f);
        q30.v[1] = q20.v[1] + func_L01_00443A18(0.0f, 0.25f);
        q30.v[2] = q20.v[2] + func_L01_00443A18(0.0f, 0.25f);
        func_L01_004CABD8(&q10, &q10, &q30);
        func_L01_004708C8(&q30, &q10, 0x4F93E5FF, 0x102434EE, f, func_00382498(0x19, 0x25), 1, 0.5f, -1, -1, 0);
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
        func_0038CE90(&q20, &q10, moby + 0xC0);
        nf = (f32)c;
        func_0038CF68(&q20, &q20, lim * r);
        *(Vec_00349C58 *)&q30 = *(Vec_00349C58 *)(moby + 0x10);
        q30.v[2] = vy + 0.25f;
        vec_add_ba(&q40, &q30, &q20);
        vec_sub_ab(&q50, &q30, &q20);
        vec_sub_ab(&q60, &q50, &q40);
        func_0038CE20(&q60, &q60, one / nf);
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
            s32 r = func_00382468(0x10);
            s32 neg = func_00382468(2);
            u8 *o;
            if (neg != 0) r = -r;
            f = func_003824E0(0.20000000298023224f, 1.5f);
            o = func_L01_004669B0(&q40, 0.30000001192092896f, 1.0f, 0.8999999761581421f, f * 210000.0f, r, D_L01_001D66B0, 0x7F204080, 1);
            vec_add_ab(&q40, &q40, &q60);
            if (o != 0) {
                s32 rr;
                u8 *data;
                rr = func_00382498(8, 0x19);
                *(s16 *)(o + 0xA) = (rr * 5 + 2) / 6;
                o[9] = 0x44;
                data = o + 0x20;
                *(s32 *)(data + 4) = 2;
                data[0xA] = func_00382498(0x50, 0x7F);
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
} E_0034A3C8;

extern E_0034A3C8 D_L01_001E2A40_0034A3C8[] __asm__("D_L01_001E2A40");
extern u8 D_L01_001D66B0[] __attribute__((section(".sdata")));
extern u8 *D_L01_00221098[];
extern s32 func_L01_00459590(void *, s32, f32);
extern f32 func_0038CF00(void *, void *);
extern void func_L01_0034C300(u8 *, f32);
extern void func_L01_0044AF78(void *, void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, s32, f32, void *, u32, s32);
extern s32 func_00382498(s32, s32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 D_001A4EC0[];
extern void func_0038CE20(f32 *, f32 *, f32);

/* The big blast's opening burst: starts a fog flash and camera shake if the point is in view,
   throws blast pieces, pulls the moby half a unit toward the camera and scatters sparks, fire
   and dark smoke around it. detail_level 2 to 4 cuts the particle counts. */
void func_L01_0034A3C8(u8 *moby, f32 *basis, s32 detail_level) {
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
    if (func_L01_00459590(&sphere, 0, 48.0f) == 1) {
        func_L01_0034C300(*(u8 **)(moby + 0x68), func_0038CF00(pos, D_L01_001E2A40_0034A3C8));
        D_L01_001E2A40_0034A3C8[0].w28 = 0x21;
        D_L01_001E2A40_0034A3C8[0].f20 = 0.1f;
        D_L01_001E2A40_0034A3C8[0].w2C = 0;
    }
    func_L01_0044AF78(moby, D_L01_001D66B0, pos, 0, 0, 0, -1, 0,
                      0.0f, 0.0f, 0.0f, 0.0f, 9.0f, 0.0f, 20.0f, 0, -1, 0, 0x1010001);
    vec_sub_ba(&to_camera, D_L01_001E2A40_0034A3C8, pos);
    func_0038CF68(&to_camera, &to_camera, 0.5f);
    vec_add_ab(&center, pos, &to_camera);
    *pos = center;
    heading = func_0038D160(D_L01_001E2A40_0034A3C8[0].pos.x - *(f32 *)(moby + 0x10),
                            D_L01_001E2A40_0034A3C8[0].pos.y - *(f32 *)(moby + 0x14));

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
        p50.x = center.x + func_L01_00443A18(0.0f, 1.0f);
        s = -s;
        p50.y = center.y + func_L01_00443A18(0.0f, 1.0f);
        p50.z = center.z + func_L01_00443A18(0.0f, 1.0f);
        a = func_003824E0(0.020000001f, 0.040000003f);
        b = func_L01_00443A18(0.0f, 1.3962634f);
        func_00382760(&v60, a, func_0038DAB8(heading, func_L01_00443A18(0.0f, 1.5707964f)), b);
        q = func_L01_004669B0(&p50, 0.0f, 1.0f, 1.01f, s, 315000.0f, &v60, 0x7F60A0FF, 1);
        if (q != 0) {
            s32 r;
            u8 *data;
            r = func_00382498(0x28, 0x46);
            q[9] = 0x44;
            *(s16 *)(q + 0xA) = (r * 5 + 2) / 6;
            data = q + 0x20;
            *(s32 *)(data + 4) = 3;
            r = func_00382498(1, 10);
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
        k = func_L01_00443A18(2.0f, 5.0f);
        r = func_00382498(0x32, 0x50);
        p50.x = center.x + func_L01_00443A18(0.0f, 0.1f);
        p50.y = center.y + func_L01_00443A18(0.0f, 0.1f);
        p50.z = center.z + func_L01_00443A18(0.0f, 0.1f);
        sz = func_003824E0(0.35f, 0.75f);
        sp = func_003824E0(4.0f, 8.0f);
        yaw = func_0038DAB8(heading, func_L01_00443A18(0.0f, 1.3962634f));
        sp *= 0.020000001f;
        big = sz * 210000.0f;
        v60.x = func_0038D098(yaw) * sp;
        v60.y = func_0038D0B0(yaw) * sp;
        v60.z = 0.0f;
        v60.z = func_003824E0(0.0f, 12.0f) * 0.020000001f;
        col = (r * 5 + 2) / 6;
        func_L01_0046FB40(&p50, &v60, col, 0x7F7F7F, k, 0x7F, 0x7F, big, 2100.0f, 0.00584f, 1);
        p70.x = p50.x + func_L01_00443A18(0.0f, 0.01f);
        p70.y = p50.y + func_L01_00443A18(0.0f, 0.01f);
        p70.z = p50.z + func_L01_00443A18(0.0f, 0.01f);
        func_L01_0046FB40(&p70, &v60, col, 0x7F7F7F, -k, 0x7F, 0x7F, big, 2100.0f, 0.00584f, 1);
        k *= 2;
        sz *= 6.0f;
        q = func_L01_0046FB40(&p50, &v60, col, 0x202080, -k, 0x30, 0x30, sz * 210000.0f, 4200.0f, 0.00584f, 1);
        if (q != 0) {
            q[2] = *D_L01_00221098[0x35];
        }
    }

    vec_sub_ba(&p50, D_L01_001E2A40_0034A3C8, &center);
    func_0038CF68(&p50, &p50, 1.0f);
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
        func_0038CE20(&v60.x, D_001A4EC0, -(func_003824E0(0.2f, 3.0f) * 0.020000001f));
        r = (func_00382498(0x5A, 0xB4) * 5 + 2) / 6;
        k = func_L01_00443A18(1.0f, 2.0f);
        sz = func_003824E0(0.5f, 1.5f) * 210000.0f;
        p70.x = center.x + func_L01_00443A18(0.0f, 0.75f);
        p70.y = center.y + func_L01_00443A18(0.0f, 0.75f);
        p70.z = center.z + func_L01_00443A18(0.0f, 0.75f);
        q = func_L01_004669B0(&p70, 0.0f, 1.0f, 1.01f, k, sz, &v60, 0x7F202020, 1);
        if (q != 0) {
            u8 *data;
            *(s16 *)(q + 0xA) = r;
            q[3] = 0x44;
            q[9] = 0x44;
            data = q + 0x20;
            k = func_00382498(7, 0xF);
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
} Q_0034ACD8;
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
void func_L01_0034ACD8(u8 *moby) {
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
    extern void func_003A9440(s32, unsigned long);
    extern void func_00389478(void *, f32 *, f32 *);
    extern unsigned long func_00389598(s32);
    extern void func_003C5180(void *, f32 *, s32);
    Q_0034ACD8 quad;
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

    vec_sub_ab(&from_camera, moby + 0x10, D_L01_001E2A40);
    blast = *(V_0034ACD8 **)(moby + 0x68);
    distance = func_0038CEA8(&from_camera);
    if (distance != 0.0f) {
        func_0038CE20(&from_camera, &from_camera, 1.0f / distance);
    }
    near_fade = 1.0f;
    if (distance < 11.0f) {
        if (distance <= 7.0f) {
            near_fade = 0.0f;
        } else {
            near_fade = (distance - 7.0f) * 0.25f;
        }
    }
    facing = func_0038CE68(&from_camera, moby + 0xC0);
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
            func_003C4840(&r, moby + 0xC0, blast->angle[0]);
            func_0038D850(&m[1], moby + 0xD0, &r);
            func_0038D850(&m[2], moby + 0xE0, &r);
        } else {
            m[1] = *(vu0_v4 *)(moby + 0xD0);
            m[2] = *(vu0_v4 *)(moby + 0xE0);
        }
        m[3] = *(vu0_v4 *)(moby + 0x10);
        func_0038CE20(&m[0], moby + 0xC0, size);
        func_0038CE20(&m[1], &m[1], size);
        func_0038CE20(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        func_003D93B0(&quad, 0x38, 1, 0x80);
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
                func_0038D028(&quad.v[j], D_L01_001D7C50[j], m);
            }
        }
        func_003D2DA0(&quad, 0, 0);
        /* 2 */
        if (fabs_asm(blast->angle[0]) > 1e-5f) {
            func_003C4840(&r, moby + 0xC0, -blast->angle[0]);
            func_0038D850(&m[1], moby + 0xD0, &r);
            func_0038D850(&m[2], moby + 0xE0, &r);
        } else {
            m[1] = *(vu0_v4 *)(moby + 0xD0);
            m[2] = *(vu0_v4 *)(moby + 0xE0);
        }
        m[3] = *(vu0_v4 *)(moby + 0x10);
        func_0038CE20(&m[0], moby + 0xC0, size);
        func_0038CE20(&m[1], &m[1], size);
        func_0038CE20(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                func_0038D028(&quad.v[j], D_L01_001D7C50[j], m);
            }
        }
        func_003D2DA0(&quad, 0, 0);
        t = blast->life_frames * blast->life_per_frame;
        size = lerp_0034ACD8(4.0f, 1.0f, t);
        if (blast->life_frames < blast->glow_fade_frames) {
            c = func_L01_004451D0(1.0f, 0.0f, 1.0f, 2.0f, blast->life_frames * blast->glow_fade_per_frame);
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
            func_003C4840(&r, moby + 0xC0, blast->angle[1]);
            func_0038D850(&m[1], moby + 0xD0, &r);
            func_0038D850(&m[2], moby + 0xE0, &r);
        } else {
            m[1] = *(vu0_v4 *)(moby + 0xD0);
            m[2] = *(vu0_v4 *)(moby + 0xE0);
        }
        k = size * 1.5f;
        func_0038CE20(&m[0], moby + 0xC0, k);
        func_0038CE20(&m[1], &m[1], k);
        func_0038CE20(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                func_0038D028(&quad.v[j], D_L01_001D7C50[j], m);
            }
        }
        func_003D2DA0(&quad, 0, 0);
        alpha = (s32)(c * 255.0f * near_fade * 1.5f);
        if (alpha > 255) {
            alpha = 255;
        }
        func_003D93B0(&quad, 0x39, 1, 0x80);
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
            func_003C4840(&r, moby + 0xC0, blast->angle[2]);
            func_0038D850(&m[1], moby + 0xD0, &r);
            func_0038D850(&m[2], moby + 0xE0, &r);
        } else {
            m[1] = *(vu0_v4 *)(moby + 0xD0);
            m[2] = *(vu0_v4 *)(moby + 0xE0);
        }
        k = size * 1.25f;
        func_0038CE20(&m[0], moby + 0xC0, k);
        func_0038CE20(&m[1], &m[1], k);
        func_0038CE20(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                func_0038D028(&quad.v[j], D_L01_001D7C50[j], m);
            }
        }
        func_003D2DA0(&quad, 0, 0);
        /* 5 */
        if (fabs_asm(blast->angle[3]) > 1e-5f) {
            func_003C4840(&r, moby + 0xC0, blast->angle[3]);
            func_0038D850(&m[1], moby + 0xD0, &r);
            func_0038D850(&m[2], moby + 0xE0, &r);
        } else {
            m[1] = *(vu0_v4 *)(moby + 0xD0);
            m[2] = *(vu0_v4 *)(moby + 0xE0);
        }
        m[3] = *(vu0_v4 *)(moby + 0x10);
        func_0038CE20(&m[0], moby + 0xC0, size);
        func_0038CE20(&m[1], &m[1], size);
        func_0038CE20(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                func_0038D028(&quad.v[j], D_L01_001D7C50[j], m);
            }
        }
        func_003D2DA0(&quad, 0, 0);
        quad.col[3] = col | 0xFFFFFF;
        quad.col[2] = col | 0xFFFFFF;
        quad.col[1] = col | 0xFFFFFF;
        quad.col[0] = col | 0xFFFFFF;
        vec_sub_ab(&r, D_L01_001E2A40, moby + 0x10);
        func_0038CF68(&r, &r, 0.25f);
        vec_add_ba(&m[3], moby + 0x10, &r);
        {
            vu0_v4 *b = basis;
            func_003C5180(&b[3], &cam.x, 1);
            vec_sub_ba(&b[0], D_L01_001E2A40, &m[3]);
            func_0038CF68(&b[0], &b[0], 1.0f);
            func_0038CE90(&b[1], &b[0], &cam);
            func_0038CF68(&b[1], &b[1], 1.0f);
            func_0038CE90(&b[2], &b[1], &b[0]);
        }    /* 6 */
        if (fabs_asm(blast->angle[4]) > 1e-5f) {
            func_003C4840(&t2, &basis[0], blast->angle[4]);
            func_0038D850(&m[1], &basis[1], &t2);
            func_0038D850(&m[2], &basis[2], &t2);
        } else {
            m[1] = basis[1];
            m[2] = basis[2];
        }
        func_0038CE20(&m[0], &basis[0], size);
        func_0038CE20(&m[1], &m[1], size);
        func_0038CE20(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                func_0038D028(&quad.v[j], D_L01_001D7C50[j], m);
            }
        }
        func_003D2DA0(&quad, 0, 0);

        /* 7 */
        if (fabs_asm(blast->angle[5]) > 1e-5f) {
            func_003C4840(&t2, &basis[0], blast->angle[5]);
            func_0038D850(&m[1], &basis[1], &t2);
            func_0038D850(&m[2], &basis[2], &t2);
        } else {
            m[1] = basis[1];
            m[2] = basis[2];
        }
        k = size * 0.75f;
        func_0038CE20(&m[0], &basis[0], k);
        func_0038CE20(&m[1], &m[1], k);
        func_0038CE20(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                func_0038D028(&quad.v[j], D_L01_001D7C50[j], m);
            }
        }
        func_003D2DA0(&quad, 0, 0);

        alpha = (s32)((f32)((col >> 24) & 0xFF) * 0.2f) << 24;
        func_003D93B0(&quad, 0x38, 1, 0x80);
        quad.col[3] = alpha | 0xFFFFFF;
        quad.col[2] = alpha | 0xFFFFFF;
        quad.col[1] = alpha | 0xFFFFFF;
        quad.col[0] = alpha | 0xFFFFFF;
        /* 8 */
        if (fabs_asm(blast->angle[1]) > 1e-5f) {
            func_003C4840(&t2, &basis[0], blast->angle[1]);
            func_0038D850(&m[1], &basis[1], &t2);
            func_0038D850(&m[2], &basis[2], &t2);
        } else {
            m[1] = basis[1];
            m[2] = basis[2];
        }
        k = size * 1.5f;
        func_0038CE20(&m[0], &basis[0], k);
        func_0038CE20(&m[1], &m[1], k);
        func_0038CE20(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                func_0038D028(&quad.v[j], D_L01_001D7C50[j], m);
            }
        }
        func_003D2DA0(&quad, 0, 0);
        if (func_0038CB00(&blast->ray_frames) == 0) {
            func_003860A8(&t2.x, moby + 0x10);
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
                func_0038D890(&ax, &cam, &from_camera, 0.7853982f);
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
                func_0038CF68(&off, &from_camera, 2.0f);
                for (i = 0; i < 4; i++) {
                    func_0038CF68(&ax, &ax, w[i]);
                    func_0038CE90(&sd, &from_camera, &ax);
                    func_0038CF68(&sd, &sd, 0.01f);
                    vec_add_ba(&o, D_L01_001E2A40, &off);
                    vec_sub_ba(&o2, &o, moby + 0x10);
                    vec_add_ba(&quad.v[0], &o, &sd);
                    vec_sub_ab(&quad.v[1], &o, &sd);
                    vec_add_ab(&o, moby + 0x10, &ax);
                    vec_add_ba(&o, &o2, &o);
                    func_0038CE20(&sd, &sd, 5.0f);
                    vec_add_ab(&quad.v[2], &o, &sd);
                    vec_sub_ab(&quad.v[3], &o, &sd);
                    func_003D2DA0(&quad, 0, 0);
                    if (i < 3) {
                        func_0038D890(&ax, &ax, &from_camera, 1.5707964f);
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
            vec_sub_ba(&t2, moby + 0x10, D_L01_001E2A40);
            func_0038CF68(&dd, &t2, 0.1f);
            vec_add_ba(&o, D_L01_001E2A40, &dd);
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
            vec_sub_ba(&t2, moby + 0x10, D_L01_001E2A40);
            func_0038CF68(&t2, &t2, 0.3f);
            vec_add_ba(&B, D_L01_001E2A40, &t2);
            func_003D93B0(&quad, 0x36, 1, 0x80);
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
            func_0038CE90(&X, &t2, &C);
            func_0038CF68(&X, &X, s);
            func_0038CE90(&Y, &X, &t2);
            func_0038CF68(&Y, &Y, s);
            vec_add_ba(&Z, &B, &Y);
            vec_add_ba(&quad.v[0], &Z, &X);
            vec_sub_ab(&quad.v[1], &Z, &X);
            vec_sub_ba(&Z, &B, &Y);
            vec_add_ab(&quad.v[2], &Z, &X);
            vec_sub_ab(&quad.v[3], &Z, &X);
            func_003A9440(0x47, 0x31001);
            func_003D2DA0(&quad, 0, 0);
            func_003A9440(0x47, 0x33001);
            qzero(&P);
            for (k = 0; k < 4; k++) {
                vec_add_ba(&P, &P, &quad.v[k]);
            }
            func_0038CE20(&P, &P, 0.25f);
            for (j = 0; j < 4; j++) {
                vec_sub_ba(&D, &quad.v[j], &P);
                func_0038CE20(&D, &D, 0.8f);
                vec_add_ab(&D, &P, &D);
                func_00389478(&quad.v[j], &quad.uv[j][0], &quad.uv[j][1]);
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
            quad.u78 = func_00389598(-7);
            quad.u80 = 0xFF9000000260UL;
            quad.gif = 0x8000000054UL;
            quad.u70 = 0;
            func_003D2DA0(&quad, 0, 0);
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
} G_0034C300;

extern G_0034C300 D_L01_001E7580;
extern void func_003873C0(void);

/* Starts a 25-frame white flash of what is probably the level's fog: stores the timer and the
   blast's distance from the camera in pvars and writes the flashed values to the view settings. */
void func_L01_0034C300(u8 *pvars, f32 camera_distance) {
    *(s32 *)(pvars + 0x4C) = 0x19;
    *(f32 *)(pvars + 0x48) = camera_distance;
    D_L01_001E7580.f238 = 255.0f;
    D_L01_001E7580.f22C = camera_distance * 1024.0f * 0.4f;
    D_L01_001E7580.f23C = 100.0f;
    D_L01_001E7580.w228 = 0;
    D_L01_001E7580.w250 = 0xFF;
    D_L01_001E7580.w254 = 0xFF;
    D_L01_001E7580.w258 = 0xFF;
    func_003873C0();
}
/* localdecomp:end func_L01_0034C300 */

/* localdecomp:start func_L01_0034C378 */
extern u8 D_L01_001DF9E4;
extern u8 D_L01_001DF9E5;
extern u8 D_L01_001DF9E6;
extern f32 D_L01_001DF9E8;
extern f32 D_L01_001DF9EC;
extern f32 D_L01_001DF9F0;
extern f32 D_L01_001DF9F4;
/* While the blast's flash timer runs, blends the probable fog color and near and far values from
   the white flash back to the level's own (D_L01_001DF9E4 to D_L01_001DF9F4) and applies them. */
void func_L01_0034C378(u8 *pvars)
{
    extern void func_0038CAD0(s32 *);
    extern void func_003873C0(void);
    f32 t, r, g, b, a, x, y, z;
    if (*(s32 *)(pvars + 0x4C) > 0) {
        func_0038CAD0((s32 *)(pvars + 0x4C));
        t = (f32)*(s32 *)(pvars + 0x4C) / 25.0f;
        r = D_L01_001DF9E4;
        g = D_L01_001DF9E5;
        b = D_L01_001DF9E6;
        a = D_L01_001DF9E8;
        x = D_L01_001DF9EC;
        y = D_L01_001DF9F0;
        z = D_L01_001DF9F4;
        r += (255.0f - r) * t;
        g += (255.0f - g) * t;
        b += (255.0f - b) * t;
        a += (0.0f - a) * t;
        D_L01_001E7580.w250 = (s32)r;
        D_L01_001E7580.w254 = (s32)g;
        D_L01_001E7580.w258 = (s32)b;
        *(f32 *)&D_L01_001E7580.w228 = a;
        y += (255.0f - y) * t;
        z += (100.0f - z) * t;
        x += (*(f32 *)(pvars + 0x48) * 1024.0f * 0.4f - x) * t;
        D_L01_001E7580.f238 = y;
        D_L01_001E7580.f23C = z;
        D_L01_001E7580.f22C = x;
        func_003873C0();
    }
}
/* localdecomp:end func_L01_0034C378 */

/* localdecomp:start func_L01_0034C4E0 */
/* Does nothing. */
void func_L01_0034C4E0(void) {

}
/* localdecomp:end func_L01_0034C4E0 */

/* localdecomp:start func_L01_0034C4E8 */
extern vu0_q D_001A4BE0;
extern S_27F600 D_L01_0027F580[];
extern u8 *D_L01_001EEA80[];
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
void func_L01_0034C4E8(u8 *moby) {
    extern f32 func_0038DAB8(f32, f32);
    extern s32 func_0038CAD0(void *);
    extern s32 func_L01_0040E050(void *);
    extern s32 func_003D4D00(void *, s32, f32, void *, void *);
    extern f32 *func_00382348(void *);
    extern s32 func_0013D3E0(void);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern void func_00382760(void *, f32, f32, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_0034D078(void *, void *, void *, void *, void *, s32, s32, s32, void *, f32);
    extern void func_L01_0034C910(u8 *s);
    extern f32 func_0038D098(f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    extern void func_L01_0043B9E8(void *, s32, s32, s32);
    extern void func_L01_0034D2F0(void *);
    extern void func_L01_0034CF88(s32);
    extern void func_L01_00404A10(void *, void *);
    vu0_v4 first, second;
    vu0_v4 *pf;
    vu0_v4 *ps;
    s32 i = 0;
    *(vu0_q *)(moby + 0x10) = D_001A4BE0;
    do {
        s32 next = i + 1;
        if (D_L01_0027F580[i].x18 != 0) {
            Effect_0034C4E8 *slot = (Effect_0034C4E8 *)&D_L01_0027F580[i];
            s32 dead;
            slot->pulse_phase = func_0038DAB8(slot->pulse_phase, 0.25132742524147034f);
            dead = 0;
            if (*(s8 *)(slot->target + 0x20) < 0) dead = 1;
            if (*(s32 *)(slot->target + 0x98) == 0) dead = 1;
            if (func_0038CAD0(slot)) dead = 1;
            if (func_L01_0040E050(&slot->arc_timer)) {
                s32 n, j;
                slot->arc_timer = slot->arc_interval;
                n = func_003D4D00(slot->target + 0x10, 0, 8.0f, slot->target, 0);
                for (j = 0; j < n; j++) {
                    u8 *target = D_L01_001EEA80[j];
                    f32 *damage = func_00382348(target);
                    if ((*(u16 *)(target + 0x34) & 0x1000) && target != 0 && target[0x20] != 0xFE && target[0x20] != 0xFD && target[0x31] != 0 && !(*(u16 *)(target + 0x34) & 2) && (*(u8 **)(target + 0x24))[0x46] == 5 && *(s16 *)(target + 0xAA) != 0x1AE6 && damage && damage[0] > 0.0f) {
                        pf = &first;
                        qzero(&first);
                        func_L01_0034D078(moby, slot->target, target, pf, pf, 1, 10, 30, slot, slot->arc_damage);
                        func_L01_0034D078(moby, slot->target, target, pf, pf, 0, 10, 30, slot, 0.0f);
                        break;
                    }
                }
            }
            if (func_0013D3E0() % 11 == 0) {
                s32 life1, life2;
                ps = &second;
                func_00382760(&first, *(f32 *)(slot->target + 0xC) * 0.0009765f * func_003824E0(0.3f, 0.65f), func_00382538(), func_00382538());
                func_00382760(ps, *(f32 *)(slot->target + 0xC) * 0.0009765f * func_003824E0(0.3f, 0.65f), func_00382538(), func_00382538());
                life1 = func_00382498(5, 15);
                life2 = func_00382498(15, 30);
                func_L01_0034D078(moby, slot->target, slot->target, &first, ps, 0, life1, life2, slot, 0.0f);
            }
            if (dead) {
                func_L01_0034C910((u8 *)slot);
                slot->target = 0;
            } else if (slot->tint_delay == 0) {
                s32 color = func_0038DBD8(slot->base_color, slot->shock_color, (func_0038D098(slot->pulse_phase) + 1.0f) * 0.5f);
                func_L01_0043B9E8(slot->target, color & 255, (color >> 8) & 255, (color >> 16) & 255);
            } else slot->tint_delay--;
        }
        i = next;
    } while (i < 30);
    func_L01_0034D2F0(moby);
    func_L01_00404A10(func_L01_0034CF88, moby);
}
/* localdecomp:end func_L01_0034C4E8 */

/* localdecomp:start func_L01_0034C910 */
extern void func_L01_0043B9E8(void *, s32, s32, s32);

/* Gives a shock slot's target its original color back, and copies that color into the record
   behind its pvars when the moby has flag 0x20. */
void func_L01_0034C910(u8 *slot) {
    u8 *target;

    func_L01_0043B9E8(*(u8 **)(slot + 0x18), slot[4], slot[5], slot[6]);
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

extern S_27F600 D_L01_0027F580[];

/* Returns the index of the shock slot whose target is id (a moby address), or -1 if that moby is
   not being shocked. */
s32 func_L01_0034C990(s32 target) {
    s32 slot_index = -1;
    s32 i;

    for (i = 0; i < 30; i++) {
        if (D_L01_0027F580[i].x18 == target) {
            slot_index = i;
            break;
        }
    }
    return slot_index;
}
/* localdecomp:end func_L01_0034C990 */

/* localdecomp:start func_L01_0034C9F0 */
typedef struct { u8 active, level; u8 pad2[0x46]; s16 replacement; u8 pad4A[0x22]; f32 damage; u8 pad70[0x80]; } Weapon_0034C9F0;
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
} Shock_0034C9F0;
typedef struct {
    s128 position;
    u8 pad10[8];
    u8 kind, active;
    u16 class_id;
    u8 pad1C[4];
    s32 enabled;
    u8 pad24[12];
} Hit_0034C9F0;
extern Weapon_0034C9F0 D_L01_002C5600[];
extern u8 D_00142A60[];
extern u8 D_001425C0[];
extern s32 D_001A5E08[];
extern Row_0034C9F0 D_L01_00282220_0034C9F0[][204];
__asm__(".extern D_L01_001DD3D8, 4");
extern s32 D_L01_001DD3D8;

/* the item (through the D_001425C0 map) is owned and at the given level */
static __inline__ u8 atLevel_0034C9F0(s32 n, s32 level) {
    if (D_L01_002C5600[D_001425C0[n]].active) {
        if (D_L01_002C5600[D_001425C0[n]].level == level) return 1;
        return 0;
    }
    return 0;
}
/* the item (through the D_001425C0 map) is owned and at level 3 */
static __inline__ u8 isV3_0034C9F0(s32 n) {
    u8 v3;
    return v3 = D_L01_002C5600[D_001425C0[n]].active && D_L01_002C5600[D_001425C0[n]].level == 3;
}
/* Applies a gun's shock mod to a target: if the item has the mod and the target is a live enemy
   not already shocked, deals the first damage and takes a free slot for the arcs that follow,
   finishing the target at once if that damage kills it. Returns 0 when a slot was taken and 1
   otherwise. */
s32 func_L01_0034C9F0(u8 *target, s32 item, s32 gun) {
    extern f32 *func_00382348(u8 *);
    extern s32 func_L01_0034C990(s32);
    extern void func_003C6FB0(u8 *, s32 *, s32 *, s32 *);
    extern void func_L01_00446760(void *, s32, s32, f32, void *);
    extern void func_L01_00446978(u8 *, void *);
    f32 direction[4] __attribute__((aligned(16)));
    Hit_0034C9F0 hit;
    s32 result = 1;
    s32 bank1_level = 2; /* the first item level of the second table bank */
    s32 bank;
    s32 item_row = ((Weapon_0034C9F0 *)(item * 240 + (u8 *)D_L01_002C5600))->replacement;
    unsigned long flags;
    f32 *hit_points;
    s32 i;
    s32 r, g, b;
    s32 held;
    Shock_0034C9F0 *slot;
    if (item_row == 0) item_row = item;
    flags = D_00142A60[item_row];
    if (((flags >> 1) & 1) == 0) return 1;
    bank = 0;
    if (atLevel_0034C9F0(item_row, bank1_level) || isV3_0034C9F0(item_row)) bank = 1;
    if ((*(u8 **)(target + 0x24))[0x46] != 5) return 1;
    if ((*(u16 *)(target + 0x34) & 0x1000) == 0) return 1;
    if (*(s8 *)(target + 0x20) < 0) return 1;
    if (*(s32 *)(target + 0x98) == 0) return 1;
    {
        f32 *hp = func_00382348(target);
        if (hp == 0) return 1;
        if (*hp <= 0.0f) return 1;
    }
    if (func_L01_0034C990((s32)target) != -1) return 1;
    held = D_001A5E08[0];
    for (i = 0; i < 30; i++) {
        if (D_L01_0027F580[i].x18 == 0) {
            u8 *q;
            s32 got;
            slot = (Shock_0034C9F0 *)&D_L01_0027F580[i];
            slot->frames_left = D_L01_00282220_0034C9F0[bank][item].seconds * 50;
            slot->arc_damage = D_L01_00282220_0034C9F0[bank][item].arc_damage;
            if (held == 0x27) slot->arc_damage = ((Weapon_0034C9F0 *)(D_001425C0[0x27] * 240 + (u8 *)D_L01_002C5600))->damage * 0.25f;
            else if (held == 0x77) slot->arc_damage = ((Weapon_0034C9F0 *)(D_001425C0[0x77] * 240 + (u8 *)D_L01_002C5600))->damage * 0.25f;
            else if (held == 0x2F) slot->arc_damage = ((Weapon_0034C9F0 *)(D_001425C0[0x2F] * 240 + (u8 *)D_L01_002C5600))->damage * 0.25f;
            else if (held == 0x15) slot->arc_damage = ((Weapon_0034C9F0 *)(D_001425C0[0x15] * 240 + (u8 *)D_L01_002C5600))->damage * 0.25f;
            else if (held == 0x47) slot->arc_damage = ((Weapon_0034C9F0 *)(D_001425C0[0x47] * 240 + (u8 *)D_L01_002C5600))->damage * 0.25f;
            slot->arc_interval = (D_L01_00282220_0034C9F0[bank][item].interval * 5.0f + 2.0f) / 6.0f;
            slot->target = target;
            slot->gun = gun;
            slot->arc_timer = 0;
            hit_points = func_00382348(target);
            *hit_points -= D_L01_00282220_0034C9F0[bank][item].damage;
            got = 0;
            if (*(u16 *)(slot->target + 0x34) & 0x20) {
                q = *(u8 **)(*(u8 **)(slot->target + 0x68) + 0x10);
                if (q != 0 && *(s16 *)q != 0) {
                    r = q[4]; g = q[5]; b = q[6];
                    got = 1;
                }
            }
            if (!got) func_003C6FB0(slot->target, &r, &g, &b);
            slot->pulse_phase = 0.0f;
            slot->shock_color = 0xFF0000;
            slot->tint_delay = 1;
            slot->base_color = (b << 16) + (g << 8) + r;
            result = 0;
            if (*hit_points <= slot->pulse_phase && D_L01_001DD3D8 != 0) {
                s32 who;
                func_0038CE20(direction, (f32 *)(slot->target + 0xC0), -1.0f);
                func_0038CF68(&hit, &hit, 0.002f);
                who = slot->gun;
                *(s32 *)(D_L01_001DD3D8 + 0xB8) = who;
                func_L01_00446760(&hit, who, 0x410000, 0.001f, direction);
                hit.position = *(s128 *)direction;
                ((f32 *)&hit)[3] = 5627.9248046875f;
                hit.kind = 5;
                hit.enabled = 1;
                hit.active = 1;
                hit.class_id = *(u16 *)(slot->target + 0xAA);
                func_L01_00446978(slot->target, &hit);
                slot->target = 0;
            }
            break;
        }
    }
    return result;
}
/* localdecomp:end func_L01_0034C9F0 */

/* localdecomp:start func_L01_0034CE70 */
/* func_L01_0034CE70: first draft, adapted from the rac2 donor */
__asm__(".extern D_L01_001DD3D8, 4");
extern s32 D_L01_001DD3D8;
extern u8 *func_003C24B0(s32, s32);

/* Spawns the shock mod's controller moby (class 0x1136) and keeps it in D_L01_001DD3D8. Returns
   it, or 0 if none is free. */
void *func_L01_0034CE70(void) {
    u8 *moby = func_003C24B0(4406, 128);

    if (moby != 0) {
        s32 v = 0xFF;

        D_L01_001DD3D8 = (s32)moby;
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
} ShockRow_0034CEB8;

__asm__(".extern D_L01_001DD3D8, 4");
extern s32 D_L01_001DD3D8;
extern S_27F600 D_L01_0027F580[];
extern void *func_L01_0034CE70(void);
/* the per-item tables: bank 0, then bank 1 (the gun at V3 or V4) */
extern ShockRow_0034CEB8 D_L01_00282220[][204];

/* shock_mod_tables_init: at the level start, empties the shock slots and fills the shock
   mod's per-item tables in two banks; only the Miniturret Glove (0x15, 0xA2) has numbers. */
void func_L01_0034CEB8(void)
{
    s32 i;

    for (i = 29; i >= 0; i--) {
        D_L01_0027F580[i].x18 = 0;
    }
    D_L01_001DD3D8 = 0;
    /* its moby (class 0x1136), which D_L01_001DD3D8 keeps; called with a 0 it ignores */
    ((void *(*)(s32))func_L01_0034CE70)(0);
    for (i = 0; i < 204; i++) {
        D_L01_00282220[0][i].interval = 1.0f;
        D_L01_00282220[1][i].interval = 1.0f;
    }
    /* the Miniturret Glove: 1 at once, arcs of 2, for 3 s (bank 1: 2, 4, 3 s) */
    D_L01_00282220[0][0x15].damage = 1.0f;
    D_L01_00282220[0][0x15].arc_damage = 2.0f;
    D_L01_00282220[0][0x15].seconds = 3;
    D_L01_00282220[0][0xA2].damage = 1.0f;
    D_L01_00282220[0][0xA2].arc_damage = 2.0f;
    D_L01_00282220[0][0xA2].seconds = 3;
    D_L01_00282220[1][0x15].damage = 2.0f;
    D_L01_00282220[1][0x15].arc_damage = 4.0f;
    D_L01_00282220[1][0x15].seconds = 3;
    D_L01_00282220[1][0xA2].damage = 2.0f;
    D_L01_00282220[1][0xA2].arc_damage = 4.0f;
    D_L01_00282220[1][0xA2].seconds = 3;
}
/* localdecomp:end func_L01_0034CEB8 */

/* localdecomp:start func_L01_0034CF88 */
extern S_27F600 D_L01_0027F580[];
extern void func_003C5180(void *, f32 *, s32);
extern void func_0038CE20(f32 *, f32 *, f32);
extern void func_L01_0034D700(s32);
/* Draw callback of the shock mod: works out a point for each shocked target, which nothing then
   reads, and draws the controller's arcs. */
void func_L01_0034CF88(s32 shock_moby) {
    f32 point[4];
    Ent_0034C508 *slot;
    s32 i;
    f32 k1;
    f32 k2;
    slot = ((Ent_0034C508 *)&D_L01_0027F580);
    k1 = 0.000976499985f;
    k2 = 0.850000024f;
    for (i = 0; i < 30; i++, slot++) {
        if (slot->src != 0) {
            func_003C5180(slot->src->f10, point, 1);
            func_0038CE20(point, point, slot->src->fC * k1 * k2);
            point[0] += slot->src->f0 * k1;
            point[1] += slot->src->f4 * k1;
            point[2] += slot->src->f8 * k1;
        }
    }
    func_L01_0034D700(shock_moby);
}
/* localdecomp:end func_L01_0034CF88 */
