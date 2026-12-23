#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00557600 */
#include "vu0.h"

extern u8 mp_moby_class_slot_by_id[];
extern s32 *mp_moby_class_headers[];
extern s32 mp_moby_class_update_functions[];
extern u8 *moby_spawn(s32, s32);
extern void moby_init(u8 *, s32);
extern f32 rand_range_mp(f32, f32);
extern f32 rand_angle_mp(void);
extern s32 rand_int_mp(s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void morphed_critter_list_add(s32);
extern u8 *moby_damage_record(void *);
extern void func_L39_005B49A8(void *, s32, s32);
extern void moby_remove(void *);
extern void moby_update_bounds(u8 *);

/* Turns a moby into an animal: spawns a class 0x10AE moby with the 0x10AD model at its position,
   random size and heading, records the player responsible, adds it to the critter list and hides
   or removes the original. Returns the new moby or 0. */
u8 *morphed_critter_spawn_mp(u8 *source, s32 owner) {
    u8 *moby;
    u8 *pvars;
    u8 *damage_rec;
    u8 spawn_class_index;
    moby = moby_spawn(0x10AE, 0x200);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0x68);
        spawn_class_index = moby[0x22];
        moby_init(moby, 0x10AD);
        moby[0x22] = mp_moby_class_slot_by_id[0x10AD];
        *(s32 **)(moby + 0x24) = mp_moby_class_headers[moby[0x22]];
        *(s32 *)(moby + 0x64) = mp_moby_class_update_functions[spawn_class_index];
        *(u8 **)(moby + 0x68) = pvars;
        moby[0x30] = 0x7F;
        *(s16 *)(moby + 0x32) = 0x7F;
        moby[0x31] = 1;
        *(f32 *)(moby + 0x48) = rand_range_mp(0.85f, 1.15f);
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.9f;
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)(source + 0x10);
        qzero(moby + 0xF0);
        *(f32 *)(moby + 0xF8) = rand_angle_mp();
        moby[0x20] = 0;
        *(s16 *)(pvars + 0x166) = 0;
        *(s16 *)(pvars + 0x164) = rand_int_mp(100, 250);
        *(s32 *)(pvars + 0x180) = 500;
        *(s32 *)(pvars + 0x184) = 25;
        *(s32 *)(pvars + 0x18C) = owner;
        *(s32 *)(pvars + 0x16C) = 0;
        *(s32 *)(pvars + 0x188) = 0;
        moby[0x20] = 4;
        *(u8 **)(pvars + 0x1C) = pvars + 0x30;
        *(f32 *)(pvars + 0x64) = 0.5f;
        *(f32 *)(pvars + 0x34) = 0.25f;
        *(f32 *)(pvars + 0x30) = 0.45f;
        *(f32 *)(pvars + 0x60) = 2.0943951f;
        *(f32 *)(pvars + 0x5C) = 0.00392f;
        *(f32 *)(pvars + 0x38) = 0.75f;
        *(f32 *)(pvars + 0x3C) = 1.0f;
        *(f32 *)(pvars + 0x40) = 1.5707964f;
        walker_set_params(moby, 0.00080000004f, 0.0150000006f, 0.0050265486f, 0.25132743f);
        morphed_critter_list_add((s32)moby);
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        *(f32 *)(pvars + 0x178) = 4.0f;
        *(s32 *)(pvars + 0x170) = -1;
        damage_rec = moby_damage_record(source);
        damage_rec[0x17] = 0x8F;
        if (*(u16 *)(moby + 0x34) & 0x1000) {
            func_L39_005B49A8(source, 0, 3);
        }
        if (damage_rec != 0 && damage_rec[0xE] == 1) {
            damage_rec[0xE] = 2;
        } else {
            moby_remove(source);
        }
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L39_00557600 */
