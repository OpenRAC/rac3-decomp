#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_vehicles_records.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L39_00667BB8 */
#include "vu0.h"


extern VehicleUpdateRemoteVehicleTypeCallbacks vehicle_type_callbacks_us[];
extern s32 net_time_us[];
extern void vec_scale_us(void *, void *, f32);
extern void net_smooth_reset(void *, void *, s32);
extern void net_smooth_update_us(void *, void *, s32 *);


/* Moves a vehicle that another console drives from the received state: feeds new targets to the
   motion tracker or blends a correction over 30 frames, handles a snap (flag 0x10) by teleporting
   the moby, then runs the class callbacks. Waits while a remote rider has bit 0 of +0x4D84 set.
   */
void vehicle_update_remote_us(struct VehicleUpdateRemoteRecord *self) {
    vu0_v4 v;
    s32 t;
    void *q;
    struct Moby *a;
    u8 *x;
    s32 n;
    u32 f;

    q = 0;
    a = self->moby;
    x = self->rider_2D8;
    if (x != 0 && *(x + 0x1A14) == 0 && (((VehicleUpdateRemoteRider *)x)->unk_4D84 & 1)) {
        return;
    }
    x = self->rider_2DC;
    if (x != 0 && *(x + 0x1A14) == 0 && (((VehicleUpdateRemoteRider *)x)->unk_4D84 & 1)) {
        return;
    }
    t = 0;
    if (self->unk_2F8 & 1) {
        t = self->time;
        self->unk_2F8 &= ~1;
        q = &self->target;
    }
    if (self->unk_2F8 & 2) {
        vec_scale_us(&v, &self->unk_2C0, 1.0f - (f32)self->frames_left / 30.0f);
        vec_add_ab(&self->position_B0, &self->unk_2B0, &v);
        n = self->frames_left - 1;
        self->frames_left = n;
        if (n <= 0) {
            net_smooth_reset(self->track, &self->position_B0, net_time_us[0]);
            qzero(&self->unk_270);
            self->unk_310 = 0;
            self->unk_2F8 = (self->unk_2F8 & ~0x22) | 8;
        }
    } else {
        net_smooth_update_us(self->track, q, &t);
    }
    f = self->unk_2F8;
    if (f & 0x10) {
        t = self->time;
        self->unk_2F8 = (f & ~0x10) | 8;
        net_smooth_reset(self->track, &self->position_290, t);
        if (vehicle_type_callbacks_us[self->unk_2FC].unk_00 != 0) {
            vehicle_type_callbacks_us[self->unk_2FC].unk_00(a);
        }
        a->position = *(vu0_v4 *)&self->position_290;
        a->rotation = *(vu0_v4 *)&self->position;
        *(vu0_v4 *)&self->target = a->position;
        *(vu0_v4 *)&self->unk_200 = a->rotation;
    }
    if (vehicle_type_callbacks_us[self->unk_2FC].unk_08 != 0) {
        (vehicle_type_callbacks_us + self->unk_2FC)->unk_08(a);
    }
}
/* localdecomp:end func_L39_00667BB8 */
