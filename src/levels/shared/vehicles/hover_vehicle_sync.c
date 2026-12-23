#include "common.h"

/* declared by functions of L39_00543238.c, which this file was cut from */
typedef struct { u8 p0[0x1AC]; s32 w1AC; } Z_00543278;
extern f32 func_0038CEA8(void *);
extern void func_L39_0066A398(void *, f32);

/* localdecomp:start func_L39_00543410 */
#include "vu0.h"

typedef int Q_00530490 __attribute__((mode(TI)));

extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_L01_00448690(void *, s32, f32, f32);
extern f32 func_L01_00448728(void *, f32, void *, f32, f32, f32, s32);
extern void func_L39_00543278(u8 *);
extern void func_L39_00543AA8(u8 *);
extern void func_L39_0066A398(void *, f32);

/* Moves a vehicle toward where its record says it should be. With flag 2 at +0x2F8 clear it
   eases position and heading toward the stored ones (or the driver's, when flagged 4) and then
   runs the normal movement; with it set, it steers by the offset to the point at +0xB0 and
   springs all three angles toward the stored ones. */
void func_L39_00543410(u8 *moby) {
    vu0_v4 offset;
    u8 *pvars;
    u8 *vehicle;
    u8 *driver;
    f32 distance;
    f32 step;
    f32 turn_rate;
    f32 angle_error;

    pvars = *(u8 **)(moby + 0x68);
    vehicle = *(u8 **)(pvars + 0x384);
    if (!(*(s32 *)(vehicle + 0x2F8) & 2)) {
        driver = *(u8 **)(vehicle + 0x2D8);
        if (driver != 0 && driver[0x1A14] == 0 && (*(s32 *)(*(u8 **)(driver + 0x2558) + 0x1AC) & 4)) {
            vec_sub_ab(&offset, driver + 0x4D30, moby + 0x10);
            distance = func_0038CEA8(&offset);
            step = 0.0f;
            if (distance < 1.5f) {
                step = 1.0f;
            } else if (distance < 3.0f) {
                step = 1.75f;
            } else if (distance < 5.0f) {
                step = 2.5f;
            }
            if (0.0f < step) {
                func_0038CE20(&offset, &offset, step / 10.0f);
            }
            vec_add_ab(moby + 0x10, moby + 0x10, &offset);
            *(f32 *)(pvars+0x368)=*(f32 *)(moby+0x18);
            angle_error = func_0038DBA0(*(f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x208));
            turn_rate = 10.0f;
            if (0.7853982f < angle_error) {
                turn_rate = 120.0f;
            }
            func_L01_00448690(moby + 0xF8, 0, *(f32 *)(driver + 0x4D68), turn_rate * 0.017453292f * 0.020000001f);
        } else {
            vec_sub_ba(&offset, vehicle + 0x1F0, moby + 0x10);
            func_0038CE20(&offset, &offset, 0.1f);
            vec_add_ab(moby + 0x10, moby + 0x10, &offset);
            *(f32 *)(pvars+0x368)=*(f32 *)(moby+0x18);
            angle_error = func_0038DBA0(*(f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x208));
            turn_rate = 10.0f;
            if (0.7853982f < angle_error) {
                turn_rate = 120.0f;
            }
            func_L01_00448690(moby + 0xF8, 0, *(f32 *)(vehicle + 0x208), turn_rate * 0.017453292f * 0.020000001f);
        }
    }
    if (*(s32 *)(vehicle + 0x2F8) & 2) {
        vec_sub_ab(pvars+0x290,vehicle+0xB0,moby+0x10);
        *(Q_00530490 *)(vehicle+0x270)=*(Q_00530490 *)(pvars+0x290);
        *(f32 *)(vehicle+0x310)=func_0038CEA8(pvars+0x290);
        if (*(f32 *)(vehicle+0x310)<0.002f) *(f32 *)(vehicle+0x310)=0.0f;
        func_L39_00543AA8(moby);
        func_L39_0066A398(vehicle,50.0f);
        func_L01_00448728(moby+0xF0,*(f32 *)(vehicle+0x200),vehicle+0x280,0.0029321532f,0.014400001f,0.20943952f,0);
        func_L01_00448728(moby+0xF4,*(f32 *)(vehicle+0x204),vehicle+0x284,0.0029321532f,0.014400001f,0.20943952f,0);
        func_L01_00448728(moby+0xF8,*(f32 *)(vehicle+0x208),vehicle+0x288,0.0029321532f,0.014400001f,0.20943952f,0);
    } else {
        func_L39_00543278(moby);
    }
}
/* localdecomp:end func_L39_00543410 */
