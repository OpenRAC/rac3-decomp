#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0066A490 */
#include "vu0.h"

typedef struct {
    void (*f0)(void *);
    void *p4;
    void (*f8)(void *);
    u8 pC[0x1C - 0xC];
} VehicleTypeCallbacks;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0066A490;

extern VehicleTypeCallbacks vehicle_type_callbacks[];
extern s32 net_time[];
extern void vec_scale(void *, void *, f32);
extern void net_smooth_reset(void *, void *, s32);
extern void net_smooth_update(void *, void *, s32 *);

/* Moves a vehicle that another console drives from the received state: feeds new targets to the
   motion tracker or blends a correction over 25 frames, handles a snap (flag 0x10) by
   teleporting the moby, then runs the class callbacks. Waits while a remote rider has bit 0 of
   +0x4D84 set. */
void vehicle_update_remote(u8 *vehicle) {
    V_0066A490 offset;
    s32 time;
    void *target;
    u8 *moby;
    u8 *rider;
    s32 frames_left;
    u32 flags;

    target = 0;
    moby = *(u8 **)(vehicle + 0x2D0);
    rider = *(u8 **)(vehicle + 0x2D8);
    if (rider != 0 && *(rider + 0x1A14) == 0 && (*(s32 *)(rider + 0x4D84) & 1)) {
        return;
    }
    rider = *(u8 **)(vehicle + 0x2DC);
    if (rider != 0 && *(rider + 0x1A14) == 0 && (*(s32 *)(rider + 0x4D84) & 1)) {
        return;
    }
    time = 0;
    if (*(u32 *)(vehicle + 0x2F8) & 1) {
        time = *(s32 *)(vehicle + 0x2E0);
        *(u32 *)(vehicle + 0x2F8) &= ~1;
        target = vehicle + 0x1F0;
    }
    if (*(u32 *)(vehicle + 0x2F8) & 2) {
        vec_scale(&offset, vehicle + 0x2C0, 1.0f - (f32)*(s32 *)(vehicle + 0x318) / 25.0f);
        vec_add_ab(vehicle + 0xB0, vehicle + 0x2B0, &offset);
        frames_left = *(s32 *)(vehicle + 0x318) - 1;
        *(s32 *)(vehicle + 0x318) = frames_left;
        if (frames_left <= 0) {
            net_smooth_reset(vehicle + 0x20, vehicle + 0xB0, net_time[0]);
            qzero(vehicle + 0x270);
            *(s32 *)(vehicle + 0x310) = 0;
            *(u32 *)(vehicle + 0x2F8) = (*(u32 *)(vehicle + 0x2F8) & ~0x22) | 8;
        }
    } else {
        net_smooth_update(vehicle + 0x20, target, &time);
    }
    flags = *(u32 *)(vehicle + 0x2F8);
    if (flags & 0x10) {
        time = *(s32 *)(vehicle + 0x2E0);
        *(u32 *)(vehicle + 0x2F8) = (flags & ~0x10) | 8;
        net_smooth_reset(vehicle + 0x20, vehicle + 0x290, time);
        if (vehicle_type_callbacks[*(s16 *)(vehicle + 0x2FC)].f0 != 0) {
            vehicle_type_callbacks[*(s16 *)(vehicle + 0x2FC)].f0(moby);
        }
        *(V_0066A490 *)(moby + 0x10) = *(V_0066A490 *)(vehicle + 0x290);
        *(V_0066A490 *)(moby + 0xF0) = *(V_0066A490 *)(vehicle + 0x2A0);
        *(V_0066A490 *)(vehicle + 0x1F0) = *(V_0066A490 *)(moby + 0x10);
        *(V_0066A490 *)(vehicle + 0x200) = *(V_0066A490 *)(moby + 0xF0);
    }
    if (vehicle_type_callbacks[*(s16 *)(vehicle + 0x2FC)].f8 != 0) {
        (vehicle_type_callbacks + *(s16 *)(vehicle + 0x2FC))->f8(moby);
    }
}
/* localdecomp:end func_L39_0066A490 */
