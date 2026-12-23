#include "common.h"
#include "names/us/levels/shared.h"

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


/* localdecomp:start func_L01_00335048 */
s32 order_update_move(u8 *a, u8 *b, u8 *m, u8 *d, s32 value, u8 *cfg, u8 *vt)
{
    extern s32 walker_follow_path_by_index(u8 *, s32);
    extern s32 order_start_move(u8 *, s32, u8 *, u8 *, s32, u8 *);
    extern void nav_goal_update_us(u8 *, void *, s32, s32);
    extern void walker_step_facing_point(u8 *, void *);
    if (*(s32 *)(cfg + 0x6C) != -1 && cfg[0x99] == 0 && b[0x5E] == 0) {
        if (walker_follow_path_by_index(m, *(s32 *)(cfg + 0x6C))) {
            order_start_move(a, (s32)b, m, d, value, cfg);
            b[0x5E] = 1;
        }
    } else if (cfg[0x10] != 2 && cfg[0x11] != 2) {
        if (*(s32 *)(cfg + 0x64) != -1 || *(s32 *)(cfg + 0x60) != -1) {
            u8 *position = d + 0x3F0;
            nav_goal_update_us(m, position, 0, 0);
            walker_step_facing_point(m, position);
        }
    }
    if (cfg[0x97] == 0) {
        (*(void (**)(u8 *, s32, s32))(vt + 0x24))(m, 0, 10);
    } else {
        (*(void (**)(u8 *, s32, s32))(vt + 0x20))(m, 0, 10);
    }
    return 0;
}
/* localdecomp:end func_L01_00335048 */
