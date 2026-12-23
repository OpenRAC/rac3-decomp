#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L05_003BD448 (src/levels/shared/L05_003BD448.c). */
#include "common.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_003BB4D8 */
typedef int u128_3BD448 __attribute__((mode(TI)));
typedef struct { s16 h[4]; } ZapStrandTimers;

extern ZapStrandTimers zap_path_rebuild_timers_us[];
extern ZapStrandTimers zap_path_rebuild_periods_daxx_us[];
extern s32 zap_lifetime_frames_daxx_us;
__asm__(".extern D_L05_001DEB20, 4");
extern struct Moby *func_003BCFB0(s32, s32);
extern f32 func_0037E2A8(void);

struct Moby *scoutbot_zap_us(Vec4f *position, struct Moby *owner, void *unused, Vec4f *direction,
                              s32 pattern, s32 slot) {
    struct Moby *moby;
    u8 *pvars;
    s32 i;
    s32 lifetime;

    moby = func_003BCFB0(0x1B6F, 0x80);
    if (moby != 0) {
        pvars = moby->pvar;
        *(s32 *)(pvars + 0x60) = slot;
        ((u8 *)moby)[0x30] = 0xFF;
        moby->draw_dist = 0xFF;
        ((u8 *)moby)[0x31] = 1;
        moby->state = 0;
        moby->parent = owner;
        *(u128_3BD448 *)(pvars + 0x30) = *(u128_3BD448 *)direction;
        *(u128_3BD448 *)&moby->position = *(u128_3BD448 *)position;
        lifetime = zap_lifetime_frames_daxx_us;
        *(s32 *)(pvars + 0x10) = lifetime;
        if (owner->oclass == 0x1BF6) {
            *(s32 *)(pvars + 0x10) = lifetime * 10;
        }
        *(s32 *)(pvars + 0x1C) = pattern;
        *(f32 *)(pvars + 0x14) = 1.0f / (f32)*(s32 *)(pvars + 0x10);
        moby->rotation.x = func_0037E2A8();
        moby->rotation.y = func_0037E2A8();
        moby->rotation.z = func_0037E2A8();
        *(f32 *)(pvars + 0x0) = func_0037E2A8();
        *(f32 *)(pvars + 0x4) = func_0037E2A8();
        *(f32 *)(pvars + 0x8) = func_0037E2A8();
        for (i = 0; i < 3; i++) {
            zap_path_rebuild_timers_us[*(s32 *)(pvars + 0x60)].h[i] = -1;
            zap_path_rebuild_periods_daxx_us[*(s32 *)(pvars + 0x60)].h[i] = 5;
        }
        moby->state = 0;
    }
    return moby;
}
/* localdecomp:end func_L05_003BB4D8 */
