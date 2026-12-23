#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L08_00308C30 (src/levels/shared/L08_00308978.c) */
#include "vu0.h"

/* localdecomp:start func_L08_00308908 */
#include "vu0.h"
typedef vu0_v4 V_00308C30;
typedef struct { f32 scale; u8 *obj; } SewerCrystalVars;
__asm__(".extern D_L08_001DC4F4_00308908, 4");
__asm__(".extern D_L08_001DC4F8_00308908, 4");
__asm__(".extern D_L08_001DC4FC_00308908, 4");
__asm__(".extern D_L08_001DC500, 4");
__asm__(".extern D_L08_001DC504, 4");
__asm__(".extern D_L08_001DC508, 4");
extern f32 D_L08_001DC4F4_00308908, D_L08_001DC4F8_00308908, D_L08_001DC4FC_00308908, sewer_crystal_scale_ease_us, sewer_crystal_start_scale_us, sewer_crystal_shrink_rate_us;
typedef struct { u8 p0[0x25C4]; s32 f25C4; u8 p1[4]; s32 f25CC; } SewerCrystalHeroView;
typedef struct { u8 p0[0x42]; u16 f42; } G_00308C30;
extern u8 D_L08_001DF080_00308908[] __attribute__((section(".sdata")));
typedef struct { u8 p0[0x464]; u8 a[1]; } CheckpointTakenMobys;
extern CheckpointTakenMobys D_L08_00234610_00308908, D_L08_00235280_00308908;
extern SewerCrystalHeroView hero_us;
extern G_00308C30 player_bolts_us;
__asm__(".extern D_001A4BE0, 16");
__asm__(".extern D_00142660, 16");
extern u8 hero_position_us[], hero_beam_target_block_us[], progress_flags_us[], moby_kill_counts_us[];
extern s32 D_001D545C_sda_00308908, level_current_us;
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_001D545C_sda_00308908, 4");
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_00388800(void *, void *);
extern f32 func_003887A0(void *);
extern void clamp_vector_length(void *, void *, f32);
extern void func_0039FE80(s32, s32, void *);
extern void message_show(s32, s32, s32);
extern void func_003BD360(void *);
void collectable_update(u8 *m) {
    SewerCrystalVars *p = *(SewerCrystalVars **)(m+0x68);
    ++*(u16 *)(m+0x96);
    switch (m[0x20]) {
    case 0:
        moby_set_state(m,1,-1);
        if (m[0x43]) func_003BE4F0(m,0,0,0);
        break;
    case 1:
        if (func_00388800(m+0x10,hero_position_us) < D_L08_001DC4F4_00308908) {
            p->scale = sewer_crystal_start_scale_us;
            *(f32 *)(m+0x48) = sewer_crystal_start_scale_us + sewer_crystal_start_scale_us;
            moby_set_state(m,2,-1);
        }
        if (m[0x31]) collectable_sparkle(m);
        break;
    case 2: {
        V_00308C30 d;
        f32 len, speed, threshold=0.12f;
        p->scale += (1.0f-p->scale)*sewer_crystal_scale_ease_us;
        *(f32 *)(m+0x48)=p->scale*2.0f;
        vec_sub_ba(&d, hero_beam_target_block_us, m+0x10);
        d.z+=0.6f;
        len=func_003887A0(&d);
        if (*(u16 *)(m+0x96)<180) {
            if (*(s32 *)(hero_beam_target_block_us+0x24F4)!=49) speed=D_L08_001DC4F8_00308908*0.016666668f*p->scale;
            else { speed=D_L08_001DC4FC_00308908*0.016666668f*p->scale; threshold=0.8f; }
        } else speed=p->scale+p->scale;
        clamp_vector_length(&d,&d,speed);
        vec_add_ab(m+0x10, m+0x10, &d);
        if (*(f32 *)(m+0x2C)>0.1f || len<threshold || len<speed) {
            *(f32 *)(m+0x2C)-=sewer_crystal_shrink_rate_us**(f32 *)(*(u8 **)(m+0x24)+0x24);
        }
        if ((len<speed && *(f32 *)(m+0x2C)<*(f32 *)(*(u8 **)(m+0x24)+0x24)*0.01f) || hero_us.f25CC==20 || hero_us.f25CC==25 || hero_us.f25C4==57 || hero_us.f25C4==116) {
            u8 *obj, *obj2;
            func_0039FE80(1,0,m);
            ++player_bolts_us.f42;
            message_show(0xD99,-1,0);
            obj=p->obj;
            if (obj) {
                u16 idx;
                u8 *q;
                D_L08_00234610_00308908.a[*(s16 *)(obj+0xB2)]=obj[0xB0]+2;
                obj2=p->obj;
                if (obj2[0xB0]==255 || (!(D_L08_001DF080_00308908[obj2[0xB0]]&0x80) && (progress_flags_us[obj2[0xB0]+level_current_us*16]&0x80))) {
                    D_L08_00235280_00308908.a[*(s16 *)(obj2+0xB2)]=obj2[0xB0]+2;
                }
                idx=*(u16 *)(p->obj+0xB2);
                if (idx&1) {
                    q=&moby_kill_counts_us[((s16)idx>>1)+D_001D545C_sda_00308908*1024];
                    if (((*q>>4)&7)!=7) *q+=16;
                } else {
                    q=&moby_kill_counts_us[((s16)idx>>1)+D_001D545C_sda_00308908*1024];
                    if ((*q&7)!=7) ++*q;
                }
            }
            func_003BD360(m);
        } else collectable_sparkle(m);
        break;
    }
    }
}
/* localdecomp:end func_L08_00308908 */
