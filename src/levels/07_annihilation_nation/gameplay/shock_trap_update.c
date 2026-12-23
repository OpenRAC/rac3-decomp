#include "common.h"

/* localdecomp:start func_L07_003D7048 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero D_001A4BE0;
extern s32 D_001D545C;
extern u8 D_0014275B[];
extern f32 D_L07_001DA978;
extern f32 D_L07_002F3630[];
extern s32 D_L07_001D66B0;
__asm__(".extern D_L07_001D66B0, 16");
__asm__(".extern D_001D545C, 4");
__asm__(".extern D_0014275B, 16");
__asm__(".extern D_L07_001DA978, 4");
/* Update for a flipping electric floor trap. It flips over between hidden (state 1) and live
   (state 2) as pvars byte 8 requests; while live it draws the shock rings, throws sparks and
   damages a hero standing on it. */
void func_L07_003D7048(u8 *moby) {
    extern void func_L07_003D7350(u8 *);
    extern void func_L01_004450F0(void *, s32, s32);
    extern s32 func_L01_004561B8(void *);
    extern void func_003A52A0(s32, s32, void *);
    extern void func_L01_00404808(void (*)(void *), void *);
    extern void func_L07_003D7628(void *);
    extern s32 func_00382468(s32);
    extern void func_L07_003D7520(void *, void *, s32);
    extern void func_L07_003D7AD0(void *);
    extern f32 func_L01_0040E570(void *, void *);
    extern s32 func_L01_0041A4F0(void);
    extern void func_L01_00446A70(void *, void *, s32, void *, void *, f32);
    extern void func_L01_004AA760(s32, void *);
    extern f32 func_003C3BE8(f32, f32, f32);
    extern void func_003C7C38(void *);
    vu0_v4 spark_position;
    u8 *pvars;
    struct Hero *hero;
    func_L07_003D7350(moby);
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0: break;
    case 1:
        if (pvars[8] == 2) func_L01_004450F0(moby, 4, -1);
        break;
    case 2:
        if (func_L01_004561B8(moby)) func_003A52A0(1, 4, moby);
        if (moby[0x31]) {
            func_L01_00404808(func_L07_003D7628, moby);
            if (func_00382468(10) == 0) {
                func_L07_003D7520(moby, &spark_position, func_00382468(12));
                func_L07_003D7AD0(&spark_position);
            }
        }
        if (func_L01_0040E570(moby + 0x10, &D_001A4BE0.pos) < 9.0f) {
            hero = &D_001A4BE0;
            if (fabs_asm(*(f32 *)(moby + 0x18) - hero->pos.z) < 0.75f) {
            f32 damage;
            s32 level;
            if (func_L01_0041A4F0()) {
                level = D_001D545C;
                if (level == 7 && D_0014275B[0]) damage = D_L07_001DA978;
                else damage = D_L07_002F3630[level];
            } else damage = 1.0f;
            func_L01_00446A70(hero->hero_moby, moby, 1,
                              &D_L07_001D66B0, &D_L07_001D66B0, damage);
        }
        }
        if (pvars[8] == 1) {
            func_L01_004AA760(1, moby);
            func_L01_004450F0(moby, 5, -1);
        }
        break;
    case 3: break;
    case 4:
        if (func_L01_004561B8(moby)) func_003A52A0(0, 4, moby);
        *(f32 *)(pvars + 0x14) += 0.012f;
        if (*(f32 *)(pvars + 0x14) >= 1.0f) {
            *(f32 *)(pvars + 0x14) = 1.0f;
            func_L01_004AA760(0, moby);
            func_L01_004450F0(moby, 2, -1);
        }
        *(f32 *)(moby + 0xF0) = func_003C3BE8(3.1415927f, 0.0f, *(f32 *)(pvars + 0x14));
        *(f32 *)(*(u8 **)(pvars + 0x10) + 0xF0) = *(f32 *)(moby + 0xF0);
        func_003C7C38(*(void **)(pvars + 0x10));
        break;
    case 5:
        if (func_L01_004561B8(moby)) func_003A52A0(0, 4, moby);
        *(f32 *)(pvars + 0x14) -= 0.012f;
        if (*(f32 *)(pvars + 0x14) <= 0.0f) {
            *(f32 *)(pvars + 0x14) = 0.0f;
            func_L01_004AA760(0, moby);
            func_L01_004450F0(moby, 1, -1);
        }
        *(f32 *)(moby + 0xF0) = func_003C3BE8(3.1415927f, 0.0f, *(f32 *)(pvars + 0x14));
        *(f32 *)(*(u8 **)(pvars + 0x10) + 0xF0) = *(f32 *)(moby + 0xF0);
        func_003C7C38(*(void **)(pvars + 0x10));
        break;
    }
}
/* localdecomp:end func_L07_003D7048 */

/* localdecomp:start func_L07_003D7350 */
typedef int Quad_003D7350 __attribute__((mode(TI)));
extern u8 D_L07_001DE890;
__asm__(".extern D_L07_001DE890, 1");
extern s32 D_L07_002A3740[];
extern s32 D_L07_002A38C0[];
extern f32 D_L07_002A3A40[][2];
/* On the first frame builds the index, color and texture coordinate tables shared by the ring
   strips (once), spawns the trap's second half (class 0x1D2D) and resets the trap. */
void func_L07_003D7350(u8 *moby)
{
    extern u8 *func_003C24B0(s32, s32);
    extern void func_003C7C38(void *);
    extern void func_L07_003D74A0(u8 *);
    u8 *pvars;
    u8 *child;
    s32 i;
    if (moby[0x20] == 0) {
        pvars = *(u8 **)(moby + 0x68);
        if (!D_L07_001DE890) {
            for (i = 0; i < 96; i++) {
                D_L07_002A3740[i] = -1;
                D_L07_002A38C0[i] = 0x20FF8000;
                D_L07_002A3A40[i][0] = (i & 2) >> 1;
                D_L07_002A3A40[i][1] = i & 1;
            }
            D_L07_001DE890 = 1;
        }
        child = func_003C24B0(0x1D2D, 0x80);
        if (child) {
            u8 *model = *(u8 **)(child + 0x24);
            child[0x31] = 1;
            *(u16 *)(child+0x32) = *(u16 *)(moby+0x32);
            child[0x30] = moby[0x30];
            *(unsigned long *)(child+0x38) = *(unsigned long *)(moby+0x38);
            *(f32 *)(child+0x2C) = *(f32 *)(model+0x24) * 1.6f;
            *(Quad_003D7350 *)(child+0x10) = *(Quad_003D7350 *)(moby+0x10);
            *(Quad_003D7350 *)(child+0xF0) = *(Quad_003D7350 *)(moby+0xF0);
            func_003C7C38(child);
        }
        *(u8 **)(pvars+0x10) = child;
        *(void (**)(u8 *))(pvars+4) = func_L07_003D74A0;
        func_L07_003D74A0(moby);
    }
}
/* localdecomp:end func_L07_003D7350 */

/* localdecomp:start func_L07_003D74A0 */
extern f32 func_003C3BE8(f32, f32, f32);
extern void func_003C7C38(void *);
extern void func_L01_004AA760(s32, void *);
extern void func_L01_004450F0(void *, s32, s32);

/* Resets the trap: flip progress 0 (angle pi on both halves), sounds stopped, requested stage 1
   and state 1. */
void func_L07_003D74A0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 angle;

    *(s32 *)(pvars + 0x14) = 0;
    angle = func_003C3BE8(3.1415927f, *(f32 *)(pvars + 0x14), *(f32 *)(pvars + 0x14));
    *(f32 *)(moby + 0xF0) = angle;
    *(f32 *)(*(u8 **)(pvars + 0x10) + 0xF0) = angle;
    func_003C7C38(*(void **)(pvars + 0x10));
    func_L01_004AA760(1, moby);
    pvars[8] = 1;
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L07_003D74A0 */

/* localdecomp:start func_L07_003D7520 */
#include "vu0.h"
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003D7520;
/* Writes to out_ one of the trap's spark points: indices 0 to 5 lie on a ring of radius 1.2, 6
   and up on a ring of radius 2.5, both 0.45 above the trap. */
void func_L07_003D7520(void *moby_ptr,void *out_position,s32 point_index) {
    u8 *moby = moby_ptr;
    V_003D7520 *out = out_position;
    extern f32 func_0038DB48(f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    V_003D7520 offset;
    s32 ring;
    u8 segment;
    f32 angle, radius, base, step;
    step=0.5235988f;
    if(point_index>=6) { segment=point_index-6;ring=1; }
    else { segment=point_index;ring=0; }
    base=(f32)segment;
    base+=base;
    base+=(f32)ring;
    angle=func_0038DB48(*(f32 *)(moby+0xf8)+step*base);
    radius=1.2f;
    if(ring) radius=2.5f;
    offset.x=func_0038D098(angle)*radius;
    offset.y=func_0038D0B0(angle)*radius;
    offset.z=0;
    vec_add_ab(out, moby + 16, &offset);
    out->z+=0.45f;
}
/* localdecomp:end func_L07_003D7520 */

/* localdecomp:start func_L07_003D7628 */
extern void func_L07_003D7680(void *, f32, f32, s32);

/* Draws the trap's two electric hexagons, the outer one of radius 2.5 and the inner one of
   radius 1.2 turned by 30 degrees. */
void func_L07_003D7628(void *moby) {
    func_L07_003D7680(moby, 2.5f, 0.0f, 8);
    func_L07_003D7680(moby, 1.2f, 0.5235988f, 6);
}
/* localdecomp:end func_L07_003D7628 */

/* localdecomp:start func_L07_003D7680 */
#include "vu0.h"
extern vu0_v4 D_L07_002A2DC0[];
extern vu0_v4 D_L07_001E1EC0[];
extern f32 D_L07_002A2E40[][3];
extern f32 D_L07_002A32C0[][3];
extern s32 D_L07_002A3740[], D_L07_002A38C0[];
extern f32 D_L07_002A3A40[][2];
/* Draws one jittering electric hexagon around a moby: each of the 6 sides has count points,
   built into a thin strip and a glow strip eight times as wide, both facing the camera. */
void func_L07_003D7680(void *moby_ptr, f32 radius, f32 angle_offset, s32 points_per_side)
{
    extern f32 func_0038DAB8(f32,f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern void func_0038CE20(void *,void *,f32);
    extern void func_0038CE90(void *,void *,void *);
    extern void func_0038CF68(void *,void *,f32);
    extern void func_003C4C18(void *,f32);
    extern long func_00389598(s32);
    extern void func_003A9440(s32,long);
    extern void func_0038C750(void);
    extern void func_003D3A24(s32,void *,void *,void *,s32);
    vu0_v4 center, previous, next, step, view, normal, temp;

    s32 side = 0;
    s32 i, j, k;
    s32 vertex_count=0;
    f32 angle, inverse_segments;
    u8 *moby=moby_ptr;
    *(vu0_q *)&center=*(vu0_q *)(moby+0x10);
    center.z+=0.45f;
    angle=func_0038DAB8(*(f32 *)(moby+0xF8),angle_offset);
    inverse_segments=1.0f/(points_per_side-1);
    previous.x=func_0038D098(angle)*radius;
    previous.y=func_0038D0B0(angle)*radius;
    previous.z=0.0f;
    vec_add_ab(&previous,&center,&previous);
    do {
        angle=func_0038DAB8(angle,1.0471976f);
        next.x=func_0038D098(angle)*radius;
        next.y=func_0038D0B0(angle)*radius;
        next.z=0.0f;
        vec_add_ba(&next,&center,&next);
        vec_sub_ab(&step,&next,&previous);
        func_0038CE20(&step,&step,inverse_segments);
        *(vu0_q *)&D_L07_002A2DC0[0]=*(vu0_q *)&previous;
        for(j=1;j<points_per_side;j++) {
            if(j==(points_per_side-1)) *(vu0_q *)&D_L07_002A2DC0[j]=*(vu0_q *)&next;
            else vec_add_ab(&D_L07_002A2DC0[j],&D_L07_002A2DC0[j-1],&step);
        }
        for(k=1;k<(points_per_side-1);k++) func_003C4C18(&D_L07_002A2DC0[k],0.11f);
        for(i=0;i<points_per_side;i++) {
            if(i!=0 || vertex_count==0) {
                vec_sub_ab(&view,D_L07_001E1EC0,&D_L07_002A2DC0[i]);
                func_0038CE90(&normal,&step,&view);
                func_0038CF68(&normal,&normal,0.02f);
                vec_add_ba(&temp,&D_L07_002A2DC0[i],&normal);
                D_L07_002A2E40[vertex_count][0]=temp.x; D_L07_002A2E40[vertex_count][1]=temp.y; D_L07_002A2E40[vertex_count][2]=temp.z;
                vec_sub_ab(&temp,&D_L07_002A2DC0[i],&normal);
                D_L07_002A2E40[vertex_count+1][0]=temp.x; D_L07_002A2E40[vertex_count+1][1]=temp.y; D_L07_002A2E40[vertex_count+1][2]=temp.z;
                func_0038CE20(&normal,&normal,8.0f);
                vec_add_ba(&temp,&D_L07_002A2DC0[i],&normal);
                D_L07_002A32C0[vertex_count][0]=temp.x; D_L07_002A32C0[vertex_count][1]=temp.y; D_L07_002A32C0[vertex_count][2]=temp.z;
                vec_sub_ab(&temp,&D_L07_002A2DC0[i],&normal);
                D_L07_002A32C0[vertex_count+1][0]=temp.x; D_L07_002A32C0[vertex_count+1][1]=temp.y; D_L07_002A32C0[vertex_count+1][2]=temp.z;
                vertex_count+=2;
            }
        }
        *(vu0_q *)&previous=*(vu0_q *)&next;
        side++;
    } while(side<6);
    func_003A9440(6,func_00389598(0x2B));
    func_003A9440(8,0);
    func_003A9440(0x42,0x8000000048L);
    func_0038C750();
    func_003D3A24(vertex_count,D_L07_002A2E40,D_L07_002A3740,D_L07_002A3A40,1);
    func_003A9440(6,func_00389598(0x2B));
    func_0038C750();
    func_003D3A24(vertex_count,D_L07_002A32C0,D_L07_002A38C0,D_L07_002A3A40,1);
}
/* localdecomp:end func_L07_003D7680 */
