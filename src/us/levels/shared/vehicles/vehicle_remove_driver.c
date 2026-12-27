#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_vehicles_records.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L39_00664E28 */
#include "vu0.h"
#include "structs/guber.h"
typedef struct VehicleExitRecord {
    /* 0x000 */ u8 unk_00[0x2D0];
    /* 0x2D0 */ struct Moby *unk_2D0;
    /* 0x2D4 */ u8 unk_2D4[4];
    /* 0x2D8 */ void *unk_2D8;
    /* 0x2DC */ VehicleExitGunnerView *unk_2DC;
    /* 0x2E0 */ u8 unk_2E0[0x306 - 0x2E0];
    /* 0x306 */ s16 counter;
} VehicleExitRecord;
extern struct MpRequestSlots mp_request_slots_us[];
extern u8 hero_value_decode_table_us[];
__asm__(".extern D_L39_002440A0, 16");
extern s32 world_up_mp_us[2];
extern void vec_set_length_us(void *, void *, f32);


/* the 0x19E4 check-byte decode and state test, as `hero_update_remote_mp`'s Dec_/IsState_ helpers in L39_00663950.c */
static __inline__ u32 Dec_00667700(u8 *q) {
    VehicleExitDecodeBuf buf;
    u32 r;
    s32 n;
    s32 m;
    s32 k;
    s32 i;
    u8 *d;

    if (*q == 0) {
        r = 0;
    } else {
        n = *q;
        m = n + 1;
        k = ((s32)q - n) & 7;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
        }
        buf.w[0] ^= (u32)q;
        buf.w[1] ^= buf.w[0];
        r = buf.w[1];
    }
    return r;
}

static __inline__ s32 IsState_00667700(struct MpHero *o, u32 st) {
    u8 r;

    if (o->own_camera != 0) {
        r = 0;
        if ((((u8 *)o->own_camera))[0x27B] != 0 && (Dec_00667700(&o->state) ^ st) == 0) {
            r |= 1;
        }
    } else {
        r = 0;
    }
    return r;
}

/* Takes the driver out of a vehicle's driver seat: restores the hero's normal state (unless he is
   already in state 0x31 per his encrypted state word) and camera, advances the exit-position
   counter and links the vehicle moby back to the gunner, if any. */
void vehicle_remove_driver_us(VehicleExitRecord *x, struct VehicleRemoveDriverRecord *g, s32 keep) {
    u8 saved;

    saved = g->saved;
    x->unk_2D8 = 0;
    if (g != 0) {
        g->unk_2578 = x->unk_2D0;
        g->ground_frames = 0x3C;
        mp_request_slots_us[g->unk_2544].unk_00 = 5;
        mp_request_slots_us[g->unk_2544].left_slot = 10;
        g->unk_2528 = 0;
        g->seat_state = 0;
        g->unk_B0 = 0;
        g->unk_B4 = 0;
        if (!(u8)IsState_00667700(g, 0x31)) {
            (((struct GuberVtable *) g->unk_14)->set_state)(g, 0, 1, 0, 1);
            if (keep != 0) {
                g->saved = 0;
            } else {
                g->saved = saved;
            }
        }
        x->counter++;
        if (x->counter >= 4) {
            x->counter = 0;
        }
        if (g->unk_1A14 != 0) {
            u32 buf[4] __attribute__((aligned(16)));
            vec_set_length_us(buf, world_up_mp_us, g->unk_132C);
            vec_add_ab(&g->unk_1180, &g->unk_A0, buf);
        }
    }
    if (x->unk_2DC != 0) {
        x->unk_2D0->parent = x->unk_2DC->parent;
    } else {
        x->unk_2D0->pending_flags &= 0xF7;
        x->unk_2D0->pending_flags &= 0xEF;
        x->unk_2D0->parent = 0;
    }
}
/* localdecomp:end func_L39_00664E28 */
