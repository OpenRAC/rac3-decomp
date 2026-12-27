#include "common.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_audio.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00522A40 */
extern s32 mp_rand_us(void);
extern void lava_stream_spawn_drip(struct Moby *, char *);
extern void particle_spawn_spark_us(char *, char *, s32, f32, f32);

/* Picks an entry from a ring of 35 entries in the moby's vars and, with random chance 1 in 7, calls
 * `lava_stream_spawn_drip` on it, and with 1 in 22 spawns a particle_spawn_spark spark at it. */
void lava_stream_tail_drips_us(struct Moby *object) {
    struct LavaStreamVars *state = object->pvar;
    s32 first = state->index;
    s32 last = state->count;
    s32 end;
    s32 index;
    s32 random;
    end = first + 2;
    index = end - last;
    if (index <= -1) {
        index += 0x23;
    }
    random = mp_rand_us();
    if (random % 7 == 0) {
        lava_stream_spawn_drip(object, (s8 *)state->shots + (index << 6));
    }
    random = mp_rand_us();
    if (random % 0x16 == 0) {
        char *entry = (s8 *)state->shots + (index << 6);
        particle_spawn_spark_us(entry, entry + 0x10, 0, -1.0f, 0.0f);
    }
}
/* localdecomp:end func_L39_00522A40 */
