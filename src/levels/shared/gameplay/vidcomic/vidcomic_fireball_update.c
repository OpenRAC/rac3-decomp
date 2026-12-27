#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_003468C8 */
__asm__(".extern D_L30_001E1188, 16");
extern u8 vidcomic_fireball_flight_emitter;
extern void vidcomic_fireball_trail_tick(struct Moby *);
extern int vidcomic_fireball_move(struct Moby *);
extern void moby_set_state(struct Moby *, int, int);
extern int vidcomic_point_in_view(u8 *, f32);
extern void draw_callback2_add(void *, void *);
extern void vidcomic_fireball_trail_draw();

/* Update of the vid-comic fireball. In flight (state 1) it ages its trail and moves, turning to
   state 2 on impact; while in view it emits particles and queues its trail to be drawn,
   otherwise it is removed. State 2 runs the explosion. */
void vidcomic_fireball_update(struct Moby *moby) {
    switch (moby->state) {
    case 1:
        vidcomic_fireball_trail_tick(moby);
        if (vidcomic_fireball_move(moby)) {
            moby_set_state(moby, 2, -1);
        }
        if (vidcomic_point_in_view(&moby->position, 3.0f) == 0) {
            moby_remove(moby);
            return;
        }
        {
            particle_emitter_update(&vidcomic_fireball_flight_emitter, moby);
            draw_callback2_add(vidcomic_fireball_trail_draw, moby);
        }
        break;
    case 2:
        vidcomic_fireball_explode(moby);
        break;
    }
}
/* localdecomp:end func_L30_003468C8 */
