#include "common.h"
#include "names/levels/data_12.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/shield_list_build.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} Class19E1Interface;

/* localdecomp:start func_L12_003E6790 */
typedef struct ShieldListPvars {
    u8 pad00[0x62];
    u8 b62;
    u8 pad63;
    void *w64;
} ShieldListPvars;

typedef struct ShieldListMoby {
    u8 pad00[0x68];
    ShieldListPvars *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 id;
    u8 padAC[0x100 - 0xAC];
} ShieldListMoby;

extern ShieldListMoby *moby_array;
__asm__(".extern D_L12_001DFD1C, 16");
extern ShieldListMoby *moby_array_end;
__asm__(".extern D_L12_001DFD20, 16");
extern void *shield_list_head;

/* Rebuilds the linked list of shields (class 0x1E6F) that have the flag at pvars +0x62 set,
   linked through pvars +0x64. */
void shield_list_build(void) {
    ShieldListMoby *moby;

    shield_list_head = 0;
    for (moby = moby_array; moby < moby_array_end; moby++) {
        if (moby->id == 0x1E6F) {
            ShieldListPvars *pvars = moby->vars;
            if (pvars->b62 != 0) {
                pvars->w64 = shield_list_head;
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
    u8 *moby = shield_list_head_003E67F0;
    u8 *pvars;

    while (moby != 0) {
        pvars = *(u8 **)(moby + 0x68);
        if ((u8)(moby[0x20] - 2) < 3 && pvars[0x60] != 0) {
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            *(s32 *)(moby + 0x9C) = 1;
        }
        moby = *(u8 **)(pvars + 0x64);
    }
}
/* localdecomp:end func_L12_003E67F0 */

/* localdecomp:start func_L12_003E6840 */
extern void *shield_list_head;

/* Turns off collision again for the solid shields in the list. */
void shield_list_coll_off(void) {
    void *pvars;
    void *moby;

    moby = shield_list_head;
    if (moby != 0) {
        do {
            pvars = *(void **)((u8 *)moby + 0x68);
            if ((*(u8 *)((u8 *)pvars + 0x60)) != 0) {
                *(s32 *)((u8 *)moby + 0x98) = 0;
            }
            moby = *(void **)((u8 *)pvars + 0x64);
        } while (moby != 0);
    }
}
/* localdecomp:end func_L12_003E6840 */

/* localdecomp:start func_L12_003E6870 */
/* Copies a shield's settings from the pvars of source into those of moby: the three scales (-1
   means 1), the ring count if non-zero, and the on and off switch mobys. */
void shield_copy_settings(void *moby, void *source) {
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    s32 ring_count;
    void *pvars;
    void *settings;

    settings = *(void **)((u8 *)source + 0x68);
    scale_x = *(f32 *)((u8 *)settings + 4);
    pvars = *(void **)((u8 *)moby + 0x68);
    if (scale_x != -1.0f) {
        *(f32 *)((u8 *)pvars + 0x40) = scale_x;
    } else {
        *(f32 *)((u8 *)pvars + 0x40) = 1.0f;
    }
    scale_y = *(f32 *)((u8 *)settings + 0xC);
    if (scale_y != -1.0f) {
        *(f32 *)((u8 *)pvars + 0x44) = scale_y;
    } else {
        *(f32 *)((u8 *)pvars + 0x44) = 1.0f;
    }
    scale_z = *(f32 *)((u8 *)settings + 0x60);
    if (scale_z != -1.0f) {
        *(f32 *)((u8 *)pvars + 0x48) = scale_z;
    } else {
        *(f32 *)((u8 *)pvars + 0x48) = 1.0f;
    }
    ring_count = *(s32 *)((u8 *)settings + 0x1C);
    if (ring_count != 0) {
        *(s32 *)((u8 *)pvars + 0x50) = ring_count;
    }
    *(s32 *)((u8 *)pvars + 0x54) = (s32) (*(s32 *)((u8 *)settings + 0x28));
    *(s32 *)((u8 *)pvars + 0x58) = (s32) (*(s32 *)((u8 *)settings + 0x70));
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
