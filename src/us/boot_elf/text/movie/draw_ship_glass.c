#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U version of func_003A7EF8 (boot_elf): 50 -> 60; 50 -> 60; 50 -> 60 */
#include "common.h"


typedef int u128_t __attribute__((mode(TI)));



#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern u8 D_1A3100[];
extern void func_13CA28(void);
extern s32 func_13B620(void);
extern void func_13C170(void);
extern s32 func_12C908(s32);
typedef struct { u8 x0; s8 x1; s8 x2; s8 x3; u16 x4; u16 x6; s32 x8; s32 xC; u32 x10; s32 x14; s32 x18; u8 pad[0x60-0x1C]; } SoundRecord;
typedef struct ShipPartVars { u8 pad[8]; void *f8; } ShipPartVars;
typedef struct { u8 pad[0x30]; u8 f30; u8 pad31; s16 f32; u16 f34; u8 pad36[0x63 - 0x36]; u8 f63; u8 pad64[4]; ShipPartVars *f68; } ShipPartMoby;
typedef struct { ShipPartMoby *f0; u8 pad[0x40]; } ShipState;
typedef struct { u8 p0[0x20]; s16 f20; } SceneLoadStateTextureView;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A0D58;
extern SceneLoadStateTextureView D_16C580_003A6578;
typedef struct { u8 pad[0x30]; s32 f30; u8 pad2[0x38]; s32 f6C; } CutsceneReadState;
typedef struct { s32 v[0x53]; } CutsceneChunkSectors;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad2[0xB0]; CutsceneChunkSectors e[1]; } CutsceneChunkToc;
extern CutsceneChunkToc D_160C40;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3A1438;
typedef struct {
    u8 pad[0x10]; V4_3A1438 f10; u8 pad20[0x40 - 0x20]; u8 f40; u8 f41; u8 pad42[2]; f32 f44;
    u8 pad48[0x61 - 0x48]; u8 f61; u8 pad62; u8 f63; u8 pad64[4]; u8 *f68; u8 pad6C[0xAA - 0x6C]; s16 fAA;
} CutsceneActorPose;
typedef struct { u8 pad[0x20]; u8 f20; u8 pad21[0x34 - 0x21]; u16 f34; u8 pad36[0xAA - 0x36]; s16 fAA; u8 padAC[0x100 - 0xAC]; } CutsceneSceneMoby;
typedef struct {
    u8 pad[0x34]; s32 f34; s32 f38; s32 f3C; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x60 - 0x4A]; s8 f60; u8 pad61[0x1A0 - 0x61]; CutsceneActorPose *f1A0[1];
} CutsceneFrameState;
typedef struct { u8 pad[0x1A0]; unsigned long f1A0; } CutscenePadButtons;
typedef struct { u8 pad[0x25C0]; CutsceneActorPose *f25C0; } CutsceneHeroLink;
extern void func_U_0038D148_003A6C90(void *, void *, f32);
#include "vu0.h"
extern void draw_ship_glass();
typedef struct { u8 pad[6]; u8 f6; u8 pad7[5]; u8 fC; u8 padD[0x48 - 0xD]; void *f48[1]; } CutsceneActorClass;
typedef struct { u8 pad[0x10]; u8 n; u8 pad11[0xB]; s32 a[1]; } CutsceneAnimSequence;
typedef struct {
    u8 pad[0x24]; CutsceneActorClass *f24; u8 pad28[0x32 - 0x28]; s16 f32; u16 f34; u8 pad36[2];
    long f38; u8 pad40[2]; u8 f42; u8 f43; u8 pad44[0x62 - 0x44]; u8 f62; u8 f63; u8 pad64[4];
    u8 *f68; u8 pad6C[0x98 - 0x6C]; s32 f98; u8 pad9C[0xAA - 0x9C]; s16 fAA;
} CutsceneActorSetup;
typedef struct {
    u8 pad[0x38]; s32 f38; u8 pad3C[4]; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x54 - 0x4A]; CutsceneActorSetup *f54; u8 pad58[0x64 - 0x58]; u8 *f64; u8 *f68; s32 f6C;
    u8 pad70[0x1A0 - 0x70]; CutsceneActorSetup *f1A0[1];
} CutsceneChunkState;
typedef struct { u8 pad[6]; u8 f6; u8 pad7[5]; u8 fC; u8 padD[0x48 - 0xD]; void *f48[1]; } T_3A1870_003A70C8;
typedef struct { u8 pad[0x10]; u8 n; u8 pad11[0xB]; s32 a[1]; } E_3A1870_003A70C8;
typedef struct {
    u8 pad[0x24]; T_3A1870_003A70C8 *f24; u8 pad28[0x32 - 0x28]; s16 f32; u16 f34; u8 pad36[2];
    long f38; u8 pad40[2]; u8 f42; u8 f43; u8 pad44[0x62 - 0x44]; u8 f62; u8 f63; u8 pad64[4];
    u8 *f68; u8 pad6C[0x98 - 0x6C]; s32 f98; u8 pad9C[0xAA - 0x9C]; s16 fAA;
} CutsceneSpawnMoby;
typedef struct {
    u8 pad[0x38]; s32 f38; u8 pad3C[4]; s16 f40; u8 pad42[2]; s16 f44; u8 pad46[2]; s16 f48;
    u8 pad4A[0x54 - 0x4A]; CutsceneSpawnMoby *f54; u8 pad58[0x64 - 0x58]; u8 *f64; u8 *f68; s32 f6C;
    u8 pad70[0x1A0 - 0x70]; CutsceneSpawnMoby *f1A0[1];
} S_225780_3A1870_003A70C8;
extern void func_11F0A0(s32);
typedef struct {
    u8 pad[0x30]; s32 f30; s32 f34; u8 pad38[4]; s32 f3C; u8 pad40[8]; s16 f48; u8 pad4A[2]; s32 f4C;
    u8 pad50[8]; s32 f58; u8 pad5C[0x68 - 0x5C]; s32 f68; s32 f6C; u8 pad70[0x1E0 - 0x70];
} CutsceneLoadState;
typedef struct { u8 pad[8]; s32 f8; s32 fC; u8 pad10[0x14C - 0x10]; } CutsceneTocEntry;
typedef struct { u8 pad[0x1284]; s32 f1284; u8 pad1288[0x1300 - 0x1288]; CutsceneTocEntry r[1]; } CutsceneTocView;
typedef struct { u8 pad[4]; s16 f4; u8 pad6[0x76 - 6]; s16 f76; u8 pad78[0x98 - 0x78]; s16 f98; u8 pad9A[4]; s16 f9E; } CutsceneAudioState;
typedef struct { u8 pad[6]; u8 f6; u8 pad7[9]; } CutsceneOptionsView;
extern CutsceneTocView D_160C40_003A7328;
extern CutsceneAudioState D_1CCFD0_003A7328;
extern u32 D_142BA0[];
extern u8 D_1A5DC0[];
extern s32 game_mode_us;
extern s32 func_12C908(s32);
typedef struct { u8 p0[0x24]; s32 f24; u8 p28[0x44]; s32 f6C; u8 p70[6]; u16 f76; u8 p78[0x1C]; s32 f94; u8 p98[6]; u16 f9E; } CutsceneStreamShutdown;
typedef struct { u8 p0[0xC]; u8 bC; u8 pD[0x3B]; s32 f48[1]; } CutsceneActorSequences;
typedef struct { u8 p0[0x24]; CutsceneActorSequences *f24; } CutsceneActorRef;
typedef struct { u8 p0[0x44]; s16 n44; u8 p46[0x15A]; CutsceneActorRef *e[1]; } CutsceneActorList;
typedef struct { u8 p0[0x34]; u16 h34; } S_3A1E48e;
extern s32 func_12C908(s32);
extern void func_13B620_003A76A0(void);
typedef struct { u8 pad[0x44]; s16 h44; u8 pad2[0x15A]; s32 tbl[1]; } CutsceneActorTable;
typedef struct { u8 pad[0x28]; s32 f28; } CutsceneActorLink;
extern s32 game_mode_us;
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[0x14]; s32 f4C; } MoviePlaybackState;
extern u8 D_13D208[];
extern s32 game_mode_us;
extern void func_13CF80(s32, s32, s32, s32, s32);
extern s32 func_12C908(s32);
extern void func_11F0A0(s32);
extern long func_13CDF0_003A7A18(s32);
extern s32 func_13CD28(s32, s32, s32, void *);
extern s32 func_12A9F0(s32, s32);
extern void func_12D4D8(u8 *);
typedef struct { u8 pad[0x90]; s32 slot[6]; } LevelEntrySoundSlots;
extern void func_11F0A0(s32);
extern void func_13CF80(s32,s32,s32,s32,s32);
extern void func_13CA28(void);
extern s32 func_13B620(void);
extern s32 func_12C908(s32);
extern long func_13CDF0_003A7A18(s32);
/* localdecomp:start func_U_003A7DB0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003A7EF8;
typedef union { u128_t q; V_003A7EF8 v; } ShipGlassVertex;
typedef struct { f32 u, v; } ShipGlassUv;
typedef struct { ShipGlassVertex v[4]; s32 col[4]; f32 uv[4][2]; long f70, f78, f80, f88; } ShipGlassQuad;
typedef struct { s16 i; s16 pad; } ShipGlassIndex;
typedef struct { u8 pad[0x140]; f32 x, y; } ShipGlassCamera;
typedef struct { u8 pad[0x10]; f32 x, y; } ShipGlassOwner;
__asm__(".extern D_U_001D5B94_003A7EF8, 16");
extern s32 D_U_001D5B94_003A7EF8;
__asm__(".extern D_U_001D6EE0, 4");
extern s32 D_U_001D6EE0;
__asm__(".extern D_U_001D6EE4, 4");
extern s32 D_U_001D6EE4;
__asm__(".extern D_U_001D6EE8, 4");
extern s32 D_U_001D6EE8;
extern s16 ship_sequence_mode_us[];
extern ShipGlassCamera D_U_00222340_003A7EF8;
extern V_003A7EF8 D_U_00222480_003A7EF8;
extern ShipGlassVertex D_U_0022DA40[];
extern ShipGlassUv D_U_0022DCF0[];
extern ShipGlassUv D_U_0022DE48[];
extern V_003A7EF8 D_U_00334450[];
extern V_003A7EF8 D_U_00334960[];
extern ShipGlassIndex D_U_00334700[][4];
extern long fx_tex0(s32);
extern void moby_joint_matrix(u8 *, s32, u8 *);
extern s32 timer_tick(void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void fx_quad_draw(void *, s32, s32);
void draw_ship_glass(void *arg) {
    ShipGlassQuad q;
    V_003A7EF8 mtx[4];
    V_003A7EF8 nrm_w;
    V_003A7EF8 ref;
    V_003A7EF8 eye;
    V_003A7EF8 *verts;
    V_003A7EF8 *norms;
    ShipGlassIndex (*quads)[4];
    s32 nverts;
    s32 nquads;
    s32 col;
    s32 show;
    s32 i;
    s32 j;
    f32 blend;
    f32 m;
    f32 u;
    long tex;

    nverts = 43;
    nquads = 38;
    verts = D_U_00334450;
    norms = D_U_00334960;
    quads = D_U_00334700;
    tex = fx_tex0(0x15);
    col = 0x3CA5A281;
    if (D_U_001D5B94_003A7EF8 == 2) col = 0x28A5A281;
    q.f80 = 0xFF9000000260UL;
    q.f78 = tex;
    q.f88 = 0x8000000044UL;
    q.f70 = 0;
    q.col[3] = col;
    q.col[2] = col;
    q.col[1] = col;
    q.col[0] = col;
    moby_joint_matrix(arg, 0, (u8 *)mtx);
    show = 0;
    if (D_U_001D5B94_003A7EF8 == 0 || D_U_001D5B94_003A7EF8 == 2) {
        if (fabs_asm(D_U_00222340_003A7EF8.x - ((ShipGlassOwner *)arg)->x) < 16.0f
            && fabs_asm(D_U_00222340_003A7EF8.y - ((ShipGlassOwner *)arg)->y) < 16.0f) show = 1;
    } else {
        show = 1;
    }
    if (game_mode_us == 6 && ship_sequence_mode_us[0] == 2) show = 0;
    if (show || D_U_001D6EE0 == 1) {
        D_U_001D6EE4 = 1;
        timer_tick(&D_U_001D6EE8);
        blend = (f32)D_U_001D6EE8 / 60.0f;
        for (i = 0; i < nverts; i++) {
            vec4_transform(&D_U_0022DA40[i], &verts[i], mtx);
            vec_sub_ab(&eye, &D_U_0022DA40[i], &D_U_00222480_003A7EF8);
            vec_set_length(&eye, &eye, 1.0f);
            vec4_transform(&nrm_w, &norms[i], mtx);
            vec_set_length(&nrm_w, &nrm_w, 0.1f);
            func_U_0038D148_003A6C90(&ref, &nrm_w, vec3_dot(&nrm_w, &eye) * 2.0f);
            vec_sub_ab(&ref, &eye, &ref);
            vec_set_length(&ref, &ref, 1.0f);
            ref.z += 1.0f;
            m = sqrt_asm(ref.z + ref.z) * 2.0f;
            if (D_U_001D6EE0 == 1 || D_U_001D6EE8 == 0) {
                D_U_0022DCF0[i].u = ref.x / m + 0.5f;
                D_U_0022DCF0[i].v = ref.y / m + 0.5f;
            } else {
                u = ref.x / m + 0.5f;
                D_U_0022DCF0[i].u = u + (D_U_0022DE48[i].u - u) * blend;
                u = ref.y / m + 0.5f;
                D_U_0022DCF0[i].v = u + (D_U_0022DE48[i].v - u) * blend;
            }
        }
        if (D_U_001D6EE0 == 1) D_U_001D6EE0 = 2;
    } else {
        if (D_U_001D6EE4 == 1) {
            D_U_001D6EE4 = 0;
            for (i = 0; i < nverts; i++) {
                D_U_0022DE48[i].u = D_U_0022DCF0[i].u;
                D_U_0022DE48[i].v = D_U_0022DCF0[i].v;
                vec4_transform(&D_U_0022DA40[i], &verts[i], mtx);
            }
        } else {
            for (i = 0; i < nverts; i++) {
                vec4_transform(&D_U_0022DA40[i], &verts[i], mtx);
            }
        }
        D_U_001D6EE8 = 60;
    }
    for (i = 0; i < nquads; i++) {
        for (j = 0; j < 4; j++) {
            s32 k = quads[i][j].i;
            q.v[j].q = D_U_0022DA40[k].q;
            q.uv[j][0] = D_U_0022DCF0[k].u;
            q.uv[j][1] = D_U_0022DCF0[k].v;
        }
        fx_quad_draw(&q, 0, 0);
    }
}
/* localdecomp:end func_U_003A7DB0 */
