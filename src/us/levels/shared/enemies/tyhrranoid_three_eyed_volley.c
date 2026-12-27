#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/shared_enemies_records.h"
#include "common.h"
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 rand_int_us(s32, s32);
extern u8 *shape_group_table_marcadia_us;
extern void alert_group_e81e0(s32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 moby_state_entered();


/* localdecomp:start func_L04_00364350 */
extern void tyhrranoid_three_eyed_volley_fire_us(struct TyhrranoidThreeEyedRecord *, struct TyhrranoidThreeEyedVars *, s32, s32);
extern s32 rand_below_us(s32);
__asm__(".extern D_L04_001DD728, 4");
extern f32 tyhrranoid_three_eyed_volley_shot_frames_us[] __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ s16 unk_32;
} TyhrranoidThreeEyedVolleyRow;


/* Fires a volley of up to four shots, one as each animation frame in a table is reached. When the
   animation ends, picks the next state and returns 2. */
s32 tyhrranoid_three_eyed_volley_us(struct TyhrranoidThreeEyedRecord *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    s32 i;
    TyhrranoidThreeEyedVolleyRow *row;
    if (moby_state_entered(a0) != 0) {
        if (a0->cur_seq != 6) {
            moby_anim_blend_us(a0, 6, 0, (rand_int_us(4, 10)));
        }
        pv->shot = -1;
        do { } while (0); /* an empty (compiled-out) macro */
    }
    for (i = pv->shot; i < 4; i++) {
        if (anim_frame_reached_us(a0, tyhrranoid_three_eyed_volley_shot_frames_us[i]) != 0 && a0->prev_seq == 6) {
            pv->shot = i;
            tyhrranoid_three_eyed_volley_fire_us(a0, pv, i, 4);
        }
    }
    if (a0->anim_flags & 2) {
        if (a0->group != 0xFF) {
            alert_group_e81e0(a0->group, 0);
        }
        if (pv->area_index_38C != -1 && (row = shape_group_table_marcadia_us + pv->area_index_38C * 0x30, row->unk_32 != 0)) {
            moby_set_state(a0, 10, -1);
        }
        if (a0->behavior == 4) {
            moby_set_state(a0, 10, -1);
        }
        if (rand_below_us(3) != 0 || pv->area_index_38C == -1) {
            moby_set_state(a0, 0x11, -1);
        }
        return 2;
    }
    return 0;
}
/* localdecomp:end func_L04_00364350 */
