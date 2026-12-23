#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0030C1B8 (src/levels/shared/L01_003068B8.c). */
#include "common.h"
#include "vu0.h"

typedef int s128_003068B8 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x20];
    s128_003068B8 flame_pos[2];
    u8 pad40[0x4F0 - 0x40];
    f32 u_speed[4];
    f32 u[4];
    f32 strength;
    s32 active;
    s32 phase;
    f32 rate;
    s32 hold;
    u8 pad524[0x530 - 0x524];
} LavaPool;
extern LavaPool *nanotech_glow_blend_c;
extern void vec_copy_unless_flag(void *out, void *pos);
extern f32 func_L01_004482A0(f32 *value, f32 target, f32 *rate, f32 gain, f32 damping, f32 cap);
extern s32 fe_func_0038CAD0(void *timer);
typedef struct {
    f32 m[4][4];
    s32 c40, c44, c48, c4C;
    s32 x50, x54, x58;
    f32 x5C, x60;
    s32 x64;
    f32 x68, x6C;
    long x70, x78, x80, x88;
    f32 r[4][4];
    f32 rot[4];
} FxQuadPacket;
extern void func_L01_00305C50(FxQuadPacket *);
extern long fe_func_00389598(s32);
extern f32 fe_func_0038D160(f32, f32);
extern f32 fe_func_0038CED8(f32 *);
extern void fe_func_0038D328(f32 *, f32 *);
extern void fe_func_0038CE20(f32 *, f32 *, f32);
extern void fe_func_003D2DA0(FxQuadPacket *, f32 *, s32);
#include "vu0.h"
typedef int s128_003071C8 __attribute__((mode(TI)));
typedef struct {
    f32 x0[3];
    f32 xC[3];
    f32 x18[3];
    f32 x24[3];
    f32 x30[3];
    f32 x3C[3];
    u8 pad48[0x50 - 0x48];
    s128_003071C8 x50;
    s128_003071C8 x60;
    u8 pad70[0x80 - 0x70];
} StormArcWobble;
typedef struct {
    u8 pad0[0x50];
    f32 x50;
    u8 pad54[0xF0 - 0x54];
} PlasmaGunWeaponRow;
typedef struct {
    f32 x0;
    s32 x4;
    s32 x8;
    f32 xC;
    f32 x10;
    u8 pad14[0x20 - 0x14];
    u8 x20[0x10];
    f32 x30;
    u8 pad34[0x3C - 0x34];
    f32 x3C;
} PlasmaStormGunVars;
typedef struct {
    u8 pad0[0x6F0];
    u8 x6F0[0x10];
    u8 pad700[0xBD8 - 0x700];
    s32 xBD8;
    u8 padBDC[0x1210 - 0xBDC];
    s32 x1210;
    u8 pad1214[0x1220 - 0x1214];
    s32 x1220;
    u8 pad1224[0x1430 - 0x1224];
    s32 x1430;
    u8 pad1434[0x16B0 - 0x1434];
    s32 x16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 x16D4;
    s32 x16D8;
    u8 pad16DC[0x25C4 - 0x16DC];
    s32 x25C4;
    u8 pad25C8[0x25ED - 0x25C8];
    u8 x25ED;
    u8 pad25EE[0x2874 - 0x25EE];
    s16 x2874;
    u8 pad2876[0x28BC - 0x2876];
    s32 x28BC;
} PlasmaStormHeroView;
extern PlasmaStormHeroView D_001A4BE0_003071C8;
extern u8 *hero_pad_us;
extern u8 plasma_coil_weapon_row_us __attribute__((section(".data")));
typedef struct {
    s32 x0;
    u8 pad4[0x1C - 0x4];
    f32 x1C;
} PlasmaStormAimState;
extern PlasmaStormAimState D_L01_001E1700_003071C8 __attribute__((section(".sdata")));
extern StormArcWobble D_L01_0026FB30_003071C8[];
extern PlasmaGunWeaponRow D_L01_002C5600_003071C8[];
extern u8 D_L01_001E29E0_003071C8[];
extern s32 D_L01_001DC5E8_003071C8;
extern f32 D_L01_001DC5EC_003071C8;
extern f32 D_L01_001DC5F0_003071C8;
extern f32 D_L01_001DC5F4_003071C8;
extern f32 D_L01_001DC5F8_003071C8;
extern f32 D_L01_001DC5FC_003071C8;
extern s32 D_L01_001DC600_003071C8;
extern u8 *D_L01_001DC604_003071C8;
extern s32 D_L01_001DC608_003071C8;
extern s32 fe_func_0038CAD0(void *timer);
extern void fe_func_003C3A10(void *, s32, s32, s32);
extern void func_L01_0043A430_003071C8(void *, s32, void *);
extern s32 func_L01_004572B0_003071C8(void *, s32, void *);
extern char *func_L01_00457480_003071C8(s32, s32);
extern f32 func_L01_00443A18_003071C8(f32, f32);
extern f32 fe_func_003824E0(f32, f32);
extern void func_L01_005003D0_003071C8(s32, s32);
extern u32 func_L01_004CB1F0_003071C8(f32, f32);
extern void func_L01_003F6F20_003071C8(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_L01_0040E050_003071C8(void *);
extern s32 func_L01_0030A130_003071C8(void);
extern s32 func_L01_005118D0_003071C8(s32, s32);
extern s32 fe_func_003A52A0(s32, s32, void *);
extern void fe_func_003C2F58(void *, s32, void *);
extern void func_L01_00457588_003071C8(s32, vu0_v4 *, vu0_v4 *, f32);
extern u8 *func_L01_00309B80_003071C8(u8 *gun, s32 level, s128_003071C8 *pos, s128_003071C8 *velocity);
extern void func_L01_00404A10_003071C8(void *, void *);
extern void func_L01_00307858_003071C8(void);
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
extern f32 D_L01_001DC60C;
extern f32 lava_smoke_blend_modes;
extern f32 D_L01_001DC5F4;
extern f32 D_L01_002A7EA0[];
extern u8 D_L01_0026FB30[];
extern vu0_v4 D_L01_001E1710 __attribute__((section(".sdata")));
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
extern void fe_func_003CA4A0(void *, s32, void *, void *);
extern void fe_func_003C2F58(void *, s32, void *);
extern void fe_func_003A9440(int, long);
extern s32 func_0013D3E0(void);
void func_L01_003083E8(s32 a0, f32 *e, s32 n);
void func_L01_00308508(s32 owner, vu0_v4 *start, vu0_v4 *end, u8 *controls);
void func_L01_003086D0(u8 *object, vu0_v4 *origin, vu0_v4 *out, f32 radius);
void func_L01_00308848(s32 unused, s32 target, u32 color, s32 n, f32 scale);
void func_L01_00308DE0(u8 *obj, s32 idx, f32 *out, f32 *off);
void func_L01_00308E88(vu0_v4 *position, s32 count, f32 scale);
extern void fe_func_0038CE20(f32 *, f32 *, f32);
#include "vu0.h"
extern f32 fe_func_0038DAB8(f32, f32);
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
#include "vu0.h"
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_003824E0(f32, f32);
extern f32 fe_func_00382538(void);
extern void fe_func_003D9508(s32, s32, s32, s32, f32, f32, f32);
extern vu0_v4 D_L01_001E29C0;
typedef struct {
    f32 v[4][4];
    u8 pad40[0x10];
    f32 w[4][2];
    unsigned long d70;
    u8 pad78[8];
    unsigned long d80;
} RibbonQuad;
extern void fe_func_003CA4A0(void *, s32, void *, void *);
extern void fe_func_0038CE20(f32 *, f32 *, f32);
extern void fe_func_0038D000(void *, void *, void *);
#include "vu0.h"
extern vu0_v4 D_L01_001E29C0;
extern vu0_v4 hero_gravity_center;
extern s32 level_custom_gravity_us;
extern f32 D_L01_001DC614,lava_point_smoke_count,lava_stream_smoke_count,D_L01_001DC620,D_L01_001DC624,storm_gun_spark_size_max;
typedef int q128_003090E0 __attribute__((mode(TI)));
typedef struct {
    union {
        q128_003090E0 q;
        f32 f[4];
    } v;
    void *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 w20;
} Query_003090E0;
extern void fe_func_0038CFB8(void *, void *, f32);
extern void fe_func_003D4D00(void *, s32, void *, void *, f32);
extern u8 *hero_moby[];
#include "vu0.h"
extern u8 hero_us[];
extern vu0_q coll_hit_point_us_l01[];
typedef struct { u8 pad[0x25C0]; void *moby; } BlastShotHeroView;
typedef int s128_003094A0 __attribute__((mode(TI)));
typedef union {
    s128_003094A0 q;
    f32 f[4];
} CameraVolumeDirection;
typedef struct {
    f32 distance;
    f32 height;
    f32 look_height;
    f32 tilt;
    f32 fov;
    f32 drag;
    u8 look_blend;
    u8 look_blend2;
    s16 stick_lock;
    u8 priority;
    u8 in_use;
    u8 steer;
    u8 steer_idle;
    CameraVolumeDirection direction;
    s16 rest_timer;
    s16 rest_frames;
} CameraVolumeSlot;
typedef struct {
    s32 cuboid;
    f32 distance;
    f32 height;
    f32 look_height;
    f32 tilt;
    f32 fov;
    f32 drag;
    s16 stiff_look;
    s16 stick_lock;
    u8 priority;
    u8 in_use;
    u8 steer;
    u8 steer_idle;
    s16 rest_timer;
    s16 rest_frames;
    s32 inside;
    CameraVolumeSlot *slot;
    CameraVolumeDirection direction;
    s32 group;
} CameraVolumePvars;
extern u8 hero_position_us[];
extern s32 fe_func_00382380(void *, s32, s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern s32 func_L01_003F2A50(s32, s32);
extern void func_L01_003F2AF8(s32, s32);
extern void func_L01_003094A0(u8 *);
typedef struct { s32 a,b,c; } StormTargetFilter;
typedef struct { u8 pad0[0x6C]; f32 f6C; u8 pad70[0xF0-0x70]; } StormBallWeaponRow;
extern StormTargetFilter storm_ball_target_filter;
extern StormBallWeaponRow D_L01_002C5600_00309708[];
extern s32 D_L01_001DC630;
typedef int s128_00309B80 __attribute__((mode(TI)));
typedef struct {
    s128_00309B80 velocity;
    u8 pad10[0x10];
    s128_00309B80 start_velocity;
    u8 pad30[4];
    s32 fly_ticks;
    u8 pad38[8];
    s32 level;
    s32 gun_class;
    u8 pad48[4];
    f32 x4C;
    s32 x50;
    s32 x54;
    s32 x58;
    s32 light;
} StormBallVars;
extern s32 D_L01_001DC630;
extern u8 hero_us[];
extern u8 *fe_func_003C24B0(s32, s32);
extern f32 fe_func_0038CEA8(void *);
extern void func_L01_004CAC78(f32 speed, f32 range, f32 max_angle, void *out, void *from);
extern s32 func_L01_004C85C8(u8 *ball, s32 a1, f32 x, f32 y, f32 z);
extern s32 func_L01_00424CB0(void *pos, f32 radius, f32 x, f32 r, f32 g, f32 b);
extern f32 fe_func_00382538(void);
extern void fe_func_0038D308(void *matrix, void *rotation);
extern s32 level_custom_gravity_us;
extern u8 *D_L01_001EAA18[];
typedef struct { vu0_v4 other, position, normal; } StormCollisionContact;
extern StormCollisionContact D_L01_001EAA20_00309D28[1];
typedef struct { f32 r, g, b; s32 flags; vu0_v4 position; } StormBallLight;
extern StormBallLight D_L01_001F1B40[];
extern s32 D_L01_001DC630;
typedef struct {
    u8 pad0[140];
    s32 a;
    u8 pad1[16];
} StormArcOwnerView;
typedef struct {
    u8 pad0[160];
    s32 a;
    u8 pad1[12];
} StormBoltOwnerView;
extern StormArcOwnerView D_L01_0026FD30[30];
extern StormBoltOwnerView D_L01_00270FF0[16];
extern s32 D_L01_001DC630;
extern void fe_func_003D9508(s32, s32, s32, s32, f32, f32, f32);
extern void fe_func_003A9440(int, long);
extern int fe_func_00382498(int, int);
extern f32 fe_func_003824E0(f32, f32);
extern f32 fe_func_00382538(void);
extern void func_L01_0030AA38(void *);
extern void func_L01_0030B818(void *);
#include "vu0.h"
extern StormArcOwnerView D_L01_0026FD30[30];
typedef struct {
    vu0_v4 first, second, start, end;
    f32 phase[3], rate[3], scale[3];
    f32 phase2[3], rate2[3], scale2[3];
    s32 delay; u8 *owner, *target;
    s32 timer, duration, done;
} StormArc;
typedef struct { u8 pad[0x70]; f32 damage; u8 tail[0x7C]; } StormArcWeaponRow;
typedef struct { u8 pad[0x10]; u8 weapon; } StormWeaponSelection;
extern StormArcOwnerView D_L01_0026FD30[30];
extern StormArcWeaponRow D_L01_002C5600_0030A670[];
extern StormWeaponSelection D_001425C0_0030A670;
extern StormArcOwnerView D_L01_0026FD30[30];
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_00382538(void);
extern void fe_func_003D9508(s32, s32, s32, s32, f32, f32, f32);
typedef int Q_0030ABF8 __attribute__((mode(TI)));
#include "vu0.h"
typedef struct {
    vu0_v4 v[4];
    u32 color[4];
    f32 uv[4][2];
    long tag70, texture, tag80, tag88;
} StormArcRibbonPacket;
extern vu0_v4 D_L01_001E29C0;
#include "vu0.h"
typedef struct {
    vu0_v4 start;
    vu0_v4 end;
    u8 pad20[0x20];
    vu0_v4 direction;
    f32 angle[3];
    f32 rate[3];
    f32 size[3];
    f32 angle2[3];
    f32 rate2[3];
    f32 size2[3];
    s32 value98;
    s32 value9C;
    u8 *owner;
    u8 padA4[0xC];
} StormBoltSpawnView;
extern StormBoltOwnerView D_L01_00270FF0[16];
#include "vu0.h"
typedef struct {
    vu0_v4 a, b, start, end, rotation;
    f32 phase0[3], step0[3], size0[3];
    f32 phase1[3], step1[3], size1[3];
    s32 timer, pad9c;
    u8 *owner;
    u8 pada4[12];
} StormBolt;
extern StormBolt D_L01_00270FF0_0030B670[16];
extern void func_L01_0030B880(s32, void *);
#include "vu0.h"
extern void func_L01_0030ABF8(f32 *out, f32 *start, f32 *end, f32 *control0, f32 *control1, f32 t);
extern s32 fe_func_00382498(s32, s32);
extern void func_L01_0030B9C8(s32, s32, vu0_v4 *, s32);
typedef struct {
    vu0_v4 v[4];
    u32 color[4];
    f32 uv[4][2];
    long tag70, texture, tag80, tag88;
} StormBoltRibbonPacket;
extern vu0_v4 D_L01_001E29C0;


/* localdecomp:start func_L01_0030BF18 */
/* `coil_ball_update_us`: a Lava Gun projectile's update: flies, sticks to the first moby it hits
   (damage, burn) or a wall, then bursts and burns up to 3 targets around it. */
typedef struct { s32 a, b, c; } CoilTargetFilter;
typedef struct { s32 a, b; } CoilExcludedTargets;
typedef struct { u8 pad[0x6C]; f32 damage; u8 tail[0x80]; } CoilBallWeaponRow;
typedef struct { u8 pad[0x10]; u8 weapon; } Selection_0030C1B8;
extern u8 sound_slots_base_us[];
typedef struct { u8 pad[0x25C0]; u8 *target; } CoilBallHeroView;
extern CoilBallHeroView D_001A4BE0_0030C1B8;
typedef struct { u8 pad[0xD4]; s32 dD4; } CoilSoundSlotView;
extern CoilBallWeaponRow D_L01_002C5600_0030C1B8[];
extern Selection_0030C1B8 D_001425C0_0030C1B8;
extern u8 *ball_touched_mobys_us[];
extern const CoilTargetFilter coil_ball_target_filter_us;
extern s32 coil_ball_burst_sound_played_us;
__asm__(".extern D_L01_001DC68C, 4");

void coil_ball_update_us(u8 *obj) {
    extern s32 hero_ground_carry_check(void);
    extern void projectile_curve_update(s32, void *, s32);
    extern void func_L01_004AB048_0030C1B8(s32, s32);
    extern s32 fe_func_003D4D00_0030C1B8(void *, s32, void *, void *, f32);
    extern u8 *fe_func_00382348(void *);
    extern void moby_gravity_up(void *, void *, s32);
    extern void fe_func_0038CF68(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void damage_queue(void *, void *);
    extern void coil_ball_burst_us(void *, s32, s32);
    extern void func_L01_0031AC38(void *, s32, s32);
    extern s32 fe_func_003D3CB0(void *, void *, s32, void *, s32);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern s32 fe_func_0038CAD0(void *);
    extern u8 *gun_aim_target(void *, void *, f32, f32, f32, f32, void *, void *, s32, void *, f32, s32, void *, s32, s32, s32);
    extern void coil_ball_arcs_send_us(u8 *, u8 *, s32);
    extern s32 fe_func_003A52A0(s32, s32, void *);
    extern void coil_ball_remove(u8 *);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern void fe_func_003A4F28(s32);
    extern void coil_ball_arcs_update_us(u8 *);
    extern void coil_rays_update(u8 *);
    extern s32 entity_slot_is_held(s32, s32);
    extern void projectile_curve_release(s32);
    extern void fe_func_003C2880(void *);
    extern void draw_callback_add(void *, void *);
    extern void coil_ball_draw(u8 *);
    u8 *vars = *(u8 **)(obj + 0x68);
    vu0_v4 start;
    vu0_v4 delta;
    u8 *cand;
    s32 i, n, t, hit_wall;

    if (hero_ground_carry_check() != 0) {
        vec_copy_unless_flag(obj + 0x10, obj + 0x10);
    }
    switch (obj[0x20]) {
    case 0:
        obj[0x20] = 1;
        *(s32 *)(vars + 0x20) = -1;
        *(s32 *)(vars + 0x24) = -1;
    case 1: {
        *(vu0_q *)&start = *(vu0_q *)(obj + 0x10);
        projectile_curve_update(*(s32 *)(vars + 0x44), vars, 0);
        vec_add_ab(obj + 0x10, obj + 0x10, vars);
        if (*(s32 *)(vars + 0x20) != -1) {
            u8 *rec = sound_slots_base_us + (*(s32 *)(vars + 0x20) << 7);
            if (*(u8 **)(rec + 0xDC) == obj && rec[0xD0] != 0) {
                func_L01_004AB048_0030C1B8(*(s32 *)(vars + 0x20), *(s32 *)(vars + 0x24) + fe_func_00382498(-200, 200));
            }
        }
        n = fe_func_003D4D00_0030C1B8(obj + 0x10, 0, obj, 0, 0.45f);
        for (i = 0; i < n; i++) {
            u8 *info;
            cand = ball_touched_mobys_us[i];
            info = fe_func_00382348(cand);
            if (*(s16 *)(cand + 0xAA) == 0xC4A) continue;
            if (cand == D_001A4BE0_0030C1B8.target) continue;
            if (*(u16 *)(cand + 0x34) & 0x1000) {
                Query_003090E0 hit;
                if (info != 0) {
                    *(vu0_q *)(obj + 0x10) = *(vu0_q *)(cand + 0x10);
                    moby_gravity_up(cand, &delta, 1);
                    fe_func_0038CE20((f32 *)&delta, (f32 *)&delta, *(f32 *)(info + 0x10));
                    vec_add_ab(obj + 0x10, obj + 0x10, &delta);
                }
                *(u8 **)(vars + 0x38) = cand;
                *(s32 *)(vars + 0x10) = 15;
                obj[0x20] = 2;
                *(vu0_q *)&delta = *(vu0_q *)vars;
                qzero(vars);
                fe_func_0038CF68(&delta, &delta, 0.0333333351f);
                damage_info_fill(&hit, obj, 0x410000, ((CoilBallWeaponRow *)(D_001425C0_0030C1B8.weapon * sizeof(CoilBallWeaponRow) + (u32)D_L01_002C5600_0030C1B8))->damage,
                    &delta);
                hit.b18 = 1;
                hit.b19 = 3;
                hit.h1A = *(u16 *)(obj + 0xAA);
                damage_queue(cand, &hit);
                coil_ball_burst_us(obj + 0x10, 10, 1);
                func_L01_0031AC38(cand, 0x10, *(s32 *)(obj + 0xB8));
                break;
            }
        }
        if (*(u8 **)(vars + 0x38) == 0) {
            if (fe_func_003D3CB0(&start, obj + 0x10, 2, obj, 0) != 0) {
                hit_wall = 1;
            } else {
                hit_wall = coll_sphere_push(obj + 0x10, 2, obj, 0.1f) != 0;
            }
            if (hit_wall == 1) {
                *(vu0_q *)(obj + 0x10) = coll_hit_point_us_l01[0];
                fe_func_0038CE20((f32 *)&delta, (f32 *)&coll_hit_point_us_l01[2], 0.0009765625f);
                fe_func_0038CF68(&delta, &delta, 0.1f);
                vec_add_ba(obj + 0x10, &delta, obj + 0x10);
                *(s32 *)(vars + 0x10) = 15;
                obj[0x20] = 2;
                coil_ball_burst_us(obj + 0x10, 15, 0);
            }
        }
        if (fe_func_0038CAD0(vars + 0x10) != 0) {
            obj[0x20] = 4;
            *(s32 *)(vars + 0x10) = 0xA1;
        }
        break;
    }
    case 2:
        if (*(u8 **)(vars + 0x38) != 0) {
            u8 *info = fe_func_00382348(*(u8 **)(vars + 0x38));
            if (info != 0) {
                moby_gravity_up(*(u8 **)(vars + 0x38), &delta, 1);
                fe_func_0038CE20((f32 *)&delta, (f32 *)&delta, *(f32 *)(info + 0x10));
                vec_add_ab(obj + 0x10, &delta, *(u8 **)(vars + 0x38) + 0x10);
            }
        }
        if (fe_func_0038CAD0(vars + 0x10) != 0) {
            u8 *hits[4];
            obj[0x20] = 4;
            *(CoilTargetFilter *)&delta = coil_ball_target_filter_us;
            {
                CoilExcludedTargets excl = { *(s32 *)(vars + 0x38), 0 };
                s32 count;
                s32 k;
                gun_aim_target(obj + 0x10, obj + 0xC0, 6.2831855f, 6.2831855f, 10.0f, 0.0f,
                                  &count, hits, 3, &excl, 0.0f, 0, (CoilTargetFilter *)&delta, 1, -1, 0);
                for (i = 0; i < count; i++) {
                    for (k = 4; k >= 0; k--) {
                        coil_ball_arcs_send_us(obj, hits[i], 10);
                    }
                    fe_func_003A52A0(1, 0, obj);
                }
            }
        }
        break;
    case 3:
        break;
    case 4:
        if (*(u8 **)(vars + 0x38) != 0) {
            u8 *info;
            if (coil_ball_burst_sound_played_us == 0) {
                coil_ball_burst_sound_played_us = 1;
                fe_func_003A52A0(3, 0, obj);
            }
            info = fe_func_00382348(*(u8 **)(vars + 0x38));
            if (info != 0) {
                moby_gravity_up(*(u8 **)(vars + 0x38), &delta, 1);
                fe_func_0038CE20((f32 *)&delta, (f32 *)&delta, *(f32 *)(info + 0x10));
                vec_add_ab(obj + 0x10, &delta, *(u8 **)(vars + 0x38) + 0x10);
            }
        }
        if (*(s32 *)(vars + 0x1C) == 0) {
            coil_ball_remove(obj);
            if (*(u8 **)(vars + 0x38) == 0) {
                coil_ball_burst_us(obj + 0x10, 10, 1);
                fe_func_003A52A0(2, 0, obj);
            }
        }
        break;
    }

    if (obj[0x20] != 4) {
        if (sound_slot_active_for_moby(obj, *(s32 *)(vars + 0x20)) == 0) {
            *(s32 *)(vars + 0x20) = fe_func_003A52A0(0, 4, obj);
        }
        if (*(s32 *)(vars + 0x24) == -1) {
            *(s32 *)(vars + 0x24) = ((CoilSoundSlotView *)((*(s32 *)(vars + 0x20) << 7) + (u32)sound_slots_base_us))->dD4;
        }
    } else {
        t = *(s32 *)(vars + 0x20);
        if (t != -1) {
            u8 *rec = sound_slots_base_us + (t << 7);
            if (*(u8 **)(rec + 0xDC) == obj && rec[0xD0] != 0) {
                fe_func_003A4F28(t);
            }
            *(s32 *)(vars + 0x20) = -1;
        }
    }
    coil_ball_arcs_update_us(obj);
    coil_rays_update(obj);
    if (entity_slot_is_held(*(s32 *)(vars + 0x40), *(s32 *)(vars + 0x3C)) == 0) {
        projectile_curve_release(*(s32 *)(vars + 0x44));
        fe_func_003C2880(obj);
    } else {
        draw_callback_add(coil_ball_draw, obj);
    }
}
/* localdecomp:end func_L01_0030BF18 */
