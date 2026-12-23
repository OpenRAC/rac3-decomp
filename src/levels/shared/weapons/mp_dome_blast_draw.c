#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t v0, v1, v2;
    u128_t matrix[3];
} DomeBlastOrientation;

typedef struct __attribute__((packed)) { s32 values[2]; } Pair;

/* localdecomp:start func_L39_00520350 */
extern s32 entity_slot_is_held(s32, s32);
extern void moby_remove(char *);
extern s32 sphere_frustum_classify(char *, f32);
extern void mp_blast_dome_outer_draw(char *);
extern void mp_blast_dome_inner_draw(char *);

/* Draw callback of the dome explosion: removes it if its entity slot is no longer held,
   otherwise draws the two shock domes when the moby is in view. */
void mp_dome_blast_draw(char *moby)
{
    char local[16];
    s32 result;

    if (*(s32 *)(moby + 0x68) == 0)
        return;
    result = entity_slot_is_held(*(s16 *)(moby + 0xAA), *(s32 *)(*(s32 *)(moby + 0x68) + 0x28));
    if (result == 0) {
        moby_remove(moby);
        return;
    }
    *(u128_t *)local = *(u128_t *)(moby + 0x10);
    *(f32 *)(local + 0xC) = 2.0f;
    result = sphere_frustum_classify(local, 100.0f);
    if (result == -1)
        return;
    mp_blast_dome_outer_draw(moby);
    mp_blast_dome_inner_draw(moby);
}
/* localdecomp:end func_L39_00520350 */
