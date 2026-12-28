#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
extern s32 D_L01_001D6740_003D8840;
extern u8 D_L01_001E24B0_003D8840[] __attribute__((section(".sdata")));

/* localdecomp:start func_L01_003D8840 */
#include "vu0.h"
typedef vu0_v4 V_003DA3F0;
extern s32 D_L01_001D673C_003D8840;
extern s32 D_L01_001D67B0_003D8840;
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern s32 D_L01_001DDBF0_003D8840;
extern vu0_v4 D_L01_001E2A40_003D8840;
__asm__(".extern D_L01_001DDBF0_003D8840, 4");
/* Turns an enemy into the Qwack-O-Blitzer's duck: spawns a class 0x1D3E moby where the enemy
   stands, sets up its V5 duck swarm, orients it to local gravity, counts the kill and removes the
   enemy. Returns the duck, or 0 if no moby slot was free. */
u8 *blitzer_duck_spawn_us(struct Moby *old) {
    extern u8 *moby_spawn_us(s32,s32);
    extern f32 rand_range_us(f32,f32);
    extern void duck_v5_clear(void);
    extern void duck_v5_spawn_us(void *);
    extern void skill_point_award(s32);
    extern void gravity_up(void *,void *);
    extern void vec_set_length_us(void *,void *,f32);
    extern void vec3_cross_us(void *,void *,void *);
    extern void mat4_from_mat3_us(void *,void *);
    extern void matrix_to_angles_us(void *,void *);
    extern void moby_killed_us(void *,s32,s32);
    extern u8 *moby_damage_record_us(u8 *);
    extern void moby_remove_us(u8 *);
    extern void moby_set_state(u8 *,s32,s32);
    extern void moby_update_bounds_us(void *);
    V_003DA3F0 a,b,c;
    f32 matrix[16] __attribute__((aligned(16)));
    u8 *obj=moby_spawn_us(0x1D3E,0x100);
    struct BlitzerDuckVars *v;
    u8 *h;
    u8 *rotation;
    s32 i;
    if (obj) {
        obj[0x30]=127; ((struct Moby *)obj)->draw_dist=127; obj[0x31]=1;
        ((struct Moby *)obj)->position=old->position;
        v=((struct Moby *)obj)->pvar;
        v->unk_00=rand_range_us(4.0f,5.5f);
        v->unk_04=rand_range_us(5.5f,6.5f);
        ((struct Moby *)obj)->glow_color=0x80808080;
        ((struct Moby *)obj)->scale=((struct BlitzerDuckSpawnRecord *)((struct Moby *)obj)->pclass)->unk_24*0.7f;
        v->unk_08=rand_range_us(DEG_TO_RAD(75.0f) * NTSC_FRAME_TIME,DEG_TO_RAD(200.0f) * NTSC_FRAME_TIME);
        v->unk_24=-1;
        v->unk_30=-1;
        v->unk_3C=0;
        *(s32 *)D_L01_001E24B0_003D8840=60;
        D_L01_001DDBF0_003D8840=0;
        duck_v5_clear();
        for(i=63;i>=0;i--) duck_v5_spawn_us(&a);
        if(level_current_us==5 && old->oclass==0x19DB) {
            if(++D_L01_001D67B0_003D8840>=15) skill_point_award(7);
        }
        if(D_L01_001D6740_003D8840 || D_L01_001D673C_003D8840) {
            gravity_up(obj+0x10,&a);
            rotation=obj+0xF0;
            vec_set_length_us(&a,&a,-1.0f);
            vec_sub_ba(&b,&D_L01_001E2A40_003D8840,obj+0x10);
            vec_set_length_us(&b,&b,1.0f);
            vec3_cross_us(&b,&b,&a);
            vec3_cross_us(&c,&b,&a);
            ((struct Moby *)obj)->matrix[0]=c;
            ((struct Moby *)obj)->matrix[1]=b;
            ((struct Moby *)obj)->matrix[2]=a;
            ((struct Moby *)obj)->rotation=((struct Moby *)obj)->position;
            mat4_from_mat3_us(matrix,obj+0xC0);
            matrix_to_angles_us(matrix,rotation);
        }
        v->unk_48=0;
        v->unk_4C=10;
        if(((struct Moby *)obj)->mode_flags&0x1000) moby_killed_us(old,0,3);
        h=moby_damage_record_us((u8 *)old);
        if(h && h[0xE]==1) h[0xE]=2;
        else moby_remove_us((u8 *)old);
        v->unk_28=0;
        v->unk_20=3000;
        ((struct Moby *)obj)->collision=((struct BlitzerDuckSpawnRecord *)((struct Moby *)obj)->pclass)->collision;
        moby_set_state(obj,0,-1);
        if(obj[0x43]!=1) moby_anim_blend_us(obj,1,0,0);
        moby_update_bounds_us(obj);
    }
    return obj;
}
/* localdecomp:end func_L01_003D8840 */
