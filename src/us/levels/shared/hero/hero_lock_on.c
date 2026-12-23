#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00507380 (src/levels/shared/L01_005063E8.c) */
extern u8 hero_us[];
extern u8 hero_us[];
extern s32 level_current_us;
extern u8 hero_us[];

/* localdecomp:start func_L01_00503428 */
/* hero_lock_on (open-rac-engine lock_on.rs): picks the lock-on target through target_search
   (`target_search`). Its float arguments come before the ints in the prototype: same
   registers either way, but that order gives retail's argument setup. */
extern u8 hero_us[];
extern u8 item_flags_us[];
extern u8 camera_transform_us[];
extern s32 play_time_ticks_us;
extern s32 level_current_us;
extern f32 func_003887C8(void *, void *);
extern void *target_search(void *from, f32 range, f32 yaw, f32 cone, f32 rise, s32 cls, s32 flag);

typedef struct {
    u8 pad0[0x80];
    f32 pos[4];
    u8 pad90[0x98 - 0x90];
    f32 yaw;
    u8 pad9C[0x1228 - 0x9C];
    s32 held_item;
    u8 pad122C[0x1430 - 0x122C];
    void *lock_target;
    u8 pad1434[0x16B0 - 0x1434];
    s32 camera_mode;
    u8 pad16B4[0x25C4 - 0x16B4];
    s32 state;
} HeroLockOn;
typedef struct {
    u8 pad0[0x1A0];
    u32 held;
    u32 pressed;
} P_507380;
typedef struct {
    u8 pad0[0x10];
    f32 pos[4];
    u8 state;
    u8 pad21[0x30 - 0x21];
    unsigned long flags;
} LockOnTarget;
typedef struct {
    u8 pad0[0x1B0];
    u16 count;
    u8 pad1B2[0x1B4 - 0x1B2];
    u32 time;
    u32 levels;
} LockOnKillRecord;
extern LockOnKillRecord D_001A7C10_507380;
extern P_507380 *D_001D52FC_507380;

/* hero_lock_on: holding L2 and R2, a new press picks a target near the middle of the view (else
   near his facing); the target is dropped beyond 30 u, when a button is let go, or when it dies,
   and a death is counted */
void hero_lock_on_us(void) {
    u32 time;
    u8 *cam;
    unsigned long flag_bits;

    if (((HeroLockOn *)hero_us)->held_item < 0 || !(((flag_bits = item_flags_us[((HeroLockOn *)hero_us)->held_item]) >> 5) & 1)
        || ((HeroLockOn *)hero_us)->camera_mode == 1) {
        ((HeroLockOn *)hero_us)->lock_target = 0;
        return;
    }
    if (((HeroLockOn *)hero_us)->state == 0x31) {
        ((HeroLockOn *)hero_us)->lock_target = 0;
        return;
    }
    if (((HeroLockOn *)hero_us)->lock_target != 0) {
        if (func_003887C8(((HeroLockOn *)hero_us)->pos,
                          ((LockOnTarget *)((HeroLockOn *)hero_us)->lock_target)->pos) > 30.0f) {
            ((HeroLockOn *)hero_us)->lock_target = 0;
        }
        if ((D_001D52FC_507380->held & 3) != 3) {
            ((HeroLockOn *)hero_us)->lock_target = 0;
        }
        if (((HeroLockOn *)hero_us)->lock_target == 0) {
            return;
        }
        if ((((LockOnTarget *)((HeroLockOn *)hero_us)->lock_target)->flags & 0x100200000000UL) == 0x100000000000UL) {
            {
                u8 st = ((LockOnTarget *)((HeroLockOn *)hero_us)->lock_target)->state;
                if (st == 0xFE) goto drop;
                if (st == 0xFD) goto drop;
                if (((u8 *)((HeroLockOn *)hero_us)->lock_target)[0x31] != 0) {
                    return;
                }
            }
drop:
        }
        ((HeroLockOn *)hero_us)->lock_target = 0;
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
        f32 yaw = *(f32 *)(cam + 0x18);
        ((HeroLockOn *)hero_us)->lock_target = target_search(aim, 25.0f, yaw, 0.61086524f, 1.2217305f, 5, 1);
    }
    if (((HeroLockOn *)hero_us)->lock_target == 0) {
        ((HeroLockOn *)hero_us)->lock_target = target_search(hero_us, 25.0f, ((HeroLockOn *)hero_us)->yaw, 0.61086524f, 1.2217305f, 5, 1);
    }
}
/* localdecomp:end func_L01_00503428 */
