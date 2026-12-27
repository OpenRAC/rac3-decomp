#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_system_init.h"
#include "structs/globals_vehicles.h"
#include "structs/hero_types.h"

/* declared by functions of L39_00668620.c, which this file was cut from */
extern struct MpVehicles mp_vehicles[];

/* localdecomp:start func_L39_00668BD8 */
#include "vu0.h"
typedef struct {
    /* 0x000 */ u32 id;
    /* 0x004 */ u8 unk_04[0x26C];
    /* 0x270 */ u8 unk_270[0x10];
    /* 0x280 */ u8 unk_280[0x10];
    /* 0x290 */ u8 unk_290[0x40];
    /* 0x2D0 */ s32 moby;
    /* 0x2D4 */ s32 unk_2D4;
    /* 0x2D8 */ s32 driver;
    /* 0x2DC */ s32 gunner;
    /* 0x2E0 */ u8 unk_2E0[0x18];
    /* 0x2F8 */ s32 flags;
    /* 0x2FC */ s16 type;
    /* 0x2FE */ u8 unk_2FE[6];
    /* 0x304 */ s16 unk_304;
    /* 0x306 */ s16 unk_306;
    /* 0x308 */ f32 health;
    /* 0x30C */ f32 health_max;
    /* 0x310 */ s32 unk_310;
    /* 0x314 */ u8 unk_314[8];
    /* 0x31C */ s32 unk_31C;
    /* 0x320 */ s32 unk_320;
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ u8 unk_328[0x18];
} MpVehicleRecord;
extern struct VehicleTypeCallbacks vehicle_type_callbacks_00668BD8[];
extern s32 mp_vehicle_count;
__asm__(".extern D_001DAAE8_sda, 4");

/* Resets the 16 vehicle records (no UID, no moby, 40 health and maximum) and clears the five
   rows of vehicle class callbacks, and zeroes the vehicle count. */
void vehicle_system_init(void) {
    s32 vehicle_addr;
    s32 row_addr;
    mp_vehicle_count = 0;
    vehicle_addr = (s32)mp_vehicles;
    do {
        MpVehicleRecord *e = (MpVehicleRecord *)vehicle_addr;
        e->id = -1;
        qzero(e->unk_270);
        e->moby = 0;
        qzero(e->unk_280);
        e->unk_2D4 = 0;
        e->driver = 0;
        e->gunner = 0;
        e->flags = 0;
        e->health = 40.0f;
        e->health_max = 40.0f;
        e->unk_310 = 0;
        e->type = -1;
        e->unk_304 = -1;
        e->unk_31C = 0;
        e->unk_320 = 0;
        e->unk_324 = 0;
        e->unk_306 = 0;
        vehicle_addr += 0x340;
    } while (vehicle_addr < (s32)mp_vehicles + 0x3400);
    row_addr = (s32)vehicle_type_callbacks_00668BD8;
    do {
        struct VehicleTypeCallbacks *g = (struct VehicleTypeCallbacks *)row_addr;
        g->unk_00 = 0; g->unk_04 = 0; g->unk_08 = 0; g->unk_0C = 0; g->unk_10 = 0; g->unk_14 = 0; g->unk_18 = 0;
        row_addr += 0x1C;
    } while (row_addr < (s32)vehicle_type_callbacks_00668BD8 + 0x8C);
}
/* localdecomp:end func_L39_00668BD8 */

/* localdecomp:start func_L39_00668C90 */
typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
    /* 0x08 */ s32 c;
    /* 0x0C */ s32 d;
    /* 0x10 */ s32 e;
    /* 0x14 */ s32 f;
    /* 0x18 */ s32 g;
} VehicleTypeCallbacks;
extern VehicleTypeCallbacks vehicle_type_callbacks[];
/* Stores the seven callbacks of vehicle type i in the class callback table. */
void vehicle_class_register(s32 type, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    vehicle_type_callbacks[type].a = a;
    vehicle_type_callbacks[type].b = b;
    vehicle_type_callbacks[type].c = c;
    vehicle_type_callbacks[type].d = d;
    vehicle_type_callbacks[type].e = e;
    vehicle_type_callbacks[type].f = f;
    vehicle_type_callbacks[type].g = g;
}
/* localdecomp:end func_L39_00668C90 */

/* localdecomp:start func_L39_00668CD8 */

extern GatlingVec4 coll_hit_point_mp;
extern s32 coll_line(GatlingVec4 *, GatlingVec4 *, s32, s32, s32);

/* Drops a position to the ground: casts a line from 10 units above to 10 below, skipping the
   given moby, and writes the hit point, or the lower end when nothing is hit. */
void position_snap_to_ground(s32 skip_moby, GatlingVec4 *pos)
{
    GatlingVec4 from;
    GatlingVec4 to;

    from.q = pos->q;
    to.q = from.q;
    to.f[2] -= 10.0f;
    from.f[2] += 10.0f;
    if (coll_line(&from, &to, 4, skip_moby, 0)) {
        pos->q = coll_hit_point_mp.q;
    } else {
        pos->q = to.q;
    }
}
/* localdecomp:end func_L39_00668CD8 */
