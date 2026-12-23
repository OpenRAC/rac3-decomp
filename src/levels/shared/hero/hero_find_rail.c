#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e2a58.h"
#include "names/variants/levels/shared/hero/hero_find_rail.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad[9668];
    s32 a;
    s32 pad2;
    s32 b;
} HeroStateAndType;
typedef struct {
    u8 pad0[9836];
    f32 arr[32];
    s32 f26EC;
    s32 f26F0;
} HeroYawHistory;
typedef struct S_4E56A8vec {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} S_4E56A8vec __attribute__((aligned(16)));
typedef struct TargetClassInfo {
    u8 pad0[0x46];
    u8 x46;
} TargetClassInfo;
typedef struct S_4E56A8m {
    u8 pad0[0x10];
    S_4E56A8vec x10;
    u8 pad20[4];
    TargetClassInfo *x24;
} S_4E56A8m;
typedef struct S_4E56A8g {
    u8 pad0[0x80];
    S_4E56A8vec x80;
    u8 pad90[0x2A8];
    f32 x338;
    u8 pad33c[0x2288];
    s32 x25C4;
} S_4E56A8g;
typedef struct S_4E56A8q {
    S_4E56A8vec x0;
    f32 x10;
    f32 x14;
    f32 x18;
} S_4E56A8q;
typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x64 - 0x21];
    void (*fn64)(void);
} S_4E8698o;
typedef struct {
    u8 pad0[0x1200];
    S_4E8698o *p0;
    S_4E8698o *p4;
    u8 pad8[0x14 - 0x8];
    s32 w14;
    u8 pad18[0x24 - 0x18];
    s32 w24;
    s32 w28;
} HeroItemSlotMobys;
typedef struct {
    u8 pad0[9664];
    s32 unk25C0;
    s32 unk25C4;
    s32 pad25C8;
    s32 unk25CC;
    u8 pad25D0[24];
    u8 unk25E8;
    u8 pad25E9[4];
    u8 unk25ED;
    u8 pad25EE;
    u8 unk25EF;
} HeroHandFlags;
typedef struct HeroAnimatedMoby {
    u8 pad0[16];
    s128 pos;
    u8 pad20[52 - 32];
    u16 h52;
    u8 pad36[64 - 54];
    u8 b64;
    u8 b65;
    u8 b66;
    u8 b67;
    u8 pad44[88 - 68];
    s32 w88;
    s32 w92;
    u8 pad60[156 - 96];
    s32 w156;
} HeroAnimatedMoby;
typedef struct {
    u8 pad0[128];
    s128 q128;
    u8 pad90[3060 - 144];
    HeroAnimatedMoby *m3060;
    HeroAnimatedMoby *m3064;
    HeroAnimatedMoby *m3068;
    u8 padC00[3076 - 3072];
    f32 f3076;
    u8 padC08[6672 - 3080];
    s32 w6672;
    u8 pad1A14[6688 - 6676];
    HeroAnimatedMoby *m6688;
    HeroAnimatedMoby *m6692;
    u8 pad1A28[6736 - 6696];
    HeroAnimatedMoby *m6736;
    u8 pad1A54[6744 - 6740];
    HeroAnimatedMoby *m6744;
    u8 pad1A5C[9664 - 6748];
    HeroAnimatedMoby *m9664;
    s32 w9668;
    u8 pad25C8[9700 - 9672];
    u8 b9700;
    u8 pad25E5[10320 - 9701];
    s32 w10320;
    s32 w10324;
    s16 h10328;
} HeroAttachedMobys;
typedef struct { u8 pad[0xAA]; s16 t; } S4EA;
typedef struct {
    /* 0x0000 */ u8 pad0[64];
    /* 0x0040 */ u8 v64[64];
    /* 0x0080 */ s128 v128;
    /* 0x0090 */ u8 v144[8];
    /* 0x0098 */ f32 f152;
    /* 0x009C */ u8 pad9c[656 - 156];
    /* 0x0290 */ s32 w656;
    /* 0x0294 */ u8 pad294[5172 - 660];
    /* 0x1434 */ s16 h5172;
    /* 0x1436 */ u8 pad1436[8256 - 5174];
    /* 0x2040 */ s128 hist[32];
    /* 0x2240 */ u8 pad2240[8800 - 8768];
    /* 0x2260 */ f32 f8800;
    /* 0x2264 */ f32 f8804;
    /* 0x2268 */ u8 pad2268[9668 - 8808];
    /* 0x25C4 */ s32 w9668;
    /* 0x25C8 */ u8 pad25c8[9716 - 9672];
    /* 0x25F4 */ u8 b9716;
    /* 0x25F5 */ u8 pad25f5[9836 - 9717];
    /* 0x266C */ f32 fhist[32];
    /* 0x26EC */ s32 w9964;
    /* 0x26F0 */ s32 w9968;
    /* 0x26F4 */ s32 w9972;
    /* 0x26F8 */ s32 w9976;
    /* 0x26FC */ u8 pad26fc[10296 - 9980];
    /* 0x2838 */ f32 f10296;
    /* 0x283C */ f32 f10300;
    /* 0x2840 */ f32 f10304;
} func_004EA708_P;
typedef struct { u8 pad[432]; s32 a; s32 b; } HeroSpeeds;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 pad0[152];
    u8 f98[264];
    f32 f1A0;
    u8 f1A4[4];
    f32 f1A8;
    u8 pad1AC[5380];
    s32 f16B0;
    u8 pad16B4[3893];
    u8 f25E9;
    u8 pad25EA[10];
    u8 f25F4;
} HeroTurnState;

typedef union {
    s128 q;
    f32 f[4];
} HeroRailPoint;
typedef struct {
    u8 pad0[516];
    s16 f516;
    u8 pad518[616];
    u8 f1134;
    u8 pad1135[545];
    s32 f1680;
    s32 f1684;
    f32 f1688;
    s32 f1692;
    u8 pad1696[12];
    s32 f1708;
    u8 pad1712[7964];
    s32 f9676;
} HeroRailSearchState;

typedef struct {
    u8 pad0[0xE78];
    u8 *objects[2];
    u32 padp;
    u32 pending;
    u8 pad1[0x25C0 - 0xE88];
    void *resource;
    u8 pad2[0x25E4 - 0x25C4];
    u8 disabled;
    u8 pad3[4];
    u8 enabled;
    u8 pad4;
    u8 active;
    u8 mode;
} HeroFireResumeState;

typedef struct HeroBodyShape {
    /* 0x000 */ u8 pad0[0x80];
    /* 0x080 */ S_4E56A8vec v80;
    /* 0x090 */ u8 pad90[0x1B8 - 0x90];
    /* 0x1B8 */ s32 f1B8;
    /* 0x1BC */ u8 pad1BC[0x260 - 0x1BC];
    /* 0x260 */ S_4E56A8vec v260;
    /* 0x270 */ f32 top;
    /* 0x274 */ f32 bottom;
    /* 0x278 */ f32 top_target;
    /* 0x27C */ f32 bottom_target;
    /* 0x280 */ f32 radius_target;
    /* 0x284 */ f32 radius;
    /* 0x288 */ f32 radius_vel;
    /* 0x28C */ u8 pad28C[0x2A7 - 0x28C];
    /* 0x2A7 */ u8 wall_hit;
    /* 0x2A8 */ u8 pad2A8[0x360 - 0x2A8];
    /* 0x360 */ s32 f360;
    /* 0x364 */ u8 pad364[0x46E - 0x364];
    /* 0x46E */ u8 f46E;
    /* 0x46F */ u8 pad46F[0x47C - 0x46F];
    /* 0x47C */ s16 f47C;
    /* 0x47E */ u8 pad47E[0x488 - 0x47E];
    /* 0x488 */ f32 f488;
    /* 0x48C */ u8 pad48C[0x1474 - 0x48C];
    /* 0x1474 */ u8 f1474;
    /* 0x1475 */ u8 pad1475;
    /* 0x1476 */ u8 f1476;
    /* 0x1477 */ u8 pad1477[0x25C4 - 0x1477];
    /* 0x25C4 */ s32 move_state;
    /* 0x25C8 */ s32 pad25C8;
    /* 0x25CC */ s32 control_mode;
    /* 0x25D0 */ s32 pad25D0;
    /* 0x25D4 */ s32 prev_control_mode;
    /* 0x25D8 */ u8 pad25D8[0x25E0 - 0x25D8];
    /* 0x25E0 */ s32 f25E0;
    /* 0x25E4 */ u8 vehicle_mode;
} HeroBodyShape;

typedef struct {
    u8 pad0[0xC18];
    f32 anim_frame;
    f32 frame_step;
} HeroAnimFrameStep;

typedef struct HeroWalkTurnState {
    u8 pad0[0x3EF];
    u8 skidding;
    u8 pad1[0x25E9 - 0x3F0];
    u8 firing;
    u8 pad2[0x2838 - 0x25EA];
    f32 speed;
} HeroWalkTurnState;

typedef struct {
    u8 pad0[0x1FC];
    s16 h1FC;
    u8 pad1FE[0xC0C - 0x1FE];
    s32 wC0C;
    u8 padC10[0xE80 - 0xC10];
    u8 *overlayE80;
    u8 padE84[0x25C0 - 0xE84];
    u8 *res25C0;
    u8 pad25C4[0x25CC - 0x25C4];
    s32 w25CC;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 b25E9;
    u8 pad25EA[0x27FC - 0x25EA];
    void *obj27FC;
    u8 pad2800[0x287C - 0x2800];
    s16 h287C;
} HeroExtraLayerState;

typedef struct {
    u8 pad0[0x18];
    s32 category;
    u8 pad1C[0x24 - 0x1C];
    s32 primary;
    s32 held;
    s32 alternate;
    s32 flags;
    u8 pad34[0xF0 - 0x34];
    /* size 0xF0 */
} HeroWeaponRow;
typedef struct {
    u8 first[0x600];
    u8 second[0x600];
} HeroLayerPoseBuffers;

typedef struct {
    u8 pad0[0xE78];
    s32 slots[2];
    s32 padE80;
    s32 cancel;
    u8 padE88[0x1180 - 0xE88];
    s32 idleTimer;
    u8 pad1184[0x15A0 - 0x1184];
    f32 stick;
    u8 pad15A4[0x25C0 - 0x15A4];
    s32 moby;
    s32 pad25C4;
    s32 pad25C8;
    s32 controlMode;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 active;
    u8 pad25EA;
    u8 flags;
    u8 dual;
    u8 pad25ED[0x2830 - 0x25ED];
    s32 animation;
    s32 item;
    u8 pad2838[0x2874 - 0x2838];
    s16 suppressed;
} HeroFireAnimState;
typedef struct {
    u8 pad0[8];
    f32 weight;
    u8 pad0C[0x38 - 0xC];
    u8 *first;
    u8 *second;
} HeroFireLayer;

/* localdecomp:start func_L01_004E8EE0 */

extern u8 D_00142CAE[];
extern u8 hero[];
extern u8 hero_position[];

extern s32 rail_nearest(s128 *, s32 *, s128 *, s32 *, f32 *, s32 *, s32, s32, s32);

/* Looks each frame for a rail the hero can get on, when the grind boots are owned and his state
   allows it. A rail point from 0.5 below to 0.57 above his feet is stored in the hero's block
   and sets the rail-found word at +0x5DC. */
void hero_find_rail(void) {
    u8 *ratchet;
    u8 *e;
    u8 *ratchet_position;
    s32 state_type;
    s128 points[2];
    s32 w48;
    s32 w52;
    f32 f56;
    s32 w60;
    f32 height_above_rail;

    if (D_00142CAE[0] == 0) {
        return;
    }
    ratchet = hero;
    *(s32 *)(ratchet + 1500) = 0;
    if (*(s16 *)(ratchet + 500) != 0) {
        return;
    }
    state_type = *(s32 *)(ratchet + 9676);
    if (state_type == 2 || state_type == 0 || state_type == 1 || state_type == 6) {
        goto go;
    }
    if (*(s32 *)(ratchet + 9668) == 1) {
        goto go;
    }
    if ((u32)(*(s32 *)(ratchet + 9668) - 40) < 2) {
        if (*(s32 *)(ratchet + 1504) != 0 || *(s32 *)(ratchet + 1588) != 0) {
            goto go;
        }
    }
    if (state_type != 4) {
        return;
    }
    if (ratchet[1134] == 0 && *(s16 *)(ratchet + 502) == 0) {
        return;
    }
go:
    ratchet_position = hero_position;
    points[1] = *(s128 *)ratchet_position;
    if (rail_nearest(&points[1], &w48, &points[0], &w52, &f56, &w60, 0, 0, 0) == 0) {
        return;
    }
    ratchet = ratchet_position - 0x80;
    if (*(s32 *)(ratchet + 9668) == 40 && *(s32 *)(ratchet + 1588) != 0 && w48 == *(s32 *)(ratchet + 1488)) {
        return;
    }
    e = hero;
    height_above_rail = *(f32 *)(e + 136) - ((f32 *)&points[0])[2];
    if (!(-0.5f < height_above_rail)) {
        return;
    }
    if (!(height_above_rail < 0.57f) && *(s16 *)(e + 502) == 0) {
        return;
    }
    *(s128 *)(e + 1392) = points[0];
    *(s32 *)(e + 1488) = w48;
    *(s32 *)(e + 1492) = w52;
    *(f32 *)(e + 1496) = f56;
    *(s32 *)(e + 1524) = w60;
    *(s32 *)(e + 1500) = 1;
}
/* localdecomp:end func_L01_004E8EE0 */

/* localdecomp:start func_L01_004E9090 */
extern void hero_point_local(s32, s32, f32, f32, f32);
/* Writes to out the world position of the point 0.3 ahead of the hero and 1.34 above his feet
   (at his hands). */
void hero_hands_point(s32 out) {
    hero_point_local(out, 1, 0.3f, 0.0f, 1.34f);
}
/* localdecomp:end func_L01_004E9090 */

/* localdecomp:start func_L01_004E90C8 */
extern s32 rail_nearest(s128 *, s32 *, s128 *, s32 *, f32 *, s32 *, s32, s32, s32);
extern void hero_hands_point(s32 a0);
extern u8 hero[];



extern s128 hero_rail_point;
extern u8 *hero_pad;

/* Looks for a rail near the hero's hands while he is in state type 4 (with byte +0x46E clear), 2
   or 15, and records it with the found flag at +0x69C when the hands are less than 0.7 above to
   0.4 below it (1.2 above when bit 7 of the pad word is set). */
void hero_find_zipline(void) {
    HeroRailPoint hands_point;
    HeroRailPoint rail_point;
    s32 i48;
    s32 i52;
    f32 f56;
    s32 i60;
    f32 min_height;
    f32 height_above_rail;
    s32 state_type;
    HeroRailSearchState *g;
    s128 *pv;

    (*(HeroRailSearchState *)&hero).f1692 = 0;
    if ((*(HeroRailSearchState *)&hero).f516 != 0) {
        return;
    }
    ((void (*)(HeroRailPoint *))hero_hands_point)(&hands_point);
    state_type = (*(HeroRailSearchState *)&hero).f9676;
    if ((state_type == 4 && (*(HeroRailSearchState *)&hero).f1134 == 0) || state_type == 2 || state_type == 15) {
        if (((s32 (*)(HeroRailPoint *, s32 *, HeroRailPoint *, s32 *, f32 *, s32 *, s32, s32, s32))rail_nearest)(&hands_point, &i48, &rail_point, &i52, &f56, &i60, 0, 0, 1) == 0) {
            return;
        }
        height_above_rail = hands_point.f[2] - rail_point.f[2];
        min_height = -0.7f;
        if (*(s32 *)(hero_pad + 420) & 0x80) {
            min_height = -1.2f;
        }
        if (min_height < height_above_rail && height_above_rail < 0.4f) {
            pv = &hero_rail_point;
            *pv = rail_point.q;
            g = (HeroRailSearchState *)((u8 *)pv - 1648);
            g->f1680 = i48;
            g->f1684 = i52;
            g->f1688 = f56;
            g->f1708 = i60;
            g->f1692 = 1;
        }
    }
}
/* localdecomp:end func_L01_004E90C8 */

/* localdecomp:start func_L01_004E9200 */
extern u8 hero[];

/* Returns the moby of the hero's item slot when the slot's state is 2 (item in place), else 0. */
s32 hero_item_moby_in_slot(s32 slot) {
    void *slot_base;

    slot_base = (slot * 0x50) + hero;
    if ((*(s32 *)((u8 *)slot_base + 0x1224)) == 2) {
        return (*(s32 *)((u8 *)slot_base + 0x1200));
    }
    return 0;
}
/* localdecomp:end func_L01_004E9200 */

/* localdecomp:start func_L01_004E9238 */
extern u8 hero[];

/* Returns the item in the hero's item slot when the slot's state is 2 (item in place), else -1. */
s32 hero_item_in_slot(slot)
s32 slot;
{
    u8 *slot_base = (slot * 0x50) + hero;

    if (*(s32 *)(slot_base + 0x1224) == 2) {
        return *(s32 *)(slot_base + 0x1228);
    }
    return -1;
}
/* localdecomp:end func_L01_004E9238 */

/* localdecomp:start func_L01_004E9270 */
extern s32 hero_item_in_slot();

/* Returns whether the item in place in an item slot is number 30. The slot is passed straight
   through to hero_item_in_slot. */
int func_L01_004E9270(void)
{
    return hero_item_in_slot() == 30;
}
/* localdecomp:end func_L01_004E9270 */

/* localdecomp:start func_L01_004E9298 */
extern s32 hero_item_in_slot();

/* Returns whether the item in place in an item slot is number 23. The slot is passed straight
   through to hero_item_in_slot. */
int func_L01_004E9298(void)
{
    return hero_item_in_slot() == 23;
}
/* localdecomp:end func_L01_004E9298 */

/* localdecomp:start func_L01_004E92C0 */
extern s32 hero_item_in_slot();

/* Returns 1 when the item in place in an item slot is number 13, 14, 28 or 29, else 0. The slot
   is passed straight through to hero_item_in_slot. */
s32 func_L01_004E92C0(void) {
    s32 item = hero_item_in_slot();

    if (item == 13 || item == 28 || item == 29 || item == 14) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004E92C0 */

/* localdecomp:start func_L01_004E9308 */
extern u8 hero[];

/* Returns 1 in hero state types 17 and 18 (swimming) and in states 108, 119, 120 and 132, where
   the hand item cannot be fired, else 0. */
int hero_hand_blocks_firing(void)
{
    HeroStateAndType *ratchet = &(*(HeroStateAndType *)&hero);
    if ((u32)(ratchet->b - 17) < 2 || ratchet->a == 108 || ratchet->a == 132 || ratchet->a == 120 || ratchet->a == 119) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004E9308 */

/* localdecomp:start func_L01_004E9358 */
/* Returns the sequence given, or the moby's byte at +0xA9 when the sequence is 255. */
s32 moby_anim_resolve_sequence(u8 *moby, s32 sequence) {
    if (sequence == 255) sequence = moby[169];
    return sequence;
}
/* localdecomp:end func_L01_004E9358 */

/* localdecomp:start func_L01_004E9370 */
extern f32 D_001A57F8[];

/* Returns 1 for the hero sequences that the arm hold layers do not follow, else 0. Also writes
   the arm lift in radians: -55 degrees in sequence 50, -75 degrees in 28, 29 and 31 once
   D_001A57F8 (probably the animation frame) is past 25, otherwise 0. */
s32 hero_arms_rest(s32 sequence, f32 *lift)
{
    *lift = 0.0f;
    switch (sequence) {
    case 50:
        *lift = -0.95993108f;
        return 1;
    case 44: case 45: case 66: case 67:
    case 72: case 80: case 84: case 85:
        return 1;
    case 28: case 29: case 31:
        if (D_001A57F8[0] > 25.0f) {
            *lift = -1.30899691f;
        }
        return 1;
    default:
        return 0;
    }
}
/* localdecomp:end func_L01_004E9370 */

/* localdecomp:start func_L01_004E93F8 */
extern u8 hero[];
/* Returns the hero's yaw from the given number of frames ago, limited to 31 and to the number of
   frames recorded. */
f32 hero_yaw_back(s32 frames_back) {
    s32 back;
    s32 recorded;
    back = frames_back < 32 ? frames_back : 31;
    recorded = (*(HeroYawHistory *)&hero).f26F0;
    if (recorded < back) {
        back = recorded;
    }
    return (*(HeroYawHistory *)&hero).arr[((*(HeroYawHistory *)&hero).f26EC - back + 31) % 32];
}
/* localdecomp:end func_L01_004E93F8 */

/* localdecomp:start func_L01_004E9450 */
extern void enemy_roster_swap();
 
/* Calls `enemy_roster_swap`, which swaps the enemy roster in. */
void hero_enemy_roster_swap(void) {
    enemy_roster_swap();
}
/* localdecomp:end func_L01_004E9450 */

/* localdecomp:start func_L01_004E9470 */
extern u8 hero_position[];
extern S_4E56A8q camera_transform;
extern f32 vec_distance(S_4E56A8vec *a, S_4E56A8vec *b);
extern f32 vec_distance_xy(S_4E56A8vec *a, S_4E56A8vec *b);
extern f32 fast_atan2(f32 a, f32 b);
extern f32 angle_between(f32 a, f32 b);
extern s32 moby_is_class_500_to_540(S_4E56A8m *m);
/* Scores one auto-aim target from the third-person view; lower is better. The score is the
   distance from the hero plus that distance times the yaw off the aim direction, and *rejected
   is set when the target is beyond the range, cone or rise. In hero states 1 and 29 the angles
   are also measured from the camera. 80% of the range is added when `moby_is_class_500_to_540` accepts the
   target or its class byte is 22. */
f32 target_score(S_4E56A8m *moby, f32 aim_yaw, f32 range, f32 cone, f32 rise, s32 *rejected) {
    S_4E56A8g *g;
    S_4E56A8vec position;
    f32 distance;
    f32 yaw_off;
    f32 angle;
    f32 pitch;
    f32 t;
    f32 score;

    *rejected = 0;
    position = (*(S_4E56A8vec *)&hero_position);
    g = (S_4E56A8g *)((u8 *)&(*(S_4E56A8vec *)&hero_position) - 0x80);
    if (g->x25C4 == 20) {
        position.z = g->x338;
    }
    distance = vec_distance(&position, &moby->x10);
    if (range < distance) {
        *rejected = 1;
    }
    yaw_off = angle_between(fast_atan2(moby->x10.x - position.x, moby->x10.y - position.y), aim_yaw);
    angle = yaw_off;
    pitch = angle_between(fast_atan2(vec_distance_xy(&position, &moby->x10), moby->x10.z - position.z), 0.0f);
    if (g->x25C4 == 1 || g->x25C4 == 29) {
        t = angle_between(fast_atan2(moby->x10.x - camera_transform.x0.x, moby->x10.y - camera_transform.x0.y), camera_transform.x18);
        pitch = angle_between(fast_atan2(vec_distance_xy(&camera_transform.x0, &moby->x10), moby->x10.z - camera_transform.x0.z), -camera_transform.x14);
        angle = pitch;
        yaw_off = t + pitch;
        if (pitch < t) {
            angle = t;
        }
    }
    if (0.0f < cone && cone < angle) {
        *rejected = 1;
    }
    if (0.0f < rise && rise < pitch) {
        *rejected = 1;
    }
    score = distance + yaw_off * distance;
    if (moby_is_class_500_to_540(moby) != 0) {
        score += range * 0.8f;
    } else if (moby != 0 && moby->x24 != 0 && moby->x24->x46 == 22) {
        score += range * 0.8f;
    }
    return score;
}
/* localdecomp:end func_L01_004E9470 */

/* localdecomp:start func_L01_004E96E8 */
#include "vu0.h"
extern u8 hero_position[];
extern u8 hero_rotation_matrix[];
extern S_4E56A8q camera_transform;
extern f32 vec_distance(S_4E56A8vec *a, S_4E56A8vec *b);
extern void vec4_transform(Vec4 *out, void *a, void *b);
extern f32 fast_atan2(f32 a, f32 b);
extern f32 angle_between(f32 a, f32 b);
extern f32 vec_length_xy(void *a0);
extern s32 moby_is_class_500_to_540(S_4E56A8m *m);
/* target_search's score of one target in first person (`target_score` is the third-person
 * one): the target's distance from the hero plus the distance times its yaw off the aim direction,
 * measured in the hero's frame (in the camera's when the hero is in state 1 or 29), with *out set
 * when it is beyond the range, the cone or the rise; 80% of the range is added when
 * `moby_is_class_500_to_540` accepts the target. */
f32 target_score_first_person(S_4E56A8m *moby, Vec4 *forward, f32 range, f32 cone, f32 rise, s32 *out, void *view_matrix) {
    Vec4 position, direction, facing, camera_direction;
    u8 *ratchet;
    void *hero_matrix;
    f32 distance, angle, facing_angle, yaw, pitch, limit, result;
    *out = 0;
    position.q = *(s128 *)hero_position;
    ratchet = hero_position - 0x80;
    if (*(s32 *)(ratchet + 0x25C4) == 20 && *(f32 *)(ratchet + 0x338) > 0.0f) {
        position.q = *(s128 *)(ratchet + 0x2F0);
    }
    distance = vec_distance((S_4E56A8vec *)&position, &moby->x10);
    if (range < distance) *out = 1;
    vec_sub_ba(&direction, &moby->x10, &position);
    hero_matrix = hero_rotation_matrix;
    vec4_transform(&direction, &direction, hero_matrix);
    facing.q = forward->q;
    vec4_transform(&facing, &facing, hero_matrix);
    angle = fast_atan2(direction.f[0], direction.f[1]);
    facing_angle = fast_atan2(facing.f[0], facing.f[1]);
    yaw = angle_between(angle, facing_angle);
    limit = yaw;
    pitch = fast_atan2(vec_length_xy(&direction), direction.f[2]);
    if (*(s32 *)((u8 *)hero_matrix + 0x2584) == 1 || *(s32 *)((u8 *)hero_matrix + 0x2584) == 29) {
        vec_sub_ab(&camera_direction, &moby->x10, &camera_transform.x0);
        vec4_transform(&camera_direction, &camera_direction, view_matrix);
        angle = fast_atan2(camera_direction.f[0], camera_direction.f[1]);
        pitch = fast_atan2(vec_length_xy(&camera_direction), camera_direction.f[2]);
        limit = pitch;
        yaw = angle + pitch;
        if (pitch < angle) limit = angle;
    }
    if (0.0f < cone && cone < limit) *out = 1;
    if (0.0f < rise && rise < pitch) *out = 1;
    result = distance + yaw * distance;
    if (moby_is_class_500_to_540(moby)) result += range * 0.8f;
    return result;
}
/* localdecomp:end func_L01_004E96E8 */

/* localdecomp:start func_L01_004E9980 */
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_004E9980;
typedef struct { u8 pad[0x25F4]; u8 first_person; } HeroFirstPersonView;
extern u8 hero[];
extern u8 camera_matrix[];
extern S_4E56A8m *target_mobys[];
extern void matrix_transpose_rotation(void *a0, void *a1);
extern u8 *moby_damage_record(void *);
extern f32 target_score_first_person(S_4E56A8m *moby, Vec4 *forward, f32 range, f32 cone, f32 rise, s32 *out, void *view_matrix);
extern f32 target_score(S_4E56A8m *m, f32 a, f32 b, f32 c, f32 d, s32 *out);
extern void vec_set_length(void *, s32, float);
extern s32 coll_line(void *, void *, s32, s32, s32);
/* target_search: the best target in the target list (flag 0x1000) within range, cone and rise,
 * optionally of one class category only (5: lock-on, with a nonzero first word of target data)
 * and only when a ray from the hero reaches it. */
S_4E56A8m *target_search(void *aim, f32 range, f32 yaw, f32 cone, f32 rise, s32 cls, s32 in_sight) {
    struct { s128 view[4]; s128 start; Vec_004E9980 end; s32 reject; } local;
    s32 i;
    S_4E56A8m *m;
    S_4E56A8m *best = 0;
    f32 score, best_score = 100000000.0f;

    if (((HeroFirstPersonView *)hero)->first_person) {
        matrix_transpose_rotation(local.view, camera_matrix);
    }
    i = 0;
    while ((m = target_mobys[i]) != 0) {
        if (cls != -1 && m->x24->x46 != cls) goto next;
        if (cls == 5) {
            u8 *data = moby_damage_record(m);
            if (!data || *(f32 *)data == 0.0f) goto next;
        }
        if (*(u16 *)((u8 *)m + 0x34) & 0x1000) {
            if (((HeroFirstPersonView *)hero)->first_person) {
                score = target_score_first_person(m, aim, range, cone, rise, &local.reject, local.view);
            } else {
                score = target_score(m, yaw, range, cone, rise, &local.reject);
            }
            if (!local.reject && score < best_score) {
                if (in_sight) {
                    local.start = *(s128 *)(hero + 0xE0);
                    vec_set_length(&local.end, (s32)((u8 *)m + 0xE0), 1.0f);
                    vec_add_ab(&local.end, &local.end, (u8 *)m + 0x10);
                    if (coll_line(&local.start, &local.end, 2, 0, 0)) goto next;
                }
                best_score = score;
                best = m;
            }
        }
next:
        i++;
    }
    return best;
}
/* localdecomp:end func_L01_004E9980 */

/* localdecomp:start func_L01_004E9BB0 */
/* Returns sequence 0x60, 0x5E or 0x5C for values 1, 2 and 3, and 0 for anything else. */
s32 hero_hurt_layer_sequence(s32 value) {
    switch (value) {
    case 1: return 0x60;
    case 2: return 0x5E;
    case 3: return 0x5C;
    default: return 0;
    }
}
/* localdecomp:end func_L01_004E9BB0 */

/* localdecomp:start func_L01_004E9C08 */
extern u8 hero[];
extern f32 approach_float(f32 *, f32, f32);
extern void moby_anim_layer_free(HeroAnimatedMoby *, s32 *);
extern void moby_anim_layer_update(u8 *, u8 *);
extern f32 moby_anim_layer_frame_number(u8 *);
typedef struct { u8 *m; s32 keep; f32 target; f32 out; } HeroAnimLayerEntry;
/* Updates an array of animation layers on the hero's moby. A layer flagged at +0x34 fades out by
   0.12 a frame and is freed at zero; the others move their weight towards the entry's target and
   are updated. Each result of `moby_anim_layer_frame_number` is stored in the entry; when the entry has keep
   clear, its layer starts fading once bit 1 of the layer byte +5 is set. */
void hero_anim_layers_update(HeroAnimLayerEntry *entries, s32 count) {
    s32 i = 0;
    u8 *ratchet;
    HeroAnimLayerEntry *entry;
    if (count > i) {
        ratchet = hero;
        entry = entries;
        do {
            u8 *layer = entry->m;
            if (layer != 0 && *(s32 *)(layer + 0x34) != 0) {
                if (approach_float((f32 *)(layer + 8), 0.0f, 0.120000005f) == 0.0f) {
                    moby_anim_layer_free(*(HeroAnimatedMoby **)(ratchet + 0x25C0), (s32 *)entry);
                }
            }
            if (entry->m != 0) {
                if (*(s32 *)(layer + 0x34) == 0) {
                    approach_float((f32 *)(layer + 8), entry->target, 0.3f);
                }
                moby_anim_layer_update(*(u8 **)(ratchet + 0x25C0), layer);
                entry->out = moby_anim_layer_frame_number(layer);
                if (entry->keep == 0 && (*(u8 *)(layer + 5) & 2)) {
                    *(s32 *)(layer + 0x34) = 1;
                    *(s32 *)(layer + 0x28) = 0;
                }
            }
            i++;
            entry++;
        } while (i < count);
    }
}
/* localdecomp:end func_L01_004E9C08 */

LINKER_REMNANT("asm/levels", func_L01_004E9D38);

/* localdecomp:start func_L01_004E9D40 */
__asm__(".extern D_L01_001DBDA8, 4");
extern s32 D_L01_001DBDA8;
extern u8 hero[];
extern u8 hero_extra_layer_pose_buffers[];
extern u8 *moby_damage_record(void *);
extern s32 hero_hurt_layer_sequence(s32);
extern s32 hero_low_health(void);
extern u8 *moby_anim_layer_new(void *, s32, s32, s32);
extern void moby_anim_layer_free(HeroAnimatedMoby *, s32 *);
extern void moby_anim_layer_blend_from_pose(u8 *, u8 *, s32, s32, s32, s32);
extern void moby_anim_layer_update(u8 *, u8 *);
extern f32 approach_float(f32 *, f32, f32);

/* Keeps an extra animation layer (hero +0xE80) on the hero's moby. It is wanted, with a sequence
   that depends on the reason, while he has an object at +0x27FC with a damage record, a nonzero
   halfword at +0x1FC, low health, or a held gun (items 16, 17, 47, 71 and 119) is firing; it
   fades in to its weight and fades out and is freed otherwise. */
void hero_extra_layer_update(void)
{
    s32 wanted = 0;
    s32 sequence = 0;
    s32 item;
    f32 weight = 1.0f;
    u8 *damage_record;
    u8 *layer;

    if ((*(HeroExtraLayerState *)&hero).obj27FC) {
        damage_record = moby_damage_record((*(HeroExtraLayerState *)&hero).obj27FC);
        if (damage_record) {
            wanted = 1;
            sequence = 0x60;
            if (damage_record[0x2C]) {
                sequence = hero_hurt_layer_sequence(damage_record[0x2C]);
                if ((*(HeroExtraLayerState *)&hero).w25CC == 1) {
                    weight = 0.7f;
                }
            }
        }
    }
    if ((*(HeroExtraLayerState *)&hero).h1FC) {
        wanted = 1;
        sequence = hero_hurt_layer_sequence((*(HeroExtraLayerState *)&hero).h287C);
    }
    if (hero_low_health()) {
        s32 anim = (*(HeroExtraLayerState *)&hero).res25C0[0x43];
        wanted = 1;
        if (anim == 0x4A || anim == 0x66 || anim == 0x4E) {
            if (!(*(HeroExtraLayerState *)&hero).wC0C) {
                wanted = 0;
            }
        }
        weight = 0.8f;
        sequence = 0x62;
    }
    item = hero_item_in_slot(0);
    if (item == 0x2F || item == 0x10 || item == 0x11 || item == 0x47 || item == 0x77) {
        if ((*(HeroExtraLayerState *)&hero).b25E9) {
            wanted = 1;
            weight = 0.8f;
            sequence = 0x5D;
        }
    }
    if (wanted) {
        if (!(*(HeroExtraLayerState *)&hero).overlayE80) {
            (*(HeroExtraLayerState *)&hero).overlayE80 = moby_anim_layer_new((*(HeroExtraLayerState *)&hero).res25C0, 0x18, D_L01_001DBDA8, 0x840);
            *(s32 *)((*(HeroExtraLayerState *)&hero).overlayE80 + 8) = 0;
        }
    } else {
        if (!(*(HeroExtraLayerState *)&hero).overlayE80) {
            return;
        }
        if (approach_float((f32 *)((*(HeroExtraLayerState *)&hero).overlayE80 + 8), 0.0f, 0.060000002f) == 0.0f) {
            moby_anim_layer_free((HeroAnimatedMoby *)(*(HeroExtraLayerState *)&hero).res25C0, (s32 *)&(*(HeroExtraLayerState *)&hero).overlayE80);
        }
    }
    layer = (*(HeroExtraLayerState *)&hero).overlayE80;
    if (!layer) {
        return;
    }
    if (!wanted) {
        return;
    }
    approach_float((f32 *)(layer + 8), weight, 0.060000002f);
    *(u8 **)((*(HeroExtraLayerState *)&hero).overlayE80 + 0x38) = hero_extra_layer_pose_buffers;
    *(u8 **)((*(HeroExtraLayerState *)&hero).overlayE80 + 0x3C) = hero_extra_layer_pose_buffers + 0x600;
    if ((*(HeroExtraLayerState *)&hero).overlayE80[0x23] != sequence) {
        moby_anim_layer_blend_from_pose((*(HeroExtraLayerState *)&hero).res25C0, (*(HeroExtraLayerState *)&hero).overlayE80, sequence, 0, 10, 1);
    }
    moby_anim_layer_update((*(HeroExtraLayerState *)&hero).res25C0, (*(HeroExtraLayerState *)&hero).overlayE80);
}
/* localdecomp:end func_L01_004E9D40 */

/* localdecomp:start func_L01_004E9FB0 */
__asm__(".extern D_L01_001DBD48, 8");
__asm__(".extern D_L01_001DBDA0, 8");
extern s32 D_L01_001DBD48[2];
extern s32 D_L01_001DBDA0[2];
extern u8 hero[];
extern u8 moby_class_slots_l01[];
extern u8 *moby_class_table[];
extern u8 hero_joint_springs[];
extern u8 hero_hold_layer_pose_buffers[];
extern u8 hero_hold_layer_short_pose_buffers[];
extern f32 approach_float(f32 *, f32, f32);
extern u8 *moby_anim_layer_new(void *, s32, s32, s32);
extern void moby_anim_layer_free(HeroAnimatedMoby *, s32 *);
extern void moby_anim_layer_update(u8 *, u8 *);
extern s32 moby_anim_resolve_sequence(u8 *, s32);
extern s32 hero_arms_rest(s32, f32 *);
extern u32 hero_sequence_passthrough(s32);
typedef struct {
    u8 pad0[6]; u8 flags[2]; f32 opacity; u8 padC[12]; u8 *icon; u8 pad1C[4];
    u8 ids[2]; u8 modes[2]; f32 progress, scale, speed; s16 transition; u8 active, fading;
    s32 destroy; u8 *buffers[2];
} HeroHoldLayer;
typedef struct { u8 pad0[0x40]; u8 ids[2], modes[2]; f32 progress; } HeroLayerSourceMoby;
typedef struct {
    u8 pad0[0xC0C]; s32 fC0C; u8 padC10[0xE70 - 0xC10];
    HeroHoldLayer *slots[2]; s32 fE78; u8 padE7C[8]; s32 fE84;
    u8 padE88[0x25C0 - 0xE88]; HeroLayerSourceMoby *f25C0;
    u8 pad25C4[0x25EC - 0x25C4]; u8 f25EC; u8 pad25ED[3]; u8 f25F0;
} HeroHoldLayerState;
typedef struct {
    u8 pad0[0x5E4]; f32 f5e4; u8 pad5e8[0x624 - 0x5E8]; f32 f624, f628;
    u8 pad62c[0x694 - 0x62C]; f32 f694; u8 pad698[0x6D4 - 0x698]; f32 f6d4, f6d8;
} HeroClavicleSprings;

/* Updates the two arm hold layers each frame: the right arm's for hold type 1 or 2 and the
   left's for 2. A layer follows the hero moby's sequence, keyframes and progress, blends between
   sequences, and lifts the clavicle springs for the sequences hero_arms_rest lists. Layers fade
   out and are freed when not wanted. */
void hero_hold_layers_update(void)
{
    s32 i, j, wanted, sequence_changed, arms_rest; struct { s16 v; } transition; f32 lift;
    HeroHoldLayer *p;
    for (i = 0; i < 2; i++) {
        HeroHoldLayerState *g = (HeroHoldLayerState *)hero;
        HeroHoldLayer *t0 = ((HeroHoldLayerState *)hero)->slots[i];
        if (t0 && t0->destroy) {
            if (approach_float(&t0->opacity, 0.0f, 0.120000005f) == 0.0f)
                moby_anim_layer_free((HeroAnimatedMoby *)g->f25C0, (s32 *)&((HeroHoldLayerState *)hero)->slots[i]);
        } else {
            wanted = 0;
            if (g->f25EC && (i == 0 || g->f25EC == 2)) wanted = 1;
            { HeroHoldLayerState *k = (HeroHoldLayerState *)hero;
            if (k->f25F0) {
                wanted = 0;
                if (((HeroHoldLayerState *)hero)->slots[i]) ((HeroHoldLayerState *)hero)->slots[i]->destroy = 1;
            } }
            if (wanted) {
                HeroHoldLayerState *h = (HeroHoldLayerState *)hero;
                if (!((HeroHoldLayerState *)hero)->slots[i]) {
                    ((HeroHoldLayerState *)hero)->slots[i] = (HeroHoldLayer *)moby_anim_layer_new(h->f25C0, D_L01_001DBD48[i], D_L01_001DBDA0[i], 0x3C0);
                    ((HeroHoldLayerState *)hero)->slots[i]->opacity = 0.0f;
                    ((HeroHoldLayerState *)hero)->slots[i]->icon = moby_class_table[moby_class_slots_l01[i + 1]];
                }
            } else {
                HeroHoldLayerState *h = (HeroHoldLayerState *)hero;
                if (!((HeroHoldLayerState *)hero)->slots[i]) continue;
                if (approach_float(&((HeroHoldLayerState *)hero)->slots[i]->opacity, 0.0f, 0.18f) == 0.0f)
                    moby_anim_layer_free((HeroAnimatedMoby *)h->f25C0, (s32 *)&((HeroHoldLayerState *)hero)->slots[i]);
            }
        }
        {
        HeroHoldLayerState *h = (HeroHoldLayerState *)hero;
        p = ((HeroHoldLayerState *)hero)->slots[i]; if (!p) continue;
        sequence_changed = h->f25C0->modes[0] != h->f25C0->modes[1];
        if (h->fE78 && !h->fE84)
            approach_float(&p->opacity, 0.0f, 0.18f);
        else if (!p->destroy) approach_float(&p->opacity, 1.0f, 0.3f);
        transition.v = 0;
        if (sequence_changed && ((HeroHoldLayerState *)hero)->fC0C &&
            hero_sequence_passthrough(p->modes[1]) != hero_sequence_passthrough(((HeroHoldLayerState *)hero)->f25C0->modes[1]))
            transition.v = p->modes[0] != p->modes[1];
        p->transition = transition.v;
        arms_rest = hero_arms_rest(g->f25C0->modes[1], &lift);
        if (arms_rest || p->active) {
            if (lift != 0.0f) {
                ((HeroClavicleSprings *)hero_joint_springs)->f6d4 = 0.072000004f; ((HeroClavicleSprings *)hero_joint_springs)->f6d8 = 0.43200004f;
                ((HeroClavicleSprings *)hero_joint_springs)->f694 = lift; ((HeroClavicleSprings *)hero_joint_springs)->f5e4 = lift;
                ((HeroClavicleSprings *)hero_joint_springs)->f624 = 0.072000004f; ((HeroClavicleSprings *)hero_joint_springs)->f628 = 0.43200004f;
            }
            if (arms_rest && (!p->active || p->modes[1])) {
                if (p->modes[0] == p->modes[1] || p->progress > 0.5f) { p->modes[0] = p->modes[1]; p->ids[0] = p->ids[1]; }
                { u8 v = 1; p->active = v; p->speed = 0.083333336f; p->progress = 0.0f; v = 0; p->modes[1] = v; p->ids[1] = 0; p->scale = 1.0f; p->fading = 0; }
            }
            if (!arms_rest) {
                if (!p->fading) {
                    p->modes[1] = moby_anim_resolve_sequence((u8 *)g->f25C0, g->f25C0->modes[1]);
                    p->fading = 1; p->ids[1] = 0; p->progress = 0; p->scale = 0;
                } else {
                    p->progress += 0.120000005f; if (p->progress > 1.0f) p->progress = 1.0f;
                    if (p->progress == 1.0f) p->active = 0;
                }
            } else p->scale = 1.0f;
            { s32 k;
            for (k = 0; k < 2; k++) {
                if (p->modes[k] < 23) { p->flags[k] = 1; p->buffers[k] = hero_hold_layer_short_pose_buffers + (i * 2 + k) * 0x400; }
                else { p->flags[k] = 0; p->buffers[k] = hero_hold_layer_pose_buffers + (i * 2 + k) * 0x600; }
            }
            }
            moby_anim_layer_update((u8 *)g->f25C0, (u8 *)p);
        } else {
            if (!p->transition) for (j = 0; j < 2; j++) {
                if (sequence_changed && j != 1) continue;
                p->modes[j] = moby_anim_resolve_sequence((u8 *)((HeroHoldLayerState *)hero)->f25C0, ((HeroHoldLayerState *)hero)->f25C0->modes[j]);
            }
            if (p->transition) {
                p->progress += 0.18f;
                if (p->progress >= 1.0f) { p->modes[0] = p->modes[1]; p->ids[0] = p->ids[1]; p->transition = 0; }
            } else {
                if (!sequence_changed) {
                    p->ids[0] = g->f25C0->ids[0];
                    p->ids[1] = g->f25C0->ids[1];
                    p->progress = g->f25C0->progress;
                } else {
                    p->ids[1] = g->f25C0->ids[1];
                    p->progress = g->f25C0->progress;
                }
            }
            { s32 l;
            for (l = 0; l < 2; l++) {
                if (p->modes[l] < 23) { p->flags[l] = 1; p->buffers[l] = hero_hold_layer_short_pose_buffers + (i * 2 + l) * 0x400; }
                else { p->flags[l] = 0; p->buffers[l] = hero_hold_layer_pose_buffers + (i * 2 + l) * 0x600; }
            }
            }
            moby_anim_layer_update((u8 *)g->f25C0, (u8 *)p);
        }
        }
    }
}
/* localdecomp:end func_L01_004E9FB0 */

/* localdecomp:start func_L01_004EA638 */
extern u8 hero[];
extern u8 item_weapon_rows[];
extern HeroWeaponRow weapon_table_l01[];
extern HeroLayerPoseBuffers hero_fire_layer_pose_buffers[];
__asm__(".extern D_L01_001DBD48, 8");
__asm__(".extern D_L01_001DBDA0, 8");
extern s32 D_L01_001DBD48[2];
extern s32 D_L01_001DBDA0[2];
extern s32 hero_item_in_slot();
extern u8 *moby_anim_layer_new(void *, s32, s32, s32);
extern void moby_anim_layer_set(void *, u8 *, s32, s32, s32, s32);

/* Starts the arms-only firing layers again, one or two for two-handed items, when a held gun is
   firing. Does nothing unless the first argument is 0 and the second is nonzero. */
void hero_fire_layers_resume(s32 arg0, s32 arg1) {
    s32 sequence, i;

    if (((HeroFireResumeState *)hero)->disabled || !((HeroFireResumeState *)hero)->enabled ||
        !((HeroFireResumeState *)hero)->active || arg0 || !arg1)
        return;

    sequence = ((HeroWeaponRow *)((u8 *)weapon_table_l01 + item_weapon_rows[hero_item_in_slot(0)] * 0xF0))->held;
    if (sequence == -1)
        return;

    for (i = 0; i < 2; i++) {
        u8 *layer;

        if (((HeroFireResumeState *)hero)->objects[i])
            continue;
        if (i == 1 && ((HeroFireResumeState *)hero)->mode != 2)
            break;

        layer = moby_anim_layer_new(((HeroFireResumeState *)hero)->resource, D_L01_001DBD48[i], D_L01_001DBDA0[i], 0x3C0);
        ((HeroFireResumeState *)hero)->objects[i] = layer;
        if (layer) {
            ((HeroFireResumeState *)hero)->pending = 0;
            *(s32 *)(layer + 8) = 0;
            *(u8 **)(layer + 0x38) = hero_fire_layer_pose_buffers[i].first;
            *(u8 **)(layer + 0x3C) = hero_fire_layer_pose_buffers[i].second;
            moby_anim_layer_set(((HeroFireResumeState *)hero)->resource, layer, sequence, 0, 12, 1);
            *(f32 *)(layer + 0x28) = 1.0f;
        }
    }
}
/* localdecomp:end func_L01_004EA638 */

/* localdecomp:start func_L01_004EA7D8 */
/* fabs is the game's fabs_asm (include/vu0.h) at every site of this file. */
#include "vu0.h"
extern u8 hero[];
extern u8 item_weapon_rows[];
extern HeroWeaponRow weapon_table_l01[];
extern u8 camera_setting[];
__asm__(".extern D_L01_001DBD48, 8");
__asm__(".extern D_L01_001DBDA0, 8");
extern s32 D_L01_001DBD48[2];
extern s32 D_L01_001DBDA0[2];
extern HeroLayerPoseBuffers hero_fire_layer_pose_buffers[];

extern void hero_glance_reset(void);
extern s32 rand_int();
extern void hero_anim_set(s32, s32, f32);
extern void moby_anim_layer_free(HeroAnimatedMoby *, s32 *);
extern u8 *moby_anim_layer_new(void *, s32, s32, s32);
extern void moby_anim_layer_set(void *, u8 *, s32, s32, s32, s32);

/* Starts firing the given item, or the one in the hand for -1: sets the firing flags and plays
   its firing animation on the whole body when standing still enough, else on the arm layers only
   (two for a two-handed item). */
void hero_fire_anim(s32 item)
{
    s32 blend_ticks, body_sequence, arms_sequence, layer_blend_ticks, i;
    HeroFireLayer *layer;
    HeroWeaponRow *row;

    if (item == -1)
        item = hero_item_in_slot(0);
    if (item == -1 || item == 0)
        return;
    ((HeroFireAnimState *)hero)->item = item;
    row = &weapon_table_l01[item_weapon_rows[item]];
    body_sequence = row->primary;
    arms_sequence = row->held;
    if (((HeroFireAnimState *)hero)->controlMode == 12)
        arms_sequence = row->alternate;
    ((HeroFireAnimState *)hero)->active = 1;
    { s32 flags = row->flags; ((HeroFireAnimState *)hero)->flags = flags; }
    blend_ticks = -1;
    if (weapon_table_l01[item_weapon_rows[item]].category == 0)
        blend_ticks = 9;
    else if (body_sequence == 0x31 || item == 0x12 || item == 0x27)
        blend_ticks = 2;
    else if (item == 0x2F)
        blend_ticks = 4;
    layer_blend_ticks = blend_ticks;
    if (layer_blend_ticks < 0)
        layer_blend_ticks = 9;
    hero_glance_reset();
    { s32 t = rand_int(75, 100); ((HeroFireAnimState *)hero)->idleTimer = t; }
    if (((HeroFireAnimState *)hero)->controlMode == 0 && ((HeroFireAnimState *)hero)->suppressed == 0) {
        if (camera_setting[0] != 1 || fabs_asm(((HeroFireAnimState *)hero)->stick) < 0.17453292f) {
            ((HeroFireAnimState *)hero)->animation = body_sequence;
            hero_anim_set(body_sequence, 0, (f32)blend_ticks);
            return;
        }
    }
    if (arms_sequence == -1)
        return;
    for (i = 0; i < 2 && (i != 1 || ((HeroFireAnimState *)hero)->dual == 2); i++) {
        if (((HeroFireAnimState *)hero)->slots[i])
            moby_anim_layer_free((HeroAnimatedMoby *)((HeroFireAnimState *)hero)->moby, &((HeroFireAnimState *)hero)->slots[i]);
        layer = (HeroFireLayer *)moby_anim_layer_new((void *)((HeroFireAnimState *)hero)->moby, D_L01_001DBD48[i], D_L01_001DBDA0[i], 0x3C0);
        ((HeroFireAnimState *)hero)->slots[i] = (s32)layer;
        if (layer) {
            ((HeroFireAnimState *)hero)->animation = arms_sequence;
            ((HeroFireAnimState *)hero)->cancel = 0;
            layer->weight = 1.0f;
            layer->first = hero_fire_layer_pose_buffers[i].first;
            layer->second = hero_fire_layer_pose_buffers[i].second;
            moby_anim_layer_set((void *)((HeroFireAnimState *)hero)->moby, (u8 *)layer, ((HeroFireAnimState *)hero)->animation, 0, layer_blend_ticks, 1);
        }
    }
}
/* localdecomp:end func_L01_004EA7D8 */

/* localdecomp:start func_L01_004EAA80 */
extern u8 hero[];
extern s32 hero_idle_sequence(s32);
extern void hero_anim_set(s32, s32, f32);

/* Ends firing: fades the arm layers out, or puts the idle sequence back on the body, and clears
   the firing and held-firing flags. */
void hero_fire_stop(void)
{
    u8 *ratchet = hero;
    u8 *hero_after;

    if (ratchet[9705] == 0) {
        return;
    }
    if (*(s32 *)(ratchet + 3704) != 0) {
        *(s32 *)(ratchet + 3716) = 1;
    } else if (*(s32 *)(ratchet + 9668) == 0 && (*(u8 **)(ratchet + 9664))[67] == *(s32 *)(ratchet + 10288)) {
        hero_anim_set(hero_idle_sequence(0), 0, -2.0f);
    }
    hero_after = hero;
    hero_after[9705] = 0;
    hero_after[9707] = 0;
}
/* localdecomp:end func_L01_004EAA80 */

/* localdecomp:start func_L01_004EAB10 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    f32 x;
    f32 y;
    u8 pad88[0x8];
    u128_t rot;
    u8 padA0[0x5EC - 0xA0];
    f32 yaw;
    f32 pitch;
    u8 pad5F4[0x640 - 0x5F4];
    f32 target_yaw;
    u8 pad644[0x4];
    u8 *target;
    u8 pad64C[0x6C0 - 0x64C];
    u128_t gun_matrix[3];
    u128_t gun_pos;
    u128_t gun_rot;
    u8 pad710[0xE78 - 0x710];
    u8 *hands[2];
    u8 padE80[0x4];
    s32 holster;
    u8 padE88[0x1434 - 0xE88];
    s16 lock;
    u8 pad1436[0x16B0 - 0x1436];
    s32 camera_mode;
    u8 pad16B4[0x25C0 - 0x16B4];
    void *moby;
    u8 pad25C4[0x25CC - 0x25C4];
    s32 mode;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 active;
    u8 pad25EA[0x1];
    u8 flags;
    u8 pad25EC[0x25F4 - 0x25EC];
    u8 first_person;
    u8 pad25F5[0x2830 - 0x25F5];
    s32 anim;
    s32 item;
} HeroGunState;
extern u8 hero[];
extern u8 item_weapon_rows[];
extern HeroWeaponRow weapon_table_l01[];
extern HeroLayerPoseBuffers hero_fire_layer_pose_buffers[];
extern u8 hero_joint_springs[];
extern s32 ammo_get(s32);
extern void hero_fire_stop(void);
extern s32 hero_item_in_slot();
extern void moby_anim_layer_set(void *, u8 *, s32, s32, s32, s32);
extern void moby_anim_layer_update(u8 *, u8 *);
extern f32 approach_float(f32 *, f32, f32);
extern void moby_anim_layer_free(HeroAnimatedMoby *, s32 *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
/* hero_gun_update: runs the two arm layers of the firing animation (fading in at 0.24 a frame,
 * out at 0.084, or 0.3 when cut), stops firing when the held gun is done, and sets the fire
 * direction (gun_matrix, gun_rot) from the hero's matrix and angles: toward the target in mode 15,
 * else with the yaw turned by the camera's unless in first person. */
void hero_gun_update(void) {
    u128_t matrix[3];
    Vec4 v;
    HeroGunState *ratchet;
    s32 i;
    f32 angle;

    if (((HeroGunState *)hero)->active && ((HeroGunState *)hero)->flags && !ammo_get(-1)) {
        hero_fire_stop();
    }
    for (i = 0; i < 2; i++) {
        s32 item;
        if (!((HeroGunState *)hero)->hands[i]) continue;
        *(u8 **)(((HeroGunState *)hero)->hands[i] + 0x38) = hero_fire_layer_pose_buffers[i].first;
        *(u8 **)(((HeroGunState *)hero)->hands[i] + 0x3C) = hero_fire_layer_pose_buffers[i].second;
        item = hero_item_in_slot(0);
        if (item == ((HeroGunState *)hero)->item) {
            HeroWeaponRow *def = &weapon_table_l01[item_weapon_rows[item]];
            s32 anim = def->held;
            if (((HeroGunState *)hero)->mode == 12) anim = def->alternate;
            if (anim != -1 && ((HeroGunState *)hero)->hands[i][0x23] != anim) {
                ((HeroGunState *)hero)->anim = anim;
                moby_anim_layer_set(((HeroGunState *)hero)->moby, ((HeroGunState *)hero)->hands[i], anim, 0, 7, 1);
            }
        }
        moby_anim_layer_update((u8 *)((HeroGunState *)hero)->moby, ((HeroGunState *)hero)->hands[i]);
        if (((HeroGunState *)hero)->holster) {
            if (((HeroGunState *)hero)->holster == 2) {
                approach_float((f32 *)(((HeroGunState *)hero)->hands[i] + 8), 0.0f, 0.3f);
            } else {
                approach_float((f32 *)(((HeroGunState *)hero)->hands[i] + 8), 0.0f, 0.084000006f);
            }
            if (*(f32 *)(((HeroGunState *)hero)->hands[i] + 8) == 0.0f) {
                moby_anim_layer_free((HeroAnimatedMoby *)((HeroGunState *)hero)->moby, (s32 *)&((HeroGunState *)hero)->hands[i]);
                return;
            }
        } else {
            approach_float((f32 *)(((HeroGunState *)hero)->hands[i] + 8), 1.0f, 0.24000001f);
            if ((((HeroGunState *)hero)->hands[i][5] & 2) && !((HeroGunState *)hero)->flags) {
                ((HeroGunState *)hero)->holster = 1;
                *(s32 *)(((HeroGunState *)hero)->hands[i] + 0x28) = 0;
                ((HeroGunState *)hero)->active = 0;
                return;
            }
        }
    }
    ratchet = (HeroGunState *)hero;
    if (ratchet->mode == 15) {
        u8 *target = ratchet->target;
        u128_t *m;
        if (target) {
            f32 x = ratchet->x;
            f32 y = ratchet->y;
            ratchet->gun_rot = ratchet->rot;
            ((f32 *)&ratchet->gun_rot)[2] = fast_atan2(*(f32 *)(target + 0x10) - x, *(f32 *)(target + 0x14) - y);
            ((f32 *)&ratchet->gun_rot)[1] = -ratchet->pitch;
        } else {
            ratchet->gun_rot = ratchet->rot;
            ((f32 *)&ratchet->gun_rot)[2] = angle_add(ratchet->yaw, ratchet->target_yaw);
            ((f32 *)&ratchet->gun_rot)[1] = -ratchet->pitch;
        }
        m = ((HeroGunState *)hero)->gun_matrix;
        mat3_from_euler_vu0(m, m + 4);
        qzero(m + 3);
        *(f32 *)(m + 3) = 1.0f;
        vec_rotate_by_matrix(m + 3, m + 3, m);
        return;
    }
    angle = 0.0f;
    if (ratchet->lock == 0 && (ratchet->camera_mode != 1 || !pad_pressed_within(40, 2, 0, 0))) {
        u8 *camera = hero_joint_springs;
        f32 yaw = *(f32 *)(camera + 0xF8);
        angle = angle_add(*(f32 *)(camera + 0x1A8), yaw);
    }
    qzero(&v);
    v.f[2] = angle;
    mat3_from_euler_vu0(matrix, &v);
    {
        u128_t *m = ((HeroGunState *)hero)->gun_matrix;
        u8 *moby;
        matrix_multiply(m, m, matrix);
        moby = ((HeroGunState *)hero)->moby;
        m[0] = *(u128_t *)(moby + 0xC0);
        m[1] = *(u128_t *)(moby + 0xD0);
        m[2] = *(u128_t *)(moby + 0xE0);
        qzero(&((HeroGunState *)hero)->gun_pos);
        *(f32 *)&((HeroGunState *)hero)->gun_pos = 1.0f;
        vec_rotate_by_matrix(&((HeroGunState *)hero)->gun_pos, &((HeroGunState *)hero)->gun_pos, ((HeroGunState *)hero)->gun_matrix);
        ((HeroGunState *)hero)->gun_rot = ((HeroGunState *)hero)->rot;
        if (!((HeroGunState *)hero)->first_person) {
            ((f32 *)&((HeroGunState *)hero)->gun_rot)[2] = angle_add(((f32 *)&((HeroGunState *)hero)->gun_rot)[2], angle);
        }
    }
}
/* localdecomp:end func_L01_004EAB10 */

/* localdecomp:start func_L01_004EAEE8 */
extern void hero_hold_layers_update(void);
extern void hero_gun_update();
extern void hero_extra_layer_update();
/* Runs the hero's per-frame hand work: the arm hold layers, the gun firing update and the extra
   animation layer. */
void hero_hand_update(void) {
    hero_hold_layers_update();
    hero_gun_update();
    hero_extra_layer_update();
}
/* localdecomp:end func_L01_004EAEE8 */

/* localdecomp:start func_L01_004EAF18 */
typedef int s64_4EAF18 __attribute__((mode(DI)));

typedef struct {
    u8 pad0[0x234];
    s32 giant_clank;
    u8 pad238[0x1200 - 0x238];
    u8 *hand_moby;
    u8 pad1204[0x1210 - 0x1204];
    s32 fire_button;
    s32 w1214;
    u8 b1218;
    u8 pad1219[0x1224 - 0x1219];
    s32 hand_mode;
    s32 item_in_hand;
    u8 pad122C[0x1250 - 0x122C];
    u8 *p1250;
    u8 *p1254;
    u8 pad1258[0x1274 - 0x1258];
    s32 w1274;
    s32 w1278;
    u8 pad127C[0x12A0 - 0x127C];
    u8 *p12A0;
    u8 pad12A4[0x12C4 - 0x12A4];
    s32 w12C4;
    s32 w12C8;
    u8 pad12CC[0x12F0 - 0x12CC];
    u8 *back_pack;
    u8 *back_clank;
    u8 pad12F8[0x1314 - 0x12F8];
    s32 back_state;
    s32 back_item;
    u8 pad131C[0x1340 - 0x131C];
    u8 *p1340;
    u8 *p1344;
    u8 *p1348;
    u8 pad134C[0x1364 - 0x134C];
    s32 w1364;
    s32 w1368;
    u8 pad136C[0x1390 - 0x136C];
    u8 *p1390;
    u8 pad1394[0x13B4 - 0x1394];
    s32 w13B4;
    s32 w13B8;
    u8 pad13BC[0x25C0 - 0x13BC];
    u8 *body_moby;
    u8 pad25C4[0x25EC - 0x25C4];
    u8 hold_type;
    u8 pad25ED[0x25F8 - 0x25ED];
    s32 w25F8;
    u8 pad25FC[0x2614 - 0x25FC];
    s32 w2614;
    u8 pad2618[0x2620 - 0x2618];
    s32 w2620;
    u8 pad2624[0x2884 - 0x2624];
    s16 h2884;
} HeroItemSpawnState;

typedef struct {
    u8 pad0[0x24];
    u8 *cls;
    u8 pad28[0x31 - 0x28];
    u8 drawn;
    u16 draw_dist;
    u16 mode;
    u8 pad36[0x38 - 0x36];
    s64_4EAF18 d38;
    u8 pad40[0x63 - 0x40];
    u8 b63;
    u8 *update;
    u8 pad68[0x7E - 0x68];
    u8 armor_tint;
} HeroItemSpawnMoby;

typedef struct {
    u8 pad0[6];
    u8 metal;
} ItemMobyClass;

typedef struct {
    u8 pad0[0x10];
    s32 class_a;
    s32 class_b;
    u8 hold;
    u8 pad19[0x8A - 0x19];
    u16 max_ammo;
    u8 padEnd[0xF0 - 0x8C];
} R_4EAF18;

typedef struct {
    u8 pad0[0x30];
    u8 b30;
    u8 b31;
    u8 pad32[0x40 - 0x32];
    s16 h40;
    u8 pad42[0x4C - 0x42];
    s16 h4C;
    u8 pad4E[0x78 - 0x4E];
    s32 w78;
} PlayerSaveItems;

extern u8 hero[];
extern u8 item_weapon_rows[];
extern s32 item_ammo[];
extern s32 equipped_gun[2];
extern s32 equipped_suit[2];
extern u8 player_bolts[];
extern u8 D_00142CA5[];
extern u8 wrench_pickup_long_range[];
extern u8 item_owned_1e_us[];
extern u8 hero_has_nanopak[];
typedef struct {
    u8 pad0[0x4590];
    struct {
        s32 cls;
        u8 pad4[0x10];
    } e[48];
} Z_4EAF18;
extern Z_4EAF18 disc_toc[];
typedef struct {
    u8 pad0[0xA0];
    s16 h_a0;
    u8 padA2[0xB0 - 0xA2];
} Q_4EAF18;
extern Q_4EAF18 D_001A6A10[];
extern u8 moby_class_slots_l01[];
extern u8 *moby_class_table[];
extern s32 frame_flip_count;
extern s32 frame_counter;
extern HeroWeaponRow weapon_table_l01[];
extern void *moby_spawn(s32, s32);
extern void moby_remove(S_4E8698o *a0);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void fill_words(void *, s32, s32);
extern void gadget_select(s32);
extern void thruster_pack_flame_spawn(s32);
extern s32 skin_get(void);

/* hero_spawn_item_mobys: spawns the mobys of the hand item, the back pack and Clank, the suit,
 * the boots and the four extra slots (open-rac-engine: hero_spawn_item_mobys). The globals
 * `equipped_gun`..4C4C are the equipped gun, boots, suit and back slots; declared as two
 * 2-word arrays so gcc keeps their stores out of delay slots, as retail does. */
void hero_spawn_item_mobys(void)
{
    s32 equipped, item, back, hide_armor, i, moby_class;
    HeroItemSpawnMoby *hand_moby, *pack_moby, *clank_moby, *suit_moby, *boot_moby, *second_boot_moby, *item5_moby, *item26_moby, *item32_moby, *item30_moby;

    if (((HeroItemSpawnState *)hero)->hand_moby == 0 && frame_flip_count > ((HeroItemSpawnState *)hero)->w1214) {
        if (((HeroItemSpawnState *)hero)->w25F8 == 0 || ((HeroItemSpawnState *)hero)->w25F8 == ((HeroItemSpawnState *)hero)->w2614) {
            item = ((HeroItemSpawnState *)hero)->w2614;
            if (item == 0) {
                if (((PlayerSaveItems *)player_bolts)->b30 != 0 || (equipped = equipped_gun[0]) == 0) {
                    item = 9;
                } else {
                    item = equipped;
                }
            }
            moby_class = ((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[item]].class_a;
            if (!(moby_class_slots_l01[moby_class] != 0xFF && moby_class_table[moby_class_slots_l01[moby_class]] != 0)) {
                for (i = 0; i < 48; i++) {
                    if (disc_toc[0].e[i].cls == moby_class) {
                        break;
                    }
                }
                if (i == 48) {
                    ((HeroItemSpawnState *)hero)->w2614 = 0;
                    ((PlayerSaveItems *)player_bolts)->b30 = 1;
                    item = 9;
                    equipped_gun[0] = 0;
                }
            }
            gadget_select(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[item]].class_a);
            for (i = 0; i < 3; i++) {
                fill_words(&D_001A6A10[i], 0, 0xB0);
                D_001A6A10[i].h_a0 = -1;
            }
            ((HeroItemSpawnState *)hero)->item_in_hand = item;
            hand_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[item]].class_a, 0x80);
            if (hand_moby != 0) {
                hand_moby->draw_dist = 0x20;
                hand_moby->drawn = 1;
                hand_moby->d38 = *(s64_4EAF18 *)(((HeroItemSpawnState *)hero)->body_moby + 0x38);
                if (hand_moby->cls != 0 && ((ItemMobyClass *)hand_moby->cls)->metal != 0) {
                    hand_moby->b63 = 0x10;
                }
                ((HeroItemSpawnState *)hero)->hand_moby = (u8 *)hand_moby;
                ((HeroItemSpawnState *)hero)->b1218 = 0;
                ((HeroItemSpawnState *)hero)->hand_mode = 2;
                if (((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[item]].max_ammo != 0 && item_ammo[item] == 0) {
                    ((HeroItemSpawnState *)hero)->b1218 = 0xFF;
                }
                if (item == 9) {
                    ((HeroItemSpawnState *)hero)->fire_button = 0x80;
                    ((HeroItemSpawnState *)hero)->hand_mode = 2;
                    moby_anim_blend((u8 *)hand_moby, 1, 0, 1);
                } else {
                    ((HeroItemSpawnState *)hero)->fire_button = 0x20;
                }
                ((HeroItemSpawnState *)hero)->hold_type = ((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[((HeroItemSpawnState *)hero)->item_in_hand]].hold;
            }
        }
    }

    if (((HeroItemSpawnState *)hero)->back_pack == 0) {
        back = ((HeroItemSpawnState *)hero)->w2620;
        if (back == 0) {
            back = equipped_suit[1];
            if (back == 0 || back == 4) {
                back = ((PlayerSaveItems *)player_bolts)->b31 ? 3 : 2;
                if (back != 0) {
                    equipped_suit[1] = back;
                }
            }
        }
        ((HeroItemSpawnState *)hero)->back_item = back;
        pack_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[back]].class_a, 0x80);
        if (pack_moby != 0) {
            pack_moby->draw_dist = 0x20;
            pack_moby->drawn = 1;
            pack_moby->d38 = *(s64_4EAF18 *)(((HeroItemSpawnState *)hero)->body_moby + 0x38);
            if (pack_moby->cls != 0 && ((ItemMobyClass *)pack_moby->cls)->metal != 0) {
                pack_moby->b63 = 0x10;
            }
            ((HeroItemSpawnState *)hero)->back_state = 2;
            ((HeroItemSpawnState *)hero)->back_pack = (u8 *)pack_moby;
            if (((HeroItemSpawnState *)hero)->h2884 != 0) {
                pack_moby->mode |= 0x41;
            }
            if (((HeroItemSpawnState *)hero)->h2884 == 0 && ((HeroItemSpawnState *)hero)->back_item == 3) {
                thruster_pack_flame_spawn(0);
                thruster_pack_flame_spawn(1);
            }
        }
    }

    if (((HeroItemSpawnState *)hero)->back_clank == 0) {
        clank_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[1]].class_a, 0x80);
        if (clank_moby != 0) {
            clank_moby->draw_dist = 0x20;
            clank_moby->drawn = 1;
            clank_moby->d38 = *(s64_4EAF18 *)(((HeroItemSpawnState *)hero)->body_moby + 0x38);
            if (clank_moby->cls != 0 && ((ItemMobyClass *)clank_moby->cls)->metal != 0) {
                clank_moby->b63 = 0x10;
            }
            ((HeroItemSpawnState *)hero)->back_state = 2;
            ((HeroItemSpawnState *)hero)->back_clank = (u8 *)clank_moby;
            if (((HeroItemSpawnState *)hero)->h2884 != 0) {
                clank_moby->mode |= 0x41;
            }
        }
    }

    hide_armor = (((PlayerSaveItems *)player_bolts)->h40 == 4) || (skin_get() > 0) || (((HeroItemSpawnState *)hero)->giant_clank != 0);
    if (((HeroItemSpawnState *)hero)->p12A0 != 0 && hide_armor) {
        moby_remove((S_4E8698o *)((HeroItemSpawnState *)hero)->p12A0);
        ((HeroItemSpawnState *)hero)->p12A0 = 0;
    }
    if (((HeroItemSpawnState *)hero)->p12A0 == 0 && !hide_armor) {
        s32 suit = equipped_suit[0];
        if (suit == 0) {
            suit = 0x17;
        }
        ((HeroItemSpawnState *)hero)->w12C8 = suit;
        suit_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[suit]].class_a, 0x80);
        if (suit_moby != 0) {
            suit_moby->draw_dist = 0x20;
            suit_moby->drawn = 1;
            suit_moby->d38 = *(s64_4EAF18 *)(((HeroItemSpawnState *)hero)->body_moby + 0x38);
            suit_moby->mode |= 2;
            suit_moby->update = 0;
            if (suit_moby->cls != 0 && ((ItemMobyClass *)suit_moby->cls)->metal != 0) {
                suit_moby->b63 = 0x10;
            }
            suit_moby->mode |= 0x800;
            ((HeroItemSpawnState *)hero)->w12C4 = 2;
            ((HeroItemSpawnState *)hero)->p12A0 = (u8 *)suit_moby;
            suit_moby->armor_tint &= 0x8F;
            if ((u32)(((PlayerSaveItems *)player_bolts)->w78 - 1) < 3) {
                suit_moby->armor_tint = (suit_moby->armor_tint & 0x8F) | ((((PlayerSaveItems *)player_bolts)->w78 << 4) | -0x80);
            }
        }
    }

    hide_armor = (((PlayerSaveItems *)player_bolts)->h40 == 4) || (skin_get() > 0);
    if (hide_armor) {
        if (((HeroItemSpawnState *)hero)->p1250 != 0) {
            moby_remove((S_4E8698o *)((HeroItemSpawnState *)hero)->p1250);
            ((HeroItemSpawnState *)hero)->p1250 = 0;
        }
        if (((HeroItemSpawnState *)hero)->p1254 != 0) {
            moby_remove((S_4E8698o *)((HeroItemSpawnState *)hero)->p1254);
            ((HeroItemSpawnState *)hero)->p1254 = 0;
        }
    }
    if (((HeroItemSpawnState *)hero)->p1250 == 0 && !hide_armor) {
        if (frame_counter < 3) {
            ((HeroItemSpawnState *)hero)->w1278 = ((PlayerSaveItems *)player_bolts)->h4C;
            equipped_gun[1] = ((PlayerSaveItems *)player_bolts)->h4C;
        } else {
            ((HeroItemSpawnState *)hero)->w1278 = equipped_gun[1];
        }
        if (((HeroItemSpawnState *)hero)->w1278 != 0) {
            boot_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[((HeroItemSpawnState *)hero)->w1278]].class_a, 0x80);
            if (boot_moby != 0) {
                boot_moby->draw_dist = 0x20;
                boot_moby->drawn = 1;
                boot_moby->d38 = *(s64_4EAF18 *)(((HeroItemSpawnState *)hero)->body_moby + 0x38);
                boot_moby->update = 0;
                if (boot_moby->cls != 0 && ((ItemMobyClass *)boot_moby->cls)->metal != 0) {
                    boot_moby->b63 = 0x10;
                }
                ((HeroItemSpawnState *)hero)->p1250 = (u8 *)boot_moby;
                ((HeroItemSpawnState *)hero)->w1274 = 2;
            }
            second_boot_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[((HeroItemSpawnState *)hero)->w1278]].class_b, 0x80);
            if (second_boot_moby != 0) {
                second_boot_moby->draw_dist = 0x20;
                second_boot_moby->drawn = 1;
                second_boot_moby->d38 = *(s64_4EAF18 *)(((HeroItemSpawnState *)hero)->body_moby + 0x38);
                second_boot_moby->update = 0;
                if (second_boot_moby->cls != 0 && ((ItemMobyClass *)second_boot_moby->cls)->metal != 0) {
                    second_boot_moby->b63 = 0x10;
                }
                ((HeroItemSpawnState *)hero)->p1254 = (u8 *)second_boot_moby;
                ((HeroItemSpawnState *)hero)->w1274 = 2;
            }
        }
    }

    if (((HeroItemSpawnState *)hero)->p1340 == 0 && D_00142CA5[0] != 0) {
        item5_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[5]].class_a, 0x80);
        ((HeroItemSpawnState *)hero)->w1368 = 5;
        if (item5_moby != 0) {
            item5_moby->draw_dist = 0x20;
            item5_moby->drawn = 1;
            item5_moby->d38 = *(s64_4EAF18 *)(((HeroItemSpawnState *)hero)->body_moby + 0x38);
            if (item5_moby->cls != 0 && ((ItemMobyClass *)item5_moby->cls)->metal != 0) {
                item5_moby->b63 = 0x10;
            }
            ((HeroItemSpawnState *)hero)->p1340 = (u8 *)item5_moby;
            ((HeroItemSpawnState *)hero)->w1364 = 2;
        }
    }

    if (((HeroItemSpawnState *)hero)->p1344 == 0 && wrench_pickup_long_range[0] != 0) {
        item26_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[0x1A]].class_a, 0x80);
        ((HeroItemSpawnState *)hero)->w1368 = 0x1A;
        if (item26_moby != 0) {
            item26_moby->draw_dist = 0x20;
            item26_moby->drawn = 1;
            item26_moby->d38 = *(s64_4EAF18 *)(((HeroItemSpawnState *)hero)->body_moby + 0x38);
            ((HeroItemSpawnState *)hero)->p1344 = (u8 *)item26_moby;
            ((HeroItemSpawnState *)hero)->w1364 = 2;
        }
    }

    if (((HeroItemSpawnState *)hero)->p1348 == 0 && hero_has_nanopak[0] != 0) {
        item32_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[0x20]].class_a, 0x80);
        ((HeroItemSpawnState *)hero)->w1368 = 0x20;
        if (item32_moby != 0) {
            item32_moby->draw_dist = 0x20;
            item32_moby->drawn = 1;
            item32_moby->d38 = *(s64_4EAF18 *)(((HeroItemSpawnState *)hero)->body_moby + 0x38);
            ((HeroItemSpawnState *)hero)->p1348 = (u8 *)item32_moby;
            ((HeroItemSpawnState *)hero)->w1364 = 2;
        }
    }

    if (((HeroItemSpawnState *)hero)->p1390 == 0 && item_owned_1e_us[0] != 0) {
        item30_moby = (HeroItemSpawnMoby *)moby_spawn(((R_4EAF18 *)weapon_table_l01)[item_weapon_rows[0x1E]].class_a, 0x80);
        ((HeroItemSpawnState *)hero)->w13B8 = 0x1E;
        if (item30_moby != 0) {
            item30_moby->draw_dist = 0x20;
            item30_moby->drawn = 1;
            item30_moby->d38 = *(s64_4EAF18 *)(((HeroItemSpawnState *)hero)->body_moby + 0x38);
            ((HeroItemSpawnState *)hero)->p1390 = (u8 *)item30_moby;
            ((HeroItemSpawnState *)hero)->w13B4 = 2;
        }
    }
}
/* localdecomp:end func_L01_004EAF18 */

/* localdecomp:start func_L01_004EB918 */
/* Returns the sum of the absolute differences between the 3x3 parts of two matrices. */
f32 mat3_abs_difference(f32 matrix_a[][4], f32 matrix_b[][4]) {
    s32 i, j;
    f32 sum = 0.0f;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            sum += fabs_asm(matrix_a[i][j] - matrix_b[i][j]);
        }
    }
    return sum;
}
/* localdecomp:end func_L01_004EB918 */

/* localdecomp:start func_L01_004EB978 */
#include "vu0.h"
typedef struct { Vec4 row[3]; } HeroHandMatrix;
typedef struct {
    u8 pad0[0x1D8];
    s32 state_timer;
    u8 pad1DC[0x16E0 - 0x1DC];
    HeroHandMatrix history[16];
    u8 pad19E0[0x25C4 - 0x19E0];
    s32 state;
    u8 pad25C8[0x25E9 - 0x25C8];
    u8 firing;
    u8 pad25EA[0x26FC - 0x25EA];
    s32 history_next;
    s32 history_count;
    s32 smoothing;
} HeroHandSmoothing;
extern u8 hero[];
/* level data read through $gp: 0x1DBD34 in level 01, elsewhere in some levels (0x1DBC74 in 19) */
__asm__(".extern D_L01_001DBD34_004EB978, 4");
extern s32 D_L01_001DBD34_004EB978;
extern void copy_matrix_rows3(void *, void *);
extern void mat3_normalize_columns(void *);
extern void vec_scale(void *, void *, f32);
extern f32 mat3_abs_difference(f32 a[][4], f32 b[][4]);
extern void matrix_to_angles(Vec4 *, Vec4 *);
/* hero_hand_smooth: keeps the last 16 hand matrices (history_next, history_count) and, when enabled,
 * sets the held object's matrix (self + 0xF0) to the average of the last n (2 to 7, 3 while firing
 * early): each scored by its summed difference from the others, the outliers left out when only one
 * or two stand out. */
void func_L01_004EB978(u8 *moby, void *matrix, s32 enabled) {
    Vec4 sum[4];
    f32 scores[16]; /* never cleared, as in retail */
    s32 i, j, k, sample_count;
    s32 outlier_count, averaged_count;
    f32 highest_score;

    copy_matrix_rows3(&((HeroHandSmoothing *)hero)->history[((HeroHandSmoothing *)hero)->history_next], matrix);
    mat3_normalize_columns(&((HeroHandSmoothing *)hero)->history[((HeroHandSmoothing *)hero)->history_next]);
    ((HeroHandSmoothing *)hero)->history_next = (((HeroHandSmoothing *)hero)->history_next + 1) % 16;
    ((HeroHandSmoothing *)hero)->history_count++;
    if (((HeroHandSmoothing *)hero)->history_count > 16) {
        ((HeroHandSmoothing *)hero)->history_count = 16;
    }
    if (!enabled) return;
    for (k = 2; k >= 0; k--) qzero(&sum[k]);
    if (((HeroHandSmoothing *)hero)->state == 2) D_L01_001DBD34_004EB978 = 5;
    else D_L01_001DBD34_004EB978 = 7;
    if (((HeroHandSmoothing *)hero)->smoothing < D_L01_001DBD34_004EB978) ((HeroHandSmoothing *)hero)->smoothing++;
    else if (((HeroHandSmoothing *)hero)->smoothing > D_L01_001DBD34_004EB978) ((HeroHandSmoothing *)hero)->smoothing--;
    sample_count = ((HeroHandSmoothing *)hero)->smoothing;
    if (sample_count < 2) sample_count = 2;
    if (((HeroHandSmoothing *)hero)->firing && ((HeroHandSmoothing *)hero)->state_timer < 8 && sample_count > 3) sample_count = 3;
    if (((HeroHandSmoothing *)hero)->history_count < sample_count) return;
    outlier_count = 0;
    for (i = 0; i < sample_count; i++) {
        s32 back = i - 15;
        s32 row = (((HeroHandSmoothing *)hero)->history_next - back) % 16;
        for (j = 0; j < sample_count; j++) {
            if (i != j) {
                s32 back2 = j - 15;
                s32 other = (((HeroHandSmoothing *)hero)->history_next - back2) % 16;
                scores[i] += mat3_abs_difference((f32 (*)[4])&((HeroHandSmoothing *)hero)->history[row], (f32 (*)[4])&((HeroHandSmoothing *)hero)->history[other]);
            }
        }
    }
    highest_score = 0.0f;
    for (i = 0; i < sample_count; i++) if (scores[i] > highest_score) highest_score = scores[i];
    for (i = 0; i < sample_count; i++) if (scores[i] > highest_score * 0.2f) outlier_count++;
    averaged_count = 0;
    for (i = 0; i < sample_count; i++) {
        if (!(scores[i] > highest_score * 0.2f && outlier_count > 0 && outlier_count < 3)) {
            s32 back = i - 15;
            s32 row = (((HeroHandSmoothing *)hero)->history_next - back) % 16;
            averaged_count++;
            for (k = 0; k < 3; k++) {
                vec_add_ab(&sum[k], &sum[k], &((HeroHandSmoothing *)hero)->history[row].row[k]);
            }
        }
    }
    for (k = 0; k < 3; k++) vec_scale(&sum[k], &sum[k], 1.0f / (f32)averaged_count);
    matrix_to_angles(sum, (Vec4 *)(moby + 0xF0));
}
/* localdecomp:end func_L01_004EB978 */

/* localdecomp:start func_L01_004EBDA8 */
extern u8 hero[];
extern u8 *hero_moby[];
extern u8 item_weapon_rows[];
extern HeroWeaponRow weapon_table_l01[];
extern s32 game_mode_current;
extern s32 frame_counter;
__asm__(".extern D_L01_001DBD30, 4");
extern s32 D_L01_001DBD30;
extern u8 D_L01_002F44F0[];
extern u8 D_L01_00251480[];
extern u8 hero_prop_pose_buffer_1[];
extern u8 hero_prop_pose_buffer_2[];
extern u8 hero_prop_pose_buffer_3[];
extern u8 D_L01_001DBD60[];
extern u8 D_L01_001DBD70[];
extern u8 D_L01_001DBD88[];
typedef int s64_X __attribute__((mode(DI)));
typedef struct H_4EBDA8_mtx {
    s128 row[4];
} H_4EBDA8_mtx;
extern H_4EBDA8_mtx hero_attach_mats[];
typedef struct H_4EBDA8_slot {
    s128 pos;
    s128 rot;
    u8 *moby[3];
    u8 *pack;
    u8 pad_30[0x3A - 0x30];
    u8 thrown;
    u8 pad_3B[0x48 - 0x3B];
    s32 item;
    u8 pad_4C[0x50 - 0x4C];
} H_4EBDA8_slot;
typedef struct H_4EBDA8_hero {
    u8 pad_0[0x80];
    s128 w80;
    s128 w90;
    u8 pad_A0[0xC30 - 0xA0];
    H_4EBDA8_mtx joint[16];
    u8 pad_1030[0x11E0 - 0x1030];
    H_4EBDA8_slot slot[7];
    u8 pad_1410[0x22C0 - 0x1410];
    s128 w22C0;
    u8 pad_22D0[0x25C0 - 0x22D0];
    u8 *moby;
} H_4EBDA8_hero;
typedef struct H_4EBDA8_row {
    u8 pad_0[0x0C];
    s32 attach;
    u8 pad_10[0x18 - 0x10];
    s32 hold;
    u8 pad_1C[0xF0 - 0x1C];
} H_4EBDA8_row;
typedef struct H_4EBDA8_moby {
    u8 pad_0[0x10];
    s128 pos;
    u8 pad_20[0x24 - 0x20];
    s32 w24;
    u8 pad_28[0x2C - 0x28];
    f32 scale;
    u8 pad_30[0x34 - 0x30];
    u16 h34;
    u8 pad_36[0x40 - 0x36];
    s32 w40;
    s32 w44;
    u8 pad_48[0x58 - 0x48];
    u8 *p58;
    u8 *p5C;
    u8 pad_60[0x78 - 0x60];
    s32 w78;
    u8 pad_7C[0xC0 - 0x7C];
    u8 pad_C0[0xF0 - 0xC0];
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
} H_4EBDA8_moby;

extern void moby_anim_advance(u8 *);
extern void moby_update_bounds(u8 *);
extern void refresh_moby_spatial_bounds_from_basis(u8 *);
extern void copy_matrix_rows3(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 fast_sin(f32);
extern void matrix_to_angles(Vec4 *, Vec4 *);
/* retail passes k in a0 to these three (defined above without a parameter) */
extern s32 func_L01_004E9270_004EBDA8(s32) __asm__("func_L01_004E9270");
extern s32 func_L01_004E9298_004EBDA8(s32) __asm__("func_L01_004E9298");
extern s32 func_L01_004E92C0_004EBDA8(s32) __asm__("func_L01_004E92C0");
extern void moby_joint_matrix(u8 *, s32, void *);
extern void *moby_spawn(s32, s32);
extern void mat3_normalize_columns(void *);
extern void hero_queue_glow_draw(void);
extern void build_pose_frame(void *, void *, s32, s32, s32);
extern void func_L01_004EB978(u8 *, void *, s32);

/* hero_place_item_mobys: puts each item slot's moby on its attach matrix (his joints), and
   the slot's own position and angles from it; the back's Clank and pack are made here.
   Ported from rac2's update_hero_item_mobys_pal (rac2 src/pal/levels/shared/L00_002B0860-cc-g8.c):
   random_range is its function-wide int, the 128-bit copies go through a qcopy helper at rac2's qcopy
   sites (a plain C copy here: retail's lq/sq are scheduled apart), the glow colour has its own local. */
static __inline__ void qcopy_4EBDA8(void *dst, const void *src) {
    *(s128 *)dst = *(const s128 *)src;
}

void hero_place_item_mobys(s32 moby_arg)
{
    f32 axis[4];
    s128 scratch[4];
    f32 f;
    u8 *ratchet_moby;
    s32 k;
    s32 moby_index;
    s32 mode;
    f32 hundred;
    u8 *slot;
    H_4EBDA8_moby *moby;
    s32 joint;
    s32 has_item_30, has_item_23, has_item_13_14_28_29;
    s32 random_range = 100;
    u8 *joint_mtx;
    u8 *pack;

    ratchet_moby = (u8 *)moby_arg;
    if (ratchet_moby == 0) {
        ratchet_moby = hero_moby[0];
    }
    hundred = 100.0f;
    for (k = 0; k < 7; k++) {
        mode = game_mode_current;
        if (mode == 2 || mode == 6) {
            if (!((k == 2 && (*(H_4EBDA8_hero *)&hero).slot[2].item == 0x17) || k == 1 || k == 5 || k == 4)) {
                continue;
            }
        }
        joint_mtx = (u8 *)hero_attach_mats;
        for (moby_index = 0; moby_index < 3; moby_index++) {
            if (moby_index > 0 && !(k == 1 || k == 3 || k == 4)) {
                break;
            }
            slot = (u8 *)&hero + k * 0x50;
            moby = (H_4EBDA8_moby *)*(u8 **)(slot + 0x1200);
            if (moby_index == 1) {
                moby = (H_4EBDA8_moby *)*(u8 **)(slot + 0x1204);
            } else if (moby_index == 2) {
                moby = (H_4EBDA8_moby *)*(u8 **)(slot + 0x1208);
            }
            if (moby != 0) {
                *(s64_X *)((u8 *)moby + 0x38) = *(s64_X *)((*(H_4EBDA8_hero *)&hero).moby + 0x38);
                joint = ((H_4EBDA8_row *)&weapon_table_l01[item_weapon_rows[(*(H_4EBDA8_hero *)&hero).slot[k].item]])->attach;
                if (k == 1 && moby_index == 1) {
                    joint = 3;
                }
                if ((*(H_4EBDA8_hero *)&hero).slot[k].thrown != 0) {
                    qcopy_4EBDA8(&(*(H_4EBDA8_hero *)&hero).slot[k].pos, &(*(H_4EBDA8_hero *)&hero).joint[joint].row[3]);
                    matrix_to_angles((Vec4 *)(H_4EBDA8_mtx *)(joint * 0x40 + (s32)joint_mtx), (Vec4 *)&(*(H_4EBDA8_hero *)&hero).slot[k].rot);
                    moby_anim_advance((u8 *)moby);
                    moby_update_bounds((u8 *)moby);
                    moby->h34 &= ~4;
                } else {
                    qcopy_4EBDA8((u8 *)moby + 0x10, &(*(H_4EBDA8_hero *)&hero).joint[joint].row[3]);
                    if (D_L01_001DBD30 == 0 || ((H_4EBDA8_row *)&weapon_table_l01[item_weapon_rows[(*(H_4EBDA8_hero *)&hero).slot[k].item]])->hold == 0) {
                        if (k == 0) {
                            func_L01_004EB978((u8 *)moby, (H_4EBDA8_mtx *)(joint * 0x40 + (s32)joint_mtx), 0);
                        }
                        has_item_30 = func_L01_004E9270_004EBDA8(k);
                        has_item_23 = func_L01_004E9298_004EBDA8(k);
                        has_item_13_14_28_29 = func_L01_004E92C0_004EBDA8(k);
                        if (!has_item_30 && !has_item_23 && !has_item_13_14_28_29) {
                            moby_anim_advance((u8 *)moby);
                        }
                        moby_update_bounds((u8 *)moby);
                        copy_matrix_rows3((u8 *)moby + 0xC0, (H_4EBDA8_mtx *)(joint * 0x40 + (s32)joint_mtx));
                        if (!has_item_30 && !has_item_23 && !has_item_13_14_28_29) {
                            mat3_normalize_columns((u8 *)moby + 0xC0);
                        }
                        axis[0] = 1.0f;
                        axis[1] = 0.0f;
                        axis[2] = 0.0f;
                        vec_rotate_by_matrix(axis, axis, (u8 *)moby + 0xC0);
                        f = vec_length_xy(axis);
                        moby->rot_y = -fast_atan2(f, axis[2]);
                        moby->rot_z = fast_atan2(axis[0], axis[1]);
                        refresh_moby_spatial_bounds_from_basis((u8 *)moby);
                        moby->h34 |= 6;
                        if (has_item_30) {
                            build_pose_frame(D_L01_002F44F0, D_L01_00251480, moby->w24, 0, (s32)ratchet_moby);
                            moby->w44 = 0;
                            moby->w40 = 0;
                            moby->p58 = D_L01_00251480;
                            moby->p5C = D_L01_00251480;
                        } else if (has_item_23) {
                            build_pose_frame(D_L01_001DBD60, hero_prop_pose_buffer_1, moby->w24, 0, (s32)ratchet_moby);
                            moby->w44 = 0;
                            moby->w40 = 0;
                            moby->p58 = hero_prop_pose_buffer_1;
                            moby->p5C = hero_prop_pose_buffer_1;
                        } else if (has_item_13_14_28_29) {
                            if (moby_index == 0) {
                                build_pose_frame(D_L01_001DBD70, hero_prop_pose_buffer_2, moby->w24, 0, (s32)ratchet_moby);
                                moby->p58 = hero_prop_pose_buffer_2;
                                moby->p5C = hero_prop_pose_buffer_2;
                            } else {
                                build_pose_frame(D_L01_001DBD88, hero_prop_pose_buffer_3, moby->w24, 0, (s32)ratchet_moby);
                                moby->p58 = hero_prop_pose_buffer_3;
                                moby->p5C = hero_prop_pose_buffer_3;
                            }
                            moby->w44 = 0;
                            moby->w40 = 0;
                        }
                    } else {
                        moby_anim_advance((u8 *)moby);
                        if (D_L01_001DBD30 == 0 || k != 0) {
                            matrix_to_angles((Vec4 *)(H_4EBDA8_mtx *)(joint * 0x40 + (s32)joint_mtx), (Vec4 *)((u8 *)moby + 0xF0));
                        } else {
                            func_L01_004EB978((u8 *)moby, (H_4EBDA8_mtx *)(joint * 0x40 + (s32)joint_mtx), 1);
                        }
                        moby_update_bounds((u8 *)moby);
                        refresh_moby_spatial_bounds_from_basis((u8 *)moby);
                        moby->h34 |= 6;
                    }
                }
            }
            if (k == 3 && moby_index == 1 && moby != 0) {
                if ((*(H_4EBDA8_hero *)&hero).slot[3].pack == 0) {
                    (*(H_4EBDA8_hero *)&hero).slot[3].pack = moby_spawn(0x4B4, 0x80);
                    if ((*(H_4EBDA8_hero *)&hero).slot[3].pack == 0) {
                        continue;
                    }
                    ((H_4EBDA8_moby *)(*(H_4EBDA8_hero *)&hero).slot[3].pack)->w78 = (s32)0x801432D7;
                    qcopy_4EBDA8((*(H_4EBDA8_hero *)&hero).slot[3].pack + 0x10, &(*(H_4EBDA8_hero *)&hero).w80);
                    qcopy_4EBDA8((*(H_4EBDA8_hero *)&hero).slot[3].pack + 0xF0, &(*(H_4EBDA8_hero *)&hero).w90);
                    *(u16 *)((*(H_4EBDA8_hero *)&hero).slot[3].pack + 0x32) = 0x40;
                    (*(H_4EBDA8_hero *)&hero).slot[3].pack[0x31] = 1;
                    (*(H_4EBDA8_hero *)&hero).slot[3].pack[0x30] = 0;
                    *(u16 *)((*(H_4EBDA8_hero *)&hero).slot[3].pack + 0x34) = 0;
                    ((H_4EBDA8_moby *)(*(H_4EBDA8_hero *)&hero).slot[3].pack)->scale = ((H_4EBDA8_moby *)(*(H_4EBDA8_hero *)&hero).slot[3].pack)->scale * 1.3f;
                    moby_update_bounds((*(H_4EBDA8_hero *)&hero).slot[3].pack);
                    if ((*(H_4EBDA8_hero *)&hero).slot[3].pack == 0) {
                        continue;
                    }
                }
                pack = (*(H_4EBDA8_hero *)&hero).slot[3].pack;
                if ((pack[0x34] ^ 1) & 1) {
                    moby_joint_matrix((u8 *)moby, 8, scratch);
                    qcopy_4EBDA8(&(*(H_4EBDA8_hero *)&hero).w22C0, &scratch[3]);
                    hero_queue_glow_draw();
                    qcopy_4EBDA8(pack + 0x10, &scratch[3]);
                    copy_matrix_rows3(pack + 0xC0, scratch);
                    moby_update_bounds(pack);
                    {
                        f32 s;
                        s32 red, green, blue, color_red, color;
                        s32 rem = frame_counter % random_range;
                    *(s64_X *)(pack + 0x38) = *(s64_X *)((*(H_4EBDA8_hero *)&hero).moby + 0x38);
                        s = fast_sin((((f32)rem / hundred) * 2.0f) * 3.14159274f + (-3.14159274f));
                        color_red = (s32)(s * 90.0f);
                        green = (s32)(s * 50.0f);
                        blue = (s32)(s * 10.0f);
                        color = ((blue + 20) << 16) | 0x80000000;
                        red = color_red + 215;
                        if (red > 255)
                            red = 255;
                        *(u16 *)(pack + 0x34) |= 16;
                        ((H_4EBDA8_moby *)pack)->w78 = color | ((green + 50) << 8) | red;
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_004EBDA8 */

/* localdecomp:start func_L01_004EC468 */


extern u8 hero[];
extern void moby_remove(S_4E8698o *a0);

/* Removes an item slot's mobys, first running the slot moby's update once with the slot state at
   3. frame is stored in the slot so the next spawn waits until then; the hand back moby of slot
   3 is kept. */
void hand_slot_remove(s32 slot, s32 frame) {
    HeroItemSlotMobys *slot_base;
    HeroItemSlotMobys *slot_data;
    S_4E8698o *moby;

    slot_base = (HeroItemSlotMobys *)(hero + slot * 80);
    slot_base->w14 = frame;
    if (slot_base->w24 != 3) {
        moby = slot_base->p0;
        slot_base->w24 = 3;
        if (moby != 0 && moby->b20 != 254 && moby->b20 != 253 && moby->fn64 != 0) {
            moby->fn64();
        }
    }
    slot_data = (HeroItemSlotMobys *)(hero + slot * 80);
    slot_data->w24 = 0;
    slot_data->w28 = 0;
    if (slot_data->p0 != 0) {
        moby_remove(slot_data->p0);
        slot_data->p0 = 0;
    }
    if (slot_data->p4 != 0 && slot != 3) {
        moby_remove(slot_data->p4);
        slot_data->p4 = 0;
    }
}
/* localdecomp:end func_L01_004EC468 */

/* localdecomp:start func_L01_004EC540 */
extern u8 hero[];
/* For items 19, 39, 63 and 151, sets the halfword at hero +0x287C to 3 and the one at +0x1FC to
   58, which makes the extra animation layer play for a while. */
void hero_item_layer_trigger(s32 item) {
    u8 *ratchet;
    switch (item) {
    case 0x13:
    case 0x27:
    case 0x3F:
    case 0x97:
        ratchet = hero;
        *(s16 *)(ratchet + 0x287C) = 3;
        *(s16 *)(ratchet + 0x1FC) = 0x3A;
        break;
    }
}
/* localdecomp:end func_L01_004EC540 */

/* localdecomp:start func_L01_004EC598 */
extern u8 hero[];
extern s32 hero_move_to_status(void);
/* Returns 1 when item 30 may be switched on: no scripted hero move is running, body kind
   (+0x25E4) is 0, the state type is 0, 1, 2 or 4, and +0x368 and +0x1476 are clear. */
s32 func_L01_004EC598(void) {
    u8 *ratchet;
    u32 state_type;
    if (hero_move_to_status() != 0) {
        return 0;
    }
    ratchet = hero;
    if (ratchet[9700] != 0) {
        return 0;
    }
    state_type = *(u32 *)(ratchet + 9676);
    if (state_type < 3 || state_type == 4) {
        if (*(s16 *)(ratchet + 872) != 0) {
            return 0;
        }
        return ratchet[5238] == 0;
    }
    return 0;
}
/* localdecomp:end func_L01_004EC598 */

/* localdecomp:start func_L01_004EC600 */
extern u8 hero[];
extern u8 *hero_pad;
extern u8 item_weapon_rows[];
extern HeroWeaponRow weapon_table_l01[];
extern s32 equipped_gun[2];
extern s32 equipped_suit[2];
extern u8 player_bolts[];
extern u8 item_flags[];
extern u8 gravity_boots_owned[];
extern u8 D_00142CAE[];
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_hand_blocks_firing(void);
extern s32 hero_camera_allowed(void);
extern s32 skin_get(void);
extern s32 func_L01_004EC598(void);
extern void hero_item_layer_trigger(s32 a0);
extern void hero_fire_stop(void);
extern void hero_glance_reset(void);
extern s32 rand_int();
extern s32 fast_subtract_rotations_cf(void *);
extern s32 gadget_is_ready(s32);
extern void gadget_prefetch(s32);
extern void shield_charger_fire(s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);

/* One of the hero's seven item slots (0 the hand, 1..6 the back, suit, boots and others) */
typedef struct {
    u8 *moby;
    u8 *back_moby;
    u8 pad8[0x19 - 0x8];
    u8 b19;
    u8 b1A;
    u8 pad1B;
    u8 b1C;
    u8 b1D;
    u8 pad1E[2];
    s32 held_frames;
    s32 hand_mode;
    s32 item;
    u8 pad2C[0x50 - 0x2C];
} HeroEquipSlot;
/* The hero's block seen from slot i's own place, `hero` + i * 0x50 */
typedef struct {
    u8 pad0[0x1200];
    u8 *moby;
    u8 *back_moby;
    u8 pad1208[0x1219 - 0x1208];
    u8 b19;
    u8 b1A;
    u8 pad121B;
    u8 b1C;
    u8 b1D;
    u8 pad121E[2];
    s32 held_frames;
    s32 hand_mode;
    s32 item;
} HS_4EC600;
typedef struct {
    u8 pad0[0x368];
    s16 h368;
    u8 pad36A[0x69C - 0x36A];
    s32 found_zip;
    u8 pad6A0[0xE70 - 0x6A0];
    u8 *hold_layer[2];
    u8 padE78[0x1180 - 0xE78];
    s32 idle_timer;
    u8 pad1184[0x1200 - 0x1184];
    HeroEquipSlot slot[7];
    u8 pad1430[0x1479 - 0x1430];
    u8 walk_slow_flag;
    u8 pad147A[0x1660 - 0x147A];
    f32 look_cam_range;
    u8 pad1664[0x25C4 - 0x1664];
    s32 state;
    u8 pad25C8[4];
    s32 state_type;
    u8 pad25D0[0x25E6 - 0x25D0];
    u8 wrench_request;
    u8 gun_request;
    u8 b25E8;
    u8 firing;
    u8 pad25EA[2];
    u8 hold_type;
    u8 no_firing;
    u8 pad25EE[0x25F8 - 0x25EE];
    s32 request[7];
    s32 item[7];
    s32 remembered[7];
    s32 restore[7];
    s32 pending_gadget;
    u8 pad266C[0x2878 - 0x266C];
    u8 b2878;
    u8 pad2879[0x2888 - 0x2879];
    s16 h2888;
    s16 h288A;
    s16 guise_timer;
    u8 pad288E[0x28C9 - 0x288E];
    u8 b28C9;
    u8 b28CA;
} HeroItemSwitchState;
typedef struct {
    u8 pad0[0x30];
    u8 wrench_out;
    u8 b31;
    u8 pad32[0x40 - 0x32];
    s16 h40;
    u8 pad42[0x4C - 0x42];
    s16 h4C;
} G_4EC600;
typedef struct {
    u8 pad0;
    u8 b1;
    u8 pad2[0x10 - 0x2];
    s32 gadget;
    u8 pad14[0x18 - 0x14];
    s32 hold_type;
    u8 pad1C[0x20 - 0x1C];
    s32 w20;
    u8 pad24[0xF0 - 0x24];
} Row_4EC600;
typedef struct {
    u8 pad0[0x1A0];
    s32 held;
    s32 pressed;
} HeroPadButtons;
typedef struct {
    u8 pad0[0x24];
    u8 *cls;
} Moby_4EC600;

/* hero_item_switch: brings out the item asked for in slot `slot`: Square the wrench, Circle the
   equipped gun, L2+R2 with the wrench out the gun when its lock-on mod is set; then the
   requests, the slot's change and the per-gun camera range. */
void hero_item_switch(s32 slot)
{
    s32 changed;
    s32 locked;
    s32 forced;
    s32 remembered_item;
    s32 wanted;
    s32 clank_or_skin;
    s32 held;
    unsigned long flag_bits;

    if (slot == 0) {
        if (((HeroItemSwitchState *)hero)->b25E8 != 0 && ((HeroItemSwitchState *)hero)->slot[0].item != 9) {
            ((HeroItemSwitchState *)hero)->gun_request = 0;
            ((HeroItemSwitchState *)hero)->wrench_request = 1;
        }
    }
    if (slot == 0) {
        if (((HeroItemSwitchState *)hero)->b25E8 != 0 && ((HeroItemSwitchState *)hero)->slot[0].item == 9) {
            if (((HeroItemSwitchState *)hero)->state == 0xB0) {
                ((HeroItemSwitchState *)hero)->request[0] = 0;
            }
            if (((HeroItemSwitchState *)hero)->request[0] == 0x16) {
                shield_charger_fire(((Row_4EC600 *)weapon_table_l01)[item_weapon_rows[0x16]].b1);
                ((HeroItemSwitchState *)hero)->request[0] = 0;
            }
        }
    }
    if (((HeroItemSwitchState *)hero)->no_firing != 0 && slot == 0
        && (((HeroItemSwitchState *)hero)->wrench_request == 0 || ((HeroItemSwitchState *)hero)->slot[0].item == 9)) {
        ((HeroItemSwitchState *)hero)->wrench_request = 0;
    } else if (((HeroItemSwitchState *)hero)->b28C9 != 0 && slot == 0
        && (((HeroItemSwitchState *)hero)->wrench_request == 0 || ((HeroItemSwitchState *)hero)->slot[0].item == 9)) {
        ((HeroItemSwitchState *)hero)->wrench_request = 0;
    } else {
        changed = 0;
        /* Square: the wrench */
        if (pad_pressed_within(0x80, 3, 0, 0) != 0 || ((HeroItemSwitchState *)hero)->wrench_request != 0) {
            if (slot == 0 && ((HeroItemSwitchState *)hero)->slot[0].item != 9 && ((HeroItemSwitchState *)hero)->b28CA == 0) {
                if (((HeroItemSwitchState *)hero)->wrench_request != 0) {
                    s32 gun = ((HeroItemSwitchState *)hero)->slot[0].item;

                    if (gun != 0 && gun != 0x1E && gun != 0x16) {
                        ((HeroItemSwitchState *)hero)->remembered[0] = gun;
                    }
                }
                ((HeroItemSwitchState *)hero)->item[slot] = 9;
                changed = 1;
            }
        }
        ((HeroItemSwitchState *)hero)->b28CA = 0;
        if (((HeroItemSwitchState *)hero)->gun_request != 0) {
            s32 gun = ((HeroItemSwitchState *)hero)->slot[0].item;

            if (gun != 0xB && ((HeroItemSwitchState *)hero)->item[0] != 0xB) {
                if (gun != 0) {
                    ((HeroItemSwitchState *)hero)->remembered[0] = gun;
                }
                ((HeroItemSwitchState *)hero)->item[0] = 0xB;
                changed = 1;
            }
        }
        if (((HeroItemSwitchState *)hero)->item[slot] == 9 && changed != 0 && ((HeroItemSwitchState *)hero)->found_zip != 0
            && ((HeroItemSwitchState *)hero)->slot[0].item != 0 && ((HeroItemSwitchState *)hero)->slot[0].item != 9) {
            ((HeroItemSwitchState *)hero)->remembered[0] = ((HeroItemSwitchState *)hero)->slot[0].item;
        }
        /* Circle (or R1): the equipped gun; L2+R2 with the lock-on mod */
        if (slot == 0) {
            locked = 0;
            if (((HeroItemSwitchState *)hero)->slot[0].item == 9 && equipped_gun[0] != 0
                && (((flag_bits = item_flags[equipped_gun[0]]) >> 5) & 1) == 1
                && (((HeroPadButtons *)hero_pad)->held & 3) == 3) {
                if ((((HeroPadButtons *)hero_pad)->pressed & 3) != 0) {
                    locked = 1;
                }
            }
            if ((((HeroPadButtons *)hero_pad)->pressed & 0x20) != 0
                || ((((HeroPadButtons *)hero_pad)->pressed & 8) != 0 && hero_camera_allowed() != 0) || locked != 0) {
                if (((HeroItemSwitchState *)hero)->b25E8 == 0 && ((HeroItemSwitchState *)hero)->gun_request == 0
                    && ((HeroItemSwitchState *)hero)->slot[0].item != equipped_gun[slot] && equipped_gun[slot] != 0) {
                    changed = 1;
                    ((HeroItemSwitchState *)hero)->item[slot] = equipped_gun[slot];
                }
            }
        }
        clank_or_skin = 0;
        if (((G_4EC600 *)player_bolts)->h40 == 4 || skin_get() > 0) {
            clank_or_skin = 1;
        }
        if (slot == 1 && clank_or_skin == 0) {
            if (((HeroItemSwitchState *)hero)->state_type == 0xF && D_00142CAE[0] != 0
                && (equipped_gun[1] != 0xE || ((HS_4EC600 *)(hero + slot * 0x50))->item == 0)) {
                ((HeroItemSwitchState *)hero)->request[1] = 0xE;
                if (((HS_4EC600 *)(hero + slot * 0x50))->item == 0) {
                    ((HeroItemSwitchState *)hero)->remembered[slot] = 0xCC;
                } else {
                    ((HeroItemSwitchState *)hero)->remembered[slot] = ((HS_4EC600 *)(hero + slot * 0x50))->item;
                }
            }
            if (((HeroItemSwitchState *)hero)->walk_slow_flag != 0 && gravity_boots_owned[0] != 0
                && (equipped_gun[1] != 0xD || ((HS_4EC600 *)(hero + slot * 0x50))->item == 0)) {
                ((HeroItemSwitchState *)hero)->request[1] = 0xD;
                if (((HS_4EC600 *)(hero + slot * 0x50))->item != 0) {
                    ((HeroItemSwitchState *)hero)->remembered[slot] = ((HS_4EC600 *)(hero + slot * 0x50))->item;
                } else {
                    ((HeroItemSwitchState *)hero)->remembered[slot] = 0xCC;
                }
            }
        }
        if (slot == 2) {
            u8 *moby = ((HeroItemSwitchState *)hero)->slot[2].moby;

            if (moby != 0) {
                if (((HeroItemSwitchState *)hero)->state_type == 0x11 || ((HeroItemSwitchState *)hero)->state == 0x78
                    || ((HeroItemSwitchState *)hero)->state == 0x6C || ((HeroItemSwitchState *)hero)->state == 0x84
                    || ((HeroItemSwitchState *)hero)->b2878 != 0) {
                    *(s16 *)(((HS_4EC600 *)(hero + slot * 0x50))->moby + 0x7C) = 1;
                } else {
                    *(s16 *)(moby + 0x7C) = 0;
                }
            }
        }
        forced = 0;
        if (slot == 3) {
            if (hero_hand_blocks_firing() != 0 || ((HeroItemSwitchState *)hero)->state == 0x12) {
                if (equipped_suit[1] != 4 && ((HeroItemSwitchState *)hero)->slot[3].item != 4) {
                    ((HeroItemSwitchState *)hero)->remembered[3] = ((HeroItemSwitchState *)hero)->slot[3].item;
                    forced = 1;
                    ((HeroItemSwitchState *)hero)->request[3] = 4;
                }
            } else if (((HeroItemSwitchState *)hero)->slot[3].item == 4 && ((HeroItemSwitchState *)hero)->remembered[3] != 0) {
                ((HeroItemSwitchState *)hero)->restore[3] = 1;
            }
            if (((HeroItemSwitchState *)hero)->state == 8 && equipped_gun[slot] == 4) {
                if (((G_4EC600 *)player_bolts)->b31 != 0) {
                    ((HeroItemSwitchState *)hero)->request[slot] = 3;
                } else {
                    ((HeroItemSwitchState *)hero)->request[slot] = 2;
                }
            }
        }
        /* Put back the remembered item */
        if (((HeroItemSwitchState *)hero)->restore[slot] != 0) {
            ((HeroItemSwitchState *)hero)->restore[slot] = 0;
            remembered_item = ((HeroItemSwitchState *)hero)->remembered[slot];
            if (remembered_item != 0 && remembered_item != ((HS_4EC600 *)(hero + slot * 0x50))->item) {
                s32 item = remembered_item;

                if (remembered_item == 0xCC) {
                    item = 0;
                }

                if (remembered_item != 9) {
                    equipped_gun[slot] = item;
                }
                ((HeroItemSwitchState *)hero)->item[slot] = item;
                ((HeroItemSwitchState *)hero)->remembered[slot] = 0;
                if (slot == 0) {
                    ((Row_4EC600 *)weapon_table_l01)[item_weapon_rows[((HeroItemSwitchState *)hero)->item[0]]].w20 = 0x20;
                }
                changed = 1;
            }
        }
        if (((HeroItemSwitchState *)hero)->request[slot] == 0x1E) {
            if (func_L01_004EC598() != 0) {
                if (((HeroItemSwitchState *)hero)->guise_timer == 0) {
                    ((HeroItemSwitchState *)hero)->h2888 = 1;
                    ((HeroItemSwitchState *)hero)->guise_timer = 0x12;
                    ((HeroItemSwitchState *)hero)->h288A = 1;
                }
                changed = 1;
            }
            ((HeroItemSwitchState *)hero)->request[slot] = 0;
        }
        if (((HeroItemSwitchState *)hero)->request[slot] == 0x16) {
            shield_charger_fire(((Row_4EC600 *)weapon_table_l01)[item_weapon_rows[0x16]].b1);
            ((HeroItemSwitchState *)hero)->request[slot] = 0;
        }
        if (((HeroItemSwitchState *)hero)->request[slot] != 0) {
            if (((HeroItemSwitchState *)hero)->request[slot] != ((HeroItemSwitchState *)hero)->item[slot]) {
                if (slot == 1
                    && (((HeroItemSwitchState *)hero)->h368 == 0 || ((HeroItemSwitchState *)hero)->request[1] == 0xD)
                    && ((HeroItemSwitchState *)hero)->remembered[1] == 0) {
                    ((G_4EC600 *)player_bolts)->h4C = ((HeroItemSwitchState *)hero)->request[1];
                    if (((G_4EC600 *)player_bolts)->h4C == 0xCC) {
                        ((G_4EC600 *)player_bolts)->h4C = 0;
                    }
                }
                wanted = ((HeroItemSwitchState *)hero)->request[slot];
                if (wanted == 0xCC) {
                    ((HeroItemSwitchState *)hero)->item[slot] = 0;
                    equipped_gun[slot] = 0;
                } else {
                    ((HeroItemSwitchState *)hero)->item[slot] = wanted;
                    if (forced == 0 || wanted != 4) {
                        equipped_gun[slot] = wanted;
                    }
                    if (slot == 0) {
                        ((Row_4EC600 *)weapon_table_l01)[item_weapon_rows[((HeroItemSwitchState *)hero)->item[0]]].w20 = 0x20;
                    }
                }
                changed = 1;
            } else {
                ((HeroItemSwitchState *)hero)->request[slot] = 0;
            }
        }
        if (((HS_4EC600 *)(hero + slot * 0x50))->b1C == 2) {
            changed = 0;
        }
        if (((HS_4EC600 *)(hero + slot * 0x50))->b1C == 1 && ((HS_4EC600 *)(hero + slot * 0x50))->b19 == 0) {
            ((HS_4EC600 *)(hero + slot * 0x50))->b19 = ((HS_4EC600 *)(hero + slot * 0x50))->b1D;
        }
        if (fast_subtract_rotations_cf(&((HS_4EC600 *)(hero + slot * 0x50))->b19) == 0) {
            changed = 0;
        }
        /* A gadget waits until its class has streamed in */
        if (slot == 0) {
            if (changed != 0) {
                ((HeroItemSwitchState *)hero)->pending_gadget = ((HeroItemSwitchState *)hero)->item[slot];
                changed = 0;
            }
            if (((HeroItemSwitchState *)hero)->pending_gadget != 0) {
                s32 gadget = ((Row_4EC600 *)weapon_table_l01)[item_weapon_rows[((HeroItemSwitchState *)hero)->pending_gadget]].gadget;

                if (gadget_is_ready(gadget) == 0) {
                    gadget_prefetch(gadget);
                } else {
                    changed = 1;
                    ((HeroItemSwitchState *)hero)->item[slot] = ((HeroItemSwitchState *)hero)->pending_gadget;
                    ((HeroItemSwitchState *)hero)->pending_gadget = 0;
                }
            }
        }
        if (changed != 0) {
            ((HS_4EC600 *)(hero + slot * 0x50))->held_frames = 3;
            hero_glance_reset();
            ((HeroItemSwitchState *)hero)->idle_timer = rand_int(0x2A, 0x4B);
            hero_item_layer_trigger(((HeroItemSwitchState *)hero)->item[slot]);
            if (((HeroItemSwitchState *)hero)->firing != 0) {
                hero_fire_stop();
            }
            if (slot == 0) {
                if (((HeroItemSwitchState *)hero)->item[0] == 9) {
                    ((G_4EC600 *)player_bolts)->wrench_out = 1;
                } else {
                    ((G_4EC600 *)player_bolts)->wrench_out = 0;
                    switch (((HeroItemSwitchState *)hero)->item[0]) {
                    case 0x6F:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 120.0f;
                        break;
                    case 0x2F:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 33.0f;
                        break;
                    case 0x27:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 20.0f;
                        break;
                    case 0x37:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 20.0f;
                        break;
                    case 0x3F:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 80.0f;
                        break;
                    case 0x4F:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 80.0f;
                        break;
                    case 0x87:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 40.0f;
                        break;
                    case 0x97:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 60.0f;
                        break;
                    default:
                        ((HeroItemSwitchState *)hero)->look_cam_range = 60.0f;
                        break;
                    }
                }
            }
            if (slot == 3) {
                if (((HeroItemSwitchState *)hero)->slot[3].item == 3) {
                    ((G_4EC600 *)player_bolts)->b31 = 1;
                } else {
                    ((G_4EC600 *)player_bolts)->b31 = 0;
                }
            }
            ((HS_4EC600 *)(hero + slot * 0x50))->b1A = 0;
            ((HeroItemSwitchState *)hero)->request[slot] = 0;
            ((HeroItemSwitchState *)hero)->wrench_request = 0;
            ((HeroItemSwitchState *)hero)->gun_request = 0;
            held = ((HeroItemSwitchState *)hero)->item[slot];
            if (slot == 0
                && ((Row_4EC600 *)weapon_table_l01)[item_weapon_rows[held]].hold_type
                       != ((HeroItemSwitchState *)hero)->hold_type) {
                if (((HeroItemSwitchState *)hero)->hold_layer[0] != 0) {
                    *(s32 *)(((HeroItemSwitchState *)hero)->hold_layer[0] + 0x34) = 1;
                }
                if (((HeroItemSwitchState *)hero)->hold_layer[1] != 0) {
                    *(s32 *)(((HeroItemSwitchState *)hero)->hold_layer[1] + 0x34) = 1;
                }
            }
            if (((HS_4EC600 *)(hero + slot * 0x50))->moby != 0
                && ((Moby_4EC600 *)((HS_4EC600 *)(hero + slot * 0x50))->moby)->cls[0xC] >= 3) {
                moby_anim_blend(((HS_4EC600 *)(hero + slot * 0x50))->moby, 2, 0, 2);
            }
            if (((HS_4EC600 *)(hero + slot * 0x50))->back_moby != 0 && slot != 3
                && ((Moby_4EC600 *)((HS_4EC600 *)(hero + slot * 0x50))->back_moby)->cls[0xC] >= 3) {
                moby_anim_blend(((HS_4EC600 *)(hero + slot * 0x50))->back_moby, 2, 0, 2);
            }
            ((HS_4EC600 *)(hero + slot * 0x50))->hand_mode = 3;
        }
        if (slot == 2 && equipped_suit[0] == 0 && ((HeroItemSwitchState *)hero)->slot[2].moby == 0) {
            ((HeroItemSwitchState *)hero)->request[2] = 0x17;
        }
    }
}
/* localdecomp:end func_L01_004EC600 */

/* localdecomp:start func_L01_004ED188 */
extern u8 hero[];
extern s32 frame_flip_count;
extern void hero_item_switch(s32);
extern void hand_slot_remove(s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);

/* Updates the seven item slots. A slot in place runs hero_item_switch and starts its sequence
   blend; a leaving slot is removed (at once for the hand and slot 1). Each moby's own update is
   then called, except for slot 6. */
void hand_slots_update(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        u8 *ratchet = hero;
        u8 *slot_data = ratchet + i * 80;
        u8 *moby = *(u8 **)(slot_data + 0x1200);
        void (*callback)(u8 *);

        if (moby != 0) {
            switch (*(int *)(slot_data + 0x1224)) {
            case 2:
                ++*(int *)(slot_data + 0x1220);
                hero_item_switch(i);
                if ((moby[0x60] & 2) && moby[0x43] == 0
                    && (*(u8 **)(moby + 0x24))[0xC] >= 2)
                    moby_anim_blend(moby, 1, 0, 2);
                break;
            case 3:
                ++slot_data[0x121B];
                if ((moby[0x60] & 2) || i == 1 || i == 0)
                    hand_slot_remove(i, frame_flip_count + 2);
                break;
            }
            {
                u8 *hero_again = hero;

                if (*(int *)(hero_again + 0x16B0) == 2 && i == 0
                    && *(int *)(hero_again + 0x1228) != 9)
                    continue;
            }
            if (moby != 0 && moby[0x20] != 254 && moby[0x20] != 253 && i != 6) {
                callback = *(void (**)(u8 *))(moby + 0x64);
                if (callback != 0)
                    callback(moby);
            }
        } else {
            hero_item_switch(i);
        }
    }
}
/* localdecomp:end func_L01_004ED188 */

/* localdecomp:start func_L01_004ED328 */
extern u8 hero[];

extern s32 hero_hand_blocks_firing(void);
extern void hero_spawn_item_mobys(void);
extern void hero_place_item_mobys(s32);
extern void hero_item_colors_update(void);
extern void hero_hand_item_glow(void);
extern void hand_slots_update(void);

/* Sets the hand's request and no-firing flags from the hero's state, then spawns, places and
   updates the item mobys. */
void hero_items_frame(void) {
    if (hero_hand_blocks_firing() != 0 || ((HeroHandFlags *)&hero)[0].unk25C4 == 176) {
        ((HeroHandFlags *)&hero)[0].unk25E8 = 1;
        ((HeroHandFlags *)&hero)[0].unk25ED = 1;
    }
    if (hero_hand_blocks_firing() != 0 || ((HeroHandFlags *)&hero)[0].unk25C4 == 49 || ((HeroHandFlags *)&hero)[0].unk25CC == 3 ||
        ((HeroHandFlags *)&hero)[0].unk25C4 == 18 || ((HeroHandFlags *)&hero)[0].unk25C4 == 135 ||
        ((HeroHandFlags *)&hero)[0].unk25C4 == 176) {
        ((HeroHandFlags *)&hero)[0].unk25EF = 1;
    } else {
        ((HeroHandFlags *)&hero)[0].unk25EF = 0;
    }
    hero_spawn_item_mobys();
    hero_place_item_mobys(((HeroHandFlags *)&hero)[0].unk25C0);
    hero_item_colors_update();
    hero_hand_item_glow();
    hand_slots_update();
}
/* localdecomp:end func_L01_004ED328 */

/* localdecomp:start func_L01_004ED3F8 */
extern u8 hero[];
extern u8 *hero_pad;
extern s32 level_current;
extern s32 clank_texture_state;
__asm__(".extern D_L01_001DBD58, 4");
extern f32 hero_look_eye_height_body2;
extern void clear_moby_transform_history(void *);
extern void set_hero_item_moby_flag_bit0(s32);
extern void moby_env_transition_apply(void *);
extern void hero_scale_update(void);
extern void clank_texture_load(s32);
extern void hero_anim_cut(s32, s32);
extern void front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
extern void clank_ring_init(void);
extern void clank_ring_update(void);
extern void clank_ring_draw(void);
extern void hero_fire_stop(void);
extern void hand_slots_update(void);
extern void hero_restore_character_004ED3F8(s32);
extern void hero_sounds_stop(void);
extern void hero_joint_springs_reset(void);
extern void hero_body_size_update(s32);
extern void hero_clear_queued_sequence(void);
extern void hud_run_slot_callback(s32);
extern void hero_change_state(s32, s32);

/* The hero's block at `hero`, as far as hero_set_character uses it (hero.h has the rest) */
typedef struct HeroCharacterState {
    u8 pad_0[0xBF4];
    u8 *unk_BF4;
    u8 *hero_moby_c18;             /* 0xBF8: the hero's moby */
    u8 pad_BFC[4];
    f32 anim_rate;                 /* 0xC00 */
    f32 anim_key_rate;             /* 0xC04 */
    u8 pad_C08[0x16CC - 0xC08];
    f32 look_eye_height;           /* 0x16CC */
    u8 pad_16D0[0x1A50 - 0x16D0];
    s32 unk_1A50;
    u8 pad_1A54[0x1A58 - 0x1A54];
    s32 unk_1A58;
    u8 pad_1A5C[0x1B90 - 0x1A5C];
    u8 blk_1B90[0x1CE0 - 0x1B90];  /* passed as an address */
    u8 blk_1CE0[0x25C0 - 0x1CE0];  /* passed as an address */
    u8 *body_moby;                 /* 0x25C0 */
    s32 state;                     /* 0x25C4 */
    u8 pad_25C8[0x25E4 - 0x25C8];
    u8 critter_mode;               /* 0x25E4: 1 while he plays Clank */
    u8 unk_25E5;
    u8 unk_25E6;
    u8 pad_25E7[0x2850 - 0x25E7];
    s32 health;                    /* 0x2850 */
    s32 unk_2854;
    u16 unk_2858;
} HeroCharacterState;

/* hero_set_character: makes the hero play Ratchet (0) or Clank (1): critter mode, the moby, the look height and the animation rates */
void hero_set_character(s32 character, s32 new_state, u8 *moby) {
    HeroCharacterState *ratchet = (HeroCharacterState *)&hero;
    u16 flags;
    s32 health;
    u16 ratchet_health;

    if (ratchet->critter_mode == character) {
        return;
    }
    if (ratchet->critter_mode != 0) {
        hero_restore_character_004ED3F8(0);
    }
    flags = *(u16 *)(moby + 0x34) & 0xFFBE;
    *(u16 *)(moby + 0x34) = flags;
    hero_fire_stop();
    ratchet->unk_25E6 = 1;
    hand_slots_update();
    ratchet->body_moby = ratchet->hero_moby_c18;
    clear_moby_transform_history(ratchet->blk_1B90);
    clear_moby_transform_history(ratchet->blk_1CE0);
    *(s32 *)(ratchet->body_moby + 0x9C) = -1;
    set_hero_item_moby_flag_bit0(1);
    hero_sounds_stop();
    hero_joint_springs_reset();
    ratchet->critter_mode = character;
    ratchet->unk_BF4 = moby;
    ratchet->body_moby = moby;
    if ((u8)character == 2) {
        ratchet->look_eye_height = hero_look_eye_height_body2;
    }
    if (ratchet->critter_mode == 1) {
        ratchet->look_eye_height = 1.1f;
        if (*(u32 *)(hero_pad + 0x1A0) & 0x10) {
            front_hud_widget_set(0x23, 0, (void *)clank_ring_init, (void *)clank_ring_update, (void *)clank_ring_draw, 0, 0);
            hud_run_slot_callback(3);
        }
    }
    ratchet = (HeroCharacterState *)&hero;
    hero_body_size_update(1);
    *(u16 *)(ratchet->body_moby + 0x34) |= 6;
    ratchet->anim_rate = 1.0f;
    ratchet->anim_key_rate = 1.0f;
    hero_clear_queued_sequence();
    moby_env_transition_apply(ratchet->body_moby);
    hero_scale_update();
    if (character == 1) {
        ratchet_health = *(u16 *)&ratchet->health;
        health = ratchet->unk_2854;
        ratchet->unk_2858 = ratchet_health;
        ratchet->health = health;
        if (health >= 5) {
            ratchet->health = 4;
        }
        ratchet->unk_1A50 = 0;
        ratchet->unk_1A58 = 0;
        if (level_current == 0x17 && clank_texture_state != character) {
            clank_texture_load(1);
        }
        hero_anim_cut(0x14, 0);
    }
    hero_change_state(new_state, 2);
}
/* localdecomp:end func_L01_004ED3F8 */

/* localdecomp:start func_L01_004ED5F8 */
#include "vu0.h"
/* Stops the hero: zeroes his speeds and velocity vectors. */
void hero_stop_motion(void) {
    extern void hero_clear_speed(void);
    extern u8 hero_velocity[];
    u8 *motion = hero_velocity;
    u8 *ratchet;
    qzero(motion);
    hero_clear_speed();
    ratchet=motion-0x110;
    qzero(motion-0x20);
    qzero(motion);
    qzero(motion+0x10);
    qzero(motion+0x20);
    qzero(motion+0x50);
    qzero(motion-0x70);
    qzero(motion-0x10);
    *(s32 *)(ratchet+0x1A4)=0;
    *(s32 *)(ratchet+0x178)=0;
    *(s32 *)(ratchet+0x170)=0;
}
/* localdecomp:end func_L01_004ED5F8 */

/* localdecomp:start func_L01_004ED658 */
extern void moby_remove(S_4E8698o *a0);
extern u8 hero[];



extern s32 game_mode_current;
extern u8 quick_select_ring_init[];
extern u8 quick_select_ring_update[];
extern u8 quick_select_ring_draw[];
extern u8 hero_pose_buffer[];
extern u8 hero_next_pose_buffer[8];
extern void moby_anim_layer_free(HeroAnimatedMoby *, s32 *);
extern void hero_joint_springs_reset(void);
extern void front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
extern void hud_run_slot_callback(s32);
extern void hero_sounds_stop(void);
extern void hero_clear_queued_sequence(void);
extern s32 moby_anim_frame(HeroAnimatedMoby *, s32, s32, void *);
extern void hero_change_state(s32, s32);

/* Turns the hero back into Ratchet's normal body: removes Clank's parts and restores Ratchet's
   health when the body was Clank, removes the extra mobys, and puts Ratchet's moby and animation
   back. */
void hero_restore_character(void) {
    HeroAnimatedMoby *moby;

    if ((*(HeroAttachedMobys *)&hero).b9700 == 1) {
        (*(HeroAttachedMobys *)&hero).w10324 = (*(HeroAttachedMobys *)&hero).w10320;
        (*(HeroAttachedMobys *)&hero).w10320 = (*(HeroAttachedMobys *)&hero).h10328;
        if ((*(HeroAttachedMobys *)&hero).m6688) {
            ((void (*)(HeroAnimatedMoby *))moby_remove)((*(HeroAttachedMobys *)&hero).m6688);
            (*(HeroAttachedMobys *)&hero).m6688 = 0;
        }
        if ((*(HeroAttachedMobys *)&hero).m6692) {
            ((void (*)(HeroAnimatedMoby *))moby_remove)((*(HeroAttachedMobys *)&hero).m6692);
            (*(HeroAttachedMobys *)&hero).m6692 = 0;
        }
        if ((*(HeroAttachedMobys *)&hero).m6736) {
            ((void (*)(HeroAnimatedMoby *))moby_remove)((*(HeroAttachedMobys *)&hero).m6736);
            (*(HeroAttachedMobys *)&hero).m6736 = 0;
        }
        if ((*(HeroAttachedMobys *)&hero).m6744) {
            ((void (*)(HeroAnimatedMoby *))moby_remove)((*(HeroAttachedMobys *)&hero).m6744);
            (*(HeroAttachedMobys *)&hero).m6744 = 0;
        }
        if ((*(HeroAttachedMobys *)&hero).w6672) {
            moby_anim_layer_free((*(HeroAttachedMobys *)&hero).m9664, &(*(HeroAttachedMobys *)&hero).w6672);
        }
    }
    hero_joint_springs_reset();
    (*(HeroAttachedMobys *)&hero).b9700 = 0;
    front_hud_widget_set(35, 0, quick_select_ring_init, quick_select_ring_update, quick_select_ring_draw, 0, 0);
    hud_run_slot_callback(3);
    if ((*(HeroAttachedMobys *)&hero).m3060) {
        (*(HeroAttachedMobys *)&hero).m3060->h52 &= 0xFFF9;
    }
    (*(HeroAttachedMobys *)&hero).m3060 = 0;
    if ((*(HeroAttachedMobys *)&hero).m3068) {
        ((void (*)(HeroAnimatedMoby *))moby_remove)((*(HeroAttachedMobys *)&hero).m3068);
        (*(HeroAttachedMobys *)&hero).m3068 = 0;
    }
    hero_sounds_stop();
    (*(HeroAttachedMobys *)&hero).m9664 = (*(HeroAttachedMobys *)&hero).m3064;
    (*(HeroAttachedMobys *)&hero).m3064->pos = (*(HeroAttachedMobys *)&hero).q128;
    (*(HeroAttachedMobys *)&hero).m9664->w156 = 0;
    (*(HeroAttachedMobys *)&hero).f3076 = 1.0f;
    hero_clear_queued_sequence();
    moby = (*(HeroAttachedMobys *)&hero).m9664;
    if (moby->b66 != 255) {
        (*(HeroAttachedMobys *)&hero).m9664->w88 = moby_anim_frame(moby, moby->b66, moby->b64, hero_pose_buffer);
    }
    moby = (*(HeroAttachedMobys *)&hero).m9664;
    (*(HeroAttachedMobys *)&hero).m9664->w92 = moby_anim_frame(moby, moby->b67, moby->b65, hero_next_pose_buffer);
    if ((*(HeroAttachedMobys *)&hero).w9668 != 101 || (game_mode_current != 2 && game_mode_current != 6)) {
        hero_change_state(0, 1);
    }
}
/* localdecomp:end func_L01_004ED658 */

/* localdecomp:start func_L01_004ED838 */
extern void hero_scale_across_up(s32, s32);
extern void hero_scale_up_component(s32, s32, f32);
extern void hero_frame_set_length_xy(s32, s32);
extern void hero_set_up_component(s32, s32, f32);
/* Changes a knockback vector in the hero's frame: sets its length across his up axis to length
   and its up component to up. With from_direction set it goes through `hero_scale_across_up` and
   `hero_scale_up_component` instead, which do not use length. */
void hero_adjust_knockback(s32 vector, s32 from_direction, f32 length, f32 up) {
    if (from_direction != 0) {
        hero_scale_across_up(vector, vector);
        hero_scale_up_component(vector, vector, up);
    } else {
        hero_frame_set_length_xy(vector, vector);
        hero_set_up_component(vector, vector, up);
    }
}
/* localdecomp:end func_L01_004ED838 */

/* localdecomp:start func_L01_004ED8A8 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;
    u8 pad90[0x60];
    vu0_v4 vel;
    u8 pad100[0x10];
    vu0_v4 vel2;
    u8 pad120[0xBC];
    s16 timer;
    u8 pad1DE[0x3E];
    s16 timer2;
    u8 pad21E[0x16];
    s32 blocked;
    u8 pad238[0x3F6];
    s16 f62E;
    u8 pad630[0x34];
    u8 *f664;
    u8 pad668[0xE11];
    u8 grounded;
    u8 pad147A[0x236];
    s32 camera;
    u8 pad16B4[0xF0C];
    u8 *target;
    s32 mode;
    s32 pad25C8;
    s32 state;
    u8 pad25D0[0x14];
    u8 form;
    u8 pad25E5[0x223];
    u8 *interacted;
    u8 pad280C[0x44];
    s32 active;
} HeroHitState;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 direction;
    u8 *target;
    u32 flags;
    u8 kind;
    u8 pad29[3];
    f32 amount;
    u32 flags30;
    s32 pad34;
    u8 *owner;
    s32 pad3C;
} HeroHitContact;

extern HeroHitState hero_004ED8A8;
extern s32 game_mode_current_004ED8A8;
extern HeroHitContact damage_queue_entries[];
extern u8 player_bolts_004ED8A8[];
extern s16 armor_worn __attribute__((section(".data")));
extern s32 challenge_mode_active_004ED8A8(void);
extern f32 shield_charger_points_get(void);
extern f32 shield_charger_absorb(f32);
extern f32 hero_armor_damage_factor(s32);
extern void hero_sounds_stop_004ED8A8(void);
extern void hero_point_local_004ED8A8(void *, s32, f32, f32, f32);
extern void hero_change_state_004ED8A8(s32, s32);
extern u8 *damage_queue_get(void *, s32, s32);
extern void hero_damage(s32);
extern void rumble_start_id(s32, s32);
extern void hero_play_sound(s32, s32);
extern void hero_adjust_knockback_004ED8A8(void *, s32, f32, f32);
extern void hero_scale_up_component_004ED8A8(void *, void *, f32);

/* Handles a hit on the hero from the damage queue and returns 1 when it takes effect, else 0.
   With apply set it chooses the hurt state for his body kind and adds the knockback to his
   velocities; without it, it takes the damage and starts the invulnerability timer. Shield
   Charger points and armor reduce the damage first. */
s32 hero_take_hit(s32 apply) {
    HeroHitContact *contact;
    vu0_v4 knockback;
    u8 *moby;
    s32 armor;
    s32 from_direction;
    f32 push_length;

    if (hero_004ED8A8.state == 20 || hero_004ED8A8.state == 7) {
        return 0;
    }
    if (hero_004ED8A8.mode == 0x74) {
        return 0;
    }
    if (hero_004ED8A8.mode == 0x31) {
        return 0;
    }
    if (hero_004ED8A8.timer != 0) {
        return 0;
    }
    if (game_mode_current_004ED8A8 != 0) {
        return 0;
    }
    hero_004ED8A8.interacted = 0;
    if (hero_004ED8A8.target[0xA8] == 0xFF) {
        return 0;
    }
    contact = &damage_queue_entries[hero_004ED8A8.target[0xA8]];
    if (contact->owner != hero_004ED8A8.target) {
        return 0;
    }
    if (!(contact->flags & 9)) {
        return 0;
    }
    if (hero_004ED8A8.blocked != 0) {
        return 0;
    }
    if (contact->amount != 0.0f && challenge_mode_active_004ED8A8() != 0 && hero_004ED8A8.form != 5) {
        player_bolts_004ED8A8[0x5A] = 0;
        player_bolts_004ED8A8[0x5B] = 0;
    }
    if (shield_charger_points_get() != 0.0f && hero_004ED8A8.form == 0 && !(contact->flags & 0x20000000)) {
        contact->amount = shield_charger_absorb(contact->amount);
        if (contact->amount == 0.0f) {
            return 0;
        }
    }
    if ((contact->flags & 0x20000000) && hero_004ED8A8.form == 0) {
        armor = armor_worn;
        if (armor > 4) {
            armor = 4;
        }
        if (armor < 0) {
            armor = 0;
        }
        contact->amount /= hero_armor_damage_factor(armor);
    }
    hero_004ED8A8.interacted = contact->target;
    if (hero_004ED8A8.state == 15) {
        hero_004ED8A8.f664 = (u8 *)contact;
        hero_004ED8A8.f62E = 1;
        return 0;
    }
    if (apply) {
        hero_sounds_stop_004ED8A8();
        from_direction = 0;
        if (contact->flags30 & 1) {
            knockback = contact->direction;
            if (contact->direction.w == 5627.9248046875f) {
                from_direction = 1;
            }
        } else if (contact->target) {
            vec_sub_ba(&knockback, &hero_004ED8A8.pos, contact->target + 0x10);
        } else {
            hero_point_local_004ED8A8(&knockback, 0, -1.0f, 0.0f, 0.0f);
        }
        switch (hero_004ED8A8.form) {
        case 0:
            moby = hero_004ED8A8.interacted;
            if (moby != 0 && (*(s16 *)(moby + 0xAA) == 0x4EB || *(s16 *)(moby + 0xAA) == 0x558 || *(s16 *)(moby + 0xAA) == 0x1C5F)) {
                hero_change_state_004ED8A8(0x82, 1);
                return 1;
            }
            if ((hero_004ED8A8.mode == 1 || hero_004ED8A8.mode == 0x1D || hero_004ED8A8.camera == 2) && !(contact->flags & 8)) {
                moby = damage_queue_get(hero_004ED8A8.target, 1, 0);
                if (moby) {
                    hero_damage(*(f32 *)(moby + 0x2C));
                }
                if (hero_004ED8A8.active == 0) {
                    hero_change_state_004ED8A8(0x16, 1);
                } else {
                    rumble_start_id(0x12, 0);
                }
                hero_004ED8A8.timer = 0x40;
                if (hero_004ED8A8.timer2 == 0) {
                    hero_004ED8A8.timer2 = 15;
                }
                hero_play_sound(20, 0);
                return 0;
            }
            if (hero_004ED8A8.state == 18) {
                hero_change_state_004ED8A8(0x77, 1);
            } else if (hero_004ED8A8.state == 17) {
                hero_change_state_004ED8A8(0x78, 1);
            } else if (contact->flags & 8) {
                hero_change_state_004ED8A8(0x91, 1);
            } else {
                hero_change_state_004ED8A8(0x16, 1);
            }
            if (hero_004ED8A8.mode == 0x91) {
                qzero(&knockback);
            } else {
                push_length = 0.066000007f;
                if (hero_004ED8A8.grounded) {
                    push_length = 0.0f;
                }
                hero_adjust_knockback_004ED8A8(&knockback, from_direction, push_length, 0.034000002f);
                if (from_direction && contact->kind == 4) {
                    hero_scale_up_component_004ED8A8(&knockback, &knockback, 2.0f);
                }
            }
            break;
        case 1:
            hero_change_state_004ED8A8(0x42, 1);
            hero_adjust_knockback_004ED8A8(&knockback, from_direction, 0.060000002f, 0.060000002f);
            break;
        case 3:
            hero_change_state_004ED8A8(0x55, 1);
            hero_adjust_knockback_004ED8A8(&knockback, from_direction, 0.10000001f, 0.048000004f);
            break;
        }
        vec_add_ba(&hero_004ED8A8.vel, &hero_004ED8A8.vel, &knockback);
        vec_add_ba(&hero_004ED8A8.vel2, &hero_004ED8A8.vel2, &knockback);
    } else if (hero_004ED8A8.timer == 0) {
        moby = damage_queue_get(hero_004ED8A8.target, 1, 0);
        if (moby) {
            hero_damage(*(f32 *)(moby + 0x2C));
        } else {
            hero_damage(1);
        }
        hero_004ED8A8.timer = 0x40;
    }
    return 1;
}
/* localdecomp:end func_L01_004ED8A8 */

/* localdecomp:start func_L01_004EDE10 */
typedef struct {
    u8 pad0[0x234];
    s32 f234;
    u8 pad238[0x25C4 - 0x238];
    s32 state;
    u8 pad25C8[0x25F2 - 0x25C8];
    u8 respawn;
    u8 pad25F3[0x25F7 - 0x25F3];
    u8 area; /* 0xFF for none */
    u8 pad25F8[0x28C9 - 0x25F8];
    u8 f28C9;
    u8 pad28CA[0x28CC - 0x28CA];
    S_4E8698o *f28CC;
} HeroDeathState;
typedef struct {
    u8 pad0[0x40];
    u16 h40;
    u8 pad42[0x5A - 0x42];
    u8 b5A;
    u8 b5B;
    u8 pad5C[0x78 - 0x5C];
    u16 h78;
} Stats_4EDE10;
extern u8 hero[];
extern s32 level_death_counts[];
extern s32 hero_death_count;
extern s32 level_current;
extern s32 frame_counter;        /* a sized extern with no hint: Ps2EeAs reads it with `lui` */
extern u8 progress_flags[][16];
extern s32 area_deaths[][16];
extern s32 area_death_counts[] __attribute__((section(".sdata"))); /* deaths per area: small data to the compiler (one `la`) */
extern u8 player_bolts[];
extern void help_records_clear_high_bit(void);
extern void fade_to_black(s32);
extern void hero_mesh_swap(s32 restore);
extern void moby_remove(S_4E8698o *a0);
extern s32 challenge_mode_active(void);

/* hero_death_done: counts the death in the stats and asks the level to bring him back */
void hero_death_done(void) {
    s32 min_frames;
    u8 area;

    level_death_counts[level_current]++;
    hero_death_count++;
    help_records_clear_high_bit();
    if (((HeroDeathState *)hero)->area != 0xFF) {
        if (((HeroDeathState *)hero)->state == 0x79 || ((HeroDeathState *)hero)->state == 0x7E) {
            min_frames = 1500;
        } else {
            min_frames = 750;
        }
        if (frame_counter >= min_frames) {
            area = ((HeroDeathState *)hero)->area;
            if (!(progress_flags[level_current][area] & 0x80)) {
                area_deaths[level_current][area & 0xF]++;
            }
        }
        area_death_counts[((HeroDeathState *)hero)->area & 0xF]++;
    }
    fade_to_black(13);
    if (((HeroDeathState *)hero)->f234 != 0) {
        ((Stats_4EDE10 *)player_bolts)->h40 = ((Stats_4EDE10 *)player_bolts)->h78;
        hero_mesh_swap(0);
        ((HeroDeathState *)hero)->f28C9 = 0;
        if (((HeroDeathState *)hero)->f28CC != 0) {
            moby_remove(((HeroDeathState *)hero)->f28CC);
            ((HeroDeathState *)hero)->f28CC = 0;
        }
    }
    if (challenge_mode_active() != 0) {
        ((Stats_4EDE10 *)player_bolts)->b5A = 0;
        ((Stats_4EDE10 *)player_bolts)->b5B = 0;
    }
    ((HeroDeathState *)hero)->respawn = 1;
}
/* localdecomp:end func_L01_004EDE10 */

/* localdecomp:start func_L01_004EDFA8 */
/* Returns whether a moby is the wrench (class 0x47); 0 for no moby. */
s32 moby_is_wrench(S4EA *moby) {
    if (moby == 0) return 0;
    return moby->t == 0x47;
}
/* localdecomp:end func_L01_004EDFA8 */

/* localdecomp:start func_L01_004EDFC8 */
extern u8 hero[];
extern u8 camera_matrix[];
extern f32 camera_yaw[];
extern f32 hero_frame_yaw(void *, s32);
extern f32 angle_between(f32 a, f32 b);
extern u8 *hero_pad;

/* While L2 or R2 is held, or a strafe timer runs, returns 1 if the hero's facing is still at
   least the given angle off the camera's yaw, else 0. */
s32 hero_strafe_off_camera(f32 angle) {
    f32 difference;

    if ((*(u32 *)(hero_pad + 416) & 3) != 0 ||
        ((*(HeroTurnState *)&hero).f16B0 != 0 && (*(func_004EA708_P *)&hero).h5172 != 0)) {
        if ((*(func_004EA708_P *)&hero).b9716 != 0) {
            difference = hero_frame_yaw(camera_matrix, 0);
            difference = fabs_asm(difference);
        } else {
            difference = angle_between((*(func_004EA708_P *)&hero).f152, camera_yaw[0]);
        }
        if (difference < angle) {
            return 0;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004EDFC8 */

/* localdecomp:start func_L01_004EE068 */
extern u8 hero[];
extern f32 approach_float(f32 *, f32, f32);
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Sets the target top, bottom and radius of the hero's collision body from his body kind and
   state, and eases the current values towards them when there is room. With snap set they jump
   straight to the targets first. */
void hero_body_size_update(s32 snap) {
    switch ((*(HeroBodyShape *)&hero).vehicle_mode) {
    case 0:
        (*(HeroBodyShape *)&hero).top_target = 0.8f;
        (*(HeroBodyShape *)&hero).bottom_target = 0.7f;
        (*(HeroBodyShape *)&hero).radius_target = 0.45f;
        break;
    case 1:
        (*(HeroBodyShape *)&hero).top_target = 0.55f;
        (*(HeroBodyShape *)&hero).bottom_target = 0.45f;
        (*(HeroBodyShape *)&hero).radius_target = 0.25f;
        break;
    case 3:
        (*(HeroBodyShape *)&hero).top_target = 0.8f;
        (*(HeroBodyShape *)&hero).bottom_target = 0.6f;
        (*(HeroBodyShape *)&hero).radius_target = 0.45f;
        break;
    }
    if ((*(HeroBodyShape *)&hero).control_mode == 4) {
        if ((*(HeroBodyShape *)&hero).f47C < (*(HeroBodyShape *)&hero).f1B8 &&
            !(*(HeroBodyShape *)&hero).f46E)
            (*(HeroBodyShape *)&hero).bottom_target = (*(HeroBodyShape *)&hero).f488;
    } else if ((*(HeroBodyShape *)&hero).move_state == 6) {
        (*(HeroBodyShape *)&hero).bottom_target = 0.5f;
    } else if ((*(HeroBodyShape *)&hero).move_state == 4) {
        (*(HeroBodyShape *)&hero).top_target = 0.3500000238418579f;
    } else if ((u32)((*(HeroBodyShape *)&hero).control_mode - 17) < 2) {
        (*(HeroBodyShape *)&hero).top_target = 0.0f;
        (*(HeroBodyShape *)&hero).bottom_target = 0.0f;
    } else if ((*(HeroBodyShape *)&hero).f1474 && (*(HeroBodyShape *)&hero).f360) {
        (*(HeroBodyShape *)&hero).top_target = 0.8f;
        (*(HeroBodyShape *)&hero).bottom_target = 0.9f;
    } else if ((*(HeroBodyShape *)&hero).move_state == 129) {
        (*(HeroBodyShape *)&hero).radius_target = 0.8f;
    } else if ((*(HeroBodyShape *)&hero).move_state == 80) {
        (*(HeroBodyShape *)&hero).radius_target = 0.5f;
    }
    if (snap != 0) {
        (*(HeroBodyShape *)&hero).top = (*(HeroBodyShape *)&hero).top_target;
        (*(HeroBodyShape *)&hero).bottom = (*(HeroBodyShape *)&hero).bottom_target;
        (*(HeroBodyShape *)&hero).radius = (*(HeroBodyShape *)&hero).radius_target;
    }
    if (!(*(HeroBodyShape *)&hero).wall_hit ||
        (*(HeroBodyShape *)&hero).prev_control_mode == 18 ||
        (*(HeroBodyShape *)&hero).f25E0 == 18 ||
        ((*(HeroBodyShape *)&hero).vehicle_mode == 0 && (*(HeroBodyShape *)&hero).bottom < 0.53f) ||
        (*(HeroBodyShape *)&hero).control_mode == 17 ||
        (*(HeroBodyShape *)&hero).f1476 ||
        vec_distance_xy(&(*(HeroBodyShape *)&hero).v260, &(*(HeroBodyShape *)&hero).v80) >
            (*(HeroBodyShape *)&hero).radius * 0.5f) {
        approach_float(&(*(HeroBodyShape *)&hero).top, (*(HeroBodyShape *)&hero).top_target, 0.024f);
        approach_float(&(*(HeroBodyShape *)&hero).bottom, (*(HeroBodyShape *)&hero).bottom_target, 0.024f);
        game_spring(&(*(HeroBodyShape *)&hero).radius, &(*(HeroBodyShape *)&hero).radius_vel,
                          (*(HeroBodyShape *)&hero).radius_target, 0.0288000014f, 0.43200004f, 0.08000000566f);
    }
}
/* localdecomp:end func_L01_004EE068 */

/* localdecomp:start func_L01_004EE388 */
extern u8 hero[];
extern void hero_turn_towards(f32 gain, f32 damping, f32 cap, s32 a);
/* Turns the hero towards the camera's yaw while strafing, keeping the turn rate in +0x143C. */
void hero_strafe_turn(void) {
    u8 *ratchet = hero;
    *(f32 *)(ratchet + 0x1A0) = camera_transform.x18;
    *(s128 *)(ratchet + 0x190) = *(s128 *)((u8 *)&camera_transform + 0x380);
    *(f32 *)(ratchet + 0x1A4) = *(f32 *)(ratchet + 0x143C);
    hero_turn_towards(0.060480002f, 0.36f, 0.38397247f, 0);
    *(f32 *)(ratchet + 0x143C) = *(f32 *)(ratchet + 0x1A4);
}
/* localdecomp:end func_L01_004EE388 */

/* localdecomp:start func_L01_004EE400 */
extern u8 hero[];
extern s32 timer_tick_short(void *a0);
extern void hero_strafe_turn(void);
/* The walk's strafing step: takes the strafe heading from the move angle, slows him briefly when
   he changes side, turns him with hero_strafe_turn, then zeroes the walk's yaw rate and angle
   error. */
void hero_strafe_walk(void) {
    u8 *ratchet = hero;
    u8 *hero_after;
    f32 scale;
    *(s128 *)(ratchet + 0x1420) = *(s128 *)(ratchet + 0x190);
    *(f32 *)(ratchet + 0x1438) = *(f32 *)(ratchet + 0x1A0);
    timer_tick_short(ratchet + 0x144C);
    timer_tick_short(ratchet + 0x144E);
    scale = 1.0f;
    if (*(u8 *)(ratchet + 0x25E4) == 0) {
        if (*(u8 *)(ratchet + 0x1437) == 0) {
            *(s16 *)(ratchet + 0x144E) = 3;
            if (*(s16 *)(ratchet + 0x144C) != 0) {
                scale = 0.0f;
            }
        } else if (*(u8 *)(ratchet + 0x1437) == 1) {
            *(s16 *)(ratchet + 0x144C) = 3;
            if (*(s16 *)(ratchet + 0x144E) != 0) {
                scale = (3.0f - (f32)*(s16 *)(ratchet + 0x144E)) / 3.0f;
            }
        }
    }
    hero_after = hero;
    *(f32 *)(hero_after + 0x1B4) *= scale;
    hero_strafe_turn();
    *(f32 *)(hero_after + 0x1A8) = 0.0f;
    *(f32 *)(hero_after + 0x1A4) = 0.0f;
}
/* localdecomp:end func_L01_004EE400 */

/* localdecomp:start func_L01_004EE4E0 */
extern u8 hero[];


extern u8 hero_previous_position[];
extern u8 strafing[];
extern u8 *hero_pad;
extern s32 hero_camera_allowed(void);
extern s32 timer_tick_short(void *a0);
extern u8 hero_pick_gravity_mode(void);
extern f32 stick_magnitude(void);
extern f32 vec_length_xy(void *a0);
extern f32 fast_atan2(f32 a, f32 b);
extern void **class_vtable_get(s32 a0, s32 a1, s32 a2);
extern void hero_update_state(void);
extern void matrix_from_angles(void *a0, void *a1);
extern void mat4_identity(void *a0);
extern void matrix_transpose_rotation(void *a0, void *a1);
extern void hero_body_size_update(s32 a0);
extern void hero_probe_wall_and_drop(void);
extern void hero_timers_update(void);

/* Runs the hero's frame: reads the sticks (using the d-pad when the stick is under 0.25),
   updates the state, records yaw and position history, rebuilds his matrix and body size, and
   calls the class 7791 hooks around it. */
void hero_update(void) {
    void **hooks;
    s32 pad;
    u8 *pad_state;
    func_004EA708_P *ratchet;
    s32 axis;

    *(s128 *)hero_previous_position = *(s128 *)(hero_previous_position - 8800);
    if ((*(u32 *)(hero_pad + 416) & 3) && hero_camera_allowed() == 0) {
        ratchet = (func_004EA708_P *)(hero_previous_position - 8928);
        if (ratchet->h5172 <= 0) {
            ratchet->h5172 = 1;
        }
    } else {
        timer_tick_short(strafing);
    }
    if ((*(func_004EA708_P *)&hero).w9668 == 16) {
        (*(func_004EA708_P *)&hero).h5172 = 0;
    }
    (*(func_004EA708_P *)&hero).b9716 = hero_pick_gravity_mode();
    (*(func_004EA708_P *)&hero).w656 = 0;
    (*(func_004EA708_P *)&hero).f8800 = *(f32 *)(hero_pad + 264);
    (*(func_004EA708_P *)&hero).f8804 = -*(f32 *)(hero_pad + 268);
    (*(func_004EA708_P *)&hero).f10300 = stick_magnitude();
    if (vec_length_xy(&(*(func_004EA708_P *)&hero).f8800) < 0.25f) {
        pad_state = hero_pad;
        axis = ((*(s32 *)(pad_state + 432) >> 13) & 1) - ((*(s32 *)(pad_state + 432) >> 15) & 1);
        (*(func_004EA708_P *)&hero).f8800 = (f32)axis;
        axis = (*(s32 *)(pad_state + 432) >> 14) & 1;
        (*(func_004EA708_P *)&hero).f8804 = (f32)((*(s32 *)(pad_state + 432) & 0x1000) ? 1 - axis : -axis);
    }
    (*(func_004EA708_P *)&hero).f10296 = stick_magnitude();
    (*(func_004EA708_P *)&hero).f10304 = fast_atan2((*(func_004EA708_P *)&hero).f8800, (*(func_004EA708_P *)&hero).f8804);
    hooks = class_vtable_get(7791, 0, 12);
    if (hooks != 0) {
        ((void (*)(void))hooks[1])();
    }
    hero_update_state();
    (*(func_004EA708_P *)&hero).fhist[(*(func_004EA708_P *)&hero).w9964] = (*(func_004EA708_P *)&hero).f152;
    (*(func_004EA708_P *)&hero).w9964 = ((*(func_004EA708_P *)&hero).w9964 + 1) % 32;
    if (++(*(func_004EA708_P *)&hero).w9968 > 32) {
        (*(func_004EA708_P *)&hero).w9968 = 32;
    }
    (*(func_004EA708_P *)&hero).hist[(*(func_004EA708_P *)&hero).w9972] = (*(func_004EA708_P *)&hero).v128;
    (*(func_004EA708_P *)&hero).w9972 = ((*(func_004EA708_P *)&hero).w9972 + 1) % 32;
    if (++(*(func_004EA708_P *)&hero).w9976 > 32) {
        (*(func_004EA708_P *)&hero).w9976 = 32;
    }
    matrix_from_angles(&(*(func_004EA708_P *)&hero), (*(func_004EA708_P *)&hero).v144);
    mat4_identity((*(func_004EA708_P *)&hero).v64);
    matrix_transpose_rotation((*(func_004EA708_P *)&hero).v64, &(*(func_004EA708_P *)&hero));
    hero_body_size_update(0);
    hero_probe_wall_and_drop();
    hero_timers_update();
    if (hooks != 0) {
        ((void (*)(void))hooks[2])();
    }
}
/* localdecomp:end func_L01_004EE4E0 */

/* localdecomp:start func_L01_004EE780 */
extern u8 hero[];
extern f32 vec_length(void *);
/* Returns the hero's stick magnitude: the mean of the larger axis and the vector length, at most
   1. */
f32 stick_magnitude(void) {
    u8 *ratchet = hero;
    f32 abs_x = fabs_asm(*(f32 *)(ratchet + 8800));
    f32 abs_y = fabs_asm(*(f32 *)(ratchet + 8804));
    f32 larger;
    f32 magnitude;

    if (abs_y < abs_x) larger = abs_x; else larger = abs_y;
    magnitude = (larger + vec_length(ratchet + 8800)) * 0.5f;
    if (1.0f < magnitude) magnitude = 1.0f;
    return magnitude;
}
/* localdecomp:end func_L01_004EE780 */

/* localdecomp:start func_L01_004EE7F8 */
/* Returns 1 when the hero's animation passed the given frame this tick, that is, the frame at
   +0xC18 is beyond it by no more than the step at +0xC1C. */
int anim_frame_crossed(f32 frame)
{
    HeroAnimFrameStep *ratchet = (HeroAnimFrameStep *)hero;
    if (frame < ratchet->anim_frame) {
        if (ratchet->anim_frame - frame <= ratchet->frame_step)
            return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004EE7F8 */

/* localdecomp:start func_L01_004EE838 */
extern u8 hero[];
/* Zeroes the hero's target speed and speed. */
void hero_clear_speed(void) {
    (*(HeroSpeeds *)&hero).a = 0;
    (*(HeroSpeeds *)&hero).b = 0;
}
/* localdecomp:end func_L01_004EE838 */

/* localdecomp:start func_L01_004EE850 */
extern u8 hero[];
extern S_4E56A8q camera_transform;
extern f32 vec_length_xy(void *a0);
extern f32 fast_atan2(f32 a, f32 b);
extern f32 angle_between(f32 a, f32 b);
extern f32 angle_add(f32 a, f32 b);
extern f32 hero_facing_yaw(void);
extern void divide_vector_xyz(void *a0, void *a1, f32 len);
extern void vec_rotate_by_matrix(void *a0, void *a1, void *a2);
extern void hero_set_up_component(s32, s32, f32);
extern void vec_set_length(void *, s32, float);
extern s32 pad_pressed_within(s32, s32, s32, s32);

typedef struct HeroStickState {
    u8 pad0[0x98];
    f32 f152;
    u8 pad9C[0x190 - 0x9C];
    S_4E56A8vec move;
    f32 move_angle;
    u8 pad1A4[0x1B0 - 0x1A4];
    f32 target_speed;
    u8 pad1B4[0x1434 - 0x1B4];
    s16 h5172;
    u8 backpedal;
    u8 strafe_side;
    u8 pad1438[0x16B0 - 0x1438];
    s32 f16B0;
    u8 pad16B4[0x2260 - 0x16B4];
    f32 stick_x;
    f32 stick_y;
    u8 pad2268[0x25C0 - 0x2268];
    u8 *res25C0;
    u8 pad25C4[0x25F4 - 0x25C4];
    u8 strafe_active;
    u8 pad25F5[0x2838 - 0x25F5];
    f32 stick_mag;
} HeroStickState;

/* hero_stick_move: turns the stick into the move angle (0x1A0), the target speed (0x1B0) and
 * the move vector (0x190), and while strafing sorts it into a side. mode 1 zeroes an axis
 * under 0.12 while the other is over 0.7. */
void hero_stick_move(f32 max_speed, s32 mode) {
    S_4E56A8vec stick;
    S_4E56A8vec one;
    f32 length;
    f32 angle;
    s32 side;
    f32 stick_angle;
    f32 nx;
    f32 zero;
    f32 oy;
    f32 ox;

    stick.x = (*(HeroStickState *)&hero).stick_x;
    stick.y = -(*(HeroStickState *)&hero).stick_y;
    if (mode == 1) {
        if (fabs_asm(stick.y) > 0.7f && fabs_asm(stick.x) < 0.12f) {
            stick.x = 0.0f;
        }
        if (fabs_asm(stick.x) > 0.7f && fabs_asm(stick.y) < 0.12f) {
            stick.y = 0.0f;
        }
    }
    length = vec_length_xy(&stick);
    if (1.0f < length) {
        divide_vector_xyz(&stick, &stick, length);
    }
    if (stick.x == 0.0f && stick.y == 0.0f) {
        (*(HeroStickState *)&hero).target_speed = 0.0f;
        if ((*(HeroStickState *)&hero).strafe_active) {
            (*(HeroStickState *)&hero).move_angle = hero_facing_yaw();
        } else {
            (*(HeroStickState *)&hero).move_angle = (*(HeroStickState *)&hero).f152;
        }
        *(s128 *)&one = 0;
        one.x = 1.0f;
        vec_rotate_by_matrix(&(*(HeroStickState *)&hero).move, &one,
                      (*(HeroStickState *)&hero).res25C0 + 0xC0);
        return;
    }
    angle = fast_atan2(-stick.y, -stick.x);
    (*(HeroStickState *)&hero).move_angle = angle;
    if ((*(HeroStickState *)&hero).h5172 != 0 ||
        ((*(HeroStickState *)&hero).f16B0 == 1 && pad_pressed_within(40, 2, 0, 0) != 0)) {
        side = 2;
        stick_angle = fast_atan2(stick.x, stick.y);
        if (angle_between(stick_angle, 1.5707964f) < 0.78539819f) {
            side = 3;
        } else if (angle_between(stick_angle, 0.0f) < 0.78539819f) {
            side = 1;
        } else if (angle_between(stick_angle, 3.1415927f) < 0.78539819f) {
            side = 0;
        }
        (*(HeroStickState *)&hero).strafe_side = side;
        if (side == 3 && 0.15f < (*(HeroStickState *)&hero).stick_mag) {
            (*(HeroStickState *)&hero).backpedal = 1;
        } else {
            (*(HeroStickState *)&hero).backpedal = 0;
        }
    }
    zero = 0.0f;
    (*(HeroStickState *)&hero).move_angle =
        angle_add((*(HeroStickState *)&hero).move_angle, camera_transform.x18);
    ox = stick.x;
    oy = stick.y;
    stick.y = -ox;
    stick.x = -oy;
    stick.w = zero;
    stick.z = zero;
    vec_rotate_by_matrix(&(*(HeroStickState *)&hero).move, &stick, (u8 *)&camera_transform + 0x380);
    hero_set_up_component((s32)&(*(HeroStickState *)&hero).move,
                      (s32)&(*(HeroStickState *)&hero).move, zero);
    vec_set_length(&(*(HeroStickState *)&hero).move, (s32)&(*(HeroStickState *)&hero).move, 1.0f);
    (*(HeroStickState *)&hero).target_speed = max_speed * vec_length_xy(&stick);
}
/* localdecomp:end func_L01_004EE850 */

/* localdecomp:start func_L01_004EEBA8 */
extern u8 hero[];
extern s32 level_current;
extern f32 hero_walk_speed_factor;
extern void hero_stick_move(f32 max_speed, s32 mode);
/* Sets the hero's walk target speed from the stick: 0.02 times the walk speed factor and stick
   magnitude, reduced on level 21 when +0x1479 is set and in state 0x75 (with a floor of 0.05). */
void hero_walk_target(void) {
    u8 *ratchet;
    hero_stick_move(1.0f, 0);
    ratchet = hero;
    if (0.0f < *(f32 *)(ratchet + 0x1B0)) {
        *(f32 *)(ratchet + 0x1B0) = hero_walk_speed_factor * 0.020000001f * *(f32 *)(ratchet + 0x2838);
    }
    if (level_current == 0x15 && *(u8 *)(ratchet + 0x1479) != 0) {
        *(f32 *)(ratchet + 0x1B0) *= 0.85f;
    }
    ratchet = hero;
    if (*(s32 *)(ratchet + 0x25C4) == 0x75) {
        *(f32 *)(ratchet + 0x1B0) *= 0.8f;
        if (*(f32 *)(ratchet + 0x1B0) < 0.050000004f) {
            *(f32 *)(ratchet + 0x1B0) = 0.050000004f;
        }
    }
}
/* localdecomp:end func_L01_004EEBA8 */

/* localdecomp:start func_L01_004EEC98 */
extern void matrix_from_angles(void *a0, void *a1);

extern Vec4 hero_rotation[4];
extern void mat4_multiply(Vec4 *, Vec4 *, Vec4 *);
extern void matrix_to_angles(Vec4 *, Vec4 *);

/* Turns the hero by the angles x, y and z: composes their matrix with that of his rotation
   (+0x90) and reads the new angles back. */
void hero_rotate_by_angles(f32 x, f32 y, f32 z) {
    Vec4 angles;
    Vec4 turn[4];
    Vec4 rotation[4];

    angles.f[0] = x;
    angles.f[1] = y;
    angles.f[2] = z;
    ((void (*)(Vec4 *, Vec4 *))matrix_from_angles)(turn, &angles);
    ((void (*)(Vec4 *, Vec4 *))matrix_from_angles)(rotation, hero_rotation);
    mat4_multiply(rotation, rotation, turn);
    matrix_to_angles(rotation, hero_rotation);
}
/* localdecomp:end func_L01_004EEC98 */

/* localdecomp:start func_L01_004EED18 */

extern u8 hero_move_vector[];

extern void vec4_transform(Vec4 *out, void *a, void *b);
extern f32 fast_atan2(f32 x, f32 y);
extern f32 angle_spring(f32 *out, void *a, void *b, f32 f0, f32 f1, f32 f2, f32 f3);
extern void hero_rotate_by_angles(f32 a, f32 b, f32 c);

/* Turns the hero towards his move vector within his own frame: springs a yaw step towards the
   vector's local yaw, stores the remaining error at +0x1A8 and rotates him by the step. */
void hero_turn_towards_in_frame(void *mode, f32 gain, f32 damping, f32 cap) {
    Vec4 v;
    f32 yaw_step;
    f32 move_yaw;
    u8 *move = hero_move_vector;
    f32 zero = 0.0f;
    vec4_transform(&v, move, move - 336);
    move_yaw = fast_atan2(v.f[0], v.f[1]);
    yaw_step = zero;
    *(f32 *)(move + 24) = angle_spring(&yaw_step, move + 20, mode, move_yaw, gain, damping, cap);
    hero_rotate_by_angles(zero, zero, yaw_step);
}
/* localdecomp:end func_L01_004EED18 */

/* localdecomp:start func_L01_004EEDD0 */
extern f32 angle_spring(f32 *out, void *a, void *b, f32 f0, f32 f1, f32 f2, f32 f3);
extern void hero_turn_towards_in_frame(void *arg, f32 a, f32 b, f32 c);
extern u8 hero[];
extern s32 pad_pressed_within(s32, s32, s32, s32);


/* Turns the hero towards his move direction with a damped spring given by gain, damping and rate
   cap. Gain and cap are tripled in camera mode 1 while firing or after a recent R1 press. */
void hero_turn_towards(f32 gain, f32 damping, f32 cap, s32 mode) {
    HeroTurnState *g;
    HeroTurnState *h;
    h = &(*(HeroTurnState *)&hero);
    if (h->f16B0 == 1) {
        if (h->f25E9 != 0 || pad_pressed_within(40, 2, 0, 0) != 0) {
            gain *= 3.0f;
            cap *= 3.0f;
        }
    }
    g = &(*(HeroTurnState *)&hero);
    if (g->f25F4 != 0) {
        ((void (*)(f32, f32, f32, s32))hero_turn_towards_in_frame)(gain, damping, cap, mode);
    } else {
        g->f1A8 = ((f32 (*)(void *, void *, f32, f32, f32, f32, s32))angle_spring)(g->f98, g->f1A4, g->f1A0, gain, damping, cap, mode);
    }
}
/* localdecomp:end func_L01_004EEDD0 */

LINKER_REMNANT("asm/levels", func_L01_004EEEB8);

/* localdecomp:start func_L01_004EEEC0 */
extern u8 hero[];
extern void hero_turn_towards(f32 x, f32 y, f32 z, s32 a);

/* Turns the hero while setting off on a walk, with the spring's gain, damping and cap scaled by
   his stick magnitude. Skidding and firing certain guns (items 16, 17, 39, 47) use their own
   values. */
void hero_walk_turn(void)
{
    float speed = ((HeroWalkTurnState *)hero)->speed;
    float gain;
    float damping;
    float cap;
    if (speed == 1.0f) {
        gain = 0.0316800028f;
    } else {
        gain = speed * 0.0288000014f;
        if (gain > 0.0316800028f)
            gain = 0.0316800028f;
        if (gain < 0.0144000007f)
            gain = 0.0144000007f;
    }
    if (((HeroWalkTurnState *)hero)->speed == 1.0f) {
        cap = 0.111701079f;
    } else {
        cap = speed * 0.0767944903f;
        if (cap > 0.111701079f)
            cap = 0.111701079f;
        if (cap < 0.038397245f)
            cap = 0.038397245f;
    }
    damping = 0.388800025f;
    if (((HeroWalkTurnState *)hero)->skidding) {
        gain = 0.050400004f;
        cap = 0.233874128f;
    }
    switch (hero_item_in_slot(0)) {
    case 16:
    case 17:
    case 39:
    case 47:
        if (((HeroWalkTurnState *)hero)->firing && !((HeroWalkTurnState *)hero)->skidding) {
            if (speed > 0.95f) {
                gain = 0.0244800021f;
                damping = 0.259200007f;
                cap = 0.174532936f;
            } else {
                gain = speed * 0.01296f;
                damping = 0.216000021f;
                cap = speed * 0.094247788f;
            }
        }
        break;
    default:
        break;
    }
    hero_turn_towards(gain, damping, cap, 0);
}
/* localdecomp:end func_L01_004EEEC0 */

/* localdecomp:start func_L01_004EF128 */
extern u8 hero[];
extern f32 approach_float(f32 *, f32, f32);
/* Moves the hero's speed towards his target speed, by at most accel when speeding up and decel
   when slowing down. */
void hero_approach_speed(f32 accel, f32 decel) {
    u8 *ratchet = hero;
    if (*(f32 *)(ratchet + 0x1B4) < *(f32 *)(ratchet + 0x1B0)) {
        approach_float((f32 *)(ratchet + 0x1B4), *(f32 *)(ratchet + 0x1B0), accel);
    } else {
        approach_float((f32 *)(ratchet + 0x1B4), *(f32 *)(ratchet + 0x1B0), decel);
    }
}
/* localdecomp:end func_L01_004EF128 */

/* localdecomp:start func_L01_004EF178 */
extern u8 hero[];
extern char hero_intended_velocity[];
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void dir_from_angles(void *, f32, f32, f32);
/* Sets the hero's intended velocity (+0xF0) from his speed along a yaw: the given yaw, or his
   facing when it is above pi. In his own frame (+0x25F4 set) it points along his local axis
   instead. */
void hero_velocity_along(f32 yaw) {
    u8 *ratchet = hero;
    Vec4 velocity;
    f32 heading = *(f32 *)(ratchet + 0x98);
    f32 speed;
    if (yaw <= 3.1415927f) {
        heading = yaw;
    }
    speed = *(f32 *)(ratchet + 0x1B4);
    if (*(u8 *)(ratchet + 0x25F4)) {
        Vec4 v;
        f32 z = 0.0f;
        v.f[0] = fast_cos(z) * speed;
        v.f[1] = fast_sin(z) * speed;
        v.f[2] = z;
        vec4_transform(&v, &v, ratchet);
        velocity.q = v.q;
    } else {
        dir_from_angles(&velocity, speed, heading, *(f32 *)(ratchet + 0x344));
    }
    *(u128_t *)hero_intended_velocity = velocity.q;
}
/* localdecomp:end func_L01_004EF178 */

/* localdecomp:start func_L01_004EF238 */
extern char hero_intended_velocity[];
extern void vec_set_length(void *, s32, float);
/* Sets the hero's velocity to the given direction with his current speed as its length. */
void hero_velocity_set_direction(s32 direction) {
    char *velocity = hero_intended_velocity;
    vec_set_length(velocity, direction, *(float *)(velocity + 196));
}
/* localdecomp:end func_L01_004EF238 */

/* localdecomp:start func_L01_004EF268 */
#include "vu0.h"
extern u8 hero[];
/* Pushes the hero off a steep surface: when the surface normal at +0x250 tilts 50 degrees or
   more, removes the part of his velocity that goes into it and lowers the vertical velocity by
   0.0432. */
void hero_slide_off_steep_surface(void) {
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32, f32);
    extern void func_0012FE98(void *, void *);
    extern void vec_scale(void *, void *, f32);
    Vec4 normal;
    u8 *ratchet = hero;
    f32 into_surface;
    if (*(s16 *)(ratchet + 0x36E) != 0 &&
        *(f32 *)(ratchet + 0x33C) < 0.15f &&
        *(f32 *)(ratchet + 0x118) > 0.0f &&
        ratchet[0x2A7] != 0 &&
        *(f32 *)(ratchet + 0x258) > 0.0f) {
        f32 horizontal = vec_length_xy(ratchet + 0x250);
        if (fast_atan2(*(f32 *)(ratchet + 0x258), horizontal) >= 0.87266463f) {
            normal.q = *(u128_t *)(ratchet + 0x250);
            normal.f[2] = 0.0f;
            func_0012FE98(&normal, &normal);
            into_surface = -*(f32 *)(ratchet + 0xF0) * normal.f[0] - *(f32 *)(ratchet + 0xF4) * normal.f[1];
            if (into_surface > 0.0f) {
                vec_scale(&normal, &normal, into_surface);
                vec_add_ab(ratchet + 0xF0, ratchet + 0xF0, &normal);
                *(f32 *)(ratchet + 0xF8) -= 0.0432f;
            }
        }
    }
}

/* localdecomp:end func_L01_004EF268 */
