#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/vehicles_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `vehicle_create` in src/levels/shared/vehicles/vehicle_get.c: only the
 * addresses differ (the core global at 0x1A5E50).
 */
/* localdecomp:start func_L39_006646E0 */
extern s32 mp_vehicle_count_us;
extern char mp_vehicles_us[];
#include "vu0.h"
typedef struct {
    s32 unk_00;
    u8 pad4[0x10];
    void *unk_14;
    u8 pad18[8];
    vu0_q track;
    u8 pad30[0x110 - 0x30];
    void *unk_110;
    u8 pad114[0x1F0 - 0x114];
    vu0_q unk_1F0, unk_200;
    u8 pad210[0x230 - 0x210];
    vu0_q unk_230, unk_240, unk_250, unk_260;
    u8 pad270[0x290 - 0x270];
    vu0_q unk_290, unk_2A0, unk_2B0, unk_2C0;
    s32 unk_2D0;
    u8 pad2D4[0x2E0 - 0x2D4];
    s32 time;
    u8 pad2E4[0x2F4 - 0x2E4];
    s32 unk_2F4, unk_2F8;
    s16 unk_2FC;
    u8 pad2FE[0x304 - 0x2FE];
    s16 uid;
    u8 pad306[0x314 - 0x306];
    f32 unk_314;
    s32 unk_318;
    u8 pad31C[0x340 - 0x31C];
} MpVehicle;
extern char D_L39_002463A0_006646E0[] __attribute__((section(".sdata")));
extern VehicleTypeRecord vehicle_type_records_us[];
extern struct MpNetworkState mp_network_state_us;
extern void net_smooth_reset(void *, void *, s32);
/* Appends a vehicle of the given type for a moby: gives it a type-3 guber UID, records the moby's
   position and angles as current, target and home, and starts its network motion tracker. Returns
   the new record. */
MpVehicle *vehicle_create_us(s32 a0, struct Moby *a1, u32 a2, s32 a3, s32 a4, f32 f)
{
  MpVehicle *o;
  s32 n = mp_vehicle_count_us;
  s32 id;
  o = (MpVehicle *)(n * sizeof(MpVehicle));
  o = (MpVehicle *)((char *)o + (u32)mp_vehicles_us);
  o->unk_14 = D_L39_002463A0_006646E0;
  o->unk_314 = f;
  o->unk_2FC = a0;
  id = n + 1;
  id |= 0x3000000;
  o->unk_00 = id;
  o->unk_2D0 = (s32) a1;
  o->uid = a1->uid;
  o->unk_2F4 = a3;
  o->unk_2F8 = a4;
  o->unk_290 = *(vu0_q *)&a1->position;
  o->unk_2A0 = *(vu0_q *)&a1->rotation;
  o->unk_250 = *(vu0_q *)&a1->position;
  o->unk_260 = *(vu0_q *)&a1->rotation;
  o->unk_110 = &vehicle_type_records_us[a0];
  o->unk_1F0 = *(vu0_q *)&a1->position;
  o->unk_200 = *(vu0_q *)&a1->rotation;
  o->unk_230 = *(vu0_q *)&a1->position;
  o->unk_240 = *(vu0_q *)&a1->rotation;
  o->unk_318 = 0;
  qzero(&o->unk_2B0);
  qzero(&o->unk_2C0);
  o->time = mp_network_state_us.time;
  net_smooth_reset(&o->track, &*(vu0_q *)&a1->position, mp_network_state_us.time);
  mp_vehicle_count_us = mp_vehicle_count_us + 1;
  return o;
}
/* localdecomp:end func_L39_006646E0 */
