#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L01_004C3500 */
#include "vu0.h"
extern s32 hero_state_us[];
__asm__(".extern D_001A71A4, 16");
extern s32 game_mode_current_us;
__asm__(".extern D_L01_001D6694, 16");
extern s32 D_L01_001DFBC0_004C3500;
__asm__(".extern D_L01_001DFBC0_004C3500, 16");
extern u32 landing_marker_colors_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DB038, 8");
/*
 * The two spinning landing-marker quads at position, facing direction, scaled by scale; colours
 * from colors[i] or the default table, texture by mode and quad.
 */
void landing_marker_draw_us(u8 *position, u8 *direction, f32 scale, u32 *colors, s32 mode) {
    extern s32 hero_move_to_status(void);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 angle_wrap_us(f32);
    extern void matrix_from_angles_us(void *, void *);
    extern void mat4_multiply_us(void *, void *, void *);
    extern long fx_tex0_us(s32);
    extern void vec_scale_us(vu0_v4 *, vu0_v4 *, f32);
    extern void fx_quad_draw_us(void *, void *, s32);
    LandingMarkerQuad w;
    vu0_v4 matrix[4], spinmatrix[4];
    vu0_v4 angles, spin;
    vu0_v4 *dir=(vu0_v4 *)direction;
    s32 i, j, level;
    f32 angle;
    level=hero_state_us[0];
    if ((u32)(level-23)<2 || level==27 || level==25 || level==26 || level==116) return;
    if (hero_move_to_status()) return;
    if (game_mode_current_us==2) return;
    for (i=0;i<2;i++) {
        angles.x=angle_add_us(-fast_atan2_us(sqrt_asm(dir->x*dir->x+dir->z*dir->z),dir->y),1.5707963705062866f);
        angles.y=fast_atan2_us(dir->z,dir->x);
        angles.z=0;
        angles.w=0;
        spin.x=0;
        angle=angle_wrap_us((f32)(D_L01_001DFBC0_004C3500%180)*6.2831854820251465f/180.0f);
        if ((u8)i&1) angle=-angle;
        spin.y=angle;
        spin.z=0;
        spin.w=0;
        matrix_from_angles_us(spinmatrix,&spin);
        matrix_from_angles_us(matrix,&angles);
        mat4_multiply_us(matrix,matrix,spinmatrix);
        *(vu0_q *)&matrix[3]=*(vu0_q *)position;
        if (!colors) {
            for (j=3;j>=0;j--) w.color[j]=landing_marker_colors_us[i];
        } else {
            { u32 *p=w.color; for (j=3;j>=0;j--) *p++=colors[i]; }
        }
        if(mode) w.texture=fx_tex0_us((u8)(i&1) ? 87 : 88);
        else w.texture=fx_tex0_us((u8)(i&1) ? 18 : 17);
        w.tag=0xFF9000000260;
        w.prim=0x8000000044;
        w.zero=0;
        w.v[0].x=-1; w.v[0].y=0; w.v[0].z=1; w.v[0].w=1;
        w.v[1].x=1; w.v[1].y=0; w.v[1].z=1; w.v[1].w=1;
        w.v[2].x=-1; w.v[2].y=0; w.v[2].z=-1; w.v[2].w=1;
        w.v[3].x=1; w.v[3].y=0; w.v[3].z=-1; w.v[3].w=1;
        vec_scale_us(&w.v[0],&w.v[0],scale);
        vec_scale_us(&w.v[1],&w.v[1],scale);
        vec_scale_us(&w.v[2],&w.v[2],scale);
        vec_scale_us(&w.v[3],&w.v[3],scale);
        w.uv[0][0]=0; w.uv[0][1]=1;
        w.uv[1][0]=1; w.uv[1][1]=1;
        w.uv[2][0]=0; w.uv[2][1]=0;
        w.uv[3][0]=1; w.uv[3][1]=0;
        fx_quad_draw_us(&w,matrix,1);
    }
}
/* localdecomp:end func_L01_004C3500 */
