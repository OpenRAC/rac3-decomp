#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0054A028 */
typedef struct RocketLaunchVector {
    f32 x, y, z, w;
} RocketLaunchVector;
typedef struct RocketShotVector {
    f32 x, y, z;
} RocketShotVector;
typedef struct RocketTargetGuber {
    char pad0[0x14];
    s32 (**vt)(void *);
} RocketTargetGuber;
/* Widens a 3-float vector to 4 floats with w = 0. */
static __inline__ void set_0054A028(RocketLaunchVector *out, RocketShotVector *in) {
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 0;
}
extern void moby_point_position(void *, s32, void *);
extern RocketTargetGuber *guber_find(s32);
extern u8 *rocket_spawn_mp(void *, void *, s32, void *, f32, s32, s32, f32);
extern s32 func_L39_00577818(void);
extern s32 shot_event_send(s32, s32, void *, s32, s32);

/* Spawns the homing rocket described by a shot event (target UID, launch values and aim
   direction) from the launcher's muzzle, and records the launcher and a replay handle on it. */
void rocket_launcher_fire_mp(u8 *launcher, u8 *shot_data) {
    u8 *pvars = *(u8 **)(launcher + 0x68);
    RocketLaunchVector muzzle_pos;
    RocketLaunchVector aim_dir;
    RocketLaunchVector launch_values;
    s32 target_moby = 0;
    s32 replay_handle;
    s32 target_uid;
    s32 rocket_id;
    u8 *rocket;
    RocketTargetGuber *target_guber;
    moby_point_position(launcher, 0, &muzzle_pos);
    set_0054A028(&aim_dir, (RocketShotVector *)(shot_data + 0x3C));
    set_0054A028(&launch_values, (RocketShotVector *)(shot_data + 0x30));
    target_uid = *(s32 *)(shot_data + 0x2C);
    rocket_id = -1;
    if (target_uid != 0xFFFFFFFF) {
        target_guber = guber_find(target_uid);
        if (target_guber) {
            target_moby = target_guber->vt[4](target_guber);
        }
        rocket_id = (s32)launch_values.y;
    }
    rocket = rocket_spawn_mp(launcher, &muzzle_pos, target_moby, &aim_dir, launch_values.z, *(s32 *)(pvars + 0x40), rocket_id, launch_values.x);
    replay_handle = -1;
    if (func_L39_00577818()) {
        replay_handle = shot_event_send(*(s32 *)(pvars + 0x40), 4, rocket, *(s32 *)(pvars + 0x20), 0);
    }
    if (rocket) {
        *(u8 **)(rocket + 0xB8) = launcher;
        *(s32 *)(*(u8 **)(rocket + 0x68) + 0x54) = replay_handle;
    }
}
/* localdecomp:end func_L39_0054A028 */

/* localdecomp:start func_L39_0054A160 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Q_0054A160;
typedef struct { f32 x, y, z; } V3_0054A160;

/* Copies x, y and z. */
static __inline__ void copy_0054A160(V3_0054A160 *out, Q_0054A160 *in) {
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
void rocket_launcher_shot_message_mp(u8 *launcher, u8 *msg) {
    Q_0054A160 aim_dir;
    Q_0054A160 launch_copy;
    Q_0054A160 launch_values;
    u8 *pvars;
    f32 rocket_id;

    if (msg[3] == 8) {
        pvars = *(u8 **)(launcher + 0x68);
        vec_scale(&aim_dir.x, launcher + 0xD0, -1.0f);
        copy_0054A160((V3_0054A160 *)(msg + 0x18), &aim_dir);
        if (*(s32 *)(pvars + 0x20) != 0) {
            *(u32 *)(msg + 8) = moby_guber_uid(*(s32 *)(pvars + 0x20));
            rocket_id = (f32)rocket_id_alloc_mp();
            *(u128_t *)&launch_values = 0;
            launch_values.x = *(f32 *)(pvars + 0x44);
            launch_values.y = rocket_id;
            launch_values.z = *(f32 *)(pvars + 0x28);
            launch_copy = launch_values;
            copy_0054A160((V3_0054A160 *)(msg + 0xC), &launch_copy);
        } else {
            *(u32 *)(msg + 8) = 0xFFFFFFFF;
        }
    }
}
/* localdecomp:end func_L39_0054A160 */
