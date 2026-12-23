#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_003F4BE8 (src/levels/shared/L02_003F4BE8.c) */
typedef struct HelpThrottleRecord {
    u8 pad[0x1BC];
    u16 count;
    u16 pad1;
    u32 time;
    u32 flags;
} HelpThrottleRecord;

/* localdecomp:start func_L02_003F1FE8 */
extern HelpThrottleRecord usage_records_us;
extern s32 play_time_ticks_us;
extern s32 level_current_us;
extern s32 hero_camera_allowed(void);
extern void help_show(s32, s32);

/* Queues the help/voice message id unless the camera is not allowed or a recent one is pending;
 * shows ids 0xB76, 0xCD6-0xCD8 via help_show with fixed arguments, bumps a counter and timestamp
 * and sets a flag bit in a global state. */
void help_show_throttled_us(s32 id, u32 delay)
{
    if (hero_camera_allowed()) return;
    if (usage_records_us.count && delay >= (u32)play_time_ticks_us - usage_records_us.time) return;
    if (id == 0xB76) help_show(0xB76, 0x19);
    else if (id == 0xCD6) help_show(0xCD6, 0x7F);
    else if (id == 0xCD7) help_show(0xCD7, 0x80);
    else if (id == 0xCD8) help_show(0xCD8, 0x81);
    if (usage_records_us.count < 0xFFFF) usage_records_us.count++;
    if ((u32)play_time_ticks_us > usage_records_us.time)
        usage_records_us.time = play_time_ticks_us;
    {
        u32 bit = 1 << level_current_us;
        u32 flags = usage_records_us.flags;
        flags |= bit;
        flags |= 0x80000000;
        usage_records_us.flags = flags;
    }
}
/* localdecomp:end func_L02_003F1FE8 */
