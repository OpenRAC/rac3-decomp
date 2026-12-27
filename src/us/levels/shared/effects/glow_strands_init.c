#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_0038E070 */
#include "vu0.h"
extern vu0_q glow_strand_points_us[][4][137];
extern f32 glow_strand_point_lengths_us[][4][137];
extern vu0_v4 glow_strand_origins_us[][4];
extern s32 D_L01_0029EE80[][4];
extern s32 glow_strand_opacity_us[][4];
extern s32 D_L01_0029EE30[][4];
extern f32 glow_flash_size_us[] __attribute__((section(".sdata")));
extern s32 glow_flash_alpha_us[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2000[] __attribute__((section(".sdata")));
extern s32 D_L01_001E2060_0038E070[] __attribute__((section(".sdata")));
extern s32 D_L01_001E2018_0038E070[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2030[] __attribute__((section(".sdata")));
extern f32 D_L01_001E2048[] __attribute__((section(".sdata")));
/* Sets up a moby's four glow strands: random lengths for the 137 points of each, a jittered
   origin and random opacity, and resets the glow's size and opacity. */
void glow_strands_init_us(struct Moby *obj) {
    extern f32 rand_range_us(f32, f32);
    extern s32 random_next_us(void);
    struct GlowVars *index = obj->pvar;
    s32 i,j;
    for(i=0;i<4;i++) {
        for(j=0;j<137;j++) {
            f32 r=rand_range_us(0.5f,4.0f);
            qzero(&glow_strand_points_us[index->unk_00][i][j]);
            glow_strand_point_lengths_us[index->unk_00][i][j]=r;
        }
        *(vu0_q *)((u8 *)glow_strand_origins_us + index->unk_00 * 64 + i * 16)=*(vu0_q *)&obj->position;
        D_L01_0029EE80[index->unk_00][i]=6;
        glow_strand_opacity_us[index->unk_00][i]=random_next_us()%128+128;
        D_L01_0029EE30[index->unk_00][i]=random_next_us()%2+6;
        glow_strand_origins_us[index->unk_00][i].x += rand_range_us(0.0f,0.5f)+ -0.25f;
        glow_strand_origins_us[index->unk_00][i].y += rand_range_us(0.0f,0.5f)+ -0.25f;
        glow_strand_origins_us[index->unk_00][i].z += rand_range_us(0.0f,0.5f)+ -0.25f;
    }
    glow_flash_size_us[index->unk_00]=0.01f;
    glow_flash_alpha_us[index->unk_00]=128;
    D_L01_001E2000[index->unk_00]=0.1f;
    D_L01_001E2060_0038E070[index->unk_00]=6;
    D_L01_001E2018_0038E070[index->unk_00]=128;
    D_L01_001E2030[index->unk_00]=0.0f;
    D_L01_001E2048[index->unk_00]=0.0f;
}
/* localdecomp:end func_L01_0038E070 */
