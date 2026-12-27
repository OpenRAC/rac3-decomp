#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_moby_records.h"

/* localdecomp:start func_L01_003BACE8 */
extern u8 D_L01_002BB0F0_003BACE8[];
extern u8 camera_transform_us[];
extern s32 *class_vtable_get(s32,s32,s32);
extern void moby_set_state(void *,s32,s32);
extern void moby_sounds_stop(void *,s32);
extern f32 vec_distance_squared(void *,void *);
extern void moby_ground_probe(void *);

/* Steps a moby state machine: state 0 calls a handler from an allocated record, state 2 triggers
 * `moby_ground_probe` when the hero is near, state 3 times out after 0x259 frames, and state 1 resets
 * flags and stops its sounds. */
void explosion_controller_update_us(struct ClassL01_003bace8Record *a0) {
    s32 *r;
    s32 h;
    switch(a0->state) {
    case 0:
        r=class_vtable_get(0x194C,0,4);
        if(r!=0)((void (*)(void *,void *))r[0])(a0,D_L01_002BB0F0_003BACE8);
        goto trans;
    case 2:
        if(a0->in_view!=0) {
            if(vec_distance_squared(camera_transform_us,&a0->position)<1024.0f) {
                moby_ground_probe(a0);
                a0->shadow_range=30;
            }
        }
        break;
    case 3:
        h=a0->state_time+1;
        a0->state_time=h;
        if((u16)h<0x259)break;
trans:
        moby_set_state(a0,1,-1);
    case 1:
        a0->collision=0;
        a0->mode_flags=(a0->mode_flags|0x41)&0xEFFF;
        moby_sounds_stop(a0,1);
        a0->mode_flags|=2;
        break;
    }
}
/* localdecomp:end func_L01_003BACE8 */
