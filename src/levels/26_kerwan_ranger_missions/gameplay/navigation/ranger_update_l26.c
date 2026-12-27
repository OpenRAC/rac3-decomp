#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_26.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

typedef struct {
    void (*unk_00)(u8 *);
    void (*unk_04)(u8 *);
} RangerHandlerCalls;

/* localdecomp:start func_L26_003E5178 */
s32 ranger_init_l26(s32, s32);
f32 vec_distance_squared(void *, void *);
void moby_ground_probe(void *);
s32 ranger_handle_hit_l26(void *, s32);
extern u8 D_L26_001E2840[];

/* Update: runs set-up in state 0, then hit handling; while the moby is drawn and within 32 units
   of the point at D_L26_001E2840 it also probes the ground under it. */
void ranger_update_l26(struct Moby *moby) {
    s32 pvars;

    pvars = (s32)moby->pvar;
    if ((((moby->state) != 0) || (ranger_init_l26((s32) moby, pvars) != 0)) && (ranger_handle_hit_l26(moby, pvars) != 0) && ((moby->in_view) != 0) && (vec_distance_squared(D_L26_001E2840, &moby->position) < 1024.0f)) {
        moby_ground_probe(moby);
        moby->shadow_range = 0x1E;
    }
}
/* localdecomp:end func_L26_003E5178 */

/* localdecomp:start func_L26_003E5218 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ s16 unk_34;
    /* 0x036 */ u8 unk_36[2];
    /* 0x038 */ u8 unk_38;
    /* 0x039 */ u8 unk_39;
    /* 0x03A */ u8 unk_3A[4];
    /* 0x03E */ u8 unk_3E;
    /* 0x03F */ u8 unk_3F;
    /* 0x040 */ u8 unk_40[4];
    /* 0x044 */ u8 unk_44;
    /* 0x045 */ u8 unk_45[0x3C];
    /* 0x081 */ u8 unk_81;
    /* 0x082 */ u8 unk_82[0x36];
    /* 0x0B8 */ u8 unk_B8;
    /* 0x0B9 */ u8 unk_B9[0xF];
    /* 0x0C8 */ f32 unk_C8;
    /* 0x0CC */ f32 unk_CC;
    /* 0x0D0 */ u8 unk_D0[0x17];
    /* 0x0E7 */ u8 unk_E7;
    /* 0x0E8 */ u8 unk_E8[0x48];
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ u8 unk_134[0xA];
    /* 0x13E */ u8 unk_13E;
} S_5218_O;
extern RangerHandlerCalls *class_vtable_get_kind0(s32 a0, s32 a1);
extern s32 rand_int(s32, s32);
extern void moby_anim_blend(s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
/* Sets up the pvars (health defaults to 100) and returns 1 after entering state 1. If
   pvars+0x130 is positive it instead hands over to the class 0x19E1 handler with a random
   starting frame and returns 0. */
s32 ranger_init_l26(s32 moby_addr, s32 pvars_addr) {
    struct Moby *moby = (struct Moby *)moby_addr;
    S_5218_O *pvars = (S_5218_O *)pvars_addr;
    RangerHandlerCalls *handler;
    s32 frame;
    pvars->unk_B8 = 0xFF;
    pvars->unk_81 = 0xFF;
    pvars->unk_E7 = 1;
    pvars->unk_C8 = 1.0f;
    pvars->unk_CC = 1.0f;
    if (pvars->unk_34 == 0) pvars->unk_34 = 100;
    pvars->unk_30 = (f32)pvars->unk_34;
    pvars->unk_3E = 1;
    pvars->unk_3F = 0;
    pvars->unk_39 = 0;
    pvars->unk_38 = 2;
    if (pvars->unk_44 == 0) pvars->unk_44 = 10;
    if (pvars->unk_130 > 0) {
        handler = class_vtable_get_kind0(0x19E1, 0x6C);
        pvars->unk_130 = -1;
        frame = rand_int(0, 6);
        moby_anim_blend(moby_addr, 0, frame, 0);
        pvars->unk_13E = 2;
        handler->unk_00(moby);
        return 0;
    }
    moby_set_state(moby, 1, -1);
    return 1;
}
/* localdecomp:end func_L26_003E5218 */

/* localdecomp:start func_L26_003E5330 */
typedef struct {
    /* 0x00 */ char _p0[0x44];
    /* 0x44 */ u8 damage;
    /* 0x45 */ u8 unk_45[0x2B];
    /* 0x70 */ u8 unk_70[0x10];
} RangerHitVars;

extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void moby_point_position(void *, s32, void *);
extern void crate_debris_spawn(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void moby_killed(void *, s32, s32);
extern void ranger_dispose_l26(struct Moby *arg0, s32 arg1);
extern u8 D_L26_001D6700[] __attribute__((section(".sdata")));

/* Runs the shared enemy hit reaction; on a killing reaction (4 or 5) it throws debris and an
   explosion, plays a sound, counts the kill and hands the moby on to `ranger_dispose_l26`. Returns
   0 if it died, else 1. */
s32 ranger_handle_hit_l26(void *moby, s32 pvars_addr) {
    RangerHitVars *pvars = (RangerHitVars *)pvars_addr;
    vu0_v4 pos;
    s32 reaction;

    reaction = enemy_take_hit(moby, pvars->unk_70, 0, 0, 0);
    if ((u32)(reaction - 4) < 2) {
        moby_point_position(moby, 0, &pos);
        crate_debris_spawn(moby, 0x3FFF, D_L26_001D6700, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        explosion_spawn((u8 *)&pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 4, 2.5f, 30.0f, (f32)pvars->damage, 15.0f,
                          0, 1, 1, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_play_sound(0, 0, moby);
        moby_killed(moby, 0, 3);
        ranger_dispose_l26(moby, 1);
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L26_003E5330 */

/* localdecomp:start func_L26_003E54F8 */
extern void moby_remove(struct Moby *a0);

typedef struct {
    /* 0x000 */ u8 pad_00[0x130];
    /* 0x130 */ s32 unk_130;
} RangerDisposeL26Vars;


/* If pvars+0x130 is set, calls the class 0x19E1 handler's first method (and its second when the
   flag is set); otherwise removes the moby. */
void ranger_dispose_l26(struct Moby *moby, s32 also_second) {
    RangerHandlerCalls *handler;
    if (((RangerDisposeL26Vars *)moby->pvar)->unk_130 != 0) {
        handler = class_vtable_get_kind0(6625, 108);
        handler->unk_00(moby);
        if (also_second != 0) {
            handler->unk_04(moby);
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L26_003E54F8 */

/* localdecomp:start func_L26_003E5578 */
s32 rand_int(s32, s32);
void moby_anim_blend(s32, s32, s32, s32);

/* Blends the moby to animation 0 starting at a random frame from 0 to 6. */
void anim_restart_random_frame(s32 moby) {
    moby_anim_blend(moby, 0, rand_int(0, 6), 0);
}
/* localdecomp:end func_L26_003E5578 */
