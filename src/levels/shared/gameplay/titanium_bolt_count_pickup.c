#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x60 - 0x1C];
    f32 f60;
    f32 f64;
    f32 f68;
} TitaniumBoltSpinVars;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} TitaniumBoltClass;
typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x20 - 0x1C];
    u8 b20;
    u8 pad2[0x24 - 0x21];
    TitaniumBoltClass *cls;
    u8 pad3[0x2C - 0x28];
    f32 f2C;
    u8 pad4[0x68 - 0x30];
    TitaniumBoltSpinVars *st;
    u8 pad5[0xF0 - 0x6C];
    f32 fF0;
    f32 fF4;
    f32 fF8;
    f32 fFC;
} TitaniumBoltMoby;

/* localdecomp:start func_L02_00326BD8 */
typedef struct {
    char pad0[0xB9];
    u8 done;
} State;

extern State story_flags;
extern s32 titanium_bolt_pickup_count;
extern s32 titanium_bolts_found_in_level(s32);
extern s32 titanium_bolts_in_level(s32);
extern void objectives_refresh_all(void);
extern void message_show(s32, s32, s32);

/* Counts one more pickup, then totals two per-level values over all 36 levels; the first time
   the first total reaches the second (probably collected against available) it sets a flag and
   shows message 4784. */
void titanium_bolt_count_pickup(void) {
    s32 collected;
    s32 available;
    s32 i;

    titanium_bolt_pickup_count++;
    if (story_flags.done == 0) {
        collected = 0;
        available = 0;
        for (i = 0; i < 36; i++) {
            collected += titanium_bolts_found_in_level(i);
            available += titanium_bolts_in_level(i);
        }
        if (collected >= available) {
            story_flags.done = 1;
            objectives_refresh_all();
            message_show(4784, -1, 0);
        }
    }
}
/* localdecomp:end func_L02_00326BD8 */
