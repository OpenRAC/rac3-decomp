#include "common.h"
#include "names/us/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

extern void arena_boss_set_state_us(void *, s32);

/* localdecomp:start func_L07_003B7360 */
extern u8 *D_L07_001DF500_003B7360;
extern void sound_stream_queue_add(s32, void *, s32, s32);

/* Leaps to the position of the cuboid whose index is at pvars +0x284; state 14 follows. After the
   first phase it also queues announcer line 15. */
void arena_boss_leap_to_cuboid_us(struct Moby *a0) {
    struct ArenaBossVars *s = a0->pvar;

    if (s->unk_296 == 1) {
        sound_stream_queue_add(0xF, a0, 0, 0x78);
    }
    s->unk_299 = 0;
    *(vu0_q *)&s->point = *(vu0_q *)(&D_L07_001DF500_003B7360[(s->unk_284 << 7) + 0x30]);
    s->flag = 2;
    s->next_state = 0xE;
    s->unk_290 = 0;
    arena_boss_set_state_us(a0, 10);
}
/* localdecomp:end func_L07_003B7360 */
