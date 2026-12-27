#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"
#include "structs/hero.h"

typedef struct {
    u8 pad0[0x740];
    f32 unk_740;
    f32 unk_744;
    u8 pad748[0x25C0 - 0x748];
    u8 *body_moby;
    s32 state;
} S_4B8BB0;

/* localdecomp:start func_L02_004B8BB0 */
extern struct Hero hero;
extern void moby_wobble(u8 *, f32 *, f32 *, f32, f32, f32);

/* In hero states 0x81 and 0x50, wobbles the body moby from side to side (moby_wobble). */
void hero_body_wobble_update(void) {
    S_4B8BB0 *ratchet = &hero;
    if (ratchet->state != 0x81 && ratchet->state != 0x50) {
        return;
    }
    moby_wobble(ratchet->body_moby, &ratchet->unk_740, &ratchet->unk_744, 0.1745329252f, 0.0314159265f, 0.0418879057f);
}
/* localdecomp:end func_L02_004B8BB0 */
