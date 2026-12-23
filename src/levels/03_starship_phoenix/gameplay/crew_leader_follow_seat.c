#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"

typedef struct { u8 pad[4]; s16 f4; u8 pad6[0x76 - 6]; s16 f76; u8 pad78[0x98 - 0x78]; s16 f98; u8 pad9A[4]; s16 f9E; } SpeechStreamState;

/* localdecomp:start func_L03_003AF7F0 */
extern char *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern f32 D_001DE820_sda;
__asm__(".extern D_001DE820_sda, 4");
extern f32 crew_leader_seat_offset_y[4];
__asm__(".extern D_L03_001DE824, 16");
extern f32 crew_leader_seat_offset_z[4];
__asm__(".extern D_L03_001DE828, 16");
void moby_point_local(void *q, void *p, f32 a, f32 b, f32 c);
/* Keeps the moby attached to the moby indexed at pvars+0x15C: copies its yaw and places this one
   at a fixed offset in its space. */
void crew_leader_follow_seat(void *moby_ptr) {
    char *moby = (char *)moby_ptr;
    char *pvars = *(char **)(moby + 0x68);
    char *seat = moby_array + (*(int *)(pvars + 0x15C) << 8);
    *(f32 *)(moby + 0xF8) = *(f32 *)(seat + 0xF8);
    moby_point_local(seat, moby + 0x10, D_001DE820_sda, crew_leader_seat_offset_y[0], crew_leader_seat_offset_z[0]);
}
/* localdecomp:end func_L03_003AF7F0 */
