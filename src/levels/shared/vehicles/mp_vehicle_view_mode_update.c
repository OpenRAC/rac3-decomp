#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/mp_vehicle_view_mode_update.h"
#include "structs/moby.h"
#include "structs/globals_vehicles.h"
#include "structs/mp_hero.h"

/* declared by functions of L39_00668620.c, which this file was cut from */
extern s32 mp_vehicle_count;
extern struct MpVehicles mp_vehicles[];

/* localdecomp:start func_L39_0066ADA0 */
typedef struct MpVehicleViewHero {
    u8 pad0[0x2D0];
    s32 unk_2D0;
    u8 pad2D4[0x19E6 - 0x2D4];
    u8 unk_19E6;
    u8 pad19E7[0x1A14 - 0x19E7];
    u8 is_local;
    u8 pad1A15[0x24C9 - 0x1A15];
    u8 local_player;
} MpVehicleViewHero;

typedef struct MpVehicleLinkVars {
    u8 pad0[0x382];
    u8 unk_382;
} MpVehicleLinkVars;


typedef struct MpVehicleViewEntry {
    u8 pad0[0x2D0];
    struct Moby *o2D0;
    u8 pad2D4[4];
    MpVehicleViewHero *unk_2D8;
    MpVehicleViewHero *unk_2DC;
    u8 pad2E0[0x340 - 0x2E0];
} MpVehicleViewEntry;

typedef union Buf_0066ADA0 {
    u8 b[8];
    u32 w[2];
} Buf_0066ADA0;

extern s32 split_screen_view_index;
extern s32 local_hero_vehicle_view_mode;
extern s32 local_hero_vehicle_view_mode_0066ADA0;
__asm__(".extern D_L39_0024BB90_0066ADA0, 16");
extern u8 hero_value_decode_table[];
extern struct MpHero *hero_local_get(s32);

/* Sets `local_hero_vehicle_view_mode` to 2 when the hero of index `split_screen_view_index` is in a class 0x107E vehicle or
   is linked to it through its pvar byte +0x382, and changes that vehicle moby's byte +0x23 and
   mode bit 0x800 while he is its gunner. */
void mp_vehicle_view_mode_update(void) {
    s32 i;
    MpVehicleViewEntry *vehicle;
    struct Moby *moby;
    struct MpHero *ratchet;
    Buf_0066ADA0 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 j;
    s32 dec;
    u8 *d;
    u8 *q;
    long t;

    local_hero_vehicle_view_mode = 0;
    for (i = 0; i < mp_vehicle_count; i++) {
        vehicle = (MpVehicleViewEntry *)&mp_vehicles[i];
        if (vehicle != 0) {
            moby = vehicle->o2D0;
            if (moby != 0 && moby->oclass == 0x107E) {
                if (((struct MpVehicleLinkVars *)moby->pvar)->unk_382 != 0) {
                    ratchet = hero_local_get(((struct MpVehicleLinkVars *)moby->pvar)->unk_382 - 1);
                    if (ratchet != 0 && ratchet->local_player == split_screen_view_index) {
                        q = &ratchet->state_type[0];
                        if (ratchet->ground_frames == 0 || (({
                            dec = 0;
                            t = *q;
                            if (t != 0) {
                                n = *q;
                                k = ((u32)q - n) & 7;
                                m = n + 1;
                                d = buf.b;
                                for (j = 0; j < 40; j += 5) {
                                    *d++ = hero_value_decode_table[m + ((k + j) & 7) * 255];
                                }
                                a = buf.w[0] ^ (u32)q;
                                b = buf.w[1] ^ a;
                                buf.w[0] = a;
                                buf.w[1] = b;
                                dec = b;
                            }
                            dec;
                        }) ^ 0x14) == 0) {
                            local_hero_vehicle_view_mode_0066ADA0 = 2;
                        }
                    }
                }
                if (vehicle->unk_2D8 != 0 && vehicle->unk_2D8->is_local != 0 && vehicle->unk_2D8->local_player == split_screen_view_index) {
                    local_hero_vehicle_view_mode = 2;
                }
                if (vehicle->unk_2DC != 0 && vehicle->unk_2DC->is_local != 0 && vehicle->unk_2DC->local_player == split_screen_view_index) {
                    local_hero_vehicle_view_mode = 2;
                }
                if (vehicle->unk_2DC != 0 && vehicle->unk_2DC->is_local != 0 && vehicle->unk_2DC->local_player == split_screen_view_index) {
                    vehicle->o2D0->opacity = 0x20;
                    vehicle->o2D0->mode_flags |= 0x800;
                } else {
                    vehicle->o2D0->opacity = 0x80;
                    vehicle->o2D0->mode_flags &= 0xF7FF;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_0066ADA0 */
