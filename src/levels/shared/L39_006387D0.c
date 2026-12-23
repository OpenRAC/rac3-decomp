#include "common.h"

/* localdecomp:start func_L39_006387D0 */
extern void func_0038CE20(void *, void *, f32);

/* Scales the hero's motion by factor: the four velocity vectors and the speed at +0xFB4. A
   factor of 0 stops him. */
void func_L39_006387D0(u8 *hero, f32 factor) {
    func_0038CE20(hero + 320, hero + 320, factor);
    func_0038CE20(hero + 336, hero + 336, factor);
    func_0038CE20(hero + 288, hero + 288, factor);
    func_0038CE20(hero + 400, hero + 400, factor);
    *(f32 *)(hero + 4020) *= factor;
}
/* localdecomp:end func_L39_006387D0 */
