#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/hero.h"
#include "structs/hero_types.h"

extern struct Hero hero_us;
extern s32 level_current_us;

/* localdecomp:start func_L01_00503428 */
/*
 * Its float arguments come before the ints in the prototype: same registers either way, but that
 * order gives retail's argument setup.
 */
extern u8 item_flags_us[];
extern u8 camera_transform_us[];
extern s32 play_time_ticks_us;
extern f32 vec_distance_us(void *, void *);
extern void *target_search(void *from, f32 range, f32 yaw, f32 cone, f32 rise, s32 cls, s32 flag);

extern LockOnKillRecord D_001A7C10_507380;
extern struct Pad *D_001D52FC_507380;

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 yaw;
} HeroLockOnCam;


/*
 * Holding L2 and R2, a new press picks a target near the middle of the view (else near his
 * facing); the target is dropped beyond 30 u, when a button is let go, or when it dies, and a
 * death is counted Picks the lock-on target through target_search (`target_search`).
 */
void hero_lock_on_us(void) {
    u32 time;
    u8 *cam;
    unsigned long flag_bits;

    if (hero_us.item_slots[0].item < 0 || !(((flag_bits = item_flags_us[((struct Hero *)(&hero_us))->item_slots[0].item]) >> 5) & 1)
        || hero_us.look_cam_mode == 1) {
        hero_us.lockon_target = 0;
        return;
    }
    if (hero_us.state == 0x31) {
        hero_us.lockon_target = 0;
        return;
    }
    if (hero_us.lockon_target != 0) {
        if (vec_distance_us(&hero_us.pos.x,
                          ((LockOnTarget *)hero_us.lockon_target)->pos) > 30.0f) {
            hero_us.lockon_target = 0;
        }
        if ((D_001D52FC_507380->held & 3) != 3) {
            hero_us.lockon_target = 0;
        }
        if (hero_us.lockon_target == 0) {
            return;
        }
        if ((((LockOnTarget *)hero_us.lockon_target)->flags & 0x100200000000UL) == 0x100000000000UL) {
            {
                u8 st = ((LockOnTarget *)hero_us.lockon_target)->state;
                if (st == 0xFE) goto drop;
                if (st == 0xFD) goto drop;
                if (((u8 *)hero_us.lockon_target)[0x31] != 0) {
                    return;
                }
            }
drop:
        }
        hero_us.lockon_target = 0;
        if (D_001A7C10_507380.count < 0xFFFF) {
            D_001A7C10_507380.count++;
        }
        time = play_time_ticks_us;
        if (D_001A7C10_507380.time < time) {
            D_001A7C10_507380.time = time;
        }
        D_001A7C10_507380.levels |= 1 << level_current_us;
        D_001A7C10_507380.levels |= 0x80000000;
        return;
    }
    if ((D_001D52FC_507380->held & 3) != 3) {
        return;
    }
    if ((D_001D52FC_507380->pressed & 3) == 0) {
        return;
    }
    cam = camera_transform_us;
    {
        u8 *aim = cam + 0x380;
        f32 yaw = ((HeroLockOnCam *)cam)->yaw;
        hero_us.lockon_target = target_search(aim, 25.0f, yaw, DEG_TO_RAD(35.0f), DEG_TO_RAD(70.0f), 5, 1);
    }
    if ((void *)hero_us.lockon_target == 0) {
        hero_us.lockon_target = target_search(&hero_us, 25.0f, hero_us.rot.z, DEG_TO_RAD(35.0f), DEG_TO_RAD(70.0f), 5, 1);
    }
}
/* localdecomp:end func_L01_00503428 */
