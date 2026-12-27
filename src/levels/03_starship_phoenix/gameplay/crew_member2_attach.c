#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/crew_member2_attach.h"
#include "vu0.h"
#include "structs/moby.h"

typedef struct {
    /* 0x000 */ char pad[0x120];
    /* 0x120 */ int idx;
} CrewMember2AttachVars;
typedef struct {
    /* 0x00 */ char pad[0x68];
    /* 0x68 */ CrewMember2AttachVars *p;
} CrewMember2AttachMoby;

/* localdecomp:start func_L03_003B27D0 */
extern char *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern float kerwan_boss_jet_min_speed;
__asm__(".extern D_001DE980_sda, 4");
extern float crew_member2_attach_offset_y[4];
__asm__(".extern D_L03_001DE984, 16");
extern float crew_member2_attach_offset_z[4];
__asm__(".extern D_L03_001DE988, 16");
void moby_point_local(void *, void *, float, float, float);
/* Keeps the moby attached to the moby indexed at pvars+0x120: copies its rotation and places
   this one at a fixed offset in its space. */
void crew_member2_attach(CrewMember2AttachMoby *moby) {
    struct Moby *parent = moby_array + (moby->p->idx << 8);
    *(vu0_q *)&((struct Moby *)moby)->rotation = *(vu0_q *)&parent->rotation;
    moby_point_local(parent, (char *)moby + 0x10, kerwan_boss_jet_min_speed, crew_member2_attach_offset_y[0], crew_member2_attach_offset_z[0]);
}
/* localdecomp:end func_L03_003B27D0 */
