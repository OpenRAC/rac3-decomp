#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00338230 (src/levels/shared/L01_003355B8.c). */
#include "common.h"

typedef int s128 __attribute__((mode(TI)));
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[148];
    u8 *(*fn)(u8 *);
} ActorClassTable;
typedef void (*Fn_335C70)(u8 *);
typedef struct {
    u8 pad[0x1E];
    u16 flags;
} HitDamageRecord;

extern u8 hero_us[];
extern u8 *D_L01_001E001C;
extern void func_L01_00334358(void *, void *, f32);
extern s32 *D_L01_0021F6C0[];
typedef void (*Callback_00335AD0)(u8 *, s32, s32);
extern u8 *hero_shadow_light_dir;
extern u8 *D_L01_001E001C;
extern u8 hero_us[];
extern u16 *D_L01_0021DE20[];
extern s32 D_L01_001E0058;
extern ActorClassTable *func_L01_0043B568(s32 a0, s32 a1, s32 a2);
extern void func_L01_004AA7E8(u8 *a0, s32 a1);
extern void fe_func_003C2880(u8 *a0);
extern s32 D_L01_001DCF08;
extern s32 D_L01_001DCF18;
extern ActorClassTable *func_L01_0043B568(s32 a0, s32 a1, s32 a2);
extern u8 *D_L01_001E001C;
extern Fn_335C70 *func_L01_0043B548(s32, s32);
extern void fe_func_003C2880(u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L01_003362B0(u8 *m, s32 flag);
extern u8 *D_L01_001E001C;
extern ActorClassTable *func_L01_0043B568(s32 a0, s32 a1, s32 a2);
extern u8 *D_L01_001E001C;
extern ActorClassTable *func_L01_0043B568(s32 a0, s32 a1, s32 a2);
extern u8 *D_L01_001E001C;
#include "vu0.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00336D90;
typedef struct {
    u8 p0[0x80];
    f32 f80, f84, f88;
    u8 p8C[0xC];
    f32 f98;
    u8 p9C[0x2528];
    s32 w25C4;
    u8 p25C8[4];
    s32 w25CC;
    u8 p25D0[0x14];
    u8 b25E4;
    u8 p25E5[0x2A7];
    s16 h288C;
} VendorHeroView;
typedef struct {
    s32 w0, w4, w8;
    u8 *child;
} VendorVars;
extern VendorHeroView D_001A4BE0_00336D90;
extern f32 hero_position_us[];
extern s32 D_001D545C_sda;
extern u8 *hero_pad_us;
extern s32 level_custom_gravity_us;
extern s32 game_mode_current_us;
extern s32 D_L01_001DFB40;
extern u16 vendor_help_record_level2_us[];
extern u16 vendor_help_record_level14_us[];
extern u16 vendor_help_record_level22_us[];
extern u16 vendor_help_record_level19_us[];
extern u8 D_00142CB0[];
extern u8 D_00142CB6[];
extern u8 D_00142CB3[];
extern s32 D_L01_002E5F30[];
extern u8 D_L01_00244E18[];
extern s32 D_L01_002D15F0[];
extern f32 D_L01_001DCF88;
extern f32 D_L01_001DCF80;
extern f32 D_L01_001DCF84;
extern s32 game_mode_requested_us;
typedef struct {
    u8 pad0[0x234]; s32 flag234; u8 pad238[0x25C0 - 0x238]; u8 *moby;
} Hero_00337880;
typedef struct {
    s16 selectors[4];
    u32 colors[4][4];
    f32 rate;
    s128 *vertices;
    s16 (*indices)[8];
    f32 (*uv)[2];
    s16 count;
    u8 pad5A[2];
    f32 uv_rate;
} WrenchTrailStyle;
typedef struct { u8 bytes[0xF0]; } WrenchTrailWeaponEntry;
extern Hero_00337880 D_001A4BE0_00337880;
extern u8 item_weapon_rows_us[];
extern WrenchTrailWeaponEntry weapon_table_l01_us_l01[];
extern WrenchTrailStyle D_L01_002B13E8[];
extern s32 D_L01_001DCF94;
extern s32 D_L01_001DCF98;
extern s32 D_L01_001DCF9C;
extern f32 D_L01_001DCF90;
extern s32 D_L01_001DFB40;
extern s32 D_L01_001E1890;
typedef struct {
    s128 pos[4];
    u32 colors[4];
    f32 uv[4][2];
    unsigned long w70, w78, w80, w88;
} WrenchTrailPacket;
extern u8 hero_us[];
extern void fe_func_003C3A10(u8 *, s32, s32, s32);
extern void *D_L01_001EAA18[];
extern u8 *fe_func_00382348(void *);
extern u8 *fe_func_00382348(void *);
extern void *D_L01_001EAA18[];
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_337F38;
extern u8 hero_us[];
extern s32 func_L01_003303B8(f32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 func_0037E250(f32, f32);
extern s32 fe_func_00382468(s32);
extern f32 fe_func_00382538(void);
extern void func_0037E4B8(Vec_337F38 *out, f32 length, f32 yaw, f32 pitch);
extern f32 rand_range_signed(f32, f32);
extern u8 *func_L01_0046B458(f32 *position, s32 life, s32 colour, s32 roll_kind, s32 spin, Vec_337F38 *velocity,
                             f32 size, f32 start_size, f32 unk, s32 delay);


/* localdecomp:start func_L01_00337BD8 */
#include "vu0.h"
typedef struct { u8 pad[0x20]; Vec_337F38 pos; } WrenchSparkHit;
extern WrenchSparkHit coll_result_us;
extern Vec_337F38 coll_hit_point_us_l01;
extern Vec_337F38 D_L01_001E2A40_00337BD8;
extern f32 func_003887A0(void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_003886E8(void *, void *, f32);
extern s32 func_0037E208(s32, s32);
extern void func_L01_00462B40(void *, void *);
extern void particle_spawn_trailing_spark(void *, void *, u32, u32, s32, s32, f32);
void wrench_sparks_us(u8 *m)
{
    Vec_337F38 velocity;
    Vec_337F38 at;
    f32 angle, pitch, yaw;
    s32 i;
    f32 zero;
    f32 zero2;
    f32 spread;
    f32 jitter;
    WrenchSparkHit *state;

    vec_sub_ab(&velocity, &D_L01_001E2A40_00337BD8, &coll_hit_point_us_l01);
    angle = -func_00388A28(func_003887A0(&velocity), velocity.z);
    func_00388A28(velocity.x, velocity.y);
    for (i = 0; i < 20; i++) {
        zero = 0.0f;
        spread = 3.1415927f;
        pitch = func_00389380(rand_range_signed(zero, spread), angle);
        yaw = func_00389380(rand_range_signed(zero, spread), angle);
        func_0037E4B8(&velocity, 0.2f, yaw, pitch);
        func_003886E8(&at, &velocity, func_0037E250(1.0f, 3.0f));
        vec_add_ab(&at, &at, &coll_hit_point_us_l01);
        func_L01_00462B40(&at, &velocity);
    }
    state = &coll_result_us;
    for (i = 0; i < 10; i++) {
        zero2 = 0.0f;
        jitter = 0.1f;
        spread = 3.1415927f;
        at.x = state->pos.x + rand_range_signed(zero2, jitter);
        at.y = state->pos.y + rand_range_signed(zero2, jitter);
        at.z = state->pos.z + rand_range_signed(zero2, jitter);
        pitch = func_00389380(rand_range_signed(zero2, spread), angle);
        yaw = func_00389380(rand_range_signed(zero2, spread), angle);
        func_0037E4B8(&velocity, 0.05f, yaw, pitch);
        particle_spawn_trailing_spark(&at, &velocity, 0x4F007FFF, 0x1FFFFFFF, func_0037E208(10, 20), 1, 20000.0f);
    }
    if (*(s16 *)(*(u8 **)(m + 0x68) + 0x78) == 40) wrench_spark_burst_us((f32 *)&coll_hit_point_us_l01, 10);
}
/* localdecomp:end func_L01_00337BD8 */
