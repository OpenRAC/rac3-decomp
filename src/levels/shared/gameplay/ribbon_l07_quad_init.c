#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_003DCAD8 */
/* Fills the fixed parts of a ribbon quad packet: the four corner positions, their texture
   coordinates and two GS register words. */
void ribbon_l07_quad_init(u8 *packet)
{
    *(unsigned long *)(packet + 128) = 0xFF9000000260;
    *(unsigned long *)(packet + 112) = 0;
    *(f32 *)(packet + 80) = 0.0f;
    *(f32 *)(packet + 84) = 0.0f;
    *(f32 *)(packet + 88) = 1.0f;
    *(f32 *)(packet + 92) = 0.0f;
    *(f32 *)(packet + 96) = 0.0f;
    *(f32 *)(packet + 100) = 1.0f;
    *(f32 *)(packet + 104) = 1.0f;
    *(f32 *)(packet + 108) = 1.0f;
    *(f32 *)(packet + 8) = -1.0f;
    *(f32 *)(packet + 24) = 1.0f;
    *(f32 *)(packet + 40) = -1.0f;
    *(f32 *)(packet + 56) = 1.0f;
    *(f32 *)(packet + 4) = -1.0f;
    *(f32 *)(packet + 36) = 1.0f;
    *(f32 *)(packet + 52) = 1.0f;
    *(f32 *)(packet + 0) = 0.0f;
    *(f32 *)(packet + 16) = 0.0f;
    *(f32 *)(packet + 32) = 0.0f;
    *(f32 *)(packet + 48) = 0.0f;
    *(f32 *)(packet + 12) = 1.0f;
    *(f32 *)(packet + 28) = 1.0f;
    *(f32 *)(packet + 20) = -1.0f;
    *(f32 *)(packet + 44) = 1.0f;
    *(f32 *)(packet + 60) = 1.0f;
}
/* localdecomp:end func_L07_003DCAD8 */
