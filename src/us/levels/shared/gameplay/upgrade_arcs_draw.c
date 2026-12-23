#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004CA710 (src/levels/shared/L01_004C6618.c): frame counts not scaled by 5/6 */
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
} NitroArcHero;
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
#include "vu0.h"
typedef int Q_004C70A8 __attribute__((mode(TI)));
typedef struct {
    Vec4_004C4AD8 v[4];
    u32 color[4];
    f32 uv[4][2];
    unsigned long zero, texture, tag, prim;
} LandingMarkerQuad;
#include "vu0.h"
typedef struct { u8 pad[0x368]; s16 state; u8 gap[0x25C0-0x36A]; u8 *camera; s32 mode; u8 gap2[0x25ED-0x25C8]; u8 disabled; } NitroAimHero;
#include "vu0.h"
typedef struct {
    u8 pad0[0x18];
    s32 hit;
    s32 count;
    Vec4_004C4AD8 position;
    u8 pad30[0x10];
    Vec4_004C4AD8 normal;
} Hit_004C7A18;
#include "vu0.h"
extern void fe_func_0038CE20(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
#include "vu0.h"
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
#include "vu0.h"
extern void fe_func_0038CE20(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
typedef struct { u8 pad[0x400]; s32 count; } Table_004C88C8;
typedef struct { u8 pad[0xD4]; u8 state; } State_004C88C8;
#include "vu0.h"
#include "vu0.h"
typedef struct { u8 pad[0x164]; u8 *color; } Info_004C9030;
typedef int Q_004C9500 __attribute__((mode(TI)));
typedef struct { u8 p0[0x24]; s32 f24; u8 p28[0x44]; s32 f6C; u8 p70[0x24]; s32 f94; } S_004C9500;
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
#include "vu0.h"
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
extern Ctl_004C99F8 weapon_upgrade_state_us __attribute__((section(".sdata")));
#include "vu0.h"
typedef struct {
    u8 pad0[0x10];
    Vec4_004C4AD8 position;
    u8 pad20[0x8A];
    s16 class_id;
    u8 padAC[0x44];
    Vec4_004C4AD8 rotation;
} UpgradeModelMoby;
extern Vec4_004C4AD8 D_L01_001E2A40_004C6AD8[];
typedef int Q_004CA270 __attribute__((mode(TI)));
typedef struct { u8 pad[8]; s32 slot; u8 pC[4]; s32 id; u8 p14[0xF0 - 0x14]; } WeaponTableRow;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_004CA270;
typedef struct { u8 pad[0x20]; u8 *moby; u8 pad24[0x50 - 0x24]; } Item_004CA270;
typedef struct { u8 p[0x11E0]; Item_004CA270 items[7]; u8 gap[0x2614 - 0x1410]; s32 slots[7]; } H_004CA270;
#include "vu0.h"
extern Vec4_004C4AD8 D_L01_001E2A40_004C6AD8[];

/* localdecomp:start func_L01_004C6AD8 */
#include "vu0.h"
extern Vec4_004C4AD8 D_L01_001E2A40_004C6AD8[];

extern f32 D_L01_001DB06C, D_L01_001DB070, D_L01_001DB074, D_L01_001DB078;
__asm__(".extern D_L01_001DB06C, 4");
__asm__(".extern D_L01_001DB070, 4");
__asm__(".extern D_L01_001DB074, 4");
__asm__(".extern D_L01_001DB078, 4");
void upgrade_arcs_draw_us(void) {
    extern void fe_func_0038CE20(Vec4_004C4AD8 *, Vec4_004C4AD8 *, f32);
    extern void vec_random_direction_length(void *, f32, f32);
    extern s32 fe_func_00382498(s32, s32);
    extern void beam_effect_spawn(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
    Vec4_004C4AD8 temp, start, end, offset;
    s32 i;
    i=5; do {
        fe_func_0038CE20(&temp, &D_L01_001E2A40_004C6AD8[2], 9.0f);
        vec_add_ba(&start, &D_L01_001E2A40_004C6AD8[0], &temp);
        vec_random_direction_length(&end, 0.1f, 3.0f);
        fe_func_0038CE20(&temp, &D_L01_001E2A40_004C6AD8[2], 3.0f);
        vec_add_ba(&offset, &D_L01_001E2A40_004C6AD8[0], &temp);
        vec_add_ab(&end, &offset, &end);
        if (weapon_upgrade_state_us.state>=3) {
            beam_effect_spawn(&start,&end,fe_func_00382498(8,12),D_L01_001DB06C,D_L01_001DB070,D_L01_001DB074,D_L01_001DB078,0x808080,0x808080,0xFF105F,0x1010FF,0x1010FF);
        } else {
            beam_effect_spawn(&start,&end,fe_func_00382498(8,12),D_L01_001DB06C,D_L01_001DB070,D_L01_001DB074,D_L01_001DB078,0x808080,0x808080,0x5F10FF,0xFF1010,0xFF1010);
        }
    } while (--i >= 0);
}
/* localdecomp:end func_L01_004C6AD8 */
