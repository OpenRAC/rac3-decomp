#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D2B50 (src/levels/shared/L01_003D0D48.c). */
#include "common.h"
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L01_003D1188 */
typedef struct { u8 pad[8]; s32 (*test)(u8 *); } Callbacks_003D2B50;
extern u16 *moby_groups_us[];
extern u8 *moby_array_base_veldin_us[] __attribute__((section(".sdata")));
extern u8 *D_L01_001E009C_003D1188;
extern s32 moby_group_total_us;
__asm__(".extern D_L01_001E00D8, 4");
__asm__(".extern D_L01_001E009C_003D1188, 4");
static inline s32 state_003D2B50(u8 *m) { return m[0x20]; }
void ride_thin_group(void *owner, void *state)
{
    extern Callbacks_003D2B50 *class_vtable_get(s32, s32, s32);
    extern s32 func_00388398(s32 *);
    extern void damage_queue_add_unpushed(u8 *, void *, s32, u8 *, f32);
    extern void ride_fire_shot(u8 *, u8 *, void *);
    u8 *s=state;
    u16 *p=moby_groups_us[*(s32 *)(s+0x2C)];
    s32 count=0;
    s32 index;
    f32 *thresholds;
    s32 child_index;
    u8 *child;
    s32 status;
    u8 *m;
    Callbacks_003D2B50 *vt;
    for (; (*(s32 *)(s+0x2C)&255)!=255 && *(s32 *)(s+0x2C)<=moby_group_total_us && p &&
         ((s16)p[-1]>=0 || p==moby_groups_us[*(s32 *)(s+0x2C)]); p++) {
        m=(u8 *)((s32)moby_array_base_veldin_us[0]+((*p&0x7FFF)<<8));
        if (!m) break;
        status=state_003D2B50(m);
        if (status==254) continue;
        if (status==253) continue;
        if (*(s32 *)(s+0x40)!=-1) {
            vt=class_vtable_get(*(s16 *)(m+0xAA),1,28);
            if (!vt || vt->test(m)) continue;
        }
        count++;
    }
    *(s32 *)(s+0xE8)=count;
    if (!count || count<=*(s32 *)(s+0xE4)) return;
    if (*(s32 *)(s+0xEC)!=0 && !func_00388398((s32 *)(s+0xEC)) &&
        (*(s32 *)(s+0xEC)>=26 || *(f32 *)(s+0x30)<*(f32 *)(s+0xE0))) return;
    thresholds=(f32 *)(s+0xD0);
    index=5-*(s32 *)(s+0xE8);
    if (*(f32 *)(s+0x30)<*(f32 *)((s32)thresholds+(index<<2))) {
        *(s32 *)(s+0xEC)=6;
        return;
    }
    goto dispatch;
kill_child:
    child=D_L01_001E009C_003D1188+(child_index<<8);
    damage_queue_add_unpushed(child,owner,0x10001,child+0x10,9999.0f);
    return;
dispatch:
    if ((index<4 && *(f32 *)((s32)thresholds+((index+1)<<2))<=*(f32 *)(s+0x30)) || 0.95f<*(f32 *)(s+0x30)) {
        for (p=moby_groups_us[*(s32 *)(s+0x2C)]; (*(s32 *)(s+0x2C)&255)!=255 &&
             *(s32 *)(s+0x2C)<=moby_group_total_us && p &&
             ((s16)p[-1]>=0 || p==moby_groups_us[*(s32 *)(s+0x2C)]); p++) {
            m=(u8 *)((s32)moby_array_base_veldin_us[0]+((*p&0x7FFF)<<8));
            if (!m) return;
            status=state_003D2B50(m);
        if (status==254) continue;
        if (status==253) continue;
            if (*(s32 *)(s+0x40)!=-1) {
                vt=class_vtable_get(*(s16 *)(m+0xAA),1,28);
                if (!vt || vt->test(m)) continue;
            }
            child_index=*(s32 *)(*(u8 **)(m+0x68)+0x50);
            if (child_index!=-1) goto kill_child;
        }
    } else {
        for (p=moby_groups_us[*(s32 *)(s+0x2C)]; (*(s32 *)(s+0x2C)&255)!=255 &&
             *(s32 *)(s+0x2C)<=moby_group_total_us && p &&
             ((s16)p[-1]>=0 || p==moby_groups_us[*(s32 *)(s+0x2C)]); p++) {
            m=(u8 *)((s32)moby_array_base_veldin_us[0]+((*p&0x7FFF)<<8));
            if (!m) break;
            status=state_003D2B50(m);
        if (status==254) continue;
        if (status==253) continue;
            if (*(s32 *)(s+0x40)!=-1) {
                vt=class_vtable_get(*(s16 *)(m+0xAA),1,28);
                if (!vt || vt->test(m)) continue;
            }
            ride_fire_shot(owner,state,m);
            break;
        }
        *(s32 *)(s+0xEC)=80;
    }
}
/* localdecomp:end func_L01_003D1188 */
