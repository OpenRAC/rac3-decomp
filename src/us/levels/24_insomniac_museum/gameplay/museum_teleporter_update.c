#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/insomniac_museum_records.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `museum_teleporter_update`. Constants changed from PAL to NTSC-U: 0.1 ->
 * 0.0833333.
 */
/* localdecomp:start func_L24_003C2FE8 */
extern struct Hero hero_us;
__asm__(".extern D_001A4BE0, 16");
extern u8 hero_position_us[];
extern struct Pad *hero_pad_us;
extern u8 *D_L24_001DF51C_003C2FE8;
extern f32 D_L24_001DEED0_003C2FE8;
__asm__(".extern D_L24_001DEED0_003C2FE8, 16");
extern u8 *D_L24_001DF600_003C2FE8;
__asm__(".extern D_L24_001DF600_003C2FE8, 16");
extern s32 D_L24_002CF570[];
extern void moby_set_state(void *, s32, s32);
extern f32 approach_float_us(void *, f32, f32);
extern void level_chunk_load(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void moby_update_bounds_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 message_slot_release(s32, s32);
extern void museum_teleporter_prompt_draw(void);


/* Steps a camera-link moby: in state 0 captures the linked moby's transform and sets state 1, later
 * eases a blend value to 1 in state 2 and sets hero and global fields. */
void museum_teleporter_update_us(struct Moby *a0) {
    struct MuseumTeleporterRecord *p = a0->pvar;
    u8 st = a0->state;
    if (st == 0) {
        if (p->moby_index != -1) {
            struct Moby *m = (struct Moby *)(D_L24_001DF51C_003C2FE8 + (p->moby_index << 8));
            p->linked_moby = m;
            p->position = m->position;
            p->rotation = m->rotation;
        } else {
            p->linked_moby = 0;
        }
        p->unk_00 = 0;
        a0->update_dist = 0xFF;
        p->unk_14 = 0.0f;
        moby_set_state(a0, 1, -1);
    } else {
        if (p->cuboid_index == -1) {
            return;
        }
        if (p->unk_08 == -1) {
            return;
        }
        if (st == 2) {
            hero_us.land_lockout = 5;
            hero_us.no_firing = 1;
            approach_float_us(&p->unk_14, 1.0f, 0.0833333358f);
            D_L24_001DEED0_003C2FE8 = *(f32 *)&p->unk_14;
            if (*(f32 *)&p->unk_14 != 1.0f) {
                return;
            }
            if (p->unk_00 != 0) {
                hero_us.look_at_list = 0;
                level_chunk_load(1, 0);
                hero_teleport(D_L24_001DF600_003C2FE8 + (p->unk_08 << 7) + 0x30, D_L24_001DF600_003C2FE8 + (p->unk_08 << 7) + 0x70, 0, 1);
            } else {
                hero_us.look_at_list = 0;
                level_chunk_load(0, 0);
                hero_teleport(D_L24_001DF600_003C2FE8 + (p->cuboid_index << 7) + 0x30, D_L24_001DF600_003C2FE8 + (p->cuboid_index << 7) + 0x70, 0, 1);
            }
            moby_set_state(a0, 3, -1);
            return;
        }
        if (st == 3) {
            approach_float_us(&p->unk_14, 0.0f, 0.0833333358f);
            D_L24_001DEED0_003C2FE8 = *(f32 *)&p->unk_14;
            if (*(f32 *)&p->unk_14 != 0.0f) {
                return;
            }
            moby_set_state(a0, 1, -1);
            return;
        }
    }
    if (p->unk_00 != 0) {
        if (D_L24_002CF570[0] != 0) {
            return;
        }
        draw_callback2_add(museum_teleporter_prompt_draw, a0);
        if (!(hero_pad_us->pressed & 0x10)) {
            return;
        }
        if (p->linked_moby != 0) {
            ((MuseumTeleporterVars2LinkedMoby *)p->linked_moby)->unk_10 = *(vu0_q *)&p->position;
            ((MuseumTeleporterVars2LinkedMoby *)p->linked_moby)->unk_F0 = *(vu0_q *)&p->rotation;
            ((u8 *)p->linked_moby)[0x20] = 0;
            moby_update_bounds_us(p->linked_moby);
        }
        p->unk_00 = 0;
        moby_set_state(a0, 2, -1);
        return;
    }
    if (vec_distance_xy_us(hero_position_us, &a0->position) <= 6.0f) {
        message_slot_show(0, 4, 0x16B8, 1, 0, 0, 0);
        if (hero_pad_us->pressed & 0x10) {
            p->unk_00 = 1;
            message_slot_release(0, 4);
            moby_set_state(a0, 2, -1);
        }
    }
}
/* localdecomp:end func_L24_003C2FE8 */
