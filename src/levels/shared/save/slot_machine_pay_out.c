#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L13_003C5838 */
typedef struct {
    u8 pad0[0x240];
    s32 prize;
    u8 pad244[0xC];
    s32 explode;
    u8 pad254[0xC];
    s32 jackpot_flash;
} SlotMachinePvars;
extern void random_vector_xy(void *, f32);
extern void moby_point_local(void *, void *, f32, f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void ammo_crate_pick(void *, void *);
extern u8 *ammo_pickup_spawn(void *, s32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void skill_point_award(s32);
extern void bolts_drop(void *, s32, s32, s32, s32, s32, f32);
extern u8 skill_point_slot_jackpot;
extern s32 slot_machine_jackpot_pending;

/* Pays out the slot machine's prize: 0 gives nothing, 1 a small shower of bolts, 2 the jackpot
   (25000 bolts and a skill point the first time, 1500 afterwards), 3 marks the machine to blow
   up and 4 drops ammo. */
void slot_machine_pay_out(u8 *moby) {
    SlotMachinePvars *pvars = *(SlotMachinePvars **)(moby + 0x68);
    vu0_v4 drop_pos;
    vu0_v4 up_offset;
    s32 ammo_class;
    u8 *pickup;

    random_vector_xy(&up_offset, 0.5f);
    moby_point_local(moby, &drop_pos, 0.0f, -1.5f, 1.0f);
    vec_add_ab(&drop_pos, &up_offset, &drop_pos);
    switch (pvars->prize) {
    case 0:
        moby_play_sound(3, 0, moby);
        break;
    case 1:
        moby_play_sound(2, 0, moby);
        bolts_drop(moby, 0x32, 0xFA, 3, -1, 0, 0.0f);
        break;
    case 4:
        moby_play_sound(2, 0, moby);
        ammo_crate_pick(moby, &ammo_class);
        pickup = ammo_pickup_spawn(&drop_pos, ammo_class, -1, 0);
        vec_scale(*(void **)(pickup + 0x68), *(void **)(pickup + 0x68), 0.35f);
        break;
    case 3:
        pvars->explode = 1;
        break;
    case 2:
        moby_play_sound(2, 0, moby);
        if (skill_point_slot_jackpot == 0) {
            skill_point_award(0x10);
            bolts_drop(moby, 0x61A8, 0x61A8, 3, -1, 0, 0.0f);
        } else {
            bolts_drop(moby, 0x5DC, 0x5DC, 3, -1, 0, 0.0f);
        }
        break;
    }
    pvars->jackpot_flash = pvars->prize == 2;
    slot_machine_jackpot_pending = 0;
}
/* localdecomp:end func_L13_003C5838 */
