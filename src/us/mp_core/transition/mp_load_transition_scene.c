#include "common.h"
#include "names/us/mp_core.h"
#include "structs/mp_core_records.h"
#include "structs/gameplay_types.h"
#include "structs/mp_transition_types.h"

/* NTSC-U version of func_00294A58 (src/mp_core/transition/scene.c): 5 -> 6 */

/* localdecomp:start func_U_00294A48 */
#include "vu0.h"
__asm__(".extern D_U_00240474, 16");
__asm__(".extern D_U_00244728, 16");
__asm__(".extern D_U_00244730, 16");
__asm__(".extern D_U_002443E4, 16");
__asm__(".extern D_U_002443E5, 16");
__asm__(".extern D_U_002443E6, 16");
__asm__(".extern D_U_002443E8, 16");
__asm__(".extern D_U_002443EC, 16");
__asm__(".extern D_U_002443F0, 16");
__asm__(".extern D_U_002443F4, 16");
__asm__(".extern D_U_00244B50, 16");
__asm__(".extern D_U_00244A90, 16");
__asm__(".extern D_U_00244738, 16");
__asm__(".extern D_U_00240470, 4");
__asm__(".extern D_U_002437E4, 4");
__asm__(".extern D_U_002437E8, 4");
__asm__(".extern D_U_002437F0, 4");

extern f32 D_U_00244390[] __attribute__((section(".sdata")));
__asm__(".extern D_U_00244390, 16");
extern s32 D_U_00244398[] __attribute__((section(".sdata")));
__asm__(".extern D_U_00244398, 16");
extern s32 D_U_00240470;
extern s32 D_U_00240474;
extern s32 D_U_00247680[];
extern VramLayoutSceneMp D_U_001FC5D0;
extern TransitionStateSceneMp mp_core_transition_state_us;
extern MpLoadTransitionSceneView D_U_001F0B80;
extern s32 D_U_002437E4;
extern s32 D_U_002437E8;
extern s32 D_U_002437F0;
extern s32 D_U_0025A1F0[];
extern unsigned long D_U_0024D0C0[];
extern u8 D_U_00242190[];
extern s32 D_U_00244A40;
extern s32 D_U_00244A4C;
extern s32 D_U_002443C4;
extern s32 D_U_0025A5F0[];
extern unsigned long D_U_002446B0[];
extern u8 D_U_0024CE40[];
extern u8 D_U_0024CF40[];
extern u8 D_U_0024CA40[];
extern u8 D_U_00242900[] __attribute__((section(".sdata")));
__asm__(".extern D_U_00242900, 16");
extern u8 D_U_0024D580[];
extern s32 D_U_002448B0;
extern TransitionSceneLoadView D_U_00244728;
extern TransitionSceneLoadView D_U_00244730;
extern u8 D_U_00246200[];
extern u8 D_U_002443E4;
extern u8 D_U_002443E5;
extern u8 D_U_002443E6;
extern f32 D_U_002443E8;
extern f32 D_U_002443EC;
extern f32 D_U_002443F0;
extern f32 D_U_002443F4;
extern s32 D_U_00245410[];
extern f32 D_U_00244B50;
extern s32 D_U_00244A90;
extern s32 D_U_00244738;

extern void func_U_002859A0(void);
extern void func_U_0027D1D0(void);
extern void func_U_0027D328(void);
extern void func_U_00298EE8(void);
extern s32 net_update_us(void);
extern s32 func_U_0028D9D8(s32, s32, s32);
extern void func_U_0027EC58(s32);
extern void func_U_00194B28(s32);
extern void func_U_001264E0(s32);
extern s32 func_U_0028BBA0(s32, s32);
extern void func_U_00286C48(s32, s32, s32, s32);
extern void func_U_00286420(s32);
extern void func_U_002872F8(s32, s32, void *, s32);
extern void func_U_00287410(s32, s32);
extern void func_U_00286250(s32, s32, s32, s32);
extern void func_U_00286370(s32, s32);
extern void func_U_00280198(void *, s32);
extern void func_U_00280260(void *, void *, s32);
extern void func_U_002842C8(s32, s32, s32);
extern void func_U_0027C428(s32);
extern void func_U_0027DE58(void);

/* Load the selected scene into the menu arena. Unpack its textures, models and sky, then apply
   the scene's fog and clear colour if present. Both callback arguments are unused. */
void mp_load_transition_scene_us(s32 a0, s32 a1) {
    s32 i;
    s32 base;
    s32 buf;
    TransitionSceneHeaderMp *h;
    s32 data;
    s32 tex;
    s32 m;
    s32 lights;

    {
        s32 k;
        for (k = 0; k < 1; k++) {
            D_U_00244390[k] = 1.0f;
            D_U_00244398[k] = 0;
        }
    }
    D_U_002448B0 = 0x100000;
    func_U_002859A0();
    D_U_00240474 = D_U_00240470 = D_U_001FC5D0.unk_20;
    func_U_0027D1D0();
    func_U_0027D328();
    func_U_00298EE8();
    net_update_us();
    func_U_0028D9D8(D_U_00247680[6] + 0x400000,
                      D_U_001F0B80.unk_12B8[mp_core_transition_state_us.unk_2E].a + D_U_001F0B80.unk_1284, D_U_001F0B80.unk_12B8[mp_core_transition_state_us.unk_2E].b);
    net_update_us();
    func_U_0027EC58(6);
    net_update_us();
    func_U_00194B28(0);
    net_update_us();
    func_U_001264E0(0);
    base = func_U_0028BBA0(D_U_00247680[6] + 0x400000, D_U_00247680[6]);
    func_U_001264E0(0);
    net_update_us();
    h = (TransitionSceneHeaderMp *)D_U_00247680[6];
    buf = (s32)h + base;
    data = (s32)h + h->unk_08;
    lights = (s32)h + h->unk_04;
    tex = data + h->unk_5C;
    D_U_00247680[0x12] = buf;
    D_U_002437E4 = h->unk_00;
    func_U_00286C48(lights, h->image_count, 0, (s32)h + h->unk_14);
    if (D_U_002437E4 & 4) {
        TransitionTextureEntryMp *t = (TransitionTextureEntryMp *)((s32)h + h->unk_3C);
        s32 n = h->unk_38;
        D_U_00244A4C = n;
        for (i = 0; i < n; i++) {
            m = tex + t[i].unk_00;
            D_U_0025A1F0[i] = m + ((30 - plzcw_asm(t[i].unk_04)) << 28);
        }
    }
    if (D_U_002437E4 & 1) {
        func_U_00286420(data + h->unk_24);
    }
    net_update_us();
    if (D_U_002437E4 & 4) {
        TransitionMobyClassEntryMp *o = (TransitionMobyClassEntryMp *)((s32)h + h->unk_30);
        D_U_00244A40 = 0;
        for (i = 0; i < h->unk_28; i++, o++) {
            m = 0;
            if (o->unk_00 != 0) {
                m = data + o->unk_00;
            }
            if (o->class_id == 0xD54) {
                continue;
            }
            if (o->unk_08 != 0) {
                D_U_0024D0C0[1] = 0xFFA0000000E0;
                D_U_0024D0C0[0] = mp_core_transition_state_us.unk_38;
                D_U_0024D0C0[2] = 0x0040000400004000;
                func_U_002872F8(m, 0, D_U_00242190, o->class_id);
                D_U_0025A5F0[D_U_00244A40 - 1] = 0xFFFC0000;
            } else {
                func_U_002872F8(m, (s32)h + h->unk_3C, o->remap, o->class_id);
            }
        }
    }
    net_update_us();
    if (D_U_002437E4 & 2) {
        s32 x = data + h->unk_18;
        D_U_00247680[7] = x;
        func_U_00287410(x, (s32)h + h->unk_20);
    }
    if (D_U_002437E4 & 0x10) {
        func_U_00286250((s32)h + h->unk_40, data + h->unk_60, (s32)h + h->unk_48, h->count);
    }
    D_U_002443C4 = data + h->unk_64;
    func_U_00286370((s32)h + h->unk_50, h->unk_4C);
    {
        unsigned long t, u;
        s32 hi;
        m = (u32)(D_U_001FC5D0.unk_34 + (h->unk_54 << 2)) >> 8;
        hi = (u32)(D_U_001FC5D0.unk_20 + h->unk_58) >> 8;
        t = (unsigned long)m | 0x1DB08000;
        u = ((unsigned long)hi << 37) | ((unsigned long)0xB800 << 19);
        D_U_002446B0[0] = (t | u) | ((unsigned long)-1 << 63);
        D_U_002446B0[1] = 0xFFA0000000E0;
        D_U_002446B0[2] = 0x0040000400004000;
    }
    func_U_00280198(D_U_0024CE40, 0x100);
    func_U_00280198(D_U_0024CF40, 0x180);
    func_U_00280198(D_U_0024CA40, 0x400);
    func_U_00280260(D_U_0024CA40, D_U_00242900, 0x40);
    if (D_U_002437E4 & 8) {
        D_U_002448B0 -= 0x60000;
        D_U_002437E8 = h->unk_68;
    }
    buf += 0x400;
    D_U_00247680[0x19] = buf;
    D_U_00244728.free_mem = buf;
    buf += 0x20000;
    D_U_00244730.free_mem = -1;
    D_U_00244728.unk_04 = 0;
    D_U_00244730.unk_04 = 0;
    func_U_00280198(D_U_0024D580, 0x200);
    D_U_002437F0 = h->unk_98;
    if (h->unk_94 != 0) {
        TransitionFogSettingsMp *s = (TransitionFogSettingsMp *)((s32)h + h->unk_94);
        struct ClassU_00294a48Record *b = D_U_00246200;
        b->red = s->red;
        b->green = s->green;
        b->blue = s->blue;
        b->unk_250 = s->unk_0C;
        b->unk_254 = s->unk_10;
        b->unk_258 = s->unk_14;
        b->unk_228 = s->unk_18;
        b->unk_22C = s->unk_1C;
        b->unk_238 = s->unk_20;
        b->unk_23C = s->unk_24;
        D_U_002443E6 = (u8)b->unk_258;
        D_U_002443E4 = (u8)b->unk_250;
        D_U_002443E5 = (u8)b->unk_254;
        D_U_002443E8 = b->unk_228;
        D_U_002443EC = b->unk_22C;
        D_U_002443F0 = b->unk_238;
        D_U_002443F4 = b->unk_23C;
        func_U_002842C8(b->red, b->green, b->blue);
        D_U_00245410[0] = 0;
        func_U_0027C428(0);
    }
    func_U_0027DE58();
    D_U_00247680[0x1A] = buf;
    D_U_00244B50 = 983040.0f;
    D_U_00244A90 = 0x3C0;
    D_U_00244738 = 0x7D0000;
}
/* localdecomp:end func_U_00294A48 */
