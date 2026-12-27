#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_0034E5E0 */
__asm__(".extern D_L01_001DD478, 4");
__asm__(".extern D_L01_001DD47C, 4");
__asm__(".extern D_L01_001DD480, 4");
__asm__(".extern D_L01_001DD484, 4");
__asm__(".extern D_L01_001DD488, 4");
extern s32 lightning_bolt_short_core_alpha_us;
extern s32 lightning_bolt_long_core_alpha_us;
extern s32 lightning_bolt_short_glow_alpha_us;
extern s32 lightning_bolt_long_glow_alpha_us;
extern f32 lightning_bolt_scroll_speed_us;
extern void random_point_near_us(s32, unsigned long);
extern void lightning_bolt_ribbon_draw(u8 *bolt, s32 line, s32 core_alpha, s32 glow_alpha, s32 points);

/*
 * Scrolls the ribbons' u, then draws each of the bolt's two lines as two added ribbons, a core and
 * a glow in the bolt's colour.
 */
void lightning_bolt_draw_us(struct Moby *bolt)
{
    struct LightningBoltRecord2 *vars = bolt->pvar;
    f32 u;

    /* u scrolls 0.2 a frame (`lightning_bolt_scroll_speed_us`), wrapping by 8 */
    u = vars->unk_14 - lightning_bolt_scroll_speed_us;
    vars->unk_14 = u;
    if (u <= -8.0f) {
        vars->unk_14 = u + 8.0f;
    }
    random_point_near_us(0x47, 0x51001);
    /* the core at alpha 0x80, the glow at 0x40; the first line of 10 points, the second of 20 */
    lightning_bolt_ribbon_draw((u8 *)bolt, vars->line_0, lightning_bolt_short_core_alpha_us, lightning_bolt_short_glow_alpha_us, 10);
    lightning_bolt_ribbon_draw((u8 *)bolt, vars->line_4, lightning_bolt_long_core_alpha_us, lightning_bolt_long_glow_alpha_us, 20);
}
/* localdecomp:end func_L01_0034E5E0 */
