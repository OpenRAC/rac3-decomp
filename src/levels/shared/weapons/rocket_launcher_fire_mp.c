#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/shared_weapons_records.h"

/* localdecomp:start func_L39_0054A028 */
typedef struct RocketTargetGuber {
    char pad0[0x14];
    s32 (**vt)(void *);
} RocketTargetGuber;
/* Widens a 3-float vector to 4 floats with w = 0. */
static __inline__ void set_0054A028(Vec4f *out, Vec3f *in) {
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 0;
}
extern void moby_point_position(void *, s32, void *);
extern RocketTargetGuber *guber_find(s32);
extern u8 *rocket_spawn_mp(void *, void *, s32, void *, f32, s32, s32, f32);
extern s32 mp_level_has_class_106a(void);
extern s32 shot_event_send(s32, s32, void *, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ s32 target_uid;
} RocketLauncherFireMpShotData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x54];
    /* 0x54 */ s32 replay_handle;
} RocketLauncherFireVars;



/* Spawns the homing rocket described by a shot event (target UID, launch values and aim
   direction) from the launcher's muzzle, and records the launcher and a replay handle on it. */
void rocket_launcher_fire_mp(struct Moby *launcher, u8 *shot_data) {
    struct RocketLauncherVars *pvars = launcher->pvar;
    Vec4f muzzle_pos;
    Vec4f aim_dir;
    Vec4f launch_values;
    s32 target_moby = 0;
    s32 replay_handle;
    s32 target_uid;
    s32 rocket_id;
    struct Moby *rocket;
    RocketTargetGuber *target_guber;
    moby_point_position(launcher, 0, &muzzle_pos);
    set_0054A028(&aim_dir, (Vec3f *)(shot_data + 0x3C));
    set_0054A028(&launch_values, (Vec3f *)(shot_data + 0x30));
    target_uid = ((RocketLauncherFireMpShotData *)shot_data)->target_uid;
    rocket_id = -1;
    if (target_uid != 0xFFFFFFFF) {
        target_guber = guber_find(target_uid);
        if (target_guber) {
            target_moby = target_guber->vt[4](target_guber);
        }
        rocket_id = (s32)launch_values.y;
    }
    rocket = rocket_spawn_mp(launcher, &muzzle_pos, target_moby, &aim_dir, launch_values.z, (s32)pvars->ratchet, rocket_id, launch_values.x);
    replay_handle = -1;
    if (mp_level_has_class_106a()) {
        replay_handle = shot_event_send((s32)(void *)pvars->ratchet, 4, rocket, (s32)(void *)pvars->unk_20, 0);
    }
    if (rocket) {
        rocket->parent = launcher;
        ((RocketLauncherFireVars *)rocket->pvar)->replay_handle = replay_handle;
    }
}
/* localdecomp:end func_L39_0054A028 */

/* localdecomp:start func_L39_0054A160 */

/* Copies x, y and z. */
static __inline__ void copy_0054A160(Vec3f *out, vu0_v4 *in) {
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

extern void vec_scale(f32 *, void *, f32);
extern u32 moby_guber_uid(s32);
extern s32 rocket_id_alloc_mp(void);

/* Moby message handler: for message 8, fills in the rocket shot data: aim direction, and with a
   locked target its UID, a new rocket id, the lock strength and the target's height; UID -1
   otherwise. */
void rocket_launcher_shot_message_mp(struct Moby *launcher, struct RocketLauncherShotMessageMsg *msg) {
    vu0_v4 aim_dir;
    vu0_v4 launch_copy;
    vu0_v4 launch_values;
    struct RocketLauncherVars *pvars;
    f32 rocket_id;

    if (msg->unk_03 == 8) {
        pvars = launcher->pvar;
        vec_scale(&aim_dir.x, &launcher->matrix[1], -1.0f);
        copy_0054A160((Vec3f *)((u8 *)msg + 0x18), &aim_dir);
        if ((s32)pvars->unk_20 != 0) {
            msg->unk_08 = moby_guber_uid((s32)pvars->unk_20);
            rocket_id = (f32)rocket_id_alloc_mp();
            *(vu0_q *)&launch_values = 0;
            launch_values.x = pvars->lock_strength;
            launch_values.y = rocket_id;
            launch_values.z = pvars->scale;
            launch_copy = launch_values;
            copy_0054A160((Vec3f *)((u8 *)msg + 0xC), &launch_copy);
        } else {
            msg->unk_08 = 0xFFFFFFFF;
        }
    }
}
/* localdecomp:end func_L39_0054A160 */
