/* NTSC-U counterpart of func_L01_003DF1B0 (src/levels/shared/L01_003D9510.c). */
#include "common.h"
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad[0x6C]; f32 scale; u8 pad70[0x80]; } Row_003DD9C8;
extern u8 D_001425C0[];
extern s32 func_00388398(void *);
extern void func_003886E8(void *, void *, f32);
extern void func_L01_00402498(void (*)(u8 *), void *);
#include "vu0.h"
extern u8 D_001425C0[];
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
extern Row_003DD9C8 D_L01_002C5640[];
extern u8 D_001425C0[];
extern void func_003886E8(void *, void *, f32);
extern void func_L01_003154D8(void *, s32, void *);
extern void func_L01_00443610(void *, void *, s32, f32);
extern void func_L01_00443840(void *, void *);
extern void func_L01_003DC570(void);
extern u8 *func_0037E0B8(void);
extern u8 *func_0037E0B8(void);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"


/* localdecomp:start func_L01_003DD558 */
extern vu0_v4 D_L01_001E2A60;
extern s32 D_L01_001DF58C;
__asm__(".extern D_L01_001DF58C, 4");
extern u8 D_001425C0[];
extern u8 D_L01_002A3AC0[];
typedef struct {
    u8 p0[0x25C0];
    u8 *camera;            /* 0x25C0 */
} Game_003DF1B0;
extern Game_003DF1B0 D_001A4BE0;
typedef struct {
    u128_t velocity;
    u8 pad[0x10];
    s32 flags;
    u8 rest[0xC];
} Damage_003DF1B0;
typedef struct { u8 p0[0x20]; s32 owner; u8 p24[0x2C]; } Spark_003DF1B0;
static __inline__ Row_003DD9C8 *row_003DF1B0(void) {
    return &D_L01_002C5640[D_001425C0[0x97]];
}
void func_L01_003DD558(u8 *obj) {
    extern void func_L01_00402498(void (*)(u8 *), void *);
    extern void func_L01_003DD9B0(u8 *);
    extern s32 func_00388398(void *);
    extern void func_L01_004026A0(void (*)(u8 *), void *);
    extern void func_L01_003DD8E8(u8 *);
    extern void func_00388468(void *, s32);
    extern void func_L01_004C4928(void *);
    extern u8 *func_L01_0044CF68(void *, void *, s32 *, f32, f32, f32, f32, void *, s32, s32, f32, s32, void *, s32, s32, s32);
    extern u8 *func_0037E0B8(void);
    extern void func_003886E8(void *, void *, f32);
    extern void func_L01_00443610(void *, void *, s32, f32);
    extern void func_L01_00443840(void *, void *);
    extern void func_L01_004A72A8(s32, s32, void *, s32);
    extern void func_L01_003154D8(void *, s32, void *);
    extern void func_L01_003DC570(void);
    extern void func_003BD360(u8 *);
    u8 *vars = *(u8 **)(obj + 0x68);
    vu0_v4 direction;
    u8 *objects[32];
    Damage_003DF1B0 damage;
    s32 count;
    s32 i;
    s32 start;
    start = 0;
    if (obj[0x20] != 1) func_L01_00402498(func_L01_003DD9B0, obj);
    if (obj[0x20] == 1) {
        if (func_00388398(vars + 0x10)) {
            obj[0x20] = 5;
            *(s32 *)(vars + 4) = (D_L01_001DF58C);
        }
    } else if (obj[0x20] == 5) {
        if (func_00388398(vars + 8)) {
            obj[0x20] = 3;
            *(s32 *)(vars + 8) = 64;
        } else func_L01_004026A0(func_L01_003DD8E8, obj);
    } else if (obj[0x20] == 3) {
        {
            vu0_v4 *d = &direction;
            *d = D_L01_001E2A60;
        }
        func_00388468(objects, 128);
        func_L01_004C4928(obj);
        func_L01_0044CF68(obj + 0x10, &direction, &count, 4.71238899230957f, 1.3962633609771729f, 60.0f, 0.0f, objects, 32, 0, 0.0f, 0, 0, 1, -1, 0);
        for (i = 0; i < count; i++) {
            u8 *state = ((u8 *(*)(void *))func_0037E0B8)(objects[i]);
            if (objects[i] != 0 && *(u8 **)(objects[i] + 0x24) != 0
                && (*(u8 **)(objects[i] + 0x24))[0x46] == 5 && state != 0 && state[0xE] != 3) {
                if (*(f32 *)state > row_003DF1B0()->scale) {
                    damage.flags = 1;
                    func_003886E8(&damage.velocity, obj + 0xD0, -1.0f);
                    ((f32 *)&damage.velocity)[3] = 5627.925f;
                    func_L01_00443610(&damage, objects[i], 0x110000, row_003DF1B0()->scale);
                    func_L01_00443840(objects[i], &damage);
                } else {
                    func_L01_004A72A8(2, 0, D_001A4BE0.camera, 500);
                    func_L01_003154D8(objects[i], 4, func_L01_003DC570);
                }
            } else if (objects[i] != 0 && *(u8 **)(objects[i] + 0x24) != 0
                       && (*(u8 **)(objects[i] + 0x24))[0x46] == 5 && state != 0 && state[0xE] == 3) {
                damage.flags = 1;
                func_003886E8(&damage.velocity, obj + 0xD0, -1.0f);
                ((f32 *)&damage.velocity)[3] = 5627.925f;
                func_L01_00443610(&damage, objects[i], 0x110000, row_003DF1B0()->scale);
                func_L01_00443840(objects[i], &damage);
            }
        }
        {
            s32 n;
            for (n = start; n < 24; n++) {
                ((Spark_003DF1B0 *)D_L01_002A3AC0)[n].owner = 0;
            }
        }
        func_003BD360(obj);
    }
}
/* localdecomp:end func_L01_003DD558 */
