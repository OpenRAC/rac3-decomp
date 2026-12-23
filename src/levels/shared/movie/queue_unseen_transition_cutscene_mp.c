#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0060C090 */
__asm__(".extern D_L39_00243E90, 16");
extern u32 mp_seen_movies[];
extern u32 pending_cutscene_id_mp;
extern s32 func_L01_003F08C0(void);
extern s32 sphere_gravity_mode(void);

/* Queues cutscene (probably) c for a level change if the from and to levels match (-1 matches
   any) and its seen bit is still clear. Returns 1 when it was queued. */
s32 queue_unseen_transition_cutscene_mp(s32 from_level, s32 to_level, u32 cutscene) {
    s32 any = -1;
    u32 word;
    if (from_level != any && func_L01_003F08C0() != from_level) {
        return 0;
    }
    if (to_level != any && sphere_gravity_mode() != to_level) {
        return 0;
    }
    word = cutscene >> 2;
    if (mp_seen_movies[word] & (1 << (cutscene & 0x1F))) {
        return 0;
    }
    pending_cutscene_id_mp = cutscene;
    return 1;
}
/* localdecomp:end func_L39_0060C090 */
