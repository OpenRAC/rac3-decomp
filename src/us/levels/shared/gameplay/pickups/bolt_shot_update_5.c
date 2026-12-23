#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003CEE90 (src/levels/shared/L01_003CCB58.c). */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad21[16];
    u8 unk31;
    u8 pad32[2];
    u16 unk34;
} CutsceneHiddenMoby;
typedef struct Moby Moby;
typedef struct {
    char pad0[0x550];
    Moby *child;
} Vars;
struct Moby {
    char pad0[0x42];
    unsigned char anim;
    char pad43[0x48 - 0x43];
    float animSpeed;
    char pad4C[0x68 - 0x4C];
    Vars *vars;
};
typedef int u128_3C9E88 __attribute__((mode(TI)));
typedef struct { u8 pad[0x10]; u128_3C9E88 pos; u8 pad20[0xE0]; } GalacticRangerTargetMoby;
typedef struct { u8 pad[0x30]; u128_3C9E88 x30; u8 pad40[0x40]; } GalacticRangerTargetCuboid;
typedef struct { u8 pad[0x60]; s32 x60; s32 x64; } GalacticRangerThrowSettings;
typedef struct { u8 pad[0x47C]; s32 x47C; u8 pad480[0x10]; u8 x490; u8 x491; u8 pad492[0x4A0 - 0x492]; u128_3C9E88 x4A0; } GalacticRangerOrderVars;
typedef struct GalacticRangerOrderMoby GalacticRangerOrderMoby;
struct GalacticRangerOrderMoby { u8 pad[0x20]; u8 x20; u8 pad21[0x68 - 0x21]; void *x68; u8 pad6C[0xB8 - 0x6C]; GalacticRangerOrderMoby *xB8; u8 xBC; };
typedef struct ShotTargetMoby ShotTargetMoby;
typedef struct {
    u8 pad0[0xB0];
    u8 bB0[0xC4 - 0xB0];
    ShotTargetMoby *tgt;
    u8 padC8[0xD4 - 0xC8];
    f32 fD4;
} V_3CC220;
struct ShotTargetMoby {
    u8 pad0[0x10];
    u8 pos[0x10];
    u8 b20;
    u8 pad21[0x34 - 0x21];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3CC220 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
};
typedef struct {
    u8 pad0[0x18];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[0x30 - 0x1C];
} ShotDamageRecord;
typedef struct {
    u8 pad0[0x18];
    ShotTargetMoby *m18;
} ShotCollResult;
typedef struct {
    u8 pad0[44];
    s32 w2C;
    u8 pad1[64 - 48];
    s32 w40;
} RideActivateVars;
typedef struct {
    u8 pad0[32];
    u8 b20;
    u8 pad1[170 - 33];
    s16 hAA;
} RideActivateMember;
typedef struct {
    void (*f0)(RideActivateMember *);
    s32 pad;
    s32 (*f8)(RideActivateMember *);
} RideActivateIface;
typedef int s128 __attribute__((mode(TI)));
typedef struct S_3CF0C0o {
    u8 pad0[0x10];
    s128 x10;
    u8 x20;
    u8 pad21[0xAA - 0x21];
    s16 xAA;
    u8 padac[0xF8 - 0xAC];
    f32 xF8;
    u8 padfc[4];
} S_3CF0C0o;
typedef struct RideSlotIface {
    u8 pad0[8];
    s32 (*x8)(S_3CF0C0o *);
    u8 padc[8];
    void (*x14)(S_3CF0C0o *, s32, s128 *, f32 *);
} RideSlotIface;
typedef struct S_3CF0C0p {
    u8 pad0[0x28];
    s32 x28;
    s32 x2C;
    u8 pad30[0x10];
    s32 x40;
    u8 pad44[0xE8 - 0x44];
    s32 xE8;
    s32 xEC;
} S_3CF0C0p;

typedef struct {
    u8 pad0[0xF8];
    f32 xF8;
} RideLaunchMoby;
typedef struct {
    u8 pad0[0x2C];
    s32 w2C;
    u8 pad30[0x40 - 0x30];
    s32 w40;
    u8 pad44[0xBC - 0x44];
    s32 xBC[4];
    u8 padCC[0x130 - 0xCC];
    f32 x130;
} RideLaunchVars;
typedef struct {
    u8 pad0[32];
    u8 b20;
    u8 pad1[170 - 33];
    s16 hAA;
} RideLaunchMember;
typedef struct {
    void (*f0)(RideLaunchMember *);
    void (*f4)(RideLaunchMember *, f32, f32, f32);
    s32 (*f8)(RideLaunchMember *);
} RideLaunchIface;

typedef struct {
    u8 pad0[0x68];
    u8 *vars;
} GalacticRangerTeleportMoby;
typedef struct {
    u8 pad0[0x491];
    u8 x491;
    u8 pad492[0x550 - 0x492];
    u8 *child;
} GalacticRangerTeleportVars;

typedef int Q_3CCB58 __attribute__((mode(TI)));
extern void func_L01_003CCED8_003CCB58(ShotTargetMoby *, void *);
extern int fe_func_0038CAD0(void *);
extern void func_003BD360(s32);
extern void func_L01_003CD068_003CCB58(u8 *);
extern void func_L01_00404A10_003CCB58(void *, void *);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CCC20;
typedef struct { V4_3CCC20 dir; s32 x10; s32 x14; s32 x18; f32 x1C; void *x20; s32 x24; } BoltShotVars;
typedef struct {
    u8 pad0[0x10]; V4_3CCC20 pos; u8 x20; u8 pad21[0xF]; u8 x30; u8 pad31; s16 x32; u8 pad34[0x34];
    BoltShotVars *x68; u8 pad6C[0x54]; V4_3CCC20 xC0; V4_3CCC20 xD0; V4_3CCC20 xE0;
} BoltShotMoby;
extern f32 ship_flame_colour_start_us;
extern f32 ship_flame_colour_end_us;
extern f32 ship_flame_rear_length_start_us;
extern f32 ship_flame_rear_length_end_us;
extern s32 ship_flame_rear_width_start_us;
extern s32 ship_flame_rear_width_end_us;
extern f32 D_L01_001DEFC0;
extern f32 D_L01_001DEFE0;
extern s32 D_L01_001DF000;
extern u8 zero_vector_us_l01[8];
extern void fe_func_003C5180(void *, void *, s32);
extern u8 *fe_func_003C24B0(s32, s32);
extern void func_00388830(f32 *, void *, f32);
extern void fe_func_0038CE90(void *, void *, void *);
extern void fe_func_00382580(void *, f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern void func_L01_00474078(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_00470C78(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                             void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);
extern f32 D_L01_001DF00C_003CCED8;
extern f32 D_L01_001DF010_003CCED8;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    ShotTargetMoby *tgt;
    s32 w24;
} V_3CCED8_003CCED8;
extern ShotTargetMoby *D_L01_001EAA18_003CCED8[];
extern ShotCollResult D_L01_001EAA00_003CCED8;
extern void func_L01_004CB320_003CCED8(void);
extern void func_L01_004CB358_003CCED8(void);
extern int func_L01_003FA5F0_003CCED8(void *, void *, int, ShotTargetMoby *, int);
extern void func_L01_0040E620_003CCED8(f32 *, V_3CCED8_003CCED8 *, f32);
extern void func_L01_00446A70_003CCED8(ShotTargetMoby *, ShotTargetMoby *, int, void *, f32 *, f32);
extern void func_L01_003CD248_003CCED8(void *, int, int, int, ShotTargetMoby *);
typedef int u128_t_3CD068 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CD068;
extern u32 D_L01_001DF028;
extern u32 D_L01_001DF02C;
extern u32 D_L01_001DF030;
extern f32 D_L01_001DF018;
extern f32 D_L01_001DF01C;
extern f32 D_L01_001DF020;
extern u32 bolt_shot_glow_size_0;
extern u32 bolt_shot_glow_size_1;
extern u32 bolt_shot_glow_size_2;
extern s32 bolt_shot_glow_color_0;
extern s32 bolt_shot_glow_color_1;
extern s32 bolt_shot_glow_color_2;
extern f32 D_L01_001DF038;
extern f32 D_L01_001DF03C;
extern f32 D_L01_001DF040;
extern f32 D_L01_001DF048;
typedef struct { f32 a; f32 b; } BoltShotTrailLengthPair;
extern BoltShotTrailLengthPair D_L01_001DF04C;
extern f32 fe_func_0038CEA8(void *);
extern f32 fe_func_00382538(void);
extern void fe_func_003D9508(u8 *, s32, s32, s32, f32, f32, f32);
extern void func_L01_0040A4A0(void *, void *, s32, u32, s32, s32, f32, f32, f32);
typedef int u128_t_3C41F0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C41F0;
extern s32 bolt_shot_trail_width_0;
extern s32 bolt_shot_trail_width_1;
extern f32 bolt_shot_trail_width_2;
extern f32 D_L01_001DF084;
extern f32 bolt_shot_trail_length_0;
extern f32 bolt_shot_trail_lengths;
extern f32 D_L01_001DF090;
extern f32 D_L01_001DF094;
extern f32 bolt_shot_trail_near_color_0;
extern V4_3C41F0 D_L01_001E29C0;
extern V4_3C41F0 hero_gravity_down_us;
extern u8 *D_L01_00221098[];
extern f32 func_L01_00443A18(f32, f32);
extern s32 fe_func_00382468(s32);
extern f32 fe_func_003824E0(f32, f32);
extern void fe_func_0038D890(void *, f32, void *, void *);
extern void func_00388830(f32 *, void *, f32);
extern void fe_func_0038CE20(void *, void *, f32);
extern f32 fe_func_00382538(void);
extern void fe_func_00382760(void *, f32, f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern u8 *func_L01_004708C8(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
typedef int Q_3CD778 __attribute__((mode(TI)));
extern void func_L01_003CDDD8(void *, int, int, int, ShotTargetMoby *, int);
extern void func_L01_003CDB08(ShotTargetMoby *, int);
extern void func_L01_003CE2E8(u8 *);
extern int fe_func_0038CAD0(void *);
extern void func_L01_003CDCE8(u8 *);
extern void func_L01_00404A10_003CD778(void *, void *);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3CD878;
typedef struct {
    u8 pad0[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    u8 pad30[0x80];
    V4_3CD878 qB0;
    void *pC0;
    s32 wC4;
    s32 wC8;
    s32 wCC;
    s32 wD0;
    f32 fD4;
} ArcShotVars;
typedef struct {
    u8 pad0[0x10];
    V4_3CD878 q10;
    u8 x20;
    u8 pad21[0xF];
    u8 x30;
    u8 pad31;
    s16 x32;
    u8 pad34[0x34];
    ArcShotVars *x68;
    u8 pad6C[0x54];
    V4_3CD878 qC0;
    V4_3CD878 vD0;
    V4_3CD878 vE0;
} ArcShotMoby;
extern s32 arc_shot_muzzle_colors;
extern f32 D_L01_001DF110;
extern f32 arc_shot_muzzle_start_sizes;
extern s32 D_L01_001DF150;
extern s32 bolt_shot_trail_far_color_2;
extern s32 bolt_shot_trail_near_color_2;
extern s32 D_L01_001DF0A4;
extern s32 bolt_shot_trail_far_color_0;
extern u8 zero_vector_us_l01[8];
extern void fe_func_003C5180(void *, void *, s32);
extern u8 *fe_func_003C24B0(s32, s32);
extern void func_00388830(f32 *, void *, f32);
extern void fe_func_0038CE90(void *, void *, void *);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_00470C78(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                             void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);
extern void func_L01_0040C7A0(void *, void *);
extern ShotTargetMoby *D_L01_001EAA18[];
extern ShotCollResult D_L01_001EAA00;
extern void func_00388830(f32 *, void *, f32);
extern void damage_info_fill(ShotDamageRecord *, ShotTargetMoby *, int, f32, f32 *);
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern int func_003CE740(int, void *, int, ShotTargetMoby *, ShotDamageRecord *);
extern void func_L01_00446978(ShotTargetMoby *, ShotDamageRecord *);
extern void func_L01_003CDDD8(void *, int, int, int, ShotTargetMoby *, int);
extern f32 D_L01_001DF160[2];
extern s32 D_L01_001DF170[2];
extern s32 D_L01_001DF180[2];
extern s32 D_L01_001DF190[2];
extern f32 fe_func_00382538(void);
extern void fe_func_003D9508(u8 *, s32, s32, s32, f32, f32, f32);
extern void func_L01_0040C948(u8 *, s32);
typedef int u128_003CDDD8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003CDDD8;
extern s32 arc_shot_glow_sizes;
extern s32 D_L01_001DF1A4;
extern s32 D_L01_001DF1A8;
extern f32 D_L01_001DF1AC;
extern f32 arc_shot_glow_colors;
extern f32 D_L01_001DF1B4;
extern f32 D_L01_001DF1B8;
extern f32 D_L01_001DF1BC;
extern f32 arc_shot_glow_textures;
extern f32 D_L01_001DF1C4;
extern f32 D_L01_001DF1C8;
extern f32 D_L01_001DF1CC;
extern f32 arc_shot_glow_blends;
extern f32 D_L01_001DF1D4;
extern V4_003CDDD8 D_L01_001E29C0_003CDDD8;
extern V4_003CDDD8 D_001A4EC0_003CDDD8;
extern u8 *D_L01_00221098[];
extern f32 func_L01_00443A18(f32, f32);
extern s32 fe_func_00382468(s32);
extern f32 fe_func_003824E0(f32, f32);
extern void fe_func_0038D890(void *, f32, void *, void *);
extern void func_00388830(f32 *, void *, f32);
extern void fe_func_0038CE20(void *, void *, f32);
extern f32 fe_func_00382538(void);
extern void fe_func_00382760(void *, f32, f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern u8 *func_L01_0046B458(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern u8 *func_L01_004708C8(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L01_0043A778(s32, s32, u8 *);
extern s32 func_L01_0040F550(s32, s32, f32);
extern void func_L01_0040C8A0(u8 *, s32);
extern s32 bolt_shot_trail_far_color_0;
extern s32 bolt_shot_trail_near_color_2;
extern s32 D_L01_001DF0A4;
typedef int Q_3CE3D0 __attribute__((mode(TI)));
typedef struct {
    f32 v0[4];
    u8 pad10[4];
    f32 f14;
    s32 t18;
    s32 t1C;
    f32 f20;
    f32 f24;
} V_3CE3D0_003CE3D0;
typedef struct StripShotMoby StripShotMoby;
struct StripShotMoby {
    u8 pad0[0x10];
    u8 pos[0x10];
    u8 b20;
    u8 pad21[0x68 - 0x21];
    V_3CE3D0_003CE3D0 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
    u8 padAC[0xB2 - 0xAC];
    s16 hB2;
    u8 padB4[0xB8 - 0xB4];
    StripShotMoby *obj;
    u8 padBC[0xC0 - 0xBC];
    u8 rot[0x10];
};
extern f32 D_L01_001DF1DC_003CE3D0;
extern f32 D_L01_001DF1E0_003CE3D0;
extern f32 D_L01_001DF1E4_003CE3D0;
extern f32 D_L01_001DF1E8_003CE3D0;
extern f32 D_L01_001DF1EC_003CE3D0;
extern f32 D_L01_001DF1F4_003CE3D0;
extern f32 D_L01_001DF1F8_003CE3D0;
extern f32 D_L01_001DF204_003CE3D0;
extern f32 D_L01_001DF208_003CE3D0;
extern s32 D_L01_001DFB40_003CE3D0;
extern s32 level_current_us;
extern ShotTargetMoby *D_L01_001EAA18_003CE3D0[];
extern void func_L01_00446760_003CE3D0(ShotDamageRecord *, ShotTargetMoby *, int, f32, f32 *);
extern void func_L01_004CB320_003CE3D0(void);
extern void func_L01_004CB358_003CE3D0(void);
extern int func_003CE740(int, void *, int, ShotTargetMoby *, ShotDamageRecord *);
extern int fe_func_0038CAD0(void *);
extern void func_003BD360(s32);
extern s32 func_L01_003FB640_003CE3D0(void *, s32, void *, f32);
extern void fe_func_003D4D00(void *, s32, void *, void *, f32);
extern s32 func_L01_003303B8_003CE3D0(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void fe_func_003A52A0(s32, s32, u8 *);
extern void func_L01_004450F0_003CE3D0(CutsceneHiddenMoby *, s32, s32);
extern void func_00388830(f32 *, void *, f32);
extern s32 fe_func_0038DC20(void *, f32);
extern void func_L01_003CE8A8_003CE3D0(StripShotMoby *);
extern void func_L01_00404A10_003CE3D0(void *, void *);
typedef int W76Quad __attribute__((mode(TI)));
extern u8 *fe_func_003C24B0(int,int);
extern void func_L01_004450F0(void *,int,int);
extern float fe_func_0038CED8(void *);
extern float fe_func_0038D160(float,float);
extern void fe_func_0038D308(void *,void *);
extern float D_L01_001DF1D8;
extern int arc_shot_impact_speed_max_us;
typedef struct { W76Quad q0; int x10; float x14; int x18; int x1c; float x20; float x24; int x28; int x2c; } StripShotVars;


/* localdecomp:start func_L01_003CD580 */
typedef union WrenchBladeMoby { u8 b[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; f32 f[0x40]; union WrenchBladeMoby *ptr[0x40]; s128 q[0x10]; } WrenchBladeMoby;
typedef union { u8 b[0x700]; s32 i[0x1C0]; f32 f[0x1C0]; } WrenchBladeVars;
typedef union { u8 b[0x2A00]; s32 i[0xA80]; WrenchBladeMoby *ptr[0xA80]; } WrenchBladeHeroView;
typedef struct { u8 pad[0x6C]; f32 f6C; f32 f70; u8 pad74[0xF0 - 0x74]; } WrenchBladeWeaponRow;
extern WrenchBladeHeroView hero_us;
extern u8 cheat_big_clank_us[8];
extern u8 item_weapon_rows_us[];
extern WrenchBladeWeaponRow weapon_table_l01_us[];
__asm__(".extern D_001D5470, 16");
__asm__(".extern D_L01_001DF298, 4");
__asm__(".extern D_L01_001DF2A0, 4");
__asm__(".extern D_L01_001D6694, 4");
extern f32 wrench_blade_scale_us;
extern s32 wrench_blade_trail_length_us;
extern s32 game_mode_current_us;
extern void moby_sounds_stop(void *, s32);
extern s32 hero_camera_allowed(void);
extern void mat3_normalize_columns(void *);
extern void func_003C2868(void *);
extern void func_003BD9A0(void *, s32, void *);
extern void func_003BDA38(u8 *, s32, f32 *);
extern void func_00388E58(void *, void *);
extern void func_003BEBF8(void *, f32, f32);
extern void dir_turn_towards(void *, void *, void *, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void wrench_blade_draw(u8 *);
extern void wrench_blade_record_trail(u8 *);

void wrench_blade_update_us(WrenchBladeMoby *a0) {
    WrenchBladeVars *v = (WrenchBladeVars *)a0->ptr[0x68 / 4];
    s32 flag = 1;
    vu0_v4 m[4];
    ShotDamageRecord t;
    WrenchBladeWeaponRow *row;
    vu0_v4 *p1, *p3, *p70, *p80, *p90;
    ShotDamageRecord *tp;
    f32 rf;
    s32 n2;
    vu0_v4 q70;
    vu0_v4 q80;
    vu0_v4 q90;
    s32 i;
    u8 *p22;

    if (a0->b[0x20] == 0) {
        a0->b[0x30] = 0xFF;
        hero_us.b[0x25E6] = 1;
        if (hero_us.i[0x1228 / 4] != 9) {
            a0->i[0x98 / 4] = 0;
            a0->uh[0x34 / 2] = (a0->uh[0x34 / 2] | 0x41) & 0xEFFF;
            moby_sounds_stop(a0, 1);
            if ((WrenchBladeMoby *)hero_us.ptr[0x28D0 / 4] != a0) {
                a0->uh[0x96 / 2] = 0;
            } else {
                hero_us.ptr[0x28D0 / 4] = 0;
                func_003BD360((s32)a0);
                return;
            }
        } else {
            hero_us.ptr[0x1200 / 4]->uh[0x34 / 2] |= 0x80;
            a0->b[0x20] = 1;
            a0->uh[0x34 / 2] |= 0x100;
            a0->f[0x2C / 4] = a0->ptr[0x24 / 4]->f[0x24 / 4] * 0.3f * wrench_blade_scale_us;
            v->i[0x610 / 4] = 0x4096006B;
            v->i[0x614 / 4] = 0x450030;
            v->f[0x604 / 4] = 2.0f;
            v->f[0x608 / 4] = 2.0f;
            a0->uh[0x96 / 2] = 0;
        }
    }
    if (a0->b[0x20] != 1) {
        return;
    }
    if (a0->uh[0x96 / 2] < 200) {
        a0->uh[0x96 / 2] = a0->uh[0x96 / 2] + 1;
    }
    if (hero_us.i[0x1228 / 4] != 9) {
        a0->i[0x98 / 4] = 0;
        a0->uh[0x34 / 2] = (a0->uh[0x34 / 2] | 0x41) & 0xEFFF;
        moby_sounds_stop(a0, 1);
        if ((WrenchBladeMoby *)hero_us.ptr[0x28D0 / 4] == a0) {
            hero_us.ptr[0x28D0 / 4] = 0;
            func_003BD360((s32)a0);
            return;
        }
    } else {
        if (hero_us.b[0x25E4] == 1 || game_mode_current_us == 2 || (hero_us.b[0x25ED] != 0 && hero_us.i[0x25C4 / 4] != 0x37)) {
            a0->i[0x98 / 4] = 0;
            a0->uh[0x34 / 2] = (a0->uh[0x34 / 2] | 0x41) & 0xEFFF;
            moby_sounds_stop(a0, 1);
            return;
        }
        if ((hero_camera_allowed() == 2 || hero_us.i[0x25C4 / 4] == 1 || hero_us.i[0x25C4 / 4] == 0x1D) && hero_us.b[0x121A] == 0) {
            a0->i[0x98 / 4] = 0;
            a0->uh[0x34 / 2] = (a0->uh[0x34 / 2] | 0x41) & 0xEFFF;
            moby_sounds_stop(a0, 1);
            flag = 0;
        } else {
            if (hero_us.b[0x25E4] == 3) {
                a0->i[0x98 / 4] = 0;
                a0->uh[0x34 / 2] = (a0->uh[0x34 / 2] | 0x41) & 0xEFFF;
                moby_sounds_stop(a0, 1);
                return;
            }
            if (cheat_big_clank_us[9] == 0) {
                a0->i[0x98 / 4] = 0;
                a0->uh[0x34 / 2] = (a0->uh[0x34 / 2] | 0x41) & 0xEFFF;
                moby_sounds_stop(a0, 1);
                hero_us.ptr[0x1200 / 4]->uh[0x34 / 2] &= 0xFF7F;
                if ((WrenchBladeMoby *)hero_us.ptr[0x28D0 / 4] == a0) {
                    hero_us.ptr[0x28D0 / 4] = 0;
                    func_003BD360((s32)a0);
                    return;
                }
            } else {
                hero_us.ptr[0x1200 / 4]->uh[0x34 / 2] |= 0x80;
                for (i = 0; i < 4; i++) {
                    if (hero_us.ptr[0x1E00 / 4 + i] != 0) {
                        hero_us.ptr[0x1E00 / 4 + i]->uh[0x34 / 2] |= 0x80;
                    }
                }
                a0->uh[0x34 / 2] &= 0xFFBE;
                a0->uh[0x34 / 2] |= a0->ptr[0x24 / 4]->uh[0x44 / 2] & 0x1000;
                a0->i[0x98 / 4] = a0->ptr[0x24 / 4]->i[0x10 / 4];
            }
        }
    }
    if (v->i[0x620 / 4] < 6) {
        v->i[0x620 / 4] = v->i[0x620 / 4] + 1;
    }
    if (hero_us.i[0x1228 / 4] == 9) {
        a0->q[0x10 / 16] = hero_us.ptr[0x1200 / 4]->q[0x10 / 16];
        a0->q[0xC0 / 16] = hero_us.ptr[0x1200 / 4]->q[0xC0 / 16];
        a0->q[0xD0 / 16] = hero_us.ptr[0x1200 / 4]->q[0xD0 / 16];
        a0->q[0xE0 / 16] = hero_us.ptr[0x1200 / 4]->q[0xE0 / 16];
        a0->q[0xF0 / 16] = hero_us.ptr[0x1200 / 4]->q[0xF0 / 16];
        mat3_normalize_columns(&a0->b[0xC0]);
        func_003C2868(a0);
    } else {
        func_003BD9A0(hero_us.ptr[0x25C0 / 4], 0, m);
        a0->q[0x10 / 16] = *(s128 *)&m[3];
        func_00388E58(&a0->b[0xC0], m);
        mat3_normalize_columns(&a0->b[0xC0]);
        func_003C2868(a0);
    }
    if ((hero_us.i[0x25C4 / 4] - 0x13 < 2U || hero_us.b[0x121A] != 0) && a0->uh[0x96 / 2] >= 11) {
        func_003BEBF8(&v->f[0x604 / 4], 3.5f, 0.100000009f);
        func_003BEBF8(&v->f[0x608 / 4], 1.5f, 0.100000009f);
        func_003BDA38((u8 *)a0, 2, (f32 *)&m[0]);
        p1 = &m[1];
        func_003BDA38((u8 *)a0, 3, (f32 *)p1);
        vec_sub_ba(&m[2], &m[0], &m[1]);
        func_00388830((f32 *)&m[2], &m[2], v->f[0x608 / 4]);
        vec_add_ba(&m[1], &m[2], &m[0]);
        p3 = &m[3];
        n2 = wrench_blade_trail_length_us - 2;
        p22 = (u8 *)(((v->i[0x60C / 4] + n2) % wrench_blade_trail_length_us) * 16) + (s32)v;
        vec_sub_ab(&m[3], &v->b[v->i[0x60C / 4] * 16], p22);
        func_00388830((f32 *)p3, p3, 2.5f);
        m[3].z = 1.0f;
        m[3].w = 5627.9248f;
        row = &weapon_table_l01_us[item_weapon_rows_us[9]];
        rf = row->f6C;
        if (hero_us.i[0x25C4 / 4] == 0x14) {
            rf = row->f70;
        }
        tp = &t;
        damage_info_fill(tp, (ShotTargetMoby *)a0, 0x10000, rf, (f32 *)p3);
        t.b19 = 1;
        t.h1A = a0->h[0xAA / 2];
        t.b18 = 0;
        func_003CE740((int)&m[0], p1, 9, (ShotTargetMoby *)a0, tp);
        p80 = &q80;
        p90 = &q90;
        p70 = &q70;
        vec_sub_ba(&q90, p22, &hero_us.b[0x80]);
        vec_sub_ba(&q70, &m[1], &hero_us.b[0x80]);
        dir_turn_towards(p80, p90, p70, 0, 0.2f);
        vec_add_ab(&q80, &q80, &hero_us.b[0x80]);
        func_003CE740((int)&m[0], p80, 9, (ShotTargetMoby *)hero_us.ptr[0x25C0 / 4], tp);
        dir_turn_towards(p80, p90, p70, 0, 0.4f);
        vec_add_ab(&q80, &q80, &hero_us.b[0x80]);
        func_003CE740((int)&m[0], p80, 9, (ShotTargetMoby *)hero_us.ptr[0x25C0 / 4], tp);
        dir_turn_towards(p80, p90, p70, 0, 0.6f);
        vec_add_ab(&q80, &q80, &hero_us.b[0x80]);
        func_003CE740((int)&m[0], p80, 9, (ShotTargetMoby *)hero_us.ptr[0x25C0 / 4], tp);
        dir_turn_towards(p80, p90, p70, 0, 0.8f);
        vec_add_ba(&q80, &q80, &hero_us.b[0x80]);
        func_003CE740((int)&m[0], p80, 9, (ShotTargetMoby *)hero_us.ptr[0x25C0 / 4], tp);
        func_003CE740((int)&m[0], p22, 9, (ShotTargetMoby *)hero_us.ptr[0x25C0 / 4], tp);
    } else {
        func_003BEBF8(&v->f[0x604 / 4], 1.75f, 0.100000009f);
        func_003BEBF8(&v->f[0x608 / 4], 2.0f, 0.100000009f);
    }
    if (hero_us.i[0x1228 / 4] == 9 && flag != 0) {
        draw_callback2_add(wrench_blade_draw, a0);
    }
    wrench_blade_record_trail((u8 *)a0);
}
/* localdecomp:end func_L01_003CD580 */
