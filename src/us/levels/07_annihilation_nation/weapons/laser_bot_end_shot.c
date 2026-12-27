#include "common.h"
#include "names/us/levels/level_07.h"

typedef struct {
    u8 reserved[0x4D4];
    s16 state;
    u8 reserved4D6;
    u8 active;
} Child;

typedef struct {
    u8 reserved[0x68];
    Child *child;
} Actor;

extern void arena_enemy_queue_leave(Actor *);
extern void laser_bot_set_state_us(Actor *, s32);
extern void laser_bot_approach(Actor *);

/* localdecomp:start func_L07_003C7270 */
/* Calls `arena_enemy_queue_leave`, sets the child data's state to 45, then calls `laser_bot_set_state_us`(actor,
 * 22) if the child is active, else `laser_bot_approach`. */
void laser_bot_end_shot_us(Actor *actor) {
    Child *child = actor->child;
    arena_enemy_queue_leave(actor);
    child->state = 45;
    if (child->active != 0) {
        laser_bot_set_state_us(actor, 22);
    } else {
        laser_bot_approach(actor);
    }
}
/* localdecomp:end func_L07_003C7270 */
