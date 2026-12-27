#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/camera_types.h"

/* localdecomp:start func_L01_003D1188 */
extern u16 *moby_groups_us[];
extern u8 *moby_array_base_veldin_us[] __attribute__((section(".sdata")));
extern u8 *D_L01_001E009C_003D1188;
extern s32 moby_group_total_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ s32 child_index;
} RideThinGroupVarsView;

__asm__(".extern D_L01_001E00D8, 4");
__asm__(".extern D_L01_001E009C_003D1188, 4");
static inline s32 state_003D2B50(struct Moby *m) { return m->state; }
/*
 * Counts the group members still alive. When there are more than the number, at progress set by
 * the keys it either fires a shot at the first eligible member or, once late, deals a member's
 * linked moby 9999 damage.
 */
void ride_thin_group_us(void *owner, struct RideFireRecord *state)
{
    extern Callbacks *class_vtable_get(s32, s32, s32);
    extern s32 timer_tick_us(s32 *);
    extern void damage_queue_add_unpushed(u8 *, void *, s32, u8 *, f32);
    extern void ride_fire_shot_us(u8 *, struct RideFireRecord *, void *);
    struct RideThinGroupRecord *s=state;
    u16 *p=moby_groups_us[s->moby_group_index];
    s32 count=0;
    s32 index;
    f32 *thresholds;
    s32 child_index;
    u8 *child;
    s32 status;
    struct Moby *m;
    Callbacks *vt;
    for (; (s->moby_group_index&255)!=255 && s->moby_group_index<=moby_group_total_us && p &&
         ((s16)p[-1]>=0 || p==moby_groups_us[s->moby_group_index]); p++) {
        m=(struct Moby *)(moby_array_base_veldin_us[0]+((*p&0x7FFF)<<8));
        if (!m) break;
        status=state_003D2B50((u8 *)m);
        if (status==254) continue;
        if (status==253) continue;
        if (s->unk_40!=-1) {
            vt=class_vtable_get(m->oclass,1,28);
            if (!vt || vt->test(m)) continue;
        }
        count++;
    }
    s->alive=count;
    if (!count || count<=s->unk_E4) return;
    if (s->timer!=0 && !timer_tick_us(&s->timer) &&
        (s->timer>=26 || s->unk_30<s->unk_E0)) return;
    thresholds=(f32 *)&s->unk_44[140];
    index=5-s->alive;
    if (s->unk_30<*(f32 *)((s32)thresholds+(index<<2))) {
        s->timer=6;
        return;
    }
    goto dispatch;
kill_child:
    child=D_L01_001E009C_003D1188+(child_index<<8);
    damage_queue_add_unpushed(child,owner,0x10001,child+0x10,9999.0f);
    return;
dispatch:
    if ((index<4 && *(f32 *)((s32)thresholds+((index+1)<<2))<=s->unk_30) || 0.95f<s->unk_30) {
        for (p=moby_groups_us[s->moby_group_index]; (s->moby_group_index&255)!=255 &&
             s->moby_group_index<=moby_group_total_us && p &&
             ((s16)p[-1]>=0 || p==moby_groups_us[s->moby_group_index]); p++) {
            m=(struct Moby *)((s32)moby_array_base_veldin_us[0]+((*p&0x7FFF)<<8));
            if (!m) return;
            status=state_003D2B50((u8 *)m);
        if (status==254) continue;
        if (status==253) continue;
            if (s->unk_40!=-1) {
                vt=class_vtable_get(m->oclass,1,28);
                if (!vt || vt->test(m)) continue;
            }
            child_index=((RideThinGroupVarsView *)m->pvar)->child_index;
            if (child_index!=-1) goto kill_child;
        }
    } else {
        for (p=moby_groups_us[s->moby_group_index]; (s->moby_group_index&255)!=255 &&
             s->moby_group_index<=moby_group_total_us && p &&
             ((s16)p[-1]>=0 || p==moby_groups_us[s->moby_group_index]); p++) {
            m=(struct Moby *)((s32)moby_array_base_veldin_us[0]+((*p&0x7FFF)<<8));
            if (!m) break;
            status=state_003D2B50((u8 *)m);
        if (status==254) continue;
        if (status==253) continue;
            if (s->unk_40!=-1) {
                vt=class_vtable_get(m->oclass,1,28);
                if (!vt || vt->test(m)) continue;
            }
            ride_fire_shot_us(owner,state,m);
            break;
        }
        s->timer=80;
    }
}
/* localdecomp:end func_L01_003D1188 */
