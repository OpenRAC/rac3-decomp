#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"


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
    struct Moby *moby = moby_ptr;
    struct CrewLeaderFollowSeatVars *pvars = moby->pvar;
    struct Moby *seat = moby_array + (pvars->moby_index << 8);
    *(f32 *)&moby->rotation.z = seat->rotation.z;
    moby_point_local(seat, &moby->position, D_001DE820_sda, crew_leader_seat_offset_y[0], crew_leader_seat_offset_z[0]);
}
/* localdecomp:end func_L03_003AF7F0 */
