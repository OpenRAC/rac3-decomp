#include "common.h"
#include "names/levels/level_24.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/* localdecomp:start func_L24_003A75F0 */
/* Initialises the controllable exhibit: scale at three quarters of its class's, health 100 and
   the starting settings in its pvars. */
void exhibit_fighter_init(struct Moby *moby, struct ExhibitFighterVars *pvars) {
    moby->mode_flags |= 0x8000;
    moby->scale = moby->pclass->scale * 0.75f;
    pvars->damage.health = 100.0f;
    pvars->damage.max_health = 100;
    pvars->reaction.state = 4;
    pvars->reaction.behavior = 5;
    pvars->reaction.light_hit_share = 0.01f;
    pvars->reaction.heavy_hit_share = 0.5f;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.repel = 0.15f;
    pvars->reaction.no_flinch = 1;
    pvars->reaction.light_hit_key = 0;
    pvars->reaction.heavy_hit_key = 0;
    pvars->reaction.death_key = 0;
    pvars->reaction.finish_frame = 0xFF;
    pvars->reaction.light_hit_sequence = 0xB;
    pvars->reaction.heavy_hit_sequence = 0xB;
    pvars->reaction.death_sequence = 1;
    pvars->power_level = 0;
    pvars->power_frames = 0;
    pvars->damage.hit_sound = 0;
    pvars->reaction.launched_death_sequence = 1;
    pvars->unk_98C = 0.75f;
}
/* localdecomp:end func_L24_003A75F0 */
