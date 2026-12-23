#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L31_003A53F8 */
typedef struct {
    char pad0[0x1C8];
    int mode;
} Vars;

typedef struct {
    char pad0[0x10];
    float x;
    float y;
    float z;
    char pad1C[0x68 - 0x1C];
    Vars *vars;
} Moby;

typedef struct {
    char pad0[0x80];
    float pos[4];
} Player;

extern Player hero;
extern float vidcomic_enemy_idle_sight_range;
extern float vidcomic_enemy_sight_range;
extern int vidcomic_enemy_is_facing(void *, float *);

/* Returns 1 if the hero is within range of the moby in x and z and the moby is facing that way.
   The range depends on the enemy's behavior mode. */
int vidcomic_enemy_sees_hero(Moby *moby) {
    float range;

    if (moby->vars->mode == 2) {
        range = vidcomic_enemy_idle_sight_range;
    } else {
        range = vidcomic_enemy_sight_range;
    }
    if (fabs_asm(moby->x - hero.pos[0]) < range &&
        fabs_asm(moby->z - hero.pos[2]) < range &&
        vidcomic_enemy_is_facing(moby, hero.pos) != 0) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L31_003A53F8 */
