#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/help_show_throttled.h"

typedef struct HelpThrottleRecord {
    u8 pad[0x1BC];
    u16 count;
    u16 pad1;
    u32 time;
    u32 flags;
} HelpThrottleRecord;

/* localdecomp:start func_L02_003F4BE8 */
extern HelpThrottleRecord usage_records;
extern s32 play_time_ticks;
extern s32 level_current;
extern s32 hero_camera_allowed(void);
extern void help_show(s32, s32);

/* Shows one of four help messages unless `hero_camera_allowed` returns nonzero (it asks about the
   hero camera) or no more than min_interval frames (at 50 Hz) have passed since the last one;
   records the count, time and level. */
void help_show_throttled(s32 message, u32 min_interval)
{
    if (hero_camera_allowed()) return;
    if (usage_records.count && min_interval >= (u32)((play_time_ticks * 5 + 2) / 6) - usage_records.time) return;
    if (message == 0xB76) help_show(0xB76, 0x19);
    else if (message == 0xCD6) help_show(0xCD6, 0x7F);
    else if (message == 0xCD7) help_show(0xCD7, 0x80);
    else if (message == 0xCD8) help_show(0xCD8, 0x81);
    if (usage_records.count < 0xFFFF) usage_records.count++;
    if (usage_records.time < (u32)((play_time_ticks * 5 + 2) / 6))
        usage_records.time = (play_time_ticks * 5 + 2) / 6;
    {
        u32 bit = 1 << level_current;
        u32 flags = usage_records.flags;
        flags |= bit;
        flags |= 0x80000000;
        usage_records.flags = flags;
    }
}
/* localdecomp:end func_L02_003F4BE8 */
