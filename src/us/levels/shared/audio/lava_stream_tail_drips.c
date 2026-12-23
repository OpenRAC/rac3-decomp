#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00522A40 */
extern s32 func_0019D650(void);
extern void lava_stream_spawn_drip(char *, char *);
extern void particle_spawn_spark_us(char *, char *, s32, f32, f32);

/* Picks an entry from a ring of 35 entries in the moby's vars and, with random chance 1 in 7, calls
 * `lava_stream_spawn_drip` on it, and with 1 in 22 spawns a particle_spawn_spark spark at it. */
void lava_stream_tail_drips_us(char *object) {
    char *state = *(char **)(object + 0x68);
    s32 first = *(s32 *)(state + 0x38);
    s32 last = *(s32 *)(state + 0x34);
    s32 end;
    s32 index;
    s32 random;
    end = first + 2;
    index = end - last;
    if (index <= -1) {
        index += 0x23;
    }
    random = func_0019D650();
    if (random % 7 == 0) {
        lava_stream_spawn_drip(object, *(char **)(state + 0x5C) + (index << 6));
    }
    random = func_0019D650();
    if (random % 0x16 == 0) {
        char *entry = *(char **)(state + 0x5C) + (index << 6);
        particle_spawn_spark_us(entry, entry + 0x10, 0, -1.0f, 0.0f);
    }
}
/* localdecomp:end func_L39_00522A40 */
