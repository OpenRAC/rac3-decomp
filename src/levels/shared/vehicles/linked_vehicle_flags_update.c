#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L40_0041B090 */
#include "vu0.h"
__asm__(".extern D_L39_00241640, 4");
extern struct MpMatchSettings *mp_match_settings_ptr;
__asm__(".extern D_L40_0024845C, 4");
extern u8 *moby_array;
extern void tie_follow_moby_mp(void *, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern struct LinkedVehicleFlagsTargetVars *vehicle_find_by_moby(void *);
extern f32 vec3_dot(void *, void *);

/*
 * Update of a moby that picks one of up to three linked mobys (indices at pVar +0x0, +0x4, +0x8;
 * h0C selects 1..3, or 4 to take the first whose match-setting byte `mp_match_settings_ptr`
 * +0x188/189/18A is set) and sets flags in the target's var block +0x2F8: 0x400 when it sits
 * within 0.2 of its anchor or is in state 7, 8 or 10, and 0x100 or 0x200 from h0E (0 or 1). A
 * target in state 8 goes to 7.
 * @param moby the linking moby.
 */
void linked_vehicle_flags_update(struct Moby *moby) {
    s32 target_index = -1;
    struct LinkedVehicleFlagsVars *link_vars = moby->pvar;
    u8 st = moby->state;
    u8 *target;
    struct LinkedVehicleFlagsTargetVars *target_vars;
    u32 delta[4] __attribute__((aligned(16)));

    if (st == 0) {
        moby->update_dist = 0xFF;
        tie_follow_moby_mp(moby, link_vars->unk_10, -1);
        moby_set_state(moby, 1, -1);
    } else if (st == 1) {
        if (link_vars->state != 0) {
            switch (link_vars->state) {
            case 1:
                target_index = link_vars->target_index_0;
                break;
            case 2:
                target_index = link_vars->target_index_4;
                break;
            case 3:
                target_index = link_vars->target_index_8;
                break;
            case 4:
                if (link_vars->target_index_0 >= 0 && mp_match_settings_ptr->options.vehicles[0] != 0) {
                    target_index = link_vars->target_index_0;
                } else if (link_vars->target_index_4 >= 0 && mp_match_settings_ptr->options.vehicles[1] != 0) {
                    target_index = link_vars->target_index_4;
                } else if (link_vars->target_index_8 >= 0 && mp_match_settings_ptr->options.vehicles[2] != 0) {
                    target_index = link_vars->target_index_8;
                }
                break;
            }
            link_vars->state = 0;
        }
        tie_follow_moby_mp(moby, link_vars->unk_10, -1);
    }
    if (target_index >= 0) {
        target = moby_array + target_index * 256;
        target_vars = vehicle_find_by_moby(target);
        vec_sub_ba(delta, &target_vars->unk_290, target + 0x10);
        if (link_vars->unk_0E != -1) {
            if (vec3_dot(delta, delta) < 0.2f || target[0xBC] == 8 || target[0xBC] == 10 || target[0xBC] == 7) {
                target_vars->unk_2F8 |= 0x400;
            }
        }
        if (link_vars->unk_0E == 0) {
            target_vars->unk_2F8 = (target_vars->unk_2F8 & ~0x200) | 0x100;
        } else if (link_vars->unk_0E == 1) {
            target_vars->unk_2F8 = (target_vars->unk_2F8 & ~0x100) | 0x200;
        }
        if (target[0xBC] == 8) {
            target[0xBC] = 7;
            target_vars->unk_2F0 = 1;
        }
    }
}
/* localdecomp:end func_L40_0041B090 */
