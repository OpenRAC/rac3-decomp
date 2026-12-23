#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l19_001df800.h"
#include "vu0.h"

typedef struct { u8 pad[0x30]; vu0_v4 v; u8 pad2[0x40]; } SliderCuboid;
typedef struct {
    u8 pad0[0x70];
    vu0_v4 home;
    vu0_v4 away;
    s32 start_on;
    s32 move_ticks;
    s32 wanted;
    s32 sound_slot;
    s32 progress;
    s32 away_cuboid;
} TriggeredSliderVars;

/* localdecomp:start func_L19_0033ECB8 */
__asm__(".extern D_L19_001DD204, 4");
extern f32 triggered_slider_ground_offset;
extern SliderCuboid *cuboids;
extern u8 sound_slots_base[];
extern s32 moby_is_triggered(u8 *);
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, u8 *);
extern void sound_stop(s32);
extern void vec_scale(void *, void *, f32);
extern s32 timer_tick(void *);
extern void moby_record_motion(u8 *, void *, void *, void *);

/* Update of a moby that slides between its placed position and a second one (a cuboid's, or a
   point below derived from the ground height) as it is triggered, over a set number of seconds,
   with a looping sound while moving and a motion record for whatever rides it. */
void triggered_slider_update(u8 *moby) {
    TriggeredSliderVars *pvars = *(TriggeredSliderVars **)(moby + 0x68);
    u8 *position = moby + 0x10;
    vu0_v4 old_position;
    vu0_v4 delta;
    f32 fraction;

    old_position = *(vu0_v4 *)(moby + 0x10);
    if (moby[0x21] != 0xFF)
        pvars->wanted = moby_is_triggered(moby);
    switch (moby[0x20]) {
    case 0:
        pvars->sound_slot = -1;
        pvars->home = *(vu0_v4 *)(moby + 0x10);
        pvars->away = *(vu0_v4 *)(moby + 0x10);
        if (pvars->away_cuboid != -1)
            pvars->away = cuboids[pvars->away_cuboid].v;
        else
            pvars->away.z = raycast_down_height_front(position, 0, 0, 0.5f)
                + triggered_slider_ground_offset * *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        pvars->move_ticks = (f32)pvars->move_ticks * 50.0f;
        pvars->wanted = pvars->start_on;
        if (pvars->wanted != 0) {
            *(vu0_v4 *)(moby + 0x10) = pvars->home;
            pvars->progress = pvars->move_ticks;
        } else {
            *(vu0_v4 *)(moby + 0x10) = pvars->away;
            pvars->progress = 0;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (pvars->wanted != 0 && pvars->progress < pvars->move_ticks)
            moby_set_state(moby, 2, -1);
        else if (pvars->wanted == 0 && pvars->progress > 0)
            moby_set_state(moby, 3, -1);
        break;
    case 2: {
        s32 slot_index;
        s32 n;
        u8 *slot;

        if (pvars->sound_slot == -1 || (slot = sound_slots_base + (pvars->sound_slot << 7), *(u8 **)(slot + 0xDC) != moby) || slot[0xD0] == 0)
            pvars->sound_slot = moby_play_sound(0, 4, moby);
        n = pvars->progress + 1;
        pvars->progress = n;
        fraction = (f32)n / (f32)pvars->move_ticks;
        vec_sub_ab(&delta, &pvars->home, &pvars->away);
        vec_scale(&delta, &delta, fraction);
        vec_add_ba(moby + 0x10, &delta, &pvars->away);
        if (pvars->wanted == 0) {
            slot_index = pvars->sound_slot;
            if (slot_index != -1 && (slot = sound_slots_base + (slot_index << 7), *(u8 **)(slot + 0xDC) == moby) && slot[0xD0] != 0)
                sound_stop(slot_index);
            pvars->sound_slot = -1;
            moby_set_state(moby, 3, -1);
        } else if (pvars->progress > pvars->move_ticks) {
            pvars->progress = pvars->move_ticks;
            slot_index = pvars->sound_slot;
            if (slot_index != -1 && (slot = sound_slots_base + (slot_index << 7), *(u8 **)(slot + 0xDC) == moby) && slot[0xD0] != 0)
                sound_stop(slot_index);
            pvars->sound_slot = -1;
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    case 3: {
        s32 slot_index;
        u8 *slot;

        if (*(u16 *)(moby + 0x96) >= 0x33) {
            if (pvars->sound_slot == -1 || (slot = sound_slots_base + (pvars->sound_slot << 7), *(u8 **)(slot + 0xDC) != moby) || slot[0xD0] == 0)
                pvars->sound_slot = moby_play_sound(0, 4, moby);
            timer_tick(&pvars->progress);
            fraction = (f32)pvars->progress / (f32)pvars->move_ticks;
            vec_sub_ab(&delta, &pvars->home, &pvars->away);
            vec_scale(&delta, &delta, fraction);
            vec_add_ba(moby + 0x10, &delta, &pvars->away);
        }
        if (pvars->wanted != 0) {
            moby_set_state(moby, 2, -1);
        } else if (pvars->progress <= 0) {
            pvars->progress = 0;
            slot_index = pvars->sound_slot;
            if (slot_index != -1 && (slot = sound_slots_base + (slot_index << 7), *(u8 **)(slot + 0xDC) == moby) && slot[0xD0] != 0)
                sound_stop(slot_index);
            pvars->sound_slot = -1;
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    }
    if (*(u16 *)(moby + 0x96) < 0xFFFF)
        *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
    vec_sub_ba(&delta, moby + 0x10, &old_position);
    moby_record_motion((u8 *)pvars + 0x30, &delta, moby + 0xF0, moby + 0xF0);
}
/* localdecomp:end func_L19_0033ECB8 */
