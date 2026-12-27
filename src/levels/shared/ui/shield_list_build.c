#include "common.h"
#include "names/levels/data_12.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/shield_list_build.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"
#include "structs/shared_ui_records.h"


/* localdecomp:start func_L12_003E6790 */
typedef struct ShieldListPvars {
    u8 pad00[0x62];
    u8 unk_62;
    u8 pad63;
    void *unk_64;
} ShieldListPvars;


extern struct Moby *moby_array;
__asm__(".extern D_L12_001DFD1C, 16");
extern struct Moby *moby_array_end;
__asm__(".extern D_L12_001DFD20, 16");
extern void *shield_list_head;

/* Rebuilds the linked list of shields (class 0x1E6F) that have the flag at pvars +0x62 set,
   linked through pvars +0x64. */
void shield_list_build(void) {
    struct Moby *moby;

    shield_list_head = 0;
    for (moby = moby_array; moby < moby_array_end; moby++) {
        if (moby->oclass == 0x1E6F) {
            ShieldListPvars *pvars = moby->pvar;
            if (pvars->unk_62 != 0) {
                pvars->unk_64 = shield_list_head;
                shield_list_head = moby;
            }
        }
    }
}
/* localdecomp:end func_L12_003E6790 */

/* localdecomp:start func_L12_003E67F0 */
extern u8 *shield_list_head_003E67F0;

/* Turns on collision for every solid shield in the list that is in states 2 to 4. */
void shield_list_coll_on(void) {
    struct Moby *moby = shield_list_head_003E67F0;
    struct ShieldListCollVars *pvars;

    while (moby != 0) {
        pvars = moby->pvar;
        if ((u8)(moby->state - 2) < 3 && pvars->unk_60 != 0) {
            moby->collision = moby->pclass->collision;
            moby->ray_coll = 1;
        }
        moby = &pvars->unk_64->bsphere;
    }
}
/* localdecomp:end func_L12_003E67F0 */

/* localdecomp:start func_L12_003E6840 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ void *settings;
} ShieldListBuildSource;


/* Turns off collision again for the solid shields in the list. */
void shield_list_coll_off(void) {
    struct ShieldListCollVars *pvars;
    struct Moby *moby;

    moby = shield_list_head;
    if (moby != 0) {
        do {
            pvars = moby->pvar;
            if ((pvars->unk_60) != 0) {
                moby->collision = 0;
            }
            moby = (void *)&pvars->unk_64->bsphere;
        } while (moby != 0);
    }
}
/* localdecomp:end func_L12_003E6840 */

/* localdecomp:start func_L12_003E6870 */
/* Copies a shield's settings from the pvars of source into those of moby: the three scales (-1
   means 1), the ring count if non-zero, and the on and off switch mobys. */
void shield_copy_settings(struct Moby *moby, ShieldListBuildSource *source) {
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    s32 ring_count;
    struct ShieldCopySettingsVars *pvars;
    struct ShieldCopySettingsRecord *settings;

    settings = source->settings;
    scale_x = settings->scale_x;
    pvars = moby->pvar;
    if (scale_x != -1.0f) {
        pvars->scale_x = scale_x;
    } else {
        pvars->scale_x = 1.0f;
    }
    scale_y = settings->scale_y;
    if (scale_y != -1.0f) {
        pvars->scale_y = scale_y;
    } else {
        pvars->scale_y = 1.0f;
    }
    scale_z = settings->scale_z;
    if (scale_z != -1.0f) {
        pvars->scale_z = scale_z;
    } else {
        pvars->scale_z = 1.0f;
    }
    ring_count = settings->ring_count;
    if (ring_count != 0) {
        pvars->ring_count = ring_count;
    }
    pvars->unk_54 = (s32) (settings->unk_28);
    pvars->unk_58 = (s32) (settings->unk_70);
}
/* localdecomp:end func_L12_003E6870 */

/* localdecomp:start func_L12_003E6938 */
extern void shield_l12_remove(u8 *m, s32 b);
extern void shield_remove_without_second_handler(void *p);
extern void shield_remove_without_second_handler(void *);

 
/* Removes the moby through `shield_l12_remove` without running the second handler. */
void shield_remove_without_second_handler(void *moby) {
    ((void (*)(void *, s32))shield_l12_remove)(moby, 0);
}
/* localdecomp:end func_L12_003E6938 */
