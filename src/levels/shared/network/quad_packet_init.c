#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x18];
    f32 f18;
} SkillPointCrate;
typedef void (*Fn_33CA98)(u8 *);


/* localdecomp:start func_L01_0033E040 */
/* Fills a textured quad packet with defaults: a unit square's four corners, matching texture
   coordinates, clamp 0 and the alpha word 0xFF9000000260. */
void quad_packet_init(u8 *packet)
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
/* localdecomp:end func_L01_0033E040 */
