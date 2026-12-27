#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 reserved[0xE8];
    void (*callback)(void *);
} MpButtonWidget;

typedef struct {
    u8 reserved0[0x60];
    MpButtonWidget *state;
    u8 reserved64[0x210];
    s32 counter;
    u8 reserved278[0x14];
    s32 selection;
} Actor;

extern void mp_menu_apply_requests(Actor *);
extern void level_sound_play_now(s32, s32, s32);
extern void mp_net_pump_us(void);

/* localdecomp:start func_L39_00684748 */
/* Sets the actor's selection, then loops calling the current state's callback and `mp_net_pump_us`
 * until the actor's counter returns to its starting value, bracketed by `level_sound_play_now` calls
 * with 21 and 20. */
void mp_menu_run_overlay_us(Actor *actor, s32 selection) {
    s32 previous;
    previous = actor->counter;
    actor->selection = selection;
    mp_menu_apply_requests(actor);
    level_sound_play_now(21, 0, 0);
    do {
        mp_net_pump_us();
        actor->state->callback(actor);
        mp_menu_apply_requests(actor);
    } while (actor->counter != previous);
    level_sound_play_now(20, 0, 0);
}
/* localdecomp:end func_L39_00684748 */
