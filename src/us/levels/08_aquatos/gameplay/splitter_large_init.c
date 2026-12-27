#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

extern s32 splitter_large_init_us(void *);

/* localdecomp:start func_L08_0039A7F0 */
#include "vu0.h"
extern s32 level_current_us;
extern f32 rand_angle_us(void);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_sounds_stop(void *, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);

/* Initializes the large splitting enemy's pvars. It starts hidden when it waits for another moby,
   or sunk into the ground when flagged to emerge (pvars +0x314). Always returns 0. */
s32 splitter_large_init_us(void *arg) {
    struct Moby *m = arg;
    SplitterLargeUpkeepSplitterLargeVars *p = m->pvar;
    f32 h;
    f32 z;

    p->position = m->position;
    p->angle = rand_angle_us();
    p->unk_170 = 8;
    p->unk_1A8 = 3;
    p->unk_19C = 0.15f;
    p->unk_190 = 0.5f;
    p->unk_1DB = 0xFF;
    p->unk_194 = 0.5f;
    p->unk_1D7 = 1;
    p->unk_1D8 = 0;
    p->unk_1D9 = 0;
    p->unk_1DA = 0;
    p->unk_210 = 1.0f;
    p->unk_70 = 0.5f;
    p->unk_74 = 0.25f;
    p->unk_78 = 1.0f;
    p->unk_7C = 1.25f;
    p->unk_80 = 1.6580628f;
    p->unk_A0 = 0.34906584f;
    p->unk_9C = 0.0027222223579883575f;
    walker_set_params(m, 0.004444444552063942f, 0.06666667014360428f, 0.0069813174195587635f, 0.20943953096866608f);
    p->unk_58 = 0x14;
    p->unk_5A = 0xE;
    if (p->unk_34 == 0) {
        p->unk_34 = 1;
        p->unk_30 = 1.0f;
    }
    p->unk_40 = 1.0f;
    p->unk_39 = 1;
    p->unk_3E = 1;
    p->unk_3F = 0;
    moby_set_state(m, 1, 0);
    if (m->cur_seq != 3) moby_anim_blend_us(m, 3, 0, 0);
    if ((p->unk_300 != -1 || p->unk_308 != -1) && level_current_us != 8) {
        moby_set_state(m, 9, 4);
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
    }
    if (p->unk_314 != 0) {
        h = raycast_down_height_us(&m->position, 0, 0, 0.5f);
        z = m->position.z;
        if (z - h > 3.0f) h = z;
        m->position.z = h - 1.0f;
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
    }
    return 0;
}
/* localdecomp:end func_L08_0039A7F0 */
