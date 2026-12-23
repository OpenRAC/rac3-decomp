#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004C99F8 (src/levels/shared/L01_004C6618.c): 16 -> 19, 10 -> 12, 2 -> 3 frames, frame counts not scaled by 5/6; case 1 stores the timer after the state */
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
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038D098(f32);
typedef struct { u8 pad[0x400]; s32 count; } Table_004C88C8;
typedef struct { u8 pad[0xD4]; u8 state; } State_004C88C8;
extern Ent_004C4F88 weapon_table_l01_us[];
extern void fe_func_00382810(s32, s32, s32, f32, f32, f32, f32);
extern void zoom_scaled_distances_set(s32);
#include "vu0.h"
#include "vu0.h"
typedef struct { u8 pad[0x164]; u8 *color; } Info_004C9030;
extern s32 fe_func_003A0EC0(s32, s32, s32, s32, u8 *);
typedef int Q_004C9500 __attribute__((mode(TI)));
typedef struct { u8 p0[0x24]; s32 f24; u8 p28[0x44]; s32 f6C; u8 p70[0x24]; s32 f94; } S_004C9500;
extern s32 upgrade_fade_frames_us;
extern s32 D_L01_001DB028_004C5E38;
extern s32 D_L01_001DB024_004C5E38;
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
extern u8 item_weapon_rows_us[];
extern Ent_004C4F88 weapon_table_l01_us[];
#include "vu0.h"

/* localdecomp:start func_L01_004C5E38 */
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
extern s32 D_L01_001DB024_004C5E38;
__asm__(".extern D_L01_001DB024_004C5E38, 4");
extern s32 D_L01_001DB028_004C5E38;
__asm__(".extern D_L01_001DB028_004C5E38, 4");
extern s32 upgrade_fade_frames_us;
__asm__(".extern D_L01_001DB044, 4");
extern s32 upgrade_fly_in_frames_us;
__asm__(".extern D_L01_001DB048, 4");
extern s32 upgrade_charge_frames_us;
__asm__(".extern D_L01_001DB04C, 4");
extern s32 upgrade_hold_frames_us;
__asm__(".extern D_L01_001DB050, 4");
extern s32 D_L01_001D7B88;
__asm__(".extern D_L01_001D7B88, 4");
extern UpgradeCameraPose game_camera_us;
extern f32 camera_half_fov_tangent_us[];
extern Stream_004C99F8 sound_stream_state_us;
extern u8 item_weapon_rows_us[];
extern s16 D_001A4DC0[];
extern Ent_004C4F88 weapon_table_l01_us[];

extern s32 fe_func_0038CB00(void *);
extern void frame_draw_callback_add(void *, s32);
extern void upgrade_screen_darken(void);
extern void upgrade_screen_flash(void);
extern void fe_func_003A1798(void);
extern void fe_func_0038D278(void *);
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038D098(f32);
extern void fe_func_003873C0(void);
extern void func_L01_004CA088_004C99F8(void *);
extern void func_L01_004CA478_004C99F8(void *);
extern u8 *upgrade_model_swap(u8 *);
extern void weapon_model_state_set(u8 *, s32, s32);
extern void display_moby_hide(void);
extern void weapon_level_up(s32, s32);
extern void weapon_level_message(s32);
extern s32 hero_item_request(s32);
extern s32 fe_func_003A0EC0(s32, s32, s32, s32, u8 *);
extern void fe_func_00382810(s32, s32, s32, f32, f32, f32, f32);
extern void zoom_scaled_distances_set(s32);

void weapon_upgrade_update_us(void) {
    Moby_004C99F8 *m;
    Stream_004C99F8 *s;
    f32 t;

    switch (weapon_upgrade_state_us.state) {
    case 0:
        if (fe_func_0038CB00(&weapon_upgrade_state_us.timer)) {
            if (D_L01_001DB024_004C5E38 != 0) {
                s = &sound_stream_state_us;
                if (!(s->mode0 == 0 && s->mode1 == 3 && s->position < 7000)) {
                    if (D_L01_001DB028_004C5E38++ < 19) goto wait;
                }
            }
            s = &sound_stream_state_us;
            if (s->mode0 == 0 && s->mode1 == 3 && s->position < 7000 && D_L01_001DB024_004C5E38 != 0) {
                fe_func_003A1798();
                D_L01_001DB024_004C5E38 = 0;
            }
            D_L01_001DB028_004C5E38 = 0;
            game_camera_us.position[0] = 25.0f;
            game_camera_us.position[1] = 25.0f;
            game_camera_us.position[2] = 900.0f;
            fe_func_0038D278(game_camera_us.forward);
            weapon_upgrade_state_us.state = 1;
            weapon_upgrade_state_us.timer = upgrade_fly_in_frames_us;
            weapon_upgrade_state_us.flag0E = 0;
            m = (Moby_004C99F8 *)weapon_upgrade_state_us.moby;
            game_camera_us.rotation[0] = game_camera_us.rotation[1] = game_camera_us.rotation[2] = 0.0f;
            *(Q_004C99F8 *)m->rot = *(Q_004C99F8 *)game_camera_us.rotation;
            if (weapon_upgrade_state_us.flag35) {
                m->rot[1] = fe_func_0038DAB8(m->rot[1], -1.5707964f);
            }
            t = fe_func_0038D0B0(0.55501467f);
            camera_half_fov_tangent_us[0] = t / fe_func_0038D098(0.55501467f);
            fe_func_003873C0();
            m->x34 &= 0xFFBE;
            break;
        }
    wait:
        frame_draw_callback_add(upgrade_screen_darken, 0);
        break;
    case 1:
        func_L01_004CA088_004C99F8(weapon_upgrade_state_us.moby);
        if (fe_func_0038CB00(&weapon_upgrade_state_us.timer)) {
            weapon_upgrade_state_us.state = 2;
            weapon_upgrade_state_us.timer = upgrade_charge_frames_us;
            weapon_upgrade_state_us.flag34 = 0;
            weapon_upgrade_state_us.step = 1.0f / weapon_upgrade_state_us.timer;
        }
        break;
    case 2: {
        u8 *m2 = weapon_upgrade_state_us.moby;
        func_L01_004CA088_004C99F8(m2);
        func_L01_004CA478_004C99F8(m2);
        if (fe_func_0038CB00(&weapon_upgrade_state_us.timer)) {
            weapon_upgrade_state_us.timer = 2;
            weapon_upgrade_state_us.state = 3;
            weapon_upgrade_state_us.fade = 0x80;
            frame_draw_callback_add(upgrade_screen_flash, 0);
        }
        break;
    }
    case 3: {
        u8 *m3 = weapon_upgrade_state_us.moby;
        frame_draw_callback_add(upgrade_screen_flash, 0);
        if (fe_func_0038CB00(&weapon_upgrade_state_us.timer)) {
            weapon_upgrade_state_us.timer = 12;
            weapon_upgrade_state_us.state = 4;
            weapon_upgrade_state_us.moby = upgrade_model_swap(m3);
            weapon_model_state_set(weapon_upgrade_state_us.moby, weapon_upgrade_state_us.item, (item_weapon_rows_us[weapon_upgrade_state_us.item] + weapon_table_l01_us)->b + 1);
        }
        break;
    }
    case 4:
        if (weapon_upgrade_state_us.moby) func_L01_004CA088_004C99F8(weapon_upgrade_state_us.moby);
        frame_draw_callback_add(upgrade_screen_flash, 0);
        weapon_upgrade_state_us.fade = (f32)weapon_upgrade_state_us.timer / 12.0f * 128.0f;
        if (fe_func_0038CB00(&weapon_upgrade_state_us.timer)) {
            weapon_upgrade_state_us.fade = 0;
            weapon_upgrade_state_us.state = 5;
            weapon_upgrade_state_us.timer = upgrade_hold_frames_us;
        }
        break;
    case 5:
        if (weapon_upgrade_state_us.moby) func_L01_004CA088_004C99F8(weapon_upgrade_state_us.moby);
        if (fe_func_0038CB00(&weapon_upgrade_state_us.timer)) {
            weapon_upgrade_state_us.timer = 3;
            weapon_upgrade_state_us.state = 6;
        }
        break;
    case 6:
        if (weapon_upgrade_state_us.moby) func_L01_004CA088_004C99F8(weapon_upgrade_state_us.moby);
        frame_draw_callback_add(upgrade_screen_darken, 0);
        if (fe_func_0038CB00(&weapon_upgrade_state_us.timer)) {
            Stream_004C99F8 *s6;
            weapon_upgrade_state_us.timer = 0;
            weapon_upgrade_state_us.step = 1.0f / (upgrade_fade_frames_us);
            D_001A4DC0[0] = (upgrade_fade_frames_us + 5);
            weapon_upgrade_state_us.flag0D = weapon_upgrade_state_us.flag0E = 1;
            display_moby_hide();
            weapon_upgrade_state_us.moby = 0;
            weapon_level_up(weapon_upgrade_state_us.item, 0);
            s6 = &sound_stream_state_us;
            if (s6->mode0 != 6 && s6->mode0 != 7) s6->mode0 = 5;
            if (s6->mode1 != 6 && s6->mode1 != 7) s6->mode1 = 5;
            weapon_level_message(weapon_upgrade_state_us.item);
            hero_item_request(weapon_upgrade_state_us.item);
            weapon_upgrade_state_us.state = 7;
        }
        break;
    case 7:
        if (weapon_upgrade_state_us.timer++ >= upgrade_fade_frames_us) {
            fe_func_003A0EC0(0, 2, 0, 0, 0);
            fe_func_00382810(0, 0, 3, 1.11002934f, 0.00499999989f, 0.200000003f, 0.0f);
            D_L01_001D7B88 = 0xE0;
            zoom_scaled_distances_set(1);
        } else {
            frame_draw_callback_add(upgrade_screen_darken, 0);
        }
        break;
    }
}
/* localdecomp:end func_L01_004C5E38 */
