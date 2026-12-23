#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004E0160 (src/levels/shared/L01_004DF428.c). */
#include "common.h"

/* localdecomp:start func_L01_004DC480 */
#include "vu0.h"
typedef int u128_4E0160 __attribute__((mode(TI)));
typedef struct {
    u8 joint;
    u8 active;
    u8 pad2;
    u8 set;
    u8 pad4[0xC - 4];
    f32 amount;
    u128_4E0160 a;
    u128_4E0160 b;
    u128_4E0160 c;
} Lid_4E0160;
typedef struct {
    u8 pad0[0x43];
    u8 seq;
} Moby_4E0160;
extern u8 hero_body_kind_us[];
void hero_joint_spring_step_us(void *spring)
{
    extern s32 hero_spring_moby(s32);
    extern void func_003BD778(Moby_4E0160 *, Lid_4E0160 *);
    extern void joint_layer_hook(Moby_4E0160 *, s32, Lid_4E0160 *);
    extern void angle_spring(f32 *, f32 *, f32, f32, f32, f32, s32);
    extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
    extern void func_003BEA80(void *, void *);
    u8 *s = spring;
    Moby_4E0160 *m=(Moby_4E0160 *)hero_spring_moby(*(s16 *)(s+0xA2));
    if (!m) return;
    if (hero_body_kind_us[0] == 0) {
        s32 type=*(s16 *)(s+0xA2);
        if (type==4 || type==2 || type==6 || type==7 || type==3) return;
    } else if (*(s16 *)(s+0xA2)==0) return;
    if (*(f32 *)(s+0x60)==0.0f && *(f32 *)(s+0x64)==0.0f && *(f32 *)(s+0x68)==0.0f &&
        *(f32 *)(s+0x90)==0.0f && *(f32 *)(s+0x94)==0.0f && *(f32 *)(s+0x98)==0.0f &&
        fabs_asm(*(f32 *)(s+0x70))<0.003f && fabs_asm(*(f32 *)(s+0x74))<0.003f && fabs_asm(*(f32 *)(s+0x78))<0.003f &&
        *(f32 *)(s+0xAC)==1.0f &&
        fabs_asm(*(f32 *)(s+0x40))<0.005f && fabs_asm(*(f32 *)(s+0x44))<0.005f && fabs_asm(*(f32 *)(s+0x48))<0.005f) {
        if (s[1]) func_003BD778(m,(Lid_4E0160 *)spring);
    } else {
        angle_spring((f32 *)(s+0x40),(f32 *)(s+0x50),*(f32 *)(s+0x60),*(f32 *)(s+0xA4),*(f32 *)(s+0xA8),0.0f,2);
        angle_spring((f32 *)(s+0x44),(f32 *)(s+0x54),*(f32 *)(s+0x64),*(f32 *)(s+0xA4),*(f32 *)(s+0xA8),0.0f,2);
        angle_spring((f32 *)(s+0x48),(f32 *)(s+0x58),*(f32 *)(s+0x68),*(f32 *)(s+0xA4),*(f32 *)(s+0xA8),0.0f,2);
        game_spring((f32 *)(s+0x70),(f32 *)(s+0x80),*(f32 *)(s+0x90),*(f32 *)(s+0xA4),*(f32 *)(s+0xA8),0.0f);
        game_spring((f32 *)(s+0x74),(f32 *)(s+0x84),*(f32 *)(s+0x94),*(f32 *)(s+0xA4),*(f32 *)(s+0xA8),0.0f);
        game_spring((f32 *)(s+0x78),(f32 *)(s+0x88),*(f32 *)(s+0x98),*(f32 *)(s+0xA4),*(f32 *)(s+0xA8),0.0f);
        if (!s[1]) joint_layer_hook(m,*(s16 *)(s+0xA0),(Lid_4E0160 *)spring);
        func_003BEA80(s+0x10,s+0x40);
        *(u128_4E0160 *)(s+0x30)=*(u128_4E0160 *)(s+0x70);
        *(f32 *)(s+0x20)=*(f32 *)(s+0xAC);
        *(f32 *)(s+0x24)=*(f32 *)(s+0xAC);
        *(f32 *)(s+0x28)=*(f32 *)(s+0xAC);
    }
    qzero(s+0x90);
    qzero(s+0x60);
    *(f32 *)(s+0xAC)=1.0f;
}
/* localdecomp:end func_L01_004DC480 */
