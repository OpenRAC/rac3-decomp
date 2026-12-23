#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/render/light_pieces_regather.h"

/* localdecomp:start func_L01_004250A0 */
extern void light_pieces_gather(void *);
extern void light_pieces_regather(void *);

extern void light_pieces_release();
/* Releases a point light's old lists of the world pieces in its reach and gathers them again. */
void light_pieces_regather(void *light_index) {
    light_pieces_release(light_index);
    light_pieces_gather(light_index);
}
/* localdecomp:end func_L01_004250A0 */
