#ifndef PVARS_SOLDIER_BOT_H
#define PVARS_SOLDIER_BOT_H

#include "common.h"
#include "structs/enemy.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"

struct Moby;

typedef struct {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02[0xE];
    /* 0x10 */ vu0_v4 unk_10;
    /* 0x20 */ u8 unk_20[0xC];
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ u8 unk_30[0xC];
    /* 0x3C */ f32 unk_3C;
} SoldierBotJointLayer;

/* The Soldier Bot's variables. The bot is two mobys: the legs, which own this record, and the
   torso. The bots of the last boss level (soldier_bot_l20) use the same record. */
struct SoldierBotVars {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ struct DamageRecord damage;
    /* 0x070 */ struct WalkerRecord walker; /* walker.timer over 50: it takes the place where it stands as its goal */
    /* 0x160 */ struct HitReaction reaction;
    /* 0x220 */ vu0_v4 aim_point;
    /* 0x230 */ struct Moby *target;
    /* 0x234 */ s16 target_seen;          /* 1 while enemy_find_target has a target */
    /* 0x236 */ u8 unk_236[0xA];
    /* 0x240 */ struct Moby *unk_240;
    /* 0x244 */ u8 unk_244[0xC];
    /* 0x250 */ u8 nav_goal[0x50];        /* for nav_goal_set_moby and nav_goal_update */
    /* 0x2A0 */ struct Moby *nav_target;  /* the moby that nav_goal follows */
    /* 0x2A4 */ u8 unk_2A4[0x2C];
    /* 0x2D0 */ u8 layer[0x80];
    /* 0x350 */ vu0_v4 goal;              /* where the movement mode sends it */
    /* 0x360 */ vu0_v4 start_point;       /* it walks here first */
    /* 0x370 */ s32 zone;                 /* target search: zone and distance */
    /* 0x374 */ f32 zone_distance;
    /* 0x378 */ s32 alert_zone;           /* the same once it is alerted */
    /* 0x37C */ f32 alert_zone_distance;
    /* 0x380 */ s32 attack_path;          /* maps paths, -1 none: modes 3 and 2, then the patrol */
    /* 0x384 */ s32 enter_path;
    /* 0x388 */ s32 unk_388;
    /* 0x38C */ s32 area;                 /* its cuboids are places to shoot from, -1 none */
    /* 0x390 */ s32 patrol_path;
    /* 0x394 */ s32 fires_on_the_move;
    /* 0x398 */ s32 unk_398;
    /* 0x39C */ s32 group_left;           /* bots of its group that must still die before it comes */
    /* 0x3A0 */ s32 waiting;              /* not 0: hidden until its cue */
    /* 0x3A4 */ s32 wait_moby;            /* it comes when this moby is destroyed */
    /* 0x3A8 */ s32 wait_group;           /* it comes when this group is empty */
    /* 0x3AC */ s32 unk_3AC;
    /* 0x3B0 */ f32 grow;                 /* 0 to 1: part of its full scale as a deployer drops it */
    /* 0x3B4 */ f32 start_yaw;
    /* 0x3B8 */ s16 unk_3B8;
    /* 0x3BA */ s16 unk_3BA;
    /* 0x3BC */ f32 enter_speed;
    /* 0x3C0 */ s32 unk_3C0;
    /* 0x3C4 */ s32 appear_timer;
    /* 0x3C8 */ s32 unk_3C8;
    /* 0x3CC */ u8 unk_3CC[4];
    /* 0x3D0 */ s32 lose_timer;           /* back to the patrol when it ends */
    /* 0x3D4 */ s16 unk_3D4;
    /* 0x3D6 */ s16 alert_delay;
    /* 0x3D8 */ s16 alerted;              /* searches with no limit of zone */
    /* 0x3DA */ s16 delayed;
    /* 0x3DC */ s32 shots;
    /* 0x3E0 */ s32 move_mode;            /* soldier_bot_pick_move_mode, 0 to 5 */
    /* 0x3E4 */ s32 step;                 /* step within the state */
    /* 0x3E8 */ f32 weave_yaw;
    /* 0x3EC */ struct Moby *torso;
    /* 0x3F0 */ struct Moby *deployer;    /* the moby that dropped it */
    /* 0x3F4 */ s16 legs_and_torso;       /* 1: sequence 5 for both, 0: sequence 6 */
    /* 0x3F6 */ s16 mode_done;            /* the movement mode must start over */
    /* 0x3F8 */ s32 unk_3F8;
    /* 0x3FC */ s32 flying;
    /* 0x400 */ s32 cutscene_hidden;      /* hidden while a cutscene plays */
    /* 0x404 */ s32 unk_404;
    /* 0x408 */ s16 aim_pitch;
    /* 0x40A */ s16 aim_yaw;
    /* 0x40C */ s16 unk_40C;
    /* 0x40E */ s16 unk_40E;
    /* 0x410 */ SoldierBotJointLayer aim_layer;
};

#endif /* PVARS_SOLDIER_BOT_H */
