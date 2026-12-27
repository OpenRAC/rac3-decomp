#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `florana_enemy_post_update` in
 * src/levels/02_florana/enemies/florana_enemy_update.c. Constants changed from PAL to NTSC-U:
 * 0.0432 -> 0.03; 0.432 -> 0.3.
 */
extern s32 text_fit_scale_forward_us(void *);
extern s32 timer_tick_short_us(void *);
extern void florana_enemy_post_update_us(struct Moby *);

typedef struct {
    /* 0x000 */ u8 pad_00[0xB14];
    /* 0xB14 */ void *unk_B14;
} FloranaEnemyPostUpdateData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x98];
    /* 0x98 */ s32 collision;
} FloranaEnemyPostUpdateDataView;


void func_003C7C38(void *);

/* localdecomp:start func_L02_0034B878 */
s32 text_fit_scale_forward_us(void *);
s32 timer_tick_short_us(void *);
void joint_layer_drive(void *, void *, s32, f32, f32);
void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);
void func_003C7C38(void *);

/* Per-frame update of a moby: steps two counters in its vars, advances a u16 counter, drives three
 * joint layers, and clears and updates the linked child at vars+0xB14 when there is one. */
void florana_enemy_post_update_us(struct Moby *moby) {
    u8 *temp_s0 = moby->pvar;
    FloranaEnemyPostUpdateDataView *temp_v0;
    text_fit_scale_forward_us(temp_s0 + 0x2D0);
    timer_tick_short_us(temp_s0 + 0x2D4);
    if (moby->state_time < 0xFFFF) {
        moby->state_time = moby->state_time + 1;
    }
    joint_layer_drive(moby, temp_s0 + 0x970, 2, 0.0299999993f, 0.300000012f);
    joint_layer_drive(moby, temp_s0 + 0x8F0, 1, 0.0299999993f, 0.300000012f);
    joint_layer_target_scale_by_flag_us(moby, temp_s0 + 0x240, 2, 1, 2.5f);
    temp_v0 = ((FloranaEnemyPostUpdateData *)temp_s0)->unk_B14;
    if (temp_v0 != 0) {
        temp_v0->collision = 0;
        func_003C7C38(((FloranaEnemyPostUpdateData *)temp_s0)->unk_B14);
    }
}
/* localdecomp:end func_L02_0034B878 */
