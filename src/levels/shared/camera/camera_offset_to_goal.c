#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "structs/globals_camera.h"



/* localdecomp:start func_L01_003E5638 */
#include "vu0.h"

/* Returns a with b's x, y and z added. */
static __inline__ vu0_q add_003E5638(vu0_q a, vu0_q b) {
    vu0_q r;
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* Stores a vector register to d. */
static __inline__ void store_003E5638(void *d, vu0_q q) {
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(q));
}

/* Writes the offset vector at src plus a base point to dst: the hero's position in vertical mode
   1, otherwise the camera's follow point. Returns 0 for modes 3 to 7, else 1. */
s32 camera_offset_to_goal(struct CameraTransform *camera, s32 offset, void *dst, s32 mode) {
    vu0_v4 ratchet_position;
    vu0_q base_point, sum;
    vu0_v4 *follow_point = (vu0_v4 *)((u8 *)camera->follow + 0x60);
    s32 result = 1;

    switch (mode) {
    case 6:
    case 7: {
        vu0_q a;
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)offset));
        __asm__("lqc2 %0, %1" : "=j"(base_point) : "m"(*follow_point));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(sum) : "j"(a), "j"(base_point));
        result = 0;
        store_003E5638(dst, sum);
        break;
    }
    case 3:
    case 4:
    case 5: {
        vu0_q a;
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)offset));
        __asm__("lqc2 %0, %1" : "=j"(base_point) : "m"(*follow_point));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(sum) : "j"(a), "j"(base_point));
        result = 0;
        store_003E5638(dst, sum);
        break;
    }
    case 1: {
        vu0_q a;
        camera_hero_position(camera, &ratchet_position);
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)offset));
        __asm__("lqc2 %0, %1" : "=j"(base_point) : "m"(ratchet_position));
        sum = add_003E5638(a, base_point);
        store_003E5638(dst, sum);
        break;
    }
    case 2:
    default: {
        vu0_q a;
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)offset));
        __asm__("lqc2 %0, %1" : "=j"(base_point) : "m"(*follow_point));
        sum = add_003E5638(a, base_point);
        store_003E5638(dst, sum);
        break;
    }
    }
    return result;
}
/* localdecomp:end func_L01_003E5638 */
