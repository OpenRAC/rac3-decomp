#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004B0EE0 */
extern s16 ship_sequence_skip_request[];

/* Asks the playing departure sequence to skip (sets the halfword at +0x26 of its state). */
void ship_sequence_skip(void) {
    ship_sequence_skip_request[0] = 1;
}
/* localdecomp:end func_L01_004B0EE0 */
