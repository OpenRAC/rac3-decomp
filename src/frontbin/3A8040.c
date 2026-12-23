#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003A8268(s32, u8 *);
extern void func_003A8040(void);
/* --- end of declarations from other files --- */

/* declarations of 3A7FE8.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern void *D_001D7080;

/* localdecomp:start func_003A8040 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_v4 f10;
    u8 pad20[0x8A];
    s16 hAA;
    u8 padAC[0x14];
    f32 mC0[16];
} E_003A8040;
typedef struct {
    u8 pad0[0x20];
    vu0_v4 *f20;
    u8 pad24[0x1C];
    E_003A8040 *f40;
} S_003A8040;
typedef struct {
    u8 pad0[0x30];
    s32 f30;
    s32 f34;
    u8 pad38[0xC];
    s16 h44;
    u8 pad46[0xA];
    S_003A8040 *f50;
    u8 pad54[0x14C];
    E_003A8040 *tbl[4];
} B_003A8040;
extern B_003A8040 D_00225700_003A8040;
extern vu0_v4 D_00222400;
extern void *D_001D7080;
__asm__(".extern D_001D7080, 4");
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);

/* Updates the cutscene's extra effect (slot 0, frames 150 to 1800): places its four points on
   the ship actor, each moved 0.02 units toward the camera, and attaches it to actor 3. After the
   last frame the effect is removed. */
void func_003A8040(void) {
    s32 first_frame = -1;
    s32 last_frame = 9999;
    s32 actor_index = 0;
    E_003A8040 *ship;
    E_003A8040 *actor;
    s32 i;
    s32 j;
    vu0_v4 to_camera;

    if (D_00225700_003A8040.f30 == 0) {
        first_frame = 150;
        last_frame = 1800;
        actor_index = 3;
    }
    if (D_00225700_003A8040.f34 > last_frame) {
        D_00225700_003A8040.f50 = 0;
    }
    if (D_00225700_003A8040.f34 < first_frame || D_00225700_003A8040.f34 > last_frame) {
        return;
    }
    ship = 0;
    for (i = 0; i < D_00225700_003A8040.h44; i++) {
        actor = D_00225700_003A8040.tbl[i];
        if (actor->hAA == 0xD54) {
            ship = actor;
            break;
        }
    }
    if (ship != 0) {
        for (j = 0; j < 4; j++) {
            func_0038D000(&D_00225700_003A8040.f50->f20[j], &((vu0_v4 *)D_001D7080)[j], ship->mC0);
            vec_add_ba(&D_00225700_003A8040.f50->f20[j], &D_00225700_003A8040.f50->f20[j], &ship->f10);
            vec_sub_ab(&to_camera, &D_00222400, &D_00225700_003A8040.f50->f20[j]);
            func_0038CF68(&to_camera, &to_camera, 0.02f);
            vec_add_ba(&D_00225700_003A8040.f50->f20[j], &D_00225700_003A8040.f50->f20[j], &to_camera);
        }
    }
    D_00225700_003A8040.f50->f40 = D_00225700_003A8040.tbl[actor_index];
}
/* localdecomp:end func_003A8040 */

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A2C18;
typedef struct { u8 pad0[0x10]; V4_3A2C18 f10; u8 pad20[0x8A]; s16 hAA; } E_3A2C18;
typedef struct { u8 pad[0x20]; V4_3A2C18 *f20; u8 pad2[0x1C]; s32 f40; } S3_3A2C18;
typedef struct {
    u8 pad[0x30]; s32 f30; s32 f34; u8 pad38[0xC]; s16 h44; u8 pad46[0xA];
    S3_3A2C18 *f50; u8 pad54[0x14C]; E_3A2C18 *tbl[4];
} B_3A2C18;
extern B_3A2C18 D_00225700_003A2C18;
extern V4_3A2C18 D_00222400_003A2C18[];
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
typedef struct { u8 pad[0x48]; s32 f48; s32 f4C; } E_3A2DF8;
extern u8 *D_001D6EEC;
extern f32 D_001D6EF0;
extern s32 D_001DA010[2];
/* localdecomp:start func_003A8220 */
__asm__(".extern D_001D6EEC, 4");
__asm__(".extern D_001D6EF0, 4");
/* Retail forms the address of this 8-byte global with lui/addiu, not $gp: an unsized
   array is never small data. The shared declaration in this file is the sized
   `extern s32 D_001DA010[2];`, so this block uses a per-function alias for it. */
extern s32 D_001DA010_003A8220[];
/* Initializes the 512-entry particle pool at pool: marks every entry free, clears the 16 bytes
   at D_001DA010 (the velocity new flame particles start with) and sets the global particle alpha
   scale to 1. */
void func_003A8220(E_3A2DF8 *pool) {
    s32 i;
    f32 one;
    D_001D6EEC = (u8 *)pool;
    for (i = 0x1FF; i >= 0; i--) {
        pool[i].f48 = 0;
    }
    do { one = 1.0f; } while (0);
    QZERO(D_001DA010_003A8220);
    D_001D6EF0 = one;
}
/* localdecomp:end func_003A8220 */

/* localdecomp:start func_003A8268 */
extern u8 *D_001D6EEC;
/* Copies the particle template src into the first free entry of the pool and tags it with its
   owner. Does nothing if there is no pool or it is full. */
void func_003A8268(s32 owner, u8 *particle_template) {
    u8 *particle;
    s32 i;
    if (D_001D6EEC == 0) return;
    particle = D_001D6EEC;
    i = 0;
    do {
        i++;
        if (*(s32 *)(particle + 0x48) == 0) {
            *(s32 *)(particle + 0x38) = *(s32 *)(particle_template + 0x38);
            *(s32 *)(particle + 0x3C) = *(s32 *)(particle_template + 0x3C);
            *(s32 *)(particle + 0x30) = *(s32 *)(particle_template + 0x30);
            *(s32 *)(particle + 0x44) = *(s32 *)(particle_template + 0x44);
            *(f32 *)(particle + 0x24) = *(f32 *)(particle_template + 0x24);
            *(f32 *)(particle + 0x20) = *(f32 *)(particle_template + 0x20);
            *(f32 *)(particle + 0x28) = *(f32 *)(particle_template + 0x28);
            *(s32 *)(particle + 0x34) = *(s32 *)(particle_template + 0x34);
            *(s32 *)(particle + 0x2C) = *(s32 *)(particle_template + 0x2C);
            *(s32 *)(particle + 0x40) = *(s32 *)(particle_template + 0x40);
            *(s32 *)(particle + 0x4C) = *(s32 *)(particle_template + 0x4C);
            *(u128_t *)(particle + 0) = *(u128_t *)(particle_template + 0);
            *(u128_t *)(particle + 0x10) = *(u128_t *)(particle_template + 0x10);
            *(s32 *)(particle + 0x48) = owner;
            return;
        }
        particle += 0x50;
    } while (i < 0x200);
}
/* localdecomp:end func_003A8268 */
