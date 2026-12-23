#include "names/us/levels/data_14.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003AA658 (src/levels/shared/L01_003A4970.c). */
#include "common.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
    u8 pad8[8];
    void (*f10)(u8 *);
} SaucerHandlerVtable;
typedef struct {
    u8 pad0[576];
    s32 f240;
    u8 pad244[284];
    s32 ids[10];
    u8 pad388[32];
    s32 f3A8;
} SaucerRemoveVars;
typedef struct {
    u8 pad0[104];
    SaucerRemoveVars *vars;
} TyhrranoidSaucerMoby;
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    u8 p10[0x30];
    s32 x40;
    s32 x44;
    s32 x48;
    s32 x4C;
    u8 p50[0x18];
    s32 x68;
    s32 x6C;
    u8 p70[0x64];
    s32 xD4;
} MobyMoverVars;
typedef struct {
    u8 p0[0xB2];
    u16 xB2;
} MobyMoverMoby;
typedef struct {
    u8 p0[0x464];
    u8 x464[1];
} MoverSavedRecordView;
typedef struct {
    u8 pad0[150];
    u16 timer;
} MuzzleFlashMoby;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128_3A7C18 __attribute__((mode(TI)));
typedef struct {
    s128_3A7C18 q0;
    u8 *parent;
    f32 f14;
    int f18;
    f32 f1C;
    f32 f20;
} SaucerShotVars;
typedef int u128_003A9A80 __attribute__((mode(TI)));
typedef struct {
    u8 pad[0x64];
    u8 *w64;
} CarrierRiderVars;
typedef struct {
    u8 pad[0x30];
    u8 b30;
    u8 pad2[3];
    u16 h34;
    u8 pad3[0x98 - 0x36];
    int x98;
} S_3A9AC0m;
typedef struct {
    int x0;
    int x4;
    u8 pad[0x10];
} S_3A9AC0a;
typedef struct {
    int x0;
    int x4;
    u8 pad[0x28];
} S_3A9AC0b;
typedef struct {
    u8 pad[0x24];
    int n;
    S_3A9AC0b *p;
    u8 pad2[4];
} S_3A9AC0c;
typedef struct {
    u8 pad[8];
    int n8;
    S_3A9AC0a *pC;
    u8 pad2[0x34 - 0x10];
    int n34;
    S_3A9AC0c *p38;
} CarrierRiderJointConfig;
typedef struct {
    u8 pad[0xD0];
    u8 bD0;
    u8 pad2[0xDC - 0xD1];
    S_3A9AC0m *mDC;
} SaucerSoundSlot;
typedef struct {
    u8 pad[0x64];
    S_3A9AC0m *m;
    CarrierRiderJointConfig *d;
    u8 pad2[0xBA0 - 0x6C];
    u8 xBA0[0xC48 - 0xBA0];
    int xC48;
    u8 pad3[0xD1C - 0xC4C];
    int xD1C;
} S_3A9AC0o;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_003AB448;

typedef struct {
    u8 pad0[0x60];
    s32 group;
} CarrierGroupVars;

#include "vu0.h"
#define MU8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define MS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define MU16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define MS32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define MF32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define MPTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
typedef struct { u8 p[0x12]; s16 n; u8 p14[0xC]; s32 *list; u8 p24[0xC]; } SaucerCuboidGroup;
typedef struct { s32 count; u8 p4[0x1C]; SaucerCuboidGroup recs[1]; } SaucerCuboidGroupTable;
typedef struct { u8 b[0x30]; vu0_v4 pos; u8 b40[0x40]; } SaucerCuboid;
typedef union { u8 b[0x400]; s16 h[0x200]; u16 uh[0x200]; s32 i[0x100]; f32 f[0x100]; u8 *ptr[0x100]; } SaucerVarsView;
typedef struct { void (*f0)(u8 *, void *); } SaucerDropVtable;
extern u8 story_flags_us[];
extern u8 sound_slots_base_us[];
extern s32 level_current_us;
extern u8 zero_vector_us_l01[8];
extern SaucerCuboidGroupTable *D_L01_001DFC4C;
extern u8 *D_L01_001E001C;
extern u8 *hero_shadow_light_dir;
extern u8 *D_L01_0021F6C0[];
extern s32 D_L01_001DE2B8;
extern s32 func_L01_003A62F8(u8 *);
extern void func_L01_003A6898(TyhrranoidSaucerMoby *, s32);
extern void func_L01_003A6990(void *);
extern void func_L01_003A6AC0(u8 *);
extern u8 *func_L01_003A8CF0(u8 *, Vec4 *, Vec4 *, f32);
extern u8 *func_L01_003A93A0(u8 *, s128_3A7C18 *, s128_3A7C18 *, int, f32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00388398(s32 *);
extern s32 fe_func_0038CB00(s32 *);
extern f32 fe_func_0038CF38(void *, void *);
extern void fe_func_0038CF68(u8 *, Vec4 *, f32);
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038D160(f32, f32);
extern f32 fe_func_0038DBA0(f32, f32);
extern void fe_func_003C2F58(void *, s32, void *);
extern SaucerHandlerVtable *func_L01_0043B548(s32, s32);
extern f32 *fe_func_00382348(u8 *);
extern s32 fe_func_00382380(void *, s32, s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_003824E0(f32, f32);
extern f32 fe_func_00382538(void);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(S_3A9AC0m *, int, int);
extern f32 fe_func_003C3BE8(f32, f32, f32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern s32 func_L01_00446058(void *, s32, s32);
extern f32 fe_func_003C3D30(void *, s32, s32, f32);
extern void fe_func_003C41A0(void *, void *, f32, f32, f32, f32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L01_004561B8(void *);
extern s32 moby_substate_entered(u8 *);
extern s32 func_L01_00456500(void *, s32);
extern void func_L01_0045A748(void *, void *);
extern void func_L01_0045A898(void *, void *, f32);
extern void func_L01_0045AA10(void *, f32);
extern s32 func_L01_0045BD10(void *, f32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 func_L01_0045BDE8(void *, s32);
extern void func_L01_0045C150(void *, void *, s32, s32);
extern void func_L01_004AA7E8(S_3A9AC0m *, int);
extern void fe_func_003A4F28(s32);
extern s32 func_0039FE80(s32, s32, void *);
#define GRP(i) (&D_L01_001DFC4C->recs[i])
#define B(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define L(p, o) (*(unsigned long *)((u8 *)(p) + (o)))
extern s32 func_L01_003A65F0(void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_L01_003A6BB0(void *);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L01_003A6990(void *);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
extern u8 D_L01_001E2A40[];
extern s32 level_current_us;
extern s32 D_L01_001DFB40;
typedef int Q_003A65F0 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 f34;
    u8 pad36[0x2];
    u8 f38;
    u8 f39;
    u8 pad3A[0x4];
    u8 f3E;
    u8 f3F;
    f32 f40;
    u8 pad44[0x14];
    u8 f58;
    u8 pad59[0x1];
    u8 f5A;
    u8 pad5B[0x3];
    u8 f5E;
    u8 f5F;
    u8 pad60[0x10];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    u8 pad84[0x18];
    f32 f9C;
    f32 fA0;
    u8 padA4[0x4];
    s32 fA8;
    u8 padAC[0xC4];
    u8 f170;
    u8 f171;
    u8 f172;
    u8 pad173[0x1D];
    f32 f190;
    f32 f194;
    u8 pad198[0x4];
    f32 f19C;
    u8 pad1A0[0x8];
    u8 f1A8;
    u8 pad1A9[0x2E];
    u8 f1D7;
    u8 f1D8;
    u8 f1D9;
    u8 f1DA;
    u8 f1DB;
    u8 pad1DC[0x64];
    s32 f240;
    u8 pad244[0xA];
    u8 f24E;
    u8 f24F;
    u8 pad250[0x90];
    s32 f2E0;
    s16 f2E4;
    u8 pad2E6[0x2];
    s32 f2E8;
    f32 f2EC;
    u8 pad2F0[0x10];
    s32 f300;
    u8 pad304[0x4];
    s32 f308;
    s32 f30C;
    s32 f310;
    u8 pad314[0x8];
    s32 f31C;
    Q_003A65F0 f320;
    u8 pad330[0x28];
    s32 f358;
    u8 pad35C[0x2C];
    s32 f388;
    u8 pad38C[0x1C];
    s32 f3A8;
    f32 f3AC;
} TyhrranoidSaucerVars;
extern u8 *D_L01_001E001C;
extern SaucerHandlerVtable *func_L01_0043B548(s32, s32);
extern void func_L01_003A6F80(TyhrranoidSaucerMoby *);
extern void fe_func_003C2880(TyhrranoidSaucerMoby *);
extern s32 level_current_us;
extern s32 D_L01_001D67B4;
extern s32 D_L01_001D67C0;
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern f32 D_L01_001DE2EC;
extern f32 D_L01_001DE2F0;
extern f32 D_L01_001DE2F4;
extern f32 tyhrranoid_saucer_height_ease_frames_us;
extern f32 D_L01_001DE2FC;
extern u16 *D_L01_0021DE20[];
extern u8 *D_L01_001E001C;
extern s32 D_L01_001E0058;
extern u8 *D_L14_001DF71C;
extern s32 moby_group_total;
extern u16 *moby_groups[];
extern u8 *D_L02_001DE99C;
extern s32 D_L02_001DE9D8;
extern u16 *D_L02_0021B460[];
extern void func_L01_003A6898_003A6D88(TyhrranoidSaucerMoby *o, s32 flag);
extern void func_L01_003A6D88(void *p);
extern void func_L01_003A6D88(void *);
typedef struct {
    u8 p0[0x318];
    s32 f318;
    u8 p31C[0x44];
    s32 arr[10];
} SaucerPassengerVars;
#include "vu0.h"
#include "vu0.h"
typedef int Q_003A78E8 __attribute__((mode(TI)));
typedef union { Q_003A78E8 q; f32 f[4]; } N60FlameVec;
extern s32 D_L01_001DE360_003A78E8;
extern s32 n60_muzzle_offset_first_us;
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern u8 *D_L01_00221098[];
typedef struct {
    u8 pad_0[0x10];
    u8 muzzle_a[0x10];
    u8 muzzle_b[0x10];
    u8 pad_30[0x54 - 0x30];
    s32 timer;
} N60MuzzleVars;
typedef struct {
    u8 pad_0[0x68];
    N60MuzzleVars *vars;
} N60MuzzleMoby;
extern s32 D_L01_001DE360;
extern s32 func_00388398(s32 *);
extern f32 fe_func_00382538(void);
extern f32 fe_func_003824E0(f32 a, f32 b);
extern void fe_func_003D9508(void *p, s32 a, s32 b, s32 c, f32 d, f32 e, f32 f);
extern void func_L01_003A7DC0(u8 *, u8 *);
extern void func_L01_003A8288(u8 *, u8 *);
#include "vu0.h"
extern u8 *D_L01_001E001C_003A7DC0;
extern s32 D_001D545C_003A7DC0;
extern u8 progress_flags_us[];
extern u8 rt_client_static_data_us[];
extern s32 func_L01_00456250(void *);
extern s32 func_00388398(s32 *);
extern void func_L01_004AADE8(s32, s32, void *, s32);
extern u8 *D_L01_001E001C;
extern s32 level_current_us;
extern s32 D_L01_001DE370;
extern MoverSavedRecordView D_L01_00237800;
extern u8 moby_kill_counts_us[];
extern u8 *D_L01_001E001C;
extern u8 sound_slots_base_us[];
#include "vu0.h"
typedef struct {
    u8 header[0x40];
    s32 colors[4];
    f32 uv[8];
    u8 pad70[0x20];
} MuzzleFlashQuad;
extern s32 D_L01_001DBCA0;
extern u8 hero_gravity_down_us[];
extern Vec4 billboard_quad_corners_us[];
extern void fe_func_003C2880(TyhrranoidSaucerMoby *);
extern void func_L01_003A8850(MuzzleFlashMoby *);
extern void func_L01_00404808(void (*)(MuzzleFlashMoby *), MuzzleFlashMoby *);
extern u8 hero_gravity_down_us[];
extern u8 *fe_func_003C24B0(s32, s32);
extern void fe_func_0038CF68(u8 *, Vec4 *, f32);
extern void fe_func_0038CE90(u8 *, u8 *, u8 *);
typedef struct { u8 pad[0x18]; u8 b18,b19; u16 h1A; u8 tail[0x14]; } SaucerShotDamageInfo;
extern u8 *D_L01_001EAA18[];
extern u8 *fe_func_003C24B0(int, int);
extern f32 fe_func_00382538(void);
extern void func_00388BD0(void *, void *);
#include "vu0.h"
extern u8 rig_muzzle_ember_size_min[8];
extern u8 D_L01_001DE478[8];


/* localdecomp:start func_L01_003A8ED0 */
typedef struct {
    u8 pad0[0xC90];
    s32 xC90[8];
    s32 xCB0[4];
    s32 xCC0[4];
    s32 xCD0[4];
    s32 xCE0[5];
    s32 xCF4;
    s32 xCF8;
    u8 padCFC[0xD0C - 0xCFC];
    s32 xD0C;
} CarrierWaypointTimers;
extern void rider_carrier_init(u8 *, u8 *);
extern s32 rig_update_body(u8 *, u8 *);
extern s32 moby_substate_entered(u8 *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void rig_fire_muzzles(u8 *, u8 *);
extern void moby_set_substate(u8 *, s32);
extern s32 rider_carrier_start_condition(s32, u8 *);
extern void rider_carrier_attach_from_group(u8 *, CarrierGroupVars *);
extern void moby_set_state(S_3A9AC0m *, int, int);
extern void rider_carrier_next_waypoint(u8 *, u8 *);
extern s32 func_00388398(s32 *);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 rider_carrier_move(u8 *, u8 *);
extern void rig_pulse_start(u8 *, u8 *);
extern s32 rig_request_group_item(u8 *, u8 *);
extern void rig_deploy_member(u8 *, u8 *, s32);
extern void rig_setup(u8 *, s32);
extern void rider_carrier_hover();
extern f32 func_00389380(f32, f32);
extern void rig_update_lean_and_jets(u8 *, u8 *, void *);
extern void rig_pulse_update(u8 *, u8 *);
extern void rig_aim_joints(u8 *, u8 *);
extern void rider_carrier_place_rider(u8 *, CarrierRiderVars *);
extern u8 *moby_get_walker(u8 *);
void rider_carrier_update(u8 *m) {
    u128_t saved[2];
    f32 dz, rx, ry;
    u8 *v = *(u8 **)(m + 0x68);
    CarrierWaypointTimers *w = (CarrierWaypointTimers *)v;
    u8 *cfg2;
    u8 *out;
    u8 *rot;
    s32 r;
    if (m[0x20] == 0) { rider_carrier_init(m, v); return; }
    if (rig_update_body(m, v)) return;
    saved[0] = *(u128_t *)(m + 0x10); saved[1] = *(u128_t *)(m + 0xf0);
    *(u128_t *)(m + 0x10) = *(u128_t *)(v + 0x80);
    *(u128_t *)(m + 0xf0) = *(u128_t *)(v + 0x90);
    switch (m[0x95]) {
    case 0: case 4: break;
    case 1:
        if (moby_substate_entered(m)) {
            func_003BE4F0(*(u8 **)(v + 0x64), *(s32 *)(*(u8 **)(v + 0x68) + 0x68), 0, 10);
            *(f32 *)(*(u8 **)(v + 0x64) + 0x48) = 1.0f;
        }
        break;
    case 2:
        if (moby_substate_entered(m)) {
            func_003BE4F0(*(u8 **)(v + 0x64), *(s32 *)(*(u8 **)(v + 0x68) + 0x6c), *(s32 *)(*(u8 **)(v + 0x68) + 0x78), 5);
            *(f32 *)(*(u8 **)(v + 0x64) + 0x48) = *(f32 *)(*(u8 **)(v + 0x68) + 0x7c);
        }
        rig_fire_muzzles(m, v); break;
    case 3:
        if (moby_substate_entered(m)) {
            func_003BE4F0(*(u8 **)(v + 0x64), *(s32 *)(*(u8 **)(v + 0x68) + 0x70), 0, 10);
            *(f32 *)(*(u8 **)(v + 0x64) + 0x48) = 1.0f;
            if (*(s32 *)(*(u8 **)(v + 0x68) + 0x74) >= 0) func_0039FE80(*(s32 *)(*(u8 **)(v + 0x68) + 0x74), 0, *(u8 **)(v + 0x64));
        }
        if ((*(u8 **)(v + 0x64))[0x60] & 2) {
            moby_set_substate(m, 1);
            func_003BE4F0(*(u8 **)(v + 0x64), *(s32 *)(*(u8 **)(v + 0x68) + 0x68), 0, 0);
        }
        break;
    }
    switch (m[0x20]) {
    case 1:
        if (!rider_carrier_start_condition((s32)m, v)) return;
        rider_carrier_attach_from_group(m, (CarrierGroupVars *)v);
        moby_set_state((S_3A9AC0m *)m, 1, 1);
        *(s32 *)(v + 0xd0c) = -1;
        rider_carrier_next_waypoint(m, v);
        break;
    case 2:
        if (rider_carrier_start_condition((s32)m, v) && func_00388398((s32 *)(v + 0xcf4))) {
            *(s32 *)(v + 0xd0c) = -1;
            rider_carrier_next_waypoint(m, v);
            *(s32 *)(v + 0xd18) = 0;
        }
        break;
    case 3:
        /*SND3*/if (*(s32 *)(*(u8 **)(v + 0x68) + 0x64) >= 0 && !sound_slot_active_for_moby(*(u8 **)(v + 0x64), *(s32 *)(v + 0xd1c))) {
            *(s32 *)(v + 0xd1c) = ((s32 (*)(s32, s32, void *))func_0039FE80)(*(s32 *)(*(u8 **)(v + 0x68) + 0x64), 4, *(u8 **)(v + 0x64));
        }
        r = rider_carrier_move(m, v);
        if (r && w->xC90[w->xD0C] == -1) {
            /*C3A*/if (w->xCB0[w->xD0C] <= 0) {
                rider_carrier_next_waypoint(m, v);
            } else {
                moby_set_state((S_3A9AC0m *)m, 4, -1);
                *(s32 *)(v + 0xcf4) = w->xCB0[w->xD0C];
            }/*C3B*/
        } else if (r == 2) {
            cfg2 = *(u8 **)(v + 0x68);
            rig_pulse_start(m, v);
            moby_set_state((S_3A9AC0m *)m, 4, -1);
            *(s32 *)(v + 0xcf4) = w->xCB0[w->xD0C];
            *(s32 *)(v + 0xcf8) = *(s32 *)(v + 0x6c) % *(s32 *)(cfg2 + 0x34);
        }
        break;
    case 4:
        /*SND4*/if (*(s32 *)(*(u8 **)(v + 0x68) + 0x64) >= 0 && !sound_slot_active_for_moby(*(u8 **)(v + 0x64), *(s32 *)(v + 0xd1c))) {
            *(s32 *)(v + 0xd1c) = ((s32 (*)(s32, s32, void *))func_0039FE80)(*(s32 *)(*(u8 **)(v + 0x68) + 0x64), 4, *(u8 **)(v + 0x64));
        }
        /*C4A*/if (func_00388398((s32 *)(v + 0xcf4))) {
            s32 n;
            if (w->xC90[w->xD0C] != -1 && (n = rig_request_group_item(m, v))) {
                rig_deploy_member(m, v, n);
                if (rig_request_group_item(m, v)) *(s32 *)(v + 0xcf4) = w->xCC0[w->xD0C];
                else *(s32 *)(v + 0xcf4) = w->xCD0[w->xD0C];
            } else rider_carrier_next_waypoint(m, v);
        }/*C4B*/
        break;
    case 5:
        /*SND5*/if (*(s32 *)(*(u8 **)(v + 0x68) + 0x64) >= 0 && !sound_slot_active_for_moby(*(u8 **)(v + 0x64), *(s32 *)(v + 0xd1c))) {
            *(s32 *)(v + 0xd1c) = ((s32 (*)(s32, s32, void *))func_0039FE80)(*(s32 *)(*(u8 **)(v + 0x68) + 0x64), 4, *(u8 **)(v + 0x64));
        }
        /*C5A*/if (rider_carrier_move(m, v) && *(s32 *)(v + 0xc5c)) { rig_setup(m, 1); return; }/*C5B*/
        break;
    case 6: break;
    }
    *(u128_t *)(v + 0x80) = *(u128_t *)(m + 0x10);
    rot = m + 0xf0;
    *(u128_t *)(v + 0x90) = *(u128_t *)rot;
    rider_carrier_hover(m, v, &dz, &rx, &ry);
    *(f32 *)(m + 0x18) += dz;
    *(f32 *)(m + 0xf0) = func_00389380(*(f32 *)(m + 0xf0), rx);
    *(f32 *)(m + 0xf4) = func_00389380(*(f32 *)(m + 0xf4), ry);
    func_00388BD0(m + 0xc0, rot);
    rig_update_lean_and_jets(m, v, saved);
    rig_pulse_update(m, v);
    rig_aim_joints(m, v);
    if (*(u8 **)(v + 0x64)) {
        if (m[0x20] != 1) rider_carrier_place_rider(m, (CarrierRiderVars *)v);
        out = moby_get_walker(*(u8 **)(v + 0x64));
        __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvsub.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0"
          : "=m"(*(Vec4 *)(out + 0xa0))
          : "m"(*(Vec4 *)(m + 0x10)), "m"(*(Vec4 *)&saved[0]) : "vf1", "vf2");
    }
}
/* localdecomp:end func_L01_003A8ED0 */
