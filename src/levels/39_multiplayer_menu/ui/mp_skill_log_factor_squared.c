#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_skill_log_factor_squared.h"

/* declared by functions of L39_006DC228.c, which this file was cut from */
extern u8 mp_network_state[];
extern void *mp_lobby_context;
extern void mp_ladder_read_stats(s32, s32, s32, s32 *);
extern void mp_ladder_write_stats(s32, s32, s32 *);
typedef struct {
    s32 ids[8];
    f32 a[8];
    f32 b[8];
    char pad[0x8C - 0x60];
    s32 count;
    char pad2[0xA4 - 0x90];
} S_006E0150_Ent;
typedef struct {
    char pad[0x100];
    s32 active[8];
    char pad2[0x2E8 - 0x120];
    S_006E0150_Ent ent[8];
} MpSkillMatchResult;
extern MpSkillMatchResult mp_results_block;

/* localdecomp:start func_L39_006E0CF0 */
f32 mp_skill_log_factor();

/* mp_skill_log_factor_squared: Return the square of the rating scale factor used by the
 * deviation and variance calculations. */
f32 mp_skill_log_factor_squared(void) {
    f32 factor;

    factor = mp_skill_log_factor();
    return factor * factor;
}
/* localdecomp:end func_L39_006E0CF0 */
