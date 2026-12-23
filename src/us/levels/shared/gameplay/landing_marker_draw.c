#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004C70A8 (src/levels/shared/L01_004C6618.c). */
#include "common.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_004C4AD8;
#include "vu0.h"


/* localdecomp:start func_L01_004C3500 */
#include "vu0.h"
typedef int Q_004C70A8 __attribute__((mode(TI)));
typedef struct {
    Vec4_004C4AD8 v[4];
    u32 color[4];
    f32 uv[4][2];
    unsigned long zero, texture, tag, prim;
} LandingMarkerQuad;
extern s32 hero_state_us[];
__asm__(".extern D_001A71A4, 16");
extern s32 game_mode_current_us;
__asm__(".extern D_L01_001D6694, 16");
extern s32 D_L01_001DFBC0_004C3500;
__asm__(".extern D_L01_001DFBC0_004C3500, 16");
extern u32 landing_marker_colors_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DB038, 8");
/* landing_marker_draw: the two spinning landing-marker quads at position, facing direction,
   scaled by scale; colours from colors[i] or the default table, texture by mode and quad. */
void landing_marker_draw_us(u8 *position, u8 *direction, f32 scale, u32 *colors, s32 mode) {
    extern s32 hero_move_to_status(void);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00389410(f32);
    extern void func_00388BF0(void *, void *);
    extern void func_00388F08(void *, void *, void *);
    extern long func_00384EC0(s32);
    extern void func_003886E8(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void func_003CD830(void *, void *, s32);
    LandingMarkerQuad w;
    Vec4_004C4AD8 matrix[4], spinmatrix[4];
    Vec4_004C4AD8 angles, spin;
    Vec4_004C4AD8 *dir=(Vec4_004C4AD8 *)direction;
    s32 i, j, level;
    f32 angle;
    level=hero_state_us[0];
    if ((u32)(level-23)<2 || level==27 || level==25 || level==26 || level==116) return;
    if (hero_move_to_status()) return;
    if (game_mode_current_us==2) return;
    for (i=0;i<2;i++) {
        angles.x=func_00389380(-func_00388A28(sqrt_asm(dir->x*dir->x+dir->z*dir->z),dir->y),1.5707963705062866f);
        angles.y=func_00388A28(dir->z,dir->x);
        angles.z=0;
        angles.w=0;
        spin.x=0;
        angle=func_00389410((f32)(D_L01_001DFBC0_004C3500%180)*6.2831854820251465f/180.0f);
        if ((u8)i&1) angle=-angle;
        spin.y=angle;
        spin.z=0;
        spin.w=0;
        func_00388BF0(spinmatrix,&spin);
        func_00388BF0(matrix,&angles);
        func_00388F08(matrix,matrix,spinmatrix);
        *(Q_004C70A8 *)&matrix[3]=*(Q_004C70A8 *)position;
        if (!colors) {
            for (j=3;j>=0;j--) w.color[j]=landing_marker_colors_us[i];
        } else {
            { u32 *p=w.color; for (j=3;j>=0;j--) *p++=colors[i]; }
        }
        if(mode) w.texture=func_00384EC0((u8)(i&1) ? 87 : 88);
        else w.texture=func_00384EC0((u8)(i&1) ? 18 : 17);
        w.tag=0xFF9000000260;
        w.prim=0x8000000044;
        w.zero=0;
        w.v[0].x=-1; w.v[0].y=0; w.v[0].z=1; w.v[0].w=1;
        w.v[1].x=1; w.v[1].y=0; w.v[1].z=1; w.v[1].w=1;
        w.v[2].x=-1; w.v[2].y=0; w.v[2].z=-1; w.v[2].w=1;
        w.v[3].x=1; w.v[3].y=0; w.v[3].z=-1; w.v[3].w=1;
        func_003886E8(&w.v[0],&w.v[0],scale);
        func_003886E8(&w.v[1],&w.v[1],scale);
        func_003886E8(&w.v[2],&w.v[2],scale);
        func_003886E8(&w.v[3],&w.v[3],scale);
        w.uv[0][0]=0; w.uv[0][1]=1;
        w.uv[1][0]=1; w.uv[1][1]=1;
        w.uv[2][0]=0; w.uv[2][1]=0;
        w.uv[3][0]=1; w.uv[3][1]=0;
        func_003CD830(&w,matrix,1);
    }
}
/* localdecomp:end func_L01_004C3500 */
