#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/enemies/mecha_tyhrranoid_hide.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"

typedef void (*fn_3A2780)(u8 *);

/* localdecomp:start func_L01_003A4708 */
/* Returns the constant 0.7. */
float mecha_tyhrranoid_class_value_get(void)
{
    return 0.7f;
}
/* localdecomp:end func_L01_003A4708 */

/* localdecomp:start func_L01_003A4720 */
extern void mecha_tyhrranoid_remove(u8 *a0, s32 a1);
extern void mecha_tyhrranoid_remove_quiet(void *p);
extern void mecha_tyhrranoid_remove_quiet(void *);

 
/* Ends a Mecha-Tyhrranoid's life through `mecha_tyhrranoid_remove`, without calling the second interface
   entry. */
void mecha_tyhrranoid_remove_quiet(void *moby) {
    ((void (*)(void *, s32))mecha_tyhrranoid_remove)(moby, 0);
}
/* localdecomp:end func_L01_003A4720 */

/* localdecomp:start func_L01_003A4740 */
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);

/* Returns a Mecha-Tyhrranoid to its spawn position and yaw at full size, restores its collision
   and drawing flags and puts it in state 7. */
void mecha_tyhrranoid_respawn(struct Moby *moby) {
    struct MechaTyhrranoidRespawnVars *pvars = moby->pvar;
    struct MobyClass *class_data;
    pvars->unk_5E = 0;
    pvars->unk_60 = 0;
    pvars->unk_5F = 0;
    qzero(&moby->rotation);
    class_data = moby->pclass;
    moby->scale = class_data->scale;
    moby->position = pvars->unk_380;
    moby->rotation.z = pvars->unk_420;
    moby->mode_flags &= 0xFFBE;
    moby->mode_flags |= class_data->mode_flags & 0x1000;
    moby->collision = class_data->collision;
    moby->mode_flags &= 0xFFFD;
    moby_set_state(moby, 7, 2);
    if (moby->cur_seq != 8) {
        moby_anim_blend(moby, 8, 0, 0);
    }
    if (pvars->unk_2EC != -1) {
        moby_set_state(moby, 9, -1);
    }
}
/* localdecomp:end func_L01_003A4740 */

/* localdecomp:start func_L01_003A4810 */
typedef struct {
    f32 unk_00;
    s16 unk_04;
    u8 pad6[0x1];
    u8 unk_07;
    u8 unk_08;
    u8 unk_09;
    u8 pad_a[0x2E];
    s16 unk_38;
} S_003A4810;

extern S_003A4810 *moby_damage_record(struct Moby *);
extern S_003A4810 *moby_reaction_vars(struct Moby *);
extern s32 enemy_find_target(struct Moby *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
extern void moby_sounds_stop(struct Moby *, s32);
extern s32 sound_slot_active_for_moby(struct Moby *, s32);
extern void sound_stop(s32);

/* Puts a Mecha-Tyhrranoid into hiding: hides it, turns its collision off, stops its sounds and
   sets state 0x10. */
void mecha_tyhrranoid_hide(struct Moby *moby) {
    S_003A4810 *p;
    S_003A4810 *q;
    s32 i = 0;
    moby->unk_7F = 0;
    p = moby_damage_record(moby);
    p->unk_00 = p->unk_04;
    q = moby_reaction_vars(moby);
    q->unk_38 = 0;
    q->unk_07 = 0;
    q->unk_09 = 0;
    q->unk_08 = 0;
    enemy_find_target(moby, -1, 0, 0, 0, 0, 3, 0, 0.0f, 0.0f, 1.0f, 0, 0);
    moby->collision = 0;
    moby->hit = 0xFF;
    moby->mode_flags = (moby->mode_flags | 0x43) & 0xEFFF;
    moby_sounds_stop(moby, 1);
    for (; i < 0x34; i++) {
        if (sound_slot_active_for_moby(moby, i) != 0) {
            sound_stop(i);
        }
    }
    moby_set_state(moby, 0x10, 6);
}
/* localdecomp:end func_L01_003A4810 */

/* localdecomp:start func_L01_003A4910 */
/* Returns 1 when the moby is in state 0x10 (hidden) with sub-state 6, else 0. */
long mecha_tyhrranoid_is_hidden(struct Moby *moby) {
    long result = 0;

    if (moby->behavior == 6) {
        int hidden = moby->state == 0x10;
        result = hidden;
    }
    return result;
}
/* localdecomp:end func_L01_003A4910 */
