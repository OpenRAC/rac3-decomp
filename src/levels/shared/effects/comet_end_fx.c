#include "common.h"
#include "vu0.h"

typedef int s128_003985C0 __attribute__((mode(TI)));
typedef struct {
    u8 pad[112];
    f32 f112;
    u8 pad2[124];
} Ent_003985C0;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4;

/* localdecomp:start func_L01_00396B78 */
#include "vu0.h"
typedef int u128_00396B78 __attribute__((mode(TI)));
typedef struct { s32 v[2]; } Pair8_00396B78;
extern void func_003A52A0(s32, s32, void *);
extern void func_0038CF68_00396B78(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_00382538(void);
extern s32 func_0013D3E0(void);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_00472238(void *, void *, s32, s32, f32);
extern s32 func_L01_00472560(void *, void *, s32, f32, s32);
extern Pair8_00396B78 D_L01_001DE0C8_00396B78[];

/* The end of the agents' comet: plays sound 0, throws 24 sparks in a ring around the flight
   direction, spawns 24 more effects at pos with speeds rising from 0 to 1.5, and stores the unit
   direction at the start of the comet's pvars. */
void func_L01_00396B78(u8 *comet, s32 unused, void *pos, void *dir) {
    extern void func_0038CE20_00396B78(void *, void *, f32);
    extern void func_0038D890_00396B78(void *, void *, void *, f32);
    u8 *pvars = *(u8 **)(comet + 0x68);
    vu0_v4 ahead;
    vu0_v4 ring_origin;
    vu0_v4 unit_dir;
    vu0_v4 ring_side;
    Pair8_00396B78 spark_kinds;
    vu0_v4 spark_dir;
    s32 i;
    f32 angle;

    func_003A52A0(0, 0, comet);
    func_0038CF68_00396B78(&ahead, dir, 2.0f);
    vec_add_ab(&ahead, &ahead, pos);
    func_0038CE90(&ring_side, pos, &ahead);
    func_0038CF68_00396B78(&ring_origin, dir, 0.15f);
    vec_add_ba(&ring_origin, pos, &ring_origin);
    func_0038CF68_00396B78(&ring_side, &ring_side, 1.0f);
    func_0038CE20_00396B78(&unit_dir, dir, 0.0009765625f);
    func_0038CF68_00396B78(&unit_dir, &unit_dir, 1.0f);
    spark_kinds = D_L01_001DE0C8_00396B78[0];
    angle = func_00382538();
    for (i = 23; i >= 0; i--) {
        func_0038D890_00396B78(&spark_dir, &ring_side, dir, angle);
        func_L01_00472238(&ring_origin, &spark_dir, spark_kinds.v[func_0013D3E0() % 2], 17, 0.050000004f);
        angle = func_0038DAB8(angle, 0.27318197f);
    }
    for (i = 0; i < 24; i++) {
        f32 t = (f32)i / 23.0f * 1.5f;
        func_L01_00472560(pos, &unit_dir, spark_kinds.v[func_0013D3E0() % 2], t, func_00382498(25, 42));
    }
    *(u128_00396B78 *)pvars = *(u128_00396B78 *)&unit_dir;
}
/* localdecomp:end func_L01_00396B78 */

LINKER_REMNANT("asm/levels", func_L01_00396DE8);

/* localdecomp:start func_L01_00396E08 */
typedef struct {
    u8 pad0[0x10];
    Vec4 trail_points;
    u8 pad20[0x40 - 0x20];
    Vec4 facing;
    u8 pad50[0x5C - 0x50];
    s32 timer;
    u8 pad60[0x6C - 0x60];
    s32 disabled;
} Data_00396E08;
typedef struct {
    u8 pad0[0x10];
    Vec4 position;
    u8 state;
    u8 pad21[0x2C - 0x21];
    f32 scale;
    u8 pad30[0x68 - 0x30];
    Data_00396E08 *data;
} Object_00396E08;
extern void func_L01_003973F8(Vec4 *, Vec4 *, f32, u32, s32, f32, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_00382538(void);
extern void func_L01_003970C8_00396E08(Vec4 *, u32, f32, s32, s32, s32, f32, f32);
extern void func_L01_00397278_00396E08(Vec4 *, u32, s32, f32, f32, s32, s32, Vec4 *);
/* Draw callback for an agents' comet. In state 1 (flying) it draws the trail ribbon through the
   stored points and a glow at the comet; in state 2 (landed) it counts a timer down and draws
   the fading trail and two glow quads facing along the stored direction. */
void func_L01_00396E08(Object_00396E08 *object) {
    Data_00396E08 *data = object->data;
    Vec4 position;
    f32 zero;
    switch (object->state) {
    case 1:
        position = object->position;
        func_L01_003973F8(&position, &data->trail_points, 0.0f, 0x103080, 3, 1.0f, 0.25f);
        func_L01_003970C8_00396E08(&object->position, 0x103080, object->scale * 80.0f, func_00382498(79, 111), 11, 2, func_00382538(), -1.0f);
        break;
    case 2:
        data->timer--;
        if (data->timer <= 0) data->timer = 0;
        position = object->position;
        zero = 0.0f;
        func_L01_003973F8(&position, &data->trail_points, zero, 0x103080, 3, 0.85f, 0.25f);
        if (data->disabled == 0) {
            f32 scale = object->scale;
            f32 factor = 45.0f;
            func_L01_00397278_00396E08(&object->position, 0x103080, data->timer, scale * factor, zero, 11, 2, &data->facing);
            func_L01_00397278_00396E08(&object->position, 0x3F3F3F, data->timer, object->scale * factor * 0.75f, zero, 11, 2, &data->facing);
        }
        break;
    }
}
/* localdecomp:end func_L01_00396E08 */

/* localdecomp:start func_L01_00396FD8 */
/* Fills a textured quad record with its defaults: corners of a 2 by 2 square in the y-z plane,
   texture coordinates covering the whole texture, and the default GS register values. */
void func_L01_00396FD8(u8 *quad)
{
    *(unsigned long *)(quad + 128) = 0xFF9000000260;
    *(unsigned long *)(quad + 112) = 0;
    *(f32 *)(quad + 80) = 0.0f;
    *(f32 *)(quad + 84) = 0.0f;
    *(f32 *)(quad + 88) = 1.0f;
    *(f32 *)(quad + 92) = 0.0f;
    *(f32 *)(quad + 96) = 0.0f;
    *(f32 *)(quad + 100) = 1.0f;
    *(f32 *)(quad + 104) = 1.0f;
    *(f32 *)(quad + 108) = 1.0f;
    *(f32 *)(quad + 8) = -1.0f;
    *(f32 *)(quad + 24) = 1.0f;
    *(f32 *)(quad + 40) = -1.0f;
    *(f32 *)(quad + 56) = 1.0f;
    *(f32 *)(quad + 4) = -1.0f;
    *(f32 *)(quad + 36) = 1.0f;
    *(f32 *)(quad + 52) = 1.0f;
    *(f32 *)(quad + 0) = 0.0f;
    *(f32 *)(quad + 16) = 0.0f;
    *(f32 *)(quad + 32) = 0.0f;
    *(f32 *)(quad + 48) = 0.0f;
    *(f32 *)(quad + 12) = 1.0f;
    *(f32 *)(quad + 28) = 1.0f;
    *(f32 *)(quad + 20) = -1.0f;
    *(f32 *)(quad + 44) = 1.0f;
    *(f32 *)(quad + 60) = 1.0f;
}
/* localdecomp:end func_L01_00396FD8 */

/* localdecomp:start func_L01_00397060 */
extern void func_0038CE20(f32 *, f32 *, f32);
/* Scales the four corner vectors of a quad by s. */
void func_L01_00397060(f32 *corners, f32 scale) {
    func_0038CE20(corners, corners, scale);
    func_0038CE20(corners + 4, corners + 4, scale);
    func_0038CE20(corners + 8, corners + 8, scale);
    func_0038CE20(corners + 12, corners + 12, scale);
}
/* localdecomp:end func_L01_00397060 */

/* localdecomp:start func_L01_003970C8 */
typedef struct { f32 x, y, z; } V3_003970C8;
typedef struct {
    f32 verts[4][4];
    u32 color[4];
    f32 uv[8];
    unsigned long f70;
    unsigned long tex;
    unsigned long reg80;
    unsigned long prim;
} Quad_003970C8;
extern f32 D_L01_001E2880[];
extern void func_L01_00396FD8_003970C8(u8 *p);
extern void func_L01_00397060_003970C8(f32 *m, f32 s);
extern unsigned long func_00389598(int tex);
extern f32 func_0038D160(f32 a, f32 b);
extern f32 func_0038CF38(void *, void *);
extern void func_0038D328(f32 *mat, f32 *rot);
extern void func_0038CF68_003970C8(f32 *dst, f32 *src, f32 s);
extern void func_003D2DA0_003970C8(Quad_003970C8 *quad, f32 *mat, int a);
/* Draws one textured glow quad at origin, turned to face the camera and optionally rolled.
   offset moves it from origin toward the camera; color is 24-bit and alpha is added as the top
   byte. */
void func_L01_003970C8(V3_003970C8 *origin, u32 color, u32 alpha, int texture, int flags, f32 scale, f32 roll, f32 offset)
{
    Quad_003970C8 quad;
    f32 matrix[16];
    f32 angles[4];
    vu0_v4 toward_camera;
    u32 rgba;
    f32 *camera;

    func_L01_00396FD8_003970C8((u8 *)&quad);
    quad.tex = func_00389598(texture);
    camera = D_L01_001E2880;
    rgba = color + (alpha << 24);
    quad.prim = ((long)flags << 2) | 0x8000000040;
    quad.reg80 = 0xFF9000000260;
    quad.color[3] = rgba;
    quad.color[2] = rgba;
    quad.color[1] = rgba;
    quad.color[0] = rgba;
    quad.f70 = 0;
    angles[3] = 0.0f;
    angles[2] = func_0038D160(camera[0x50] - origin->x, camera[0x51] - origin->y);
    angles[1] = -func_0038D160(func_0038CF38(origin, &camera[0x50]), camera[0x52] - origin->z);
    angles[0] = roll;
    func_0038D328(matrix, angles);
    vec_sub_ba(&toward_camera, &camera[0x50], (f32 *)origin);
    func_0038CF68_003970C8((f32 *)&toward_camera, (f32 *)&toward_camera, offset);
    matrix[12] = origin->x + toward_camera.x;
    matrix[13] = origin->y + toward_camera.y;
    matrix[14] = origin->z + toward_camera.z;
    matrix[15] = 1.0f;
    func_L01_00397060_003970C8((f32 *)&quad, scale);
    func_003D2DA0_003970C8(&quad, matrix, 0);
}
/* localdecomp:end func_L01_003970C8 */

/* localdecomp:start func_L01_00397278 */
typedef struct { f32 x, y, z; } V3_00397278;
typedef struct {
    f32 verts[4][4];
    u32 color[4];
    f32 uv[8];
    unsigned long f70;
    unsigned long tex;
    unsigned long reg80;
    unsigned long prim;
} Quad_00397278;
extern void func_L01_00396FD8_00397278(u8 *p);
extern void func_L01_00397060_00397278(f32 *m, f32 s);
extern unsigned long func_00389598(int tex);
extern f32 func_0038D160(f32 a, f32 b);
extern f32 func_0038CED8(f32 *v);
extern void func_0038D328(f32 *mat, f32 *rot);
extern void func_0038CF68_00397278(f32 *dst, f32 *src, f32 s);
extern void func_003D2DA0(Quad_00397278 *quad, f32 *mat, int a);
/* agent_comet_glow_draw: one added quad of the comet's glow, facing along dir */
void func_L01_00397278(V3_00397278 *origin, u32 color, u32 alpha, int texture, int flags, f32 *dir, f32 scale, f32 roll)
{
    Quad_00397278 quad;
    f32 matrix[16];
    f32 angles[4];
    V3_00397278 ahead;
    u32 rgba;

    func_L01_00396FD8_00397278((u8 *)&quad);
    quad.tex = func_00389598(texture);
    rgba = color + (alpha << 24);
    quad.prim = ((long)flags << 2) | 0x8000000040;
    quad.color[3] = rgba;
    quad.color[2] = rgba;
    quad.color[1] = rgba;
    quad.color[0] = rgba;
    quad.reg80 = 0xFF9000000260;
    quad.f70 = 0;
    angles[3] = 0.0f;
    angles[2] = func_0038D160(dir[0], dir[1]);
    angles[1] = -func_0038D160(func_0038CED8(dir), dir[2]);
    angles[0] = roll;
    func_0038D328(matrix, angles);
    /* 0.025: how far the glow sits ahead along dir */
    func_0038CF68_00397278((f32 *)&ahead, dir, 0.025f);
    matrix[12] = origin->x + ahead.x;
    matrix[15] = 1.0f;
    matrix[13] = origin->y + ahead.y;
    matrix[14] = origin->z + ahead.z;
    func_L01_00397060_00397278((f32 *)&quad, scale);
    func_003D2DA0(&quad, matrix, 0);
}
/* localdecomp:end func_L01_00397278 */

/* localdecomp:start func_L01_003973F8 */
#include "vu0.h"
typedef union { vu0_q q; f32 f[4]; } V_310DB8;
typedef struct {
    V_310DB8 pos[4];
    u32 color[4];
    f32 uv[4][2];
    u8 tail[0x20];
} Poly_310DB8;
extern vu0_v4 D_L01_001E29C0;
/* Draws a tapering two-layer ribbon from start through count points: a narrow strip and a wider,
   fainter one of texture 43. Each segment is 0.7 times as wide as the one before, phase and step
   set the texture's u coordinate, and the texture is flipped across the ribbon on half of the
   calls. */
void func_L01_003973F8(Vec4 *start_,Vec4 *points_,f32 u_offset,u32 color,s32 count,f32 width,f32 u_step)
{
    V_310DB8 *start=(V_310DB8 *)start_;
    V_310DB8 *points=(V_310DB8 *)points_;
    extern void func_003D93B0(void *,s32,s32,s32);
    extern s32 func_0013D3E0(void);
    extern void func_0038CF68(void *,void *,f32);
    extern void func_0038CE90(void *,void *,void *);
    extern void func_0038CE20(f32 *,f32 *,f32);
    extern void func_0038D028(void *,void *,void *);
    extern void func_003D2DA0_003973F8(void *,s32,s32);
    V_310DB8 origin;
    Poly_310DB8 outer,inner;
    V_310DB8 basis[4];
    V_310DB8 edge,wide_edge;
    s32 i,next;
    s32 bytes;
    f32 u,v,u2,v2;
    origin.q=start->q;
    start=&origin;
    func_003D93B0(&outer,43,1,128);
    func_003D93B0(&inner,43,1,128);
    wide_edge.q=edge.q=0;
    width*=0.25f;
    outer.color[0]=outer.color[1]=color;
    inner.color[0]=inner.color[1]=color;
    outer.color[2]=outer.color[3]=color;
    inner.color[2]=inner.color[3]=color;
    edge.f[3]=1.0f;
    wide_edge.f[3]=1.0f;
    edge.f[2]=width;
    wide_edge.f[2]=width+width;
    if ((func_0013D3E0()&1)==0) {
        outer.uv[0][0]=u_offset+0.0f;
        outer.uv[0][1]=0.0f;
        outer.uv[1][0]=u_offset+0.0f;
        outer.uv[1][1]=1.0f;
        outer.uv[2][0]=u_step+u_offset;
        outer.uv[2][1]=0.0f;
        outer.uv[3][0]=u_step+u_offset;
        outer.uv[3][1]=1.0f;
        inner.uv[0][0]=u_offset+0.0f;
        inner.uv[0][1]=0.0f;
        inner.uv[1][0]=u_offset+0.0f;
        inner.uv[1][1]=1.0f;
        inner.uv[2][0]=u_step+u_offset;
        inner.uv[2][1]=0.0f;
        inner.uv[3][0]=u_step+u_offset;
        inner.uv[3][1]=1.0f;
    } else {
        outer.uv[0][0]=u_offset+0.0f;
        outer.uv[0][1]=1.0f;
        outer.uv[1][0]=u_offset+0.0f;
        outer.uv[1][1]=0.0f;
        outer.uv[2][0]=u_step+u_offset;
        outer.uv[2][1]=1.0f;
        outer.uv[3][0]=u_step+u_offset;
        outer.uv[3][1]=0.0f;
        inner.uv[0][0]=u_offset+0.0f;
        inner.uv[0][1]=1.0f;
        inner.uv[1][0]=u_offset+0.0f;
        inner.uv[1][1]=0.0f;
        inner.uv[2][0]=u_step+u_offset;
        inner.uv[2][1]=1.0f;
        inner.uv[3][0]=u_step+u_offset;
        inner.uv[3][1]=0.0f;
    }
    vec_sub_ba(&basis[0],points,start);
    func_0038CF68(&basis[0],&basis[0],1.0f);
    vec_sub_ba(&basis[1],&D_L01_001E29C0,start);
    func_0038CE90(&basis[2],&basis[1],&basis[0]);
    i=0;
    bytes=count<<4;
    func_0038CF68(&basis[2],&basis[2],1.0f);
    func_0038CE90(&basis[1],&basis[0],&basis[2]);
    basis[3].q=start->q;
    outer.pos[0].q=edge.q;
    inner.pos[0].q=wide_edge.q;
    func_0038CE20(outer.pos[1].f,outer.pos[0].f,-1.0f);
    func_0038CE20(inner.pos[1].f,inner.pos[0].f,-1.0f);
    func_0038D028(&outer.pos[0],&outer.pos[0],basis);
    func_0038D028(&outer.pos[1],&outer.pos[1],basis);
    func_0038D028(&inner.pos[0],&inner.pos[0],basis);
    func_0038D028(&inner.pos[1],&inner.pos[1],basis);
    while (i<count-1) {
        next=i+1;
        vec_sub_ab(&basis[0],points+i+1,points+i);
        func_0038CF68(&basis[0],&basis[0],1.0f);
        vec_sub_ab(&basis[1],&D_L01_001E29C0,points+i);
        func_0038CE90(&basis[2],&basis[1],&basis[0]);
        func_0038CF68(&basis[2],&basis[2],1.0f);
        func_0038CE90(&basis[1],&basis[0],&basis[2]);
        edge.f[2]*=0.7f;
        basis[3].q=points[i].q;
        wide_edge.f[2]=edge.f[2]+edge.f[2];
        outer.pos[2].q=edge.q;
        inner.pos[2].q=wide_edge.q;
        func_0038CE20(outer.pos[3].f,outer.pos[2].f,-1.0f);
        func_0038CE20(inner.pos[3].f,inner.pos[2].f,-1.0f);
        func_0038D028(&outer.pos[2],&outer.pos[2],basis);
        func_0038D028(&outer.pos[3],&outer.pos[3],basis);
        func_0038D028(&inner.pos[2],&inner.pos[2],basis);
        func_0038D028(&inner.pos[3],&inner.pos[3],basis);
        u=u_step*(f32)next; v=u+u_step;
        if (u>=1.0f) {u-=1.0f;v-=1.0f;}
                outer.uv[0][0]=u+u_offset;outer.uv[1][0]=u+u_offset;
        outer.uv[2][0]=v+u_offset;outer.uv[3][0]=v+u_offset;
        inner.uv[0][0]=u+u_offset;inner.uv[1][0]=u+u_offset;
        inner.uv[2][0]=v+u_offset;inner.uv[3][0]=v+u_offset;
        func_003D2DA0_003973F8(&outer,0,0);
        func_003D2DA0_003973F8(&inner,0,0);
        if (i!=0) {
            outer.color[0]=outer.color[1]=color|0x7F000000;
            inner.color[0]=inner.color[1]=color|0x3F000000;
        }
        i=next;
        outer.pos[0].q=outer.pos[2].q;
        outer.pos[1].q=outer.pos[3].q;
        inner.pos[0].q=inner.pos[2].q;
        inner.pos[1].q=inner.pos[3].q;
        outer.color[2]=outer.color[3]=color|0x7F000000;
        inner.color[2]=inner.color[3]=color|0x3F000000;
    }
    basis[3].q=((V_310DB8 *)(bytes+(s32)points))[-1].q;
    edge.f[2]*=0.7f;
    wide_edge.f[2]=edge.f[2]+edge.f[2];
    inner.pos[2].q=wide_edge.q;
    outer.pos[2].q=edge.q;
    func_0038CE20(outer.pos[3].f,outer.pos[2].f,-1.0f);
    func_0038CE20(inner.pos[3].f,inner.pos[2].f,-1.0f);
    func_0038D028(&outer.pos[2],&outer.pos[2],basis);
    func_0038D028(&outer.pos[3],&outer.pos[3],basis);
    func_0038D028(&inner.pos[2],&inner.pos[2],basis);
    func_0038D028(&inner.pos[3],&inner.pos[3],basis);
    u2=u_step*(f32)(i+1);v2=u2+u_step;
    outer.color[2]=outer.color[3]=color;
    inner.color[2]=inner.color[3]=color;
    if (u2>=1.0f) {u2-=1.0f;v2-=1.0f;}
    outer.uv[0][0]=u2+u_offset;outer.uv[1][0]=u2+u_offset;
    outer.uv[2][0]=v2+u_offset;outer.uv[3][0]=v2+u_offset;
    inner.uv[0][0]=u2+u_offset;inner.uv[1][0]=u2+u_offset;
    inner.uv[2][0]=v2+u_offset;inner.uv[3][0]=v2+u_offset;
    func_003D2DA0_003973F8(&outer,0,0);
    func_003D2DA0_003973F8(&inner,0,0);
}
/* localdecomp:end func_L01_003973F8 */

/* localdecomp:start func_L01_00397A28 */
typedef struct {
    f32 aim[3];         /* 0x00 */
    void *owner;        /* 0x0C */
    void *target;       /* 0x10 */
    u8 pad14[4];
    f32 speed;          /* 0x18 */
    u8 pad1C[4];
    f32 f20;            /* 0x20 */
    s16 timer;          /* 0x24 */
    u8 armed;           /* 0x26 */
    u8 frames;          /* 0x27 */
    f32 f28;            /* 0x28 */
    s32 trail;          /* 0x2C */
    vu0_v4 dir;         /* 0x30 */
    u8 pad40[0x10];
    s32 sound;          /* 0x50 */
} Vars_00397A28;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;         /* 0x10 */
    u8 state;           /* 0x20 */
    u8 pad21[0xB];
    f32 scale;          /* 0x2C */
    u8 b30;             /* 0x30 */
    u8 b31;             /* 0x31 */
    s16 h32;            /* 0x32 */
    u16 flags;          /* 0x34 */
    u8 pad36[0x32];
    Vars_00397A28 *vars; /* 0x68 */
    u8 pad6C[0x50];
    u8 bBC;             /* 0xBC */
    u8 padBD[3];
    vu0_v4 mat[3];      /* 0xC0 */
} Moby_00397A28;

typedef struct {
    u8 pad0[0x16B0];
    s32 f16B0;          /* 0x16B0 */
    u8 pad16B4[0x25C0 - 0x16B4];
    Moby_00397A28 *moby; /* 0x25C0 */
    u8 pad25C4[0x2874 - 0x25C4];
    s16 f2874;          /* 0x2874 */
} Hero_00397A28;

typedef struct {
    u8 b0;
    u8 level;           /* 0x01 */
    u8 pad2[0x4A];
    f32 f4C;            /* 0x4C */
    u8 pad50[0xA0];
} Row_00397A28;

extern s32 D_L01_001DE0D0;
__asm__(".extern D_L01_001DE0D0, 4");
extern u8 D_001425C0_00397A28[];
extern Row_00397A28 D_L01_002C5600_00397A28[];
extern Hero_00397A28 D_001A4BE0_00397A28;
extern u8 D_001A52D0[];
extern s32 D_L01_001D673C;
extern vu0_q D_L01_001EAA20;
extern u8 D_L01_002A19F0[];
extern u8 D_L01_001E0140[8];
extern void func_0038CF68_00396B78(void *, void *, f32);

/* Spawns an Annihilator missile (class 0x1894) at position and returns it, or 0. Depending on
   the hero's state it is oriented by the owner's matrix, toward end when there is a target, or
   along the camera; takes its speed from the weapon row, marks the target's damage record, and
   starts its sound. If the way from the owner to the start point is blocked it is placed at the
   hit and marked to explode. */
Moby_00397A28 *func_L01_00397A28(Moby_00397A28 *owner, vu0_v4 *position, Moby_00397A28 *target, s32 unused, vu0_v4 *end) {
    extern Moby_00397A28 *func_003C24B0(s32, s32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_L01_004CAC78(void *, void *, f32, f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_00382538(void);
    extern void func_003C5180(void *, void *, s32);
    extern f32 func_0038CE68(void *, void *);
    extern u8 *func_00382348(void *);
    extern s32 func_003D3CB0(Vec4 *, s32 *, s32, s32, s32);
    extern void func_L01_00399D78(u8 *, u8 *);
    extern void func_003C7C38(void *);
    extern void func_L01_0044BE50(void *, void *, s32);
    extern s32 func_L01_004C85C8(void *, s32, f32, f32, f32);
    vu0_v4 destination;
    vu0_v4 normal;
    vu0_v4 projection;
    Moby_00397A28 *missile = func_003C24B0(0x1894, 0x80);
    Vars_00397A28 *vars;
    vu0_v4 *right;
    vu0_v4 *forward;
    vu0_v4 *direction;
    f32 speed;

    if (missile != 0) {
        missile->b30 = 0xFF;
        missile->b31 = 1;
        missile->state = 0;
        missile->h32 = 0xFF;
        missile->flags |= 0x100;
        vars = missile->vars;
        if ((u32)D_L01_001DE0D0 >= 9) {
            D_L01_001DE0D0 = 0;
        }
        vars->trail = D_L01_001DE0D0;
        D_L01_001DE0D0 = (D_L01_001DE0D0 + 1) % 8;
        speed = (D_L01_002C5600_00397A28 + D_001425C0_00397A28[0x3F])->f4C * 0.020000001f;
        *(vu0_q *)&missile->pos = *(vu0_q *)position;
        *(vu0_q *)&destination = *(vu0_q *)end;
        if (D_001A4BE0_00397A28.f2874 != 0 && D_001A4BE0_00397A28.f16B0 != 2) {
            func_0038CF68_00396B78(&missile->mat[0], &owner->mat[1], -1.0f);
            func_0038CE20((f32 *)&missile->mat[1], (f32 *)&owner->mat[0], -1.0f);
            *(vu0_q *)&missile->mat[2] = *(vu0_q *)&owner->mat[2];
        } else if (target != 0) {
            vec_sub_ab(&missile->mat[0], &destination, &missile->pos);
            func_0038CF68_00396B78(&missile->mat[0], &missile->mat[0], 1.0f);
            func_0038CE90(&missile->mat[1], &missile->mat[0], &D_001A4BE0_00397A28.moby->mat[2]);
            func_0038CF68_00396B78(&missile->mat[1], &missile->mat[1], 1.0f);
            func_0038CE90(&missile->mat[2], &missile->mat[1], &missile->mat[0]);
        } else {
            u8 *camera = D_001A52D0;
            *(vu0_q *)&missile->mat[0] = *(vu0_q *)camera;
            if (*(s32 *)(camera + 0xFC0) != 0) {
                func_L01_004CAC78(&missile->mat[0], position, 1.0f, 75.0f, 1.3962634f);
            }
            func_0038CE90(&missile->mat[1], &missile->mat[0], camera - 0x10);
            func_0038CF68_00396B78(&missile->mat[1], &missile->mat[1], 1.0f);
            func_0038CE90(&missile->mat[2], &missile->mat[1], &missile->mat[0]);
        }
        missile->mat[0].w = missile->mat[1].w = missile->mat[2].w = 0.0f;
        direction = &vars->dir;
        vars->owner = owner;
        vars->f20 = func_L01_00443A18(6.0f, 10.0f);
        vars->speed = speed;
        vars->f28 = func_00382538();
        vars->armed = 0;
        vars->frames = 1;
        vars->target = target;
        *(vu0_q *)direction = *(vu0_q *)&missile->mat[0];
        if (D_L01_001D673C != 0) {
            f32 d;
            func_003C5180(&missile->pos, &normal, 1);
            d = func_0038CE68(&normal, direction);
            func_0038CE20((f32 *)&projection, (f32 *)&normal, d);
            vec_sub_ab(direction, direction, &projection);
        }
        if (target != 0) {
            u8 *target_record = func_00382348(target);
            if (target_record != 0) {
                *(u16 *)(target_record + 0x1E) |= 0x80;
                if (target_record[0xB] != 0) {
                    vars->armed = 0;
                }
            }
        }
        vars->timer = (s32)(75.0f / speed);
        *(vu0_q *)&normal = *(vu0_q *)&owner->pos;
        normal.z = position->z;
        if (func_003D3CB0((Vec4 *)&normal, (s32 *)position, 0, (s32)D_001A4BE0_00397A28.moby, 0)) {
            missile->bBC = 1;
            *(vu0_q *)&missile->pos = D_L01_001EAA20;
        }
        func_L01_00399D78((u8 *)missile, D_L01_002A19F0 + (vars->trail << 6));
        func_003C7C38(missile);
        func_L01_0044BE50(missile, D_L01_001E0140, 31);
        if ((D_L01_002C5600_00397A28 + D_001425C0_00397A28[0x3F])->level >= 4) {
            missile->scale *= 4.0f;
        } else {
            missile->scale *= 2.5f;
        }
        vars->sound = func_L01_004C85C8(missile, 0, 1.0f, 1.0f, 1.0f);
    }
    return missile;
}
/* localdecomp:end func_L01_00397A28 */

/* localdecomp:start func_L01_00397E98 */
typedef struct {
    f32 target[3];
    s32 owner;
    u8 *moby;
    u8 pad14[4];
    f32 speed;
    u8 pad1C[8];
    s16 timer;
    u8 armed;
    u8 frames;
    u8 pad28[4];
    s32 trail;
    vu0_v4 dir;
    u8 pad40[0x10];
    s32 sound;
} Vars_00397E98;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x47];
    Vars_00397E98 *vars;
    u8 pad6C[0x3E];
    s16 oclass;
    u8 padAC[0xC];
    s32 bB8;
    u8 kind;
    u8 padBD[3];
    vu0_v4 mat[3];
} Moby_00397E98;
typedef struct {
    vu0_v4 vel;
    Moby_00397E98 *moby;
    u32 flags;
    u8 b18;
    u8 b19;
    u16 oclass;
    f32 f1C;
    s32 i20;
} Hit_00397E98;
typedef struct {
    u8 pad0[0x18];
    Moby_00397E98 *object;
    s32 count;
    vu0_v4 hit;
    u8 pad30[0x10];
    vu0_v4 normal;
} Coll_00397E98;
typedef struct {
    u8 b0;
    u8 level;
    u8 pad2[0x6A];
    f32 f6C;
    u8 pad70[0x80];
} Row_00397E98;
extern Coll_00397E98 D_L01_001EAA00;
extern s32 D_L01_001D673C;
extern Moby_00397E98 *D_001A71A0[];
extern s32 D_001A6290[];
extern u8 D_L01_002A19F0[];
extern u8 D_001425C0_00397E98[];
extern Ent_003985C0 D_L01_002C5600[];
extern Row_00397E98 D_L01_002C5600_00397E98[];
extern u8 D_L01_001E2A40[];
typedef struct { f32 x, y, z, w; u8 pad[0x450]; } Pl_00397E98;
extern Pl_00397E98 D_L01_001E2A40_00397E98[];
extern s32 D_001D52F0;
extern u8 *D_L01_00221098_00397E98[];
extern vu0_v4 D_L01_001E29C0;
extern u8 D_L01_001D66B0[8];
extern u8 D_L01_001E0140[8];
extern u8 D_001A4C60[];
extern void func_003C5180(void *, void *, s32);
extern void func_L01_004471A8(void *, f32);
extern s32 func_L01_004CB2D8(void);
extern void func_L01_004CAB30(void *, void *);
extern f32 *func_00382348_00397E98(void *);
extern void func_0038CE20(f32 *, f32 *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_0038CF68_00397E98(void *, void *, f32);
extern void func_003C4840(void *, void *, f32);
extern void func_0038D850(void *, void *, void *);
extern f32 func_0038CF00(void *, void *);
extern s32 func_003D3CB0_00397E98(void *, void *, s32, void *, void *);
extern void func_L01_004C8688(s32, void *, s32);
extern void func_L01_00399D78(u8 *a0, u8 *a1);
extern void func_L01_00404A10_00397E98(void *, void *);
extern void func_L01_00399DE8(u8 *a0);
extern void func_L01_00399B18();
extern void func_L01_00446978(void *, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_00344A88(void *, void *, u8, u8, u8, u8, u16, f32, f32, f32, f32, void *, s32, s32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_003298C8(void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
extern u8 *func_L01_004713C8_00397E98(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern s32 func_00382468(s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_003C3D30(void *, s32, s32, f32);
extern void func_L01_004C7D98(void *, void *);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void func_L01_00470C78(void *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);
extern void func_0038D000(void *, void *, void *);
extern u8 *func_L01_0031E788(u8 *, float *, s32, s32, s32);
extern void func_L01_00399A50();
extern void func_L01_0044BEC8(void *, void *);
extern void func_L01_004C8668(s32);
extern void func_003C2880(void *);
extern s32 func_0038CB00(void *);
extern f32 func_0038CF38(void *, void *);

/* Per-frame update of an Annihilator missile: turns it toward its target, moves it, records its
   trail, line-tests the step and, on a hit, explodes it according to the weapon's upgrade level
   (level 4 and up also scatters small missiles and debris). It is removed without a blast when
   it leaves the map or is flagged 3, and when its timer runs out or it is too far from the hero. */
void func_L01_00397E98(Moby_00397E98 *missile) {
    Vars_00397E98 *vars;
    Moby_00397E98 *target;
    vu0_v4 previous_position;
    vu0_v4 up;
    vu0_v4 target_point;
    vu0_v4 velocity;
    vu0_v4 to_aim;
    vu0_v4 to_me;
    vu0_v4 axis;
    vu0_v4 side;
    vu0_v4 rot;
    Hit_00397E98 damage;
    vu0_v4 v150;
    vu0_v4 v160;
    vu0_v4 ground_basis[3];
    vu0_v4 at;
    vu0_v4 bomblet_velocity;
    Moby_00397E98 *owner;
    s32 struck_target;
    s32 upgrade_level;
    vu0_v4 *trail_points;
    f32 *target_record;
    f32 len_aim, len_me, a, t;
    s32 i;
    s32 j, k;
    u8 *p;
    s32 n;
    f32 camera_heading;

    vars = missile->vars;
    target = vars->moby;
    *(vu0_q *)&previous_position = *(vu0_q *)&missile->pos;
    owner = 0;
    func_003C5180(&missile->pos, &up, 1);
    func_L01_004471A8(missile, 0.75f);
    if (func_L01_004CB2D8() != 0) {
        func_L01_004CAB30(&missile->pos, &missile->pos);
    }
    if (target != 0) {
        target_record = func_00382348_00397E98(target);
        if (target->state == 0xFE) {
            goto lost;
        } else if (target->state == 0xFD) {
            goto lost;
        } else if (target_record != 0 && target_record[0] <= 0.0f) {
        lost:
            vars->moby = 0;
            target = 0;
        } else {
            *(vu0_q *)&target_point = *(vu0_q *)&target->pos;
            if (target_record != 0) {
                func_0038CE20((f32 *)&velocity, (f32 *)&target->mat[2], target_record[4]);
                vec_add_ab(&target_point, &target_point, &velocity);
            }
        }
    }
    struck_target = 0;
    if (target != 0 && vars->timer < 0x128 && (s8)target->state >= 0 && vars->armed != 0) {
        velocity.x = vars->target[0];
        velocity.y = vars->target[1];
        velocity.z = vars->target[2];
        velocity.w = 0.0f;
        vec_sub_ba(&to_aim, &target_point, &velocity);
        len_aim = func_0038CEA8(&to_aim);
        vec_sub_ba(&to_me, &missile->pos, &target_point);
        len_me = func_0038CEA8(&to_me);
        if (len_me != 0.0f && len_aim != 0.0f) {
            a = 1.5707964f - func_0038D0C8(func_0038CE68(&to_me, &to_aim) / (len_me * len_aim));
            func_0038CE90(&axis, &to_aim, &to_me);
            func_0038CE90(&side, &to_aim, &axis);
            if (func_0038CE68(&to_me, &side) < 0.0f) {
                a = -a;
            }
            t = a;
            a = len_aim / vars->speed;
            a *= func_0038D0B0(t);
            if (100.0f < fabs_asm(a)) {
                a = 0.0f;
            }
            while (1.0f < a) {
                a -= 1.0f;
            }
            while (a < -1.0f) {
                a += 1.0f;
            }
            a = func_0038D0C8(a);
            func_0038CE20((f32 *)&to_me, (f32 *)&to_me, -1.0f);
            func_0038CF68_00397E98(&to_me, &to_me, 1.0f);
            if (1e-05f < fabs_asm(a)) {
                func_0038CF68_00397E98(&rot, &axis, 1.0f);
                func_003C4840(&rot, &rot, a);
                func_0038D850(&missile->mat[0], &to_me, &rot);
                func_0038CE90(&missile->mat[1], &missile->mat[0], &up);
                func_0038CF68_00397E98(&missile->mat[1], &missile->mat[1], 1.0f);
                func_0038CE90(&missile->mat[2], &missile->mat[1], &missile->mat[0]);
                *(vu0_q *)&vars->dir = *(vu0_q *)&missile->mat[0];
            }
            if (func_0038CF00(&target_point, &missile->pos) <= vars->speed
                && func_003D3CB0_00397E98(&missile->pos, &target_point, 0x12, D_001A71A0[0], 0) == 0) {
                *(vu0_q *)&D_L01_001EAA00.hit = *(vu0_q *)&target_point;
                D_L01_001EAA00.count = -1;
                struck_target = 1;
                D_L01_001EAA00.object = target;
            }
        }
    } else if (D_L01_001D673C == 0 || D_001A6290[0] <= 0) {
        func_L01_004C8688(vars->sound, &vars->dir, 0);
        *(vu0_q *)&missile->mat[0] = *(vu0_q *)&vars->dir;
        func_0038CE90(&missile->mat[1], &missile->mat[0], &up);
        func_0038CF68_00397E98(&missile->mat[1], &missile->mat[1], 1.0f);
        func_0038CE90(&missile->mat[2], &missile->mat[1], &missile->mat[0]);
    }
    if (target != 0) {
        vars->target[0] = target_point.x;
        vars->target[1] = target_point.y;
        vars->target[2] = target_point.z;
    }
    missile->mat[0].w = missile->mat[1].w = missile->mat[2].w = 0.0f;
    func_0038CE20((f32 *)&velocity, (f32 *)&missile->mat[0], vars->speed);
    vec_add_ab(&missile->pos, &missile->pos, &velocity);
    if (target != 0 && target->oclass == 0xCEA) {
        vec_sub_ba(&to_aim, &target_point, &missile->pos);
        if (func_0038CE68(&to_aim, &missile->mat[0]) < 0.0f) {
            vars->moby = 0;
            target = 0;
            struck_target = 0;
        }
    }
    if (missile->pos.x < 2.0f || 1021.0f < missile->pos.x
        || missile->pos.y < 2.0f || 1021.0f < missile->pos.y
        || missile->pos.z < 2.0f || 1021.0f < missile->pos.z
        || missile->kind == 3) {
        goto kill;
    }
    func_L01_00399D78((u8 *)missile, (u8 *)&to_aim);
    trail_points = (vu0_v4 *)(D_L01_002A19F0 + vars->trail * 64);
    {
        s32 j;
        for (j = 3; j > 0; j--) {
            *(vu0_q *)&trail_points[j] = *(vu0_q *)&trail_points[j - 1];
        }
    }
    *(vu0_q *)&trail_points[0] = *(vu0_q *)&to_aim;
    if (++vars->frames > 3) {
        func_L01_00404A10_00397E98(func_L01_00399DE8, missile);
    }
    func_L01_00399B18(missile, &previous_position);
    *(vu0_q *)&to_me = *(vu0_q *)&missile->pos;
    func_0038CE20((f32 *)&axis, (f32 *)&up, -0.25f);
    vec_add_ab(&axis, &missile->pos, &axis);
    if (func_003D3CB0_00397E98(&to_me, &axis, 2, 0, 0) != 0) {
        func_0038CE20((f32 *)&to_me, (f32 *)&up, 0.25f);
        vec_add_ab(&missile->pos, &D_L01_001EAA00.hit, &to_me);
    }
    damage.flags = 0x1130000;
    *(vu0_q *)&damage.vel = *(vu0_q *)&velocity;
    damage.moby = missile;
    damage.f1C = (D_L01_002C5600_00397E98 + D_001425C0_00397E98[0x3F])->f6C;
    damage.i20 = 1;
    func_0038CF68_00397E98(&damage.vel, &damage.vel, 1.5f);
    damage.vel.w = 5627.925f;
    damage.b18 = 3;
    damage.b19 = 1;
    damage.oclass = missile->oclass;
    upgrade_level = (D_L01_002C5600_00397E98 + D_001425C0_00397E98[0x3F])->level;
    if (struck_target == 0) {
        if (func_003D3CB0_00397E98(&previous_position, &missile->pos, 0, D_001A71A0[0], &damage) == 0) {
            goto no_hit;
        }
    } else if (target != 0) {
        func_L01_00446978(target, &damage);
    }
    if (D_L01_001EAA00.object != 0) {
        if (D_L01_001EAA00.object != D_001A71A0[0] && D_L01_001EAA00.object != (Moby_00397E98 *)vars->owner) {
            owner = missile;
            missile->kind = 2;
            *(vu0_q *)&missile->pos = *(vu0_q *)&D_L01_001EAA00.hit;
        }
    } else if (D_L01_001EAA00.count > 0) {
        missile->kind = 1;
        *(vu0_q *)&missile->pos = *(vu0_q *)&D_L01_001EAA00.hit;
    }
    if (upgrade_level >= 4) {
        func_0038CF68_00397E98(&rot, &D_L01_001EAA00.normal, 1.0f);
        vec_add_ab(&side, &D_L01_001EAA00.hit, &rot);
        func_L01_003303B8(&side, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.5f, 0.0f, 0.0f, 2.0f,
                          D_L01_001D673C == 0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                          0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        camera_heading = func_0038D160((D_L01_001E2A40_00397E98 + D_001D52F0)->x - missile->pos.x,
                                (D_L01_001E2A40_00397E98 + D_001D52F0)->y - missile->pos.y);
        for (j = 6; j >= 0; j--) {
            f32 a, r, s, u;
            Row_00397E98 *w;
            a = func_0038DAB8(camera_heading, func_L01_00443A18(0.0f, 1.3962634f));
            v150.x = func_0038D098(a) * func_003824E0(0.1f, 0.2f);
            v150.y = func_0038D0B0(a) * func_003824E0(0.1f, 0.2f);
            v150.z = 0.0f;
            v150.z = func_003824E0(-0.5f, 8.0f) * 0.020000001f;
            side.x += func_003824E0(-0.4f, 0.4f);
            side.y += func_003824E0(-0.4f, 0.4f);
            side.z += func_003824E0(-0.4f, 0.4f);
            r = func_003824E0(1.0f, 3.0f);
            s = func_003824E0(15.0f, 20.0f);
            u = func_003824E0(0.7f, 0.9f);
            w = D_L01_002C5600_00397E98 + D_001425C0_00397E98[0x3F];
            func_L01_00344A88(&side, &v150, 0x32, 0x64, 1, 0, 0x12C, r, s, u, w->f6C * 0.2f, missile, 1, 0);
        }
        for (j = 0; j < 2; j++) {
            f32 r, s;
            r = func_003824E0(0.08726646f, 0.5235988f);
            s = func_00382538();
            func_00382760(&v150, func_003824E0(8.0f, 15.0f) * 0.020000001f, s, r);
            func_L01_003298C8(&missile->pos, &v150, func_00382498(0x53, 0x6C), 2, 1, 0x80404040, 0, 1, 0x32, 0x78, 2.5f, 14.6f);
        }
        for (k = 14; k >= 0; k--) {
            f32 a, u, z;
            s32 n, life;
            n = (s32)func_L01_00443A18(2.0f, 6.0f);
            v150.x = missile->pos.x + func_003824E0(-0.2f, 0.2f);
            v150.y = missile->pos.y + func_003824E0(-0.2f, 0.2f);
            v150.z = missile->pos.z + func_003824E0(-0.2f, 0.2f);
            z = func_003824E0(0.175f, 0.35f);
            u = func_003824E0(7.0f, 10.0f);
            a = func_0038DAB8(camera_heading, func_L01_00443A18(0.0f, 1.3962634f));
            u *= 0.020000001f;
            v160.x = func_0038D098(a) * u;
            v160.y = func_0038D0B0(a) * u;
            v160.z = 0.0f;
            v160.z = func_003824E0(0.0f, 12.0f) * 0.020000001f;
            life = func_00382498(0x5A, 0x96);
            p = func_L01_004713C8_00397E98(&v150, &v160, (life * 5 + 2) / 6, 0x273538, n, 0x7F, 0x7F, z * 210000.0f, z * 210000.0f, 0.00584f, 1);
            if (p != 0) {
                p[2] = D_L01_00221098_00397E98[97][func_00382468(3) + 10];
                p[3] = 0x44;
            }
        }
    }
no_hit:
    /* Byte 0xBC: 1 hit the world, 2 hit a moby, 3 remove without a blast. */
    if (missile->kind != 0) {
        if ((D_L01_002C5600_00397E98 + D_001425C0_00397E98[0x3F])->level >= 4) {
            func_003A52A0(1, 0, missile);
        } else {
            func_003A52A0(0, 0, missile);
        }
        func_003C5180(&missile->pos, &v150, 1);
        n = 1;
        if (D_L01_001EAA00.object != 0 && D_L01_001EAA00.count <= 0) {
            vec_sub_ab(&v160, &D_L01_001E29C0, &missile->pos);
            func_0038CF68_00397E98(&v160, &v160, 1.0f);
        } else {
            func_0038CF68_00397E98(&v160, &D_L01_001EAA00.normal, 1.0f);
            if (0.1f <= fabs_asm(func_0038CE68(&v160, &v150))) {
                n = 0;
            }
        }
        if (n != 0) {
            func_003C3D30(&missile->pos, 0, 0, 0.5f);
        }
        func_L01_004C7D98(&missile->pos, &ground_basis[2]);
        side.y = side.x = ground_basis[2].z;
        side.z = -(ground_basis[2].x + ground_basis[2].y);
        func_0038CF68_00397E98(&ground_basis[0], &side, 1.0f);
        func_0038CE90(&ground_basis[1], &ground_basis[0], &ground_basis[2]);
        ground_basis[0].w = ground_basis[1].w = ground_basis[2].w = 0.0f;
        if (upgrade_level == 0) {
            func_L01_003303B8(&missile->pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.6f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        } else if (upgrade_level == 1) {
            func_L01_003303B8(&missile->pos, 1, 0x19, 0x14, 0x14, 0x14, 0x23, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vec_sub_ba(&rot, &D_L01_001E2A40, &missile->pos);
            func_0038CF68_00397E98(&rot, &rot, 0.5f);
            vec_add_ab(&at, &missile->pos, &rot);
            func_L01_0046B458(&at, 0x1C, 10.5f, 0.1f, 0xBFFF4020, 2, 1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 7.5f, 0.1f, 0xBFFF8040, 2, -1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 5.25f, 0.1f, 0xC0FF8080, 2, 1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 3.75f, 0.1f, 0xB0FF8080, 2, -1, D_L01_001D66B0, 0.0f, 1);
            func_L01_00470C78(&at, 0x21, 3.6f, 1.4f, 0x46787878, 2, 2, D_L01_001D66B0, 0, 2, 6, 1);
            func_L01_00470C78(&at, 0x21, 6.8f, 1.4f, 0x46787878, 2, -1, D_L01_001D66B0, 1, 2, 6, 1);
            func_L01_00470C78(&at, 0x21, 8.0f, 3.0f, 0x2D787878, 2, 1, D_L01_001D66B0, 1, 2, 6, 1);
            for (i = 0; i < 4; i++) {
                f32 r, s;
                u8 *q;
                r = func_00382538();
                s = func_003824E0(0.87266463f, 1.5707964f);
                func_00382760(&bomblet_velocity, func_003824E0(4.0f, 9.0f) * 0.020000001f, r, s);
                bomblet_velocity.w = 0.0f;
                func_0038D000(&bomblet_velocity, &bomblet_velocity, ground_basis);
                q = func_L01_0031E788((u8 *)&missile->pos, (f32 *)&bomblet_velocity, i, 0, 1);
                if (q != 0) {
                    *(s32 *)(q + 0xB8) = missile->bB8;
                }
            }
        } else if (upgrade_level == 2) {
            func_L01_003303B8(&missile->pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vec_sub_ba(&rot, &D_L01_001E2A40, &missile->pos);
            func_0038CF68_00397E98(&rot, &rot, 0.5f);
            vec_add_ab(&at, &missile->pos, &rot);
            func_L01_0046B458(&at, 0x1C, 10.5f, 0.1f, 0xBFFF4020, 2, 1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 7.5f, 0.1f, 0xBFFF8040, 2, -1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 5.25f, 0.1f, 0xC0FF8080, 2, 1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 3.75f, 0.1f, 0xB0FF8080, 2, -1, D_L01_001D66B0, 0.0f, 1);
            func_L01_00470C78(&at, 0x21, 3.6f, 1.4f, 0x46787878, 2, 2, D_L01_001D66B0, 0, 2, 6, 1);
            func_L01_00470C78(&at, 0x21, 6.8f, 1.4f, 0x46787878, 2, -1, D_L01_001D66B0, 1, 2, 6, 1);
            func_L01_00470C78(&at, 0x21, 8.0f, 3.0f, 0x2D787878, 2, 1, D_L01_001D66B0, 1, 2, 6, 1);
            for (i = 0; i < 6; i++) {
                f32 r, s;
                u8 *q;
                r = func_00382538();
                s = func_003824E0(0.87266463f, 1.5707964f);
                func_00382760(&bomblet_velocity, func_003824E0(4.0f, 9.0f) * 0.020000001f, r, s);
                bomblet_velocity.w = 0.0f;
                func_0038D000(&bomblet_velocity, &bomblet_velocity, ground_basis);
                q = func_L01_0031E788((u8 *)&missile->pos, (f32 *)&bomblet_velocity, i, 0, 1);
                if (q != 0) {
                    *(s32 *)(q + 0xB8) = missile->bB8;
                }
            }
        } else if (upgrade_level == 3) {
            func_L01_003303B8(&missile->pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7,
                              0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            vec_sub_ba(&rot, &D_L01_001E2A40, &missile->pos);
            func_0038CF68_00397E98(&rot, &rot, 0.5f);
            vec_add_ab(&at, &missile->pos, &rot);
            func_L01_0046B458(&at, 0x1C, 10.5f, 0.1f, 0xBFFF4020, 2, 1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 7.5f, 0.1f, 0xBFFF8040, 2, -1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 5.25f, 0.1f, 0xC0FF8080, 2, 1, D_L01_001D66B0, 0.0f, 1);
            func_L01_0046B458(&at, 0x1C, 3.75f, 0.1f, 0xB0FF8080, 2, -1, D_L01_001D66B0, 0.0f, 1);
            func_L01_00470C78(&at, 0x21, 3.6f, 1.4f, 0x46787878, 2, 2, D_L01_001D66B0, 0, 2, 6, 1);
            func_L01_00470C78(&at, 0x21, 6.8f, 1.4f, 0x46787878, 2, -1, D_L01_001D66B0, 1, 2, 6, 1);
            func_L01_00470C78(&at, 0x21, 8.0f, 3.0f, 0x2D787878, 2, 1, D_L01_001D66B0, 1, 2, 6, 1);
            for (i = 0; i < 6; i++) {
                f32 r, s;
                u8 *q;
                r = func_00382538();
                s = func_003824E0(0.6981317f, 1.3089969f);
                func_00382760(&bomblet_velocity, func_003824E0(4.0f, 12.0f) * 0.020000001f, r, s);
                bomblet_velocity.w = 0.0f;
                func_0038D000(&bomblet_velocity, &bomblet_velocity, ground_basis);
                q = func_L01_0031E788((u8 *)&missile->pos, (f32 *)&bomblet_velocity, i, 1, 1);
                if (q != 0) {
                    *(s32 *)(q + 0xB8) = missile->bB8;
                }
            }
        }
            func_L01_00399A50(missile, &v150, owner);
kill:
            func_L01_0044BEC8(missile, D_L01_001E0140);
            func_L01_004C8668(vars->sound);
            func_003C2880(missile);
    } else if (func_0038CB00(&vars->timer) != 0 || 75.0f < func_0038CF38(&missile->pos, D_001A4C60)) {
        func_L01_0044BEC8(missile, D_L01_001E0140);
        func_L01_004C8668(vars->sound);
        func_003C2880(missile);
    }
}
/* localdecomp:end func_L01_00397E98 */

/* localdecomp:start func_L01_00399A40 */
/* Flags an Annihilator missile (byte 0xBC = 3) so that its next update removes it without a
   blast. */
void func_L01_00399A40(u8 *missile) {
    missile[0xBC] = 3;
}
/* localdecomp:end func_L01_00399A40 */

/* localdecomp:start func_L01_00399A50 */
extern void func_0038CE20(f32 *, f32 *, f32);


extern u8 D_001425FF[];
extern Ent_003985C0 D_L01_002C5600[];
extern u8 D_L01_001EEA80[];
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern void func_L01_00447718(void *, void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* The blast of an Annihilator missile: collects the mobys within 0.75 units of it and deals them
   the weapon row's damage. */
void func_L01_00399A50(u8 *missile, s32 unused, s32 arg) {
    s128_003985C0 push;
    s128_003985C0 position;
    f32 damage;
    s32 hit_count;

    ((void (*)(void *, f32))func_0038CE20)(&push, -3.0f);
    damage = (D_L01_002C5600 + D_001425FF[0])->f112;
    hit_count = func_003D4D00(missile + 16, 16, missile, 0, 0.75f);
    position = *(s128_003985C0 *)(missile + 16);
    func_L01_00447718(missile, &position, D_L01_001EEA80, hit_count, arg, 0x1110000, 3, 1, -1, damage, 1.0f, 1.0f);
}
/* localdecomp:end func_L01_00399A50 */

/* localdecomp:start func_L01_00399B18 */
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_00399B18;
typedef struct { u8 pad[0x5C]; u8 *type; } State_00399B18;
extern State_00399B18 D_L01_00221098;
extern f32 D_001A4EC0[];
/* Lays the Annihilator missile's exhaust trail: spawns an ember every 0.15 units between the
   previous position and the current one, tinted blue on upgraded weapons. */
void func_L01_00399B18(u8 *missile, s128_003985C0 *previous_position) {
    extern void func_0038CF68_00399B18(Vec4_00399B18 *, Vec4_00399B18 *, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382498(s32, s32);
    extern s32 func_0013D3E0(void);
    extern u8 *func_L01_0046A610(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    vu0_v4 origin, velocity, point, step;
    s32 count, upgrade_level, i;
    s32 life, texture, mode;
    u32 color;
    f32 speed;
    f32 drift_speed;
    u8 *particle;
    u32 blue;
    f32 step_length;
    origin = *(vu0_v4 *)previous_position;
    step_length = *(f32 *)(*(u8 **)(missile+0x68)+0x18);
    point = origin;
    count = (s32)(step_length / 0.15f);
    vec_sub_ab(&step, missile+0x10, &origin);
    func_0038CF68_00399B18((Vec4_00399B18 *)&step, (Vec4_00399B18 *)&step, step_length / count);
    upgrade_level = D_L01_002C5600[D_001425FF[0]].pad[1];
    for (i=0; i<count; i++) {
        mode = (s32)func_L01_00443A18(1.0f,3.0f);
        drift_speed = func_003824E0(0.2f,1.0f);
        func_0038CE20((f32 *)&velocity,D_001A4EC0,-(drift_speed*0.020000001f));
        life = func_00382498(30,55);
        speed = func_003824E0(200.0f,1000.0f);
        if (func_0013D3E0() & 2) {
            texture=64;
            color=0;
            speed+=speed;
        } else {
            blue = 0x104080;
            texture=80;
            color=0x7F7F7F;
            if (upgrade_level) color=blue;
        }
        particle=func_L01_0046A610(&point,&velocity,(life*5+2)/6,texture,color,mode,31500.002f,speed,1.0f,0.0f,0.0f);
        vec_add_ab(&point,&point,&step);
        if (particle) {
            particle[2]=*D_L01_00221098.type;
            particle[3]=texture==80?0x48:0x44;
        }
    }
}
/* localdecomp:end func_L01_00399B18 */

/* localdecomp:start func_L01_00399D78 */
extern void func_0038D000(void *, void *, void *);

/* Writes to tail the point 0.4 units behind the missile along its own x axis (its tail). */
void func_L01_00399D78(u8 *missile, u8 *tail) {
    vu0_q offset = 0;
    f32 *f = (f32 *)&offset;
    f[0] = -0.4f;
    f[3] = 1.0f;
    func_0038D000(&offset, &offset, missile + 0xC0);
    vec_add_ba(tail, &offset, missile + 0x10);
}
/* localdecomp:end func_L01_00399D78 */

/* localdecomp:start func_L01_00399DE8 */
extern u8 D_L01_002A19F0[];
extern void func_L01_00399D78(u8 *a0, u8 *a1);
extern void func_L01_00409B08(u8 *a0, s32 a1, s32 a2);
extern void func_L01_00409E70(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);
/* Draw callback for a live Annihilator missile: draws a glow at its tail and an arc glow along
   its stored trail points. */
void func_L01_00399DE8(u8 *missile) {
    u8 tail[16];
    u8 *vars;
    if (missile != 0 && missile[32] != 254 && missile[32] != 253) {
        vars = *(u8 **)(missile + 104);
        if (vars != 0) {
            func_L01_00399D78(missile, tail);
            func_L01_00409B08(tail, 0x103080, 0);
            func_L01_00409E70(tail, D_L01_002A19F0 + *(s32 *)(vars + 44) * 64, 0x103080, 4, 0.0f, 0.25f);
        }
    }
}
/* localdecomp:end func_L01_00399DE8 */

/* localdecomp:start func_L01_00399E80 */
#include "vu0.h"
/* Four jagged lightning strands (rac2's lightning_strands_update, rac2 src/levels/shared/L00_004096B0-g8.c):
 * when a strand's timer runs out it gets a new cubic curve from the object to a jittered point (its
 * period scaled by (n * 5 + 2) / 6, as func_L01_0039A320's timer), otherwise its points drift a
 * little; strands 1-3 then copy strand 0's middle points with jitter.
 * Copies: every quadword copy goes through a plain-C helper, as the twin has qcopy at each of them
 * (the same helper as qcopy_00383E48 in src/boot_elf/text/383E48.c). loop.c needs it: the helper's
 * destination is a variable that `&points[g][i]` is computed into in two steps (row offset, then
 * + the array's address), so record_giv cannot prove that giv replaceable and final_giv_value emits
 * its final value after the i loop. That use of the array's lo_sum outside the loop's preheader
 * keeps loop's second pass (scan_loop: used outside its block, set in the if-arm) from hoisting
 * it, and combine keeps retail's mult + addu for the row address; with direct *(vu0_q *) copies it
 * is hoisted and becomes a madd (280 diff). Same construct and effect: func_L01_00342640's head
 * store (docs/wiki/Matching-Patterns.md, "A head store through an inline copy helper gets its own
 * row product").
 * Counters: both else-arm loops count with j, one variable for two loops over the same points (the
 * twin reuses i the same way). global.c's find_reg gives a pseudo that crosses calls only
 * call-saved registers: as one variable the counter crosses the first loop's three calls and is
 * retail's $s3 in the second loop too, which has no call (the twin's calls FastVecAdd there); a
 * separate k crosses none, gets $a3, and the reloads around it move (14 diff).
 * Names: the points array is read as 4 x 10 vectors and func_L01_0039A860 below declares it as
 * bytes, so this block uses its own alias (docs/contributing/LESSONS.md, "Conflicting types"). The
 * timer tables are 8-byte small data that cc1 passes as `la` macros; Ps2EeAs expands those as
 * retail's lui/addiu because cc1 writes its `.extern X, 8` only after the function (an early
 * `.extern D_L01_001E2040, 8` gives $gp: 269 diff), so they get no hint. */
extern s16 D_L01_001E2040[4];
extern s16 D_L01_001E2048[4];
extern s16 D_L01_001E2050[4];
extern vu0_v4 D_L01_002A1BF0_00399E80[][10];
/* The step length and the jitter (rac2's g_lightning_strand_step_length, g_lightning_strand_jitter)
 * are read $gp-relative. cc1 emits unsplit l.s macros and its own `.extern X, 4` only after the
 * function, so the hints before the first use let Ps2EeAs give retail's $gp loads (without them
 * lui $at + lwc1, 128 diff); the file's D_L01_001DE0E0/E4 in func_L01_0039A320 have the same hints. */
extern f32 D_L01_001DE0E8;
__asm__(".extern D_L01_001DE0E8, 4");
extern f32 D_L01_001DE0EC;
__asm__(".extern D_L01_001DE0EC, 4");
extern s32 func_0038CB00(void *);
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_00445208(void *, void *, void *, void *, void *, f32);

/* the engine's quadword copy (rac2-decomp's qcopy) */
static __inline__ void qcopy_00399E80(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

void func_L01_00399E80(u8 *bolt) {
    /* declared in the function, as func_L01_0039A320 and func_L01_003973F8 declare it: later
     * blocks of this file declare func_0038CF68 with their own vector types */
    extern void func_0038CF68(void *, void *, f32);
    vu0_v4 point, tangent, curve_point, segments[10];
    u8 *vars = *(u8 **)(bolt + 0x68);
    s32 strand, i, j, l, n;

    for (strand = 0; strand < 4; strand++) {
        if (func_0038CB00(&D_L01_001E2040[strand])) {
            D_L01_001E2048[strand] = 0;
            D_L01_001E2040[strand] = (D_L01_001E2050[strand] * 5 + 2) / 6;
            qcopy_00399E80(&point, vars + 0x30);
            point.x += func_003824E0(-0.5f, 0.5f);
            point.y += func_003824E0(-0.5f, 0.5f);
            point.z += func_003824E0(-0.5f, 0.5f);
            vec_sub_ba(&tangent, &point, bolt + 0x10);
            func_0038CF68(&tangent, &tangent, D_L01_001DE0E8);
            vec_add_ab(&tangent, &point, &tangent);
            for (i = 0; i < 10; i++) {
                f32 t = i * 0.1f;
                if (i == 9)
                    t = 1.0f;
                func_L01_00445208(&curve_point, bolt + 0x10, &point, vars + 0x40, &tangent, t);
                qcopy_00399E80(&D_L01_002A1BF0_00399E80[strand][i], &curve_point);
            }
        } else {
            for (j = 1; j < 10; j++) {
                vec_sub_ab(&segments[j], &D_L01_002A1BF0_00399E80[strand][j], &D_L01_002A1BF0_00399E80[strand][j - 1]);
                segments[j].x += func_L01_00443A18(0.0f, 0.05f);
                segments[j].y += func_L01_00443A18(0.0f, 0.05f);
                segments[j].z += func_L01_00443A18(0.0f, 0.05f);
            }
            qcopy_00399E80(&D_L01_002A1BF0_00399E80[strand][0], bolt + 0x10);
            for (j = 1; j < 10; j++)
                vec_add_ab(&D_L01_002A1BF0_00399E80[strand][j], &D_L01_002A1BF0_00399E80[strand][j - 1], &segments[j]);
        }
        for (l = 2; l < 9; l++) {
            qcopy_00399E80(&point, &D_L01_002A1BF0_00399E80[0][l]);
            point.x += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            point.y += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            point.z += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            qcopy_00399E80(&D_L01_002A1BF0_00399E80[1][l], &point);
        }
        for (n = 2; n < 9; n++) {
            qcopy_00399E80(&point, &D_L01_002A1BF0_00399E80[0][n]);
            point.x += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            point.y += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            point.z += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            qcopy_00399E80(&D_L01_002A1BF0_00399E80[2][n], &point);
        }
        for (i = 2; i < 9; i++) {
            qcopy_00399E80(&point, &D_L01_002A1BF0_00399E80[0][i]);
            point.x += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            point.y += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            point.z += func_L01_00443A18(0.0f, D_L01_001DE0EC);
            qcopy_00399E80(&D_L01_002A1BF0_00399E80[3][i], &point);
        }
    }
}
/* localdecomp:end func_L01_00399E80 */

/* localdecomp:start func_L01_0039A320 */
#include "vu0.h"
typedef struct {
    vu0_v4 push;
    u8 *owner;
    s32 flags;
    u8 active, kind;
    u16 class_id;
    f32 damage;
    s32 enabled;
} Query_0039A320;
typedef struct {
    vu0_v4 initial, starting, direction, previous, axis;
    Query_0039A320 query;
    vu0_v4 temporary;
} Scratch_0039A320;
typedef struct { u8 pad[0x25c0]; u8 *moby; } Hero_0039A320;
extern Hero_0039A320 D_001A4BE0_0039A320;
typedef struct { u8 pad[0x6c]; f32 damage; } Gun_0039A320;
extern f32 D_L01_001DE0E4;
extern s32 D_L01_001DE0E0;
__asm__(".extern D_L01_001DE0E4, 4");
__asm__(".extern D_L01_001DE0E0, 4");
extern u8 D_00142607[];
extern vu0_v4 D_L01_001EAA20_0039A320;
typedef struct { u8 pad0[0x64]; u8 *first; u8 pad68[0x1a0-0x68]; u8 *second; } Settings_0039A320;
extern Settings_0039A320 D_L01_00221098_0039A320;
extern u8 D_L01_001D66B0[8];
/* Update of a lightning bolt that starts at its parent's point 0 and bends to a target (pvars
   +0x30). State 0 line-tests the shot, queues damage, bursts effects where it hits and adds a
   light; state 1 spawns particles, updates the strands and queues the glow draw until the timer
   ends. It is removed outside the 2..1021 map box. */
void func_L01_0039A320(u8 *bolt)
{
    extern void func_003C2F58(void *,s32,void *);
    extern void func_003C5180(void *,void *,s32);
    extern void func_0038CF68(void *,void *,f32);
    extern f32 func_0038D160(f32,f32);
    extern f32 func_003824E0(f32,f32);
    extern void func_0038D890(void *,void *,void *,f32);
    extern s32 func_003D3CB0(Vec4 *,s32 *,s32,s32,s32);
    extern void func_L01_0039AB60(void *,s32,s32);
    extern f32 func_0038CEA8(void *);
    extern s32 func_L01_00424CB0(void *,f32,f32,f32,f32,f32);
    extern s32 func_0038CAD0(void *);
    extern void func_L01_00424D88(s32);
    extern void func_003C2880(void *);
    extern u8 *func_L01_0046FB40(void *,void *,s32,s32,s32,s32,s32,f32,f32,f32,s32);
    extern void func_L01_00399E80(u8 *);
    extern void func_L01_0039A860(u8 *);
    extern void func_L01_00404A10(void *,void *);
    Scratch_0039A320 scratch;
    u8 *vars=*(u8 **)(bolt+0x68);
    f32 bend_angle;
    func_003C2F58(*(void **)(bolt+0xb8),0,&scratch.initial);
    *(vu0_v4 *)(bolt+0x10)=scratch.initial;
    scratch.starting=scratch.initial;
    func_003C5180(bolt+0x10,&scratch.direction,1);
    scratch.previous=*(vu0_v4 *)(bolt+0x10);
    vec_sub_ba(&scratch.axis,vars+0x30,bolt+0x10);
    func_0038CF68((void *)&scratch.axis,(void *)&scratch.axis,1.0f);
    bend_angle=func_0038D160(*(f32 *)(vars+0x30)-*(f32 *)(D_001A4BE0_0039A320.moby+0x10),
                       *(f32 *)(vars+0x34)-*(f32 *)(D_001A4BE0_0039A320.moby+0x14));
    if(bend_angle<1.5707964f) bend_angle=func_003824E0(0.0f,-0.7853982f);
    else bend_angle=func_003824E0(0.0f,0.7853982f);
    *(vu0_q *)(vars+0x40)=*(vu0_q *)(bolt+0x10);
    *(f32 *)(vars+0x48)-=D_L01_001DE0E4;
    vec_sub_ba(vars+0x40,vars+0x40,bolt+0x10);
    func_0038D890((void *)(vars+0x40),(void *)(vars+0x40),(void *)&scratch.axis,bend_angle);
    vec_add_ab(vars+0x40,bolt+0x10,vars+0x40);
    switch(bolt[0x20]) {
    case 0: {
        scratch.query.owner=bolt;
        scratch.query.flags=0x410000;
        scratch.query.enabled=1;
        scratch.query.damage=((Gun_0039A320 *)((s32)D_L01_002C5600+D_00142607[0]*sizeof(Ent_003985C0)))->damage*0.5f;
        vec_sub_ba(&scratch.query.push,vars+0x30,bolt+0x10);
        func_0038CF68((void *)&scratch.query.push,(void *)&scratch.query.push,0.7f);
        scratch.query.push.w=5627.9248046875f;
        scratch.query.class_id=*(u16 *)(bolt+0xaa);
        scratch.query.active=1;
        scratch.query.kind=1;
        if(func_003D3CB0((Vec4 *)(bolt+0x10),(s32 *)(vars+0x30),0,(s32)D_001A4BE0_0039A320.moby,(s32)&scratch.query)) {
            u8 *hit;
            scratch.temporary=D_L01_001EAA20_0039A320;
            hit=*(u8 **)((u8 *)&D_L01_001EAA20_0039A320-8);
            if(hit==0) func_L01_0039AB60(&scratch.temporary,15,0);
            else if(*(s32 *)(hit+0x98)!=0) func_L01_0039AB60(&scratch.temporary,10,0);
            bolt[0x20]=1;
            *(s32 *)(vars+0x10)=(D_L01_001DE0E0*5+2)/6;
        } else {
            bolt[0x20]=1;
            *(s32 *)(vars+0x10)=(D_L01_001DE0E0*5+2)/6;
        }
        vec_sub_ba(&scratch.temporary,vars+0x30,bolt+0x10);
        func_0038CF68((void *)&scratch.temporary,(void *)&scratch.temporary,func_0038CEA8(&scratch.temporary)*0.5f);
        vec_add_ba(&scratch.temporary,bolt+0x10,&scratch.temporary);
        *(s32 *)(vars+0x18)=func_L01_00424CB0(&scratch.temporary,10.0f,0.0f,0.1f,0.1f,1.0f);
        break;
    }
    case 1: {
        s32 i;
        if(func_0038CAD0(vars+0x10)) {
            *(s32 *)(vars+0xc)=0;
            if(*(s32 *)(vars+0x18)!=-1) func_L01_00424D88(*(s32 *)(vars+0x18));
            func_003C2880(bolt);
            return;
        }
        for(i=9;i>=0;i--) {
            f32 size=func_003824E0(0.15f,0.25f)*210000.0f;
            u8 *p=func_L01_0046FB40(bolt+0x10,D_L01_001D66B0,2,0x804020,2,127,16,size,size,0.0f,0);
            if(p) p[2]=D_L01_00221098_0039A320.first[0];
            p=func_L01_0046FB40(bolt+0x10,D_L01_001D66B0,2,0x804020,-1,127,16,size,size,0.0f,0);
            if(p) p[2]=D_L01_00221098_0039A320.second[0];
        }
        if(*(s32 *)(vars+0x10)>=6) func_L01_00399E80(bolt);
        func_L01_00404A10(func_L01_0039A860,bolt);
        break;
    }
    }
    if(*(f32 *)(bolt+0x10)<2.0f || *(f32 *)(bolt+0x10)>1021.0f ||
       *(f32 *)(bolt+0x14)<2.0f || *(f32 *)(bolt+0x14)>1021.0f ||
       *(f32 *)(bolt+0x18)<2.0f || *(f32 *)(bolt+0x18)>1021.0f) func_003C2880(bolt);
}
/* localdecomp:end func_L01_0039A320 */

/* localdecomp:start func_L01_0039A860 */
extern u8 D_L01_002A1BF0[];
/* Draw callback of the lightning bolt: draws its strands as glowing ribbons. The flag at pvars
   +0x1C selects the three-strand look, whose brightness follows the timer while under 4;
   otherwise four strands are drawn. */
void func_L01_0039A860(u8 *bolt) {
    extern void func_L01_0039AEB8(u8 *, s32, s32, f32, f32, f32, s32, u32, u32);
    u8 *vars = *(u8 **)(bolt + 0x68);
    if (*(s32 *)(vars + 0x1C)) {
        if (*(s32 *)(vars + 0x10) < 4) {
            func_L01_0039AEB8(D_L01_002A1BF0, *(s32 *)(vars + 0x10) * 7, *(s32 *)(vars + 0x10) * 7, 0.06f, 0.11f, 0.2f, 10, 0x7F7F7F, 0xFF8040);
            func_L01_0039AEB8(D_L01_002A1BF0 + 0xA0, *(s32 *)(vars + 0x10) * 3, *(s32 *)(vars + 0x10) * 3, 0.05f, 0.095f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
            func_L01_0039AEB8(D_L01_002A1BF0 + 0x140, *(s32 *)(vars + 0x10) * 3, *(s32 *)(vars + 0x10) * 3, 0.05f, 0.095f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
        } else {
            func_L01_0039AEB8(D_L01_002A1BF0, 70, 70, 0.06f, 0.11f, 0.15f, 10, 0x7F7F7F, 0xFF8040);
            func_L01_0039AEB8(D_L01_002A1BF0 + 0xA0, 32, 32, 0.05f, 0.095f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
            func_L01_0039AEB8(D_L01_002A1BF0 + 0x140, 32, 32, 0.05f, 0.095f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
        }
    } else {
        func_L01_0039AEB8(D_L01_002A1BF0, 50, 50, 0.07f, 0.15f, 0.2f, 10, 0x7F7F7F, 0xFF8040);
        func_L01_0039AEB8(D_L01_002A1BF0 + 0xA0, 15, 15, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
        func_L01_0039AEB8(D_L01_002A1BF0 + 0x140, 15, 15, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
        func_L01_0039AEB8(D_L01_002A1BF0 + 0x1E0, 15, 15, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, 0xFF1010);
    }
}
/* localdecomp:end func_L01_0039A860 */

/* localdecomp:start func_L01_0039AB60 */
extern vu0_v4 D_L01_001E29C0;
extern f32 D_001A4EC0[];
typedef struct { u8 pad[0x184]; u8 *p184; } T_0039AB60;
extern T_0039AB60 D_L01_00221098_0039AB60[1];
/* Effects where a lightning bolt hits: 20 rounds of a dark smoke puff and a spark thrown roughly
   toward the camera. */
void func_L01_0039AB60(f32 *origin) {
    extern f32 func_0038D160(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_00382760(void *, f32, f32, f32);
    extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern u8 *func_L01_0046A610(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);
    vu0_v4 to_camera, velocity, position;
    f32 camera_heading, lifetime, speed, pitch, yaw;
    s32 i, size;
    s32 alpha = 0x7F;
    s32 color;
    s32 flags = 0x44;
    u8 *particle, *particle_data;
    vec_sub_ab(&to_camera, &D_L01_001E29C0, origin);
    camera_heading = func_0038D160(to_camera.x, to_camera.y);
    for (i = 0; i < 20; i++) {
        color = (alpha << 24) | 0xFF8040;
        func_0038CE20((f32 *)&velocity, D_001A4EC0, -(func_003824E0(0.2f, 3.0f) * 0.020000001415610313f));
        size = func_L01_00443A18(1.0f, 2.0f);
        lifetime = func_003824E0(0.3f, 0.75f) * 210000.0f;
        position.x = origin[0] + func_L01_00443A18(0.0f, 0.2f);
        position.y = origin[1] + func_L01_00443A18(0.0f, 0.2f);
        position.z = origin[2] + func_L01_00443A18(0.0f, 0.2f);
        particle = func_L01_004669B0(&position, 0.0f, 1.0f, 1.01f, lifetime, size, &velocity, 0x7F202020, 0);
        if (particle != 0) {
            *(u16 *)(particle + 0xA) = 75;
            particle_data = particle + 0x20;
            particle[3] = flags;
            particle[9] = flags;
            *(f32 *)(particle_data + 0x1C) = 4.0f;
            *(s32 *)(particle_data + 4) = 3;
            particle_data[0xA] = 0x30;
            particle_data[0xB] = particle[0xA];
        }
        speed = func_003824E0(1.0f, 2.0f);
        pitch = func_003824E0(0.0f, 1.39626336f);
        yaw = func_L01_00443A18(0.0f, 1.39626336f);
        yaw = func_0038DAB8(camera_heading, yaw);
        func_00382760(&velocity, speed * 0.020000001415610313f, yaw, pitch);
        position.x = origin[0] + func_L01_00443A18(0.0f, 0.1f);
        position.y = origin[1] + func_L01_00443A18(0.0f, 0.1f);
        position.z = origin[2] + func_L01_00443A18(0.0f, 0.1f);
        lifetime = func_003824E0(0.1f, 0.3f) * 210000.0f;
        particle = func_L01_0046A610(&position, &velocity, 25, alpha, color, size, lifetime, 500.0f, 1.0f, 0.0f, 0.0f);
        if (particle != 0) particle[2] = D_L01_00221098_0039AB60[0].p184[6];
    }
}
/* localdecomp:end func_L01_0039AB60 */

/* localdecomp:start func_L01_0039AEB8 */
typedef struct {
    vu0_v4 m[4];
    s32 col[4];
    f32 uv[8];
    long x70, x78, x80, x88;
} __attribute__((aligned(16))) Q_003BE190;

extern void func_0038CE20_0039AEB8(void *, void *, f32);
extern void func_003D2DA0_0039AEB8(void *, void *, s32);
extern long func_00389598_0039AEB8(s32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_003A9440(s32, unsigned long);

/* Draws one strand through point_count points as two camera-facing ribbons: a narrow one with
   texture 0xE and a wider one with texture 0x10, each segment of the second lengthened at both
   ends by the factor stretch. inner_alpha and outer_alpha are their alphas, inner_width and
   outer_width their half widths; the end vertices use the colors without alpha, so the ends fade
   out. */
void func_L01_0039AEB8(u8 *points_data, s32 inner_alpha, s32 outer_alpha, f32 inner_width, f32 outer_width, f32 stretch, s32 point_count, u32 inner_color, u32 outer_color) {
    Q_003BE190 inner_quad;
    Q_003BE190 outer_quad;
    vu0_v4 side;
    vu0_v4 r;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 t;
    vu0_v4 u;
    vu0_v4 c;
    vu0_v4 s;
    vu0_v4 *points = points_data;
    s32 inner_rgba;
    s32 outer_rgba;
    f32 len;
    f32 m0;
    f32 m1;
    f32 l0;
    f32 l1;
    s32 i;

    inner_quad.x78 = func_00389598_0039AEB8(0xE);
    inner_rgba = inner_color | (inner_alpha << 24);
    inner_quad.x88 = 0x8000000048L;
    inner_quad.x80 = 0xFF9000000260L;
    inner_quad.x70 = 0;
    inner_quad.col[0] = inner_quad.col[1] = inner_quad.col[2] = inner_quad.col[3] = inner_rgba;
    outer_quad.x78 = func_00389598_0039AEB8(0x10);
    outer_quad.x88 = inner_quad.x88;
    outer_quad.x80 = inner_quad.x80;
    outer_quad.x70 = inner_quad.x70;
    outer_rgba = outer_color | (outer_alpha << 24);
    outer_quad.col[0] = outer_quad.col[1] = outer_quad.col[2] = outer_quad.col[3] = outer_rgba;
    outer_quad.uv[0] = 0.0f;
    outer_quad.uv[1] = 0.0f;
    outer_quad.uv[2] = 0.0f;
    outer_quad.uv[3] = 1.0f;
    outer_quad.uv[4] = 1.0f;
    outer_quad.uv[5] = 0.0f;
    outer_quad.uv[6] = 1.0f;
    outer_quad.uv[7] = 1.0f;
    inner_quad.uv[0] = 0.0f;
    inner_quad.uv[1] = 0.0f;
    inner_quad.uv[2] = 0.0f;
    inner_quad.uv[3] = 1.0f;
    inner_quad.uv[4] = 1.0f;
    inner_quad.uv[5] = 0.0f;
    inner_quad.uv[6] = 1.0f;
    inner_quad.uv[7] = 1.0f;

    vec_sub_ab(&a, &points[0], &D_L01_001E29C0);
    vec_sub_ab(&b, &points[1], &points[0]);
    func_0038CE90(&side, &b, &a);
    m0 = func_0038CEA8(&side);
    if (m0 != 0.0f) {
        m0 = 1.0f / m0;
    }
    func_0038CE20_0039AEB8(&side, &side, inner_width * m0);
    vec_add_ba(&inner_quad.m[0], &points[0], &side);
    vec_sub_ab(&inner_quad.m[1], &points[0], &side);

    for (i = 1; i < point_count - 1; i++) {
        vec_sub_ab(&a, &points[i], &D_L01_001E29C0);
        vec_sub_ab(&b, &points[i + 1], &points[i]);
        func_0038CE90(&side, &b, &a);
        m1 = func_0038CEA8(&side);
        if (m1 != 0.0f) {
            m1 = 1.0f / m1;
        }
        func_0038CE20_0039AEB8(&side, &side, inner_width * m1);
        vec_add_ba(&inner_quad.m[2], &points[i], &side);
        vec_sub_ab(&inner_quad.m[3], &points[i], &side);
        if (i == 1) {
            inner_quad.col[0] = inner_quad.col[1] = inner_color;
        } else if (i == point_count - 2) {
            inner_quad.col[2] = inner_quad.col[3] = inner_color;
        } else if (i == 2) {
            inner_quad.col[0] = inner_quad.col[1] = inner_rgba;
        }
        func_003D2DA0_0039AEB8(&inner_quad, 0, 0);
        inner_quad.m[0] = inner_quad.m[2];
        inner_quad.m[1] = inner_quad.m[3];
    }

    for (i = 0; i < point_count - 1; i++) {
        vec_sub_ab(&t, &points[i], &D_L01_001E29C0);
        vec_sub_ab(&u, &points[i + 1], &D_L01_001E29C0);
        l0 = func_0038CEA8(&t);
        l1 = func_0038CEA8(&u);
        if (l1 < l0) {
            if (l1 == 0.0f) {
                u = t;
            } else {
                func_0038CE20_0039AEB8(&u, &u, l0 / l1);
            }
        } else {
            if (l0 == 0.0f) {
                t = u;
            } else {
                func_0038CE20_0039AEB8(&t, &t, l1 / l0);
            }
        }
        vec_add_ba(&v, &D_L01_001E29C0, &t);
        vec_add_ab(&w, &D_L01_001E29C0, &u);
        vec_sub_ba(&b, &w, &v);
        func_0038CE20_0039AEB8(&s, &b, stretch);
        vec_sub_ab(&v, &v, &s);
        vec_add_ab(&w, &w, &s);
        vec_sub_ab(&c, &D_L01_001E29C0, &v);
        func_0038CE90(&side, &c, &b);
        len = func_0038CEA8(&side);
        if (len != 0.0f) {
            len = 1.0f / len;
        }
        func_0038CE20_0039AEB8(&r, &side, outer_width * len);
        vec_add_ba(&outer_quad.m[0], &v, &r);
        vec_sub_ab(&outer_quad.m[1], &v, &r);
        vec_add_ba(&outer_quad.m[2], &w, &r);
        vec_sub_ab(&outer_quad.m[3], &w, &r);
        if (i == 0) {
            outer_quad.col[0] = outer_quad.col[1] = outer_color;
        } else if (i == point_count - 2) {
            outer_quad.col[2] = outer_quad.col[3] = outer_color;
        } else if (i == 1) {
            outer_quad.col[0] = outer_quad.col[1] = outer_rgba;
        }
        func_003D2DA0_0039AEB8(&outer_quad, 0, 0);
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L01_0039AEB8 */

/* localdecomp:start func_L01_0039B478 */
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec4_0039B478;
#include "vu0.h"
typedef struct {
    u8 pad0[16]; vu0_v4 position;
    u8 state; u8 pad21[15]; u8 alpha; u8 pad31; s16 flags;
    u8 pad34[0x34]; u8 *vars; u8 pad6C[0x54];
    vu0_v4 c0, d0, e0;
} Obj_0039B478;
extern vu0_v4 D_L01_001E29C0;
extern u8 D_00142637[];
extern Ent_003985C0 D_L01_002C5600[];
extern s32 D_L01_001E205C;
extern f32 D_L01_001E2060;
extern s32 D_L01_001DE0F4;
extern s32 D_L01_001DE0F0_0039B478;
__asm__(".extern D_L01_001DE0F0_0039B478, 4");
__asm__(".extern D_L01_001DE0F4, 4");
extern u32 D_L01_001E2058;
extern f32 D_L01_001E2064;
/* Spawns a Nitro Launcher acid cloud (class 0x1898) at pos with its basis facing the camera, and
   returns it or 0. The weapon's upgrade level sets the number of arcs, points per arc, color and
   radius. */
Obj_0039B478 *func_L01_0039B478(vu0_q *pos, s32 owner, s32 arg2) {
    extern Obj_0039B478 *func_003C24B0_0039B478(s32, s32);
    extern void func_0038CF68_0039B478(void *, void *, f32);
    extern void func_003C5180(void *, void *, s32);
    extern void func_0038CE90(void *, void *, void *);
    extern s32 func_00382498(s32, s32);
    vu0_v4 to_camera, up;
    Obj_0039B478 *obj = func_003C24B0_0039B478(6296, 128);
    u8 *vars;
    s32 upgrade_level;
    u8 *weapon_row;
    f32 zero;
    if (obj) {
        vars = obj->vars;
        obj->alpha = 255;
        obj->flags = 255;
        obj->state = 0;
        *(s32 *)(vars + 4) = owner;
        *(s32 *)(vars + 8) = arg2;
        *(vu0_q *)&obj->position = *pos;
        obj->position.w = 1.0f;
        vec_sub_ab(&to_camera, &D_L01_001E29C0, &obj->position);
        func_0038CF68_0039B478((Vec4_0039B478 *)&to_camera, (Vec4_0039B478 *)&to_camera, 1.0f);
        func_003C5180(&obj->position, &up, 1);
        *(vu0_q *)&obj->c0 = *(vu0_q *)&to_camera;
        func_0038CE90(&obj->d0, &obj->c0, &up);
        func_0038CF68_0039B478((Vec4_0039B478 *)(&obj->d0), (Vec4_0039B478 *)(&obj->d0), 1.0f);
        func_0038CE90(&obj->e0, &obj->d0, &obj->c0);
        zero = 0.0f;
        obj->e0.w = zero;
        obj->d0.w = zero;
        obj->c0.w = zero;
        *(s32 *)vars = 25;
        D_L01_001E205C = 96;
        D_L01_001E2060 = 0.005f;
        weapon_row = (u8 *)(D_L01_002C5600 + D_00142637[0]);
        upgrade_level = weapon_row[1];
        if (upgrade_level == 1) {
            D_L01_001DE0F0_0039B478 = 8;
            D_L01_001DE0F4 = 8;
            D_L01_001E2058 = (func_00382498(180, 255) << 16) | 0x80000000;
            D_L01_001E2064 = 3.5f;
        } else if (upgrade_level == 2) {
            D_L01_001DE0F0_0039B478 = 12;
            D_L01_001DE0F4 = 12;
            D_L01_001E2058 = func_00382498(200, 255) | 0x800A4000;
            D_L01_001E2064 = 3.75f;
        } else if (upgrade_level >= 3) {
            D_L01_001DE0F0_0039B478 = 16;
            D_L01_001DE0F4 = 16;
            D_L01_001E2058 = 0x800000FF;
            D_L01_001E2064 = 4.0f;
        }
    }
    return obj;
}
/* localdecomp:end func_L01_0039B478 */

/* localdecomp:start func_L01_0039B6B8 */
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec4_0039B6B8;
#include "vu0.h"
extern f32 D_L01_001E2064;
extern s32 D_L01_001DE0F0;
__asm__(".extern D_L01_001DE0F0, 4");
extern u8 D_00142637[];
typedef struct { u8 pad[0x25C0]; u8 *moby; } Hero_0039B6B8;
extern Hero_0039B6B8 D_001A4BE0;
typedef struct { u8 pad[0x77]; u8 weapon; } Game_0039B6B8;
extern Game_0039B6B8 D_001425C0;
typedef struct { vu0_q vec; u8 rest[0x20]; } Damage_0039B6B8;
typedef struct { u8 pad[0x6C]; f32 damage; u8 tail[0x80]; } Weapon_0039B6B8;
extern Weapon_0039B6B8 D_L01_002C5600_0039B6B8;
typedef struct { u8 pad[0x9C]; s32 owner; u8 tail[0x10]; } Effect_0039B6B8;
extern Effect_0039B6B8 D_L01_002A1E70_0039B6B8;
extern u8 D_L01_001EEA80[];
extern u8 D_L01_002A1E70[];
extern vu0_q D_L01_001EAA20;
/* Update of a Nitro Launcher acid cloud. While its timer runs, from upgrade level 2 it arcs to
   and damages nearby enemies, throws an arc to a random point on its radius, and moves the arcs;
   when the timer ends it frees the arc slots and removes itself. */
void func_L01_0039B6B8(u8 *cloud)
{
    extern s32 func_L01_004CB2D8(void);
    extern void func_L01_004CAB30(void *,void *);
    extern s32 func_0038CAD0(s32 *);
    extern s32 func_003D4D00(void *,s32,void *,s32,f32);
    extern u8 *func_00382348(void *);
    extern void func_L01_004C7D98(void *,void *);
    extern void func_0038CF68(Vec4_0039B6B8 *,Vec4_0039B6B8 *,f32);
    extern void func_L01_0039BEF8(u8 *,void *,s32);
    extern void func_L01_00446760(void *,void *,s32,f32,void *);
    extern void func_L01_00446978(void *,void *);
    extern f32 func_00382538(void);
    extern void func_00382760(void *,f32,f32,f32);
    extern s32 func_003D3CB0(Vec4 *,s32 *,s32,s32,s32);
    extern void func_L01_0039C190(u8 *);
    extern void func_L01_0039B9F0(u8 *);
    extern void func_L01_00404A10(void (*)(u8 *),u8 *);
    extern void func_003C2880(void *);
    struct { vu0_q pos,offset,delta; Damage_0039B6B8 hit; } work;
    u8 *vars=*(u8 **)(cloud+0x68);
    s32 hit_count;
    u8 **hits;
    f32 yaw,pitch;
    s32 expired;
    s32 arc_count;
    if(func_L01_004CB2D8()) func_L01_004CAB30(cloud+0x10,cloud+0x10);
    expired=func_0038CAD0((s32 *)vars);
    arc_count=D_L01_001DE0F0;
    if (!expired) {
        hit_count=func_003D4D00(cloud+0x10,1,cloud,0,D_L01_001E2064);
        if(hit_count && (&D_L01_002C5600_0039B6B8)[D_001425C0.weapon].pad[1]>=2) {
            if(hit_count>0) {
            s32 remaining=hit_count;
            hits=(u8 **)D_L01_001EEA80;
            do {
                u8 *target_record=func_00382348(*hits);
                if(target_record && (*(u16 *)(*hits+0x34)&0x4000) && *hits!=D_001A4BE0.moby
                   && *hits && *(u8 **)(*hits+0x24) && (*(u8 **)(*hits+0x24))[0x46]==5) {
                    func_L01_004C7D98(cloud+0x10,&work.offset);
                    func_0038CF68((Vec4_0039B6B8 *)&work.offset,(Vec4_0039B6B8 *)&work.offset,*(f32 *)(target_record+0x10));
                    vec_add_ba(&work.pos,*hits+0x10,&work.offset);
                    func_L01_0039BEF8(cloud,&work.pos,4);
                    vec_sub_ba(&work.delta,*hits+0x10,cloud+0x10);
                    func_0038CF68((Vec4_0039B6B8 *)&work.delta,(Vec4_0039B6B8 *)&work.delta,1.5f);
                    func_0038CF68((Vec4_0039B6B8 *)((u8 *)&work.hit),(Vec4_0039B6B8 *)((u8 *)&work.hit),2.0f);
                    { Weapon_0039B6B8 *w=&(&D_L01_002C5600_0039B6B8)[D_001425C0.weapon]; func_L01_00446760(((u8 *)&work.hit),cloud,0x110000,w->damage*0.001f,&work.delta); }
                    *(vu0_q *)((u8 *)&work.hit)=work.delta;
                    *(s32 *)(((u8 *)&work.hit)+0x20)=1;
                    *(f32 *)(((u8 *)&work.hit)+0xC)=5627.9248046875f;
                    ((u8 *)&work.hit)[0x18]=5;
                    ((u8 *)&work.hit)[0x19]=3;
                    *(u16 *)(((u8 *)&work.hit)+0x1A)=*(u16 *)(*hits+0xAA);
                    func_L01_00446978(*hits,((u8 *)&work.hit));
                }
            } while(--remaining,hits++,remaining!=0);
            }
        }
        yaw=func_00382538();
        pitch=func_00382538();
        func_00382760(&work.pos,D_L01_001E2064,yaw,pitch);
        vec_add_ab(&work.pos,&work.pos,cloud+0x10);
        if(func_003D3CB0((Vec4 *)(cloud+0x10),(s32 *)&work.pos,0,(s32)cloud,0)) work.pos=D_L01_001EAA20;
        func_L01_0039BEF8(cloud,&work.pos,4);
        func_L01_0039C190(cloud);
        func_L01_00404A10(func_L01_0039B9F0,cloud);
    } else {
        
        s32 i;
        for(i=0;i<arc_count;i++) (&D_L01_002A1E70_0039B6B8)[i].owner=0;
        func_003C2880(cloud);
    }
}
/* localdecomp:end func_L01_0039B6B8 */

/* localdecomp:start func_L01_0039B9F0 */
extern u8 D_00142637[];
extern Ent_003985C0 D_L01_002C5600[];
extern s32 D_L01_001DE0F0;
extern u8 D_L01_002A1E70[];
extern s32 D_L01_001E205C;
extern f32 D_L01_001E2060;
__asm__(".extern D_L01_001DE0F0, 4");
/* Draw callback of an acid cloud: draws its arcs, a glow at the tip of each arc that has reached
   full length, and a central flash that grows and fades each frame. */
void func_L01_0039B9F0(u8 *cloud) {
    extern void func_L01_0039BD08(u8 *, u8 *);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
    s32 upgrade_level = D_L01_002C5600[D_00142637[0]].pad[1];
    u32 color = 0x3F7F0000;
    u32 halo_color = 0x103F0000;
    s32 i;
    u8 *arc;
    u8 *tip;
    f32 size;
    f32 rotation;
    u32 fade;
    u32 fade2;
    u32 alpha2;
    u32 alpha;
    if (upgrade_level == 2) {
        color = 0x3F204080;
        halo_color = 0x10102040;
    } else if (upgrade_level >= 3) {
        color = 0x3F00007F;
        halo_color = 0x1000003F;
    }
    for (i = 0; i < D_L01_001DE0F0; ++i) {
        arc = D_L01_002A1E70 + i * 0xB0;
        tip = arc + 0x30;
        if (*(u8 **)(tip + 0x6C) == cloud) {
            func_L01_0039BD08(cloud, arc);
            if (*(s32 *)(tip + 0x70) == 0) {
                size = func_003824E0(0.125f, 0.25f) * 5.0f;
                rotation = func_00382538();
                func_003D9508(tip, 0x39, color, 1, size, 1.25f, rotation);
                size = func_003824E0(0.0625f, 0.125f) * 5.0f;
                rotation = func_00382538();
                func_003D9508(tip, 0x39, 0x5F7F7F7F, 1, size, 1.24f, rotation);
                size = func_003824E0(0.15f, 0.35f) * 5.0f;
                func_003D9508(tip, 0xB, halo_color, 1, size, 1.23f, 0.0f);
            }
        }
    }
    alpha2 = (D_L01_001E205C + 20) << 24;
    alpha = D_L01_001E205C << 24;
    fade = alpha | 0xFF0032;
    fade2 = alpha2 | 0xFF0032;
    if (upgrade_level != 1) {
        if (upgrade_level == 2) {
            fade2 = alpha2 | 0x204080;
            fade = alpha | 0x204080;
        } else if (upgrade_level == 3) {
            fade2 = alpha2 | 0x1040FF;
            fade = alpha | 0x1040FF;
        }
    }
    func_003D9508(cloud + 0x10, 0x1A, fade2, 1, D_L01_001E2060, 0.5f, 0.0f);
    func_003D9508(cloud + 0x10, 0x3D, fade, 1, D_L01_001E2060, 0.5f, 0.0f);
    func_003D9508(cloud + 0x10, 0x3D, fade, 1, D_L01_001E2060 * 1.5f, 0.5f, 0.0f);
    D_L01_001E2060 += 0.3f;
    D_L01_001E205C -= 6;
    if (D_L01_001E205C < 0) D_L01_001E205C = 0;
}
/* localdecomp:end func_L01_0039B9F0 */

/* localdecomp:start func_L01_0039BD08 */
#include "vu0.h"
typedef struct {
    vu0_v4 start, end, from, to;
    u8 pad40[0x58];
    s32 level;
} Arc_0039BD08;
extern s32 D_L01_001DE0F4_0039BD08;
__asm__(".extern D_L01_001DE0F4_0039BD08, 4");
/* Draws one acid arc: samples a cubic curve between its two ends, jitters each point by 0.075,
   and draws a ribbon through them, brighter while the arc's release timer is 8 or more. */
void func_L01_0039BD08(u8 *owner, Arc_0039BD08 *arc) {
    extern void func_L01_00445208(void *, void *, void *, void *, void *, f32);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68_0039BD08(void *, void *, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_0039C560(u8 *, s32, void *, s32);
    vu0_v4 points[D_L01_001DE0F4_0039BD08 + 1];
    vu0_v4 from_control, to_control, jitter;
    s32 i;
    f32 t;
    for (i = 0; i < D_L01_001DE0F4_0039BD08; i++) {
        t = (f32)i / (D_L01_001DE0F4_0039BD08 - 1);
        from_control = arc->start;
        to_control = arc->end;
        vec_add_ba(&from_control, &from_control, &arc->from);
        vec_add_ba(&to_control, &to_control, &arc->to);
        func_L01_00445208(&points[i], &arc->from, &arc->to, &from_control, &to_control, t);
        jitter.w = 0.0f;
        jitter.x = func_003824E0(-1.0f, 1.0f);
        jitter.y = func_003824E0(-1.0f, 1.0f);
        jitter.z = func_003824E0(-1.0f, 1.0f);
        func_0038CF68_0039BD08(&jitter, &jitter, 0.075f);
        vec_add_ba(&points[i], &points[i], &jitter);
    }
    if (arc->level >= 8) {
        func_L01_0039C560(owner, func_00382498(64, 128), points, D_L01_001DE0F4_0039BD08 + 1);
    } else {
        func_L01_0039C560(owner, func_00382498(0, 64), points, D_L01_001DE0F4_0039BD08 + 1);
    }
}
/* localdecomp:end func_L01_0039BD08 */

/* localdecomp:start func_L01_0039BEF8 */
#include "vu0.h"
typedef int Q_0039BEF8 __attribute__((mode(TI)));
typedef struct { Q_0039BEF8 axis[2]; u8 pad[0x78]; s32 release; u8 *owner; s32 age, life, done, unused; } Effect_0039BEF8;
extern s32 D_L01_001DE0F0;
__asm__(".extern D_L01_001DE0F0, 4");
extern u8 D_L01_002A1E70[];
/* Takes the first free arc slot for owner: the arc runs from the owner to a point near end,
   spins with random angles and speeds, and lasts life frames plus a 17-frame release. */
void func_L01_0039BEF8(u8 *owner, Q_0039BEF8 *end, s32 life) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_L01_00443A18(f32, f32);
    s32 i;
    u8 *arc;
    for (i = 0; i < D_L01_001DE0F0; ++i) {
        arc = D_L01_002A1E70 + i * 0xB0;
        if (*(u8 **)(arc + 0x9C) == 0) {
            *(u8 **)(arc + 0x9C) = owner;
            *(Q_0039BEF8 *)(arc + 0x20) = *(Q_0039BEF8 *)(owner + 0x10);
            *(Q_0039BEF8 *)(arc + 0x40) = *end;
            *(f32 *)(arc + 0x20) += func_003824E0(-0.1f, 0.1f);
            *(f32 *)(arc + 0x24) += func_003824E0(-0.1f, 0.1f);
            *(f32 *)(arc + 0x28) += func_003824E0(-0.1f, 0.1f);
            *(f32 *)(arc + 0x50) = func_003824E0(-3.1415927f, 3.1415927f);
            *(f32 *)(arc + 0x54) = func_003824E0(-3.1415927f, 3.1415927f);
            *(f32 *)(arc + 0x58) = func_003824E0(-3.1415927f, 3.1415927f);
            *(f32 *)(arc + 0x74) = func_003824E0(-3.1415927f, 3.1415927f);
            *(f32 *)(arc + 0x78) = func_003824E0(-3.1415927f, 3.1415927f);
            *(f32 *)(arc + 0x7C) = func_003824E0(-3.1415927f, 3.1415927f);
            *(f32 *)(arc + 0x5C) = func_L01_00443A18(0.001f, 0.005f);
            *(f32 *)(arc + 0x60) = func_L01_00443A18(0.001f, 0.005f);
            *(f32 *)(arc + 0x64) = func_L01_00443A18(0.001f, 0.005f);
            *(f32 *)(arc + 0x80) = func_L01_00443A18(0.001f, 0.005f);
            *(f32 *)(arc + 0x84) = func_L01_00443A18(0.001f, 0.005f);
            *(f32 *)(arc + 0x88) = func_L01_00443A18(0.001f, 0.005f);
            *(f32 *)(arc + 0x68) = func_003824E0(3.25f, 4.75f);
            *(f32 *)(arc + 0x6C) = func_003824E0(3.25f, 4.75f);
            *(f32 *)(arc + 0x70) = func_003824E0(3.25f, 4.75f);
            *(f32 *)(arc + 0x8C) = func_003824E0(3.25f, 4.75f);
            *(f32 *)(arc + 0x90) = func_003824E0(3.25f, 4.75f);
            *(f32 *)(arc + 0x94) = func_003824E0(3.25f, 4.75f);
            { Effect_0039BEF8 *e = (Effect_0039BEF8 *)arc;
            e->done = 0;
            qzero(arc);
            e->age = life;
            qzero(arc + 0x10);
            e->life = life;
            e->release = 17; }
            break;
        }
    }
}
/* localdecomp:end func_L01_0039BEF8 */

/* localdecomp:start func_L01_0039C190 */
#include "vu0.h"
typedef struct {
    vu0_v4 axis1, axis2, pos, interp, end;
    f32 angle1[3], speed1[3], scale1[3];
    f32 angle2[3], speed2[3], scale2[3];
    s32 release_timer;
    u8 *owner;
    s32 age, life, done, pad;
} Effect_0039C190;
extern Effect_0039C190 D_L01_002A1E70_0039C190[];
extern s32 D_L01_001DE0F0;
__asm__(".extern D_L01_001DE0F0, 4");
/* Advances the arcs belonging to owner: keeps their start on the owner, jitters and spins them,
   moves each tip out along the arc as its age counts down, and frees the slot after the release
   timer. */
void func_L01_0039C190(u8 *owner) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_0038CDF8(vu0_v4 *, vu0_v4 *, vu0_v4 *, f32);
    extern s32 func_0038CAD0(s32 *);
    vu0_v4 span;
    s32 i;
    Effect_0039C190 *arc;
    for(i=0;i<D_L01_001DE0F0;i++) {
        arc=&D_L01_002A1E70_0039C190[i];
        if(arc->owner==owner) {
            arc->pos.x+=func_003824E0(-0.1f,0.1f);
            arc->pos.y+=func_003824E0(-0.1f,0.1f);
            arc->pos.z+=func_003824E0(-0.1f,0.1f);
            vec_sub_ba(&span,&arc->end,&arc->pos);
            *(vu0_q *)&arc->pos=*(vu0_q *)(owner+0x10);
            vec_add_ba(&arc->end,&arc->pos,&span);
            if(arc->age) {
                arc->angle1[0]=func_0038DAB8(arc->angle1[0],arc->speed1[0]*100.0f);
                arc->angle1[1]=func_0038DAB8(arc->angle1[1],arc->speed1[1]*100.0f);
                arc->angle1[2]=func_0038DAB8(arc->angle1[2],arc->speed1[2]*100.0f);
                arc->angle2[0]=func_0038DAB8(arc->angle2[0],arc->speed2[0]*100.0f);
                arc->angle2[1]=func_0038DAB8(arc->angle2[1],arc->speed2[1]*100.0f);
                arc->angle2[2]=func_0038DAB8(arc->angle2[2],arc->speed2[2]*100.0f);
            } else {
                arc->angle1[0]=func_0038DAB8(arc->angle1[0],arc->speed1[0]*50.0f);
                arc->angle1[1]=func_0038DAB8(arc->angle1[1],arc->speed1[1]*50.0f);
                arc->angle1[2]=func_0038DAB8(arc->angle1[2],arc->speed1[2]*50.0f);
                arc->angle2[0]=func_0038DAB8(arc->angle2[0],arc->speed2[0]*50.0f);
                arc->angle2[1]=func_0038DAB8(arc->angle2[1],arc->speed2[1]*50.0f);
                arc->angle2[2]=func_0038DAB8(arc->angle2[2],arc->speed2[2]*50.0f);
            }
            arc->axis1.x=func_0038D098(arc->angle1[0])*arc->scale1[0];
            arc->axis1.y=func_0038D0B0(arc->angle1[1])*arc->scale1[1];
            arc->axis1.z=-func_0038D0B0(arc->angle1[2])*arc->scale1[2];
            arc->axis2.x=func_0038D098(arc->angle2[0])*arc->scale2[0];
            arc->axis2.y=func_0038D0B0(arc->angle2[1])*arc->scale2[1];
            arc->axis2.z=-func_0038D0B0(arc->angle2[2])*arc->scale2[2];
            func_0038CDF8(&arc->interp,&arc->pos,&arc->end,1.0f-(f32)arc->age/(f32)arc->life);
            if(func_0038CAD0(&arc->age)) {
                if(!arc->done) arc->done=1;
                if(func_0038CAD0(&arc->release_timer)) arc->owner=0;
            }
        }
    }
}
/* localdecomp:end func_L01_0039C190 */

/* localdecomp:start func_L01_0039C498 */
/* Sets point count - 1 by continuing in a straight line from the two points before it. */
void func_L01_0039C498(vu0_v4 *points, s32 count) {
    vu0_v4 step;

    vec_sub_ab(&step, &points[count - 2], &points[count - 3]);
    vec_add_ab(&points[count - 1], &points[count - 2], &step);
}
/* localdecomp:end func_L01_0039C498 */

/* localdecomp:start func_L01_0039C4D8 */
/* Fills a textured quad record with its defaults: corners of a 2 by 2 square in the y-z plane,
   full-texture coordinates and the default GS register values. */
void func_L01_0039C4D8(u8 *quad)
{
    *(unsigned long *)(quad + 128) = 0xFF9000000260;
    *(unsigned long *)(quad + 112) = 0;
    *(f32 *)(quad + 80) = 0.0f;
    *(f32 *)(quad + 84) = 0.0f;
    *(f32 *)(quad + 88) = 1.0f;
    *(f32 *)(quad + 92) = 0.0f;
    *(f32 *)(quad + 96) = 0.0f;
    *(f32 *)(quad + 100) = 1.0f;
    *(f32 *)(quad + 104) = 1.0f;
    *(f32 *)(quad + 108) = 1.0f;
    *(f32 *)(quad + 8) = -1.0f;
    *(f32 *)(quad + 24) = 1.0f;
    *(f32 *)(quad + 40) = -1.0f;
    *(f32 *)(quad + 56) = 1.0f;
    *(f32 *)(quad + 4) = -1.0f;
    *(f32 *)(quad + 36) = 1.0f;
    *(f32 *)(quad + 52) = 1.0f;
    *(f32 *)(quad + 0) = 0.0f;
    *(f32 *)(quad + 16) = 0.0f;
    *(f32 *)(quad + 32) = 0.0f;
    *(f32 *)(quad + 48) = 0.0f;
    *(f32 *)(quad + 12) = 1.0f;
    *(f32 *)(quad + 28) = 1.0f;
    *(f32 *)(quad + 20) = -1.0f;
    *(f32 *)(quad + 44) = 1.0f;
    *(f32 *)(quad + 60) = 1.0f;
}
/* localdecomp:end func_L01_0039C4D8 */

/* localdecomp:start func_L01_0039C560 */
#include "vu0.h"
extern u32 D_L01_001E2058;
/* Draws a ribbon along count points as two strips of texture 43, a thin core and a wider one at
   a third of the brightness, scrolling the wider strip's texture by 0.33 per segment. It first
   extrapolates the last point. */
void func_L01_0039C560(s32 unused, s32 brightness, f32 (*points)[4], s32 count) {
    extern unsigned long func_00389598_0039C560(s32);
    extern void func_L01_0039C498_0039C560(f32 (*)[4], s32);
    extern void func_L01_0039C4D8_0039C560(f32 *);
    extern void func_0038CE20_0039C560(f32 *, f32 *, f32);
    extern void func_0038CF68_0039C560(f32 *, f32 *, f32);
    extern void func_0038CE90_0039C560(f32 *, f32 *, f32 *);
    extern void func_0038D028_0039C560(f32 *, f32 *, f32 *);
    extern void func_003D2DA0_0039C560(f32 *, s32, s32);
    f32 core_quad[36] __attribute__((aligned(16)));
    f32 halo_quad[36] __attribute__((aligned(16)));
    f32 axis[4] __attribute__((aligned(16)));
    f32 eye[4] __attribute__((aligned(16)));
    f32 side[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 core_edge[4] __attribute__((aligned(16)));
    f32 halo_edge[4] __attribute__((aligned(16)));
    s32 i;
    unsigned long texture;
    f32 u, v;
    f32 u_step;
    texture = func_00389598_0039C560(43);
    *(unsigned long *)(core_quad + 28) = 0;
    *(unsigned long *)(core_quad + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(core_quad + 34) = ((unsigned long)(u32)brightness << 32) | 104;
    *(s32 *)(core_quad + 17) = 0x7FFFFFFF;
    *(s32 *)(core_quad + 16) = 0x7FFFFFFF;
    *(unsigned long *)(core_quad + 30) = texture;
    texture = func_00389598_0039C560(43);
    *(unsigned long *)(halo_quad + 30) = texture;
    *(unsigned long *)(halo_quad + 28) = 0;
    *(unsigned long *)(halo_quad + 32) = 0x0000FF9000000260UL;
    *(unsigned long *)(halo_quad + 34) = ((unsigned long)(u32)(brightness / 3) << 32) | 104;
    *(vu0_q *)core_edge = 0;
    *(vu0_q *)halo_edge = 0;
    core_edge[2] = 0.04f;
    halo_edge[2] = 0.16f;
    *(s32 *)(core_quad + 17) = D_L01_001E2058;
    *(s32 *)(halo_quad + 16) = D_L01_001E2058;
    core_edge[3] = 1.0f; halo_edge[3] = 1.0f;
    func_L01_0039C498_0039C560(points, count);
    func_L01_0039C4D8_0039C560(core_quad);
    func_L01_0039C4D8_0039C560(halo_quad);
    core_quad[20]=0.0f; core_quad[21]=0.0f; core_quad[22]=0.0f; core_quad[23]=1.0f;
    core_quad[24]=1.0f; core_quad[25]=0.0f; core_quad[26]=1.0f; core_quad[27]=1.0f;
    halo_quad[20]=0.0f; halo_quad[21]=0.0f; halo_quad[22]=0.0f; halo_quad[23]=1.0f;
    halo_quad[24]=0.33f; halo_quad[25]=0.0f; halo_quad[26]=0.33f; halo_quad[27]=1.0f;
    /* axis, eye, side and pos are used together as the four rows of one matrix. */
    vec_sub_ba(axis, points[1], points[0]);
    func_0038CF68_0039C560(axis, axis, 1.0f);
    vec_sub_ab(eye, (f32 *)&D_L01_001E29C0, points[0]);
    func_0038CE90_0039C560(side, eye, axis);
    func_0038CF68_0039C560(side, side, 1.0f);
    func_0038CE90_0039C560(eye, axis, side);
    *(vu0_q *)pos = *(vu0_q *)points[0];
    *(vu0_q *)core_quad = *(vu0_q *)core_edge;
    func_0038CE20_0039C560(core_quad + 4, core_quad, -1.0f);
    func_0038D028_0039C560(core_quad, core_quad, axis);
    func_0038D028_0039C560(core_quad + 4, core_quad + 4, axis);
    *(vu0_q *)halo_quad = *(vu0_q *)halo_edge;
    func_0038CE20_0039C560(halo_quad + 4, halo_quad, -1.0f);
    func_0038D028_0039C560(halo_quad, halo_quad, axis);
    func_0038D028_0039C560(halo_quad + 4, halo_quad + 4, axis);
    for (i = 1; i < count - 1; i++) {
        *(vu0_q *)(core_quad + 8) = *(vu0_q *)core_edge;
        func_0038CE20_0039C560(core_quad + 12, core_quad + 8, -1.0f);
        *(vu0_q *)(halo_quad + 8) = *(vu0_q *)halo_edge;
        func_0038CE20_0039C560(halo_quad + 12, halo_quad + 8, -1.0f);
        vec_sub_ab(axis, points[i + 1], points[i]);
        func_0038CF68_0039C560(axis, axis, 1.0f);
        vec_sub_ab(eye, (f32 *)&D_L01_001E29C0, points[i]);
        func_0038CE90_0039C560(side, eye, axis);
        func_0038CF68_0039C560(side, side, 1.0f);
        func_0038CE90_0039C560(eye, axis, side);
        *(vu0_q *)pos = *(vu0_q *)points[i];
        func_0038D028_0039C560(core_quad + 8, core_quad + 8, axis);
        func_0038D028_0039C560(core_quad + 12, core_quad + 12, axis);
        func_0038D028_0039C560(halo_quad + 8, halo_quad + 8, axis);
        u_step = 0.33f;
        func_0038D028_0039C560(halo_quad + 12, halo_quad + 12, axis);
        *(s32 *)(core_quad + 19) = 0x7F7F7F7F;
        *(s32 *)(core_quad + 18) = 0x7F7F7F7F;
        *(s32 *)(halo_quad + 19) = D_L01_001E2058;
        *(s32 *)(halo_quad + 18) = D_L01_001E2058;
        func_003D2DA0_0039C560(core_quad, 0, 0);
        func_003D2DA0_0039C560(halo_quad, 0, 0);
        u = i * u_step;
        v = u + u_step;
        if (u >= 1.0f) { u -= 1.0f; v -= 1.0f; }
        halo_quad[20] = u; halo_quad[24] = v; halo_quad[22] = u; halo_quad[26] = v;
        *(vu0_q *)core_quad = *(vu0_q *)(core_quad + 8);
        *(vu0_q *)(core_quad + 4) = *(vu0_q *)(core_quad + 12);
        *(vu0_q *)halo_quad = *(vu0_q *)(halo_quad + 8);
        *(vu0_q *)(halo_quad + 4) = *(vu0_q *)(halo_quad + 12);
    }
}
/* localdecomp:end func_L01_0039C560 */

/* localdecomp:start func_L01_0039C9E0 */
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec4_0039E0C8;
typedef struct { u8 pad0[0x88]; f32 f88; } Hero_0039C9E0;
extern Hero_0039C9E0 D_001A4BE0_0039C9E0;
extern s32 D_L01_001D673C;
extern f32 D_L01_001DE0F8, D_L01_001DE0FC;
extern vu0_v4 D_L01_001EAA20_0039C9E0[];
extern u8 D_L01_001EEA80[];
__asm__(".extern D_L01_001DE0F8, 4");
__asm__(".extern D_L01_001DE0FC, 4");
typedef struct {
    vu0_v4 start, pos, vel;
    u8 *obj;
    s32 *local;
    s32 mode;
    f32 f3c, f40, f44;
    s32 w48, w4c;
    u8 pad50[8];
    s32 w58;
} Sweep_0039C9E0;
/* Update of the small Infecto-Bomb blob (class 0x1899): it flies with gravity and bounces,
   leaving particles, until it lands or hits something; in state 2 it plays its sound, damages
   what is in range, spawns a ring and gas clouds, and removes itself. */
void func_L01_0039C9E0(u8 *blob)
{
    extern s32 func_L01_004CB2D8(void);
    extern void func_L01_004CAB30(void *, void *);
    extern void func_L01_0039D2E0(u8 *);
    extern s32 func_00382468(s32);
    extern void func_L01_004C7D98(void *, void *);
    extern void func_0038CF68(Vec4_0039E0C8 *, Vec4_0039E0C8 *, f32);
    extern s32 func_003D3CB0(Vec4 *, s32 *, s32, s32, s32);
    extern void func_L01_0039D6E0(vu0_v4 *);
    extern void func_003C5180(void *, void *, s32);
    extern void func_L01_004CAC40(void *, void *);
    extern void func_L01_004C8688(s32, void *, s32);
    extern void func_L01_004C7D40(void *, void *, f32);
    extern s32 func_L01_004C7E70(void *, s32);
    extern u8 *func_00382348(void *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_003A52A0(s32, s32, void *);
    extern s32 func_003D4D00(void *, s32, void *, s32, f32);
    extern s32 func_003C4B50(void *);
    extern s32 func_L01_00446780(void *, void *, s32, f32, f32, f32, s32, s32, s32);
    extern f32 func_00382538(void);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382498(s32, s32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern u8 *func_L01_0046B288(void *, u32, u32, f32, f32, s32);
    extern void *func_L01_003016B0(void *, s32, f32, f32);
    extern void func_L01_0043B9E8(void *, s32, s32, s32);
    extern u8 *func_L01_00468678(void *, void *, s32, f32, f32);
    extern void func_00382580(void *, f32, f32);
    extern void func_L01_00466F50(void *, void *, s32, f32, f32);
    extern void func_L01_004C8668(s32);
    extern void func_003C2880(void *);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_L01_004471A8(void *, f32);
    u8 *vars = *(u8 **)(blob + 0x68);
    vu0_v4 previous_position;       /* sp+0x00 */
    s32 local[2];      /* sp+0x10 */
    vu0_v4 t;          /* sp+0x20 */
    Sweep_0039C9E0 sweep; /* sp+0x30 */
    vu0_v4 p90, pa0, pb0;
    u8 *target_record;
    s32 i, j, n, count;
    f32 angle, radius, c, d;

    if (func_L01_004CB2D8()) func_L01_004CAB30(blob + 0x10, blob + 0x10);
    switch (blob[0x20]) {
    case 0:
        blob[0x20] = 1;
    case 1: {
        func_L01_0039D2E0(blob);
        if (D_L01_001D673C == 0) {
            if (func_00382468(3) == 0) {
                func_L01_004C7D98(blob + 0x10, &t);
                func_0038CF68((Vec4_0039E0C8 *)&t, (Vec4_0039E0C8 *)&t, -5.0f);
                vec_add_ba(&t, blob + 0x10, &t);
                if (func_003D3CB0((Vec4 *)(blob + 0x10), (s32 *)&t, 6, (s32)D_001A4BE0.moby, 0))
                    func_L01_0039D6E0(&D_L01_001EAA20_0039C9E0[0]);
            }
        }
        previous_position = *(vu0_v4 *)(blob + 0x10);
        func_003C5180(&previous_position, &t, 1);
        vec_add_ba(blob + 0x10, blob + 0x10, vars);
        func_L01_004CAB30(blob + 0x10, blob + 0x10);
        func_L01_004CAC40(vars, vars);
        func_L01_004C8688(*(s32 *)(vars + 0x34), vars, 0);
        func_L01_004C7D40(blob + 0x10, vars, 0.0048f);
        local[0] = 0;
        local[1] = 0xCE3;
        sweep.start = previous_position;
        sweep.pos = *(vu0_v4 *)(blob + 0x10);
        sweep.vel = *(vu0_v4 *)vars;
        sweep.obj = blob;
        sweep.local = local;
        sweep.mode = 2;
        sweep.f3c = 0.25f;
        sweep.f40 = D_L01_001DE0F8;
        sweep.f44 = D_L01_001DE0FC;
        sweep.w48 = 0;
        sweep.w4c = 0;
        sweep.w58 = 0;
        if (func_L01_004C7E70(&sweep, -1) == 2) blob[0x20] = 2;
        *(vu0_v4 *)(blob + 0x10) = sweep.pos;
        *(vu0_v4 *)vars = sweep.vel;
        *(vu0_v4 *)(vars + 0x20) = sweep.start;
        if (sweep.obj != 0) {
            u8 kind = (*(u8 **)(sweep.obj + 0x24))[0x46];
            if (kind == 5 || kind == 9 || (*(u16 *)(sweep.obj + 0x34) & 0x4000)) {
                target_record = func_00382348(sweep.obj);
                func_L01_004C7D98(sweep.obj + 0x10, &pa0);
                p90 = *(vu0_v4 *)(blob + 0x10);
                if (target_record) {
                    func_0038CE20((f32 *)&pb0, (f32 *)&pa0, *(f32 *)(target_record + 0x10));
                    vec_add_ab(&p90, &p90, &pb0);
                }
                func_0038CE20((f32 *)&pa0, (f32 *)&pa0, -3.0f);
                blob[0x20] = 2;
                vec_add_ab(&pa0, &pa0, &p90);
                *(vu0_v4 *)(blob + 0x10) = D_L01_001EAA20_0039C9E0[0];
                *(vu0_v4 *)(vars + 0x20) = D_L01_001EAA20_0039C9E0[2];
                func_0038CF68((Vec4_0039E0C8 *)(vars + 0x20), (Vec4_0039E0C8 *)(vars + 0x20), 1.0f);
                if (func_003D3CB0((Vec4 *)&p90, (s32 *)&pa0, 6, (s32)sweep.obj, 0)) {
                    *(vu0_v4 *)(blob + 0x10) = D_L01_001EAA20_0039C9E0[0];
                    *(vu0_v4 *)(vars + 0x20) = D_L01_001EAA20_0039C9E0[2];
                    func_0038CF68((Vec4_0039E0C8 *)(vars + 0x20), (Vec4_0039E0C8 *)(vars + 0x20), 1.0f);
                }
            }
        }
        break;
    }
    case 2: {
        func_003A52A0(0, 0, blob);
        count = func_003D4D00(blob + 0x10, 0, blob, 0, 3.0f);
        {
            for (i = 0; i < count; i++) {
                target_record = func_00382348(((u8 **)D_L01_001EEA80)[i]);
                if (target_record == 0) continue;
                if (((u8 **)D_L01_001EEA80)[i] == 0) continue;
                if (*(u8 **)(((u8 **)D_L01_001EEA80)[i] + 0x24) == 0) continue;
                if ((*(u8 **)(((u8 **)D_L01_001EEA80)[i] + 0x24))[0x46] != 5) continue;
                if (((u8 **)D_L01_001EEA80)[i] == D_001A4BE0.moby) continue;
                if (*(s16 *)(((u8 **)D_L01_001EEA80)[i] + 0xAA) == 0x188A) continue;
                if (*(s16 *)(((u8 **)D_L01_001EEA80)[i] + 0xAA) == 0x1886) continue;
                if (func_003C4B50(((u8 **)D_L01_001EEA80)[i]) == 0) target_record[0x2F] = 1;
            }
        }
        func_L01_00446780(blob, blob + 0x10, 0x8000000, 1.5f, 1.0f, 1.0f, 0, 1, 0);
        if (D_L01_001D673C == 0) {
            for (i = 1; i >= 0; i--) {
                f32 angle, radius, c, d;
                s32 n;
                angle = func_00382538();
                radius = func_003824E0(0.0f, 0.6f);
                c = func_003824E0(0.0f, 1.5f);
                d = func_003824E0(1.5f, 5.5f);
                n = func_00382498(100, 160);
                t.x = func_0038D098(angle) * radius;
                t.y = func_0038D0B0(angle) * radius;
                t.z = 0.0f;
                vec_add_ba(&t, &t, blob + 0x10);
                func_L01_0046B288(&t, 0x30305020, 0x182810, c, d, n);
            }
        }
        {
            void *ring = func_L01_003016B0(blob + 0x10, 5, func_003824E0(2.0f, 2.5f), 1.04f);
            if (ring) func_L01_0043B9E8(ring, 0x52, 0xD1, 5);
        }
        for (j = 0; j < 1; j++) {
            u8 *particle;
            func_L01_004C7D98(blob + 0x10, &t);
            func_0038CF68((Vec4_0039E0C8 *)&t, (Vec4_0039E0C8 *)&t, -1.0f);
            vec_add_ba(&t, blob + 0x10, &t);
            *(vu0_q *)&sweep.pos = 0;
            sweep.pos.x = func_003824E0(-1.0f, 1.0f);
            sweep.pos.y = func_003824E0(-1.0f, 1.0f);
            sweep.pos.z = func_003824E0(0.5f, 1.0f);
            *(vu0_q *)&sweep.start = *(vu0_q *)&sweep.pos;
            func_0038CF68((Vec4_0039E0C8 *)&sweep.start, (Vec4_0039E0C8 *)&sweep.start, func_003824E0(0.004f, 0.012000001f));
            particle = func_L01_00468678(&t, &sweep.start, 0x8810D162, func_003824E0(0.05f, 0.15f) * 210000.0f, D_001A4BE0_0039C9E0.f88 + 1.0f);
            if (particle) particle[3] = 0x44;
        }
        if (func_00382468(3) == 0) {
            func_00382580(&t, 0.01f, 0.03f);
            func_0038CE20((f32 *)&t, (f32 *)&t, 4.0f);
            func_L01_00466F50(blob + 0x10, &t, 0x4005A182, -1.0f, -0.012f);
        }
        if (D_L01_001D673C == 0) {
            for (i = 0; i < 1; i++) {
                u8 *particle;
                angle = func_00382538();
                radius = func_003824E0(0.0f, 2.5f);
                c = func_003824E0(0.0f, 1.5f);
                d = func_003824E0(3.0f, 5.0f);
                n = func_00382498(100, 160);
                t.x = func_0038D098(angle) * radius;
                t.y = func_0038D0B0(angle) * radius;
                t.z = 0.0f;
                vec_add_ba(&t, &t, blob + 0x10);
                particle = func_L01_0046B288(&t, 0x5005D152, 0x5D152, c, d, n);
                if (particle) particle[3] = 0x44;
            }
        }
        func_L01_004C8668(*(s32 *)(vars + 0x34));
        func_003C2880(blob);
        return;
    }
    }
    *(f32 *)(blob + 0xF0) = func_0038DAB8(*(f32 *)(blob + 0xF0), *(f32 *)(vars + 0x10));
    *(f32 *)(blob + 0xF4) = func_0038DAB8(*(f32 *)(blob + 0xF4), *(f32 *)(vars + 0x14));
    func_L01_004471A8(blob, 0.2f);
    if (*(f32 *)(blob + 0x10) < 2.0f || *(f32 *)(blob + 0x10) > 1021.0f ||
        *(f32 *)(blob + 0x14) < 2.0f || *(f32 *)(blob + 0x14) > 1021.0f ||
        *(f32 *)(blob + 0x18) < 2.0f || *(f32 *)(blob + 0x18) > 1021.0f) {
        func_L01_004C8668(*(s32 *)(vars + 0x34));
        func_003C2880(blob);
    }
}
/* localdecomp:end func_L01_0039C9E0 */

/* localdecomp:start func_L01_0039D2E0 */
#include "vu0.h"
extern u8 *D_L01_002210F4[], *D_L01_0022123C[], *D_L01_00221120[];
/* Spawns the particles a flying Infecto blob sheds: three kinds of sprite and a spark, each with
   a one in three chance per frame. */
void func_L01_0039D2E0(u8 *blob)
{
    extern s32 func_00382468(s32);
    extern s32 func_00382498(s32, s32);
    extern void func_00382580(void *, f32, f32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern u8 *func_L01_004713C8(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_L01_004C7D98(void *, void *);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(Vec4_0039E0C8 *, Vec4_0039E0C8 *, f32);
    extern void func_L01_00466F50(void *, void *, s32, f32, f32);
    vu0_v4 position;
    vu0_v4 velocity;
    vu0_v4 offset;
    s32 spin;
    u8 *particle;
    vu0_v4 direction;
    if (func_00382468(3) == 0) {
        s32 life;
        func_00382580(&velocity, 0.035f, 0.05f);
        func_0038CE20((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, blob + 0x10);
        life = func_00382498(10, 30);
        life *= 5;
        life += 2;
        life /= 6;
        spin = func_00382498(-1, -3);
        particle = func_L01_004713C8(&position, &velocity, life, 0x5A182, spin, 64, 0, 84000.0f, 189000.0f, 0.009600000455975533f, 0);
        if (particle) {
            particle[3] = func_00382468(2) ? 0x48 : 0x44;
            particle[2] = *D_L01_002210F4[0];
        }
    }
    if (func_00382468(3) == 0) {
        s32 life;
        func_00382580(&velocity, 0.01f, 0.04f);
        func_0038CE20((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, blob + 0x10);
        life = func_00382498(10, 30);
        life *= 5;
        life += 2;
        life /= 6;
        spin = func_00382498(-1, -3);
        particle = func_L01_004713C8(&position, &velocity, life, 0x5A182, spin, 64, 0, 63000.00390625f, 42000.0f, 0.009600000455975533f, 0);
        if (particle) {
            particle[3] = func_00382468(2) ? 0x48 : 0x44;
            particle[2] = *D_L01_0022123C[0];
        }
    }
    if (func_00382468(3) == 0) {
        s32 life;
        func_00382580(&velocity, 0.01f, 0.03f);
        func_0038CE20((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, blob + 0x10);
        life = func_00382498(10, 30);
        life *= 5;
        life += 2;
        life /= 6;
        spin = func_00382498(-1, -3);
        particle = func_L01_004713C8(&position, &velocity, life, 0x5A182, spin, 64, 0, 63000.00390625f, 21000.0f, 0.009600000455975533f, 0);
        if (particle) {
            particle[3] = func_00382468(2) ? 0x48 : 0x44;
            particle[2] = *D_L01_00221120[0];
        }
    }
    if (func_00382468(3) == 0) {
        s32 life;
        func_00382580(&velocity, 0.01f, 0.03f);
        func_0038CE20((f32 *)&offset, (f32 *)&velocity, 20.0f);
        vec_add_ab(&position, &offset, blob + 0x10);
        func_L01_004C7D98(blob + 0x10, &direction);
        func_0038CF68((Vec4_0039E0C8 *)&direction, (Vec4_0039E0C8 *)&direction, -func_003824E0(0.01f, 0.05f));
        func_L01_00466F50(&position, &direction, 0x4005A182, -1.0f, -0.006000000052154064f);
    }
}
/* localdecomp:end func_L01_0039D2E0 */

/* localdecomp:start func_L01_0039D6E0 */
#include "vu0.h"
/* Puts a gas cloud particle at a random point within 0.6 units of position. */
void func_L01_0039D6E0(vu0_v4 *position) {
    extern f32 func_00382538(void);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_00382498(s32, s32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern u8 *func_L01_0046B288(void *, u32, u32, f32, f32, s32);
    vu0_v4 offset;
    f32 angle, radius, size, life;
    s32 alpha;
    u8 *particle;
    s32 i=0;
    do {
        i--;
        angle=func_00382538();
        radius=func_003824E0(0.0f,0.6f);
        size=func_003824E0(0.0f,1.5f);
        life=func_003824E0(1.0f,5.0f);
        alpha=func_00382498(100,160);
        offset.x=func_0038D098(angle)*radius;
        offset.y=func_0038D0B0(angle)*radius;
        offset.z=0.0f;
        vec_add_ba(&offset,&offset,position);
        particle=func_L01_0046B288(&offset,0x5005C162,0x0005C162,size,life,alpha);
        if(particle) particle[3]=0x44;
    } while(i>=0);
}
/* localdecomp:end func_L01_0039D6E0 */

/* localdecomp:start func_L01_0039D818 */
/* Spawns a small Infecto-Bomb blob (class 0x1899) at position with the given velocity and a
   random spin, and returns it or 0. */
u8 *func_L01_0039D818(void *owner, void *position, void *velocity) {
    extern u8 *func_003C24B0(s32, s32);
    extern f32 func_003824E0(f32, f32);
    extern s32 func_L01_004C85C8(void *, s32, f32, f32, f32);
    extern void func_003C7C38(void *);
    u8 *blob = func_003C24B0(0x1899, 0x80);
    u8 *vars;
    if (blob) {
        blob[0x20] = 0;
        blob[0x30] = *(u16 *)(blob + 0x32) = 255;
        vars = *(u8 **)(blob + 0x68);
        *(s128_003985C0 *)(blob + 0x10) = *(s128_003985C0 *)position;
        *(s128_003985C0 *)vars = *(s128_003985C0 *)velocity;
        blob[0x23] = 40;
        *(f32 *)(blob + 0x2c) = 0.0125f;
        *(f32 *)(vars + 0x10) = func_003824E0(0.062831856f, 0.12566371f);
        *(f32 *)(vars + 0x14) = func_003824E0(0.062831856f, 0.12566371f);
        *(void **)(vars + 0x30) = owner;
        *(s32 *)(vars + 0x18) = 0;
        *(s32 *)(vars + 0x34) = func_L01_004C85C8(blob, 0, 1.0f, 1.0f, 1.0f);
        func_003C7C38(blob);
    }
    return blob;
}
/* localdecomp:end func_L01_0039D818 */

LINKER_REMNANT("asm/levels", func_L01_0039D930);

/* localdecomp:start func_L01_0039D938 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x18];
    u8 *object;
    u8 pad1c[0xc];
    f32 height;
} Collision_0039D938;
extern Collision_0039D938 D_L01_001EAA00_0039D938;
extern f32 D_L01_001EAA28_0039D938[];
/* Keeps a pickup resting on the ground: follows a moving platform it is on, finds the floor from
   0.5 above to 1 below, and falls with growing speed (at most 0.3 per frame) until it lands. Off
   the loaded level chunk it changes to state 5 instead. */
void func_L01_0039D938(u8 *moby)
{
    extern s32 func_L01_0044C108(void *);
    extern void func_L01_004450F0(void *, s32, s32);
    extern void func_L01_0044C998(void *, void *, void *, void *, void *, void *);
    extern void func_003C5278(Vec4 *, Vec4 *, Vec4 *, f32);
    extern s32 func_003D3CB0(Vec4 *, s32 *, s32, s32, s32);
    extern s32 func_003C4B50(void *);
    extern s32 func_003C4D58(void *);
    extern void func_L01_0044CB18(void *, void *, void *, void *, void *, void *);
    Vec4 line_top, line_bottom, zero;
    u8 *vars = *(u8 **)(moby + 0x68);
    Vec4 *position = (Vec4 *)(moby + 0x10);
    s32 hit_floor = 0;
    f32 floor_z;
    if (!func_L01_0044C108(position)) {
        func_L01_004450F0(moby, 5, -1);
        return;
    }
    if (*(void **)(vars + 0xc)) {
        qzero(&zero);
        func_L01_0044C998(moby, *(void **)(vars + 0xc), vars + 0x60, &zero, position, &zero);
    }
    line_top = *position;
    func_003C5278(position, &line_top, &line_top, -0.5f);
    line_bottom = line_top;
    func_003C5278(position, &line_bottom, &line_bottom, 1.5f);
    if (func_003D3CB0(&line_top, (s32 *)&line_bottom, 2, (s32)moby, 0)) {
        hit_floor = 1;
        floor_z = D_L01_001EAA28_0039D938[0];
    } else {
        floor_z = line_bottom.v[2];
    }
    if (hit_floor && D_L01_001EAA00_0039D938.object) {
        if (func_003C4B50(D_L01_001EAA00_0039D938.object)) {
            *(f32 *)(vars + 0x10) = *(f32 *)(D_L01_001EAA00_0039D938.object + 0x10);
            *(f32 *)(moby + 0x10) = *(f32 *)(vars + 0x10);
            *(f32 *)(vars + 0x14) = *(f32 *)(D_L01_001EAA00_0039D938.object + 0x14);
            *(f32 *)(moby + 0x14) = *(f32 *)(vars + 0x14);
            *(f32 *)(moby + 0x18) = D_L01_001EAA00_0039D938.height;
            *(Vec4 *)(vars + 0x10) = *(Vec4 *)(moby + 0x10);
            func_003C5278((Vec4 *)(moby + 0x10), (Vec4 *)(vars + 0x10), (Vec4 *)(vars + 0x10), -0.5f);
        } else if (!*(void **)(vars + 0xc) && func_003C4D58(D_L01_001EAA00_0039D938.object)) {
            void *hit = D_L01_001EAA00_0039D938.object;
            *(void **)(vars + 0xc) = hit;
            func_L01_0044CB18(moby, hit, moby + 0x10, moby + 0xf0, vars + 0x60, &zero);
        }
    }
    if (*(f32 *)(moby + 0x18) <= floor_z) {
        *(f32 *)(moby + 0x18) = floor_z;
        moby[0xbc] = 0;
        *(s32 *)(vars + 0x40) = 0;
    } else {
        moby[0xbc] = 1;
        if (*(void **)(vars + 0xc)) *(f32 *)(vars + 0x68) -= *(f32 *)(vars + 0x40);
        else *(f32 *)(moby + 0x18) -= *(f32 *)(vars + 0x40);
        *(f32 *)(vars + 0x40) += 0.00392f;
        *(f32 *)(vars + 0x40) = *(f32 *)(vars + 0x40) > 0.3f ? 0.3f : *(f32 *)(vars + 0x40);
    }
}
/* localdecomp:end func_L01_0039D938 */

/* localdecomp:start func_L01_0039DB90 */
extern vu0_v4 D_L01_001E29C0;
extern f32 D_001A4EC0[];
extern f32 D_L01_001DE19C, D_L01_001DE1A0, D_L01_001DE1B4, D_L01_001DE1B8;
extern s32 D_L01_001DE1A4, D_L01_001DE1A8, D_L01_001DE1AC, D_L01_001DE1B0;
__asm__(".extern D_L01_001DE19C, 4");
__asm__(".extern D_L01_001DE1A0, 4");
__asm__(".extern D_L01_001DE1B4, 4");
__asm__(".extern D_L01_001DE1B8, 4");
__asm__(".extern D_L01_001DE1A4, 4");
__asm__(".extern D_L01_001DE1A8, 4");
__asm__(".extern D_L01_001DE1AC, 4");
__asm__(".extern D_L01_001DE1B0, 4");
/* Spawns two drifting particles at the moby, moving at a random angle around the line to the
   camera; a pvar flag picks the color. */
void func_L01_0039DB90(u8 *moby) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern s32 func_00382468(s32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_0038D890_0039DB90(vu0_v4 *, vu0_v4 *, vu0_v4 *, f32);
    extern void func_L01_0046C470(void *, void *, s32, f32, s32, s32, s32, s32, s32);
    vu0_v4 to_camera, side_velocity, velocity;
    u8 *vars;
    s32 color;
    vec_sub_ab(&to_camera, &D_L01_001E29C0, moby + 0x10);
    vars=*(u8 **)(moby+0x68);
    func_0038CE20((f32 *)&side_velocity, D_001A4EC0, func_003824E0(D_L01_001DE19C * 0.020000001f, D_L01_001DE1A0 * 0.020000001f));
    func_0038D890_0039DB90((vu0_v4 *)&velocity, (vu0_v4 *)&side_velocity, (vu0_v4 *)&to_camera, func_00382538());
    if (vars[0x47]) color = D_L01_001DE1B0;
    else color = D_L01_001DE1A8;
    func_L01_0046C470(moby+0x10, &velocity, color, D_L01_001DE1B4, D_L01_001DE1A4, func_00382468(255)&255, 1, 64, 0);
    func_L01_0046C470(moby+0x10, &velocity, D_L01_001DE1AC, D_L01_001DE1B8, D_L01_001DE1A4, func_00382468(255)&255, 1, 64, 0);
}
/* localdecomp:end func_L01_0039DB90 */

/* localdecomp:start func_L01_0039DCB8 */
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec4_0039DCB8;
#include "vu0.h"
extern vu0_v4 D_L01_001E29C0;
extern f32 D_L01_001DE1D8[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE1D8, 4");
extern f32 D_L01_001DE1E8[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE1E8, 4");
extern f32 D_L01_001DE1F8[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE1F8, 4");
extern s32 D_L01_001DE1BC, D_L01_001DE1C0;
extern s32 D_L01_001DE1C4, D_L01_001DE1C8;
extern s32 D_L01_001DE1CC, D_L01_001DE1D0;
extern s32 D_L01_001DE16C;
extern u8 *D_L01_00221098_0039DCB8[];
__asm__(".extern D_L01_001DE1BC, 4");
__asm__(".extern D_L01_001DE1C0, 4");
__asm__(".extern D_L01_001DE1C4, 4");
__asm__(".extern D_L01_001DE1C8, 4");
__asm__(".extern D_L01_001DE1CC, 4");
__asm__(".extern D_L01_001DE1D0, 4");
__asm__(".extern D_L01_001DE16C, 4");
typedef struct {
    u8 pad[0x47];
    u8 flag;
    s16 time[4];
    f32 angle[4];
} State_0039DCB8;

/* Draws up to four stacked, spinning glow particles in front of the moby, one per running timer
   in its pvars, changing color and fading as each timer runs. Returns 1 while any of them still
   has 41 or more frames left. */
s32 func_L01_0039DCB8(u8 *moby) {
    extern void func_0038CF68_0039DCB8(void *, void *, f32);
    extern s32 func_0038CB00(void *);
    extern s32 func_0038DBD8(s32, s32, f32);
    extern u8 *func_L01_0046C2E8(void *, s32, s32, s32, s32, s32, s32, s32, f32);
    Vec4_0039DCB8 ring_position;
    Vec4_0039DCB8 ring_step;
    s32 still_fresh;
    State_0039DCB8 *vars;
    s32 i;
    s32 x;
    s32 color;
    s32 alpha;
    s32 alpha_bits;
    f32 spin;
    f32 base_z;
    f32 progress;
    f32 fade;
    f32 blend;
    u8 *particle;

    vars = *(State_0039DCB8 **)(moby + 0x68);
    vec_sub_ab(&ring_position, &D_L01_001E29C0, moby + 0x10);
    func_0038CF68_0039DCB8(&ring_position, &ring_position, -0.3f);
    still_fresh = 0;
    func_0038CF68_0039DCB8(&ring_step, &ring_position, 0.1f);
    vec_add_ba(&ring_position, &ring_position, moby + 0x10);
    base_z = ring_position.v[2];
    for (i = 0; i < 4; i++) {
        if (func_0038CB00(&vars->time[i]) != 0) {
            continue;
        }
        spin = vars->angle[i] + D_L01_001DE1D8[i];
        if (vars->time[i] >= 0x29) {
            still_fresh = 1;
        }
        vars->angle[i] = spin;
        if (255.0f <= spin) {
            vars->angle[i] = spin - 255.0f;
        } else if (spin <= 0.0f) {
            vars->angle[i] = spin + 255.0f;
        }
        blend = fabs_asm(0.5f - (f32)(0xD4 - vars->time[i]) / 212.0f);
        if (vars->flag != 0) {
            color = func_0038DBD8(D_L01_001DE1C4, D_L01_001DE1C8, blend);
        } else {
            color = func_0038DBD8(D_L01_001DE1BC, D_L01_001DE1C0, blend);
        }
        x = D_L01_001DE1D0;
        progress = 1.0f - (f32)vars->time[i] / (f32)((D_L01_001DE16C * 5 + 2) / 6);
        alpha = color >> 24;
        ring_position.v[2] = base_z + D_L01_001DE1F8[i];
        fade = 1.0f - progress;
        alpha = (s32)((f32)alpha * fade);
        alpha_bits = alpha << 24;
        particle = func_L01_0046C2E8(&ring_position, alpha_bits | (color & 0xFFFFFF),
                              (u8)(s32)vars->angle[i], x, 0, 2, 1, 0,
                              D_L01_001DE1E8[i] * progress);
        if (particle != 0) {
            particle[2] = *D_L01_00221098_0039DCB8[0xF8 / 4];
        }
        particle = func_L01_0046C2E8(&ring_position, alpha_bits | 0xFFFFFF,
                              (u8)(s32)vars->angle[i], D_L01_001DE1D0, D_L01_001DE1CC, 2, 1, 0,
                              D_L01_001DE1E8[i] * (progress * 0.7f));
        if (particle != 0) {
            particle[2] = *D_L01_00221098_0039DCB8[0xF8 / 4];
        }
        vec_add_ab(&ring_position, &ring_position, &ring_step);
    }
    return still_fresh;
}
/* localdecomp:end func_L01_0039DCB8 */

/* localdecomp:start func_L01_0039E018 */
extern void func_0038D890_0039E018(void *, void *, void *, f32);
extern void func_0038CF68_0039E018(void *, void *, f32);
extern u8 D_L01_001E2080_0039E018[8];

/* Writes to out the world position of one orb: its orbit direction turned about the pvar axis,
   scaled to the orb's radius in state 2, added to the orbit center and raised by the bob height. */
void func_L01_0039E018(u8 *moby, f32 *out, s32 orb) {
    vu0_v4 offset;
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *orb_particle;

    func_0038D890_0039E018(&offset, D_L01_001E2080_0039E018 + orb * 16, vars + 0x20, *(f32 *)(vars + 0x2C));
    orb_particle = *(u8 **)(vars + (orb << 2) + 0x30);
    if (orb_particle != 0 && moby[0x20] == 2) {
        func_0038CF68_0039E018(&offset, &offset, *(f32 *)(orb_particle + 0x28));
    }
    vec_add_ab(out, vars + 0x10, &offset);
    out[2] += *(f32 *)vars;
}
/* localdecomp:end func_L01_0039E018 */

/* localdecomp:start func_L01_0039E0C8 */
extern void func_0038D890(Vec4_0039E0C8 *, Vec4_0039E0C8 *, Vec4_0039E0C8 *, f32);
extern void func_0038CF68(Vec4_0039E0C8 *, Vec4_0039E0C8 *, f32);
extern u8 D_L01_001E2080_0039E0C8[8] __asm__("D_L01_001E2080");
extern u8 D_L01_001E20B0_0039E0C8[8] __asm__("D_L01_001E20B0");
__asm__(".extern D_L01_001DE100, 4");
__asm__(".extern D_L01_001DE128, 4");
extern f32 D_L01_001DE100;
extern f32 D_L01_001DE128;

/* Turns each orb's orbit direction about its own axis by one step and restores its length. */
void func_L01_0039E0C8(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 i;
    Vec4_0039E0C8 *orbit_dirs = (Vec4_0039E0C8 *)D_L01_001E2080_0039E0C8;
    Vec4_0039E0C8 *orbit_axes = (Vec4_0039E0C8 *)D_L01_001E20B0_0039E0C8;

    for (i = 0; i < vars[0xA]; i++) {
        func_0038D890(&orbit_dirs[i], &orbit_dirs[i], &orbit_axes[i], D_L01_001DE100);
        func_0038CF68(&orbit_dirs[i], &orbit_dirs[i], D_L01_001DE128);
    }
}
/* localdecomp:end func_L01_0039E0C8 */

/* localdecomp:start func_L01_0039E158 */

extern void func_003C5278(Vec4 *, Vec4 *, Vec4 *, f32);
extern s32 func_003D3CB0(Vec4 *, s32 *, s32, s32, s32);
extern s32 D_001A4CC0[];

/* Returns 1 when nothing blocks the line from half a unit above the moby to a point in the hero
   record (+0xE0). */
s32 func_L01_0039E158(u8 *moby) {
    Vec4 from;
    from = *(Vec4 *)(moby + 16);
    func_003C5278((Vec4 *)(moby + 16), &from, &from, -0.5f);
    return func_003D3CB0(&from, D_001A4CC0, 18, 0, 0) == 0;
}
/* localdecomp:end func_L01_0039E158 */
