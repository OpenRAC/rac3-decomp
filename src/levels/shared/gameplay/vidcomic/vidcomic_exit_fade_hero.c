#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_exit_fade_hero.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* declared by functions of L33_003BD2E8.c, which this file was cut from */
extern void moby_set_state(struct Moby *, s32, s32);

/* declared by functions of L33_003BD6C8.c, which this file was cut from */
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
extern s32 vidcomic_exit_fade_frames;
extern f32 vidcomic_exit_light_size;
extern s32 vidcomic_exit_colour;
extern s32 vidcomic_exit_burst_timer;
extern u8 D_L33_001DEDC8;
extern u8 D_L33_001E2130;
extern u8 vidcomic_exit_sparkle_emitter;
extern u8 vidcomic_exit_hero_volume_table[];
extern struct Hero hero;
extern void particle_emitter_update(void *, void *);
extern void vidcomic_light_update(void *, void *, s32, f32, f32);
extern void moby_volume_table_build(void *, void *);

/* State 2: fades out the hero, his attached moby and itself while the timer runs, updating the
   particle emitter. At a set tick it also places a burst on the hero, and when the timer ends it
   goes to state 3. */
void vidcomic_exit_fade_hero(struct Moby *moby) {
    VidcomicExitChildMoby *self = (VidcomicExitChildMoby *)moby;
    s32 *pvars = self->pvars;
    f32 fade;
    s32 alpha;
    VidcomicExitChildMoby *attached;
    struct Hero *ratchet;
    if (((s32 (*)(u8 *))moby_state_entered)(moby)) {
        pvars[5] = vidcomic_exit_fade_frames;
        self->unk_48 = 0;
    }
    if (D_L33_001DEDC8) {
        particle_emitter_update(&D_L33_001E2130, moby);
    }
    fade = (f32)pvars[5] / (f32)vidcomic_exit_fade_frames;
    ratchet = &hero;
    alpha = (s32)(fade * 128.0f);
    ratchet->body_moby->opacity = alpha;
    ratchet->body_moby->mode_flags |= 8;
    self->alpha = alpha;
    self->flags |= 8;
    attached = ratchet->vidcomic_weapon_moby;
    if (attached) {
        attached->alpha = alpha;
        ((VidcomicExitChildMoby *)ratchet->vidcomic_weapon_moby)->flags |= 8;
    }
    vidcomic_light_update(&moby->position, pvars + 2, vidcomic_exit_colour, fade * vidcomic_exit_light_size, 0.0f);
    if (pvars[5] == vidcomic_exit_burst_timer) {
        moby_volume_table_build(ratchet->body_moby, vidcomic_exit_hero_volume_table);
        particle_emitter_update(&vidcomic_exit_sparkle_emitter, moby);
    }
    if (timer_tick((u8 *)(pvars + 5))) {
        moby_set_state(moby, 3, -1);
    }
}
/* localdecomp:end func_L33_003BD828 */
