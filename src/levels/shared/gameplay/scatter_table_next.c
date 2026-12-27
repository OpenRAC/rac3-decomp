#include "common.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/render_types.h"


/* localdecomp:start func_L12_003D5A20 */
extern int scatter_table_index;
extern float scatter_table[];
/* Returns the next value from a table of 44 numbers, stepping and wrapping the index; used to
   scatter the explosion particles. */
float scatter_table_next(void) {
    scatter_table_index = (scatter_table_index + 1) % 44;
    return scatter_table[scatter_table_index];
}
/* localdecomp:end func_L12_003D5A20 */
