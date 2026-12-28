#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e10d0.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001e29e0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/gameplay/water_tile_find.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/pad.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_render.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"
#include "structs/weapons_types.h"
#include "structs/stream.h"
#include "structs/particle.h"
#include "structs/enemy.h"

typedef struct {
    u8 pad[80];
} Ent;
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    s32 unk_04;
    s32 unk_08;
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
    s32 target;
    s32 claimer;
    s32 pad8[2];
} TargetClaim;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Unk24FA60;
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
    int a[64];
    int b[64];
    int c[8];
    int unk_220;
    int unk_224;
    int unk_228;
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
} Sector;
__asm__(".extern D_L01_001E1098, 16");
extern s32 water_tile_count[] __attribute__((section(".sdata")));
extern WaterTileBounds *water_tile_bounds;
__asm__(".extern D_L01_001E1090, 16");
extern Sector *water_tiles;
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
    Sector *tile;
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
} Layer;
typedef struct {
    f32 x, y, z;
    u8 padC[0x50 - 0xC];
    Layer cells[3];
    u8 pad[0x1190 - 0x50 - 3 * 0x5C0];
} Tile;
__asm__(".extern D_L01_001DAE88, 4");
extern s32 water_tile_find(f32, f32, f32);
extern void vec3_cross(vu0_v4 *, vu0_v4 *, ShockBlasterUpdateView *);
extern void vec_set_length(vu0_v4 *, vu0_v4 *, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x510];
    /* 0x510 */ f32 unk_510;
} WaterTileFindLayerOffset;


/* Gets the water surface at (x, y, z): the bilinearly interpolated height into height and the
   surface normal into normal, either of which may be null. Returns 0 when the point is over no
   water tile. */
s32 water_surface_at(f32 *height, vu0_v4 *normal, f32 x, f32 y, f32 z) {
    vu0_v4 slope_x, slope_y;
    Tile *tile;
    f32 *grid;
    s32 layer_offset;
    s32 tile_index, ix, iy, layer;
    f32 local_x, local_y, u, v, height_00, height_10, height_01, height_11, bottom, top;

    tile_index = water_tile_find(x, y, z);
    if (tile_index < 0) return 0;
    tile = (Tile *)&water_tiles[tile_index];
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
    if (ix == 15) height_10 = ((WaterTileFindLayerOffset *)((u8 *)tile + ((iy << 2) + layer_offset)))->unk_510;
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
        vec3_cross(normal, &slope_x, (ShockBlasterUpdateView *)&slope_y);
        vec_set_length(normal, normal, 1.0f);
    }
    return 1;
}
/* localdecomp:end func_L01_004C6D40 */

LINKER_REMNANT("asm/levels", func_L01_004C7028);

/* localdecomp:start func_L01_004C70A8 */
#include "vu0.h"
extern s32 hero_state[];
__asm__(".extern D_001A71A4, 16");
extern s32 game_mode_current;
__asm__(".extern D_L01_001D6694, 16");
extern s32 frame_counter;
__asm__(".extern D_L01_001DFB40, 16");
extern u32 landing_marker_colors[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAFF8, 8");
/*
 * The two spinning landing-marker quads at position, facing direction, scaled by scale; colours
 * from colors[i] or the default table, texture by mode and quad.
 */
void landing_marker_draw(struct LandingMarkerVars *position, struct HoloGloveMarkerVars *direction, f32 scale, u32 *colors, s32 mode) {
    extern s32 hero_move_to_status(void);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 angle_wrap_front(f32);
    extern void matrix_from_angles(void *, void *);
    extern void mat4_multiply(void *, void *, void *);
    extern long fx_tex0(s32);
    extern void vec_scale(vu0_v4 *, vu0_v4 *, f32);
    extern void fx_quad_draw(void *, void *, s32);
    LandingMarkerQuad w;
    vu0_v4 matrix[4], spinmatrix[4];
    vu0_v4 angles, spin;
    vu0_v4 *dir=(vu0_v4 *)direction;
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
        *(vu0_q *)&matrix[3]=*(vu0_q *)&position->unk_00;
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
extern struct Hero hero;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern struct Pad *hero_pad;
extern vu0_v4 camera_forward;
/* Works out the velocity to lob something from pos so that it lands on a target: speed along the
   ground, with the upward part set by the flight time and gravity (acceleration). The target is
   the given moby, or, with none, a point between minimum and maximum away ahead of the thrower,
   taken from where the camera looks while the aim button is held. */
void lob_velocity(vu0_v4 *velocity, vu0_v4 *pos, struct Moby *moby, struct LobVelocityThrower *thrower,
                     f32 minimum, f32 maximum, f32 speed, f32 acceleration) {
    extern void vec_scale(vu0_v4 *, vu0_v4 *, f32);
    extern void gravity_direction(vu0_q *, ProjectileCurve *, s32);
    extern void hero_change_state(s32, s32);
    extern s32 pad_button_for(s32, s32);
    extern void vec_set_length(vu0_v4 *, vu0_v4 *, f32);
    extern f32 vec3_dot(vu0_v4 *, ShockBlasterUpdateView *);
    extern void vec3_cross(vu0_v4 *, vu0_v4 *, ShockBlasterUpdateView *);
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    extern void front_mat3_from_quat(vu0_v4 *, vu0_v4 *);
    extern void matrix_multiply(vu0_v4 *, vu0_v4 *, vu0_v4 *);
    extern f32 vec_length(vu0_v4 *);
    extern f32 quad_ease_out(f32);
    extern void vec_rotate_by_matrix(vu0_v4 *, vu0_v4 *, vu0_v4 *);
    extern struct DamageRecord *moby_damage_record(struct Moby *);
    vu0_v4 horizontal, vertical_part, down, target_pos, to_target, vertical_velocity;
    vu0_v4 start_height, target_height, gravity_drop, height_error;
    vu0_v4 basis[4];
    vu0_v4 quat, axis, unit, rotated[3], matrix[3], point;
    f32 distance, denominator, plane, angle, flight_frames, inv_flight_frames;
    f32 *damage_record;
    if (thrower) {
        *(vu0_q *)&basis[0] = *(vu0_q *)&thrower->unk_10;
        *(vu0_q *)&basis[1] = *(vu0_q *)&thrower->unk_C0;
        *(vu0_q *)&basis[2] = *(vu0_q *)&thrower->unk_D0;
        *(vu0_q *)&basis[3] = *(vu0_q *)&thrower->unk_E0;
    } else {
        *(vu0_q *)&basis[0] = *(vu0_q *)&hero.body_moby->position;
        *(vu0_q *)&basis[1] = *(vu0_q *)&hero.aim_matrix[0];
        *(vu0_q *)&basis[2] = *(vu0_q *)&hero.aim_matrix[1];
        *(vu0_q *)&basis[3] = *(vu0_q *)&hero.aim_matrix[2];
    }
    velocity->x=1; velocity->y=0; velocity->z=0; velocity->w=0;
    if (hero.gravity_boots_on && !gravity_cylinder_mode)
        vec_scale(&down,&hero.body_moby->matrix[2],-1.0f);
    else gravity_direction((vu0_q *)&basis[0],(ProjectileCurve *)&down,0);
    distance=maximum;
    if (!moby) {
        if (hero.state==1) hero_change_state(29,1);
        if ((hero_pad->held&pad_button_for(4,0)) && !hero.no_firing) {
            vec_set_length(&unit,&camera_forward,1.0f);
            angle=vec3_dot(&unit,(ShockBlasterUpdateView *)&down);
            vec_scale(&vertical_part,&down,angle);
            vec_sub_ab(&horizontal, &unit, &vertical_part);
            vec_set_length(&horizontal,&horizontal,1.0f);
            vec3_cross(&axis,&unit,(ShockBlasterUpdateView *)&horizontal);
            angle=vec3_dot(&unit,(ShockBlasterUpdateView *)&horizontal)*0.5f;
            vec_scale(&quat,&axis,fast_sin(angle));
            quat.w=fast_cos(angle);
            front_mat3_from_quat(&quat,matrix);
            matrix_multiply(rotated,matrix,&camera_forward);
            plane=-vec3_dot(&basis[0],(ShockBlasterUpdateView *)&down);
            vec_set_length(&point,&camera_forward,1.0f);
            denominator=vec3_dot(&down,(ShockBlasterUpdateView *)&point);
            if (denominator>0.0f) {
                vec_scale(&point,&point,(vec3_dot(&down,(ShockBlasterUpdateView *)((u8 *)&camera_forward-0x20))+plane)/denominator);
                vec_sub_ba(&point, (u8 *)&camera_forward - 0x20, &point);
                vec_sub_ba(&point, &point, (u8 *)&camera_forward - 0x20);
                angle=vec3_dot(&point,(ShockBlasterUpdateView *)&down);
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
        if ((u16)moby->oclass==0xA8D || (u16)moby->oclass==0xA8E) {
            damage_record=moby_damage_record(moby);
            if (damage_record && damage_record[0]>0.0f) {
                if (level_custom_gravity || hero.gravity_boots_on) {
                    vec_scale(&quat,&moby->matrix[2],damage_record[4]);
                    vec_add_ab(&target_pos, &moby->position, &quat);
                } else {
                    *(vu0_q *)&target_pos=*(vu0_q *)&moby->position;
                    target_pos.z+=damage_record[4];
                }
            } else {
                *(vu0_q *)&target_pos=*(vu0_q *)&moby->position;
            }
        } else {
            *(vu0_q *)&target_pos=*(vu0_q *)&moby->position;
        }
    }
    vec_sub_ab(&to_target, &target_pos, pos);
    angle=vec3_dot(&to_target,(ShockBlasterUpdateView *)&down);
    vec_scale(&vertical_part,&down,angle);
    vec_sub_ba(&horizontal, &to_target, &vertical_part);
    vec_set_length(velocity,&horizontal,speed);
    flight_frames=vec_length(&horizontal)/speed;
    inv_flight_frames=1.0f/flight_frames;
    angle=vec3_dot(pos,(ShockBlasterUpdateView *)&down);
    vec_scale(&start_height,&down,angle);
    angle=vec3_dot(&target_pos,(ShockBlasterUpdateView *)&down);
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
extern s32 game_mode_current_004C7A18;
__asm__(".extern D_L01_001D6694_004C7A18,16");
extern s32 level_custom_gravity_004C7A18,gravity_cylinder_mode_004C7A18;
__asm__(".extern D_L01_001D673C_004C7A18,4\n.extern D_L01_001D6740_004C7A18,4");
extern s32 landing_normal_index;
__asm__(".extern D_L01_001DB000,4");
extern struct CollResult coll_result_004C7A18;
extern vu0_v4 camera_position_004C7A18;
extern vu0_v4 landing_normal_sum __attribute__((section(".sdata")));
extern vu0_v4 landing_normal_history[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} WaterTileFindContext;

/* Simulates a thrown object from start under gravity until it hits the world, giving the landing
   point, the surface normal (averaged over the last 15 results), the moby hit and the hit
   material. Returns 1 on a hit; 0 when it falls 20 units without one, times out, or the game is
   not in normal play. */
s32 throw_landing_find(vu0_v4 *start,vu0_v4 *initialVelocity,
                      vu0_v4 *outPosition,vu0_v4 *outDirection,
                      void *skip,s32 *outHit,s32 *outIndex,f32 gravity) {
    extern s32 projectile_curve_acquire(struct Moby *,vu0_q *,f32,f32,f32);
    extern void projectile_curve_update(s32,vu0_v4 *,vu0_v4 *);
    extern void projectile_gravity(void *,void *,f32);
    extern s32 coll_line_004C7A18(void *,void *,s32,void *,s32);
    extern s32 collision_hit_material(void);
    extern s32 timer_tick(void *);
    extern void vec_scale(vu0_v4 *,vu0_v4 *,f32);
    extern void vec_set_length(vu0_v4 *,vu0_v4 *,f32);
    extern void projectile_curve_release(int);
    vu0_v4 position,velocity,previous;
    u8 context[0x100] __attribute__((aligned(16)));
    s32 time_left;
    s32 found=0;
    s32 curve_index,i;
    struct Hero *gbase=(u8 *)&hero;
    if (gbase->state==0x74 || game_mode_current_004C7A18) return 0;
    ((WaterTileFindContext *)context)->unk_10=*(vu0_q *)start;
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
            ((WaterTileFindContext *)context)->unk_10=*(vu0_q *)&position;
            projectile_gravity(&position,&velocity,gravity);
        }
        if (coll_line_004C7A18(&previous,&position,0x12,skip,0)) {
            s32 hitIndex=collision_hit_material();
            if (coll_result_004C7A18.surface>0 || hitIndex!=-1) {
                if (outIndex) *outIndex=hitIndex;
                *(vu0_q *)outPosition=*(vu0_q *)&coll_result_004C7A18.pos;
                break;
            }
        }
        if (!level_custom_gravity_004C7A18 && !gravity_cylinder_mode_004C7A18 && !hero.gravity_boots_on) {
            if (20.0f < fabs_asm(start->z-position.z)) {
                time_left=0;
                break;
            }
        }
    }
    if (time_left) {
        vec_scale(outDirection,&coll_result_004C7A18.normal,0.0009765625f);
        vec_set_length(outDirection,outDirection,1.0f);
        if (outHit) *outHit=(s32)coll_result_004C7A18.moby;
        vec_sub_ab(&previous, outPosition, &camera_position_004C7A18);
        found=1;
        vec_scale(&previous,&previous,0.94f);
        vec_add_ba(outPosition, &previous, &camera_position_004C7A18);
    }
    landing_normal_index++;
    *(vu0_q *)&landing_normal_history[landing_normal_index%15]=*(vu0_q *)outDirection;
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
extern void vec_scale(vu0_v4 *, vu0_v4 *, f32);

/* Applies one step of gravity: subtracts the up direction at position, scaled by the amount,
   from velocity. */
void projectile_gravity(void *position, struct ProjectileGravityVars *velocity, f32 amount) {
    vu0_v4 up;

    gravity_up(position, &up);
    vec_scale(&up, &up, amount);
    vec_sub_ab(velocity, velocity, &up);
}
/* localdecomp:end func_L01_004C7D40 */

/* localdecomp:start func_L01_004C7D98 */
#include "vu0.h"
__asm__(".extern D_L01_001D6740_004C7D98, 4");
__asm__(".extern D_L01_001D673C_004C7D98, 4");
extern s32 gravity_cylinder_mode_004C7D98;
extern s32 level_custom_gravity_004C7D98;
extern u8 level_gravity_axis_point[];
/*
 * Writes the up direction for a position: the hero moby's up while the hero's flag is set, the
 * direction from `level_gravity_axis_point` (flattened) or away from the hero's point on the two
 * special kinds of level, else straight +z.
 */
void gravity_up(void *position, void *out) {
    f32 sign;
    s32 mode;
    if (hero.gravity_boots_on != 0) {
        mode = gravity_cylinder_mode_004C7D98;
        if (mode == 0) {
            *(vu0_q *)out = *(vu0_q *)&hero.body_moby->matrix[2];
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
        ((vu0_v4 *) out)->z = 0.0f;
        vec_set_length(out, out, 1.0f);
    } else if (level_custom_gravity_004C7D98 != 0) {
        sign = 1.0f;
        if (hero.gravity_point.w > 0.0f) sign = -1.0f;
        vec_sub_ba(out, &hero.gravity_point, position);
        vec_set_length(out, out, sign);
    } else {
        __asm__ __volatile__("vmr32.xyzw $vf1, $vf0\n\tsqc2 $vf1, %0" : "=m"(*(vu0_v4 *)out) : : "vf1");
    }
}
/* localdecomp:end func_L01_004C7D98 */

/* localdecomp:start func_L01_004C7E70 */
typedef struct {
    vu0_v4 direction, position, velocity;
    u8 *target;
    s32 *ignore;
    s32 ignore_count;
    f32 radius, blend, min_dot;
    s32 unused48, mask, allow_type5, stamp, offset_enabled;
    f32 offset;
} BounceShot;
extern struct CollResult coll_result;
#include "vu0.h"
/*
 * Sweeps a thrown shot (Bouncer canister and bomblets, Infector blob, Miniturret) against the
 * world; on a hit it reflects the velocity, scaling only the part along the surface normal by
 * blend. Returns 1 on a bounce, 2 on a landing, 0 otherwise.
 */
s32 shot_bounce_resolve(BounceShot *shot) {
    extern void gravity_up(void *, void *);
    extern void vec_set_length(vu0_v4 *, vu0_v4 *, f32);
    extern s32 coll_sphere_push(vu0_v4 *, f32, s32, u8 *);
    extern s32 coll_line(void *, vu0_v4 *, s32, u8 *, s32);
    extern s32 collision_hit_material(void);
    extern void vec_scale(vu0_v4 *, vu0_v4 *, f32);
    extern f32 vec3_dot(vu0_v4 *, ShockBlasterUpdateView *);
    extern void vec_reflect(vu0_v4 *, vu0_v4 *, vu0_v4 *);
    vu0_v4 up, position, normal_velocity, tangent_velocity;
    s32 result = 0;
    s32 hit_kind;
    s32 i;
    f32 normal_speed;
    gravity_up(shot->target + 0x10, &up);
    if (shot->offset_enabled) {
        vec_set_length(&position, (vu0_v4 *)(shot->target + 0xE0), shot->offset);
        vec_add_ba(&position, &shot->position, &position);
    } else {
        *(vu0_q *)&position = *(vu0_q *)&shot->position;
    }
    if (coll_sphere_push(&position, shot->radius, shot->mask, shot->target)) hit_kind = 1;
    else if (coll_line(shot, &shot->position, shot->mask, shot->target, 0)) hit_kind = 2;
    else hit_kind = 0;
    shot->target = 0;
    if (hit_kind) {
        shot->stamp = collision_hit_material();
        if ((u8 *)coll_result.moby) {
            for (i = 0; i < shot->ignore_count; i++) {
                if (((struct Moby *)(u8 *)coll_result.moby)->oclass == shot->ignore[i]) return 0;
            }
            shot->target = (u8 *)coll_result.moby;
        }
        if (hit_kind == 1) {
            *(vu0_q *)&shot->position = *(vu0_q *)&coll_result.corrected;
        } else {
            *(vu0_q *)&shot->position = *(vu0_q *)&coll_result.pos;
        }
        vec_scale(&shot->direction, &coll_result.normal, 0.0009765625f);
        vec_set_length(&shot->direction, &shot->direction, 1.0f);
        if (vec3_dot(&up, (ShockBlasterUpdateView *)shot) < shot->min_dot ||
            (shot->target && (*(u8 **)&((struct Moby *)shot->target)->pclass)[0x46] == 5 && shot->allow_type5)) {
            vec_reflect(&shot->velocity, &shot->velocity, &shot->direction);
            result = 1;
            normal_speed = vec3_dot(&shot->velocity, (ShockBlasterUpdateView *)shot);
            vec_scale(&normal_velocity, &shot->direction, normal_speed);
            vec_sub_ba(&tangent_velocity, &shot->velocity, &normal_velocity);
            vec_scale(&shot->velocity, &normal_velocity, shot->blend);
            vec_add_ba(&shot->velocity, &tangent_velocity, &shot->velocity);
        } else {
            result = 2;
            *(vu0_q *)&shot->position = *(vu0_q *)&coll_result.pos;
        }
    }
    return result;
}
/* localdecomp:end func_L01_004C7E70 */

/* localdecomp:start func_L01_004C80D0 */

extern Ent joint_layers[];

/* Returns joint layer slot index of the 64-slot pool, or null when the index is out of range. */
Ent *joint_layer_get(u32 index) {
    Ent *slot = 0;
    if (index < 64) {
        slot = &joint_layers[index];
    }
    return slot;
}
/* localdecomp:end func_L01_004C80D0 */

/* localdecomp:start func_L01_004C80F8 */

extern void joint_layer_hook(s32, s32, Slot *);

/* Claims the first free joint layer slot for the owner moby, clears it and hooks it on the
   moby's given class point. Returns the slot index, or 64 when the pool is full. */
s32 joint_layer_alloc(s32 owner, s32 point) {
    Slot *slot;
    s32 i;

    for (i = 0; i < 64; i++) {
        slot = &((Slot *)&joint_layers)[i];
        if (slot->owner == 0) {
            slot->unk_04 = -1;
            slot->owner = owner;
            slot->unk_03 = 0;
            slot->unk_00 = 0;
            slot->w12 = 0;
            slot->unk_08 = 0;
            slot->w16 = 0;
            slot->w20 = 0;
            slot->w24 = 0;
            slot->w28 = 0;
            slot->w48 = 0;
            slot->w52 = 0;
            slot->w56 = 0;
            slot->w60 = 0;
            slot->unk_02 = 0;
            slot->w32 = 0;
            slot->w36 = 0;
            slot->w40 = 0;
            slot->w44 = 0;
            slot->unk_01 = 0;
            joint_layer_hook(owner, point, slot);
            goto out;
        }
    }
out:
    return i;
}
/* localdecomp:end func_L01_004C80F8 */

/* localdecomp:start func_L01_004C81A8 */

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
extern TargetClaim target_claims[];

/*
 * Records that claimer has claimed target for the given number of frames, in the first free of 32
 * entries; does nothing when all are taken. Insert into a 16-byte table of 32 entries (w0, w4,
 * pad8[0]), first free slot.
 */
void target_claim(s32 claimer, s32 target, s32 frames) {
    s32 i = 0;
    TargetClaim *entry;

    if (target_claims[0].claimer == 0) {
        target_claims[0].target = target;
        target_claims[0].claimer = claimer;
        target_claims[0].pad8[0] = frames;
        return;
    }
loop:
    i++;
    if (i >= 32) {
        return;
    }
    if (target_claims[i].claimer != 0) {
        goto loop;
    }
    entry = &target_claims[i];
    entry->claimer = claimer;
    entry->target = target;
    entry->pad8[0] = frames;
}
/* localdecomp:end func_L01_004C81F0 */

/* localdecomp:start func_L01_004C8258 */


/* Returns 1 when claimer holds no claim on target, 0 when it does. */
s32 target_claimed_free(s32 claimer, s32 target) {
    s32 i;
    s32 unclaimed = 1;
    for (i = 0; i < 32; i++) {
        if (target_claims[i].claimer == claimer && target_claims[i].target == target) {
            unclaimed = 0;
            break;
        }
    }
    return unclaimed;
}
/* localdecomp:end func_L01_004C8258 */

/* localdecomp:start func_L01_004C82C0 */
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

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x1E];
    /* 0x46 */ u8 unk_46;
} WaterTileFindList;

typedef struct {
    /* 0x00 */ u8 pad_00[0x46];
    /* 0x46 */ u8 unk_46;
} WaterTileFindListUnk24;


/*
 * Returns the moby in the list that claimer has claimed with the fewest frames left, or 0. A
 * positive type restricts the search to mobys whose class byte matches.
 */
s32 target_claimed_oldest(void *claimer, s32 *list, s32 count, s32 type) {
    s32 best = 0;
    s32 best_frames = 9999;
    s32 frames;
    s32 i;

    for (i = 0; i < count; i++) {
        if (type <= 0 || ((WaterTileFindListUnk24 *)((WaterTileFindList *)list[i])->unk_24)->unk_46 == type) {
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
        if (type > 0 && (((u8 *)((WaterTileFindList *)list[i])->unk_24))[70] != type) {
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
    u8 *m = (u8 *)entry->target;
    if (m == 0 || m[0x20] == 254 || m[0x20] == 253) {
        entry->claimer = 0;
        return;
    }
    if (timer_tick(&entry->pad8[0])) entry->claimer = 0;
}
/* Releases this claimer's claims: at once for targets without mode bit 0x1000, and for the
   others once the target moby is deleted or the claim's frame timer runs out. */
void ReleaseDeadOrExpiredSlots(s32 claimer)
{
    s32 i;
    for (i = 0; i < 32; i++) {
        if (target_claims[i].claimer == claimer) {
            if (((struct Moby *)target_claims[i].target)->mode_flags & 0x1000) {
                expire_004C84D8(&target_claims[i]);
            } else target_claims[i].claimer = 0;
        }
    }
}
/* localdecomp:end func_L01_004C84D8 */

/* localdecomp:start func_L01_004C8598 */
/* Releases every claim held by the claimer. */
void target_claims_release(s32 claimer) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (target_claims[i].claimer == claimer) {
            target_claims[i].claimer = 0;
        }
    }
}
/* localdecomp:end func_L01_004C8598 */

/* localdecomp:start func_L01_004C85C8 */


extern void gravity_direction(vu0_q *, ProjectileCurve *, s32);
extern ProjectileCurve projectile_curves[];

/* Takes a free one of the 128 gravity curve records for a moby and sets its three strengths and
   starting up direction, from pos if given, else the moby's position. Returns the record index,
   or -1 when none is free. */
s32 projectile_curve_acquire(struct Moby *moby, vu0_q *pos, f32 f12, f32 f13, f32 f14) {
    vu0_q v;
    ProjectileCurve *curve = projectile_curves;
    s32 i;
    for (i = 0; i < 128; i++, curve++) {
        if (curve->moby == 0) {
            if (pos != 0) {
                v = *pos;
            } else {
                v = *(vu0_q *)&moby->position;
            }
            curve->moby = moby;
            curve->unk_10 = f12;
            curve->unk_14 = f13;
            curve->unk_18 = f14;
            if (hero.gravity_boots_on != 0) {
                curve->pos = *(vu0_q *)&hero.body_moby->matrix[2];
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


extern f32 vec_length(vu0_v4 *);
extern f32 vec3_dot(vu0_v4 *, ShockBlasterUpdateView *);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void quat_multiply(vu0_v4 *, vu0_v4 *, vu0_v4 *);
extern s16 hero_on_gravity_boots[];
extern s32 hero_camera_mode[];

/* Turns a velocity with the change in the up direction: rotates it by the angle between the
   curve record's previous and current up, scaled by the record's strength for this kind of
   level, keeping its length. Only on curved-gravity levels or while the hero's +0x368 flag is
   set. */
void projectile_curve_update(s32 idx, vu0_v4 *velocity, vu0_v4 *position) {
    vu0_v4 old_up;
    vu0_v4 d;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 point;
    ShockBlasterUpdateView *curve;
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
    curve = &((ShockBlasterUpdateView *)&projectile_curves)[idx];
    strength = 1.0f;
    if (position != 0) {
        point = *position;
    } else {
        if (curve->unk_1C == 0) {
            return;
        }
        point = curve->unk_1C->point;
    }
    if (hero.gravity_boots_on != 0) {
        if (gravity_cylinder_mode != 0) {
            strength = curve->strength2;
        } else {
            strength = curve->strength3;
        }
    } else if (gravity_cylinder_mode != 0) {
        strength = curve->strength2;
    }
    if (level_custom_gravity != 0) {
        strength = curve->strength;
    }
    old_up = curve->unk_00;
    w = velocity->w;
    velocity->w = 0.0f;
    speed = vec_length(velocity);
    if (hero.gravity_boots_on != 0 && gravity_cylinder_mode == 0) {
        curve->unk_00 = *(vu0_v4 *)&hero.body_moby->matrix[2];
    } else {
        ((void (*)(vu0_v4 *, ShockBlasterUpdateView *, s32))gravity_direction)(&point, curve, 1);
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
extern s32 D_L01_0024FBE0[];
extern s32 blitzer_duck_available;
extern s32 duck_list[] __attribute__((section(".sdata")));
extern s32 open_rifts[] __attribute__((section(".sdata")));
extern s32 disc_blade_high_level_disc_count;
extern s32 holo_shield_slots[] __attribute__((section(".sdata")));
extern s32 whip_link_mobys[] __attribute__((section(".sdata")));
extern struct StoryFlags story_flags;
extern struct Moby *display_moby;
extern float shield_charger_points_left_004C88C8;
extern s32 shield_charger_cooldown;
extern u8 help_queue_count, help_queue_start;
/* Level start reset: empties the joint layer pool, target claims, gravity curves and other
   shared tables, runs the other subsystems' resets, and creates the hidden moby used to show
   items. */
void shared_state_reset(void) {
    extern void storm_effects_reset(void);
    extern void shield_moby_forget(void);
    extern void shield_shell_records_clear(void);
    extern void explosion_effect_data_clear(void);
    extern void level_up_effect_reset(void);
    extern void miniturret_list_init(void);
    extern void megaturret_list_init(void);
    extern void fade_object_globals_clear(void);
    extern void weapon_upgrade_fx_reset(void);
    extern void dread_blast_reset(void);
    extern void agent_lists_reset(void);
    extern void acid_mod_tables_init(void);
    extern void shock_mod_tables_init(void);
    extern struct Moby *display_moby_spawn(void *, s32);
    extern void collect_class135_f_objects(void);
    Slot *p;
    s32 i;
    vu0_v4 v;
    struct Moby *shown_moby;
    carry_platform = 0;
    p = (Slot *)joint_layers;
    do {
        p->unk_01 = 0;
        p->owner = 0;
        p++;
    } while ((s32)p < (s32)(joint_layers + 64));
    for (i = 31; i >= 0; i--) target_claims[i].claimer = 0;
    for (i = 127; i >= 0; i--) projectile_curves[i].moby = 0;
    for (i = 0; i < 64; i++) D_L01_0024FFF0[i] = -1;
    D_L01_0024FFF0[64] = 0;
    D_L01_0024FBE0[256] = 0;
    storm_effects_reset();
    shield_moby_forget();
    shield_shell_records_clear();
    explosion_effect_data_clear();
    level_up_effect_reset();
    miniturret_list_init();
    megaturret_list_init();
    fade_object_globals_clear();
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
    *(vu0_q *)&v = 0;
    story_flags.state = 30;
    v.x = 5.0f;
    v.y = 5.0f;
    v.z = 5.0f;
    v.w = 1.0f;
    shown_moby = display_moby_spawn(&v, 0);
    display_moby = shown_moby;
    shown_moby->collision = 0;
    *(u16 *)&shown_moby->mode_flags |= 2;
    shield_charger_points_left_004C88C8 = 0;
    shield_charger_cooldown = 0;
    collect_class135_f_objects();
    help_queue_count = 0;
    help_queue_start = 0;
}
/* localdecomp:end func_L01_004C88C8 */

/* localdecomp:start func_L01_004C8B38 */
extern struct WeaponRow weapon_table_l01[];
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
    if ((rift_inducer_weapon_row[0] + weapon_table_l01)->level) open_rifts_repel_merge();
    whip_links_delete_if_unequipped();
    hero_slots_update();
}
/* localdecomp:end func_L01_004C8B38 */

/* localdecomp:start func_L01_004C8BA0 */
extern void whip_links_delete(void);
/*
 * Removes the mobys held around the hero unless the hero's word is 127; a byte value of 3 removes
 * them even then.
 */
void whip_links_delete_if_unequipped(void) {
    struct Hero *p = ((u8 *)&hero);
    if (p->item_slots[0].item != 127 || p->body_kind == 3) {
        whip_links_delete();
    }
}
/* localdecomp:end func_L01_004C8BA0 */

/* localdecomp:start func_L01_004C8BE8 */


extern s32 shield_moby;
extern Ent_004C5038 suck_vortex_bolts[];
extern void hydra_loop_sound_stop(s32);
extern f32 shield_charger_points_get_004C8BE8(void);
extern void shield_sound_stop(s32);
extern void camera_fov_set(s32, s32, s32, f32, f32, f32, f32);
extern void zoom_scaled_distances_set(s32);

/*
 * Per-frame special cases keyed on the hero's word (values 71, 135 and 111) and the game mode:
 * among them clearing 200 records' word and resetting the camera field of view.
 */
void held_item_mode_cleanup(void) {
    s32 i;

    if ((*(HeroHeldItemView *)&(*(struct Hero *)&hero)).item_in_hand == 71 && game_mode_current == 6) {
        hydra_loop_sound_stop((*(HeroHeldItemView *)&(*(struct Hero *)&hero)).f4608);
    }
    if (shield_charger_points_get_004C8BE8() != 0.0f && game_mode_current != 0 && shield_moby != 0) {
        shield_sound_stop(shield_moby);
    }
    if ((*(HeroHeldItemView *)&(*(struct Hero *)&hero)).item_in_hand == 135 && game_mode_current != 0) {
        for (i = 199; i >= 0; i--) {
            suck_vortex_bolts[i].f28 = 0;
        }
    }
    if ((*(HeroHeldItemView *)&(*(struct Hero *)&hero)).item_in_hand == 111 && game_mode_current == 8) {
        camera_fov_set(0, 0, 3, DEG_TO_RAD(63.6f), 0.005f, 0.2f, 0.0f);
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
        struct Moby *moby = *slot;
        if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD) {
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
extern vu0_v4 hero_side_points[] __attribute__((section(".sdata")));
extern vu0_v4 hero_side_point_1 __attribute__((section(".sdata")));
extern vu0_v4 hero_side_point_2 __attribute__((section(".sdata")));
extern vu0_v4 hero_duck_point __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D6694, 4");
/* Places the attachment points around the hero, fanned in 36 degree steps about the hero's
   forward axis, a little behind the hero. Skipped in several hero states and in game mode 6. */
void hero_slots_update(void) {
    extern s32 game_mode_in_cutscene(void);
    extern void vec_rotate_axis(vu0_v4 *, vu0_v4 *, vu0_v4 *, f32);
    vu0_v4 offset, center_far, center_near;
    struct Hero *ratchet=(u8 *)&hero;
    s32 i;
    vu0_v4 *extra;
    vu0_v4 *src;
    s32 state=ratchet->state;
    if (state==7 || state==11 || state==14 || state==20 || game_mode_current==6) return;
    if (game_mode_in_cutscene()) return;
    if (ratchet->state==101 || ratchet->state==116) return;
    offset=*(vu0_v4 *)&ratchet->body_moby->matrix[1];
    center_far=*(vu0_v4 *)&ratchet->body_moby->matrix[0];
    vec_set_length(&center_far,&center_far,-1.0f);
    vec_add_ba(&center_far, &ratchet->pos, &center_far);
    center_near=*(vu0_v4 *)&ratchet->body_moby->matrix[0];
    vec_set_length(&center_near,&center_near,-0.5f);
    vec_add_ba(&center_near, &ratchet->pos, &center_near);
    i=0;
    extra=&hero_duck_point;
    for(;i<4;i++) {
        struct Hero *g=(u8 *)&hero;

        vec_rotate_axis(&offset,&offset,g->body_moby->matrix,DEG_TO_RAD(36.0f));
        if(i==0 || i==3) {
            vec_set_length(&offset,&offset,1.475f);
            vec_add_ab(&hero_side_points[i], &center_near, &offset);
        } else if(i==1) {
            vec_set_length(&offset,&offset,2.0f);
            vec_add_ab(&hero_side_point_1, &center_far, &offset);
            src=&hero_side_point_1;
            if(g->look_cam_mode==i) {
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
extern WaterTileFindInfo particle_type_textures;
/* Keeps the six mobys of `open_rifts` apart: one within 50 (squared dist_sq, dist2) is pushed
   away by a fifth of the gap, scaled by 1/d up to 0.75; one closer than 0.01 merges into the
   other (two bursts of sparks, half its +0x68 added up to 1.5) and its moby gets state 4. */
void open_rifts_repel_merge(void) {
    extern f32 vec_distance_squared(void *, void *);
    extern void vec_set_length(vu0_v4 *, vu0_v4 *, f32);
    extern void vec_scale(vu0_v4 *, vu0_v4 *, f32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    vu0_v4 delta;
    s32 i, j, k;
    struct OpenRiftsRepelRecord *pvars;
    struct OpenRiftsRepelRecord *other_pvars;
    u8 *effect;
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
                struct Moby *mine=(struct Moby *)open_rifts[i];
                struct Moby *theirs=(struct Moby *)open_rifts[j];
                other_pvars=theirs->pvar;
                pvars=mine->pvar;
                if(other_pvars->unk_54) continue;
                for(k=0;k<3;k++) {
                    effect=particle_spawn_sprite((u8 *)open_rifts[i]+0x10,zero_vector,17,0xFF1020,5,0,127,1050000.0f,42000.0f,0.0f,6);
                    if(effect) effect[2]=particle_type_textures.color[0];
                }
                for(k=0;k<2;k++) {
                    effect=particle_spawn_sprite((u8 *)open_rifts[i]+0x10,zero_vector,17,0x7F7F7F,5,0,127,840000.0f,42000.0f,0.0f,6);
                    if(effect) effect[2]=particle_type_textures.color[0];
                }
                pvars->unk_68+=other_pvars->unk_68*0.5f;
                pvars->unk_34=0;
                if(pvars->unk_68>1.5f) pvars->unk_68=1.5f;
                ((u8 *)open_rifts[j])[0x20]=4;
                open_rifts[j]=0;
            }
        }
    }
}
/* localdecomp:end func_L01_004C9030 */

/* localdecomp:start func_L01_004C9360 */
extern f32 shield_charger_points_left_004C9360;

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
/* the points, under an alias: in some levels `shield_charger_points_get`'s `shield_charger_points_left` is another
   variable than this function's (levels 13, 18 and 26) */
extern f32 shield_charger_points_left_004C93E0;
/* Fills the Shield Charger up for its level: 225 points at the start, 75 more for each level. */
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
extern StreamState sound_stream_state_004C9500;  /* `weapon_upgrade_update` declares `sound_stream_state` as StreamState */
extern s32 upgrade_fade_frames;
__asm__(".extern D_L01_001DB004, 4");
extern s32 upgrade_sound_wait_count;
__asm__(".extern D_L01_001DAFE8, 4");
extern s32 upgrade_sound_started;
__asm__(".extern D_L01_001DAFE4, 4");
extern u8 hero_position[];
/* the same control block as `weapon_upgrade_update`'s `weapon_upgrade_state` (struct WeaponUpgradeState), under an alias
   because that type is declared after this block; in .sdata so that its fields are the
   assembler's lui macro */
extern WaterTileFindWeaponUpgradeState weapon_upgrade_state_004C9500 __attribute__((section(".sdata")));
extern u8 shield_charger_weapon_row[];
extern u8 item_weapon_rows[];
/* Starts the control block at `weapon_upgrade_state`: the hero's position and rotation, the timer and its
   step, the start sound once, and the moby for the item: for 22 a new one, for 87 a fresh 0x1ADA
   (the old 0x1852 in the hero's slot deleted, its +0x7C set from the weapon's level), otherwise
   the one in the hero's slot for the item's weapon. */
void weapon_upgrade_setup(void)
{
    extern void stream_voice_request(s32, s32);
    extern void moby_remove(void *);
    extern struct Moby *display_moby_spawn(void *, s32);
    extern struct Moby *display_moby_set_class(s32, s32, struct Moby *);
    vu0_v4 position;
    StreamState *stream=&sound_stream_state_004C9500;
    s32 frames=(upgrade_fade_frames*5+2)/6;
    s32 level;
    weapon_upgrade_state_004C9500.position=*(vu0_q *)&hero.pos;
    weapon_upgrade_state_004C9500.rotation=*(vu0_q *)&hero.rot;
    weapon_upgrade_state_004C9500.state=0;
    weapon_upgrade_state_004C9500.timer=frames;
    weapon_upgrade_state_004C9500.step=1.0f/(f32)weapon_upgrade_state_004C9500.timer;
    if(stream->channels[1].handle==0 && stream->voice_request==-1 && stream->channels[2].handle==0) {
        stream_voice_request(0xEB7,0);
        upgrade_sound_wait_count=0;
        upgrade_sound_started=1;
    }
    weapon_upgrade_state_004C9500.flag0C=0;
    weapon_upgrade_state_004C9500.flag0D=0;
    if (weapon_upgrade_state_004C9500.item == 22) {
        struct WeaponUpgradeSetupRow *row=(struct WeaponUpgradeSetupRow *)&weapon_table_l01[shield_charger_weapon_row[0]];
        weapon_upgrade_state_004C9500.moby=(u8 *)display_moby_set_class(row->class_id,-1,0);
        weapon_upgrade_state_004C9500.flag35=0;
    } else if (weapon_upgrade_state_004C9500.item == 87) {
        struct Moby *model;
        struct WeaponUpgradeSetupRow *row=(struct WeaponUpgradeSetupRow *)&weapon_table_l01[item_weapon_rows[0x57]];
        struct Moby *held_moby=(struct Moby *)((HeroHeldItemView *)((u8 *)&hero+row->unk_08*80))->f4608;
        if(held_moby!=0 && held_moby->oclass==0x1852) moby_remove(held_moby);
        *(vu0_q *)&position=0;
        position.x=5.0f;
        position.y=5.0f;
        position.z=5.0f;
        position.w=1.0f;
        weapon_upgrade_state_004C9500.moby=(u8 *)display_moby_spawn(&position,0);
        model=(struct Moby *)display_moby_set_class(0x1ADA,-1,weapon_upgrade_state_004C9500.moby);
        weapon_upgrade_state_004C9500.moby=(u8 *)model;
        weapon_upgrade_state_004C9500.flag35=0;
        {
            struct WeaponUpgradeSetupRow *row=(struct WeaponUpgradeSetupRow *)&weapon_table_l01[item_weapon_rows[0x57]];
            level=row->level;  /* the weapon's level */
        }
        if(level>=4) *(s16 *)&model->bangles=5;
        if((u32)(level-1)<3) *(s16 *)&((struct Moby *)weapon_upgrade_state_004C9500.moby)->bangles=9;
        else if(level==0) *(s16 *)&((struct Moby *)weapon_upgrade_state_004C9500.moby)->bangles=1;
    } else {
        struct WeaponUpgradeSetupRow *row=(struct WeaponUpgradeSetupRow *)&weapon_table_l01[item_weapon_rows[weapon_upgrade_state_004C9500.item]];
        weapon_upgrade_state_004C9500.flag35=1;
        weapon_upgrade_state_004C9500.moby=(u8 *)((HeroHeldItemView *)((u8 *)&hero+row->unk_08*80))->f4608;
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
void moby_reinit_keep_pvars(struct Moby *moby) {
    struct VarsRecord *pvars = moby->pvar;
    moby_init(moby);
    moby->pvar = pvars;
    fill_words(pvars, 0, 128);
    if (!(moby->mode_flags & 4)) {
        moby_update_bounds(moby);
    }
}
/* localdecomp:end func_L01_004C9848 */

/* localdecomp:start func_L01_004C98A8 */
#include "vu0.h"
extern void moby_reinit_keep_pvars_004C98A8(struct Moby *a0, s32 kind);
extern void moby_anim_cut(void *, s32, s32);

/* Turns a moby (the shared display moby when none is given) into the given class, far off at (5,
   5, 900) and unscaled, optionally starting an animation. Returns the moby. */
struct Moby *display_moby_set_class(s32 class_id, s32 animation, struct Moby *moby) {
    struct Moby *model = (struct Moby *)display_moby;
    if (moby) model = moby;
    moby_reinit_keep_pvars_004C98A8(model, class_id);
    model->mode_flags &= 0xFFBC;
    qzero(&model->rotation);
    model->update_dist = 255;
    model->draw_dist = 32;
    model->in_view = 1;
    model->position.x = 5.0f;
    model->position.y = 5.0f;
    model->position.z = 900.0f;
    model->position.w = 1.0f;
    if (animation >= 0) moby_anim_cut(model, animation, 0);
    else if ((u8 *)model->pclass && model->pclass->seq_count >= 2) moby_anim_cut(model, 1, 0);
    if (!(model->mode_flags & 4)) moby_update_bounds(model);
    return model;
}
/* localdecomp:end func_L01_004C98A8 */

/* localdecomp:start func_L01_004C99A0 */
extern void moby_reinit_keep_pvars(struct Moby *a0);
/* Resets the shared display moby to class 1007 and hides it. */
void display_moby_hide(void) {
    struct Moby *moby;
    ((void (*)(struct Moby *, s32))moby_reinit_keep_pvars)(display_moby, 1007);
    moby = display_moby;
    moby->update_dist = 255;
    moby->mode_flags |= 0x43;
    moby->collision = 0;
    moby->position.z = 5.0f;
    moby->position.y = 5.0f;
    moby->position.x = 5.0f;
}
/* localdecomp:end func_L01_004C99A0 */

/* localdecomp:start func_L01_004C99F8 */

extern struct WeaponUpgradeState weapon_upgrade_state __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAFE4, 4");
__asm__(".extern D_L01_001DAFE8, 4");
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
extern StreamState sound_stream_state;
extern s16 D_001A4DC0[];

extern s32 timer_tick_short(void *);
extern void frame_draw_callback_add(void *, s32);
extern void upgrade_screen_darken(void);
extern void upgrade_screen_flash(void);
extern void stream_voice_play_preloaded(void);
extern void mat3_identity(void *);
extern f32 angle_add(f32, f32);
extern void view_projection_setup(void);
extern void upgrade_model_place_004C99F8(void *);
extern void upgrade_charge_particles_004C99F8(void *);
extern u8 *upgrade_model_swap(struct Moby *);
extern void weapon_model_state_set(u8 *, s32, s32);
extern void display_moby_hide(void);
extern void weapon_level_up(s32, s32);
extern void weapon_level_message(s32);
extern s32 hero_item_request(s32);

/* Runs the weapon upgrade sequence, one state per stage: fade out, fly the weapon in front of
   the camera, charge it, flash, swap in the upgraded model, hold, then restore play and announce
   the new weapon. */
void weapon_upgrade_update(void) {
    struct Moby *model;
    StreamState *stream;
    f32 t;

    switch (weapon_upgrade_state.state) {
    case 0:
        if (timer_tick_short(&weapon_upgrade_state.timer)) {
            if (upgrade_sound_started != 0) {
                stream = &sound_stream_state;
                if (!(stream->channels[1].state == 0 && stream->channels[2].state == 3 && stream->channels[2].track < 7000)) {
                    if (upgrade_sound_wait_count++ < 16) goto wait;
                }
            }
            stream = &sound_stream_state;
            if (stream->channels[1].state == 0 && stream->channels[2].state == 3 && stream->channels[2].track < 7000 && upgrade_sound_started != 0) {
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
            weapon_upgrade_state.flag0_e = 0;
            model = (struct Moby *)weapon_upgrade_state.moby;
            game_camera.rotation[0] = game_camera.rotation[1] = game_camera.rotation[2] = 0.0f;
            *(vu0_q *)(u8 *)&model->rotation = *(vu0_q *)game_camera.rotation;
            if (weapon_upgrade_state.flag35) {
                model->rotation.y = angle_add(model->rotation.y, -1.5707964f);
            }
            t = fast_sin(0.55501467f);
            camera_half_fov_tangent[0] = t / fast_cos(0.55501467f);
            view_projection_setup();
            model->mode_flags &= 0xFFBE;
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
            weapon_upgrade_state.unk_36 = 0x80;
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
            weapon_model_state_set(weapon_upgrade_state.moby, weapon_upgrade_state.item, (item_weapon_rows[weapon_upgrade_state.item] + weapon_table_l01)->level + 1);
        }
        break;
    }
    case 4:
        if (weapon_upgrade_state.moby) upgrade_model_place_004C99F8(weapon_upgrade_state.moby);
        frame_draw_callback_add(upgrade_screen_flash, 0);
        weapon_upgrade_state.unk_36 = (f32)weapon_upgrade_state.timer / 12.0f * 128.0f;
        if (timer_tick_short(&weapon_upgrade_state.timer)) {
            weapon_upgrade_state.unk_36 = 0;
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
            StreamState *s6;
            weapon_upgrade_state.flag0_d = weapon_upgrade_state.flag0_e = 1;
            weapon_upgrade_state.timer = 0;
            weapon_upgrade_state.step = 1.0f / ((upgrade_fade_frames * 5 + 2) / 6);
            D_001A4DC0[0] = ((upgrade_fade_frames + 5) * 5 + 2) / 6;
            display_moby_hide();
            weapon_upgrade_state.moby = 0;
            weapon_level_up(weapon_upgrade_state.item, 0);
            s6 = &sound_stream_state;
            if (s6->channels[1].state != 6 && s6->channels[1].state != 7) s6->channels[1].state = 5;
            if (s6->channels[2].state != 6 && s6->channels[2].state != 7) s6->channels[2].state = 5;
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
extern vu0_v4 camera_position[];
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
    extern void vec_scale(vu0_v4 *, vu0_v4 *, f32);
    extern f32 angle_add(f32, f32);
    extern void mat3_from_euler_vu0(vu0_v4 *, vu0_v4 *);
    extern void moby_update_bounds(void *);
    extern void upgrade_arcs_draw_004CA088();
    struct Moby *moby = model;
    vu0_v4 offset;
    vu0_v4 matrix[3];
    vu0_v4 temp;
    s32 is_extra_far = 0, is_large;
    if (moby->oclass == 0xC5A || moby->oclass == 0xA65) is_extra_far = 1;
    is_large = 0;
    if (moby->oclass == 0x879 || moby->oclass == 0xAF6 || moby->oclass == 0x907 || moby->oclass == 0xE7A || is_extra_far) is_large = 1;
    if (is_extra_far) vec_scale(&offset, &camera_forward, 2.5f);
    else if (is_large) vec_scale(&offset, &camera_forward, 2.0f);
    else vec_scale(&offset, &camera_forward, 3.0f);
    vec_add_ba(&moby->position, &camera_position[0], &offset);
    if (weapon_upgrade_uses_held_moby) moby->rotation.x = angle_add(moby->rotation.x, DEG_TO_RAD(2.0f));
    else moby->rotation.z = angle_add(moby->rotation.z, DEG_TO_RAD(2.0f));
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
typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ s32 slot;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 id;
    /* 0x14 */ u8 unk_14[0xF0 - 0x14];
} WaterTileFindWeaponTableRow;
typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ u8 *moby;
    /* 0x24 */ u8 pad24[0x50 - 0x24];
} Item;
typedef struct {
    /* 0x0000 */ u8 p[0x11E0];
    /* 0x11E0 */ Item items[7];
    /* 0x1410 */ u8 gap[0x2614 - 0x1410];
    /* 0x2614 */ s32 slots[7];
} H_004CA270;
extern s32 equipped_gun[] __attribute__((section(".sdata")));
extern void moby_remove(void *);
extern s32 gadget_is_ready(s32);
extern void gadget_prefetch(s32);
extern void disc_read_update(s32);
extern void gadget_select(s32);

/* Replaces the old weapon model with the upgraded one at the same place and returns it. For the
   given weapon table row it loads the gadget if needed and clears the hero's cached moby for its
   slot. */
u8 *upgrade_model_swap(struct Moby *old_model) {
    s32 row = weapon_upgrade_next_row;
    vu0_v4 pos, rot;
    struct Moby *model;

    *(vu0_q *)&pos = *(vu0_q *)&old_model->position;
    *(vu0_q *)&rot = *(vu0_q *)&old_model->rotation;
    if (row == 0xA7 || row == 0xC0 || row == 0xC1 || row == 0xC2 || row == 0xC3 || row == 0xC4 || row == 0xC5) {
        display_moby_hide();
    } else {
        WaterTileFindWeaponTableRow *r;
        moby_remove(old_model);
        r = &((WaterTileFindWeaponTableRow *)weapon_table_l01)[row];
        if (!gadget_is_ready(r->id)) {
            gadget_prefetch(r->id);
            disc_read_update(1);
        }
        gadget_select(r->id);
    }
    if ((u32)(row - 0x57) < 8) {
        model = display_moby_set_class(0x1ADA, 0, 0);
    } else {
        model = display_moby_set_class(((WaterTileFindWeaponTableRow *)weapon_table_l01)[row].id, -1, 0);
    }
    if (model) {
        s32 slot;
        H_004CA270 *h;
        Item *it;
        *(vu0_q *)&model->position = *(vu0_q *)&pos;
        *(vu0_q *)&model->rotation = *(vu0_q *)&rot;
        slot = ((WaterTileFindWeaponTableRow *)weapon_table_l01)[row].slot;
        h = (H_004CA270 *)&hero;
        equipped_gun[slot] = 0;
        it = &h->items[slot];
        it->moby = 0;
        h->slots[slot] = 0;
    }
    return (u8 *)model;
}
/* localdecomp:end func_L01_004CA270 */

/* localdecomp:start func_L01_004CA3F0 */

extern struct ScreenState screen_state;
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
    fx_screen_rect(0, screen_state.height, 0, screen_state.width, alpha << 24);
}
/* localdecomp:end func_L01_004CA3F0 */

/* localdecomp:start func_L01_004CA478 */
#include "vu0.h"
extern f32 upgrade_particle_scale;
__asm__(".extern D_L01_001DB028, 4");
extern u8 *sparkle_textures[];
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
/* Spawns the upgrade sequence's charging particles along a line in front of the camera, drawing
   closer to it as the timer runs out. */
void upgrade_charge_particles(void *model) {
    extern void vec_scale(vu0_v4 *, vu0_v4 *, f32);
    extern void vec3_lerp(vu0_v4 *, vu0_v4 *, vu0_v4 *, f32);
    vu0_v4 temp, far, near, pos;
    struct Particle *particle;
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
        particle->type = 255;
        type = *sparkle_textures[0];
        particle->draw_range = 64;
        particle->texture = type;
    }
    phase = (phase + 128) % 255;
    particle = particle_spawn_flame(&pos, zero_vector, 3, 0x804020, phase, 127, 127, scale, scale, 0.0f, 0);
    if (particle != 0) {
        u8 type;
        particle->type = 255;
        type = *sparkle_textures[0];
        particle->draw_range = 64;
        particle->texture = type;
    }
    scale *= 0.5f;
    particle = particle_spawn_flame(&pos, zero_vector, 3, 0xBFBFBF, phase, 127, 127, scale, scale, 0.0f, 0);
    if (particle != 0) {
        u8 type;
        particle->type = 255;
        type = *sparkle_textures[0];
        particle->draw_range = 64;
        particle->texture = type;
    }
    weapon_upgrade_state.flag34++;
}
/* localdecomp:end func_L01_004CA478 */

/* localdecomp:start func_L01_004CA6A8 */
extern s16 weapon_upgrade_flash_alpha;
/* Draws a white full-screen flash with the sequence's current fade value as alpha. */
void upgrade_screen_flash(void) {
    ((void (*)(s32, long))packet_set_gs_register)(66, ((long)weapon_upgrade_flash_alpha << 32) | 68);
    {
        s32 c = weapon_upgrade_flash_alpha << 24;
        ((void (*)(s32, s32, s32, s32, s32))fx_screen_rect)(0, ((struct ScreenState *)&screen_state)->height, 0, ((struct ScreenState *)&screen_state)->width, c | 0xFFFFFF);
    }
}
/* localdecomp:end func_L01_004CA6A8 */

/* localdecomp:start func_L01_004CA710 */
#include "vu0.h"

extern f32 D_L01_001DB02C, D_L01_001DB030, D_L01_001DB034, D_L01_001DB038;
__asm__(".extern D_L01_001DB02C, 4");
__asm__(".extern D_L01_001DB030, 4");
__asm__(".extern D_L01_001DB034, 4");
__asm__(".extern D_L01_001DB038, 4");
/* Draws six random lightning arcs between points in front of the camera; the colors swap from
   the sequence's state 3 on. */
void upgrade_arcs_draw(void) {
    extern void vec_scale(vu0_v4 *, vu0_v4 *, f32);
    extern void vec_random_direction_length(void *, f32, f32);
    extern s32 rand_int(s32, s32);
    extern void beam_effect_spawn(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
    vu0_v4 temp, start, end, offset;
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
    struct Moby *moby;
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
        if ((s8)moby->state >= 0) {
            if (moby->oclass == 0xDC1) {
                ((*(void (**)(void *))&moby->update))(moby);
                if (!(moby->mode_flags & 4)) moby_update_bounds(moby);
            } else if (moby->oclass == 0xCB2 || moby->oclass == 0xB02 ||
                       moby->oclass == 0x259 || moby->oclass == 0xA5C ||
                       moby->oclass == 0x1192) {
                moby_anim_advance(moby);
                moby_update_bounds(moby);
            }
        }
        moby = (u8 *)moby->next;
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
extern s32 moby_carry_pose(u8 *moby, s32 record, vu0_q *pos, u8 *facing, vu0_q *pos_out,
                             vu0_q *facing_out);

/*
 * Copies a position, or while the moving-collision record is set puts it through the hero moby's
 * move this frame (moby_carry_pose).
 */
void vec_copy_unless_flag(vu0_q *out, vu0_q *pos) {
    vu0_q facing_out;
    if (carry_platform != 0) {
        moby_carry_pose((u8 *)hero.body_moby, carry_platform, pos, zero_vector, out, &facing_out);
    } else {
        *out = *pos;
    }
}
/* localdecomp:end func_L01_004CAB30 */

/* localdecomp:start func_L01_004CAB80 */
__asm__(".extern D_L01_001DAFEC, 4");

/* Carries a position and facing with the recorded platform's motion this frame; copies them
   unchanged when no platform is recorded. */
void carry_pose_unless_flag(vu0_q *out, vu0_q *pos, vu0_q *facing_out, u8 *facing) {
    if (carry_platform != 0) {
        moby_carry_pose((u8 *)hero.body_moby, carry_platform, pos, facing, out, facing_out);
    } else {
        *out = *pos;
        *facing_out = *(vu0_q *)facing;
    }
}
/* localdecomp:end func_L01_004CAB80 */

/* localdecomp:start func_L01_004CABD8 */
__asm__(".extern D_L01_001DAFEC, 4");
extern s32 hero_moby[];

/* Adds the recorded platform's motion this frame to a position; copies it unchanged when no
   platform is recorded. */
void carry_position_by_delta(vu0_q *out, vu0_q *pos, s32 mode) {
    extern void moby_carry_delta(s32, s32, s32, vu0_q *);
    vu0_q delta;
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
extern vu0_v4 fps_aim_pos[];
/* Writes into out a vector of length scale from pos toward the hero's aim point, kept within
   angle of a hero direction; within 4 units of the aim point the cone is ten times narrower. */
void aim_bend_to_point(vu0_v4 *out, vu0_v4 *pos, f32 scale, f32 unused, f32 angle)
{
    extern f32 vec_length(vu0_v4 *);
    extern void vec_set_length(vu0_v4 *, vu0_v4 *, f32);
    extern f32 vec3_dot(vu0_v4 *, ShockBlasterUpdateView *);
    extern f32 fast_cos(f32);
    extern void vec3_cross(vu0_v4 *, vu0_v4 *, ShockBlasterUpdateView *);
    extern void vec_rotate_axis(vu0_v4 *, ShockBlasterUpdateView *, vu0_v4 *, f32);
    extern void vec_scale(vu0_v4 *, vu0_v4 *, f32);
    vu0_v4 axis;
    vu0_v4 *aim_point = fps_aim_pos;
    ShockBlasterUpdateView *facing;
    f32 dot;
    vec_sub_ab(out, aim_point, pos);
    if (vec_length(out) < 4.0f) {
        angle *= 0.1f;
        vec_set_length(out, out, 1.0f);
        facing = (ShockBlasterUpdateView *)((u8 *)aim_point - 0xF60);
        dot = vec3_dot(out, facing);
        if (dot < fast_cos(angle)) goto rotate;
        vec_scale(out, out, scale);
    } else {
        vec_set_length(out, out, 1.0f);
        facing = (ShockBlasterUpdateView *)((u8 *)aim_point - 0xF60);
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

extern f32 vec_distance_squared(void *, void *);

/* Marks and collects the listed mobys nearest to the point at `hero_position`, up to the list's
   chosen-count limit. */
void nearest_mobys_pick(MobyList *list) {
    f32 d[64];
    int seen;
    int i;

    if (list->unk_224 == 0) {
        return;
    }
    seen = 0;
    for (i = 0; i < 64; i++) {
        if (list->a[i] != 0) {
            list->b[i] = 0;
            seen++;
            d[i] = vec_distance_squared(hero_position, (u8 *)list->a[i] + 16);
        }
        if (seen == list->unk_220) {
            break;
        }
    }
    for (i = 0; i < list->unk_228 && i < list->unk_220; i++) {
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
extern struct Moby *moby_array;
extern u8 *moby_list_last;
extern u8 *class_135f_mobys;

/* Collects up to 16 mobys of class 0x135F into the table at `class_135f_mobys`, zeroing the unused
   entries. */
void collect_class135_f_objects(void)
{
    struct Moby *moby = moby_array;
    int count = 0;

    while ((u32)moby <= (u32)moby_list_last) {
        if (moby->oclass == 0x135F) {
            ((u8 **)&class_135f_mobys)[count++] = (u8 *)moby;
            if (count >= 16)
                break;
        }
        moby++;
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
s32 target_mark_draw(vu0_v4 *out, struct Moby *moby, s32 joint) {
    extern void moby_point_position(void *, s32, void *);
    extern struct DamageRecord *moby_damage_record(struct Moby *moby);
    extern void vec_scale(vu0_v4 *, vu0_v4 *, f32);
    struct DamageRecord *damage_record;
    if (moby != 0) {
        if (joint != 0) {
            moby_point_position(moby, joint, out);
            return 1;
        }
        *(vu0_q *)out = *(vu0_q *)&moby->position;
        damage_record = moby_damage_record(moby);
        if (damage_record != 0) {
            vec_scale(out, &moby->matrix[2], damage_record->aim_height);
            vec_add_ab(out, out, &moby->position);
            if (moby->oclass == 0x1AB8) {
                moby_point_position(moby, 4, out);
            }
            if (moby->oclass == 0x1C08) {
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

/*
 * Fades in over 20 counts (5 alpha a count) and pulses between green and white, the phase moving
 * deg_per_s; solid red while the free-look target's weight is above the threshold.
 */
u32 crosshair_colour(f32 threshold, f32 deg_per_s) {
    u32 alpha;
    u32 colour;
    (*(HeroCrosshairView *)&(*(struct Hero *)&hero)).crosshair_fade++;
    if ((*(HeroCrosshairView *)&(*(struct Hero *)&hero)).crosshair_fade > 20) {
        (*(HeroCrosshairView *)&(*(struct Hero *)&hero)).crosshair_fade = 20;
    }
    /* degrees a second to radians a frame */
    (*(HeroCrosshairView *)&(*(struct Hero *)&hero)).reticle_pulse =
        angle_add((*(HeroCrosshairView *)&(*(struct Hero *)&hero)).reticle_pulse, deg_per_s * 0.0174532924f * 0.0200000014f);
    alpha = ((*(HeroCrosshairView *)&(*(struct Hero *)&hero)).crosshair_fade * 5) << 24;
    /* green (0x0F, 0xFF, 0x00) to white, by 0.5 + 0.5 sin */
    colour = colour_lerp(alpha | 0xFF0F, alpha | 0xFFFFFF,
                           fast_sin((*(HeroCrosshairView *)&(*(struct Hero *)&hero)).reticle_pulse) * 0.5f + 0.5f);
    if (threshold < hero.look_cam_weight) {
        colour = 0x600000FF; /* red */
    }
    return colour;
}
/* localdecomp:end func_L01_004CB1F0 */

/* localdecomp:start func_L01_004CB2D8 */
__asm__(".extern D_L01_001DB03C, 4");
extern s32 ground_carry_end_frame;
extern u8 *hero_ground_moby[];

/* While the ground-carry window lasts, records the moby under the hero as the carrying platform
   and returns its class id (1 on level ground); afterwards clears it and returns 0. */
s32 hero_ground_carry_check(void) {
    struct Moby *ground_moby;

    if (ground_carry_end_frame >= frame_counter) {
        ground_moby = hero_ground_moby[0];
        carry_platform = (s32)ground_moby;
        if (ground_moby != 0) {
            return ground_moby->oclass;
        }
        return 1;
    }
    carry_platform = 0;
    return 0;
}
/* localdecomp:end func_L01_004CB2D8 */

LINKER_REMNANT("asm/levels", func_L01_004CB318);

/* localdecomp:start func_L01_004CB320 */
/* Restores collision on the four listed mobys from their class data. */
void moby_list_coll_on(void) {
    s32 *slot = holo_shield_slots;
    s32 i;
    for (i = 3; i >= 0; i--, slot++) {
        struct Moby *moby = (struct Moby *)*slot;
        if (moby) {
            moby->collision = moby->pclass->collision;
        }
    }
}
/* localdecomp:end func_L01_004CB320 */

/* localdecomp:start func_L01_004CB358 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x98];
    /* 0x98 */ s32 unk_98;
} HoloShieldSlotsData;

/* Turns collision off on the four listed mobys. */
void moby_list_coll_off(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (holo_shield_slots[i] != 0) {
            ((HoloShieldSlotsData *)holo_shield_slots[i])->unk_98 = 0;
        }
    }
}
/* localdecomp:end func_L01_004CB358 */

/* localdecomp:start func_L01_004CB388 */
/*
 * Sets the value of a weapon model according to which weapon it is and its level; probably selects
 * which upgrade parts show.
 */
void weapon_model_state_set(u8 *model, s32 item, s32 level) {
    switch (item) {
    case 39:
        if (level >= 2) *(s16 *)&((struct Moby *)model)->bangles = 3;
        else if (level == 1) *(s16 *)&((struct Moby *)model)->bangles = 2;
        break;
    case 47:
        if (level >= 2) *(s16 *)&((struct Moby *)model)->bangles = 3;
        else if (level == 1) *(s16 *)&((struct Moby *)model)->bangles = level;
        break;
    case 55:
        if (level >= 3) *(s16 *)&((struct Moby *)model)->bangles = 7;
        if (level == 2) *(s16 *)&((struct Moby *)model)->bangles = 3;
        else if (level == 1) *(s16 *)&((struct Moby *)model)->bangles = 2;
        break;
    case 63: case 71: case 119:
        if (level == 2) *(s16 *)&((struct Moby *)model)->bangles = 3;
        else if (level == 1) *(s16 *)&((struct Moby *)model)->bangles = level;
        else if (level >= 3) *(s16 *)&((struct Moby *)model)->bangles = 7;
        break;
    case 79: case 95: case 143:
        if (level >= 3) *(s16 *)&((struct Moby *)model)->bangles = 7;
        if (level == 2) *(s16 *)&((struct Moby *)model)->bangles = 3;
        else if (level == 1) *(s16 *)&((struct Moby *)model)->bangles = level;
        break;
    case 87:
        if (level >= 4) *(s16 *)&((struct Moby *)model)->bangles = 5;
        if ((u32)(level - 1) < 3) *(s16 *)&((struct Moby *)model)->bangles = 9;
        else if (level == 0) *(s16 *)&((struct Moby *)model)->bangles = 1;
        break;
    case 103: case 127:
        if (level >= 2) *(s16 *)&((struct Moby *)model)->bangles = 3;
        else if (level == 1) *(s16 *)&((struct Moby *)model)->bangles = 2;
        break;
    case 111:
        if (level == 1) *(s16 *)&((struct Moby *)model)->bangles = level;
        else if (level == 2) *(s16 *)&((struct Moby *)model)->bangles = 3;
        else if (level >= 3) *(s16 *)&((struct Moby *)model)->bangles = 7;
        break;
    case 151:
        if (level >= 3) *(s16 *)&((struct Moby *)model)->bangles = 7;
        if (level == 2) *(s16 *)&((struct Moby *)model)->bangles = 6;
        else if (level == 1) *(s16 *)&((struct Moby *)model)->bangles = 4;
        break;
    case 135:
        if (level == 2) *(s16 *)&((struct Moby *)model)->bangles = 3;
        else if (level == 1) *(s16 *)&((struct Moby *)model)->bangles = level;
        else if (level >= 3) *(s16 *)&((struct Moby *)model)->bangles = 25;
        break;
    }
}
/* localdecomp:end func_L01_004CB388 */

/* localdecomp:start func_L01_004CB540 */
extern u8 D_L01_001DB084_004CB540;
/* Sets the byte flag D_L01_001DB084; the HUD panel draw raises it around the quick select ring. */
void quick_select_ring_shown_set(u8 value) { D_L01_001DB084_004CB540 = value; }
/* localdecomp:end func_L01_004CB540 */

/* localdecomp:start func_L01_004CB548 */
extern u8 D_L01_001DB084_004CB548;

/* Returns the byte flag D_L01_001DB084. */
u8 quick_select_ring_shown_get(void) {
    return D_L01_001DB084_004CB548;
}
/* localdecomp:end func_L01_004CB548 */
