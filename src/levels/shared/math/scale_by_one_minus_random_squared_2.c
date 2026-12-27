#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"


/* localdecomp:start func_L39_005B4510 */
extern float scale_by_one_minus_random_squared_mp(float scale);
extern int mp_rand(void);

/* from rac2-decomp's func_L02_0031E918, renamed */
float scale_by_one_minus_random_squared_mp(float scale)
{
  float r = ((float) (0xFFF & (mp_rand() >> 16))) * (1.0f / 4096.0f);
  float new_var;
  new_var = r * r;
  new_var = 1.0f - new_var;
  return new_var * scale;
}
/* localdecomp:end func_L39_005B4510 */
