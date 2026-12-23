#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_exit_fade_hero.h"

/* declared by functions of L33_003BD2E8.c, which this file was cut from */
extern void vidcomic_exit_request_completion();
extern void vidcomic_exit_wait_after_fade(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* declared by functions of L33_003BD6C8.c, which this file was cut from */
extern void moby_set_state(u8 *, s32, s32);
extern s32 moby_state_entered(void);
extern s32 timer_tick(u8 *);

/* localdecomp:start func_L33_003BD828 */
__asm__(".extern D_L33_001DF174, 4");
__asm__(".extern D_L33_001DF168, 4");
__asm__(".extern D_L33_001DF164_3BD828, 4");
__asm__(".extern D_L33_001DF178, 4");
__asm__(".extern D_L33_001E2130, 16");
__asm__(".extern D_L33_001DEDC8, 16");
__asm__(".extern D_L33_001E2288, 16");
typedef struct {
    u8 p0[0x10];
    f32 x, y, z;
    u8 p1c[0x23 - 0x1C];
    u8 alpha;
    u8 *cls;
    u8 p28[4];
    f32 scale;
    u8 p30[4];
    u16 flags;
    u8 p36[0x48 - 0x36];
    s32 f48;
    u8 p4c[0x68 - 0x4C];
    s32 *v;
} VidcomicExitMoby;
extern s32 vidcomic_exit_fade_frames;
extern f32 vidcomic_exit_light_size;
extern s32 vidcomic_exit_colour;
extern s32 vidcomic_exit_burst_timer;
extern u8 D_L33_001DEDC8;
extern u8 D_L33_001E2130;
extern u8 vidcomic_exit_sparkle_emitter;
extern u8 vidcomic_exit_hero_volume_table[];
extern u8 hero[];
extern s32 moby_state_entered(void);
extern void particle_emitter_update(void *, void *);
extern void vidcomic_light_update(void *, void *, s32, f32, f32);
extern void moby_volume_table_build(void *, void *);
extern s32 timer_tick(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* State 2: fades out the hero, his attached moby and itself while the timer runs, updating the
   particle emitter. At a set tick it also places a burst on the hero, and when the timer ends it
   goes to state 3. */
void vidcomic_exit_fade_hero(u8 *moby) {
    VidcomicExitMoby *self = (VidcomicExitMoby *)moby;
    s32 *pvars = self->v;
    f32 fade;
    s32 alpha;
    VidcomicExitMoby *attached;
    u8 *ratchet;
    if (((s32 (*)(u8 *))moby_state_entered)(moby)) {
        pvars[5] = vidcomic_exit_fade_frames;
        self->f48 = 0;
    }
    if (D_L33_001DEDC8) {
        particle_emitter_update(&D_L33_001E2130, moby);
    }
    fade = (f32)pvars[5] / (f32)vidcomic_exit_fade_frames;
    ratchet = hero;
    alpha = (s32)(fade * 128.0f);
    (*(VidcomicExitMoby **)(ratchet + 0x25C0))->alpha = alpha;
    (*(VidcomicExitMoby **)(ratchet + 0x25C0))->flags |= 8;
    self->alpha = alpha;
    self->flags |= 8;
    attached = *(VidcomicExitMoby **)(ratchet + 0x1B24);
    if (attached) {
        attached->alpha = alpha;
        (*(VidcomicExitMoby **)(ratchet + 0x1B24))->flags |= 8;
    }
    vidcomic_light_update(moby + 0x10, pvars + 2, vidcomic_exit_colour, fade * vidcomic_exit_light_size, 0.0f);
    if (pvars[5] == vidcomic_exit_burst_timer) {
        moby_volume_table_build(*(void **)(ratchet + 0x25C0), vidcomic_exit_hero_volume_table);
        particle_emitter_update(&vidcomic_exit_sparkle_emitter, moby);
    }
    if (timer_tick((u8 *)(pvars + 5))) {
        moby_set_state(moby, 3, -1);
    }
}
/* localdecomp:end func_L33_003BD828 */
