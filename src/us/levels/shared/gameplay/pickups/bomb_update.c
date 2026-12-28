#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_002F9858 */
void bomb_update_us(char *object)
{
    extern void bomb_update_underwater_us(struct Moby *);
    extern void bomb_update_flight_us(struct Moby *);
    extern float angle_add_us(float, float);
    extern void bomb_update_tint_us(struct Moby *);
    extern void vec_copy_unless_flag(char *, char *);
    extern void carry_vector_if_platform(struct BombVars *, struct BombVars *);
    extern void bomb_blast_update_us(struct Moby *);
    struct Moby *moby = object;
    unsigned char mode = moby->state;
    struct BombVars *vars = moby->pvar;
    float result;

    switch (mode) {
    case 0:
        if (vars->landed != 0) {
            bomb_update_underwater_us(moby);
        } else {
            bomb_update_flight_us(moby);
        }
        result = angle_add_us(moby->rotation.x, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
        moby->rotation.x = result;
        result = angle_add_us(moby->rotation.y, DEG_TO_RAD(7.5f));
        moby->rotation.y = result;
        bomb_update_tint_us(moby);
        break;
    case 1:
        vec_copy_unless_flag(&moby->position, &moby->position);
        carry_vector_if_platform(vars, vars);
        bomb_blast_update_us(moby);
        break;
    }
}
/* localdecomp:end func_L01_002F9858 */
