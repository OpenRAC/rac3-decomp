#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001d6740.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e1090.h"
#include "names/levels/single/d_l01_001e1098.h"
#include "names/levels/single/d_l01_001e10d0.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001e29e0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/gameplay/water_tile_find.h"

typedef struct {
    u8 pad[80];
} Ent_4C4520;
typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    s32 w4;
    s32 w8;
    s32 w12;
    s32 w16;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w32;
    s32 w36;
    s32 w40;
    s32 w44;
    s32 w48;
    s32 w52;
    s32 w56;
    s32 w60;
    s32 owner;
    char pad44[0x50 - 0x44];
} Slot;
typedef struct {
    u8 pad[64];
    s32 handle;
    u8 pad2[12];
} JointLayerSlot;
typedef struct {
    s32 w0;
    s32 w4;
    s32 pad8[2];
} TargetClaim;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Unk24FA60;
typedef int u128_4C4A18 __attribute__((mode(TI)));
typedef struct {
    u128_4C4A18 pos;
    f32 x10;
    f32 x14;
    f32 x18;
    u8 *x1C;
} ProjectileCurve;
typedef struct {
    u8 pad0[872];
    s16 x368;
    u8 pad36A[8790];
    u8 *x25C0;
} S_4C4A18;
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4_004C4AD8;
typedef struct {
    u8 p0[0x10];
    Vec4_004C4AD8 x10;
} O_004C4AD8;
typedef struct {
    u8 p0[0xE0];
    Vec4_004C4AD8 xE0;
} P_004C4AD8;
typedef struct {
    Vec4_004C4AD8 x0;
    f32 x10;
    f32 x14;
    f32 x18;
    O_004C4AD8 *x1C;
} T_004C4AD8;
typedef struct {
    u8 p0[0x368];
    s16 x368;
    u8 p36A[0x25C0 - 0x36A];
    P_004C4AD8 *x25C0;
} S_004C4AD8;
typedef struct { u8 a; u8 b; u8 pad[238]; } Ent_004C4F88;
typedef struct {
    u8 pad0[4608];
    s32 f4608;
    u8 pad4612[36];
    s32 item_in_hand;
} HeroHeldItemView;
typedef struct {
    u8 pad0[28];
    s32 f28;
} Ent_004C5038;
typedef struct {
    u8 pad0[16];
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C[20];
    u8 b30;
    u8 pad31[3];
    u16 h34;
    u8 pad36[98];
    s32 f98;
} DisplayMoby;
typedef struct {
    u8 pad0[336];
    s16 unk150;
    s16 unk152;
} ScreenSize;
typedef struct { u8 pad[336]; s16 a; s16 b; } Ent_004C6A70;
typedef struct {
    int a[64];
    int b[64];
    int c[8];
    int n220;
    int n224;
    int n228;
} MobyList;

LINKER_REMNANT("asm/levels", func_L01_004C6618);

/* localdecomp:start func_L01_004C6620 */
typedef struct {
    s32 x,y,z;
    u16 width,height;
} WaterTileBounds;
typedef struct {
    f32 x,y;
    u8 pad8[0x1E - 8];
    u16 mask;
    u8 pad20[0x1190-0x20];
} Sector_004C6620;
__asm__(".extern D_L01_001E1098, 16");
extern s32 water_tile_count[] __attribute__((section(".sdata")));
extern WaterTileBounds *water_tile_bounds;
__asm__(".extern D_L01_001E1090, 16");
extern Sector_004C6620 *water_tiles;
__asm__(".extern D_L01_001DAEA8, 16");
extern f32 water_grid_offset_x[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAEB0, 16");
extern f32 water_cell_width[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAEAC, 16");
extern f32 water_grid_offset_y[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAEB4, 16");
extern f32 water_cell_height[] __attribute__((section(".sdata")));
/* Returns the index of the water tile under the point (x, y, z), or -1. A tile counts when the
   point lies in its box (world units times 1024, 2048 deep) and its 16-bit mask has the bit set
   for the 4x4-cell block the point falls in. */
s32 water_tile_find(f32 x,f32 y,f32 z)
{
    s32 iy=(s32)(y*1024.0f);
    s32 iz=(s32)(z*1024.0f);
    s32 ix=(s32)(x*1024.0f);
    s32 i=0;
    WaterTileBounds *box=water_tile_bounds;
    Sector_004C6620 *tile;
    if (water_tile_count[0]>0) {
    f32 offsetX=water_grid_offset_x[0];
    f32 scaleX=water_cell_width[0];
    f32 offsetY=water_grid_offset_y[0];
    f32 scaleY=water_cell_height[0];
    tile=water_tiles;
    do {
        if (ix>=box->x && iy>=box->y && iz>=box->z && ix<box->x+box->width && iy<box->y+box->height && iz<box->z+2048) {
            s32 cx=(s32)((x-(tile->x+offsetX))/scaleX);
            s32 cy=(s32)((y-(tile->y+offsetY))/scaleY);
            if ((s32)(tile->mask & (u16)(1U<<(((cx>>2)&3)|(cy&12)))) > 0) return i;
        }
        i++;tile++;box++;
    } while(i<water_tile_count[0]);
    }
    return -1;
}
/* localdecomp:end func_L01_004C6620 */

LINKER_REMNANT("asm/levels", func_L01_004C6788);

/* localdecomp:start func_L01_004C67A0 */
#include "vu0.h"
typedef struct {
    f32 grid[16][16];
    f32 s[16];
    f32 e[16];
    f32 n[16];
    f32 w[16];
    f32 n2[16];
    f32 w2[16];
    f32 c[6];
    u8 pad598[0x28];
} WaterLayer;
typedef struct {
    f32 x, y, z;
    u8 nb[8];
    u8 pad14[0x3C];
    WaterLayer b[3];
} WaterTile;
extern s32 water_write_layer __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAE80, 4");
extern s32 water_read_layer __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAE88, 4");

/* Disturbs the height grids of the water tiles within radius (in cells) of (x, y), by strength
   divided by the distance. With add set the value is added to the current layer; otherwise it is
   written to the other layer only where it is the larger wave. Edge cells are copied into the
   borders of the neighboring tiles (255 means no neighbor). */
void water_grid_disturb(WaterTile *tile, s32 count, s32 add, f32 x, f32 y, f32 radius, f32 strength) {
    WaterTile *tiles = tile;
    s32 row, col;
    s32 tile_index;

    for (tile_index = 0; tile_index < count; tile_index++, tile++) {
        f32 oy;
        f32 cy = (y - (tile->y + water_grid_offset_x[1])) / water_grid_offset_x[3];
        f32 cx = (x - (tile->x + water_grid_offset_x[0])) / water_grid_offset_x[2];
        s32 ymin = (s32)(cy - radius);
        s32 ymax = (s32)(cy + radius);
        s32 xmin = (s32)(cx - radius);
        s32 xmax = (s32)(cx + radius);
        if (ymin < 0) ymin = 0;
        if (ymax > 15) ymax = 15;
        if (xmax > 15) xmax = 15;
        if (xmin < 0) xmin = 0;
        oy = tile->y + water_grid_offset_x[1] + water_grid_offset_x[3] * ymin;
        for (row = ymin; row <= ymax; row++) {
            f32 ox = tile->x + water_grid_offset_x[0] + water_grid_offset_x[2] * xmin;
            for (col = xmin; col <= xmax; col++) {
                f32 dist_sq = (x - ox) * (x - ox) + (y - oy) * (y - oy);
                f32 value;
                if (dist_sq < 1.0f) value = strength;
                else value = strength / sqrt_asm(dist_sq);
                if (add == 0) {
                    f32 old = tile->b[water_write_layer].grid[row][col];
                    if (fabs_asm(value) < fabs_asm(old)) value = old;
                } else {
                    value += tile->b[water_read_layer].grid[row][col];
                }
                tile->b[water_write_layer].grid[row][col] = value;
                if (row < 2 && tile->nb[0] != 255) {
                    if (row == 0) tiles[tile->nb[0]].b[water_write_layer].n[col] = tile->b[water_write_layer].grid[0][col];
                    else tiles[tile->nb[0]].b[water_write_layer].n2[col] = tile->b[water_write_layer].grid[row][col];
                }
                if (col < 2 && tile->nb[1] != 255) {
                    if (col == 0) tiles[tile->nb[1]].b[water_write_layer].w[row] = tile->b[water_write_layer].grid[row][0];
                    else tiles[tile->nb[1]].b[water_write_layer].w2[row] = tile->b[water_write_layer].grid[row][col];
                }
                if (row == 15 && tile->nb[2] != 255) tiles[tile->nb[2]].b[water_write_layer].s[col] = tile->b[water_write_layer].grid[row][col];
                if (col == 15 && tile->nb[3] != 255) tiles[tile->nb[3]].b[water_write_layer].e[row] = tile->b[water_write_layer].grid[row][col];
                if (tile->nb[4] != 255) {
                    if (col == 0 && row == 0) tiles[tile->nb[4]].b[water_write_layer].c[3] = tile->b[water_write_layer].grid[0][0];
                    if (col == 1 && row == 0) tiles[tile->nb[4]].b[water_write_layer].c[4] = tile->b[water_write_layer].grid[0][1];
                    if (col == 0 && row == 1) tiles[tile->nb[4]].b[water_write_layer].c[5] = tile->b[water_write_layer].grid[1][0];
                }
                if (tile->nb[5] != 255 && col == 15 && row == 0) tiles[tile->nb[5]].b[water_write_layer].c[2] = tile->b[water_write_layer].grid[0][15];
                if (tile->nb[6] != 255 && col == 0 && row == 15) tiles[tile->nb[6]].b[water_write_layer].c[1] = tile->b[water_write_layer].grid[15][0];
                if (tile->nb[7] != 255 && col == 15 && row == 15) tiles[tile->nb[7]].b[water_write_layer].c[0] = tile->b[water_write_layer].grid[15][15];
                ox += water_grid_offset_x[2];
            }
            oy += water_grid_offset_x[3];
        }
    }
}
/* localdecomp:end func_L01_004C67A0 */

/* localdecomp:start func_L01_004C6D40 */
typedef struct {
    f32 grid[16][16];
    u8 pad400[0x80];
    f32 edgeY[16];
    f32 edgeX[16];
    u8 pad500[0x8C];
    f32 corner;
    u8 pad590[0x30];
} Layer_004C6D40;
typedef struct {
    f32 x, y, z;
    u8 padC[0x50 - 0xC];
    Layer_004C6D40 cells[3];
    u8 pad[0x1190 - 0x50 - 3 * 0x5C0];
} Tile_004C6D40;
extern s32 water_read_layer __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAE88, 4");
extern s32 water_tile_find(f32, f32, f32);
extern void vec3_cross(Vec4_004C4AD8 *, Vec4_004C4AD8 *, T_004C4AD8 *);
extern void vec_set_length(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);

/* Gets the water surface at (x, y, z): the bilinearly interpolated height into height and the
   surface normal into normal, either of which may be null. Returns 0 when the point is over no
   water tile. */
s32 water_surface_at(f32 *height, Vec4_004C4AD8 *normal, f32 x, f32 y, f32 z) {
    Vec4_004C4AD8 slope_x, slope_y;
    Tile_004C6D40 *tile;
    f32 *grid;
    s32 layer_offset;
    s32 tile_index, ix, iy, layer;
    f32 local_x, local_y, u, v, height_00, height_10, height_01, height_11, bottom, top;

    tile_index = water_tile_find(x, y, z);
    if (tile_index < 0) return 0;
    tile = (Tile_004C6D40 *)&water_tiles[tile_index];
    local_x = x - (tile->x + water_grid_offset_x[0]);
    local_y = y - (tile->y + water_grid_offset_x[1]);
    ix = (s32)(local_x / water_grid_offset_x[2]);
    iy = (s32)(local_y / water_grid_offset_x[3]);
    u = (local_x - (f32)ix * water_grid_offset_x[2]) / water_grid_offset_x[2];
    v = (local_y - (f32)iy * water_grid_offset_x[3]) / water_grid_offset_x[3];
    grid = tile->cells[0].grid[0];
    layer_offset = water_read_layer * 0x5C0;
    layer = water_read_layer;
    height_00 = *(f32 *)((u8 *)grid + ((ix << 2) + (iy << 6) + layer_offset));
    if (ix == 15) height_10 = *(f32 *)((u8 *)tile + ((iy << 2) + layer_offset) + 0x510);
    else height_10 = *(f32 *)((u8 *)grid + (((ix + 1) << 2) + (iy << 6) + layer_offset));
    if (iy == 15) height_01 = tile->cells[layer].edgeY[ix];
    else height_01 = tile->cells[layer].grid[iy + 1][ix];
    if (ix == 15) {
        if (iy == 15) height_11 = tile->cells[layer].corner;
        else height_11 = tile->cells[layer].edgeX[iy + 1];
    } else {
        if (iy == 15) height_11 = tile->cells[layer].edgeY[ix + 1];
        else height_11 = tile->cells[layer].grid[iy + 1][ix + 1];
    }
    if (height) {
        bottom = height_00 + (height_10 - height_00) * u;
        top = height_01 + (height_11 - height_01) * u;
        *height = bottom + (top - bottom) * v + tile->z;
    }
    if (normal) {
        slope_x.x = water_grid_offset_x[2]; slope_x.y = 0.0f; slope_x.z = height_10 - height_00; slope_x.w = 1.0f;
        slope_y.x = 0.0f; slope_y.y = water_grid_offset_x[3]; slope_y.z = height_01 - height_00; slope_y.w = 1.0f;
        vec3_cross(normal, &slope_x, (T_004C4AD8 *)&slope_y);
        vec_set_length(normal, normal, 1.0f);
    }
    return 1;
}
/* localdecomp:end func_L01_004C6D40 */

LINKER_REMNANT("asm/levels", func_L01_004C7028);

/* localdecomp:start func_L01_004C70A8 */
#include "vu0.h"
typedef int Q_004C70A8 __attribute__((mode(TI)));
typedef struct {
    Vec4_004C4AD8 v[4];
    u32 color[4];
    f32 uv[4][2];
    unsigned long zero, texture, tag, prim;
} LandingMarkerQuad;
extern s32 hero_state[];
__asm__(".extern D_001A71A4, 16");
extern s32 game_mode_current;
__asm__(".extern D_L01_001D6694, 16");
extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40, 16");
extern u32 landing_marker_colors[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAFF8, 8");
/* landing_marker_draw: the two spinning landing-marker quads at position, facing direction,
   scaled by scale; colours from colors[i] or the default table, texture by mode and quad. */
void landing_marker_draw(u8 *position, u8 *direction, f32 scale, u32 *colors, s32 mode) {
    extern s32 hero_move_to_status(void);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 angle_wrap_front(f32);
    extern void matrix_from_angles(void *, void *);
    extern void mat4_multiply(void *, void *, void *);
    extern long fx_tex0(s32);
    extern void vec_scale(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void fx_quad_draw(void *, void *, s32);
    LandingMarkerQuad w;
    Vec4_004C4AD8 matrix[4], spinmatrix[4];
    Vec4_004C4AD8 angles, spin;
    Vec4_004C4AD8 *dir=(Vec4_004C4AD8 *)direction;
    s32 i, j, level;
    f32 angle;
    level=hero_state[0];
    if ((u32)(level-23)<2 || level==27 || level==25 || level==26 || level==116) return;
    if (hero_move_to_status()) return;
    if (game_mode_current==2) return;
    for (i=0;i<2;i++) {
        angles.x=angle_add(-fast_atan2(sqrt_asm(dir->x*dir->x+dir->z*dir->z),dir->y),1.5707963705062866f);
        angles.y=fast_atan2(dir->z,dir->x);
        angles.z=0;
        angles.w=0;
        spin.x=0;
        angle=angle_wrap_front((f32)(frame_counter%150)*6.2831854820251465f/150.3333282470703f);
        if ((u8)i&1) angle=-angle;
        spin.y=angle;
        spin.z=0;
        spin.w=0;
        matrix_from_angles(spinmatrix,&spin);
        matrix_from_angles(matrix,&angles);
        mat4_multiply(matrix,matrix,spinmatrix);
        *(Q_004C70A8 *)&matrix[3]=*(Q_004C70A8 *)position;
        if (!colors) {
            for (j=3;j>=0;j--) w.color[j]=landing_marker_colors[i];
        } else {
            { u32 *p=w.color; for (j=3;j>=0;j--) *p++=colors[i]; }
        }
        if(mode) w.texture=fx_tex0((u8)(i&1) ? 87 : 88);
        else w.texture=fx_tex0((u8)(i&1) ? 18 : 17);
        w.tag=0xFF9000000260;
        w.prim=0x8000000044;
        w.zero=0;
        w.v[0].x=-1; w.v[0].y=0; w.v[0].z=1; w.v[0].w=1;
        w.v[1].x=1; w.v[1].y=0; w.v[1].z=1; w.v[1].w=1;
        w.v[2].x=-1; w.v[2].y=0; w.v[2].z=-1; w.v[2].w=1;
        w.v[3].x=1; w.v[3].y=0; w.v[3].z=-1; w.v[3].w=1;
        vec_scale(&w.v[0],&w.v[0],scale);
        vec_scale(&w.v[1],&w.v[1],scale);
        vec_scale(&w.v[2],&w.v[2],scale);
        vec_scale(&w.v[3],&w.v[3],scale);
        w.uv[0][0]=0; w.uv[0][1]=1;
        w.uv[1][0]=1; w.uv[1][1]=1;
        w.uv[2][0]=0; w.uv[2][1]=0;
        w.uv[3][0]=1; w.uv[3][1]=0;
        fx_quad_draw(&w,matrix,1);
    }
}
/* localdecomp:end func_L01_004C70A8 */

/* localdecomp:start func_L01_004C7438 */
#include "vu0.h"
typedef struct { u8 pad[0x368]; s16 state; u8 gap[0x25C0-0x36A]; u8 *camera; s32 mode; u8 gap2[0x25ED-0x25C8]; u8 disabled; } Hero_004C7438;
extern S_4C4A18 hero;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern u8 *hero_pad;
extern Vec4_004C4AD8 camera_forward;
/* Works out the velocity to lob something from pos so that it lands on a target: speed along the
   ground, with the upward part set by the flight time and gravity (acceleration). The target is
   the given moby, or, with none, a point between minimum and maximum away ahead of the thrower,
   taken from where the camera looks while the aim button is held. */
void lob_velocity(Vec4_004C4AD8 *velocity, Vec4_004C4AD8 *pos, u8 *moby, u8 *thrower,
                     f32 minimum, f32 maximum, f32 speed, f32 acceleration) {
    extern void vec_scale(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void gravity_direction(u128_4C4A18 *, ProjectileCurve *, s32);
    extern void hero_change_state(s32, s32);
    extern s32 pad_button_for(s32, s32);
    extern void vec_set_length(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern f32 vec3_dot(Vec4_004C4AD8 *, T_004C4AD8 *);
    extern void vec3_cross(Vec4_004C4AD8 *, Vec4_004C4AD8 *, T_004C4AD8 *);
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    extern void front_mat3_from_quat(Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    extern void matrix_multiply(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    extern f32 vec_length(Vec4_004C4AD8 *);
    extern f32 quad_ease_out(f32);
    extern void vec_rotate_by_matrix(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    extern f32 *moby_damage_record(u8 *);
    Vec4_004C4AD8 horizontal, vertical_part, down, target_pos, to_target, vertical_velocity;
    Vec4_004C4AD8 start_height, target_height, gravity_drop, height_error;
    Vec4_004C4AD8 basis[4];
    Vec4_004C4AD8 quat, axis, unit, rotated[3], matrix[3], point;
    f32 distance, denominator, plane, angle, flight_frames, inv_flight_frames;
    f32 *damage_record;
    if (thrower) {
        *(u128_4C4A18 *)&basis[0] = *(u128_4C4A18 *)(thrower+0x10);
        *(u128_4C4A18 *)&basis[1] = *(u128_4C4A18 *)(thrower+0xC0);
        *(u128_4C4A18 *)&basis[2] = *(u128_4C4A18 *)(thrower+0xD0);
        *(u128_4C4A18 *)&basis[3] = *(u128_4C4A18 *)(thrower+0xE0);
    } else {
        *(u128_4C4A18 *)&basis[0] = *(u128_4C4A18 *)(hero.x25C0+0x10);
        *(u128_4C4A18 *)&basis[1] = *(u128_4C4A18 *)((u8 *)&hero+0x6C0);
        *(u128_4C4A18 *)&basis[2] = *(u128_4C4A18 *)((u8 *)&hero+0x6D0);
        *(u128_4C4A18 *)&basis[3] = *(u128_4C4A18 *)((u8 *)&hero+0x6E0);
    }
    velocity->x=1; velocity->y=0; velocity->z=0; velocity->w=0;
    if (hero.x368 && !gravity_cylinder_mode)
        vec_scale(&down,(Vec4_004C4AD8 *)(hero.x25C0+0xE0),-1.0f);
    else gravity_direction((u128_4C4A18 *)&basis[0],(ProjectileCurve *)&down,0);
    distance=maximum;
    if (!moby) {
        if (((Hero_004C7438 *)&hero)->mode==1) hero_change_state(29,1);
        if ((*(s32 *)(hero_pad+0x1A0)&pad_button_for(4,0)) && !((Hero_004C7438 *)&hero)->disabled) {
            vec_set_length(&unit,&camera_forward,1.0f);
            angle=vec3_dot(&unit,(T_004C4AD8 *)&down);
            vec_scale(&vertical_part,&down,angle);
            vec_sub_ab(&horizontal, &unit, &vertical_part);
            vec_set_length(&horizontal,&horizontal,1.0f);
            vec3_cross(&axis,&unit,(T_004C4AD8 *)&horizontal);
            angle=vec3_dot(&unit,(T_004C4AD8 *)&horizontal)*0.5f;
            vec_scale(&quat,&axis,fast_sin(angle));
            quat.w=fast_cos(angle);
            front_mat3_from_quat(&quat,matrix);
            matrix_multiply(rotated,matrix,&camera_forward);
            plane=-vec3_dot(&basis[0],(T_004C4AD8 *)&down);
            vec_set_length(&point,&camera_forward,1.0f);
            denominator=vec3_dot(&down,(T_004C4AD8 *)&point);
            if (denominator>0.0f) {
                vec_scale(&point,&point,(vec3_dot(&down,(T_004C4AD8 *)((u8 *)&camera_forward-0x20))+plane)/denominator);
                vec_sub_ba(&point, (u8 *)&camera_forward - 0x20, &point);
                vec_sub_ba(&point, &point, (u8 *)&camera_forward - 0x20);
                angle=vec3_dot(&point,(T_004C4AD8 *)&down);
                vec_scale(&vertical_part,&down,angle);
                vec_sub_ab(&horizontal, &point, &vertical_part);
                distance=vec_length(&horizontal);
                if (maximum<distance) distance=maximum;
                else if (distance<minimum) distance=minimum;
            }
            distance=maximum*quad_ease_out(distance/maximum);
            vec_rotate_by_matrix(velocity,velocity,rotated);
        } else vec_rotate_by_matrix(velocity,velocity,&basis[1]);
        vec_set_length(velocity,velocity,distance);
        vec_add_ba(&target_pos, velocity, &basis[0]);
    } else {
        if (*(u16 *)(moby+0xAA)==0xA8D || *(u16 *)(moby+0xAA)==0xA8E) {
            damage_record=moby_damage_record(moby);
            if (damage_record && damage_record[0]>0.0f) {
                if (level_custom_gravity || hero.x368) {
                    vec_scale(&quat,(Vec4_004C4AD8 *)(moby+0xE0),damage_record[4]);
                    vec_add_ab(&target_pos, moby + 0x10, &quat);
                } else {
                    *(u128_4C4A18 *)&target_pos=*(u128_4C4A18 *)(moby+0x10);
                    target_pos.z+=damage_record[4];
                }
            } else {
                *(u128_4C4A18 *)&target_pos=*(u128_4C4A18 *)(moby+0x10);
            }
        } else {
            *(u128_4C4A18 *)&target_pos=*(u128_4C4A18 *)(moby+0x10);
        }
    }
    vec_sub_ab(&to_target, &target_pos, pos);
    angle=vec3_dot(&to_target,(T_004C4AD8 *)&down);
    vec_scale(&vertical_part,&down,angle);
    vec_sub_ba(&horizontal, &to_target, &vertical_part);
    vec_set_length(velocity,&horizontal,speed);
    flight_frames=vec_length(&horizontal)/speed;
    inv_flight_frames=1.0f/flight_frames;
    angle=vec3_dot(pos,(T_004C4AD8 *)&down);
    vec_scale(&start_height,&down,angle);
    angle=vec3_dot(&target_pos,(T_004C4AD8 *)&down);
    vec_scale(&target_height,&down,angle);
    vec_scale(&gravity_drop,&down,acceleration*(flight_frames*flight_frames)*0.5f);
    vec_sub_ba(&height_error, &start_height, &target_height);
    vec_add_ba(&height_error, &height_error, &gravity_drop);
    vec_scale(&height_error,&height_error,-1.0f);
    vec_scale(&vertical_velocity,&height_error,inv_flight_frames);
    vec_add_ab(velocity, velocity, &vertical_velocity);
}
/* localdecomp:end func_L01_004C7438 */

/* localdecomp:start func_L01_004C7A18 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x18];
    s32 hit;
    s32 count;
    Vec4_004C4AD8 position;
    u8 pad30[0x10];
    Vec4_004C4AD8 normal;
} Hit_004C7A18;
extern S_4C4A18 hero;
extern s32 game_mode_current_004C7A18;
__asm__(".extern D_L01_001D6694_004C7A18,16");
extern s32 level_custom_gravity_004C7A18,gravity_cylinder_mode_004C7A18;
__asm__(".extern D_L01_001D673C_004C7A18,4\n.extern D_L01_001D6740_004C7A18,4");
extern s32 landing_normal_index;
__asm__(".extern D_L01_001DB000,4");
extern Hit_004C7A18 coll_result_004C7A18;
extern Vec4_004C4AD8 camera_position_004C7A18;
extern Vec4_004C4AD8 landing_normal_sum __attribute__((section(".sdata")));
extern Vec4_004C4AD8 landing_normal_history[];
/* Simulates a thrown object from start under gravity until it hits the world, giving the landing
   point, the surface normal (averaged over the last 15 results), the moby hit and the hit
   material. Returns 1 on a hit; 0 when it falls 20 units without one, times out, or the game is
   not in normal play. */
s32 throw_landing_find(Vec4_004C4AD8 *start,Vec4_004C4AD8 *initialVelocity,
                      Vec4_004C4AD8 *outPosition,Vec4_004C4AD8 *outDirection,
                      void *skip,s32 *outHit,s32 *outIndex,f32 gravity) {
    extern s32 projectile_curve_acquire(u8 *,u128_4C4A18 *,f32,f32,f32);
    extern void projectile_curve_update(s32,Vec4_004C4AD8 *,Vec4_004C4AD8 *);
    extern void projectile_gravity(void *,void *,f32);
    extern s32 coll_line_004C7A18(void *,void *,s32,void *,s32);
    extern s32 collision_hit_material(void);
    extern s32 timer_tick(void *);
    extern void vec_scale(Vec4_004C4AD8 *,Vec4_004C4AD8 *,f32);
    extern void vec_set_length(Vec4_004C4AD8 *,Vec4_004C4AD8 *,f32);
    extern void projectile_curve_release(int);
    Vec4_004C4AD8 position,velocity,previous;
    u8 context[0x100] __attribute__((aligned(16)));
    s32 time_left;
    s32 found=0;
    s32 curve_index,i;
    u8 *gbase=(u8 *)&hero;
    if (*(s32 *)(gbase+0x25C4)==0x74 || game_mode_current_004C7A18) return 0;
    *(u128_4C4A18 *)(context+0x10)=*(u128_4C4A18 *)start;
    curve_index=projectile_curve_acquire(context,0,1.0f,1.0f,1.0f);
    velocity=*initialVelocity;
    previous=*start;
    position=*start;
    time_left=250;
    while(!timer_tick(&time_left)) {
        previous=position;
        for(i=0;i<10;i++) {
            projectile_curve_update(curve_index,&velocity,0);
            vec_add_ab(&position, &position, &velocity);
            *(u128_4C4A18 *)(context+0x10)=*(u128_4C4A18 *)&position;
            projectile_gravity(&position,&velocity,gravity);
        }
        if (coll_line_004C7A18(&previous,&position,0x12,skip,0)) {
            s32 hitIndex=collision_hit_material();
            if (coll_result_004C7A18.count>0 || hitIndex!=-1) {
                if (outIndex) *outIndex=hitIndex;
                *(u128_4C4A18 *)outPosition=*(u128_4C4A18 *)&coll_result_004C7A18.position;
                break;
            }
        }
        if (!level_custom_gravity_004C7A18 && !gravity_cylinder_mode_004C7A18 && !hero.x368) {
            if (20.0f < fabs_asm(start->z-position.z)) {
                time_left=0;
                break;
            }
        }
    }
    if (time_left) {
        vec_scale(outDirection,&coll_result_004C7A18.normal,0.0009765625f);
        vec_set_length(outDirection,outDirection,1.0f);
        if (outHit) *outHit=coll_result_004C7A18.hit;
        vec_sub_ab(&previous, outPosition, &camera_position_004C7A18);
        found=1;
        vec_scale(&previous,&previous,0.94f);
        vec_add_ba(outPosition, &previous, &camera_position_004C7A18);
    }
    landing_normal_index++;
    *(u128_4C4A18 *)&landing_normal_history[landing_normal_index%15]=*(u128_4C4A18 *)outDirection;
    qzero(&landing_normal_sum);
    {
    s32 j;
    for(j=0;j<15;j++) {
        vec_add_ab(&landing_normal_sum, &landing_normal_sum, &landing_normal_history[j]);
    }
    }
    vec_set_length(outDirection,&landing_normal_sum,1.0f);
    projectile_curve_release(curve_index);
    return found;
}
/* localdecomp:end func_L01_004C7A18 */

/* localdecomp:start func_L01_004C7D40 */
#include "vu0.h"
extern void gravity_up(void *, void *);
extern void vec_scale(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);

/* Applies one step of gravity: subtracts the up direction at position, scaled by the amount,
   from velocity. */
void projectile_gravity(void *position, f32 *velocity, f32 amount) {
    Vec4_004C4AD8 up;

    gravity_up(position, &up);
    vec_scale(&up, &up, amount);
    vec_sub_ab(velocity, velocity, &up);
}
/* localdecomp:end func_L01_004C7D40 */

/* localdecomp:start func_L01_004C7D98 */
#include "vu0.h"
extern void vec_set_length(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
extern S_4C4A18 hero;
__asm__(".extern D_L01_001D6740_004C7D98, 4");
__asm__(".extern D_L01_001D673C_004C7D98, 4");
extern s32 gravity_cylinder_mode_004C7D98;
extern s32 level_custom_gravity_004C7D98;
extern u8 level_gravity_axis_point[];
/* Writes the up direction for a position: the hero moby's up while the hero's flag at +0x368 is
   set, the direction from `level_gravity_axis_point` (flattened) or away from the hero's point at +0xB0 on
   the two special kinds of level, else straight +z. */
void gravity_up(void *position, void *out) {
    f32 sign;
    s32 mode;
    if (hero.x368 != 0) {
        mode = gravity_cylinder_mode_004C7D98;
        if (mode == 0) {
            *(u128_4C4A18 *)out = *(u128_4C4A18 *)(hero.x25C0 + 0xE0);
            return;
        }
    } else {
        mode = gravity_cylinder_mode_004C7D98;
    }
    if (mode != 0) {
        {
            vu0_q qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)position));
            __asm__("lqc2 %0, D_L01_001D6750" : "=j"(qa));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(qr));
        }
        ((f32 *)out)[2] = 0.0f;
        vec_set_length(out, out, 1.0f);
    } else if (level_custom_gravity_004C7D98 != 0) {
        sign = 1.0f;
        if (*(f32 *)((u8 *)&hero + 0xBC) > 0.0f) sign = -1.0f;
        vec_sub_ba(out, (u8 *)&hero + 0xB0, position);
        vec_set_length(out, out, sign);
    } else {
        __asm__ __volatile__("vmr32.xyzw $vf1, $vf0\n\tsqc2 $vf1, %0" : "=m"(*(vu0_v4 *)out) : : "vf1");
    }
}
/* localdecomp:end func_L01_004C7D98 */

/* localdecomp:start func_L01_004C7E70 */
typedef struct {
    Vec4_004C4AD8 direction, position, velocity;
    u8 *target;
    s32 *ignore;
    s32 ignore_count;
    f32 radius, blend, min_dot;
    s32 unused48, mask, allow_type5, stamp, offset_enabled;
    f32 offset;
} BounceShot;
typedef struct {
    u8 pad[0x18];
    u8 *target;
    u8 pad1C[4];
    Vec4_004C4AD8 near_pos, hit_pos, direction;
} CollisionResult;
extern CollisionResult coll_result;
#include "vu0.h"
/* shot_bounce_resolve: sweeps a thrown shot (Bouncer canister and bomblets, Infector blob,
   Miniturret) against the world; on a hit it reflects the velocity, scaling only the part
   along the surface normal by blend. Returns 1 on a bounce, 2 on a landing, 0 otherwise. */
s32 shot_bounce_resolve(BounceShot *shot) {
    extern void gravity_up(void *, void *);
    extern void vec_set_length(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern s32 coll_sphere_push(Vec4_004C4AD8 *, f32, s32, u8 *);
    extern s32 coll_line(void *, Vec4_004C4AD8 *, s32, u8 *, s32);
    extern s32 collision_hit_material(void);
    extern void vec_scale(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern f32 vec3_dot(Vec4_004C4AD8 *, T_004C4AD8 *);
    extern void vec_reflect(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    Vec4_004C4AD8 up, position, normal_velocity, tangent_velocity;
    s32 result = 0;
    s32 hit_kind;
    s32 i;
    f32 normal_speed;
    gravity_up(shot->target + 0x10, &up);
    if (shot->offset_enabled) {
        vec_set_length(&position, (Vec4_004C4AD8 *)(shot->target + 0xE0), shot->offset);
        vec_add_ba(&position, &shot->position, &position);
    } else {
        *(u128_4C4A18 *)&position = *(u128_4C4A18 *)&shot->position;
    }
    if (coll_sphere_push(&position, shot->radius, shot->mask, shot->target)) hit_kind = 1;
    else if (coll_line(shot, &shot->position, shot->mask, shot->target, 0)) hit_kind = 2;
    else hit_kind = 0;
    shot->target = 0;
    if (hit_kind) {
        shot->stamp = collision_hit_material();
        if (coll_result.target) {
            for (i = 0; i < shot->ignore_count; i++) {
                if (*(s16 *)(coll_result.target + 0xAA) == shot->ignore[i]) return 0;
            }
            shot->target = coll_result.target;
        }
        if (hit_kind == 1) {
            *(u128_4C4A18 *)&shot->position = *(u128_4C4A18 *)&coll_result.hit_pos;
        } else {
            *(u128_4C4A18 *)&shot->position = *(u128_4C4A18 *)&coll_result.near_pos;
        }
        vec_scale(&shot->direction, &coll_result.direction, 0.0009765625f);
        vec_set_length(&shot->direction, &shot->direction, 1.0f);
        if (vec3_dot(&up, (T_004C4AD8 *)shot) < shot->min_dot ||
            (shot->target && (*(u8 **)(shot->target + 0x24))[0x46] == 5 && shot->allow_type5)) {
            vec_reflect(&shot->velocity, &shot->velocity, &shot->direction);
            result = 1;
            normal_speed = vec3_dot(&shot->velocity, (T_004C4AD8 *)shot);
            vec_scale(&normal_velocity, &shot->direction, normal_speed);
            vec_sub_ba(&tangent_velocity, &shot->velocity, &normal_velocity);
            vec_scale(&shot->velocity, &normal_velocity, shot->blend);
            vec_add_ba(&shot->velocity, &tangent_velocity, &shot->velocity);
        } else {
            result = 2;
            *(u128_4C4A18 *)&shot->position = *(u128_4C4A18 *)&coll_result.near_pos;
        }
    }
    return result;
}
/* localdecomp:end func_L01_004C7E70 */

/* localdecomp:start func_L01_004C80D0 */

extern Ent_4C4520 joint_layers[];

/* Returns joint layer slot index of the 64-slot pool, or null when the index is out of range. */
Ent_4C4520 *joint_layer_get(u32 index) {
    Ent_4C4520 *slot = 0;
    if (index < 64) {
        slot = &joint_layers[index];
    }
    return slot;
}
/* localdecomp:end func_L01_004C80D0 */

/* localdecomp:start func_L01_004C80F8 */
extern Ent_4C4520 joint_layers[];

extern void joint_layer_hook(s32, s32, Slot *);

/* Claims the first free joint layer slot for the owner moby, clears it and hooks it on the
   moby's given class point. Returns the slot index, or 64 when the pool is full. */
s32 joint_layer_alloc(s32 owner, s32 point) {
    Slot *slot;
    s32 i;

    for (i = 0; i < 64; i++) {
        slot = &((Slot *)&joint_layers)[i];
        if (slot->owner == 0) {
            slot->w4 = -1;
            slot->owner = owner;
            slot->b3 = 0;
            slot->b0 = 0;
            slot->w12 = 0;
            slot->w8 = 0;
            slot->w16 = 0;
            slot->w20 = 0;
            slot->w24 = 0;
            slot->w28 = 0;
            slot->w48 = 0;
            slot->w52 = 0;
            slot->w56 = 0;
            slot->w60 = 0;
            slot->b2 = 0;
            slot->w32 = 0;
            slot->w36 = 0;
            slot->w40 = 0;
            slot->w44 = 0;
            slot->b1 = 0;
            joint_layer_hook(owner, point, slot);
            goto out;
        }
    }
out:
    return i;
}
/* localdecomp:end func_L01_004C80F8 */

/* localdecomp:start func_L01_004C81A8 */
extern Ent_4C4520 joint_layers[];

extern void moby_remove_joint_layer(s32, JointLayerSlot *);

/* Unhooks joint layer slot i from its owner moby and frees it. */
void joint_layer_free(u32 i) {
    JointLayerSlot *slot;

    if (i < 64) {
        slot = &((JointLayerSlot *)&joint_layers)[i];
        moby_remove_joint_layer(slot->handle, slot);
        slot->handle = 0;
    }
}
/* localdecomp:end func_L01_004C81A8 */

/* localdecomp:start func_L01_004C81F0 */
/* `target_claim`: insert into a 16-byte table of 32 entries (w0, w4, pad8[0]), first free slot */
extern TargetClaim target_claims[];

/* Records that claimer has claimed target for the given number of frames, in the first free of
   32 entries; does nothing when all are taken. */
void target_claim(s32 claimer, s32 target, s32 frames) {
    s32 i = 0;
    TargetClaim *entry;

    if (target_claims[0].w4 == 0) {
        target_claims[0].w0 = target;
        target_claims[0].w4 = claimer;
        target_claims[0].pad8[0] = frames;
        return;
    }
loop:
    i++;
    if (i >= 32) {
        return;
    }
    if (target_claims[i].w4 != 0) {
        goto loop;
    }
    entry = &target_claims[i];
    entry->w4 = claimer;
    entry->w0 = target;
    entry->pad8[0] = frames;
}
/* localdecomp:end func_L01_004C81F0 */

/* localdecomp:start func_L01_004C8258 */

extern TargetClaim target_claims[];

/* Returns 1 when claimer holds no claim on target, 0 when it does. */
s32 target_claimed_free(s32 claimer, s32 target) {
    s32 i;
    s32 unclaimed = 1;
    for (i = 0; i < 32; i++) {
        if (target_claims[i].w4 == claimer && target_claims[i].w0 == target) {
            unclaimed = 0;
            break;
        }
    }
    return unclaimed;
}
/* localdecomp:end func_L01_004C8258 */

/* localdecomp:start func_L01_004C82C0 */
extern TargetClaim target_claims[];
/* Returns the frames left on claimer's claim on target, or -1 when there is no such claim. */
s32 target_claim_frames_left(s32 claimer, s32 target) {
    s32 i;
    for (i = 0; i < 32; i++) {
        if (((Unk24FA60 *)&target_claims)[i].b == claimer && ((Unk24FA60 *)&target_claims)[i].a == target) {
            return ((Unk24FA60 *)&target_claims)[i].c;
        }
    }
    return -1;
}
/* localdecomp:end func_L01_004C82C0 */

/* localdecomp:start func_L01_004C8308 */
extern s32 target_claim_frames_left(s32 b, s32 a);

/* Returns the moby in the list that claimer has claimed with the fewest frames left, or 0. A
   positive type restricts the search to mobys whose class byte at +0x46 matches. */
s32 target_claimed_oldest(void *claimer, s32 *list, s32 count, s32 type) {
    s32 best = 0;
    s32 best_frames = 9999;
    s32 frames;
    s32 i;

    for (i = 0; i < count; i++) {
        if (type <= 0 || *(u8 *)(*(s32 *)(list[i] + 36) + 70) == type) {
            frames = ((s32 (*)(void *, s32))target_claim_frames_left)(claimer, list[i]);
            if (frames < best_frames && frames != -1) {
                best = list[i];
                best_frames = frames;
            }
        }
    }
    return best;
}
/* localdecomp:end func_L01_004C8308 */

/* localdecomp:start func_L01_004C83D0 */
extern s32 target_claimed_oldest(void *ctx, s32 *list, s32 n, s32 type);
extern s32 target_claimed_free(s32 a0, s32 a1);

/* Picks a target from the list: the first one claimer has not claimed (is_unclaimed set to 1),
   otherwise, with two or more, the claimed one closest to expiring (is_unclaimed set to 0). A
   positive type restricts it to that class type. */
u8 *target_next_unclaimed(void *claimer, u8 **list, s32 count, s32 *is_unclaimed, s32 type) {
    s32 i;
    u8 *oldest;

    *is_unclaimed = 1;
    for (i = 0; i < count; i++) {
        if (type > 0 && (*(u8 **)(list[i] + 36))[70] != type) {
            continue;
        }
        if (((s32 (*)(void *, u8 *))target_claimed_free)(claimer, list[i]) == 1) {
            return list[i];
        }
    }
    if (count < 2) {
        return 0;
    }
    oldest = ((u8 * (*)(void *, u8 **, s32, s32))target_claimed_oldest)(claimer, list, count, type);
    if (oldest != 0) {
        *is_unclaimed = 0;
    }
    return oldest;
}
/* localdecomp:end func_L01_004C83D0 */

/* localdecomp:start func_L01_004C84D8 */
static __inline__ void expire_004C84D8(TargetClaim *entry)
{
    extern s32 timer_tick(void *);
    u8 *m = (u8 *)entry->w0;
    if (m == 0 || m[0x20] == 254 || m[0x20] == 253) {
        entry->w4 = 0;
        return;
    }
    if (timer_tick(&entry->pad8[0])) entry->w4 = 0;
}
/* Releases this claimer's claims: at once for targets without mode bit 0x1000, and for the
   others once the target moby is deleted or the claim's frame timer runs out. */
void ReleaseDeadOrExpiredSlots(s32 claimer)
{
    s32 i;
    for (i = 0; i < 32; i++) {
        if (target_claims[i].w4 == claimer) {
            if (*(u16 *)((u8 *)target_claims[i].w0 + 0x34) & 0x1000) {
                expire_004C84D8(&target_claims[i]);
            } else target_claims[i].w4 = 0;
        }
    }
}
/* localdecomp:end func_L01_004C84D8 */

/* localdecomp:start func_L01_004C8598 */
/* Releases every claim held by the claimer. */
void target_claims_release(s32 claimer) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (target_claims[i].w4 == claimer) {
            target_claims[i].w4 = 0;
        }
    }
}
/* localdecomp:end func_L01_004C8598 */

/* localdecomp:start func_L01_004C85C8 */



extern void gravity_direction(u128_4C4A18 *, ProjectileCurve *, s32);
extern ProjectileCurve projectile_curves[];
extern S_4C4A18 hero;

/* Takes a free one of the 128 gravity curve records for a moby and sets its three strengths and
   starting up direction, from pos if given, else the moby's position. Returns the record index,
   or -1 when none is free. */
s32 projectile_curve_acquire(u8 *moby, u128_4C4A18 *pos, f32 f12, f32 f13, f32 f14) {
    u128_4C4A18 v;
    ProjectileCurve *curve = projectile_curves;
    s32 i;
    for (i = 0; i < 128; i++, curve++) {
        if (curve->x1C == 0) {
            if (pos != 0) {
                v = *pos;
            } else {
                v = *(u128_4C4A18 *)(moby + 16);
            }
            curve->x1C = moby;
            curve->x10 = f12;
            curve->x14 = f13;
            curve->x18 = f14;
            if (hero.x368 != 0) {
                curve->pos = *(u128_4C4A18 *)(hero.x25C0 + 224);
            } else {
                gravity_direction(&v, curve, 1);
            }
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L01_004C85C8 */

/* localdecomp:start func_L01_004C8668 */
extern int func_0011A930(int, void (*)(void), int);

/* Frees gravity curve record index; negative indices are ignored. (From rac2-decomp's
   func_002FEE50, renamed.) */
void projectile_curve_release(int index) {
    int *p;
    if (index < 0) return;
    p = (int *)((unsigned int)projectile_curves + (index << 5));
    p[7] = 0;
}
/* localdecomp:end func_L01_004C8668 */

/* localdecomp:start func_L01_004C8688 */
extern S_4C4A18 hero;
extern ProjectileCurve projectile_curves[];
extern void gravity_direction(u128_4C4A18 *, ProjectileCurve *, s32);





extern f32 vec_length(Vec4_004C4AD8 *);
extern void vec_set_length(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
extern void vec3_cross(Vec4_004C4AD8 *, Vec4_004C4AD8 *, T_004C4AD8 *);
extern f32 vec3_dot(Vec4_004C4AD8 *, T_004C4AD8 *);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void vec_scale(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
extern void quat_multiply(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *);
extern s32 level_custom_gravity;
extern s32 gravity_cylinder_mode;
extern s16 hero_on_gravity_boots[];
extern s32 hero_camera_mode[];

/* Turns a velocity with the change in the up direction: rotates it by the angle between the
   curve record's previous and current up, scaled by the record's strength for this kind of
   level, keeping its length. Only on curved-gravity levels or while the hero's +0x368 flag is
   set. */
void projectile_curve_update(s32 idx, Vec4_004C4AD8 *velocity, Vec4_004C4AD8 *position) {
    Vec4_004C4AD8 old_up;
    Vec4_004C4AD8 d;
    Vec4_004C4AD8 a;
    Vec4_004C4AD8 b;
    Vec4_004C4AD8 c;
    Vec4_004C4AD8 point;
    T_004C4AD8 *curve;
    f32 strength;
    f32 speed;
    f32 w;
    f32 h;
    f32 s;

    if (idx < 0) {
        return;
    }
    if (level_custom_gravity == 0) {
        if (gravity_cylinder_mode == 0 && hero_on_gravity_boots[0] == 0) {
            return;
        }
    } else if (hero_camera_mode[0] > 0) {
        return;
    }
    curve = &((T_004C4AD8 *)&projectile_curves)[idx];
    strength = 1.0f;
    if (position != 0) {
        point = *position;
    } else {
        if (curve->x1C == 0) {
            return;
        }
        point = curve->x1C->x10;
    }
    if ((*(S_004C4AD8 *)&hero).x368 != 0) {
        if (gravity_cylinder_mode != 0) {
            strength = curve->x14;
        } else {
            strength = curve->x18;
        }
    } else if (gravity_cylinder_mode != 0) {
        strength = curve->x14;
    }
    if (level_custom_gravity != 0) {
        strength = curve->x10;
    }
    old_up = curve->x0;
    w = velocity->w;
    velocity->w = 0.0f;
    speed = vec_length(velocity);
    if ((*(S_004C4AD8 *)&hero).x368 != 0 && gravity_cylinder_mode == 0) {
        curve->x0 = (*(S_004C4AD8 *)&hero).x25C0->xE0;
    } else {
        ((void (*)(Vec4_004C4AD8 *, T_004C4AD8 *, s32))gravity_direction)(&point, curve, 1);
    }
    vec_set_length(velocity, velocity, 1.0f);
    vec3_cross(&d, &old_up, curve);
    h = -vec3_dot(&old_up, curve) * 0.5f * strength;
    vec_scale(&a, &d, fast_sin(h));
    s = fast_cos(h);
    a.w = s;
    b.x = -a.x;
    b.y = -a.y;
    b.z = -a.z;
    b.w = s;
    quat_multiply(&c, &a, velocity);
    quat_multiply(velocity, &c, &b);
    vec_set_length(velocity, velocity, speed);
    velocity->w = w;
}
/* localdecomp:end func_L01_004C8688 */

/* localdecomp:start func_L01_004C88C8 */
extern s32 carry_platform;
__asm__(".extern D_L01_001DAFEC, 4");
extern s32 D_L01_0024FFF0[];
typedef struct { u8 pad[0x400]; s32 count; } Table_004C88C8;
extern Table_004C88C8 D_L01_0024FBE0;
extern s32 blitzer_duck_available;
extern s32 duck_list[] __attribute__((section(".sdata")));
extern s32 open_rifts[] __attribute__((section(".sdata")));
extern s32 disc_blade_high_level_disc_count;
extern s32 holo_shield_slots[] __attribute__((section(".sdata")));
extern s32 whip_link_mobys[] __attribute__((section(".sdata")));
typedef struct { u8 pad[0xD4]; u8 state; } State_004C88C8;
extern State_004C88C8 story_flags;
extern DisplayMoby *display_moby;
extern float shield_charger_points_left_004C88C8;
extern s32 shield_charger_cooldown;
extern u8 help_queue_count, help_queue_start;
/* Level start reset: empties the joint layer pool, target claims, gravity curves and other
   shared tables, runs the other subsystems' resets, and creates the hidden moby used to show
   items. */
void shared_state_reset(void) {
    extern void storm_effects_reset(void);
    extern void shield_moby_forget(void);
    extern void func_L01_00344A58(void);
    extern void func_L01_003119D8(void);
    extern void level_up_effect_reset(void);
    extern void miniturret_list_init(void);
    extern void megaturret_list_init(void);
    extern void func_L01_00350688(void);
    extern void weapon_upgrade_fx_reset(void);
    extern void dread_blast_reset(void);
    extern void agent_lists_reset(void);
    extern void acid_mod_tables_init(void);
    extern void shock_mod_tables_init(void);
    extern DisplayMoby *display_moby_spawn(void *, s32);
    extern void func_L01_004CB068(void);
    Slot *p;
    s32 i;
    Vec4_004C4AD8 v;
    DisplayMoby *shown_moby;
    carry_platform = 0;
    p = (Slot *)joint_layers;
    do {
        p->b1 = 0;
        p->owner = 0;
        p++;
    } while ((s32)p < (s32)(joint_layers + 64));
    for (i = 31; i >= 0; i--) target_claims[i].w4 = 0;
    for (i = 127; i >= 0; i--) projectile_curves[i].x1C = 0;
    for (i = 0; i < 64; i++) D_L01_0024FFF0[i] = -1;
    D_L01_0024FFF0[64] = 0;
    D_L01_0024FBE0.count = 0;
    storm_effects_reset();
    shield_moby_forget();
    func_L01_00344A58();
    func_L01_003119D8();
    level_up_effect_reset();
    miniturret_list_init();
    megaturret_list_init();
    func_L01_00350688();
    weapon_upgrade_fx_reset();
    dread_blast_reset();
    agent_lists_reset();
    blitzer_duck_available = 1;
    for (i = 11; i >= 0; i--) duck_list[i] = 0;
    for (i = 5; i >= 0; i--) open_rifts[i] = 0;
    disc_blade_high_level_disc_count = 0;
    for (i = 3; i >= 0; i--) holo_shield_slots[i] = 0;
    {
        s32 *q = whip_link_mobys;
        s32 j = 8;
        do { *q++ = 0; } while (--j >= 0);
    }
    acid_mod_tables_init();
    shock_mod_tables_init();
    *(u128_4C4A18 *)&v = 0;
    story_flags.state = 30;
    v.x = 5.0f;
    v.y = 5.0f;
    v.z = 5.0f;
    v.w = 1.0f;
    shown_moby = display_moby_spawn(&v, 0);
    display_moby = shown_moby;
    *(s32 *)((u8 *)shown_moby + 0x98) = 0;
    *(u16 *)((u8 *)shown_moby + 0x34) |= 2;
    shield_charger_points_left_004C88C8 = 0;
    shield_charger_cooldown = 0;
    func_L01_004CB068();
    help_queue_count = 0;
    help_queue_start = 0;
}
/* localdecomp:end func_L01_004C88C8 */

/* localdecomp:start func_L01_004C8B38 */
extern Ent_004C4F88 weapon_table_l01[];
extern u8 rift_inducer_weapon_row[];
extern void miniturret_list_pick_nearest(void);
extern void megaturret_list_pick_nearest(void);
extern void open_rifts_repel_merge(void);
extern void whip_links_delete_if_unequipped(void);
extern void hero_slots_update(void);
/* Per-frame update of this shared state: runs the two subsystem updates, the charge pickups when
   item 95 is at a nonzero level, the hero's held mobys check and the positions around the hero. */
void shared_state_update(void) {
    miniturret_list_pick_nearest();
    megaturret_list_pick_nearest();
    if ((rift_inducer_weapon_row[0] + weapon_table_l01)->b) open_rifts_repel_merge();
    whip_links_delete_if_unequipped();
    hero_slots_update();
}
/* localdecomp:end func_L01_004C8B38 */

/* localdecomp:start func_L01_004C8BA0 */
extern S_4C4A18 hero;
extern void whip_links_delete(void);
/* Removes the mobys held around the hero unless the hero's word at +0x1228 is 127; a byte value
   of 3 at +0x25E4 removes them even then. */
void whip_links_delete_if_unequipped(void) {
    u8 *p = ((u8 *)&hero);
    if (*(s32 *)(p + 4648) != 127 || *(u8 *)(p + 9700) == 3) {
        whip_links_delete();
    }
}
/* localdecomp:end func_L01_004C8BA0 */

/* localdecomp:start func_L01_004C8BE8 */
extern S_4C4A18 hero;


extern s32 game_mode_current;
extern s32 shield_moby;
extern Ent_004C5038 suck_vortex_bolts[];
extern void hydra_loop_sound_stop(s32);
extern f32 shield_charger_points_get_004C8BE8(void);
extern void shield_sound_stop(s32);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void zoom_scaled_distances_set(s32);

/* Per-frame special cases keyed on the hero's word at +0x1228 (values 71, 135 and 111) and the
   game mode: among them clearing 200 records' word at +0x1C and resetting the camera field of
   view. */
void held_item_mode_cleanup(void) {
    s32 i;

    if ((*(HeroHeldItemView *)&hero).item_in_hand == 71 && game_mode_current == 6) {
        hydra_loop_sound_stop((*(HeroHeldItemView *)&hero).f4608);
    }
    if (shield_charger_points_get_004C8BE8() != 0.0f && game_mode_current != 0 && shield_moby != 0) {
        shield_sound_stop(shield_moby);
    }
    if ((*(HeroHeldItemView *)&hero).item_in_hand == 135 && game_mode_current != 0) {
        for (i = 199; i >= 0; i--) {
            suck_vortex_bolts[i].f28 = 0;
        }
    }
    if ((*(HeroHeldItemView *)&hero).item_in_hand == 111 && game_mode_current == 8) {
        camera_fov_set(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        zoom_scaled_distances_set(1);
    }
}
/* localdecomp:end func_L01_004C8BE8 */

/* localdecomp:start func_L01_004C8D28 */
extern u8 *whip_link_mobys_004C8D28[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1A24_004C8D28, 36");
extern s32 whip_light;
__asm__(".extern D_L01_001DD65C, 16");
/* Deletes the up to nine mobys recorded in `whip_link_mobys` that are still alive, and removes the
   light in `whip_light`. */
void whip_links_delete(void) {
    extern void moby_remove(void *);
    extern void light_remove(s32);
    u8 **slot = whip_link_mobys_004C8D28;
    s32 i;
    for (i = 8; i >= 0; i--, slot++) {
        u8 *moby = *slot;
        if (moby != 0 && moby[0x20] != 0xFE && moby[0x20] != 0xFD) {
            moby_remove(moby);
            *slot = 0;
        }
    }
    if (whip_light != -1) {
        light_remove(whip_light);
        whip_light = -1;
    }
}
/* localdecomp:end func_L01_004C8D28 */

/* localdecomp:start func_L01_004C8DD0 */
#include "vu0.h"
extern Vec4_004C4AD8 hero_side_points[] __attribute__((section(".sdata")));
extern Vec4_004C4AD8 hero_side_point_1 __attribute__((section(".sdata")));
extern Vec4_004C4AD8 hero_side_point_2 __attribute__((section(".sdata")));
extern Vec4_004C4AD8 hero_duck_point __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D6694, 4");
/* Places the attachment points around the hero, fanned in 36 degree steps about the hero's
   forward axis, a little behind the hero. Skipped in several hero states and in game mode 6. */
void hero_slots_update(void) {
    extern s32 game_mode_in_cutscene(void);
    extern void vec_rotate_axis(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    Vec4_004C4AD8 offset, center_far, center_near;
    u8 *ratchet=(u8 *)&hero;
    s32 i;
    Vec4_004C4AD8 *extra;
    Vec4_004C4AD8 *src;
    s32 state=*(s32 *)(ratchet+0x25C4);
    if (state==7 || state==11 || state==14 || state==20 || game_mode_current==6) return;
    if (game_mode_in_cutscene()) return;
    if (*(s32 *)(ratchet+0x25C4)==101 || *(s32 *)(ratchet+0x25C4)==116) return;
    offset=*(Vec4_004C4AD8 *)((*(u8 **)(ratchet+0x25C0))+0xD0);
    center_far=*(Vec4_004C4AD8 *)((*(u8 **)(ratchet+0x25C0))+0xC0);
    vec_set_length(&center_far,&center_far,-1.0f);
    vec_add_ba(&center_far, ratchet + 0x80, &center_far);
    center_near=*(Vec4_004C4AD8 *)((*(u8 **)(ratchet+0x25C0))+0xC0);
    vec_set_length(&center_near,&center_near,-0.5f);
    vec_add_ba(&center_near, ratchet + 0x80, &center_near);
    i=0;
    extra=&hero_duck_point;
    for(;i<4;i++) {
        u8 *g=(u8 *)&hero;

        vec_rotate_axis(&offset,&offset,(Vec4_004C4AD8 *)((*(u8 **)(g+0x25C0))+0xC0),0.6283185482f);
        if(i==0 || i==3) {
            vec_set_length(&offset,&offset,1.475f);
            vec_add_ab(&hero_side_points[i], &center_near, &offset);
        } else if(i==1) {
            vec_set_length(&offset,&offset,2.0f);
            vec_add_ab(&hero_side_point_1, &center_far, &offset);
            src=&hero_side_point_1;
            if(*(s32 *)(g+0x16B0)==i) {
                vec_set_length(&offset,&offset,0.8f);
                vec_add_ab(&hero_duck_point, &center_far, &offset);
            } else {
                *extra=*src;
            }
        } else if (i==2) {
            vec_set_length(&offset,&offset,2.2f);
            vec_add_ab(&hero_side_point_2, &center_far, &offset);
        }
    }
}
/* localdecomp:end func_L01_004C8DD0 */

/* localdecomp:start func_L01_004C9030 */
#include "vu0.h"
extern s32 open_rifts[] __attribute__((section(".sdata")));  /* six moby slots */
extern u8 zero_vector[8];
typedef struct { u8 pad[0x164]; u8 *color; } Info_004C9030;  /* not .sdata: retail keeps its address in a register */
extern Info_004C9030 particle_type_textures;
/* Keeps the six mobys of `open_rifts` apart: one within 50 (squared dist_sq, dist2) is pushed
   away by a fifth of the gap, scaled by 1/d up to 0.75; one closer than 0.01 merges into the
   other (two bursts of sparks, half its +0x68 added up to 1.5) and its moby gets state 4. */
void open_rifts_repel_merge(void) {
    extern f32 vec_distance_squared(void *, void *);
    extern void vec_set_length(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void vec_scale(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    Vec4_004C4AD8 delta;
    s32 i, j, k;
    u8 *pvars, *other_pvars, *effect;
    f32 dist_sq, scale;
    for(i=0;i<6;i++) {
        if(!open_rifts[i]) continue;
        for(j=0;j<6;j++) {
            if(i==j || !open_rifts[j]) continue;
            dist_sq=vec_distance_squared((u8 *)open_rifts[i]+0x10,(u8 *)open_rifts[j]+0x10);
            if(dist_sq>0.01f && dist_sq<50.0f) {
                vec_sub_ab(&delta, (u8 *)open_rifts[i]+0x10, (u8 *)open_rifts[j]+0x10);
                vec_set_length(&delta,&delta,0.2f);
                scale=1.0f/dist_sq;
                if(scale>0.75f) scale=0.75f;
                vec_scale(&delta,&delta,scale);
                vec_add_ba((u8 *)open_rifts[j]+0x10, (u8 *)open_rifts[j]+0x10, &delta);
            }
            if(dist_sq<0.01f) {
                u8 *mine=(u8 *)open_rifts[i];
                u8 *theirs=(u8 *)open_rifts[j];
                other_pvars=*(u8 **)(theirs+0x68);
                pvars=*(u8 **)(mine+0x68);
                if(*(s32 *)(other_pvars+0x54)) continue;
                for(k=0;k<3;k++) {
                    effect=particle_spawn_sprite((u8 *)open_rifts[i]+0x10,zero_vector,17,0xFF1020,5,0,127,1050000.0f,42000.0f,0.0f,6);
                    if(effect) effect[2]=particle_type_textures.color[0];
                }
                for(k=0;k<2;k++) {
                    effect=particle_spawn_sprite((u8 *)open_rifts[i]+0x10,zero_vector,17,0x7F7F7F,5,0,127,840000.0f,42000.0f,0.0f,6);
                    if(effect) effect[2]=particle_type_textures.color[0];
                }
                *(f32 *)(pvars+0x68)+=*(f32 *)(other_pvars+0x68)*0.5f;
                *(s32 *)(pvars+0x34)=0;
                if(*(f32 *)(pvars+0x68)>1.5f) *(f32 *)(pvars+0x68)=1.5f;
                ((u8 *)open_rifts[j])[0x20]=4;
                open_rifts[j]=0;
            }
        }
    }
}
/* localdecomp:end func_L01_004C9030 */

/* localdecomp:start func_L01_004C9360 */
extern f32 shield_charger_points_left_004C9360;
extern s32 shield_charger_cooldown;

/* Takes damage out of the Shield Charger's points and returns the part it could not absorb. Does
   nothing and returns 0 during the 12-count cooldown after a hit. */
f32 shield_charger_absorb(f32 damage) {
    f32 points;
    f32 leftover = 0.0f;

    if (shield_charger_cooldown != 0) {
        return 0.0f;
    }
    points = shield_charger_points_left_004C9360 - damage;
    shield_charger_points_left_004C9360 = points;
    if (points < 0.0f) {
        leftover = -points;
        *(s32 *)&shield_charger_points_left_004C9360 = 0;
    }
    shield_charger_cooldown = 12;
    return leftover;
}
/* localdecomp:end func_L01_004C9360 */

/* localdecomp:start func_L01_004C93B0 */
extern s32 timer_tick(void *);

/* Counts down the Shield Charger's hit cooldown. */
void shield_charger_tick(void) {
    timer_tick(&shield_charger_cooldown);
}
/* localdecomp:end func_L01_004C93B0 */

/* localdecomp:start func_L01_004C93D8 */
extern float shield_charger_points_left;
/* Returns the Shield Charger's remaining points. */
float shield_charger_points_get(void) {
    return shield_charger_points_left;
}
/* localdecomp:end func_L01_004C93D8 */

/* localdecomp:start func_L01_004C93E0 */
/* shield_charger_points: the Shield Charger's points for a gun level (0 is V1): 225, then 75
   more a level, 750 at Omega; and no hit cooldown (`shield_charger_cooldown`). */
/* the points, under an alias: in some levels `shield_charger_points_get`'s `shield_charger_points_left` is another
   variable than this function's (levels 13, 18 and 26) */
extern f32 shield_charger_points_left_004C93E0;
void shield_charger_points(s32 level) {
    if (level == 7) {
        shield_charger_points_left_004C93E0 = 750.0f;
    } else if (level == 6) {
        shield_charger_points_left_004C93E0 = 675.0f;
    } else if (level == 5) {
        shield_charger_points_left_004C93E0 = 600.0f;
    } else if (level == 4) {
        shield_charger_points_left_004C93E0 = 525.0f;
    } else if (level == 3) {
        shield_charger_points_left_004C93E0 = 450.0f;
    } else if (level == 2) {
        shield_charger_points_left_004C93E0 = 375.0f;
    } else if (level == 1) {
        shield_charger_points_left_004C93E0 = 300.0f;
    } else {
        shield_charger_points_left_004C93E0 = 225.0f;
    }
    shield_charger_cooldown = 0;
}
/* localdecomp:end func_L01_004C93E0 */

/* localdecomp:start func_L01_004C94B0 */
/* Empties the Shield Charger's points and clears its cooldown. */
void shield_charger_clear(void) {
    *(s32 *)&shield_charger_points_left_004C9360 = 0;
    shield_charger_cooldown = 0;
}
/* localdecomp:end func_L01_004C94B0 */

/* localdecomp:start func_L01_004C94C0 */
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern short weapon_upgrade_item;
extern short weapon_upgrade_next_row;

/* Starts the weapon upgrade sequence: remembers the item and its next weapon table row and
   pushes game mode 8. (From rac2-decomp's func_L00_0037E6A8, renamed.) */
void weapon_upgrade_start(int item, int next_row)
{
    weapon_upgrade_item = item;
    weapon_upgrade_next_row = next_row;
    game_mode_push(8, 2, 0, 0, 0);
}
/* localdecomp:end func_L01_004C94C0 */

/* localdecomp:start func_L01_004C9500 */
typedef int Q_004C9500 __attribute__((mode(TI)));
typedef struct { u8 p0[0x24]; s32 f24; u8 p28[0x44]; s32 f6C; u8 p70[0x24]; s32 f94; } S_004C9500;
extern S_004C9500 sound_stream_state_004C9500;  /* `weapon_upgrade_update` declares `sound_stream_state` as Stream_004C99F8 */
extern s32 upgrade_fade_frames;
__asm__(".extern D_L01_001DB004, 4");
extern s32 upgrade_sound_wait_count;
__asm__(".extern D_L01_001DAFE8, 4");
extern s32 upgrade_sound_started;
__asm__(".extern D_L01_001DAFE4, 4");
extern u8 hero_position[];
extern Q_004C9500 weapon_upgrade_hero_position;
extern Q_004C9500 weapon_upgrade_hero_rotation;
typedef struct {
    s16 state;
    s16 timer;
    f32 step;
    s16 item;
    s16 item2;
    u8 flag0C;
    u8 flag0D;
    s16 flag0E;
    Q_004C9500 position;
    Q_004C9500 rotation;
    u8 *moby;
    u8 flag34;
    u8 flag35;
    s16 fade;
} WeaponUpgradeState;
/* the same control block as `weapon_upgrade_update`'s `weapon_upgrade_state` (Ctl_004C99F8), under an alias
   because that type is declared after this block; in .sdata so that its fields are the
   assembler's lui macro */
extern WeaponUpgradeState weapon_upgrade_state_004C9500 __attribute__((section(".sdata")));
extern u8 shield_charger_weapon_row[];
extern u8 item_weapon_rows[];
extern Ent_004C4F88 weapon_table_l01[];
/* Starts the control block at `weapon_upgrade_state`: the hero's position and rotation, the timer and its
   step, the start sound once, and the moby for the item: for 22 a new one, for 87 a fresh 0x1ADA
   (the old 0x1852 in the hero's slot deleted, its +0x7C set from the weapon's level), otherwise
   the one in the hero's slot for the item's weapon. */
void weapon_upgrade_setup(void)
{
    extern void stream_voice_request(s32, s32);
    extern void moby_remove(void *);
    extern DisplayMoby *display_moby_spawn(void *, s32);
    extern u8 *display_moby_set_class(s32, s32, u8 *);
    Vec4_004C4AD8 position;
    S_004C9500 *stream=&sound_stream_state_004C9500;
    s32 frames=(upgrade_fade_frames*5+2)/6;
    s32 level;
    weapon_upgrade_state_004C9500.position=*(Q_004C9500 *)((u8 *)&hero+0x80);
    weapon_upgrade_state_004C9500.rotation=*(Q_004C9500 *)((u8 *)&hero+0x90);
    weapon_upgrade_state_004C9500.state=0;
    weapon_upgrade_state_004C9500.timer=frames;
    weapon_upgrade_state_004C9500.step=1.0f/(f32)weapon_upgrade_state_004C9500.timer;
    if(stream->f6C==0 && stream->f24==-1 && stream->f94==0) {
        stream_voice_request(0xEB7,0);
        upgrade_sound_wait_count=0;
        upgrade_sound_started=1;
    }
    weapon_upgrade_state_004C9500.flag0C=0;
    weapon_upgrade_state_004C9500.flag0D=0;
    if (weapon_upgrade_state_004C9500.item == 22) {
        u8 *row=(u8 *)&weapon_table_l01[shield_charger_weapon_row[0]];
        weapon_upgrade_state_004C9500.moby=(u8 *)display_moby_set_class(*(s32 *)(row+16),-1,0);
        weapon_upgrade_state_004C9500.flag35=0;
    } else if (weapon_upgrade_state_004C9500.item == 87) {
        DisplayMoby *model;
        u8 *row=(u8 *)&weapon_table_l01[item_weapon_rows[0x57]];
        DisplayMoby *held_moby=(DisplayMoby *)((HeroHeldItemView *)((u8 *)&hero+*(s32 *)(row+8)*80))->f4608;
        if(held_moby!=0 && *(s16 *)((u8 *)held_moby+0xAA)==0x1852) moby_remove(held_moby);
        *(Q_004C9500 *)&position=0;
        position.x=5.0f;
        position.y=5.0f;
        position.z=5.0f;
        position.w=1.0f;
        weapon_upgrade_state_004C9500.moby=(u8 *)display_moby_spawn(&position,0);
        model=(DisplayMoby *)display_moby_set_class(0x1ADA,-1,weapon_upgrade_state_004C9500.moby);
        weapon_upgrade_state_004C9500.moby=(u8 *)model;
        weapon_upgrade_state_004C9500.flag35=0;
        {
            u8 *row=(u8 *)&weapon_table_l01[item_weapon_rows[0x57]];
            level=row[1];  /* the weapon's level */
        }
        if(level>=4) *(s16 *)((u8 *)model+0x7C)=5;
        if((u32)(level-1)<3) *(s16 *)(weapon_upgrade_state_004C9500.moby+0x7C)=9;
        else if(level==0) *(s16 *)(weapon_upgrade_state_004C9500.moby+0x7C)=1;
    } else {
        u8 *row=(u8 *)&weapon_table_l01[item_weapon_rows[weapon_upgrade_state_004C9500.item]];
        weapon_upgrade_state_004C9500.flag35=1;
        weapon_upgrade_state_004C9500.moby=(u8 *)((HeroHeldItemView *)((u8 *)&hero+*(s32 *)(row+8)*80))->f4608;
    }
}
/* localdecomp:end func_L01_004C9500 */

/* localdecomp:start func_L01_004C97C8 */
extern s32 particle_last_index;
extern u8 *particle_array;
extern void particle_free(void *);
/* Frees every particle of type 0xFF with bit 15 clear; these are the upgrade sequence's
   particles. */
void upgrade_particles_free(void) {
    s32 i;
    u8 *particle;
    for (i = 0; i <= particle_last_index; i++) {
        particle = particle_array + (i << 6);
        if ((*(long *)particle & 0x80FF) == 0xFF) {
            particle_free(particle);
        }
    }
}
/* localdecomp:end func_L01_004C97C8 */

/* localdecomp:start func_L01_004C9848 */
extern void moby_init(void *);
extern void fill_words(void *, s32, s32);
extern void moby_update_bounds(void *);

/* Reinitializes a moby while keeping its pvars pointer, clears the first 128 bytes of the pvars
   and updates the moby's bounds unless mode bit 4 is set. */
void moby_reinit_keep_pvars(u8 *moby) {
    void *pvars = *(void **)(moby + 104);
    moby_init(moby);
    *(void **)(moby + 104) = pvars;
    fill_words(pvars, 0, 128);
    if (!(*(u16 *)(moby + 52) & 4)) {
        moby_update_bounds(moby);
    }
}
/* localdecomp:end func_L01_004C9848 */

/* localdecomp:start func_L01_004C98A8 */
#include "vu0.h"
extern DisplayMoby *display_moby;
extern void moby_reinit_keep_pvars_004C98A8(u8 *a0, s32 kind);
extern void moby_anim_cut(void *, s32, s32);
extern void moby_update_bounds(void *);

/* Turns a moby (the shared display moby when none is given) into the given class, far off at (5,
   5, 900) and unscaled, optionally starting an animation. Returns the moby. */
u8 *display_moby_set_class(s32 class_id, s32 animation, u8 *moby) {
    u8 *model = (u8 *)display_moby;
    if (moby) model = moby;
    moby_reinit_keep_pvars_004C98A8(model, class_id);
    *(u16 *)(model + 0x34) &= 0xFFBC;
    qzero(model + 0xF0);
    model[0x30] = 255;
    *(u16 *)(model + 0x32) = 32;
    model[0x31] = 1;
    *(f32 *)(model + 0x10) = 5.0f;
    *(f32 *)(model + 0x14) = 5.0f;
    *(f32 *)(model + 0x18) = 900.0f;
    *(f32 *)(model + 0x1C) = 1.0f;
    if (animation >= 0) moby_anim_cut(model, animation, 0);
    else if (*(u8 **)(model + 0x24) && (*(u8 **)(model + 0x24))[0xC] >= 2) moby_anim_cut(model, 1, 0);
    if (!(*(u16 *)(model + 0x34) & 4)) moby_update_bounds(model);
    return model;
}
/* localdecomp:end func_L01_004C98A8 */

/* localdecomp:start func_L01_004C99A0 */
extern void moby_reinit_keep_pvars(u8 *a0);
extern DisplayMoby *display_moby;
/* Resets the shared display moby to class 1007 and hides it. */
void display_moby_hide(void) {
    DisplayMoby *moby;
    ((void (*)(DisplayMoby *, s32))moby_reinit_keep_pvars)(display_moby, 1007);
    moby = display_moby;
    moby->b30 = 255;
    moby->h34 |= 0x43;
    moby->f98 = 0;
    moby->z = 5.0f;
    moby->y = 5.0f;
    moby->x = 5.0f;
}
/* localdecomp:end func_L01_004C99A0 */

/* localdecomp:start func_L01_004C99F8 */
typedef int Q_004C99F8 __attribute__((mode(TI)));
typedef struct {
    u8 pad00[0x140];
    f32 position[4];
    f32 rotation[4];
    f32 forward[4];
} UpgradeCameraPose;
typedef struct {
    u8 pad00[0x34];
    u16 x34;
    u8 pad36[0xF0 - 0x36];
    f32 rot[4];
} Moby_004C99F8;
typedef struct {
    u8 pad[0x76];
    s16 mode0;
    u8 pad78[0x20];
    s16 position;
    u8 pad9A[4];
    s16 mode1;
} Stream_004C99F8;

typedef struct {
    s16 state;
    s16 timer;
    f32 step;
    s16 item;
    s16 item2;
    u8 flag0C;
    u8 flag0D;
    s16 flag0E;
    u8 pad10[0x20];
    u8 *moby;
    u8 flag34;
    u8 flag35;
    s16 fade;
} Ctl_004C99F8;
extern Ctl_004C99F8 weapon_upgrade_state __attribute__((section(".sdata")));
extern s32 upgrade_sound_started;
__asm__(".extern D_L01_001DAFE4, 4");
extern s32 upgrade_sound_wait_count;
__asm__(".extern D_L01_001DAFE8, 4");
extern s32 upgrade_fade_frames;
__asm__(".extern D_L01_001DB004, 4");
extern s32 upgrade_fly_in_frames;
__asm__(".extern D_L01_001DB008, 4");
extern s32 upgrade_charge_frames;
__asm__(".extern D_L01_001DB00C, 4");
extern s32 upgrade_hold_frames;
__asm__(".extern D_L01_001DB010, 4");
extern s32 D_L01_001D7B88;
__asm__(".extern D_L01_001D7B88, 4");
extern UpgradeCameraPose game_camera;
extern f32 camera_half_fov_tangent[];
extern Stream_004C99F8 sound_stream_state;
extern u8 item_weapon_rows[];
extern s16 D_001A4DC0[];
extern Ent_004C4F88 weapon_table_l01[];

extern s32 timer_tick_short(void *);
extern void frame_draw_callback_add(void *, s32);
extern void upgrade_screen_darken(void);
extern void upgrade_screen_flash(void);
extern void stream_voice_play_preloaded(void);
extern void mat3_identity(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void view_projection_setup(void);
extern void upgrade_model_place_004C99F8(void *);
extern void upgrade_charge_particles_004C99F8(void *);
extern u8 *upgrade_model_swap(u8 *);
extern void weapon_model_state_set(u8 *, s32, s32);
extern void display_moby_hide(void);
extern void weapon_level_up(s32, s32);
extern void weapon_level_message(s32);
extern s32 hero_item_request(s32);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void zoom_scaled_distances_set(s32);

/* Runs the weapon upgrade sequence, one state per stage: fade out, fly the weapon in front of
   the camera, charge it, flash, swap in the upgraded model, hold, then restore play and announce
   the new weapon. */
void weapon_upgrade_update(void) {
    Moby_004C99F8 *model;
    Stream_004C99F8 *stream;
    f32 t;

    switch (weapon_upgrade_state.state) {
    case 0:
        if (timer_tick_short(&weapon_upgrade_state.timer)) {
            if (upgrade_sound_started != 0) {
                stream = &sound_stream_state;
                if (!(stream->mode0 == 0 && stream->mode1 == 3 && stream->position < 7000)) {
                    if (upgrade_sound_wait_count++ < 16) goto wait;
                }
            }
            stream = &sound_stream_state;
            if (stream->mode0 == 0 && stream->mode1 == 3 && stream->position < 7000 && upgrade_sound_started != 0) {
                stream_voice_play_preloaded();
                upgrade_sound_started = 0;
            }
            upgrade_sound_wait_count = 0;
            game_camera.position[0] = 25.0f;
            game_camera.position[1] = 25.0f;
            game_camera.position[2] = 900.0f;
            mat3_identity(game_camera.forward);
            weapon_upgrade_state.state = 1;
            weapon_upgrade_state.timer = (upgrade_fly_in_frames * 5 + 2) / 6;
            weapon_upgrade_state.flag0E = 0;
            model = (Moby_004C99F8 *)weapon_upgrade_state.moby;
            game_camera.rotation[0] = game_camera.rotation[1] = game_camera.rotation[2] = 0.0f;
            *(Q_004C99F8 *)model->rot = *(Q_004C99F8 *)game_camera.rotation;
            if (weapon_upgrade_state.flag35) {
                model->rot[1] = angle_add(model->rot[1], -1.5707964f);
            }
            t = fast_sin(0.55501467f);
            camera_half_fov_tangent[0] = t / fast_cos(0.55501467f);
            view_projection_setup();
            model->x34 &= 0xFFBE;
            break;
        }
    wait:
        frame_draw_callback_add(upgrade_screen_darken, 0);
        break;
    case 1:
        upgrade_model_place_004C99F8(weapon_upgrade_state.moby);
        if (timer_tick_short(&weapon_upgrade_state.timer)) {
            weapon_upgrade_state.state = 2;
            weapon_upgrade_state.flag34 = 0;
            weapon_upgrade_state.timer = (upgrade_charge_frames * 5 + 2) / 6;
            weapon_upgrade_state.step = 1.0f / weapon_upgrade_state.timer;
        }
        break;
    case 2: {
        u8 *m2 = weapon_upgrade_state.moby;
        upgrade_model_place_004C99F8(m2);
        upgrade_charge_particles_004C99F8(m2);
        if (timer_tick_short(&weapon_upgrade_state.timer)) {
            weapon_upgrade_state.timer = 2;
            weapon_upgrade_state.state = 3;
            weapon_upgrade_state.fade = 0x80;
            frame_draw_callback_add(upgrade_screen_flash, 0);
        }
        break;
    }
    case 3: {
        u8 *m3 = weapon_upgrade_state.moby;
        frame_draw_callback_add(upgrade_screen_flash, 0);
        if (timer_tick_short(&weapon_upgrade_state.timer)) {
            weapon_upgrade_state.timer = 10;
            weapon_upgrade_state.state = 4;
            weapon_upgrade_state.moby = upgrade_model_swap(m3);
            weapon_model_state_set(weapon_upgrade_state.moby, weapon_upgrade_state.item, (item_weapon_rows[weapon_upgrade_state.item] + weapon_table_l01)->b + 1);
        }
        break;
    }
    case 4:
        if (weapon_upgrade_state.moby) upgrade_model_place_004C99F8(weapon_upgrade_state.moby);
        frame_draw_callback_add(upgrade_screen_flash, 0);
        weapon_upgrade_state.fade = (f32)weapon_upgrade_state.timer / 12.0f * 128.0f;
        if (timer_tick_short(&weapon_upgrade_state.timer)) {
            weapon_upgrade_state.fade = 0;
            weapon_upgrade_state.state = 5;
            weapon_upgrade_state.timer = (upgrade_hold_frames * 5 + 2) / 6;
        }
        break;
    case 5:
        if (weapon_upgrade_state.moby) upgrade_model_place_004C99F8(weapon_upgrade_state.moby);
        if (timer_tick_short(&weapon_upgrade_state.timer)) {
            weapon_upgrade_state.timer = 2;
            weapon_upgrade_state.state = 6;
        }
        break;
    case 6:
        if (weapon_upgrade_state.moby) upgrade_model_place_004C99F8(weapon_upgrade_state.moby);
        frame_draw_callback_add(upgrade_screen_darken, 0);
        if (timer_tick_short(&weapon_upgrade_state.timer)) {
            Stream_004C99F8 *s6;
            weapon_upgrade_state.flag0D = weapon_upgrade_state.flag0E = 1;
            weapon_upgrade_state.timer = 0;
            weapon_upgrade_state.step = 1.0f / ((upgrade_fade_frames * 5 + 2) / 6);
            D_001A4DC0[0] = ((upgrade_fade_frames + 5) * 5 + 2) / 6;
            display_moby_hide();
            weapon_upgrade_state.moby = 0;
            weapon_level_up(weapon_upgrade_state.item, 0);
            s6 = &sound_stream_state;
            if (s6->mode0 != 6 && s6->mode0 != 7) s6->mode0 = 5;
            if (s6->mode1 != 6 && s6->mode1 != 7) s6->mode1 = 5;
            weapon_level_message(weapon_upgrade_state.item);
            hero_item_request(weapon_upgrade_state.item);
            weapon_upgrade_state.state = 7;
        }
        break;
    case 7:
        if (weapon_upgrade_state.timer++ >= (upgrade_fade_frames * 5 + 2) / 6) {
            game_mode_push(0, 2, 0, 0, 0);
            camera_fov_set(0, 0, 3, 1.11002934f, 0.00499999989f, 0.200000003f, 0.0f);
            D_L01_001D7B88 = 0xE0;
            zoom_scaled_distances_set(1);
        } else {
            frame_draw_callback_add(upgrade_screen_darken, 0);
        }
        break;
    }
}
/* localdecomp:end func_L01_004C99F8 */

/* localdecomp:start func_L01_004CA088 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x10];
    Vec4_004C4AD8 position;
    u8 pad20[0x8A];
    s16 class_id;
    u8 padAC[0x44];
    Vec4_004C4AD8 rotation;
} UpgradeModelMoby;
extern Vec4_004C4AD8 camera_forward;
extern Vec4_004C4AD8 camera_position[];
extern u8 weapon_upgrade_uses_held_moby;
extern f32 upgrade_model_offset_x, upgrade_model_offset_y, upgrade_model_offset_z, upgrade_large_offset_x, upgrade_large_offset_y;
__asm__(".extern D_L01_001DB014, 4");
__asm__(".extern D_L01_001DB018, 4");
__asm__(".extern D_L01_001DB01C, 4");
__asm__(".extern D_L01_001DB020, 4");
__asm__(".extern D_L01_001DB024, 4");
/* Holds the displayed weapon in front of the camera, spinning it and offsetting it by class,
   then draws the arcs around it. */
void upgrade_model_place(void *model) {
    extern void vec_scale(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern f32 angle_add(f32, f32);
    extern void mat3_from_euler_vu0(Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    extern void moby_update_bounds(void *);
    extern void upgrade_arcs_draw_004CA088();
    UpgradeModelMoby *moby = model;
    Vec4_004C4AD8 offset;
    Vec4_004C4AD8 matrix[3];
    Vec4_004C4AD8 temp;
    s32 is_extra_far = 0, is_large;
    if (moby->class_id == 0xC5A || moby->class_id == 0xA65) is_extra_far = 1;
    is_large = 0;
    if (moby->class_id == 0x879 || moby->class_id == 0xAF6 || moby->class_id == 0x907 || moby->class_id == 0xE7A || is_extra_far) is_large = 1;
    if (is_extra_far) vec_scale(&offset, &camera_forward, 2.5f);
    else if (is_large) vec_scale(&offset, &camera_forward, 2.0f);
    else vec_scale(&offset, &camera_forward, 3.0f);
    vec_add_ba(&moby->position, &camera_position[0], &offset);
    if (weapon_upgrade_uses_held_moby) moby->rotation.x = angle_add(moby->rotation.x, 0.03490658476948738f);
    else moby->rotation.z = angle_add(moby->rotation.z, 0.03490658476948738f);
    mat3_from_euler_vu0(matrix, &moby->rotation);
    if (weapon_upgrade_uses_held_moby) {
        if (is_large) {
            vec_scale(&temp, &matrix[1], upgrade_large_offset_y);
            vec_add_ab(&moby->position, &moby->position, &temp);
            vec_scale(&temp, &matrix[0], upgrade_large_offset_x);
            vec_add_ab(&moby->position, &moby->position, &temp);
        } else {
            vec_scale(&temp, &matrix[1], upgrade_model_offset_y);
            vec_add_ab(&moby->position, &moby->position, &temp);
            vec_scale(&temp, &matrix[0], upgrade_model_offset_x);
            vec_add_ab(&moby->position, &moby->position, &temp);
        }
    } else {
        vec_scale(&temp, &matrix[2], upgrade_model_offset_z);
        vec_add_ab(&moby->position, &moby->position, &temp);
    }
    moby_update_bounds(moby);
    upgrade_arcs_draw_004CA088(moby);
}
/* localdecomp:end func_L01_004CA088 */

/* localdecomp:start func_L01_004CA270 */
typedef int Q_004CA270 __attribute__((mode(TI)));
typedef struct { u8 pad[8]; s32 slot; u8 pC[4]; s32 id; u8 p14[0xF0 - 0x14]; } WeaponTableRow;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_004CA270;
typedef struct { u8 pad[0x20]; u8 *moby; u8 pad24[0x50 - 0x24]; } Item_004CA270;
typedef struct { u8 p[0x11E0]; Item_004CA270 items[7]; u8 gap[0x2614 - 0x1410]; s32 slots[7]; } H_004CA270;
extern short weapon_upgrade_next_row;
extern Ent_004C4F88 weapon_table_l01[];
extern S_4C4A18 hero;
extern s32 equipped_gun[] __attribute__((section(".sdata")));
extern void display_moby_hide(void);
extern void moby_remove(void *);
extern s32 gadget_is_ready(s32);
extern void gadget_prefetch(s32);
extern void disc_read_update(s32);
extern void gadget_select(s32);

/* Replaces the old weapon model with the upgraded one at the same place and returns it. For the
   given weapon table row it loads the gadget if needed and clears the hero's cached moby for its
   slot. */
u8 *upgrade_model_swap(u8 *old_model) {
    s32 row = weapon_upgrade_next_row;
    V_004CA270 pos, rot;
    u8 *model;

    *(Q_004CA270 *)&pos = *(Q_004CA270 *)(old_model + 0x10);
    *(Q_004CA270 *)&rot = *(Q_004CA270 *)(old_model + 0xF0);
    if (row == 0xA7 || row == 0xC0 || row == 0xC1 || row == 0xC2 || row == 0xC3 || row == 0xC4 || row == 0xC5) {
        display_moby_hide();
    } else {
        WeaponTableRow *r;
        moby_remove(old_model);
        r = &((WeaponTableRow *)weapon_table_l01)[row];
        if (!gadget_is_ready(r->id)) {
            gadget_prefetch(r->id);
            disc_read_update(1);
        }
        gadget_select(r->id);
    }
    if ((u32)(row - 0x57) < 8) {
        model = display_moby_set_class(0x1ADA, 0, 0);
    } else {
        model = display_moby_set_class(((WeaponTableRow *)weapon_table_l01)[row].id, -1, 0);
    }
    if (model) {
        s32 slot;
        H_004CA270 *h;
        Item_004CA270 *it;
        *(Q_004CA270 *)(model + 0x10) = *(Q_004CA270 *)&pos;
        *(Q_004CA270 *)(model + 0xF0) = *(Q_004CA270 *)&rot;
        slot = ((WeaponTableRow *)weapon_table_l01)[row].slot;
        h = (H_004CA270 *)&hero;
        equipped_gun[slot] = 0;
        it = &h->items[slot];
        it->moby = 0;
        h->slots[slot] = 0;
    }
    return model;
}
/* localdecomp:end func_L01_004CA270 */

/* localdecomp:start func_L01_004CA3F0 */

extern ScreenSize screen_state;
extern s16 weapon_upgrade_timer;
extern f32 weapon_upgrade_step;
extern void packet_set_gs_register(s32, s32);
extern void fx_screen_rect(s32, s32, s32, s32, long);

/* Draws a black full-screen rectangle that fades in as the upgrade timer counts down. */
void upgrade_screen_darken(void)
{
    s32 alpha;

    packet_set_gs_register(66, 68);
    alpha = (s32)((1.0f - (f32)weapon_upgrade_timer * weapon_upgrade_step) * 255.0f);
    fx_screen_rect(0, screen_state.unk152, 0, screen_state.unk150, alpha << 24);
}
/* localdecomp:end func_L01_004CA3F0 */

/* localdecomp:start func_L01_004CA478 */
#include "vu0.h"
extern Vec4_004C4AD8 camera_position[];
extern f32 upgrade_particle_scale;
__asm__(".extern D_L01_001DB028, 4");
extern u8 zero_vector[8];
extern u8 *sparkle_textures[];
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
/* Spawns the upgrade sequence's charging particles along a line in front of the camera, drawing
   closer to it as the timer runs out. */
void upgrade_charge_particles(void *model) {
    extern void vec_scale(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void vec3_lerp(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    Vec4_004C4AD8 temp, far, near, pos;
    u8 *particle;
    s32 phase = weapon_upgrade_state.flag34;
    f32 scale;
    vec_scale(&temp, &camera_position[2], 9.0f);
    vec_add_ba(&far, &camera_position[0], &temp);
    vec_scale(&temp, &camera_position[2], 0.1f);
    vec_add_ab(&near, &camera_position[0], &temp);
    vec3_lerp(&pos, &near, &far, (f32)weapon_upgrade_state.timer * weapon_upgrade_state.step);
    scale = upgrade_particle_scale * 210000.0f;
    particle = particle_spawn_flame(&pos, zero_vector, 3, 0x804020, phase, 127, 127, scale, scale, 0.0f, 0);
    if (particle != 0) {
        u8 type;
        particle[0] = 255;
        type = *sparkle_textures[0];
        particle[9] = 64;
        particle[2] = type;
    }
    phase = (phase + 128) % 255;
    particle = particle_spawn_flame(&pos, zero_vector, 3, 0x804020, phase, 127, 127, scale, scale, 0.0f, 0);
    if (particle != 0) {
        u8 type;
        particle[0] = 255;
        type = *sparkle_textures[0];
        particle[9] = 64;
        particle[2] = type;
    }
    scale *= 0.5f;
    particle = particle_spawn_flame(&pos, zero_vector, 3, 0xBFBFBF, phase, 127, 127, scale, scale, 0.0f, 0);
    if (particle != 0) {
        u8 type;
        particle[0] = 255;
        type = *sparkle_textures[0];
        particle[9] = 64;
        particle[2] = type;
    }
    weapon_upgrade_state.flag34++;
}
/* localdecomp:end func_L01_004CA478 */

/* localdecomp:start func_L01_004CA6A8 */
extern void fx_screen_rect(s32, s32, s32, s32, long);
extern void packet_set_gs_register(s32, s32);
extern ScreenSize screen_state;
extern s16 weapon_upgrade_flash_alpha;
/* Draws a white full-screen flash with the sequence's current fade value as alpha. */
void upgrade_screen_flash(void) {
    ((void (*)(s32, long))packet_set_gs_register)(66, ((long)weapon_upgrade_flash_alpha << 32) | 68);
    {
        s32 c = weapon_upgrade_flash_alpha << 24;
        ((void (*)(s32, s32, s32, s32, s32))fx_screen_rect)(0, ((Ent_004C6A70 *)&screen_state)[0].b, 0, ((Ent_004C6A70 *)&screen_state)[0].a, c | 0xFFFFFF);
    }
}
/* localdecomp:end func_L01_004CA6A8 */

/* localdecomp:start func_L01_004CA710 */
#include "vu0.h"
extern Vec4_004C4AD8 camera_position[];

extern f32 D_L01_001DB02C, D_L01_001DB030, D_L01_001DB034, D_L01_001DB038;
__asm__(".extern D_L01_001DB02C, 4");
__asm__(".extern D_L01_001DB030, 4");
__asm__(".extern D_L01_001DB034, 4");
__asm__(".extern D_L01_001DB038, 4");
/* Draws six random lightning arcs between points in front of the camera; the colors swap from
   the sequence's state 3 on. */
void upgrade_arcs_draw(void) {
    extern void vec_scale(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void vec_random_direction_length(void *, f32, f32);
    extern s32 rand_int(s32, s32);
    extern void beam_effect_spawn(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
    Vec4_004C4AD8 temp, start, end, offset;
    s32 i;
    i=5; do {
        vec_scale(&temp, &camera_position[2], 9.0f);
        vec_add_ba(&start, &camera_position[0], &temp);
        vec_random_direction_length(&end, 0.1f, 3.0f);
        vec_scale(&temp, &camera_position[2], 3.0f);
        vec_add_ba(&offset, &camera_position[0], &temp);
        vec_add_ab(&end, &offset, &end);
        if (weapon_upgrade_state.state>=3) {
            beam_effect_spawn(&start,&end,(rand_int(8,12)*5+2)/6,D_L01_001DB02C,D_L01_001DB030,D_L01_001DB034,D_L01_001DB038,0x808080,0x808080,0xFF105F,0x1010FF,0x1010FF);
        } else {
            beam_effect_spawn(&start,&end,(rand_int(8,12)*5+2)/6,D_L01_001DB02C,D_L01_001DB030,D_L01_001DB034,D_L01_001DB038,0x808080,0x808080,0x5F10FF,0xFF1010,0xFF1010);
        }
    } while (--i >= 0);
}
/* localdecomp:end func_L01_004CA710 */

/* localdecomp:start func_L01_004CA8C8 */
extern void queue_clear_packet(s32);
extern void fill_screen_rgba();
extern void draw_frame(s32);
extern s16 D_L01_001E110E;
extern s32 draw_layer_mask;

/* Draws the upgrade sequence's backdrop: a half-transparent black screen rectangle, then a
   background color that depends on the flag at D_L01_001E110E. */
void upgrade_backdrop_draw(void) {
    queue_clear_packet(0);
    fill_screen_rgba(0, 0, 0, 0x80);
    if (D_L01_001E110E != 0) {
        draw_layer_mask = 0x100FF;
    } else {
        draw_layer_mask = 0x70;
    }
    draw_frame(0);
}
/* localdecomp:end func_L01_004CA8C8 */

/* localdecomp:start func_L01_004CA928 */
extern s32 game_mode_current_004CA928;
__asm__(".extern D_L01_001D6694_004CA928, 16");
extern s32 D_001D4CEC_sda;
__asm__(".extern D_001D4CEC_sda, 4");
extern u8 D_L01_001E002C[] __attribute__((section(".sdata")));
extern u8 *moby_list_head;
__asm__(".extern D_L01_001E0028, 4");
extern u8 D_L01_001E110C;
extern u8 D_L01_001E110D;
extern s32 particle_last_index;
extern u8 *particle_array;
/* Per-frame update while the upgrade sequence runs: advances the few moby classes that stay
   alive, steps the sequence and updates its particles. */
void weapon_upgrade_frame(void) {
    extern void gfx_set_fill_color(s32, s32, s32);
    extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
    extern s32 frame_update_is_skipped(void);
    extern void front_reset_frame_draw_counts(void);
    extern void front_sound_update(void);
    extern u8 *moby_update_list_build(void *);
    extern void moby_update_bounds(void *);
    extern void moby_anim_advance(void *);
    extern void hero_tick(void);
    extern void camera_manager_update(void);
    extern void weapon_upgrade_update(void);
    extern void particle_flame_update(void *);
    extern void level_frame_count_update(void);
    u8 *moby;
    s32 i;
    gfx_set_fill_color(0, 0, 0);
    if (game_mode_current_004CA928 == 0 && (D_001D4CEC_sda & 1)) {
        if (game_mode_push(4, 1, 1, 0, 0) == 0) return;
    }
    if (frame_update_is_skipped() != 0) return;
    front_reset_frame_draw_counts();
    front_sound_update();
    moby = moby_list_head = moby_update_list_build(D_L01_001E002C);
    while (moby != 0) {
        if (*(s8 *)(moby + 0x20) >= 0) {
            if (*(s16 *)(moby + 0xAA) == 0xDC1) {
                (*(void (**)(void *))(moby+0x64))(moby);
                if (!(*(u16 *)(moby+0x34) & 4)) moby_update_bounds(moby);
            } else if (*(s16 *)(moby+0xAA) == 0xCB2 || *(s16 *)(moby+0xAA) == 0xB02 ||
                       *(s16 *)(moby+0xAA) == 0x259 || *(s16 *)(moby+0xAA) == 0xA5C ||
                       *(s16 *)(moby+0xAA) == 0x1192) {
                moby_anim_advance(moby);
                moby_update_bounds(moby);
            }
        }
        moby = *(u8 **)(moby+0x28);
    }
    if (D_L01_001E110C) hero_tick();
    if ((&D_L01_001E110C)[1]) camera_manager_update();
    weapon_upgrade_update();
    for (i=0; i<=particle_last_index; i++) {
        u8 *e = particle_array + (i<<6);
        if ((*(long *)e & 0x80FF) == 0xFF) particle_flame_update(e);
    }
    level_frame_count_update();
}
/* localdecomp:end func_L01_004CA928 */

/* localdecomp:start func_L01_004CAB30 */
/* Ps2EeAs only uses $gp for the record if it knows it is small before the use; `zero_vector`
   is declared small (8 bytes) without a hint, so gcc emits one `la` that Ps2EeAs expands. */
__asm__(".extern D_L01_001DAFEC, 4");
typedef int u128_4CAB30 __attribute__((mode(TI)));
extern s32 carry_platform;
extern S_4C4A18 hero;
extern u8 zero_vector[8];
extern s32 moby_carry_pose(u8 *moby, s32 record, u128_4CAB30 *pos, u8 *facing, u128_4CAB30 *pos_out,
                             u128_4CAB30 *facing_out);

/* vec_copy_unless_flag: copies a position, or while the moving-collision record is set puts it
   through the hero moby's move this frame (moby_carry_pose). */
void vec_copy_unless_flag(u128_4CAB30 *out, u128_4CAB30 *pos) {
    u128_4CAB30 facing_out;
    if (carry_platform != 0) {
        moby_carry_pose(hero.x25C0, carry_platform, pos, zero_vector, out, &facing_out);
    } else {
        *out = *pos;
    }
}
/* localdecomp:end func_L01_004CAB30 */

/* localdecomp:start func_L01_004CAB80 */
__asm__(".extern D_L01_001DAFEC, 4");

/* Carries a position and facing with the recorded platform's motion this frame; copies them
   unchanged when no platform is recorded. */
void carry_pose_unless_flag(u128_4CAB30 *out, u128_4CAB30 *pos, u128_4CAB30 *facing_out, u8 *facing) {
    if (carry_platform != 0) {
        moby_carry_pose(hero.x25C0, carry_platform, pos, facing, out, facing_out);
    } else {
        *out = *pos;
        *facing_out = *(u128_4CAB30 *)facing;
    }
}
/* localdecomp:end func_L01_004CAB80 */

/* localdecomp:start func_L01_004CABD8 */
__asm__(".extern D_L01_001DAFEC, 4");
extern s32 carry_platform;
extern s32 hero_moby[];

/* Adds the recorded platform's motion this frame to a position; copies it unchanged when no
   platform is recorded. */
void carry_position_by_delta(u128_4CAB30 *out, u128_4CAB30 *pos, s32 mode) {
    extern void moby_carry_delta(s32, s32, s32, u128_4CAB30 *);
    u128_4CAB30 delta;
    if (carry_platform != 0) {
        moby_carry_delta(hero_moby[0], carry_platform, mode, &delta);
        __asm__(
            "lqc2 $vf1, %1\n\t"
            "lqc2 $vf2, %2\n\t"
            "vadd.xyz $vf1, $vf1, $vf2\n\t"
            "sqc2 $vf1, %0"
            : "=m"(*out) : "m"(*pos), "m"(delta) : "vf1", "vf2");
    } else {
        *out = *pos;
    }
}
/* localdecomp:end func_L01_004CABD8 */

/* localdecomp:start func_L01_004CAC40 */
__asm__(".extern D_L01_001DAFEC, 4");
extern s32 carry_platform;
extern s32 hero_moby[];
extern s32 moby_carry_vector(s32, s32, s32 *, s32 *);

/* While a platform is recorded, passes the two records to `moby_carry_vector` with the hero moby
   and that platform; otherwise does nothing. */
void carry_vector_if_platform(s32 *a0, s32 *a1) {
    if (carry_platform != 0) {
        moby_carry_vector(hero_moby[0], carry_platform, a1, a0);
    }
}
/* localdecomp:end func_L01_004CAC40 */

/* localdecomp:start func_L01_004CAC78 */
#include "vu0.h"
extern Vec4_004C4AD8 fps_aim_pos[];
/* Writes into out a vector of length scale from pos toward the hero's aim point, kept within
   angle of a hero direction; within 4 units of the aim point the cone is ten times narrower. */
void aim_bend_to_point(Vec4_004C4AD8 *out, Vec4_004C4AD8 *pos, f32 scale, f32 unused, f32 angle)
{
    extern f32 vec_length(Vec4_004C4AD8 *);
    extern void vec_set_length(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern f32 vec3_dot(Vec4_004C4AD8 *, T_004C4AD8 *);
    extern f32 fast_cos(f32);
    extern void vec3_cross(Vec4_004C4AD8 *, Vec4_004C4AD8 *, T_004C4AD8 *);
    extern void vec_rotate_axis(Vec4_004C4AD8 *, T_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void vec_scale(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    Vec4_004C4AD8 axis;
    Vec4_004C4AD8 *aim_point = fps_aim_pos;
    T_004C4AD8 *facing;
    f32 dot;
    vec_sub_ab(out, aim_point, pos);
    if (vec_length(out) < 4.0f) {
        angle *= 0.1f;
        vec_set_length(out, out, 1.0f);
        facing = (T_004C4AD8 *)((u8 *)aim_point - 0xF60);
        dot = vec3_dot(out, facing);
        if (dot < fast_cos(angle)) goto rotate;
        vec_scale(out, out, scale);
    } else {
        vec_set_length(out, out, 1.0f);
        facing = (T_004C4AD8 *)((u8 *)aim_point - 0xF60);
        dot = vec3_dot(out, facing);
        if (dot < fast_cos(angle)) {
rotate:
            vec3_cross(&axis, out, facing);
            vec_rotate_axis(out, facing, &axis, angle);
            vec_set_length(out, out, scale);
        } else {
            vec_scale(out, out, scale);
        }
    }
}
/* localdecomp:end func_L01_004CAC78 */

/* localdecomp:start func_L01_004CADE8 */
/* Adds a moby to the first free of the list's 64 entries and marks the list in use. Returns the
   entry index, or -1 when full. */
s32 moby_list_add(s32 *list, s32 moby) {
    s32 index = -1;
    s32 i;
    for (i = 0; i < 64; i++) {
        if (list[i] == 0) {
            list[i] = moby;
            index = i;
            list[137] = 1;
            list[136]++;
            list[i + 64] = 0;
            break;
        }
    }
    return index;
}
/* localdecomp:end func_L01_004CADE8 */

/* localdecomp:start func_L01_004CAE60 */
typedef unsigned int Rac2Native_74a5d71aacb394c6_u32;
typedef struct {
    Rac2Native_74a5d71aacb394c6_u32 first[64];
    Rac2Native_74a5d71aacb394c6_u32 second[64];
    unsigned char gap[0x20];
    int count;
    Rac2Native_74a5d71aacb394c6_u32 current;
} Rac2Native_74a5d71aacb394c6_ExtraIndexState48;
extern int func_0011A930(int, void (*)(void), int);

/* Removes entry index from a moby list, clearing the in-use flag once it is empty. (From
   rac2-decomp's func_00300300, renamed.) */
void moby_list_remove(Rac2Native_74a5d71aacb394c6_ExtraIndexState48 *list, int index) {
    list->first[index] = 0;
    list->second[index] = 0;
    if (--list->count == 0) {
        list->current = 0;
    }
}
/* localdecomp:end func_L01_004CAE60 */

/* localdecomp:start func_L01_004CAE90 */

extern u8 hero_position[];
extern f32 vec_distance_squared(void *, void *);

/* Marks and collects the listed mobys nearest to the point at `hero_position`, up to the list's
   chosen-count limit. */
void nearest_mobys_pick(MobyList *list) {
    f32 d[64];
    int seen;
    int i;

    if (list->n224 == 0) {
        return;
    }
    seen = 0;
    for (i = 0; i < 64; i++) {
        if (list->a[i] != 0) {
            list->b[i] = 0;
            seen++;
            d[i] = vec_distance_squared(hero_position, (u8 *)list->a[i] + 16);
        }
        if (seen == list->n220) {
            break;
        }
    }
    for (i = 0; i < list->n228 && i < list->n220; i++) {
        f32 best = 9999.0f;
        int best_index = -1;
        int j;

        for (j = 0; j < 64; j++) {
            if (d[j] < best && list->b[j] == 0 && list->a[j] != 0) {
                best = d[j];
                best_index = j;
            }
        }
        list->c[i] = list->a[best_index];
        list->b[best_index] = 1;
    }
}
/* localdecomp:end func_L01_004CAE90 */

LINKER_REMNANT("asm/levels", func_L01_004CB008);

/* localdecomp:start func_L01_004CB018 */
/* Maps a material number to a class: 2 for materials 0, 13 and 14, 1 for 1, 3, 11 and 12, else
   0. */
int material_class(int material)
{
    int material_kind = 0;
    if (material == 0 || material == 14 || material == 13) {
        material_kind = 2;
    } else if (material == 1 || material == 3 || material == 11 || material == 12) {
        material_kind = 1;
    }
    return material_kind;
}
/* localdecomp:end func_L01_004CB018 */

/* localdecomp:start func_L01_004CB068 */
extern u8 *moby_array;
extern u8 *moby_list_last;
extern u8 *class_135f_mobys;

/* Collects up to 16 mobys of class 0x135F into the table at `class_135f_mobys`, zeroing the unused
   entries. */
void func_L01_004CB068(void)
{
    u8 *moby = moby_array;
    int count = 0;

    while ((u32)moby <= (u32)moby_list_last) {
        if (*(s16 *)(moby + 0xAA) == 0x135F) {
            ((u8 **)&class_135f_mobys)[count++] = moby;
            if (count >= 16)
                break;
        }
        moby += 0x100;
    }
    while (count < 16)
        ((u8 **)&class_135f_mobys)[count++] = 0;
}
/* localdecomp:end func_L01_004CB068 */

LINKER_REMNANT("asm/levels", func_L01_004CB120);

/* localdecomp:start func_L01_004CB128 */
#include "vu0.h"
/* Writes the point to aim at on a moby into out: the given class point, or else its position
   raised by its damage record's height (with fixed points for classes 0x1AB8 and 0x1C08).
   Returns 0 without a moby. */
s32 target_mark_draw(Vec4_004C4AD8 *out, u8 *moby, s32 joint) {
    extern void moby_point_position(void *, s32, void *);
    extern u8 *moby_damage_record(u8 *moby);
    extern void vec_scale(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    u8 *damage_record;
    if (moby != 0) {
        if (joint != 0) {
            moby_point_position(moby, joint, out);
            return 1;
        }
        *(vu0_q *)out = *(vu0_q *)(moby + 16);
        damage_record = moby_damage_record(moby);
        if (damage_record != 0) {
            vec_scale(out, (Vec4_004C4AD8 *)(moby + 224), *(f32 *)(damage_record + 16));
            vec_add_ab(out, out, moby + 16);
            if (*(s16 *)(moby + 170) == 0x1AB8) {
                moby_point_position(moby, 4, out);
            }
            if (*(s16 *)(moby + 170) == 0x1C08) {
                moby_point_position(moby, 5, out);
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004CB128 */

/* localdecomp:start func_L01_004CB1F0 */
typedef struct {
    u8 pad0[0x15F0];
    f32 look_cam_weight;
    u8 pad15F4[0x16D4 - 0x15F4];
    f32 reticle_pulse;
    s32 crosshair_fade;
} HeroCrosshairView;
extern f32 angle_add(f32 angle, f32 step);
extern f32 fast_sin(f32 angle);
extern u32 colour_lerp(u32 from, u32 to, f32 t);

/* crosshair_colour: fades in over 20 counts (5 alpha a count) and pulses between green and
   white, the phase moving deg_per_s; solid red while the free-look target's weight is above
   the threshold. */
u32 crosshair_colour(f32 threshold, f32 deg_per_s) {
    u32 alpha;
    u32 colour;
    (*(HeroCrosshairView *)&hero).crosshair_fade++;
    if ((*(HeroCrosshairView *)&hero).crosshair_fade > 20) {
        (*(HeroCrosshairView *)&hero).crosshair_fade = 20;
    }
    /* degrees a second to radians a frame */
    (*(HeroCrosshairView *)&hero).reticle_pulse =
        angle_add((*(HeroCrosshairView *)&hero).reticle_pulse, deg_per_s * 0.0174532924f * 0.0200000014f);
    alpha = ((*(HeroCrosshairView *)&hero).crosshair_fade * 5) << 24;
    /* green (0x0F, 0xFF, 0x00) to white, by 0.5 + 0.5 sin */
    colour = colour_lerp(alpha | 0xFF0F, alpha | 0xFFFFFF,
                           fast_sin((*(HeroCrosshairView *)&hero).reticle_pulse) * 0.5f + 0.5f);
    if (threshold < (*(HeroCrosshairView *)&hero).look_cam_weight) {
        colour = 0x600000FF; /* red */
    }
    return colour;
}
/* localdecomp:end func_L01_004CB1F0 */

/* localdecomp:start func_L01_004CB2D8 */
__asm__(".extern D_L01_001DB03C, 4");
extern s32 ground_carry_end_frame;
extern s32 frame_counter;
extern u8 *hero_ground_moby[];

/* While the ground-carry window lasts, records the moby under the hero as the carrying platform
   and returns its class id (1 on level ground); afterwards clears it and returns 0. */
s32 hero_ground_carry_check(void) {
    u8 *ground_moby;

    if (ground_carry_end_frame >= frame_counter) {
        ground_moby = hero_ground_moby[0];
        carry_platform = (s32)ground_moby;
        if (ground_moby != 0) {
            return *(s16 *)(ground_moby + 0xAA);
        }
        return 1;
    }
    carry_platform = 0;
    return 0;
}
/* localdecomp:end func_L01_004CB2D8 */

LINKER_REMNANT("asm/levels", func_L01_004CB318);

/* localdecomp:start func_L01_004CB320 */
extern s32 holo_shield_slots[] __attribute__((section(".sdata")));
/* Restores collision on the four listed mobys from their class data. */
void moby_list_coll_on(void) {
    s32 *slot = holo_shield_slots;
    s32 i;
    for (i = 3; i >= 0; i--, slot++) {
        u8 *moby = (u8 *)*slot;
        if (moby) {
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        }
    }
}
/* localdecomp:end func_L01_004CB320 */

/* localdecomp:start func_L01_004CB358 */
extern s32 holo_shield_slots[] __attribute__((section(".sdata")));
/* Turns collision off on the four listed mobys. */
void moby_list_coll_off(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (holo_shield_slots[i] != 0) {
            *(s32 *)(holo_shield_slots[i] + 0x98) = 0;
        }
    }
}
/* localdecomp:end func_L01_004CB358 */

/* localdecomp:start func_L01_004CB388 */
/* Case labels are decoded from the PAL table at 0x002BD880; see the retained table evidence. */
typedef struct { u8 pad[0x7C]; s16 state; } Obj_004CB388;
/* Sets the value at +0x7C of a weapon model according to which weapon it is and its level;
   probably selects which upgrade parts show. */
void weapon_model_state_set(u8 *model, s32 item, s32 level) {
    switch (item) {
    case 39:
        if (level >= 2) ((Obj_004CB388 *)model)->state = 3;
        else if (level == 1) ((Obj_004CB388 *)model)->state = 2;
        break;
    case 47:
        if (level >= 2) ((Obj_004CB388 *)model)->state = 3;
        else if (level == 1) ((Obj_004CB388 *)model)->state = level;
        break;
    case 55:
        if (level >= 3) ((Obj_004CB388 *)model)->state = 7;
        if (level == 2) ((Obj_004CB388 *)model)->state = 3;
        else if (level == 1) ((Obj_004CB388 *)model)->state = 2;
        break;
    case 63: case 71: case 119:
        if (level == 2) ((Obj_004CB388 *)model)->state = 3;
        else if (level == 1) ((Obj_004CB388 *)model)->state = level;
        else if (level >= 3) ((Obj_004CB388 *)model)->state = 7;
        break;
    case 79: case 95: case 143:
        if (level >= 3) ((Obj_004CB388 *)model)->state = 7;
        if (level == 2) ((Obj_004CB388 *)model)->state = 3;
        else if (level == 1) ((Obj_004CB388 *)model)->state = level;
        break;
    case 87:
        if (level >= 4) ((Obj_004CB388 *)model)->state = 5;
        if ((u32)(level - 1) < 3) ((Obj_004CB388 *)model)->state = 9;
        else if (level == 0) ((Obj_004CB388 *)model)->state = 1;
        break;
    case 103: case 127:
        if (level >= 2) ((Obj_004CB388 *)model)->state = 3;
        else if (level == 1) ((Obj_004CB388 *)model)->state = 2;
        break;
    case 111:
        if (level == 1) ((Obj_004CB388 *)model)->state = level;
        else if (level == 2) ((Obj_004CB388 *)model)->state = 3;
        else if (level >= 3) ((Obj_004CB388 *)model)->state = 7;
        break;
    case 151:
        if (level >= 3) ((Obj_004CB388 *)model)->state = 7;
        if (level == 2) ((Obj_004CB388 *)model)->state = 6;
        else if (level == 1) ((Obj_004CB388 *)model)->state = 4;
        break;
    case 135:
        if (level == 2) ((Obj_004CB388 *)model)->state = 3;
        else if (level == 1) ((Obj_004CB388 *)model)->state = level;
        else if (level >= 3) ((Obj_004CB388 *)model)->state = 25;
        break;
    }
}
/* localdecomp:end func_L01_004CB388 */

/* localdecomp:start func_L01_004CB540 */
extern u8 D_L01_001DB084_004CB540;
/* Sets the byte flag D_L01_001DB084; the HUD panel draw raises it around the quick select ring. */
void func_L01_004CB540(u8 value) { D_L01_001DB084_004CB540 = value; }
/* localdecomp:end func_L01_004CB540 */

/* localdecomp:start func_L01_004CB548 */
extern u8 D_L01_001DB084_004CB548;

/* Returns the byte flag D_L01_001DB084. */
u8 func_L01_004CB548(void) {
    return D_L01_001DB084_004CB548;
}
/* localdecomp:end func_L01_004CB548 */
