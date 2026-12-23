#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_002F9858 */
void bomb_update_us(char *object)
{
    extern void bomb_update_underwater_us(char *);
    extern void bomb_update_flight_us(char *);
    extern float func_00389380(float, float);
    extern void bomb_update_tint_us(char *);
    extern void vec_copy_unless_flag(char *, char *);
    extern void carry_vector_if_platform(char *, char *);
    extern void bomb_blast_update_us(char *);
    char *moby = object;
    unsigned char mode = *(unsigned char *)(moby + 32);
    char *vars = *(char **)(moby + 104);
    float result;

    switch (mode) {
    case 0:
        if (*(int *)(vars + 20) != 0) {
            bomb_update_underwater_us(moby);
        } else {
            bomb_update_flight_us(moby);
        }
        result = func_00389380(*(float *)(moby + 240), 0.03490658849477768f);
        *(float *)(moby + 240) = result;
        result = func_00389380(*(float *)(moby + 244), 0.13089969754219055f);
        *(float *)(moby + 244) = result;
        bomb_update_tint_us(moby);
        break;
    case 1:
        vec_copy_unless_flag((char *)(moby + 16), (char *)(moby + 16));
        carry_vector_if_platform(vars, vars);
        bomb_blast_update_us(moby);
        break;
    }
}
/* localdecomp:end func_L01_002F9858 */
