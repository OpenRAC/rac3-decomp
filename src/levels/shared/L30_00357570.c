#include "common.h"

/* localdecomp:start func_L30_00357570 */
typedef struct State_00357570 {
    u8 pad0[0xD0];
    f32 iris_amount;
    s32 intro_playing;
    s32 iris_duration, iris_frames_left;
    s32 e0, tokens_collected;
    u8 padE8[0x50];
    void *buffer;
    s32 title_frames_left;
} State_00357570;
typedef struct Moby_00357570 {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x47];
    State_00357570 *pvars;
    u8 pad6C[0x28];
    u8 mode;
} Moby_00357570;
typedef struct Save_00357570 {
    u8 pad0[0x60];
    s32 a,b,c,d;
    u16 level_time, checkpoint_time;
    u8 checkpoint_ammo,checkpoint_id,checkpoint_weapon;
} Save_00357570;
typedef struct Stats_00357570 {
    u8 pad0[0x84];
    f32 value;
    u8 pad88[0x1A8C];
    s32 final_tokens, final_time, bolt_reward;
} Stats_00357570;
extern s32 D_001D545C;
extern s32 D_L30_001E1428;
__asm__(".extern D_L30_001E1428, 16");
__asm__(".extern D_L30_001DDAD4, 4");
__asm__(".extern D_L30_001DDAB8, 4");
__asm__(".extern D_L30_001DDADC, 4");
extern s32 D_001A66D8[];
extern u8 D_001426E0[];
extern Save_00357570 D_00142660;
extern u8 D_001A71D2[];
extern s32 D_L30_001DDAD4, D_L30_001DDAB8, D_L30_001DDADC;
#include "vu0.h"
extern u8 D_L30_001E2240[];
__asm__(".extern D_L30_001E1440, 16");
extern vu0_v4 D_L30_001E1440 __attribute__((section(".sdata")));
extern Stats_00357570 D_001A4BE0;
extern s32 D_L30_002E47F4[];
/* Update for the moby that runs a vid-comic level (levels 30-36). It initializes the level, then
   each frame advances the level timer, handles pickups, checkpoints, per-level events and the
   HUD, runs iris transitions and, on completion, records the score and bolt reward. */
void func_L30_00357570(Moby_00357570 *moby) {
    State_00357570 *vars = moby->pvars;
    u32 value;
    s32 level_time;
    s32 best_index;
    void func_L30_0035B758(Moby_00357570 *);
    void func_L30_00358258(Moby_00357570 *);
    void func_L30_00358210(Moby_00357570 *);
    void func_L01_003EA9B8(Moby_00357570 *);
    void func_L01_003EDD80(Moby_00357570 *);
    void func_L01_003EE640(Moby_00357570 *);
    void func_L01_004D8BB0(Moby_00357570 *);
    void func_L30_00359A08(Moby_00357570 *);
    void func_L30_00358380(Moby_00357570 *);
    void func_L01_003B0F18(Moby_00357570 *);
    void func_L01_004D8A68(Moby_00357570 *);
    void func_L30_003593A0(Moby_00357570 *);
    void func_L30_003595C0(Moby_00357570 *);
    void func_L30_003596E8(Moby_00357570 *);
    void func_L30_00359808(Moby_00357570 *);
    s32 func_L30_00359980(Moby_00357570 *);
    void func_L30_00359E20(Moby_00357570 *);
    void func_L30_003586A8(Moby_00357570 *);
    void func_L30_0035B780(Moby_00357570 *);
    void func_L30_00358618(Moby_00357570 *);
    void func_L01_003B84E8(Moby_00357570 *);
    void func_L01_003D4C00(Moby_00357570 *);
    void func_L01_003E32E8(Moby_00357570 *);
    void func_L30_00359058(Moby_00357570 *);
    void func_L01_003E32F0(Moby_00357570 *);
    void func_L30_00359418(Moby_00357570 *);
    void func_L01_003EBF38(Moby_00357570 *);
    void func_L30_00359648(Moby_00357570 *);
    void func_L01_003EE638(Moby_00357570 *);
    void func_L30_00359760(Moby_00357570 *);
    void func_L01_003EE648(Moby_00357570 *);
    void func_L30_00359878(Moby_00357570 *);
    void func_L01_004E27A0(Moby_00357570 *);
    void func_L30_00359D78(Moby_00357570 *);
    void func_L30_00358A18(Moby_00357570 *);
    void func_L30_00358DA8(Moby_00357570 *);
    s32 func_L01_004561B8(Moby_00357570 *);
    s32 func_0038CAD0(s32 *);
    void func_L30_0034D088(s32,s32,s32);
    void func_0038A238(s32);
    s32 func_L30_00358360(Moby_00357570 *);
    extern void func_L30_00357B88(void *);
    s32 func_L30_004CF4B0(s32,s32);
    void func_003A1C28(void);
    void func_003A1930(void *,s32,s32);
    void func_L01_00404A10(void (*)(Moby_00357570 *), Moby_00357570 *);
    s32 func_L30_00357C78(s32);
    void func_L22_0041FCC8(s32,s32);
    s32 func_L01_004BA800(void);
    void func_L01_004450F0(Moby_00357570 *,s32,s32);
    switch (moby->state) {
    case 1:
        func_L01_004561B8(moby);
        func_L30_0035B758(moby);
        func_L30_00358258(moby);
        if (func_0038CAD0(&vars->iris_frames_left)) func_L30_00358210(moby);
        if (D_001D545C == 32) func_L01_003EA9B8(moby);
        if (D_001D545C == 33) func_L01_003EDD80(moby);
        if (D_001D545C == 34) func_L01_003EE640(moby);
        if (D_001D545C == 35) func_L01_004D8BB0(moby);
        if (D_001D545C == 36) func_L30_00359A08(moby);
        break;
    case 2:
        D_001A66D8[0] = 1;
        func_L30_0034D088(0,vars->tokens_collected,36000);
        break;
    case 0:
        func_L30_00358380(moby);
        if (moby->mode != 6) func_L01_003B0F18(moby);
        if (D_001D545C == 30) func_L01_004D8A68(moby);
        if (D_001D545C == 31) func_L30_003593A0(moby);
        if (D_001D545C == 32) func_L30_003595C0(moby);
        if (D_001D545C == 33) func_L30_003596E8(moby);
        if (D_001D545C == 34) func_L30_00359808(moby);
        if (D_001D545C == 35) func_L30_00359980(moby);
        if (D_001D545C == 36) func_L30_00359E20(moby);
        if (vars->intro_playing) func_L01_004450F0(moby,7,-1);
        else func_L01_004450F0(moby,6,-1);
        break;
    case 4:
        best_index = D_001D545C + 44;
        if ((u32)(D_001D545C - 30) < 6) {
            if (D_001426E0[best_index] < vars->tokens_collected)
                D_001426E0[best_index] = vars->tokens_collected;
        }
        D_00142660.checkpoint_ammo = 0;
        D_00142660.checkpoint_id = 0;
        D_00142660.checkpoint_weapon = 0;
        D_00142660.d = 0;
        D_00142660.c = 0;
        D_00142660.b = 0;
        D_00142660.a = 0;
        D_00142660.level_time = 0;
        D_00142660.checkpoint_time = 0;
        func_0038A238(13);
        D_001A71D2[0] = 1;
        break;
    /* State 5 is level completion. */
    case 5:
        if (func_L01_004561B8(moby)) {
            D_L30_001E1428 = func_L30_00358360(moby);
            func_L30_00357B88(moby);
            func_L30_004CF4B0(116,1);
            vars->iris_frames_left = D_L30_001DDAD4;
            vars->iris_duration = D_L30_001DDAB8;
            func_003A1C28();
            func_003A1930(vars->buffer,0,1024);
        }
        *(vu0_q *)&D_L30_001E1440 = *(vu0_q *)D_L30_001E2240;
        D_L30_001E1440.y = D_001A4BE0.value;
        func_0038CAD0(&vars->iris_frames_left);
        func_0038CAD0(&vars->iris_duration);
        vars->iris_amount = 1.0f - (f32)vars->iris_duration / (f32)D_L30_001DDAB8;
        func_L01_00404A10(func_L30_00358A18,moby);
        if (*(long *)&vars->iris_duration == 0) {
            if (D_001D545C == 31) D_001426E0[11] = 1;
            D_001426E0[0x54] |= 1 << (D_001D545C - 30);
            D_001A4BE0.final_time = func_L30_00358360(moby);
            D_001A4BE0.final_tokens = vars->tokens_collected;
            D_001A4BE0.bolt_reward = func_L30_00357C78(vars->tokens_collected);
            value = func_L30_00357C78(D_001A4BE0.final_tokens);
            D_001426E0[0x56] = value >> 8;
            D_001426E0[0x55] = value;
            D_001426E0[0x57] = value >> 16;
            if (D_001A4BE0.final_tokens >= 100) D_001426E0[0x53] |= 1 << (D_001D545C - 30);
            func_L01_004450F0(moby,8,-1);
        }
        break;
    /* State 6 is normal play. */
    case 6:
        func_L01_004561B8(moby);
        if (!D_L30_002E47F4[0]) func_L22_0041FCC8(D_L30_001DDADC,0x341);
        if (!func_0038CAD0(&vars->title_frames_left)) func_L01_00404A10(func_L30_00358DA8,moby);
        level_time = D_00142660.level_time + 1;
        if (level_time > 35999) level_time = 35999;
        D_00142660.level_time = level_time;
        func_L30_003586A8(moby);
        func_L30_0035B780(moby);
        func_L30_00358618(moby);
        if (D_001D545C == 30) { func_L01_003B84E8(moby); func_L01_003D4C00(moby); }
        else if (D_001D545C == 31) { func_L01_003E32E8(moby); func_L30_00359058(moby); }
        else if (D_001D545C == 32) { func_L01_003E32F0(moby); func_L30_00359418(moby); }
        else if (D_001D545C == 33) { func_L01_003EBF38(moby); func_L30_00359648(moby); }
        else if (D_001D545C == 34) { func_L01_003EE638(moby); func_L30_00359760(moby); }
        else if (D_001D545C == 35) { func_L01_003EE648(moby); func_L30_00359878(moby); }
        else if (D_001D545C == 36) { func_L01_004E27A0(moby); func_L30_00359D78(moby); }
        D_00142660.checkpoint_time = func_L30_00358360(moby);
        break;
    case 7:
        if (!func_L01_004BA800()) {
            vars->intro_playing = 0;
            func_L01_004450F0(moby,6,-1);
        }
        break;
    case 8:
        value = func_L30_00358360(moby);
        func_L30_0034D088(1,vars->tokens_collected,value);
        break;
    }
}
/* localdecomp:end func_L30_00357570 */
