#include "common.h"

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
} Ent_004C45F8;
typedef struct {
    s32 w0;
    s32 w4;
    s32 pad8[2];
} E_4C46A8;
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
} E_4C4A18;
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
    s32 f4648;
} Game_004C5038;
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
} Obj_4C5DE0;
typedef struct {
    u8 pad0[336];
    s16 unk150;
    s16 unk152;
} G4C67B8;
typedef struct { u8 pad[336]; s16 a; s16 b; } Ent_004C6A70;
typedef struct {
    int a[64];
    int b[64];
    int c[8];
    int n220;
    int n224;
    int n228;
} S_4C7228;

LINKER_REMNANT("asm/levels", func_L01_004C6618);

/* localdecomp:start func_L01_004C6620 */
typedef struct {
    s32 x,y,z;
    u16 width,height;
} Box_004C6620;
typedef struct {
    f32 x,y;
    u8 pad8[0x1E - 8];
    u16 mask;
    u8 pad20[0x1190-0x20];
} Sector_004C6620;
__asm__(".extern D_L01_001E1098, 16");
extern s32 D_L01_001E1098[] __attribute__((section(".sdata")));
extern Box_004C6620 *D_L01_001E1094;
__asm__(".extern D_L01_001E1090, 16");
extern Sector_004C6620 *D_L01_001E1090;
__asm__(".extern D_L01_001DAEA8, 16");
extern f32 D_L01_001DAEA8[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAEB0, 16");
extern f32 D_L01_001DAEB0[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAEAC, 16");
extern f32 D_L01_001DAEAC[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAEB4, 16");
extern f32 D_L01_001DAEB4[] __attribute__((section(".sdata")));
/* Returns the index of the water tile under the point (x, y, z), or -1. A tile counts when the
   point lies in its box (world units times 1024, 2048 deep) and its 16-bit mask has the bit set
   for the 4x4-cell block the point falls in. */
s32 func_L01_004C6620(f32 x,f32 y,f32 z)
{
    s32 iy=(s32)(y*1024.0f);
    s32 iz=(s32)(z*1024.0f);
    s32 ix=(s32)(x*1024.0f);
    s32 i=0;
    Box_004C6620 *box=D_L01_001E1094;
    Sector_004C6620 *tile;
    if (D_L01_001E1098[0]>0) {
    f32 offsetX=D_L01_001DAEA8[0];
    f32 scaleX=D_L01_001DAEB0[0];
    f32 offsetY=D_L01_001DAEAC[0];
    f32 scaleY=D_L01_001DAEB4[0];
    tile=D_L01_001E1090;
    do {
        if (ix>=box->x && iy>=box->y && iz>=box->z && ix<box->x+box->width && iy<box->y+box->height && iz<box->z+2048) {
            s32 cx=(s32)((x-(tile->x+offsetX))/scaleX);
            s32 cy=(s32)((y-(tile->y+offsetY))/scaleY);
            if ((s32)(tile->mask & (u16)(1U<<(((cx>>2)&3)|(cy&12)))) > 0) return i;
        }
        i++;tile++;box++;
    } while(i<D_L01_001E1098[0]);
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
} Layer_004C67A0;
typedef struct {
    f32 x, y, z;
    u8 nb[8];
    u8 pad14[0x3C];
    Layer_004C67A0 b[3];
} Tile_004C67A0;
extern s32 D_L01_001DAE80 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAE80, 4");
extern s32 D_L01_001DAE88 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAE88, 4");

/* Disturbs the height grids of the water tiles within radius (in cells) of (x, y), by strength
   divided by the distance. With add set the value is added to the current layer; otherwise it is
   written to the other layer only where it is the larger wave. Edge cells are copied into the
   borders of the neighboring tiles (255 means no neighbor). */
void func_L01_004C67A0(Tile_004C67A0 *tile, s32 count, s32 add, f32 x, f32 y, f32 radius, f32 strength) {
    Tile_004C67A0 *tiles = tile;
    s32 row, col;
    s32 tile_index;

    for (tile_index = 0; tile_index < count; tile_index++, tile++) {
        f32 oy;
        f32 cy = (y - (tile->y + D_L01_001DAEA8[1])) / D_L01_001DAEA8[3];
        f32 cx = (x - (tile->x + D_L01_001DAEA8[0])) / D_L01_001DAEA8[2];
        s32 ymin = (s32)(cy - radius);
        s32 ymax = (s32)(cy + radius);
        s32 xmin = (s32)(cx - radius);
        s32 xmax = (s32)(cx + radius);
        if (ymin < 0) ymin = 0;
        if (ymax > 15) ymax = 15;
        if (xmax > 15) xmax = 15;
        if (xmin < 0) xmin = 0;
        oy = tile->y + D_L01_001DAEA8[1] + D_L01_001DAEA8[3] * ymin;
        for (row = ymin; row <= ymax; row++) {
            f32 ox = tile->x + D_L01_001DAEA8[0] + D_L01_001DAEA8[2] * xmin;
            for (col = xmin; col <= xmax; col++) {
                f32 dist_sq = (x - ox) * (x - ox) + (y - oy) * (y - oy);
                f32 value;
                if (dist_sq < 1.0f) value = strength;
                else value = strength / sqrt_asm(dist_sq);
                if (add == 0) {
                    f32 old = tile->b[D_L01_001DAE80].grid[row][col];
                    if (fabs_asm(value) < fabs_asm(old)) value = old;
                } else {
                    value += tile->b[D_L01_001DAE88].grid[row][col];
                }
                tile->b[D_L01_001DAE80].grid[row][col] = value;
                if (row < 2 && tile->nb[0] != 255) {
                    if (row == 0) tiles[tile->nb[0]].b[D_L01_001DAE80].n[col] = tile->b[D_L01_001DAE80].grid[0][col];
                    else tiles[tile->nb[0]].b[D_L01_001DAE80].n2[col] = tile->b[D_L01_001DAE80].grid[row][col];
                }
                if (col < 2 && tile->nb[1] != 255) {
                    if (col == 0) tiles[tile->nb[1]].b[D_L01_001DAE80].w[row] = tile->b[D_L01_001DAE80].grid[row][0];
                    else tiles[tile->nb[1]].b[D_L01_001DAE80].w2[row] = tile->b[D_L01_001DAE80].grid[row][col];
                }
                if (row == 15 && tile->nb[2] != 255) tiles[tile->nb[2]].b[D_L01_001DAE80].s[col] = tile->b[D_L01_001DAE80].grid[row][col];
                if (col == 15 && tile->nb[3] != 255) tiles[tile->nb[3]].b[D_L01_001DAE80].e[row] = tile->b[D_L01_001DAE80].grid[row][col];
                if (tile->nb[4] != 255) {
                    if (col == 0 && row == 0) tiles[tile->nb[4]].b[D_L01_001DAE80].c[3] = tile->b[D_L01_001DAE80].grid[0][0];
                    if (col == 1 && row == 0) tiles[tile->nb[4]].b[D_L01_001DAE80].c[4] = tile->b[D_L01_001DAE80].grid[0][1];
                    if (col == 0 && row == 1) tiles[tile->nb[4]].b[D_L01_001DAE80].c[5] = tile->b[D_L01_001DAE80].grid[1][0];
                }
                if (tile->nb[5] != 255 && col == 15 && row == 0) tiles[tile->nb[5]].b[D_L01_001DAE80].c[2] = tile->b[D_L01_001DAE80].grid[0][15];
                if (tile->nb[6] != 255 && col == 0 && row == 15) tiles[tile->nb[6]].b[D_L01_001DAE80].c[1] = tile->b[D_L01_001DAE80].grid[15][0];
                if (tile->nb[7] != 255 && col == 15 && row == 15) tiles[tile->nb[7]].b[D_L01_001DAE80].c[0] = tile->b[D_L01_001DAE80].grid[15][15];
                ox += D_L01_001DAEA8[2];
            }
            oy += D_L01_001DAEA8[3];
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
extern s32 D_L01_001DAE88 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAE88, 4");
extern s32 func_L01_004C6620(f32, f32, f32);
extern void func_0038CE90(Vec4_004C4AD8 *, Vec4_004C4AD8 *, T_004C4AD8 *);
extern void func_0038CF68(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);

/* Gets the water surface at (x, y, z): the bilinearly interpolated height into height and the
   surface normal into normal, either of which may be null. Returns 0 when the point is over no
   water tile. */
s32 func_L01_004C6D40(f32 *height, Vec4_004C4AD8 *normal, f32 x, f32 y, f32 z) {
    Vec4_004C4AD8 slope_x, slope_y;
    Tile_004C6D40 *tile;
    f32 *grid;
    s32 layer_offset;
    s32 tile_index, ix, iy, layer;
    f32 local_x, local_y, u, v, height_00, height_10, height_01, height_11, bottom, top;

    tile_index = func_L01_004C6620(x, y, z);
    if (tile_index < 0) return 0;
    tile = (Tile_004C6D40 *)&D_L01_001E1090[tile_index];
    local_x = x - (tile->x + D_L01_001DAEA8[0]);
    local_y = y - (tile->y + D_L01_001DAEA8[1]);
    ix = (s32)(local_x / D_L01_001DAEA8[2]);
    iy = (s32)(local_y / D_L01_001DAEA8[3]);
    u = (local_x - (f32)ix * D_L01_001DAEA8[2]) / D_L01_001DAEA8[2];
    v = (local_y - (f32)iy * D_L01_001DAEA8[3]) / D_L01_001DAEA8[3];
    grid = tile->cells[0].grid[0];
    layer_offset = D_L01_001DAE88 * 0x5C0;
    layer = D_L01_001DAE88;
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
        slope_x.x = D_L01_001DAEA8[2]; slope_x.y = 0.0f; slope_x.z = height_10 - height_00; slope_x.w = 1.0f;
        slope_y.x = 0.0f; slope_y.y = D_L01_001DAEA8[3]; slope_y.z = height_01 - height_00; slope_y.w = 1.0f;
        func_0038CE90(normal, &slope_x, (T_004C4AD8 *)&slope_y);
        func_0038CF68(normal, normal, 1.0f);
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
} Work_004C70A8;
extern s32 D_001A71A4[];
__asm__(".extern D_001A71A4, 16");
extern s32 D_L01_001D6694;
__asm__(".extern D_L01_001D6694, 16");
extern s32 D_L01_001DFB40;
__asm__(".extern D_L01_001DFB40, 16");
extern u32 D_L01_001DAFF8[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAFF8, 8");
/* landing_marker_draw: the two spinning landing-marker quads at position, facing direction,
   scaled by scale; colours from colors[i] or the default table, texture by mode and quad. */
void func_L01_004C70A8(u8 *position, u8 *direction, f32 scale, u32 *colors, s32 mode) {
    extern s32 func_L01_00511A98(void);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038DB48(f32);
    extern void func_0038D328(void *, void *);
    extern void func_0038D640(void *, void *, void *);
    extern long func_00389598(s32);
    extern void func_0038CE20(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void func_003D2DA0(void *, void *, s32);
    Work_004C70A8 w;
    Vec4_004C4AD8 matrix[4], spinmatrix[4];
    Vec4_004C4AD8 angles, spin;
    Vec4_004C4AD8 *dir=(Vec4_004C4AD8 *)direction;
    s32 i, j, level;
    f32 angle;
    level=D_001A71A4[0];
    if ((u32)(level-23)<2 || level==27 || level==25 || level==26 || level==116) return;
    if (func_L01_00511A98()) return;
    if (D_L01_001D6694==2) return;
    for (i=0;i<2;i++) {
        angles.x=func_0038DAB8(-func_0038D160(sqrt_asm(dir->x*dir->x+dir->z*dir->z),dir->y),1.5707963705062866f);
        angles.y=func_0038D160(dir->z,dir->x);
        angles.z=0;
        angles.w=0;
        spin.x=0;
        angle=func_0038DB48((f32)(D_L01_001DFB40%150)*6.2831854820251465f/150.3333282470703f);
        if ((u8)i&1) angle=-angle;
        spin.y=angle;
        spin.z=0;
        spin.w=0;
        func_0038D328(spinmatrix,&spin);
        func_0038D328(matrix,&angles);
        func_0038D640(matrix,matrix,spinmatrix);
        *(Q_004C70A8 *)&matrix[3]=*(Q_004C70A8 *)position;
        if (!colors) {
            for (j=3;j>=0;j--) w.color[j]=D_L01_001DAFF8[i];
        } else {
            { u32 *p=w.color; for (j=3;j>=0;j--) *p++=colors[i]; }
        }
        if(mode) w.texture=func_00389598((u8)(i&1) ? 87 : 88);
        else w.texture=func_00389598((u8)(i&1) ? 18 : 17);
        w.tag=0xFF9000000260;
        w.prim=0x8000000044;
        w.zero=0;
        w.v[0].x=-1; w.v[0].y=0; w.v[0].z=1; w.v[0].w=1;
        w.v[1].x=1; w.v[1].y=0; w.v[1].z=1; w.v[1].w=1;
        w.v[2].x=-1; w.v[2].y=0; w.v[2].z=-1; w.v[2].w=1;
        w.v[3].x=1; w.v[3].y=0; w.v[3].z=-1; w.v[3].w=1;
        func_0038CE20(&w.v[0],&w.v[0],scale);
        func_0038CE20(&w.v[1],&w.v[1],scale);
        func_0038CE20(&w.v[2],&w.v[2],scale);
        func_0038CE20(&w.v[3],&w.v[3],scale);
        w.uv[0][0]=0; w.uv[0][1]=1;
        w.uv[1][0]=1; w.uv[1][1]=1;
        w.uv[2][0]=0; w.uv[2][1]=0;
        w.uv[3][0]=1; w.uv[3][1]=0;
        func_003D2DA0(&w,matrix,1);
    }
}
/* localdecomp:end func_L01_004C70A8 */

/* localdecomp:start func_L01_004C7438 */
#include "vu0.h"
typedef struct { u8 pad[0x368]; s16 state; u8 gap[0x25C0-0x36A]; u8 *camera; s32 mode; u8 gap2[0x25ED-0x25C8]; u8 disabled; } Hero_004C7438;
extern S_4C4A18 D_001A4BE0;
extern s32 D_L01_001D6740;
extern s32 D_L01_001D673C;
extern u8 *D_001D52FC;
extern Vec4_004C4AD8 D_L01_001E29E0;
/* Works out the velocity to lob something from pos so that it lands on a target: speed along the
   ground, with the upward part set by the flight time and gravity (acceleration). The target is
   the given moby, or, with none, a point between minimum and maximum away ahead of the thrower,
   taken from where the camera looks while the aim button is held. */
void func_L01_004C7438(Vec4_004C4AD8 *velocity, Vec4_004C4AD8 *pos, u8 *moby, u8 *thrower,
                     f32 minimum, f32 maximum, f32 speed, f32 acceleration) {
    extern void func_0038CE20(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void func_003C5180(u128_4C4A18 *, E_4C4A18 *, s32);
    extern void func_L01_005003D0(s32, s32);
    extern s32 func_003A3BB8(s32, s32);
    extern void func_0038CF68(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern f32 func_0038CE68(Vec4_004C4AD8 *, T_004C4AD8 *);
    extern void func_0038CE90(Vec4_004C4AD8 *, Vec4_004C4AD8 *, T_004C4AD8 *);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038D098(f32);
    extern void func_0038D810(Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    extern void func_0038D5F0(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    extern f32 func_0038CEA8(Vec4_004C4AD8 *);
    extern f32 func_L01_004451A8(f32);
    extern void func_0038D000(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    extern f32 *func_00382348(u8 *);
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
        *(u128_4C4A18 *)&basis[0] = *(u128_4C4A18 *)(D_001A4BE0.x25C0+0x10);
        *(u128_4C4A18 *)&basis[1] = *(u128_4C4A18 *)((u8 *)&D_001A4BE0+0x6C0);
        *(u128_4C4A18 *)&basis[2] = *(u128_4C4A18 *)((u8 *)&D_001A4BE0+0x6D0);
        *(u128_4C4A18 *)&basis[3] = *(u128_4C4A18 *)((u8 *)&D_001A4BE0+0x6E0);
    }
    velocity->x=1; velocity->y=0; velocity->z=0; velocity->w=0;
    if (D_001A4BE0.x368 && !D_L01_001D6740)
        func_0038CE20(&down,(Vec4_004C4AD8 *)(D_001A4BE0.x25C0+0xE0),-1.0f);
    else func_003C5180((u128_4C4A18 *)&basis[0],(E_4C4A18 *)&down,0);
    distance=maximum;
    if (!moby) {
        if (((Hero_004C7438 *)&D_001A4BE0)->mode==1) func_L01_005003D0(29,1);
        if ((*(s32 *)(D_001D52FC+0x1A0)&func_003A3BB8(4,0)) && !((Hero_004C7438 *)&D_001A4BE0)->disabled) {
            func_0038CF68(&unit,&D_L01_001E29E0,1.0f);
            angle=func_0038CE68(&unit,(T_004C4AD8 *)&down);
            func_0038CE20(&vertical_part,&down,angle);
            vec_sub_ab(&horizontal, &unit, &vertical_part);
            func_0038CF68(&horizontal,&horizontal,1.0f);
            func_0038CE90(&axis,&unit,(T_004C4AD8 *)&horizontal);
            angle=func_0038CE68(&unit,(T_004C4AD8 *)&horizontal)*0.5f;
            func_0038CE20(&quat,&axis,func_0038D0B0(angle));
            quat.w=func_0038D098(angle);
            func_0038D810(&quat,matrix);
            func_0038D5F0(rotated,matrix,&D_L01_001E29E0);
            plane=-func_0038CE68(&basis[0],(T_004C4AD8 *)&down);
            func_0038CF68(&point,&D_L01_001E29E0,1.0f);
            denominator=func_0038CE68(&down,(T_004C4AD8 *)&point);
            if (denominator>0.0f) {
                func_0038CE20(&point,&point,(func_0038CE68(&down,(T_004C4AD8 *)((u8 *)&D_L01_001E29E0-0x20))+plane)/denominator);
                vec_sub_ba(&point, (u8 *)&D_L01_001E29E0 - 0x20, &point);
                vec_sub_ba(&point, &point, (u8 *)&D_L01_001E29E0 - 0x20);
                angle=func_0038CE68(&point,(T_004C4AD8 *)&down);
                func_0038CE20(&vertical_part,&down,angle);
                vec_sub_ab(&horizontal, &point, &vertical_part);
                distance=func_0038CEA8(&horizontal);
                if (maximum<distance) distance=maximum;
                else if (distance<minimum) distance=minimum;
            }
            distance=maximum*func_L01_004451A8(distance/maximum);
            func_0038D000(velocity,velocity,rotated);
        } else func_0038D000(velocity,velocity,&basis[1]);
        func_0038CF68(velocity,velocity,distance);
        vec_add_ba(&target_pos, velocity, &basis[0]);
    } else {
        if (*(u16 *)(moby+0xAA)==0xA8D || *(u16 *)(moby+0xAA)==0xA8E) {
            damage_record=func_00382348(moby);
            if (damage_record && damage_record[0]>0.0f) {
                if (D_L01_001D673C || D_001A4BE0.x368) {
                    func_0038CE20(&quat,(Vec4_004C4AD8 *)(moby+0xE0),damage_record[4]);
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
    angle=func_0038CE68(&to_target,(T_004C4AD8 *)&down);
    func_0038CE20(&vertical_part,&down,angle);
    vec_sub_ba(&horizontal, &to_target, &vertical_part);
    func_0038CF68(velocity,&horizontal,speed);
    flight_frames=func_0038CEA8(&horizontal)/speed;
    inv_flight_frames=1.0f/flight_frames;
    angle=func_0038CE68(pos,(T_004C4AD8 *)&down);
    func_0038CE20(&start_height,&down,angle);
    angle=func_0038CE68(&target_pos,(T_004C4AD8 *)&down);
    func_0038CE20(&target_height,&down,angle);
    func_0038CE20(&gravity_drop,&down,acceleration*(flight_frames*flight_frames)*0.5f);
    vec_sub_ba(&height_error, &start_height, &target_height);
    vec_add_ba(&height_error, &height_error, &gravity_drop);
    func_0038CE20(&height_error,&height_error,-1.0f);
    func_0038CE20(&vertical_velocity,&height_error,inv_flight_frames);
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
extern S_4C4A18 D_001A4BE0;
extern s32 D_L01_001D6694_004C7A18;
__asm__(".extern D_L01_001D6694_004C7A18,16");
extern s32 D_L01_001D673C_004C7A18,D_L01_001D6740_004C7A18;
__asm__(".extern D_L01_001D673C_004C7A18,4\n.extern D_L01_001D6740_004C7A18,4");
extern s32 D_L01_001DB000;
__asm__(".extern D_L01_001DB000,4");
extern Hit_004C7A18 D_L01_001EAA00_004C7A18;
extern Vec4_004C4AD8 D_L01_001E29C0_004C7A18;
extern Vec4_004C4AD8 D_L01_001E1190 __attribute__((section(".sdata")));
extern Vec4_004C4AD8 D_L01_00251100[];
/* Simulates a thrown object from start under gravity until it hits the world, giving the landing
   point, the surface normal (averaged over the last 15 results), the moby hit and the hit
   material. Returns 1 on a hit; 0 when it falls 20 units without one, times out, or the game is
   not in normal play. */
s32 func_L01_004C7A18(Vec4_004C4AD8 *start,Vec4_004C4AD8 *initialVelocity,
                      Vec4_004C4AD8 *outPosition,Vec4_004C4AD8 *outDirection,
                      void *skip,s32 *outHit,s32 *outIndex,f32 gravity) {
    extern s32 func_L01_004C85C8(u8 *,u128_4C4A18 *,f32,f32,f32);
    extern void func_L01_004C8688(s32,Vec4_004C4AD8 *,Vec4_004C4AD8 *);
    extern void func_L01_004C7D40(void *,void *,f32);
    extern s32 func_003D3CB0_004C7A18(void *,void *,s32,void *,s32);
    extern s32 func_003D5630(void);
    extern s32 func_0038CAD0(void *);
    extern void func_0038CE20(Vec4_004C4AD8 *,Vec4_004C4AD8 *,f32);
    extern void func_0038CF68(Vec4_004C4AD8 *,Vec4_004C4AD8 *,f32);
    extern void func_L01_004C8668(int);
    Vec4_004C4AD8 position,velocity,previous;
    u8 context[0x100] __attribute__((aligned(16)));
    s32 time_left;
    s32 found=0;
    s32 curve_index,i;
    u8 *gbase=(u8 *)&D_001A4BE0;
    if (*(s32 *)(gbase+0x25C4)==0x74 || D_L01_001D6694_004C7A18) return 0;
    *(u128_4C4A18 *)(context+0x10)=*(u128_4C4A18 *)start;
    curve_index=func_L01_004C85C8(context,0,1.0f,1.0f,1.0f);
    velocity=*initialVelocity;
    previous=*start;
    position=*start;
    time_left=250;
    while(!func_0038CAD0(&time_left)) {
        previous=position;
        for(i=0;i<10;i++) {
            func_L01_004C8688(curve_index,&velocity,0);
            vec_add_ab(&position, &position, &velocity);
            *(u128_4C4A18 *)(context+0x10)=*(u128_4C4A18 *)&position;
            func_L01_004C7D40(&position,&velocity,gravity);
        }
        if (func_003D3CB0_004C7A18(&previous,&position,0x12,skip,0)) {
            s32 hitIndex=func_003D5630();
            if (D_L01_001EAA00_004C7A18.count>0 || hitIndex!=-1) {
                if (outIndex) *outIndex=hitIndex;
                *(u128_4C4A18 *)outPosition=*(u128_4C4A18 *)&D_L01_001EAA00_004C7A18.position;
                break;
            }
        }
        if (!D_L01_001D673C_004C7A18 && !D_L01_001D6740_004C7A18 && !D_001A4BE0.x368) {
            if (20.0f < fabs_asm(start->z-position.z)) {
                time_left=0;
                break;
            }
        }
    }
    if (time_left) {
        func_0038CE20(outDirection,&D_L01_001EAA00_004C7A18.normal,0.0009765625f);
        func_0038CF68(outDirection,outDirection,1.0f);
        if (outHit) *outHit=D_L01_001EAA00_004C7A18.hit;
        vec_sub_ab(&previous, outPosition, &D_L01_001E29C0_004C7A18);
        found=1;
        func_0038CE20(&previous,&previous,0.94f);
        vec_add_ba(outPosition, &previous, &D_L01_001E29C0_004C7A18);
    }
    D_L01_001DB000++;
    *(u128_4C4A18 *)&D_L01_00251100[D_L01_001DB000%15]=*(u128_4C4A18 *)outDirection;
    qzero(&D_L01_001E1190);
    {
    s32 j;
    for(j=0;j<15;j++) {
        vec_add_ab(&D_L01_001E1190, &D_L01_001E1190, &D_L01_00251100[j]);
    }
    }
    func_0038CF68(outDirection,&D_L01_001E1190,1.0f);
    func_L01_004C8668(curve_index);
    return found;
}
/* localdecomp:end func_L01_004C7A18 */

/* localdecomp:start func_L01_004C7D40 */
#include "vu0.h"
extern void func_L01_004C7D98(void *, void *);
extern void func_0038CE20(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);

/* Applies one step of gravity: subtracts the up direction at position, scaled by the amount,
   from velocity. */
void func_L01_004C7D40(void *position, f32 *velocity, f32 amount) {
    Vec4_004C4AD8 up;

    func_L01_004C7D98(position, &up);
    func_0038CE20(&up, &up, amount);
    vec_sub_ab(velocity, velocity, &up);
}
/* localdecomp:end func_L01_004C7D40 */

/* localdecomp:start func_L01_004C7D98 */
#include "vu0.h"
extern void func_0038CF68(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
extern S_4C4A18 D_001A4BE0;
__asm__(".extern D_L01_001D6740_004C7D98, 4");
__asm__(".extern D_L01_001D673C_004C7D98, 4");
extern s32 D_L01_001D6740_004C7D98;
extern s32 D_L01_001D673C_004C7D98;
extern u8 D_L01_001D6750[];
/* Writes the up direction for a position: the hero moby's up while the hero's flag at +0x368 is
   set, the direction from D_L01_001D6750 (flattened) or away from the hero's point at +0xB0 on
   the two special kinds of level, else straight +z. */
void func_L01_004C7D98(void *position, void *out) {
    f32 sign;
    s32 mode;
    if (D_001A4BE0.x368 != 0) {
        mode = D_L01_001D6740_004C7D98;
        if (mode == 0) {
            *(u128_4C4A18 *)out = *(u128_4C4A18 *)(D_001A4BE0.x25C0 + 0xE0);
            return;
        }
    } else {
        mode = D_L01_001D6740_004C7D98;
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
        func_0038CF68(out, out, 1.0f);
    } else if (D_L01_001D673C_004C7D98 != 0) {
        sign = 1.0f;
        if (*(f32 *)((u8 *)&D_001A4BE0 + 0xBC) > 0.0f) sign = -1.0f;
        vec_sub_ba(out, (u8 *)&D_001A4BE0 + 0xB0, position);
        func_0038CF68(out, out, sign);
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
} State_004C7E70;
typedef struct {
    u8 pad[0x18];
    u8 *target;
    u8 pad1C[4];
    Vec4_004C4AD8 near_pos, hit_pos, direction;
} Collision_004C7E70;
extern Collision_004C7E70 D_L01_001EAA00;
#include "vu0.h"
/* shot_bounce_resolve: sweeps a thrown shot (Bouncer canister and bomblets, Infector blob,
   Miniturret) against the world; on a hit it reflects the velocity, scaling only the part
   along the surface normal by blend. Returns 1 on a bounce, 2 on a landing, 0 otherwise. */
s32 func_L01_004C7E70(State_004C7E70 *shot) {
    extern void func_L01_004C7D98(void *, void *);
    extern void func_0038CF68(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern s32 func_L01_003FB640(Vec4_004C4AD8 *, f32, s32, u8 *);
    extern s32 func_003D3CB0(void *, Vec4_004C4AD8 *, s32, u8 *, s32);
    extern s32 func_003D5630(void);
    extern void func_0038CE20(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern f32 func_0038CE68(Vec4_004C4AD8 *, T_004C4AD8 *);
    extern void func_L01_0040E790(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    Vec4_004C4AD8 up, position, normal_velocity, tangent_velocity;
    s32 result = 0;
    s32 hit_kind;
    s32 i;
    f32 normal_speed;
    func_L01_004C7D98(shot->target + 0x10, &up);
    if (shot->offset_enabled) {
        func_0038CF68(&position, (Vec4_004C4AD8 *)(shot->target + 0xE0), shot->offset);
        vec_add_ba(&position, &shot->position, &position);
    } else {
        *(u128_4C4A18 *)&position = *(u128_4C4A18 *)&shot->position;
    }
    if (func_L01_003FB640(&position, shot->radius, shot->mask, shot->target)) hit_kind = 1;
    else if (func_003D3CB0(shot, &shot->position, shot->mask, shot->target, 0)) hit_kind = 2;
    else hit_kind = 0;
    shot->target = 0;
    if (hit_kind) {
        shot->stamp = func_003D5630();
        if (D_L01_001EAA00.target) {
            for (i = 0; i < shot->ignore_count; i++) {
                if (*(s16 *)(D_L01_001EAA00.target + 0xAA) == shot->ignore[i]) return 0;
            }
            shot->target = D_L01_001EAA00.target;
        }
        if (hit_kind == 1) {
            *(u128_4C4A18 *)&shot->position = *(u128_4C4A18 *)&D_L01_001EAA00.hit_pos;
        } else {
            *(u128_4C4A18 *)&shot->position = *(u128_4C4A18 *)&D_L01_001EAA00.near_pos;
        }
        func_0038CE20(&shot->direction, &D_L01_001EAA00.direction, 0.0009765625f);
        func_0038CF68(&shot->direction, &shot->direction, 1.0f);
        if (func_0038CE68(&up, (T_004C4AD8 *)shot) < shot->min_dot ||
            (shot->target && (*(u8 **)(shot->target + 0x24))[0x46] == 5 && shot->allow_type5)) {
            func_L01_0040E790(&shot->velocity, &shot->velocity, &shot->direction);
            result = 1;
            normal_speed = func_0038CE68(&shot->velocity, (T_004C4AD8 *)shot);
            func_0038CE20(&normal_velocity, &shot->direction, normal_speed);
            vec_sub_ba(&tangent_velocity, &shot->velocity, &normal_velocity);
            func_0038CE20(&shot->velocity, &normal_velocity, shot->blend);
            vec_add_ba(&shot->velocity, &tangent_velocity, &shot->velocity);
        } else {
            result = 2;
            *(u128_4C4A18 *)&shot->position = *(u128_4C4A18 *)&D_L01_001EAA00.near_pos;
        }
    }
    return result;
}
/* localdecomp:end func_L01_004C7E70 */

/* localdecomp:start func_L01_004C80D0 */

extern Ent_4C4520 D_L01_0024E5E0[];

/* Returns joint layer slot index of the 64-slot pool, or null when the index is out of range. */
Ent_4C4520 *func_L01_004C80D0(u32 index) {
    Ent_4C4520 *slot = 0;
    if (index < 64) {
        slot = &D_L01_0024E5E0[index];
    }
    return slot;
}
/* localdecomp:end func_L01_004C80D0 */

/* localdecomp:start func_L01_004C80F8 */
extern Ent_4C4520 D_L01_0024E5E0[];

extern void func_L01_0043A430(s32, s32, Slot *);

/* Claims the first free joint layer slot for the owner moby, clears it and hooks it on the
   moby's given class point. Returns the slot index, or 64 when the pool is full. */
s32 func_L01_004C80F8(s32 owner, s32 point) {
    Slot *slot;
    s32 i;

    for (i = 0; i < 64; i++) {
        slot = &((Slot *)&D_L01_0024E5E0)[i];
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
            func_L01_0043A430(owner, point, slot);
            goto out;
        }
    }
out:
    return i;
}
/* localdecomp:end func_L01_004C80F8 */

/* localdecomp:start func_L01_004C81A8 */
extern Ent_4C4520 D_L01_0024E5E0[];

extern void func_003C2C98(s32, Ent_004C45F8 *);

/* Unhooks joint layer slot i from its owner moby and frees it. */
void func_L01_004C81A8(u32 i) {
    Ent_004C45F8 *slot;

    if (i < 64) {
        slot = &((Ent_004C45F8 *)&D_L01_0024E5E0)[i];
        func_003C2C98(slot->handle, slot);
        slot->handle = 0;
    }
}
/* localdecomp:end func_L01_004C81A8 */

/* localdecomp:start func_L01_004C81F0 */
/* func_L01_004C81F0: insert into a 16-byte table of 32 entries (w0, w4, pad8[0]), first free slot */
extern E_4C46A8 D_L01_0024F9E0[];

/* Records that claimer has claimed target for the given number of frames, in the first free of
   32 entries; does nothing when all are taken. */
void func_L01_004C81F0(s32 claimer, s32 target, s32 frames) {
    s32 i = 0;
    E_4C46A8 *entry;

    if (D_L01_0024F9E0[0].w4 == 0) {
        D_L01_0024F9E0[0].w0 = target;
        D_L01_0024F9E0[0].w4 = claimer;
        D_L01_0024F9E0[0].pad8[0] = frames;
        return;
    }
loop:
    i++;
    if (i >= 32) {
        return;
    }
    if (D_L01_0024F9E0[i].w4 != 0) {
        goto loop;
    }
    entry = &D_L01_0024F9E0[i];
    entry->w4 = claimer;
    entry->w0 = target;
    entry->pad8[0] = frames;
}
/* localdecomp:end func_L01_004C81F0 */

/* localdecomp:start func_L01_004C8258 */

extern E_4C46A8 D_L01_0024F9E0[];

/* Returns 1 when claimer holds no claim on target, 0 when it does. */
s32 func_L01_004C8258(s32 claimer, s32 target) {
    s32 i;
    s32 unclaimed = 1;
    for (i = 0; i < 32; i++) {
        if (D_L01_0024F9E0[i].w4 == claimer && D_L01_0024F9E0[i].w0 == target) {
            unclaimed = 0;
            break;
        }
    }
    return unclaimed;
}
/* localdecomp:end func_L01_004C8258 */

/* localdecomp:start func_L01_004C82C0 */
extern E_4C46A8 D_L01_0024F9E0[];
/* Returns the frames left on claimer's claim on target, or -1 when there is no such claim. */
s32 func_L01_004C82C0(s32 claimer, s32 target) {
    s32 i;
    for (i = 0; i < 32; i++) {
        if (((Unk24FA60 *)&D_L01_0024F9E0)[i].b == claimer && ((Unk24FA60 *)&D_L01_0024F9E0)[i].a == target) {
            return ((Unk24FA60 *)&D_L01_0024F9E0)[i].c;
        }
    }
    return -1;
}
/* localdecomp:end func_L01_004C82C0 */

/* localdecomp:start func_L01_004C8308 */
extern s32 func_L01_004C82C0(s32 b, s32 a);

/* Returns the moby in the list that claimer has claimed with the fewest frames left, or 0. A
   positive type restricts the search to mobys whose class byte at +0x46 matches. */
s32 func_L01_004C8308(void *claimer, s32 *list, s32 count, s32 type) {
    s32 best = 0;
    s32 best_frames = 9999;
    s32 frames;
    s32 i;

    for (i = 0; i < count; i++) {
        if (type <= 0 || *(u8 *)(*(s32 *)(list[i] + 36) + 70) == type) {
            frames = ((s32 (*)(void *, s32))func_L01_004C82C0)(claimer, list[i]);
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
extern s32 func_L01_004C8308(void *ctx, s32 *list, s32 n, s32 type);
extern s32 func_L01_004C8258(s32 a0, s32 a1);

/* Picks a target from the list: the first one claimer has not claimed (is_unclaimed set to 1),
   otherwise, with two or more, the claimed one closest to expiring (is_unclaimed set to 0). A
   positive type restricts it to that class type. */
u8 *func_L01_004C83D0(void *claimer, u8 **list, s32 count, s32 *is_unclaimed, s32 type) {
    s32 i;
    u8 *oldest;

    *is_unclaimed = 1;
    for (i = 0; i < count; i++) {
        if (type > 0 && (*(u8 **)(list[i] + 36))[70] != type) {
            continue;
        }
        if (((s32 (*)(void *, u8 *))func_L01_004C8258)(claimer, list[i]) == 1) {
            return list[i];
        }
    }
    if (count < 2) {
        return 0;
    }
    oldest = ((u8 * (*)(void *, u8 **, s32, s32))func_L01_004C8308)(claimer, list, count, type);
    if (oldest != 0) {
        *is_unclaimed = 0;
    }
    return oldest;
}
/* localdecomp:end func_L01_004C83D0 */

/* localdecomp:start func_L01_004C84D8 */
static __inline__ void expire_004C84D8(E_4C46A8 *entry)
{
    extern s32 func_0038CAD0(void *);
    u8 *m = (u8 *)entry->w0;
    if (m == 0 || m[0x20] == 254 || m[0x20] == 253) {
        entry->w4 = 0;
        return;
    }
    if (func_0038CAD0(&entry->pad8[0])) entry->w4 = 0;
}
/* Releases this claimer's claims: at once for targets without mode bit 0x1000, and for the
   others once the target moby is deleted or the claim's frame timer runs out. */
void func_L01_004C84D8(s32 claimer)
{
    s32 i;
    for (i = 0; i < 32; i++) {
        if (D_L01_0024F9E0[i].w4 == claimer) {
            if (*(u16 *)((u8 *)D_L01_0024F9E0[i].w0 + 0x34) & 0x1000) {
                expire_004C84D8(&D_L01_0024F9E0[i]);
            } else D_L01_0024F9E0[i].w4 = 0;
        }
    }
}
/* localdecomp:end func_L01_004C84D8 */

/* localdecomp:start func_L01_004C8598 */
/* Releases every claim held by the claimer. */
void func_L01_004C8598(s32 claimer) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (D_L01_0024F9E0[i].w4 == claimer) {
            D_L01_0024F9E0[i].w4 = 0;
        }
    }
}
/* localdecomp:end func_L01_004C8598 */

/* localdecomp:start func_L01_004C85C8 */



extern void func_003C5180(u128_4C4A18 *, E_4C4A18 *, s32);
extern E_4C4A18 D_L01_00250100[];
extern S_4C4A18 D_001A4BE0;

/* Takes a free one of the 128 gravity curve records for a moby and sets its three strengths and
   starting up direction, from pos if given, else the moby's position. Returns the record index,
   or -1 when none is free. */
s32 func_L01_004C85C8(u8 *moby, u128_4C4A18 *pos, f32 f12, f32 f13, f32 f14) {
    u128_4C4A18 v;
    E_4C4A18 *curve = D_L01_00250100;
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
            if (D_001A4BE0.x368 != 0) {
                curve->pos = *(u128_4C4A18 *)(D_001A4BE0.x25C0 + 224);
            } else {
                func_003C5180(&v, curve, 1);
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
void func_L01_004C8668(int index) {
    int *p;
    if (index < 0) return;
    p = (int *)((unsigned int)D_L01_00250100 + (index << 5));
    p[7] = 0;
}
/* localdecomp:end func_L01_004C8668 */

/* localdecomp:start func_L01_004C8688 */
extern S_4C4A18 D_001A4BE0;
extern E_4C4A18 D_L01_00250100[];
extern void func_003C5180(u128_4C4A18 *, E_4C4A18 *, s32);





extern f32 func_0038CEA8(Vec4_004C4AD8 *);
extern void func_0038CF68(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
extern void func_0038CE90(Vec4_004C4AD8 *, Vec4_004C4AD8 *, T_004C4AD8 *);
extern f32 func_0038CE68(Vec4_004C4AD8 *, T_004C4AD8 *);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_0038CE20(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
extern void func_0038D688(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *);
extern s32 D_L01_001D673C;
extern s32 D_L01_001D6740;
extern s16 D_001A4F48[];
extern s32 D_001A6290[];

/* Turns a velocity with the change in the up direction: rotates it by the angle between the
   curve record's previous and current up, scaled by the record's strength for this kind of
   level, keeping its length. Only on curved-gravity levels or while the hero's +0x368 flag is
   set. */
void func_L01_004C8688(s32 idx, Vec4_004C4AD8 *velocity, Vec4_004C4AD8 *position) {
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
    if (D_L01_001D673C == 0) {
        if (D_L01_001D6740 == 0 && D_001A4F48[0] == 0) {
            return;
        }
    } else if (D_001A6290[0] > 0) {
        return;
    }
    curve = &((T_004C4AD8 *)&D_L01_00250100)[idx];
    strength = 1.0f;
    if (position != 0) {
        point = *position;
    } else {
        if (curve->x1C == 0) {
            return;
        }
        point = curve->x1C->x10;
    }
    if ((*(S_004C4AD8 *)&D_001A4BE0).x368 != 0) {
        if (D_L01_001D6740 != 0) {
            strength = curve->x14;
        } else {
            strength = curve->x18;
        }
    } else if (D_L01_001D6740 != 0) {
        strength = curve->x14;
    }
    if (D_L01_001D673C != 0) {
        strength = curve->x10;
    }
    old_up = curve->x0;
    w = velocity->w;
    velocity->w = 0.0f;
    speed = func_0038CEA8(velocity);
    if ((*(S_004C4AD8 *)&D_001A4BE0).x368 != 0 && D_L01_001D6740 == 0) {
        curve->x0 = (*(S_004C4AD8 *)&D_001A4BE0).x25C0->xE0;
    } else {
        ((void (*)(Vec4_004C4AD8 *, T_004C4AD8 *, s32))func_003C5180)(&point, curve, 1);
    }
    func_0038CF68(velocity, velocity, 1.0f);
    func_0038CE90(&d, &old_up, curve);
    h = -func_0038CE68(&old_up, curve) * 0.5f * strength;
    func_0038CE20(&a, &d, func_0038D0B0(h));
    s = func_0038D098(h);
    a.w = s;
    b.x = -a.x;
    b.y = -a.y;
    b.z = -a.z;
    b.w = s;
    func_0038D688(&c, &a, velocity);
    func_0038D688(velocity, &c, &b);
    func_0038CF68(velocity, velocity, speed);
    velocity->w = w;
}
/* localdecomp:end func_L01_004C8688 */

/* localdecomp:start func_L01_004C88C8 */
extern s32 D_L01_001DAFEC;
__asm__(".extern D_L01_001DAFEC, 4");
extern s32 D_L01_0024FFF0[];
typedef struct { u8 pad[0x400]; s32 count; } Table_004C88C8;
extern Table_004C88C8 D_L01_0024FBE0;
extern s32 D_L01_001DDBB0;
extern s32 D_L01_001E2360[] __attribute__((section(".sdata")));
extern s32 D_L01_001E10E0[] __attribute__((section(".sdata")));
extern s32 D_L01_001DD9A0;
extern s32 D_L01_001E10D0[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1A24[] __attribute__((section(".sdata")));
typedef struct { u8 pad[0xD4]; u8 state; } State_004C88C8;
extern State_004C88C8 D_001426E0;
extern Obj_4C5DE0 *D_L01_001E1138;
extern float D_L01_001E1140_004C88C8;
extern s32 D_L01_001E1144;
extern u8 D_L01_001DFCF2, D_L01_001DFCF3;
/* Level start reset: empties the joint layer pool, target claims, gravity curves and other
   shared tables, runs the other subsystems' resets, and creates the hidden moby used to show
   items. */
void func_L01_004C88C8(void) {
    extern void func_L01_0030A140(void);
    extern void func_L01_00343650(void);
    extern void func_L01_00344A58(void);
    extern void func_L01_003119D8(void);
    extern void func_L01_003185E8(void);
    extern void func_L01_0032C9F0(void);
    extern void func_L01_0032FB18(void);
    extern void func_L01_00350688(void);
    extern void func_L01_003916E0(void);
    extern void func_L01_00392A78(void);
    extern void func_L01_003C3830(void);
    extern void func_L01_0031B3A0(void);
    extern void func_L01_0034CEB8(void);
    extern Obj_4C5DE0 *func_L01_00303D30(void *, s32);
    extern void func_L01_004CB068(void);
    Slot *p;
    s32 i;
    Vec4_004C4AD8 v;
    Obj_4C5DE0 *display_moby;
    D_L01_001DAFEC = 0;
    p = (Slot *)D_L01_0024E5E0;
    do {
        p->b1 = 0;
        p->owner = 0;
        p++;
    } while ((s32)p < (s32)(D_L01_0024E5E0 + 64));
    for (i = 31; i >= 0; i--) D_L01_0024F9E0[i].w4 = 0;
    for (i = 127; i >= 0; i--) D_L01_00250100[i].x1C = 0;
    for (i = 0; i < 64; i++) D_L01_0024FFF0[i] = -1;
    D_L01_0024FFF0[64] = 0;
    D_L01_0024FBE0.count = 0;
    func_L01_0030A140();
    func_L01_00343650();
    func_L01_00344A58();
    func_L01_003119D8();
    func_L01_003185E8();
    func_L01_0032C9F0();
    func_L01_0032FB18();
    func_L01_00350688();
    func_L01_003916E0();
    func_L01_00392A78();
    func_L01_003C3830();
    D_L01_001DDBB0 = 1;
    for (i = 11; i >= 0; i--) D_L01_001E2360[i] = 0;
    for (i = 5; i >= 0; i--) D_L01_001E10E0[i] = 0;
    D_L01_001DD9A0 = 0;
    for (i = 3; i >= 0; i--) D_L01_001E10D0[i] = 0;
    {
        s32 *q = D_L01_001E1A24;
        s32 j = 8;
        do { *q++ = 0; } while (--j >= 0);
    }
    func_L01_0031B3A0();
    func_L01_0034CEB8();
    *(u128_4C4A18 *)&v = 0;
    D_001426E0.state = 30;
    v.x = 5.0f;
    v.y = 5.0f;
    v.z = 5.0f;
    v.w = 1.0f;
    display_moby = func_L01_00303D30(&v, 0);
    D_L01_001E1138 = display_moby;
    *(s32 *)((u8 *)display_moby + 0x98) = 0;
    *(u16 *)((u8 *)display_moby + 0x34) |= 2;
    D_L01_001E1140_004C88C8 = 0;
    D_L01_001E1144 = 0;
    func_L01_004CB068();
    D_L01_001DFCF2 = 0;
    D_L01_001DFCF3 = 0;
}
/* localdecomp:end func_L01_004C88C8 */

/* localdecomp:start func_L01_004C8B38 */
extern Ent_004C4F88 D_L01_002C5600[];
extern u8 D_0014261F[];
extern void func_L01_0032CA80(void);
extern void func_L01_0032FB80(void);
extern void func_L01_004C9030(void);
extern void func_L01_004C8BA0(void);
extern void func_L01_004C8DD0(void);
/* Per-frame update of this shared state: runs the two subsystem updates, the charge pickups when
   item 95 is at a nonzero level, the hero's held mobys check and the positions around the hero. */
void func_L01_004C8B38(void) {
    func_L01_0032CA80();
    func_L01_0032FB80();
    if ((D_0014261F[0] + D_L01_002C5600)->b) func_L01_004C9030();
    func_L01_004C8BA0();
    func_L01_004C8DD0();
}
/* localdecomp:end func_L01_004C8B38 */

/* localdecomp:start func_L01_004C8BA0 */
extern S_4C4A18 D_001A4BE0;
extern void func_L01_004C8D28(void);
/* Removes the mobys held around the hero unless the hero's word at +0x1228 is 127; a byte value
   of 3 at +0x25E4 removes them even then. */
void func_L01_004C8BA0(void) {
    u8 *p = ((u8 *)&D_001A4BE0);
    if (*(s32 *)(p + 4648) != 127 || *(u8 *)(p + 9700) == 3) {
        func_L01_004C8D28();
    }
}
/* localdecomp:end func_L01_004C8BA0 */

/* localdecomp:start func_L01_004C8BE8 */
extern S_4C4A18 D_001A4BE0;


extern s32 D_L01_001D6694;
extern s32 D_L01_001DD298;
extern Ent_004C5038 D_L01_0028CAA0[];
extern void func_L01_00323300(s32);
extern f32 func_L01_004C93D8_004C8BE8(void);
extern void func_L01_003438C0(s32);
extern void func_00382810(s32, s32, s32, f32, f32, f32, f32);
extern void func_L01_004B14C8(s32);

/* Per-frame special cases keyed on the hero's word at +0x1228 (values 71, 135 and 111) and the
   game mode: among them clearing 200 records' word at +0x1C and resetting the camera field of
   view. */
void func_L01_004C8BE8(void) {
    s32 i;

    if ((*(Game_004C5038 *)&D_001A4BE0).f4648 == 71 && D_L01_001D6694 == 6) {
        func_L01_00323300((*(Game_004C5038 *)&D_001A4BE0).f4608);
    }
    if (func_L01_004C93D8_004C8BE8() != 0.0f && D_L01_001D6694 != 0 && D_L01_001DD298 != 0) {
        func_L01_003438C0(D_L01_001DD298);
    }
    if ((*(Game_004C5038 *)&D_001A4BE0).f4648 == 135 && D_L01_001D6694 != 0) {
        for (i = 199; i >= 0; i--) {
            D_L01_0028CAA0[i].f28 = 0;
        }
    }
    if ((*(Game_004C5038 *)&D_001A4BE0).f4648 == 111 && D_L01_001D6694 == 8) {
        func_00382810(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        func_L01_004B14C8(1);
    }
}
/* localdecomp:end func_L01_004C8BE8 */

/* localdecomp:start func_L01_004C8D28 */
extern u8 *D_L01_001E1A24_004C8D28[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1A24_004C8D28, 36");
extern s32 D_L01_001DD65C;
__asm__(".extern D_L01_001DD65C, 16");
/* Deletes the up to nine mobys recorded in D_L01_001E1A24 that are still alive, and removes the
   light in D_L01_001DD65C. */
void func_L01_004C8D28(void) {
    extern void func_003C2880(void *);
    extern void func_L01_00424D88(s32);
    u8 **slot = D_L01_001E1A24_004C8D28;
    s32 i;
    for (i = 8; i >= 0; i--, slot++) {
        u8 *moby = *slot;
        if (moby != 0 && moby[0x20] != 0xFE && moby[0x20] != 0xFD) {
            func_003C2880(moby);
            *slot = 0;
        }
    }
    if (D_L01_001DD65C != -1) {
        func_L01_00424D88(D_L01_001DD65C);
        D_L01_001DD65C = -1;
    }
}
/* localdecomp:end func_L01_004C8D28 */

/* localdecomp:start func_L01_004C8DD0 */
#include "vu0.h"
extern Vec4_004C4AD8 D_L01_001E21C0[] __attribute__((section(".sdata")));
extern Vec4_004C4AD8 D_L01_001E21D0 __attribute__((section(".sdata")));
extern Vec4_004C4AD8 D_L01_001E21E0 __attribute__((section(".sdata")));
extern Vec4_004C4AD8 D_L01_001E2420 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D6694, 4");
/* Places the attachment points around the hero, fanned in 36 degree steps about the hero's
   forward axis, a little behind the hero. Skipped in several hero states and in game mode 6. */
void func_L01_004C8DD0(void) {
    extern s32 func_L01_004BA800(void);
    extern void func_0038D890(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    Vec4_004C4AD8 offset, center_far, center_near;
    u8 *hero=(u8 *)&D_001A4BE0;
    s32 i;
    Vec4_004C4AD8 *extra;
    Vec4_004C4AD8 *src;
    s32 state=*(s32 *)(hero+0x25C4);
    if (state==7 || state==11 || state==14 || state==20 || D_L01_001D6694==6) return;
    if (func_L01_004BA800()) return;
    if (*(s32 *)(hero+0x25C4)==101 || *(s32 *)(hero+0x25C4)==116) return;
    offset=*(Vec4_004C4AD8 *)((*(u8 **)(hero+0x25C0))+0xD0);
    center_far=*(Vec4_004C4AD8 *)((*(u8 **)(hero+0x25C0))+0xC0);
    func_0038CF68(&center_far,&center_far,-1.0f);
    vec_add_ba(&center_far, hero + 0x80, &center_far);
    center_near=*(Vec4_004C4AD8 *)((*(u8 **)(hero+0x25C0))+0xC0);
    func_0038CF68(&center_near,&center_near,-0.5f);
    vec_add_ba(&center_near, hero + 0x80, &center_near);
    i=0;
    extra=&D_L01_001E2420;
    for(;i<4;i++) {
        u8 *g=(u8 *)&D_001A4BE0;

        func_0038D890(&offset,&offset,(Vec4_004C4AD8 *)((*(u8 **)(g+0x25C0))+0xC0),0.6283185482f);
        if(i==0 || i==3) {
            func_0038CF68(&offset,&offset,1.475f);
            vec_add_ab(&D_L01_001E21C0[i], &center_near, &offset);
        } else if(i==1) {
            func_0038CF68(&offset,&offset,2.0f);
            vec_add_ab(&D_L01_001E21D0, &center_far, &offset);
            src=&D_L01_001E21D0;
            if(*(s32 *)(g+0x16B0)==i) {
                func_0038CF68(&offset,&offset,0.8f);
                vec_add_ab(&D_L01_001E2420, &center_far, &offset);
            } else {
                *extra=*src;
            }
        } else if (i==2) {
            func_0038CF68(&offset,&offset,2.2f);
            vec_add_ab(&D_L01_001E21E0, &center_far, &offset);
        }
    }
}
/* localdecomp:end func_L01_004C8DD0 */

/* localdecomp:start func_L01_004C9030 */
#include "vu0.h"
extern s32 D_L01_001E10E0[] __attribute__((section(".sdata")));  /* six moby slots */
extern u8 D_L01_001D66B0[8];
typedef struct { u8 pad[0x164]; u8 *color; } Info_004C9030;  /* not .sdata: retail keeps its address in a register */
extern Info_004C9030 D_L01_00221098;
/* Keeps the six mobys of D_L01_001E10E0 apart: one within 50 (squared dist_sq, dist2) is pushed
   away by a fifth of the gap, scaled by 1/d up to 0.75; one closer than 0.01 merges into the
   other (two bursts of sparks, half its +0x68 added up to 1.5) and its moby gets state 4. */
void func_L01_004C9030(void) {
    extern f32 func_L01_0040E548(void *, void *);
    extern void func_0038CF68(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void func_0038CE20(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    Vec4_004C4AD8 delta;
    s32 i, j, k;
    u8 *pvars, *other_pvars, *effect;
    f32 dist_sq, scale;
    for(i=0;i<6;i++) {
        if(!D_L01_001E10E0[i]) continue;
        for(j=0;j<6;j++) {
            if(i==j || !D_L01_001E10E0[j]) continue;
            dist_sq=func_L01_0040E548((u8 *)D_L01_001E10E0[i]+0x10,(u8 *)D_L01_001E10E0[j]+0x10);
            if(dist_sq>0.01f && dist_sq<50.0f) {
                vec_sub_ab(&delta, (u8 *)D_L01_001E10E0[i]+0x10, (u8 *)D_L01_001E10E0[j]+0x10);
                func_0038CF68(&delta,&delta,0.2f);
                scale=1.0f/dist_sq;
                if(scale>0.75f) scale=0.75f;
                func_0038CE20(&delta,&delta,scale);
                vec_add_ba((u8 *)D_L01_001E10E0[j]+0x10, (u8 *)D_L01_001E10E0[j]+0x10, &delta);
            }
            if(dist_sq<0.01f) {
                u8 *mine=(u8 *)D_L01_001E10E0[i];
                u8 *theirs=(u8 *)D_L01_001E10E0[j];
                other_pvars=*(u8 **)(theirs+0x68);
                pvars=*(u8 **)(mine+0x68);
                if(*(s32 *)(other_pvars+0x54)) continue;
                for(k=0;k<3;k++) {
                    effect=func_L01_004713C8((u8 *)D_L01_001E10E0[i]+0x10,D_L01_001D66B0,17,0xFF1020,5,0,127,1050000.0f,42000.0f,0.0f,6);
                    if(effect) effect[2]=D_L01_00221098.color[0];
                }
                for(k=0;k<2;k++) {
                    effect=func_L01_004713C8((u8 *)D_L01_001E10E0[i]+0x10,D_L01_001D66B0,17,0x7F7F7F,5,0,127,840000.0f,42000.0f,0.0f,6);
                    if(effect) effect[2]=D_L01_00221098.color[0];
                }
                *(f32 *)(pvars+0x68)+=*(f32 *)(other_pvars+0x68)*0.5f;
                *(s32 *)(pvars+0x34)=0;
                if(*(f32 *)(pvars+0x68)>1.5f) *(f32 *)(pvars+0x68)=1.5f;
                ((u8 *)D_L01_001E10E0[j])[0x20]=4;
                D_L01_001E10E0[j]=0;
            }
        }
    }
}
/* localdecomp:end func_L01_004C9030 */

/* localdecomp:start func_L01_004C9360 */
extern f32 D_L01_001E1140_004C9360;
extern s32 D_L01_001E1144;

/* Takes damage out of the Shield Charger's points and returns the part it could not absorb. Does
   nothing and returns 0 during the 12-count cooldown after a hit. */
f32 func_L01_004C9360(f32 damage) {
    f32 points;
    f32 leftover = 0.0f;

    if (D_L01_001E1144 != 0) {
        return 0.0f;
    }
    points = D_L01_001E1140_004C9360 - damage;
    D_L01_001E1140_004C9360 = points;
    if (points < 0.0f) {
        leftover = -points;
        *(s32 *)&D_L01_001E1140_004C9360 = 0;
    }
    D_L01_001E1144 = 12;
    return leftover;
}
/* localdecomp:end func_L01_004C9360 */

/* localdecomp:start func_L01_004C93B0 */
extern s32 func_0038CAD0(void *);

/* Counts down the Shield Charger's hit cooldown. */
void func_L01_004C93B0(void) {
    func_0038CAD0(&D_L01_001E1144);
}
/* localdecomp:end func_L01_004C93B0 */

/* localdecomp:start func_L01_004C93D8 */
extern float D_L01_001E1140;
/* Returns the Shield Charger's remaining points. */
float func_L01_004C93D8(void) {
    return D_L01_001E1140;
}
/* localdecomp:end func_L01_004C93D8 */

/* localdecomp:start func_L01_004C93E0 */
/* shield_charger_points: the Shield Charger's points for a gun level (0 is V1): 225, then 75
   more a level, 750 at Omega; and no hit cooldown (D_L01_001E1144). */
/* the points, under an alias: in some levels func_L01_004C93D8's D_L01_001E1140 is another
   variable than this function's (levels 13, 18 and 26) */
extern f32 D_L01_001E1140_004C93E0;
void func_L01_004C93E0(s32 level) {
    if (level == 7) {
        D_L01_001E1140_004C93E0 = 750.0f;
    } else if (level == 6) {
        D_L01_001E1140_004C93E0 = 675.0f;
    } else if (level == 5) {
        D_L01_001E1140_004C93E0 = 600.0f;
    } else if (level == 4) {
        D_L01_001E1140_004C93E0 = 525.0f;
    } else if (level == 3) {
        D_L01_001E1140_004C93E0 = 450.0f;
    } else if (level == 2) {
        D_L01_001E1140_004C93E0 = 375.0f;
    } else if (level == 1) {
        D_L01_001E1140_004C93E0 = 300.0f;
    } else {
        D_L01_001E1140_004C93E0 = 225.0f;
    }
    D_L01_001E1144 = 0;
}
/* localdecomp:end func_L01_004C93E0 */

/* localdecomp:start func_L01_004C94B0 */
/* Empties the Shield Charger's points and clears its cooldown. */
void func_L01_004C94B0(void) {
    *(s32 *)&D_L01_001E1140_004C9360 = 0;
    D_L01_001E1144 = 0;
}
/* localdecomp:end func_L01_004C94B0 */

/* localdecomp:start func_L01_004C94C0 */
extern s32 func_003A0EC0(s32, s32, s32, s32, u8 *);
extern short D_L01_001E1108;
extern short D_L01_001E110A;

/* Starts the weapon upgrade sequence: remembers the item and its next weapon table row and
   pushes game mode 8. (From rac2-decomp's func_L00_0037E6A8, renamed.) */
void func_L01_004C94C0(int item, int next_row)
{
    D_L01_001E1108 = item;
    D_L01_001E110A = next_row;
    func_003A0EC0(8, 2, 0, 0, 0);
}
/* localdecomp:end func_L01_004C94C0 */

/* localdecomp:start func_L01_004C9500 */
typedef int Q_004C9500 __attribute__((mode(TI)));
typedef struct { u8 p0[0x24]; s32 f24; u8 p28[0x44]; s32 f6C; u8 p70[0x24]; s32 f94; } S_004C9500;
extern S_004C9500 D_001CCFD0_004C9500;  /* func_L01_004C99F8 declares D_001CCFD0 as Stream_004C99F8 */
extern s32 D_L01_001DB004;
__asm__(".extern D_L01_001DB004, 4");
extern s32 D_L01_001DAFE8;
__asm__(".extern D_L01_001DAFE8, 4");
extern s32 D_L01_001DAFE4;
__asm__(".extern D_L01_001DAFE4, 4");
extern u8 D_001A4C60[];
extern Q_004C9500 D_L01_001E1110;
extern Q_004C9500 D_L01_001E1120;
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
} Ctl_004C9500;
/* the same control block as func_L01_004C99F8's D_L01_001E1100 (Ctl_004C99F8), under an alias
   because that type is declared after this block; in .sdata so that its fields are the
   assembler's lui macro */
extern Ctl_004C9500 D_L01_001E1100_004C9500 __attribute__((section(".sdata")));
extern u8 D_001425D6[];
extern u8 D_001425C0[];
extern Ent_004C4F88 D_L01_002C5600[];
/* Starts the control block at D_L01_001E1100: the hero's position and rotation, the timer and its
   step, the start sound once, and the moby for the item: for 22 a new one, for 87 a fresh 0x1ADA
   (the old 0x1852 in the hero's slot deleted, its +0x7C set from the weapon's level), otherwise
   the one in the hero's slot for the item's weapon. */
void func_L01_004C9500(void)
{
    extern void func_003A2B68(s32, s32);
    extern void func_003C2880(void *);
    extern Obj_4C5DE0 *func_L01_00303D30(void *, s32);
    extern u8 *func_L01_004C98A8(s32, s32, u8 *);
    Vec4_004C4AD8 position;
    S_004C9500 *stream=&D_001CCFD0_004C9500;
    s32 frames=(D_L01_001DB004*5+2)/6;
    s32 level;
    D_L01_001E1100_004C9500.position=*(Q_004C9500 *)((u8 *)&D_001A4BE0+0x80);
    D_L01_001E1100_004C9500.rotation=*(Q_004C9500 *)((u8 *)&D_001A4BE0+0x90);
    D_L01_001E1100_004C9500.state=0;
    D_L01_001E1100_004C9500.timer=frames;
    D_L01_001E1100_004C9500.step=1.0f/(f32)D_L01_001E1100_004C9500.timer;
    if(stream->f6C==0 && stream->f24==-1 && stream->f94==0) {
        func_003A2B68(0xEB7,0);
        D_L01_001DAFE8=0;
        D_L01_001DAFE4=1;
    }
    D_L01_001E1100_004C9500.flag0C=0;
    D_L01_001E1100_004C9500.flag0D=0;
    if (D_L01_001E1100_004C9500.item == 22) {
        u8 *row=(u8 *)&D_L01_002C5600[D_001425D6[0]];
        D_L01_001E1100_004C9500.moby=(u8 *)func_L01_004C98A8(*(s32 *)(row+16),-1,0);
        D_L01_001E1100_004C9500.flag35=0;
    } else if (D_L01_001E1100_004C9500.item == 87) {
        Obj_4C5DE0 *model;
        u8 *row=(u8 *)&D_L01_002C5600[D_001425C0[0x57]];
        Obj_4C5DE0 *held_moby=(Obj_4C5DE0 *)((Game_004C5038 *)((u8 *)&D_001A4BE0+*(s32 *)(row+8)*80))->f4608;
        if(held_moby!=0 && *(s16 *)((u8 *)held_moby+0xAA)==0x1852) func_003C2880(held_moby);
        *(Q_004C9500 *)&position=0;
        position.x=5.0f;
        position.y=5.0f;
        position.z=5.0f;
        position.w=1.0f;
        D_L01_001E1100_004C9500.moby=(u8 *)func_L01_00303D30(&position,0);
        model=(Obj_4C5DE0 *)func_L01_004C98A8(0x1ADA,-1,D_L01_001E1100_004C9500.moby);
        D_L01_001E1100_004C9500.moby=(u8 *)model;
        D_L01_001E1100_004C9500.flag35=0;
        {
            u8 *row=(u8 *)&D_L01_002C5600[D_001425C0[0x57]];
            level=row[1];  /* the weapon's level */
        }
        if(level>=4) *(s16 *)((u8 *)model+0x7C)=5;
        if((u32)(level-1)<3) *(s16 *)(D_L01_001E1100_004C9500.moby+0x7C)=9;
        else if(level==0) *(s16 *)(D_L01_001E1100_004C9500.moby+0x7C)=1;
    } else {
        u8 *row=(u8 *)&D_L01_002C5600[D_001425C0[D_L01_001E1100_004C9500.item]];
        D_L01_001E1100_004C9500.flag35=1;
        D_L01_001E1100_004C9500.moby=(u8 *)((Game_004C5038 *)((u8 *)&D_001A4BE0+*(s32 *)(row+8)*80))->f4608;
    }
}
/* localdecomp:end func_L01_004C9500 */

/* localdecomp:start func_L01_004C97C8 */
extern s32 D_L01_001E0280;
extern u8 *D_L01_001E0278;
extern void func_003CD250(void *);
/* Frees every particle of type 0xFF with bit 15 clear; these are the upgrade sequence's
   particles. */
void func_L01_004C97C8(void) {
    s32 i;
    u8 *particle;
    for (i = 0; i <= D_L01_001E0280; i++) {
        particle = D_L01_001E0278 + (i << 6);
        if ((*(long *)particle & 0x80FF) == 0xFF) {
            func_003CD250(particle);
        }
    }
}
/* localdecomp:end func_L01_004C97C8 */

/* localdecomp:start func_L01_004C9848 */
extern void func_003C25D8(void *);
extern void func_0038CB78(void *, s32, s32);
extern void func_003C7C38(void *);

/* Reinitializes a moby while keeping its pvars pointer, clears the first 128 bytes of the pvars
   and updates the moby's bounds unless mode bit 4 is set. */
void func_L01_004C9848(u8 *moby) {
    void *pvars = *(void **)(moby + 104);
    func_003C25D8(moby);
    *(void **)(moby + 104) = pvars;
    func_0038CB78(pvars, 0, 128);
    if (!(*(u16 *)(moby + 52) & 4)) {
        func_003C7C38(moby);
    }
}
/* localdecomp:end func_L01_004C9848 */

/* localdecomp:start func_L01_004C98A8 */
#include "vu0.h"
extern Obj_4C5DE0 *D_L01_001E1138;
extern void func_L01_004C9848_004C98A8(u8 *a0, s32 kind);
extern void func_003C3938(void *, s32, s32);
extern void func_003C7C38(void *);

/* Turns a moby (the shared display moby when none is given) into the given class, far off at (5,
   5, 900) and unscaled, optionally starting an animation. Returns the moby. */
u8 *func_L01_004C98A8(s32 class_id, s32 animation, u8 *moby) {
    u8 *model = (u8 *)D_L01_001E1138;
    if (moby) model = moby;
    func_L01_004C9848_004C98A8(model, class_id);
    *(u16 *)(model + 0x34) &= 0xFFBC;
    qzero(model + 0xF0);
    model[0x30] = 255;
    *(u16 *)(model + 0x32) = 32;
    model[0x31] = 1;
    *(f32 *)(model + 0x10) = 5.0f;
    *(f32 *)(model + 0x14) = 5.0f;
    *(f32 *)(model + 0x18) = 900.0f;
    *(f32 *)(model + 0x1C) = 1.0f;
    if (animation >= 0) func_003C3938(model, animation, 0);
    else if (*(u8 **)(model + 0x24) && (*(u8 **)(model + 0x24))[0xC] >= 2) func_003C3938(model, 1, 0);
    if (!(*(u16 *)(model + 0x34) & 4)) func_003C7C38(model);
    return model;
}
/* localdecomp:end func_L01_004C98A8 */

/* localdecomp:start func_L01_004C99A0 */
extern void func_L01_004C9848(u8 *a0);
extern Obj_4C5DE0 *D_L01_001E1138;
/* Resets the shared display moby to class 1007 and hides it. */
void func_L01_004C99A0(void) {
    Obj_4C5DE0 *moby;
    ((void (*)(Obj_4C5DE0 *, s32))func_L01_004C9848)(D_L01_001E1138, 1007);
    moby = D_L01_001E1138;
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
} Cam_004C99F8;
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
extern Ctl_004C99F8 D_L01_001E1100 __attribute__((section(".sdata")));
extern s32 D_L01_001DAFE4;
__asm__(".extern D_L01_001DAFE4, 4");
extern s32 D_L01_001DAFE8;
__asm__(".extern D_L01_001DAFE8, 4");
extern s32 D_L01_001DB004;
__asm__(".extern D_L01_001DB004, 4");
extern s32 D_L01_001DB008;
__asm__(".extern D_L01_001DB008, 4");
extern s32 D_L01_001DB00C;
__asm__(".extern D_L01_001DB00C, 4");
extern s32 D_L01_001DB010;
__asm__(".extern D_L01_001DB010, 4");
extern s32 D_L01_001D7B88;
__asm__(".extern D_L01_001D7B88, 4");
extern Cam_004C99F8 D_L01_001E2880;
extern f32 D_L01_001E7630[];
extern Stream_004C99F8 D_001CCFD0;
extern u8 D_001425C0[];
extern s16 D_001A4DC0[];
extern Ent_004C4F88 D_L01_002C5600[];

extern s32 func_0038CB00(void *);
extern void func_L01_00404AD8(void *, s32);
extern void func_L01_004CA3F0(void);
extern void func_L01_004CA6A8(void);
extern void func_003A1798(void);
extern void func_0038D278(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_003873C0(void);
extern void func_L01_004CA088_004C99F8(void *);
extern void func_L01_004CA478_004C99F8(void *);
extern u8 *func_L01_004CA270(u8 *);
extern void func_L01_004CB388(u8 *, s32, s32);
extern void func_L01_004C99A0(void);
extern void func_L01_00418C90(s32, s32);
extern void func_L01_00419318(s32);
extern s32 func_L01_0044CD60(s32);
extern s32 func_003A0EC0(s32, s32, s32, s32, u8 *);
extern void func_00382810(s32, s32, s32, f32, f32, f32, f32);
extern void func_L01_004B14C8(s32);

/* Runs the weapon upgrade sequence, one state per stage: fade out, fly the weapon in front of
   the camera, charge it, flash, swap in the upgraded model, hold, then restore play and announce
   the new weapon. */
void func_L01_004C99F8(void) {
    Moby_004C99F8 *model;
    Stream_004C99F8 *stream;
    f32 t;

    switch (D_L01_001E1100.state) {
    case 0:
        if (func_0038CB00(&D_L01_001E1100.timer)) {
            if (D_L01_001DAFE4 != 0) {
                stream = &D_001CCFD0;
                if (!(stream->mode0 == 0 && stream->mode1 == 3 && stream->position < 7000)) {
                    if (D_L01_001DAFE8++ < 16) goto wait;
                }
            }
            stream = &D_001CCFD0;
            if (stream->mode0 == 0 && stream->mode1 == 3 && stream->position < 7000 && D_L01_001DAFE4 != 0) {
                func_003A1798();
                D_L01_001DAFE4 = 0;
            }
            D_L01_001DAFE8 = 0;
            D_L01_001E2880.position[0] = 25.0f;
            D_L01_001E2880.position[1] = 25.0f;
            D_L01_001E2880.position[2] = 900.0f;
            func_0038D278(D_L01_001E2880.forward);
            D_L01_001E1100.state = 1;
            D_L01_001E1100.timer = (D_L01_001DB008 * 5 + 2) / 6;
            D_L01_001E1100.flag0E = 0;
            model = (Moby_004C99F8 *)D_L01_001E1100.moby;
            D_L01_001E2880.rotation[0] = D_L01_001E2880.rotation[1] = D_L01_001E2880.rotation[2] = 0.0f;
            *(Q_004C99F8 *)model->rot = *(Q_004C99F8 *)D_L01_001E2880.rotation;
            if (D_L01_001E1100.flag35) {
                model->rot[1] = func_0038DAB8(model->rot[1], -1.5707964f);
            }
            t = func_0038D0B0(0.55501467f);
            D_L01_001E7630[0] = t / func_0038D098(0.55501467f);
            func_003873C0();
            model->x34 &= 0xFFBE;
            break;
        }
    wait:
        func_L01_00404AD8(func_L01_004CA3F0, 0);
        break;
    case 1:
        func_L01_004CA088_004C99F8(D_L01_001E1100.moby);
        if (func_0038CB00(&D_L01_001E1100.timer)) {
            D_L01_001E1100.state = 2;
            D_L01_001E1100.flag34 = 0;
            D_L01_001E1100.timer = (D_L01_001DB00C * 5 + 2) / 6;
            D_L01_001E1100.step = 1.0f / D_L01_001E1100.timer;
        }
        break;
    case 2: {
        u8 *m2 = D_L01_001E1100.moby;
        func_L01_004CA088_004C99F8(m2);
        func_L01_004CA478_004C99F8(m2);
        if (func_0038CB00(&D_L01_001E1100.timer)) {
            D_L01_001E1100.timer = 2;
            D_L01_001E1100.state = 3;
            D_L01_001E1100.fade = 0x80;
            func_L01_00404AD8(func_L01_004CA6A8, 0);
        }
        break;
    }
    case 3: {
        u8 *m3 = D_L01_001E1100.moby;
        func_L01_00404AD8(func_L01_004CA6A8, 0);
        if (func_0038CB00(&D_L01_001E1100.timer)) {
            D_L01_001E1100.timer = 10;
            D_L01_001E1100.state = 4;
            D_L01_001E1100.moby = func_L01_004CA270(m3);
            func_L01_004CB388(D_L01_001E1100.moby, D_L01_001E1100.item, (D_001425C0[D_L01_001E1100.item] + D_L01_002C5600)->b + 1);
        }
        break;
    }
    case 4:
        if (D_L01_001E1100.moby) func_L01_004CA088_004C99F8(D_L01_001E1100.moby);
        func_L01_00404AD8(func_L01_004CA6A8, 0);
        D_L01_001E1100.fade = (f32)D_L01_001E1100.timer / 12.0f * 128.0f;
        if (func_0038CB00(&D_L01_001E1100.timer)) {
            D_L01_001E1100.fade = 0;
            D_L01_001E1100.state = 5;
            D_L01_001E1100.timer = (D_L01_001DB010 * 5 + 2) / 6;
        }
        break;
    case 5:
        if (D_L01_001E1100.moby) func_L01_004CA088_004C99F8(D_L01_001E1100.moby);
        if (func_0038CB00(&D_L01_001E1100.timer)) {
            D_L01_001E1100.timer = 2;
            D_L01_001E1100.state = 6;
        }
        break;
    case 6:
        if (D_L01_001E1100.moby) func_L01_004CA088_004C99F8(D_L01_001E1100.moby);
        func_L01_00404AD8(func_L01_004CA3F0, 0);
        if (func_0038CB00(&D_L01_001E1100.timer)) {
            Stream_004C99F8 *s6;
            D_L01_001E1100.flag0D = D_L01_001E1100.flag0E = 1;
            D_L01_001E1100.timer = 0;
            D_L01_001E1100.step = 1.0f / ((D_L01_001DB004 * 5 + 2) / 6);
            D_001A4DC0[0] = ((D_L01_001DB004 + 5) * 5 + 2) / 6;
            func_L01_004C99A0();
            D_L01_001E1100.moby = 0;
            func_L01_00418C90(D_L01_001E1100.item, 0);
            s6 = &D_001CCFD0;
            if (s6->mode0 != 6 && s6->mode0 != 7) s6->mode0 = 5;
            if (s6->mode1 != 6 && s6->mode1 != 7) s6->mode1 = 5;
            func_L01_00419318(D_L01_001E1100.item);
            func_L01_0044CD60(D_L01_001E1100.item);
            D_L01_001E1100.state = 7;
        }
        break;
    case 7:
        if (D_L01_001E1100.timer++ >= (D_L01_001DB004 * 5 + 2) / 6) {
            func_003A0EC0(0, 2, 0, 0, 0);
            func_00382810(0, 0, 3, 1.11002934f, 0.00499999989f, 0.200000003f, 0.0f);
            D_L01_001D7B88 = 0xE0;
            func_L01_004B14C8(1);
        } else {
            func_L01_00404AD8(func_L01_004CA3F0, 0);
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
} Moby_004CA088;
extern Vec4_004C4AD8 D_L01_001E29E0;
extern Vec4_004C4AD8 D_L01_001E29C0[];
extern u8 D_L01_001E1135;
extern f32 D_L01_001DB014, D_L01_001DB018, D_L01_001DB01C, D_L01_001DB020, D_L01_001DB024;
__asm__(".extern D_L01_001DB014, 4");
__asm__(".extern D_L01_001DB018, 4");
__asm__(".extern D_L01_001DB01C, 4");
__asm__(".extern D_L01_001DB020, 4");
__asm__(".extern D_L01_001DB024, 4");
/* Holds the displayed weapon in front of the camera, spinning it and offsetting it by class,
   then draws the arcs around it. */
void func_L01_004CA088(void *model) {
    extern void func_0038CE20(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_0038D308(Vec4_004C4AD8 *, Vec4_004C4AD8 *);
    extern void func_003C7C38(void *);
    extern void func_L01_004CA710_004CA088();
    Moby_004CA088 *moby = model;
    Vec4_004C4AD8 offset;
    Vec4_004C4AD8 matrix[3];
    Vec4_004C4AD8 temp;
    s32 is_extra_far = 0, is_large;
    if (moby->class_id == 0xC5A || moby->class_id == 0xA65) is_extra_far = 1;
    is_large = 0;
    if (moby->class_id == 0x879 || moby->class_id == 0xAF6 || moby->class_id == 0x907 || moby->class_id == 0xE7A || is_extra_far) is_large = 1;
    if (is_extra_far) func_0038CE20(&offset, &D_L01_001E29E0, 2.5f);
    else if (is_large) func_0038CE20(&offset, &D_L01_001E29E0, 2.0f);
    else func_0038CE20(&offset, &D_L01_001E29E0, 3.0f);
    vec_add_ba(&moby->position, &D_L01_001E29C0[0], &offset);
    if (D_L01_001E1135) moby->rotation.x = func_0038DAB8(moby->rotation.x, 0.03490658476948738f);
    else moby->rotation.z = func_0038DAB8(moby->rotation.z, 0.03490658476948738f);
    func_0038D308(matrix, &moby->rotation);
    if (D_L01_001E1135) {
        if (is_large) {
            func_0038CE20(&temp, &matrix[1], D_L01_001DB024);
            vec_add_ab(&moby->position, &moby->position, &temp);
            func_0038CE20(&temp, &matrix[0], D_L01_001DB020);
            vec_add_ab(&moby->position, &moby->position, &temp);
        } else {
            func_0038CE20(&temp, &matrix[1], D_L01_001DB018);
            vec_add_ab(&moby->position, &moby->position, &temp);
            func_0038CE20(&temp, &matrix[0], D_L01_001DB014);
            vec_add_ab(&moby->position, &moby->position, &temp);
        }
    } else {
        func_0038CE20(&temp, &matrix[2], D_L01_001DB01C);
        vec_add_ab(&moby->position, &moby->position, &temp);
    }
    func_003C7C38(moby);
    func_L01_004CA710_004CA088(moby);
}
/* localdecomp:end func_L01_004CA088 */

/* localdecomp:start func_L01_004CA270 */
typedef int Q_004CA270 __attribute__((mode(TI)));
typedef struct { u8 pad[8]; s32 slot; u8 pC[4]; s32 id; u8 p14[0xF0 - 0x14]; } R_004CA270;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_004CA270;
typedef struct { u8 pad[0x20]; u8 *moby; u8 pad24[0x50 - 0x24]; } Item_004CA270;
typedef struct { u8 p[0x11E0]; Item_004CA270 items[7]; u8 gap[0x2614 - 0x1410]; s32 slots[7]; } H_004CA270;
extern short D_L01_001E110A;
extern Ent_004C4F88 D_L01_002C5600[];
extern S_4C4A18 D_001A4BE0;
extern s32 D_001D4C40[] __attribute__((section(".sdata")));
extern void func_L01_004C99A0(void);
extern void func_003C2880(void *);
extern s32 func_0039AC08(s32);
extern void func_0039AA38(s32);
extern void func_003A2750(s32);
extern void func_L01_0042D110(s32);

/* Replaces the old weapon model with the upgraded one at the same place and returns it. For the
   given weapon table row it loads the gadget if needed and clears the hero's cached moby for its
   slot. */
u8 *func_L01_004CA270(u8 *old_model) {
    s32 row = D_L01_001E110A;
    V_004CA270 pos, rot;
    u8 *model;

    *(Q_004CA270 *)&pos = *(Q_004CA270 *)(old_model + 0x10);
    *(Q_004CA270 *)&rot = *(Q_004CA270 *)(old_model + 0xF0);
    if (row == 0xA7 || row == 0xC0 || row == 0xC1 || row == 0xC2 || row == 0xC3 || row == 0xC4 || row == 0xC5) {
        func_L01_004C99A0();
    } else {
        R_004CA270 *r;
        func_003C2880(old_model);
        r = &((R_004CA270 *)D_L01_002C5600)[row];
        if (!func_0039AC08(r->id)) {
            func_0039AA38(r->id);
            func_003A2750(1);
        }
        func_L01_0042D110(r->id);
    }
    if ((u32)(row - 0x57) < 8) {
        model = func_L01_004C98A8(0x1ADA, 0, 0);
    } else {
        model = func_L01_004C98A8(((R_004CA270 *)D_L01_002C5600)[row].id, -1, 0);
    }
    if (model) {
        s32 slot;
        H_004CA270 *h;
        Item_004CA270 *it;
        *(Q_004CA270 *)(model + 0x10) = *(Q_004CA270 *)&pos;
        *(Q_004CA270 *)(model + 0xF0) = *(Q_004CA270 *)&rot;
        slot = ((R_004CA270 *)D_L01_002C5600)[row].slot;
        h = (H_004CA270 *)&D_001A4BE0;
        D_001D4C40[slot] = 0;
        it = &h->items[slot];
        it->moby = 0;
        h->slots[slot] = 0;
    }
    return model;
}
/* localdecomp:end func_L01_004CA270 */

/* localdecomp:start func_L01_004CA3F0 */

extern G4C67B8 D_001CFEC0;
extern s16 D_L01_001E1102;
extern f32 D_L01_001E1104;
extern void func_003A9440(s32, s32);
extern void func_0038AF30(s32, s32, s32, s32, long);

/* Draws a black full-screen rectangle that fades in as the upgrade timer counts down. */
void func_L01_004CA3F0(void)
{
    s32 alpha;

    func_003A9440(66, 68);
    alpha = (s32)((1.0f - (f32)D_L01_001E1102 * D_L01_001E1104) * 255.0f);
    func_0038AF30(0, D_001CFEC0.unk152, 0, D_001CFEC0.unk150, alpha << 24);
}
/* localdecomp:end func_L01_004CA3F0 */

/* localdecomp:start func_L01_004CA478 */
#include "vu0.h"
extern Vec4_004C4AD8 D_L01_001E29C0[];
extern f32 D_L01_001DB028;
__asm__(".extern D_L01_001DB028, 4");
extern u8 D_L01_001D66B0[8];
extern u8 *D_L01_0022116C[];
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
/* Spawns the upgrade sequence's charging particles along a line in front of the camera, drawing
   closer to it as the timer runs out. */
void func_L01_004CA478(void *model) {
    extern void func_0038CE20(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void func_0038CDF8(Vec4_004C4AD8 *, Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    Vec4_004C4AD8 temp, far, near, pos;
    u8 *particle;
    s32 phase = D_L01_001E1100.flag34;
    f32 scale;
    func_0038CE20(&temp, &D_L01_001E29C0[2], 9.0f);
    vec_add_ba(&far, &D_L01_001E29C0[0], &temp);
    func_0038CE20(&temp, &D_L01_001E29C0[2], 0.1f);
    vec_add_ab(&near, &D_L01_001E29C0[0], &temp);
    func_0038CDF8(&pos, &near, &far, (f32)D_L01_001E1100.timer * D_L01_001E1100.step);
    scale = D_L01_001DB028 * 210000.0f;
    particle = func_L01_0046FB40(&pos, D_L01_001D66B0, 3, 0x804020, phase, 127, 127, scale, scale, 0.0f, 0);
    if (particle != 0) {
        u8 type;
        particle[0] = 255;
        type = *D_L01_0022116C[0];
        particle[9] = 64;
        particle[2] = type;
    }
    phase = (phase + 128) % 255;
    particle = func_L01_0046FB40(&pos, D_L01_001D66B0, 3, 0x804020, phase, 127, 127, scale, scale, 0.0f, 0);
    if (particle != 0) {
        u8 type;
        particle[0] = 255;
        type = *D_L01_0022116C[0];
        particle[9] = 64;
        particle[2] = type;
    }
    scale *= 0.5f;
    particle = func_L01_0046FB40(&pos, D_L01_001D66B0, 3, 0xBFBFBF, phase, 127, 127, scale, scale, 0.0f, 0);
    if (particle != 0) {
        u8 type;
        particle[0] = 255;
        type = *D_L01_0022116C[0];
        particle[9] = 64;
        particle[2] = type;
    }
    D_L01_001E1100.flag34++;
}
/* localdecomp:end func_L01_004CA478 */

/* localdecomp:start func_L01_004CA6A8 */
extern void func_0038AF30(s32, s32, s32, s32, long);
extern void func_003A9440(s32, s32);
extern G4C67B8 D_001CFEC0;
extern s16 D_L01_001E1136;
/* Draws a white full-screen flash with the sequence's current fade value as alpha. */
void func_L01_004CA6A8(void) {
    ((void (*)(s32, long))func_003A9440)(66, ((long)D_L01_001E1136 << 32) | 68);
    {
        s32 c = D_L01_001E1136 << 24;
        ((void (*)(s32, s32, s32, s32, s32))func_0038AF30)(0, ((Ent_004C6A70 *)&D_001CFEC0)[0].b, 0, ((Ent_004C6A70 *)&D_001CFEC0)[0].a, c | 0xFFFFFF);
    }
}
/* localdecomp:end func_L01_004CA6A8 */

/* localdecomp:start func_L01_004CA710 */
#include "vu0.h"
extern Vec4_004C4AD8 D_L01_001E29C0[];

extern f32 D_L01_001DB02C, D_L01_001DB030, D_L01_001DB034, D_L01_001DB038;
__asm__(".extern D_L01_001DB02C, 4");
__asm__(".extern D_L01_001DB030, 4");
__asm__(".extern D_L01_001DB034, 4");
__asm__(".extern D_L01_001DB038, 4");
/* Draws six random lightning arcs between points in front of the camera; the colors swap from
   the sequence's state 3 on. */
void func_L01_004CA710(void) {
    extern void func_0038CE20(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void func_L01_00443B88(void *, f32, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_0031C1D0(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
    Vec4_004C4AD8 temp, start, end, offset;
    s32 i;
    i=5; do {
        func_0038CE20(&temp, &D_L01_001E29C0[2], 9.0f);
        vec_add_ba(&start, &D_L01_001E29C0[0], &temp);
        func_L01_00443B88(&end, 0.1f, 3.0f);
        func_0038CE20(&temp, &D_L01_001E29C0[2], 3.0f);
        vec_add_ba(&offset, &D_L01_001E29C0[0], &temp);
        vec_add_ab(&end, &offset, &end);
        if (D_L01_001E1100.state>=3) {
            func_L01_0031C1D0(&start,&end,(func_00382498(8,12)*5+2)/6,D_L01_001DB02C,D_L01_001DB030,D_L01_001DB034,D_L01_001DB038,0x808080,0x808080,0xFF105F,0x1010FF,0x1010FF);
        } else {
            func_L01_0031C1D0(&start,&end,(func_00382498(8,12)*5+2)/6,D_L01_001DB02C,D_L01_001DB030,D_L01_001DB034,D_L01_001DB038,0x808080,0x808080,0x5F10FF,0xFF1010,0xFF1010);
        }
    } while (--i >= 0);
}
/* localdecomp:end func_L01_004CA710 */

/* localdecomp:start func_L01_004CA8C8 */
extern void func_00392350(s32);
extern void func_0038AE20();
extern void func_00388AF8(s32);
extern s16 D_L01_001E110E;
extern s32 D_L01_001DF944;

/* Draws the upgrade sequence's backdrop: a half-transparent black screen rectangle, then a
   background color that depends on the flag at D_L01_001E110E. */
void func_L01_004CA8C8(void) {
    func_00392350(0);
    func_0038AE20(0, 0, 0, 0x80);
    if (D_L01_001E110E != 0) {
        D_L01_001DF944 = 0x100FF;
    } else {
        D_L01_001DF944 = 0x70;
    }
    func_00388AF8(0);
}
/* localdecomp:end func_L01_004CA8C8 */

/* localdecomp:start func_L01_004CA928 */
extern s32 D_L01_001D6694_004CA928;
__asm__(".extern D_L01_001D6694_004CA928, 16");
extern s32 D_001D4CEC_sda;
__asm__(".extern D_001D4CEC_sda, 4");
extern u8 D_L01_001E002C[] __attribute__((section(".sdata")));
extern u8 *D_L01_001E0028;
__asm__(".extern D_L01_001E0028, 4");
extern u8 D_L01_001E110C;
extern u8 D_L01_001E110D;
extern s32 D_L01_001E0280;
extern u8 *D_L01_001E0278;
/* Per-frame update while the upgrade sequence runs: advances the few moby classes that stay
   alive, steps the sequence and updates its particles. */
void func_L01_004CA928(void) {
    extern void func_00392260(s32, s32, s32);
    extern s32 func_003A0EC0(s32, s32, s32, s32, u8 *);
    extern s32 func_L01_004B8EC8_004CA928(void);
    extern void func_003E5520(void);
    extern void func_003A4288(void);
    extern u8 *func_003C7550(void *);
    extern void func_003C7C38(void *);
    extern void func_003C6FE0(void *);
    extern void func_L01_004E20E8(void);
    extern void func_00384D88(void);
    extern void func_L01_004C99F8(void);
    extern void func_L01_0046FD18(void *);
    extern void func_003E55B8(void);
    u8 *moby;
    s32 i;
    func_00392260(0, 0, 0);
    if (D_L01_001D6694_004CA928 == 0 && (D_001D4CEC_sda & 1)) {
        if (func_003A0EC0(4, 1, 1, 0, 0) == 0) return;
    }
    if (func_L01_004B8EC8_004CA928() != 0) return;
    func_003E5520();
    func_003A4288();
    moby = D_L01_001E0028 = func_003C7550(D_L01_001E002C);
    while (moby != 0) {
        if (*(s8 *)(moby + 0x20) >= 0) {
            if (*(s16 *)(moby + 0xAA) == 0xDC1) {
                (*(void (**)(void *))(moby+0x64))(moby);
                if (!(*(u16 *)(moby+0x34) & 4)) func_003C7C38(moby);
            } else if (*(s16 *)(moby+0xAA) == 0xCB2 || *(s16 *)(moby+0xAA) == 0xB02 ||
                       *(s16 *)(moby+0xAA) == 0x259 || *(s16 *)(moby+0xAA) == 0xA5C ||
                       *(s16 *)(moby+0xAA) == 0x1192) {
                func_003C6FE0(moby);
                func_003C7C38(moby);
            }
        }
        moby = *(u8 **)(moby+0x28);
    }
    if (D_L01_001E110C) func_L01_004E20E8();
    if ((&D_L01_001E110C)[1]) func_00384D88();
    func_L01_004C99F8();
    for (i=0; i<=D_L01_001E0280; i++) {
        u8 *e = D_L01_001E0278 + (i<<6);
        if ((*(long *)e & 0x80FF) == 0xFF) func_L01_0046FD18(e);
    }
    func_003E55B8();
}
/* localdecomp:end func_L01_004CA928 */

/* localdecomp:start func_L01_004CAB30 */
/* Ps2EeAs only uses $gp for the record if it knows it is small before the use; D_L01_001D66B0
   is declared small (8 bytes) without a hint, so gcc emits one `la` that Ps2EeAs expands. */
__asm__(".extern D_L01_001DAFEC, 4");
typedef int u128_4CAB30 __attribute__((mode(TI)));
extern s32 D_L01_001DAFEC;
extern S_4C4A18 D_001A4BE0;
extern u8 D_L01_001D66B0[8];
extern s32 func_L01_0044C638(u8 *moby, s32 record, u128_4CAB30 *pos, u8 *facing, u128_4CAB30 *pos_out,
                             u128_4CAB30 *facing_out);

/* vec_copy_unless_flag: copies a position, or while the moving-collision record is set puts it
   through the hero moby's move this frame (moby_carry_pose). */
void func_L01_004CAB30(u128_4CAB30 *out, u128_4CAB30 *pos) {
    u128_4CAB30 facing_out;
    if (D_L01_001DAFEC != 0) {
        func_L01_0044C638(D_001A4BE0.x25C0, D_L01_001DAFEC, pos, D_L01_001D66B0, out, &facing_out);
    } else {
        *out = *pos;
    }
}
/* localdecomp:end func_L01_004CAB30 */

/* localdecomp:start func_L01_004CAB80 */
__asm__(".extern D_L01_001DAFEC, 4");

/* Carries a position and facing with the recorded platform's motion this frame; copies them
   unchanged when no platform is recorded. */
void func_L01_004CAB80(u128_4CAB30 *out, u128_4CAB30 *pos, u128_4CAB30 *facing_out, u8 *facing) {
    if (D_L01_001DAFEC != 0) {
        func_L01_0044C638(D_001A4BE0.x25C0, D_L01_001DAFEC, pos, facing, out, facing_out);
    } else {
        *out = *pos;
        *facing_out = *(u128_4CAB30 *)facing;
    }
}
/* localdecomp:end func_L01_004CAB80 */

/* localdecomp:start func_L01_004CABD8 */
__asm__(".extern D_L01_001DAFEC, 4");
extern s32 D_L01_001DAFEC;
extern s32 D_001A71A0[];

/* Adds the recorded platform's motion this frame to a position; copies it unchanged when no
   platform is recorded. */
void func_L01_004CABD8(u128_4CAB30 *out, u128_4CAB30 *pos, s32 mode) {
    extern void func_L01_0044C870(s32, s32, s32, u128_4CAB30 *);
    u128_4CAB30 delta;
    if (D_L01_001DAFEC != 0) {
        func_L01_0044C870(D_001A71A0[0], D_L01_001DAFEC, mode, &delta);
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
extern s32 D_L01_001DAFEC;
extern s32 D_001A71A0[];
extern s32 func_L01_0044C790(s32, s32, s32 *, s32 *);

/* While a platform is recorded, passes the two records to func_L01_0044C790 with the hero moby
   and that platform; otherwise does nothing. */
void func_L01_004CAC40(s32 *a0, s32 *a1) {
    if (D_L01_001DAFEC != 0) {
        func_L01_0044C790(D_001A71A0[0], D_L01_001DAFEC, a1, a0);
    }
}
/* localdecomp:end func_L01_004CAC40 */

/* localdecomp:start func_L01_004CAC78 */
#include "vu0.h"
extern Vec4_004C4AD8 D_001A6230[];
/* Writes into out a vector of length scale from pos toward the hero's aim point, kept within
   angle of a hero direction; within 4 units of the aim point the cone is ten times narrower. */
void func_L01_004CAC78(Vec4_004C4AD8 *out, Vec4_004C4AD8 *pos, f32 scale, f32 unused, f32 angle)
{
    extern f32 func_0038CEA8(Vec4_004C4AD8 *);
    extern void func_0038CF68(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern f32 func_0038CE68(Vec4_004C4AD8 *, T_004C4AD8 *);
    extern f32 func_0038D098(f32);
    extern void func_0038CE90(Vec4_004C4AD8 *, Vec4_004C4AD8 *, T_004C4AD8 *);
    extern void func_0038D890(Vec4_004C4AD8 *, T_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void func_0038CE20(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    Vec4_004C4AD8 axis;
    Vec4_004C4AD8 *aim_point = D_001A6230;
    T_004C4AD8 *facing;
    f32 dot;
    vec_sub_ab(out, aim_point, pos);
    if (func_0038CEA8(out) < 4.0f) {
        angle *= 0.1f;
        func_0038CF68(out, out, 1.0f);
        facing = (T_004C4AD8 *)((u8 *)aim_point - 0xF60);
        dot = func_0038CE68(out, facing);
        if (dot < func_0038D098(angle)) goto rotate;
        func_0038CE20(out, out, scale);
    } else {
        func_0038CF68(out, out, 1.0f);
        facing = (T_004C4AD8 *)((u8 *)aim_point - 0xF60);
        dot = func_0038CE68(out, facing);
        if (dot < func_0038D098(angle)) {
rotate:
            func_0038CE90(&axis, out, facing);
            func_0038D890(out, facing, &axis, angle);
            func_0038CF68(out, out, scale);
        } else {
            func_0038CE20(out, out, scale);
        }
    }
}
/* localdecomp:end func_L01_004CAC78 */

/* localdecomp:start func_L01_004CADE8 */
/* Adds a moby to the first free of the list's 64 entries and marks the list in use. Returns the
   entry index, or -1 when full. */
s32 func_L01_004CADE8(s32 *list, s32 moby) {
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
void func_L01_004CAE60(Rac2Native_74a5d71aacb394c6_ExtraIndexState48 *list, int index) {
    list->first[index] = 0;
    list->second[index] = 0;
    if (--list->count == 0) {
        list->current = 0;
    }
}
/* localdecomp:end func_L01_004CAE60 */

/* localdecomp:start func_L01_004CAE90 */

extern u8 D_001A4C60[];
extern f32 func_L01_0040E548(void *, void *);

/* Marks and collects the listed mobys nearest to the point at D_001A4C60, up to the list's
   chosen-count limit. */
void func_L01_004CAE90(S_4C7228 *list) {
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
            d[i] = func_L01_0040E548(D_001A4C60, (u8 *)list->a[i] + 16);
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
int func_L01_004CB018(int material)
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
extern u8 *D_L01_001E001C;
extern u8 *D_L01_001E0024;
extern u8 *D_L01_001E1148;

/* Collects up to 16 mobys of class 0x135F into the table at D_L01_001E1148, zeroing the unused
   entries. */
void func_L01_004CB068(void)
{
    u8 *moby = D_L01_001E001C;
    int count = 0;

    while ((u32)moby <= (u32)D_L01_001E0024) {
        if (*(s16 *)(moby + 0xAA) == 0x135F) {
            ((u8 **)&D_L01_001E1148)[count++] = moby;
            if (count >= 16)
                break;
        }
        moby += 0x100;
    }
    while (count < 16)
        ((u8 **)&D_L01_001E1148)[count++] = 0;
}
/* localdecomp:end func_L01_004CB068 */

LINKER_REMNANT("asm/levels", func_L01_004CB120);

/* localdecomp:start func_L01_004CB128 */
#include "vu0.h"
/* Writes the point to aim at on a moby into out: the given class point, or else its position
   raised by its damage record's height (with fixed points for classes 0x1AB8 and 0x1C08).
   Returns 0 without a moby. */
s32 func_L01_004CB128(Vec4_004C4AD8 *out, u8 *moby, s32 joint) {
    extern void func_003C2F58(void *, s32, void *);
    extern u8 *func_00382348(u8 *moby);
    extern void func_0038CE20(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    u8 *damage_record;
    if (moby != 0) {
        if (joint != 0) {
            func_003C2F58(moby, joint, out);
            return 1;
        }
        *(vu0_q *)out = *(vu0_q *)(moby + 16);
        damage_record = func_00382348(moby);
        if (damage_record != 0) {
            func_0038CE20(out, (Vec4_004C4AD8 *)(moby + 224), *(f32 *)(damage_record + 16));
            vec_add_ab(out, out, moby + 16);
            if (*(s16 *)(moby + 170) == 0x1AB8) {
                func_003C2F58(moby, 4, out);
            }
            if (*(s16 *)(moby + 170) == 0x1C08) {
                func_003C2F58(moby, 5, out);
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
    f32 crosshair_pulse;
    s32 crosshair_fade;
} H_4CB1F0;
extern f32 func_0038DAB8(f32 angle, f32 step);
extern f32 func_0038D0B0(f32 angle);
extern u32 func_0038DBD8(u32 from, u32 to, f32 t);

/* crosshair_colour: fades in over 20 counts (5 alpha a count) and pulses between green and
   white, the phase moving deg_per_s; solid red while the free-look target's weight is above
   the threshold. */
u32 func_L01_004CB1F0(f32 threshold, f32 deg_per_s) {
    u32 alpha;
    u32 colour;
    (*(H_4CB1F0 *)&D_001A4BE0).crosshair_fade++;
    if ((*(H_4CB1F0 *)&D_001A4BE0).crosshair_fade > 20) {
        (*(H_4CB1F0 *)&D_001A4BE0).crosshair_fade = 20;
    }
    /* degrees a second to radians a frame */
    (*(H_4CB1F0 *)&D_001A4BE0).crosshair_pulse =
        func_0038DAB8((*(H_4CB1F0 *)&D_001A4BE0).crosshair_pulse, deg_per_s * 0.0174532924f * 0.0200000014f);
    alpha = ((*(H_4CB1F0 *)&D_001A4BE0).crosshair_fade * 5) << 24;
    /* green (0x0F, 0xFF, 0x00) to white, by 0.5 + 0.5 sin */
    colour = func_0038DBD8(alpha | 0xFF0F, alpha | 0xFFFFFF,
                           func_0038D0B0((*(H_4CB1F0 *)&D_001A4BE0).crosshair_pulse) * 0.5f + 0.5f);
    if (threshold < (*(H_4CB1F0 *)&D_001A4BE0).look_cam_weight) {
        colour = 0x600000FF; /* red */
    }
    return colour;
}
/* localdecomp:end func_L01_004CB1F0 */

/* localdecomp:start func_L01_004CB2D8 */
__asm__(".extern D_L01_001DB03C, 4");
extern s32 D_L01_001DB03C;
extern s32 D_L01_001DFB40;
extern u8 *D_001A4F3C[];

/* While the ground-carry window lasts, records the moby under the hero as the carrying platform
   and returns its class id (1 on level ground); afterwards clears it and returns 0. */
s32 func_L01_004CB2D8(void) {
    u8 *ground_moby;

    if (D_L01_001DB03C >= D_L01_001DFB40) {
        ground_moby = D_001A4F3C[0];
        D_L01_001DAFEC = (s32)ground_moby;
        if (ground_moby != 0) {
            return *(s16 *)(ground_moby + 0xAA);
        }
        return 1;
    }
    D_L01_001DAFEC = 0;
    return 0;
}
/* localdecomp:end func_L01_004CB2D8 */

LINKER_REMNANT("asm/levels", func_L01_004CB318);

/* localdecomp:start func_L01_004CB320 */
extern s32 D_L01_001E10D0[] __attribute__((section(".sdata")));
/* Restores collision on the four listed mobys from their class data. */
void func_L01_004CB320(void) {
    s32 *slot = D_L01_001E10D0;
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
extern s32 D_L01_001E10D0[] __attribute__((section(".sdata")));
/* Turns collision off on the four listed mobys. */
void func_L01_004CB358(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_L01_001E10D0[i] != 0) {
            *(s32 *)(D_L01_001E10D0[i] + 0x98) = 0;
        }
    }
}
/* localdecomp:end func_L01_004CB358 */

/* localdecomp:start func_L01_004CB388 */
/* Case labels are decoded from the PAL table at 0x002BD880; see the retained table evidence. */
typedef struct { u8 pad[0x7C]; s16 state; } Obj_004CB388;
/* Sets the value at +0x7C of a weapon model according to which weapon it is and its level;
   probably selects which upgrade parts show. */
void func_L01_004CB388(u8 *model, s32 item, s32 level) {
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
