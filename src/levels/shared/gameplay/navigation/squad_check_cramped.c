#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* declared by functions of L39_00557E48.c, which this file was cut from */
extern f32 angle_add(f32, f32);

/* localdecomp:start func_L39_00559740 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ f32 v[4];
} __attribute__((aligned(16))) V4_00559740;
typedef struct {
    s32 unk_00;
    s32 unk_04;
    u8 *g;
    s32 unk_0C;
    u8 *mobys[28];
    V4_00559740 pos80;
    u8 unk_90[0xB0];
    s32 unk_140;
} CrampedCheckVars;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern int segment_clear_of_walls_mp(void *a, void *b, V4_00559740 *out);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x2524];
    /* 0x2524 */ u8 *unk_2524;
} CrampedCheckVarsG;

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ f32 angle;
} CrampedCheckVarsGUnk2524;


/* Tests whether the squad is hemmed in: probes four directions 2 units from the anchor and
   stores the result at pvars +0x140 (1 blocked, 0 open). Once blocked it only clears when the
   four probes around the last member are open too. Returns the flag. */
s32 squad_check_cramped(struct Moby *controller) {
    CrampedCheckVars *squad = controller->pvar;
    V4_00559740 centre;
    V4_00559740 probe;
    s32 i;
    f32 angle;

    centre = squad->pos80;
    angle = ((CrampedCheckVarsGUnk2524 *)((CrampedCheckVarsG *)squad->g)->unk_2524)->angle;
    for (i = 0; i < 4; i++) {
        angle = angle_add(angle, DEG_TO_RAD(90.0f));
        probe.v[0] = fast_cos(angle) * 2.0f;
        probe.v[1] = fast_sin(angle) * 2.0f;
        probe.v[2] = 0.0f;
        vec_add_ab(&probe, &probe, &centre);
        if (segment_clear_of_walls_mp(&centre, &probe, 0) == 0) {
            squad->unk_140 = 1;
            return 1;
        }
    }
    if (squad->unk_140 != 1) {
        squad->unk_140 = 0;
        return 0;
    }
    if (squad->unk_00 == 0) {
        squad->unk_140 = 0;
        return 0;
    }
    centre = *(V4_00559740 *)&((struct Moby *)squad->mobys[squad->unk_00 - 1])->position;
    angle = ((CrampedCheckVarsGUnk2524 *)((CrampedCheckVarsG *)squad->g)->unk_2524)->angle;
    for (i = 0; i < 4; i++) {
        angle = angle_add(angle, DEG_TO_RAD(90.0f));
        probe.v[0] = fast_cos(angle) * 2.0f;
        probe.v[1] = fast_sin(angle) * 2.0f;
        probe.v[2] = 0.0f;
        vec_add_ab(&probe, &probe, &centre);
        if (segment_clear_of_walls_mp(&centre, &probe, 0) == 0) {
            squad->unk_140 = 1;
            return 1;
        }
    }
    squad->unk_140 = 0;
    return 0;
}
/* localdecomp:end func_L39_00559740 */
