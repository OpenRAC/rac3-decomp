#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"

/*
 * NTSC-U version of `mission_voice_queue_add` in
 * src/levels/shared/gameplay/mission_controller_update.c: times scaled by 60, not 50.
 */
/* localdecomp:start func_L01_00326B38 */
extern StreamState sound_stream_state_us;
extern s32 level_current_us;
extern u8 progress_flags_us[];
extern u8 *moby_array_base_veldin_us;
extern s32 mission_controller_get(void);
extern s32 enemy_spawner_counts_for_win(struct Moby *);
extern f32 enemy_spawner_kill_progress(struct Moby *, s32, s32, s32, s32);
extern s32 enemy_spawner_is_mark_objective(struct Moby *);
extern s32 enemy_spawner_all_marked(struct Moby *, s32);

/* Trigger that queues up to four delayed lines on the controller, skipping those whose progress
   flag is set or whose watched moby is finished. Delays are in seconds, at 60 frames each. */
void mission_voice_queue_add_us(struct Moby *obj)
{
    struct Moby *owner = (struct Moby *)mission_controller_get();
    MissionVoiceTriggerVars *in = obj->pvar;
    MissionVoiceQueue *save = owner->pvar;
    s32 i, j;
    StreamState *camera;
    struct Moby *moby;
    if (in->reset) {
        for (j = 15; j >= 0; j--) save->arr144[j] = -1;
        save->w132 = -1;
        save->w140 = 0;
        save->w136 = 0;
        camera = &sound_stream_state_us;
        if ((u32)(*(u16 *)&camera->channels[1].state - 6) >= 2) camera->channels[1].state = 5;
        if ((u32)(*(u16 *)&camera->channels[2].state - 6) >= 2) camera->channels[2].state = 5;
    }
    for (i = 0; i < 4; i++) {
        if (in->ids[i] == -1) continue;
        if (in->flags[i] != -1 && (progress_flags_us[in->flags[i] + (level_current_us << 4)] & 0x80)) continue;
        if (in->mobys[i] != -1) {
            moby = moby_array_base_veldin_us + (in->mobys[i] << 8);
            if (moby->oclass == 0x19E5) {
                if (enemy_spawner_counts_for_win(moby)) {
                    if (enemy_spawner_kill_progress(moby, 0, 0, 0, 0) == 1.0f) continue;
                } else if (enemy_spawner_is_mark_objective(moby)) {
                    if (enemy_spawner_all_marked(moby, 0)) continue;
                }
            } else if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) continue;
        }
        for (j = 0; j < 16; j++) {
            if (save->arr144[j] == -1) {
                save->arr144[j] = in->ids[i];
                save->arr208[j] = in->times[i] * 60;
                break;
            }
        }
        save->w136 = 1;
    }
}
/* localdecomp:end func_L01_00326B38 */
