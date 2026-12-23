#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_006E0D10 */
__asm__(".extern D_L39_0024A0BC, 16");
extern void *mp_skill_squared_factor_callback;
double func_001321C8(f32);
double sqrt_wrapper(double);
double func_001319E8(double, double);
void func_00131ED8(double);

/* mp_skill_deviation_weight: (deviation) Compute the reciprocal square root weight for an
 * opponent's deviation. The matched void wrapper ends at the conversion to float. */
void mp_skill_deviation_weight(f32 deviation) {
    f32 factorSquared = ((f32 (*)(f32))mp_skill_squared_factor_callback)(deviation);
    /* The divisor 9.869605 is pi squared. */
    double weight = func_001321C8(factorSquared * 3.0f * (deviation * deviation) / 9.869605f + 1.0f);
    weight = sqrt_wrapper(weight);
    weight = func_001319E8(1.0, weight);
    func_00131ED8(weight);
}
/* localdecomp:end func_L39_006E0D10 */
