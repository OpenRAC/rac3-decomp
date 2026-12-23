#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_003BB378 (src/levels/shared/L04_003BB208.c): 8 -> 10 */
typedef int u128_t __attribute__((mode(TI)));
typedef int q128 __attribute__((mode(TI)));
typedef struct Moby {
    char pad0[0x10];
    q128 pos;
    unsigned char state;
    char pad21[0x30 - 0x21];
    unsigned char b48;
    unsigned char b49;
    unsigned short h50;
    char pad34[0x38 - 0x34];
    unsigned long d56;
    char pad40[0xB8 - 0x40];
    struct Moby *parent;
} Moby;
extern void func_00388550(void *, void *, s32);

/* localdecomp:start func_L04_003B95F0 */
extern void func_00388550(void *, void *, s32);
extern void func_003BE4F0(Moby *, int, int, int);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern u8 camera_transform_marcadia_us[];

/* Makes a follower moby copy position, rotation and the 0x30 bytes at +0xC0 from its parent, picks
 * one of two animations from a parent flag, and when near the first global point sets state byte
 * 0x16. */
void laser_emitter_model_update_us(u8 *a0) {
    u8 *p;
    if ((*(u16 *)(a0 + 0x34) & 0x80) == 0) {
        p = *(u8 **)(a0 + 0xB8);
        *(u128_t *)(a0 + 0x10) = *(u128_t *)(p + 0x10);
        *(u128_t *)(a0 + 0xF0) = *(u128_t *)(p + 0xF0);
        func_00388550(a0 + 0xC0, p + 0xC0, 0x30);
        if (*(s32 *)(*(u8 **)(*(u8 **)(a0 + 0xB8) + 0x68) + 0x18) != 0) {
            if (a0[0x43] != 1) {
                func_003BE4F0((Moby *)a0, 1, 0, 10);
            }
        } else {
            if (a0[0x43] != 0) {
                func_003BE4F0((Moby *)a0, 0, 0, 10);
            }
        }
        if (a0[0x31] != 0) {
            if (vec_distance_squared(camera_transform_marcadia_us, a0 + 0x10) < 576.0f) {
                moby_ground_probe(a0);
                a0[0x6F] = 0x16;
            }
        }
    }
}
/* localdecomp:end func_L04_003B95F0 */
