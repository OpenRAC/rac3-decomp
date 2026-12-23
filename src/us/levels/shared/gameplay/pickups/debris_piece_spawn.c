#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_002FB660 (src/levels/shared/L01_002F7800.c). */
#include "common.h"
#include "vu0.h"

typedef struct {
    float a[4];
    float b[4];
} BoltCoinSpinPair;
typedef struct {
    float scale;
    float f4;
    float f8;
    float pitch;
    float f;
    float speed;
    s32 bolts;
} BoltCoinKind;
extern s32 D_L01_001DC2C0;
extern BoltCoinSpinPair D_L01_0026E050[];
extern const BoltCoinKind D_L01_002BE708[];
extern void fe_func_0038D750(float *, s32, float);
typedef struct {
    vu0_v4 home;
    vu0_v4 rot;
    vu0_v4 spin;
    vu0_v4 vel;
    vu0_v4 up;
    vu0_v4 tilt;
    f32 radius;
    u8 *hit;
    u8 *target;
    u8 landed;
    u8 flags;
    u8 hop_len;
    u8 hop;
    f32 f70;
    f32 f74;
    f32 floor;
} BoltCoinVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    u8 *cls;
    u8 pad28[4];
    f32 scale;
    u8 f30;
    u8 f31;
    u16 f32;
    u16 flags;
    u8 pad36[0x63 - 0x36];
    u8 f63;
    u8 pad64[4];
    BoltCoinVars *vars;
    u8 pad6C[0xB0 - 0x6C];
    u8 fB0;
    u8 padB1;
    s16 fB2;
    u8 padB4[0xC0 - 0xB4];
    vu0_v4 m0;
    vu0_v4 m1;
    vu0_v4 m2;
} BoltCoinMoby;
typedef struct {
    u8 pad0[0x18];
    u8 *obj;
    u8 pad1C[4];
    vu0_v4 pos;
    u8 pad30[0x10];
    vu0_v4 normal;
} BoltCoinCollResult;
typedef struct {
    u8 pad0[0x20];
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    u8 pad50[0x30];
    vu0_v4 pos;
    u8 pad90[0x50];
    vu0_v4 vE0;
    u8 padF0[0x60];
    vu0_v4 v150;
    u8 pad160[0x2F0 - 0x160];
    vu0_v4 v2F0;
    u8 pad300[0x25C0 - 0x300];
    u8 *hero;
    u8 pad25C4[0x2824 - 0x25C4];
    f32 near_r;
    f32 near_h;
    u8 pad282C[0x2850 - 0x282C];
    s32 f2850;
} BoltCoinHeroView;
typedef struct { f32 scale; u8 pad4[8]; f32 pitch; f32 f10; f32 speed; s32 bolts; } Kind_2F78B0;
typedef struct { u8 pad0[0x3C]; s32 bolts; } P_2F78B0;
typedef struct { u8 pad[0x464]; u8 arr[1]; } Drop_2F78B0;
extern BoltCoinHeroView D_001A4BE0_002F78B0;
extern vu0_v4 hero_pickup_point_us;
extern u8 D_L01_001EAA00[];
extern Kind_2F78B0 D_L01_002BE708_002F78B0[];
extern P_2F78B0 D_00142660_002F78B0;
extern u8 *D_L01_001E0020;
extern BoltCoinMoby *D_L01_001E0020_002F78B0;
extern s32 level_current_us;
extern u8 progress_flags_us[];
extern u8 D_L01_001DFE80[] __attribute__((section(".sdata")));
extern Drop_2F78B0 D_L01_00236B90;
extern Drop_2F78B0 D_L01_00237800;
typedef struct { u8 b[0x50]; } __attribute__((aligned(16))) P_002FAAA0;
extern s32 player_bolts_us[];
extern s32 bolt_drop_counts_toward_rate_us;
extern u8 *D_L01_001E0020;
extern s32 D_001D545C_sda;
extern s32 bolt_rate_bolts_us[];
typedef struct { u8 pad[24]; s32 val; } Row_88E0;
typedef struct { Row_88E0 arr[10]; } Tbl_88E0;
typedef struct {
    u8 pad[0xAA];
    u16 f_AA;
} BoltCoinClassView;
#include "vu0.h"
typedef struct {
    u8 pad[0xAA];
    u16 f_AA;
} S_002F94F8_8AA8;
extern vu0_v4 D_L01_0026E040[][2];
extern u8 *D_L01_001E001C;
extern s32 D_L01_001DFB40_002F8AA8;
#include "vu0.h"
#include "vu0.h"
typedef struct {
    u8 pad[0x3C];
    s32 bolts;
} PlayerBoltStats;
extern vu0_v4 D_L01_001E29C0;
extern PlayerBoltStats D_00142660_002F8F20;
extern u8 *hero_moby[];
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_2F9578;
typedef struct {
    Vec_2F9578 origin;
    void *owner;
    s32 life;
    f32 scale;
    s16 timer;
    s16 opacity;
} ExplosionDomeVars;
typedef struct {
    u8 pad_0[0x10];
    Vec_2F9578 position;
    u8 state;
    u8 pad_21[0x23 - 0x21];
    u8 opacity;
    u8 pad_24[0x2C - 0x24];
    f32 scale;
    u8 update_dist;
    u8 drawn;
    s16 draw_dist;
    u8 pad_34[0x68 - 0x34];
    ExplosionDomeVars *vars;
    u8 pad_6C[0xF0 - 0x6C];
    Vec_2F9578 rotation;
} ExplosionDomeMoby;
extern ExplosionDomeMoby *func_003BCFB0(s32, s32);
extern f32 func_L01_004408C0_002FB638(f32, f32);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void func_003C26C8(u8 *);
typedef struct {
    u8 pad_0[0x14];
    s32 life;
    f32 scale;
    s16 timer;
    s16 opacity;
} DomeVars_2F9738;
typedef struct {
    u8 pad_0[0x23];
    u8 opacity;
    u8 pad_24[0x2C - 0x24];
    f32 scale;
    u8 pad_30[0x68 - 0x30];
    DomeVars_2F9738 *vars;
    u8 pad_6C[0xF0 - 0x6C];
    f32 rotation[3];
} DomeMoby_2F9738;
extern f32 fe_func_0038DAB8(f32, f32);
extern s32 fe_func_0038CB00(void *p);
extern void fe_func_003C2880(void *);
typedef int Q_002F98F8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Color_002F9A18;
#include "vu0.h"
typedef struct { vu0_v4 vector; u8 *object; u32 flags; u8 mode,active; u16 oclass; f32 scale; s32 enabled; } BombDamageRecord;
typedef struct { u8 pad[0x18]; u8 *object; s32 count; vu0_v4 position; u8 pad30[0x10]; vu0_v4 normal; } BombFlightCollResult;
extern s32 D_L01_001E1090;
extern s32 D_L01_001E1098;
extern f32 D_L01_001EAA28[];
extern u8 D_L01_001EAA00[];
extern u8 *hero_moby[];
extern s32 D_L01_001D9E60;
#include "vu0.h"
typedef struct {
    vu0_v4 vector;
    u8 *owner;
    u32 flags;
    u8 type, enabled;
    u16 kind;
    f32 scale;
    s32 active;
} BombUnderwaterDamageRecord;
typedef struct {
    u8 pad[0x18];
    u8 *object;
    s32 count;
    vu0_v4 position;
    u8 pad30[0x10];
    vu0_v4 normal;
} BombUnderwaterCollResult;
extern u8 D_L01_001EAA00[];
extern u8 *hero_moby[];
extern s32 D_L01_001D9E60;
typedef int Q_002FAAA0 __attribute__((mode(TI)));
typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    f32 radius;
    u8 pad24[4];
    s32 x28;
    s32 x2C;
} BombWaterShakeCamera;
extern const P_002FAAA0 D_L01_002BE820;
extern BombWaterShakeCamera D_L01_001E2A40;
extern u8 *D_L01_00221098[];
typedef int Q_002FB208 __attribute__((mode(TI)));
extern u8 D_L01_001EEA80[];
extern s32 D_L01_001DFB40;
extern s32 fe_func_00382468(s32);
extern f32 fe_func_003C3EC8(u8 *position, f32 *out);
extern void fe_func_0038CE20(f32 *, f32 *, f32);
extern f32 func_L01_004408C0_002FB638(f32, f32);
extern void func_L01_00468678(u8 *position, f32 *velocity, f32 size, f32 f13, s32 colour);


/* localdecomp:start func_L01_002FB638 */
typedef int Q_002FB660 __attribute__((mode(TI)));
u8 *debris_piece_spawn_us(Q_002FB660 *position, Q_002FB660 *origin, s32 life, s32 mode, s32 flag, s32 value) {
    u8 *moby = (u8 *)func_003BCFB0(0x7A, 0x80);
    u8 *vars;
    if (moby) {
        vars = *(u8 **)(moby + 0x68);
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        moby[0x23] = 0x80;
        *(s32 *)(vars + 0x24) = value;
        moby_set_colour(moby, 0x7F, 0x7F, 0x7F);
        *(Q_002FB660 *)(moby + 0x10) = *position;
        *(Q_002FB660 *)vars = *origin;
        *(f32 *)(vars + 0x10) = func_L01_004408C0_002FB638(0.104719765f, 0.209439531f);
        *(f32 *)(vars + 0x14) = func_L01_004408C0_002FB638(0.104719765f, 0.209439531f);
        *(s16 *)(vars + 0x18) = life;
        *(s16 *)(vars + 0x1A) = life;
        if (mode == 2) {
            mode = 1;
            *(s32 *)(vars + 0x20) = mode;
        }
        if (mode == 0) *(f32 *)(moby + 0x2C) *= func_L01_004408C0_002FB638(0.5f, 0.75f);
        *(f32 *)(vars + 0x1C) = *(f32 *)(moby + 0x2C);
        moby[0xBC] = mode | (flag << 1);
        func_003C26C8(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_002FB638 */
