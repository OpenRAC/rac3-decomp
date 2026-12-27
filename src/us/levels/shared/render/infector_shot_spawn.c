#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_00368F58 */
typedef struct {
    u8 reserved0[0x1C];
    s32 value1C;
} Inner;

typedef struct {
    u8 reserved0[0x68];
    Inner *inner;
    u8 reserved6C[0x4C];
    s32 valueB8;
} Owner;

extern s32 rand_int_us(s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern void *moby_1e05_piece_spawn_us(void *, void *, s32);

/* Sets the owner's inner value to a random 15..45, shrinks the second vector to 0.2 of its size,
 * calls `moby_1e05_piece_spawn_us` on both, and copies the owner's field 0xB8 into any result. */
void infector_shot_spawn_us(Owner *owner, void *first, void *second) {
    Inner *inner = owner->inner;
    Owner *result;
    s32 value = rand_int_us(15, 45);
    inner->value1C = value;
    vec_scale_us(second, second, 0.2f);
    result = moby_1e05_piece_spawn_us(first, second, 0);
    if (result != 0) {
        result->valueB8 = owner->valueB8;
    }
}
/* localdecomp:end func_L01_00368F58 */
