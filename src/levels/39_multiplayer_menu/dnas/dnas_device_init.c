#include "common.h"
#include "names/levels/level_39.h"
#include "dnas.h"

/* the second library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_2(s32, s32, s32, u32);

/* localdecomp:start func_L39_004CCBD8 */
extern s32 _sce_dnas_malloc_init(void);
extern s32 dnas_validate_input(s32);
extern s32 dnas_bind_driver(void);
extern void dnas_seed_from_clock(void);
extern s32 dnas_device_initialized;

/* dnas_device_init: Initialize the device layer with input, bind its driver and seed the random
 * generator. Return zero or a negative status. */
s32 dnas_device_init(s32 input) {
    s32 ret = -1;

    DNAS_BEGIN(func_L39_004CCBD8, 0, func_L39_004F7890);
    if (dnas_device_initialized != 0) {
        ret = 0;
    } else if (_sce_dnas_malloc_init() >= 0) {
        s32 initialized;

        ret = -0x193;
        initialized = dnas_validate_input(input);
        if (initialized == 1) {
            if (dnas_bind_driver() >= 0) {
                dnas_seed_from_clock();
                ret = 0;
                dnas_device_initialized = initialized;
            }
        }
    }
    DNAS_END(func_L39_004CCBD8, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CCBD8 */

/* localdecomp:start func_L39_004CCD18 */
#include "dnas.h"

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern s32 _sce_dnas_malloc_init(void);
extern s32 dnas_validate_input(s32);
extern s32 dnas_bind_driver(void);
extern void dnas_seed_from_clock(void);
extern s32 dnas_device_initialized;

/* dnas_device_init_buffer: Initialize the device service from the caller's input buffer. Return
 * zero once the driver and clock are ready or a negative error. */
s32 dnas_device_init_buffer(s32 input) {
    s32 ret = -1;

    DNAS_BEGIN(func_L39_004CCD18, 0, func_L39_004F7890);
    if (dnas_device_initialized != 0) {
        ret = 0;
    } else if (_sce_dnas_malloc_init() >= 0) {
        s32 initialized;

        ret = -0x193;
        initialized = dnas_validate_input(input);
        if (initialized == 1) {
            if (dnas_bind_driver() >= 0) {
                dnas_seed_from_clock();
                ret = 0;
                dnas_device_initialized = initialized;
            }
        }
    }
    DNAS_END(func_L39_004CCD18, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004CCD18 */
