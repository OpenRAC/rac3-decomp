#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "structs/annihilation_nation_records.h"
#include "common.h"
#include "structs/moby.h"
#include "vu0.h"
#include "vu0.h"
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void moby_point_position_us(void *, s32, void *);
#include "vu0.h"
extern s32 rand_int_us(s32, s32);
#include "vu0.h"
#include "vu0.h"
#include "structs/weapons_types.h"


/* localdecomp:start func_L07_003AF740 */
#include "vu0.h"
extern u8 *annihilation_moby_base_us;
extern s32 annihilation_last_group_id_us;
extern s16 *annihilation_group_members_us[];
/* Releases the queued enemies from the spawner's group: places each idle one 2 units out from a
   point 2.5 below joint 1 (the second kind 3 higher), turning the direction by 90 degrees each
   time, faces it, and records it in one of two lists in pvars by kind. */
void enemy_spawner_release_us(struct Moby *self) {
    extern void moby_point_position_us(void *, s32, void *);
    extern s32 arena_enemy_group_id(void *, s32);
    extern struct EnemySpawnerReleaseGroupBlock *enemy_group_block(void *);
    extern s32 rand_int_us(s32, s32);
    extern s32 arena_wave_type_group(s32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern f32 angle_add_us(f32, f32);
    extern void arena_call_moby_callback(void *, void *);
    extern f32 fast_atan2_us(f32, f32);
    EnemySpawnerReleaseEnemySpawnerVars *vars=self->pvar;
    vu0_v4 pos, delta;
    f32 angle0, angle1;
    u8 **group=vars->group;
    u8 **out;
    s32 n;
    s32 clear=3;
    s32 *slot=(s32 *)(group+3);
    s16 *list;
    struct EnemySpawnerReleaseRecord *m;
    struct EnemySpawnerReleaseGroupBlock *state;
    f32 *angle;
    s32 i;
    do { *slot=0; clear--; slot--; } while(clear>=0);
    moby_point_position_us(self,1,&pos);
    out=group;
    n=0;
    pos.z += -2.5f;
    angle0=angle1=self->rotation.z;
    for(i=0;i<7;i++) {
        if (vars->counts[i]) {
            list=annihilation_group_members_us[arena_enemy_group_id(vars->owner,i)];
            goto test;
            do {
body:
                m=annihilation_moby_base_us+((*(u16 *)list & 0x7FFF)<<8);
                if (!m) break;
                if(m->unk_20==1) {
                    state=enemy_group_block(m);
                    angle=0;
                    state->unk_0E=((rand_int_us(-10,10)+20));
                    state->unk_1E=0;
                    state->unk_1D=i;
                    qzero(&delta);
                    if(arena_wave_type_group(i)==1) {
                        vars->special[n]=m;
                        n++;
                        delta.z=3.0f;
                        angle=&angle0;
                    } else if(arena_wave_type_group(i)==0) {
                        *out++=m;
                        angle=&angle1;
                    }
                    delta.x=fast_cos_us(*angle)*2.0f;
                    delta.y=fast_sin_us(*angle)*2.0f;
                    *angle=angle_add_us(*angle,1.5707963705062866f);
                    vec_add_ab(&m->unk_10,&pos,&delta);
                    arena_call_moby_callback(state->callback,m);
                    m->angle=fast_atan2_us(((struct EnemySpawnerReleaseVars *)*(u8 **)vars)->unk_10-m->unk_10.x,((struct EnemySpawnerReleaseVars *)*(u8 **)vars)->unk_14-m->unk_10.y);
                    if(--vars->counts[i]==0) break;
                }
                list++;
test:
                if ((u8)arena_enemy_group_id(vars->owner,i)==255) break;
                if (arena_enemy_group_id(vars->owner,i)>annihilation_last_group_id_us) break;
                if (!list) break;
                if (list[-1]>=0) goto body;
            } while (list==annihilation_group_members_us[arena_enemy_group_id(vars->owner,i)]);
        }
    }
}
/* localdecomp:end func_L07_003AF740 */
