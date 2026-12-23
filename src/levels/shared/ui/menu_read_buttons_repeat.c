#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005EBDA0 */
extern s32 gui_context_index(void);
typedef struct { u8 pad[0x4500]; } D_002FB100_t;
extern D_002FB100_t *hero_local_get(s32 i);
typedef struct { s32 v[4]; } MenuRepeatTimers;
extern s32 menu_repeat_timers_ready;
extern s32 menu_repeat_timers[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024C868, 4");
extern s32 D_001D865C_sda;
extern s32 D_001D8660_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001D8660_sda, 4");
extern s32 D_001D8658_sda;
extern s32 D_001D8580_sda;
typedef struct { u8 pad[0x1C0]; s32 held; s32 pressed; } MenuRepeatPad;
typedef struct { u8 pad[0x2534]; MenuRepeatPad *pad_; } MenuRepeatHero;

/* Returns the buttons pressed this frame on the current context's controller, with auto-repeat:
   while the same buttons stay held, those in the repeat mask are reported again after a first
   delay and then every repeat period. */
s32 func_L39_005EBDA0(void) {
    s32 context;
    MenuRepeatHero *ratchet;
    s32 held, pressed;
    if (menu_repeat_timers_ready == 0) {
        menu_repeat_timers_ready = 1;
        *(MenuRepeatTimers *)menu_repeat_timers = (MenuRepeatTimers){ { D_001D865C_sda, D_001D865C_sda, D_001D865C_sda, D_001D865C_sda } };
    }
    context = gui_context_index();
    ratchet = (MenuRepeatHero *)hero_local_get(context);
    held = ratchet->pad_->held;
    pressed = ratchet->pad_->pressed;
    if (held != 0 && held == D_001D8660_sda[context]) {
        if (--menu_repeat_timers[context] == 0 || menu_repeat_timers[context] == 0xFF) {
            menu_repeat_timers[context] = D_001D8658_sda;
            pressed = ratchet->pad_->held & D_001D8580_sda;
        }
    } else {
        menu_repeat_timers[context] = D_001D865C_sda;
    }
    D_001D8660_sda[context] = ratchet->pad_->held;
    return pressed;
}
/* localdecomp:end func_L39_005EBDA0 */
