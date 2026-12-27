#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/crew_member5_attach.h"
#include "vu0.h"
#include "structs/moby.h"


typedef struct {
    /* 0x000 */ char pad[0x120];
    /* 0x120 */ int idx;
} CrewMember5AttachVars;


/* localdecomp:start func_L03_003B2B30 */
extern char *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern float kerwan_boss_jet_end_size;
__asm__(".extern D_001DE990_sda, 4");
extern float crew_member5_attach_offset_y[4];
__asm__(".extern D_L03_001DE994, 16");
extern float crew_member5_attach_offset_z[4];
__asm__(".extern D_L03_001DE998, 16");
void moby_point_local(void *, void *, float, float, float);
/* Keeps the moby attached to the moby indexed at pvars+0x120: copies its rotation and places
   this one at a fixed offset in its space. */
void crew_member5_attach(struct Moby *moby) {
    char *parent = moby_array + (((CrewMember5AttachVars *)moby->pvar)->idx << 8);
    *(vu0_q *)&((struct Moby *)moby)->rotation = *(vu0_q *)&((struct Moby *)parent)->rotation.z;
    moby_point_local(parent, &moby->position, kerwan_boss_jet_end_size, crew_member5_attach_offset_y[0], crew_member5_attach_offset_z[0]);
}
/* localdecomp:end func_L03_003B2B30 */


