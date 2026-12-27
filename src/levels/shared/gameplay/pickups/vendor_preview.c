#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_preview.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L01_004BF980 */
typedef struct {
    s32 id[5];
} PreviewIds;
extern PreviewIds vendor_preview_class_ids[];
extern s32 D_001D4B60;
extern s32 vendor_preview_text_ids[2];
__asm__(".extern D_L01_001DAC60, 8");
extern s16 armor_worn[];
extern s32 display_is_50hz[];
extern f32 hero_head_scale;
extern u8 hero_model_scale_layer[8];
extern f32 hero_model_scale_y;
extern u8 hero_model_shrink_layers[0x80];
extern s32 ship_config;
extern s32 D_0016C580[];
extern s16 D_L01_001D6700[4];
extern s16 D_L01_001D6706;
extern s16 D_L01_001D6708;
extern s16 D_L01_001D670A;
extern s16 D_L01_001D670C;
extern s32 vendor_loaded_ship_hull;
__asm__(".extern D_L01_001DADF4, 4");
typedef struct {
    /* 0x00 */ s32 e;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x1C];
} E24;
typedef struct {
    u8 unk_00[0x1C]; s32 f1c, unk_20, unk_24; u8 unk_28[4]; u8 *objs; u8 unk_30[4]; s32 idx; u8 unk_38[0x14]; u32 f4c; s32 mode; s32 unk_54[2]; u8 p5c[0x14]; s32 unk_70;
    u8 unk_74[0xC]; s32 cur; u8 unk_84[4]; u8 unk_88; u8 unk_89; u8 p8a[2]; s32 f8c; f32 ffxx90; f32 ff94; s32 unk_98; u8 p9c[4]; s32 fa0; f32 ffA4; f32 ffA8; f32 ffAC; u8 pb0[0x10]; f32 ffC0; f32 ffC4; f32 ffC8; u8 pcc[0x74]; union { struct { s32 w140[2]; struct VendorScreenEnt ent[8]; } m; struct VendorScreenSlots e14[8]; struct { u8 p[8]; E24 e[4]; } x24; } v; u8 p1e0[0x570]; s32 unk_750; u8 unk_754[0x14]; s32 unk_768;
} MG;
extern MG vendor_screen;
extern void vendor_preview_clear(void);
extern u8 vendor_ammo_preview_position[8];
__asm__(".extern D_L01_001DABF0, 8");
extern u8 item_weapon_rows[];
extern u8 weapon_table_l01[];
extern s32 weapon_row_at_level(u8 *, s32, s32);
extern void gadget_read_file(s32, s32);
extern s32 disc_read_update(s32);
extern char *text_get(s32);
extern void vendor_set_message(s32);
extern s32 skin_set(s32);
extern void armor_change(s32);
extern void moby_init(struct Moby *, s32);
extern void moby_pack_render_fields(struct Moby *, s32, s32, s32, s32);
extern void moby_update_bounds(struct Moby *);
extern void moby_anim_keys(struct Moby *);
extern s32 skin_get(void);
extern f32 angle_wrap_front(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void fill_words(u8 *, s32, s32);
extern void joint_layer_hook(s32, s32, void *);
extern void anim_frame_unpack(u8 *, s32, s32, s32);
extern void ship_load(s32);
extern void texture_slot_load(s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ u16 unk_02;
} VendorPreviewData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x42];
    /* 0x42 */ s16 unk_42;
} VendorPreviewRowCopy;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4E];
    /* 0x4E */ u16 unk_4E;
} VendorPreviewVendorScreen;

typedef struct {
    /* 0x00 */ u8 pad_00[0x42];
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ u8 pad_44[0xAC];
} VendorPreviewDataEntry;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} VendorPreviewDataView2;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} VendorPreviewJx2;

typedef struct {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ s32 unk_48;
} VendorPreviewDataView;

typedef struct {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ s32 unk_48;
} VendorPreviewIx2;









/* Shows the selected row in the vendor's preview. For skins and armor it builds the preview
   models and changes the armor or skin; for Ship Upgrades it loads the chosen hull and paint and
   highlights the affected part; for weapons it shows the weapon (or an ammo model for a rounds
   row) and its description. */
void vendor_preview(void) {
    s32 mode;
    PreviewIds class_ids;
    u32 parts[20];
    s32 j5, j3, v, sel, sel5, sel3, sel0, e, e5, e3, e0, n, n5, n3, i, highlight_count, cnt;
    s32 odd, od1;
    s32 sz;
    struct Moby *preview_moby;
    struct VendorPreviewRecord2 *a;
    u8 *t6;
    s32 j;
    f32 fa, fb;
    u8 row_copy[0xF0];
    u32 highlight_bit;
    s32 *ep;
    u32 *sq;
    u8 *base;
    struct DisplayIs50hz *pp;
    u8 *pq;
    struct VendorPreviewRecord *to;
    struct VendorPreviewRecord3 *ta;
    u8 *tt;
    u8 *tm;
    E24 *eb;
    s32 fl, fv;
    f32 cv, cv2;
    s32 ix, ix2, jx, jx2;
    struct DisplayIs50hz *pl;

    if (vendor_screen.mode == 0) {
        return;
    }
    if (vendor_screen.unk_89 != 0) {
        vendor_preview_clear();
    }
    mode = vendor_screen.mode;
    preview_moby = vendor_screen.objs;
    vendor_screen.idx = 1;

    if (mode == 5) {
        vendor_screen.idx = 0;
        class_ids = vendor_preview_class_ids[0];
        sel5 = vendor_screen.cur;
        e5 = vendor_screen.v.m.ent[sel5].armor;
        if (e5 == 0) {
            vendor_set_message((s32)text_get(0x4AC));
        } else {
            if (D_001D4B60 != e5 && vendor_screen.unk_768 == 0) {
                if (e5 == -1) {
                    skin_set(0);
                    armor_change(armor_worn[0]);
                } else {
                    skin_set(e5);
                    armor_change(vendor_screen.v.m.ent[vendor_screen.cur].armor);
                }
            }
            vendor_set_message((s32)text_get(vendor_preview_text_ids[vendor_screen.v.m.ent[vendor_screen.cur].armor]));
        }
        /* Spawn one preview model per class id in the list, ending at the first negative id. */
        if (class_ids.id[vendor_screen.idx] >= 0) {
            do {
                n5 = vendor_screen.idx;
                preview_moby = vendor_screen.objs + (n5 << 8);
                moby_init(preview_moby, class_ids.id[n5]);
                moby_pack_render_fields(preview_moby, 0x202020, 0xE, 0xE, 0);
                preview_moby->glow_color = 0x80808080;
                preview_moby->draw_dist = 0x40;
                preview_moby->in_view = 1;
                preview_moby->mode_flags = 0x2010;
                preview_moby->update_dist = 0;
                preview_moby->opacity = 0;
                preview_moby->state = 0;
                preview_moby->collision = 0;
                *(s32 *)&preview_moby->rotation.x = 0;
                *(s32 *)&preview_moby->rotation.y = 0;
                preview_moby->lod_dist = 0xFF;
                preview_moby->rotation.z = 2.0f;
                moby_update_bounds(preview_moby);
                preview_moby->prev_seq = 0;
                preview_moby->cur_seq = 0;
                moby_anim_keys(preview_moby);
                if (D_001D4B60 >= 4 || skin_get() > 0) {
                    if (preview_moby->oclass == 0x50A) preview_moby->mode_flags |= 1;
                }
                if (!(D_001D4B60 < 3)) {
                    if (preview_moby->oclass == 0xA73) preview_moby->mode_flags |= 1;
                }
                vendor_screen.idx = vendor_screen.idx + 1;
            } while (class_ids.id[vendor_screen.idx] >= 0);
        }
        fill_words(hero_model_scale_layer, 0, 0x40);
        joint_layer_hook((s32)vendor_screen.objs, 0x18, hero_model_scale_layer);
        fb = 0.97f;
        fa = hero_head_scale;
        fb = fa * fb;
        (&hero_model_scale_y)[1] = fa;
        (&hero_model_scale_y)[-1] = fb;
        hero_model_scale_y = fb;
        if (D_001D4B60 < 3) {
            fill_words(hero_model_shrink_layers, 0, 0x40);
            fill_words(hero_model_shrink_layers + 0x40, 0, 0x40);
            for (j5 = 0; j5 < 2; j5++) {
                a = hero_model_shrink_layers + j5 * 0x40;
                joint_layer_hook((s32)vendor_screen.objs, 0x16 + j5, a);
                a->unk_20 = 0.01f;
                a->unk_24 = 0.01f;
                a->unk_28 = 0.01f;
            }
        }
        goto tail;
    }

    if (mode == 3) {
        vendor_screen.idx = 0;
        class_ids = vendor_preview_class_ids[0];
        sel3 = vendor_screen.cur;
        e3 = vendor_screen.v.m.ent[sel3].armor;
        if (e3 == 0) {
            vendor_set_message((s32)text_get(0x4AC));
        } else {
            if (D_001D4B60 != e3 && vendor_screen.unk_768 == 0) {
                armor_change(e3);
            }
            vendor_set_message((s32)text_get(vendor_preview_text_ids[vendor_screen.v.m.ent[vendor_screen.cur].armor]));
        }
        if (class_ids.id[vendor_screen.idx] >= 0) {
            do {
                n3 = vendor_screen.idx;
                preview_moby = vendor_screen.objs + (n3 << 8);
                moby_init(preview_moby, class_ids.id[n3]);
                moby_pack_render_fields(preview_moby, 0x202020, 0xE, 0xE, 0);
                preview_moby->update_dist = 0;
                preview_moby->opacity = 0;
                preview_moby->state = 0;
                preview_moby->collision = 0;
                *(s32 *)&preview_moby->rotation.x = 0;
                *(s32 *)&preview_moby->rotation.y = 0;
                preview_moby->in_view = 1;
                preview_moby->glow_color = 0x80808080;
                preview_moby->mode_flags = 0x2010;
                preview_moby->draw_dist = 0x40;
                preview_moby->lod_dist = 0xFF;
                preview_moby->rotation.z = angle_wrap_front(preview_moby->rotation.z);
                moby_update_bounds(preview_moby);
                preview_moby->prev_seq = 0;
                preview_moby->cur_seq = 0;
                moby_anim_keys(preview_moby);
                if (D_001D4B60 == 4) {
                    if (preview_moby->oclass == 0x50A) preview_moby->mode_flags |= 1;
                }
                if (!(D_001D4B60 < 3)) {
                    if (preview_moby->oclass == 0xA73) preview_moby->mode_flags |= 1;
                }
                vendor_screen.idx = vendor_screen.idx + 1;
            } while (class_ids.id[vendor_screen.idx] >= 0);
        }
        fill_words(hero_model_scale_layer, 0, 0x40);
        joint_layer_hook((s32)vendor_screen.objs, 0x18, hero_model_scale_layer);
        fb = 0.97f;
        fa = hero_head_scale;
        fb = fa * fb;
        (&hero_model_scale_y)[1] = fa;
        (&hero_model_scale_y)[-1] = fb;
        hero_model_scale_y = fb;
        if (D_001D4B60 < 3) {
            fill_words(hero_model_shrink_layers, 0, 0x40);
            fill_words(hero_model_shrink_layers + 0x40, 0, 0x40);
            for (j3 = 0; j3 < 2; j3++) {
                a = hero_model_shrink_layers + j3 * 0x40;
                joint_layer_hook((s32)vendor_screen.objs, 0x16 + j3, a);
                a->unk_20 = 0.01f;
                a->unk_24 = 0.01f;
                a->unk_28 = 0.01f;
            }
        }
        tail:
        to = vendor_screen.objs;
        ix = to->unk_42 * 4;
        ta = (struct VendorPreviewRecord3 *)((VendorPreviewDataView *)(to->unk_24 + ix))->unk_48;
        if (ta->unk_1C & 0xF0000000) {
            jx = to->unk_40 * 4;
            anim_frame_unpack((u8 *)&ta->unk_1C + ta->unk_10 * 4 + ta->unk_13 * 4, ((VendorPreviewDataView2 *)((u8 *)ta + jx))->unk_1C, vendor_screen.unk_20, ((u8 *)to->unk_24)[8]);
            to->unk_58 = vendor_screen.unk_20;
        }
        ix2 = to->unk_43 * 4;
        ta = (struct VendorPreviewRecord3 *)((VendorPreviewIx2 *)(to->unk_24 + ix2))->unk_48;
        if (ta->unk_1C & 0xF0000000) {
            jx2 = to->unk_41 * 4;
            anim_frame_unpack((u8 *)&ta->unk_1C + ta->unk_10 * 4 + ta->unk_13 * 4, ((VendorPreviewJx2 *)((u8 *)ta + jx2))->unk_1C, vendor_screen.unk_24, ((u8 *)to->unk_24)[8]);
            to->unk_5C = vendor_screen.unk_24;
        }
        vendor_screen.ffC0 = -9.0f;
        vendor_screen.ffC4 = 3.25f;
        pp = (struct DisplayIs50hz *)display_is_50hz;
        vendor_screen.ffC8 = (pp->unk_AD != 0) ? -0.02f : 0.5f;
        vendor_screen.ff94 = 3.5f;
        vendor_screen.unk_88 = 1;
        vendor_screen.unk_98 = 0;
        vendor_screen.unk_89 = 0;
        vendor_screen.f8c = 0;
        return;
    }

    if (mode == 2) {
        sel = vendor_screen.cur;
        eb = vendor_screen.v.x24.e;
        ep = &eb[sel].e;
        vendor_screen.idx = 10;
        vendor_screen.f4c = (ship_config & ~*ep) | vendor_screen.v.x24.e[sel].unk_04;
        tm = (u8 *)D_0016C580[0];
        parts[0] = (u32)((s32)*(s16 *)(tm + 0xAA) << 16);
        if (*ep == 3) parts[0] |= 0x80000000;
        {
            s32 v = *(s16 *)((u8 *)D_L01_001D6700 + ((vendor_screen.f4c & 0xC) >> 1));
            parts[1] = (u32)(v << 16);
            parts[2] = parts[1] | 0x8000;
            if (*ep == 0xC) { parts[1] |= 0x80000000; parts[2] |= 0x80000000; }
        }
        sz = 0x24;
        {
            s32 v = D_L01_001D670C;
            parts[3] = (u32)(v << 16);
            parts[4] = parts[3] | 0x8000;
            if (*ep == 0xC00) { parts[3] |= 0x80000000; parts[4] |= 0x80000000; }
        }
        {
            s32 v = D_L01_001D6706;
            parts[5] = (u32)(v << 16);
            if (*ep == 0x30) parts[5] |= 0x80000000;
        }
        {
            s32 v = D_L01_001D6708;
            parts[6] = (u32)(v << 16);
            parts[7] = parts[6] | 0x8000;
            if (*ep == 0x40) { parts[6] |= 0x80000000; parts[7] |= 0x80000000; }
        }
        {
            s32 v = D_L01_001D670A;
            parts[8] = (u32)(v << 16);
            parts[9] = parts[8] | 0x8000;
            if (*ep == 0x200) { parts[8] |= 0x80000000; parts[9] |= 0x80000000; }
        }
        vendor_screen.fa0 = 0;
        parts[vendor_screen.idx++] = 0x10E30000;
        if (*ep == 0xC00 || *ep == 0x200 || *ep == 0xC || *ep == 3 || *ep == 0x40) {
            vendor_screen.ffA4 = 0.346f;
            vendor_screen.ffA8 = 0.3227f;
            vendor_screen.ffAC = angle_add(0.8566f, 3.1415927f);
        } else if (*ep == 0x30 || *ep == 0x2000) {
            vendor_screen.ffA4 = 0.0225f;
            vendor_screen.ffA8 = 0.0239f;
            vendor_screen.ffAC = angle_sub(-3.0301f, 1.5707964f);
        } else {
            e = *(s32 *)((u8 *)eb + sel * sz);
            if (e == 0x1000 || e == 0x180) {
                vendor_screen.ffA4 = -0.587f;
                vendor_screen.ffA8 = 0.165f;
                vendor_screen.ffAC = angle_add(2.055f, 1.5707964f);
            } else if (e == 0x1F0000) {
                od1 = sel & 1;
                vendor_screen.ffA4 = (u8)od1 ? 0.533f : 0.566f;
                odd = sel & 1;
                vendor_screen.ffA8 = (u8)odd ? 0.3203f : 0.165f;
                if ((u8)odd) cv2 = 0.6699f; else cv2 = 1.4345f;
                vendor_screen.ffAC = angle_add(cv2, 3.1415927f);
            } else if (e == 0xC000) {
                vendor_screen.ffA4 = -0.5f;
                vendor_screen.ffA8 = -0.4f;
                vendor_screen.ffAC = angle_sub(-2.1f, 1.5707964f);
            } else {
                vendor_screen.ffA4 = 0;
                vendor_screen.ffA8 = 0;
                vendor_screen.ffAC = -1.5707964f;
            }
        }
        vendor_screen.unk_54[0] = -1;
        vendor_screen.unk_54[1] = -1;
        highlight_count = 0;
        sq = parts;
        for (i = 0; i < vendor_screen.idx; i = i + 1) {
            pl = (struct DisplayIs50hz *)display_is_50hz;
            highlight_bit = 0x80000000;
            preview_moby = vendor_screen.objs + (i << 8);
            moby_init(preview_moby, ((VendorPreviewData *)(&sq[i]))->unk_02 & 0x7FFF);
            moby_pack_render_fields(preview_moby, 0x202020, 0xE, 0xE, 0);
            if (sq[i] & highlight_bit) {
                vendor_screen.unk_54[highlight_count] = i;
                highlight_count++;
            }
            if (preview_moby->metal_dist != 0) preview_moby->metal_dist = 0xF;
            preview_moby->draw_dist = 0x100;
            preview_moby->in_view = 1;
            preview_moby->glow_color = 0x80808080;
            preview_moby->update_dist = 0;
            preview_moby->mode_flags = *(u16 *)&sq[i] | 0x2010;
            preview_moby->opacity = 0xFF;
            preview_moby->state = 0;
            preview_moby->collision = 0;
            preview_moby->scale = 1.0f;
            vendor_screen.ffC0 = -12.0f;
            vendor_screen.ff94 = 1.0f;
            vendor_screen.ffC4 = 0;
            fl = pl->unk_AD != 0;
            cv = fl ? 1.45f : 2.0f;
            vendor_screen.ffC8 = cv;
            *(s32 *)&preview_moby->rotation.x = 0;
            *(s32 *)&preview_moby->rotation.y = 0;
            preview_moby->rotation.z = -1.5707964f;
            moby_update_bounds(preview_moby);
        }
        vendor_screen.unk_88 = 1;
        vendor_screen.unk_98 = 0;
        vendor_screen.unk_89 = 0;
        vendor_screen.f8c = 0;
        if (vendor_loaded_ship_hull != (vendor_screen.f4c & 3)) {
            ship_load(vendor_screen.f4c & 3);
            vendor_loaded_ship_hull = vendor_screen.f4c & 3;
        }
        fv = (((VendorPreviewVendorScreen *)(&vendor_screen))->unk_4E) & 0x1F;
        if (D_0016C580[12] != fv) texture_slot_load(fv);
        return;
    }

    if (mode == 0) {
    vendor_screen.unk_750 = 0;
    sel0 = vendor_screen.cur;
    {
        s32 t = vendor_screen.v.e14[sel0].ammo;
        if (t == 1) {
            moby_init(preview_moby, 0xCDB);
            moby_pack_render_fields(preview_moby, 0x202020, 0xE, 0xE, 0);
            preview_moby->draw_dist = 0x40;
            preview_moby->glow_color = 0x80808080;
            preview_moby->mode_flags = 0x2010;
            preview_moby->in_view = t;
            preview_moby->bangles = 1;
            preview_moby->update_dist = 0;
            preview_moby->opacity = 0;
            preview_moby->state = 0;
            preview_moby->collision = 0;
            vendor_screen.ff94 = 3.5f;
            *(vu0_q *)&vendor_screen.ffC0 = *(vu0_q *)vendor_ammo_preview_position;
            if (((struct DisplayIs50hz *) display_is_50hz)->unk_AD != 0) {
                vendor_screen.ffC8 = vendor_screen.ffC8 - 0.55f;
            }
            *(s32 *)&preview_moby->rotation.x = 0;
            *(s32 *)&preview_moby->rotation.y = 0;
            *(s32 *)&preview_moby->rotation.z = 0;
            vendor_screen.unk_98 = 0;
            moby_update_bounds(preview_moby);
            vendor_screen.f8c = 0;
            vendor_screen.unk_89 = 0;
            vendor_screen.unk_88 = 1;
            return;
        }
        if (vendor_screen.v.e14[sel0].unk_11 != 0) {
            weapon_row_at_level(row_copy, vendor_screen.v.e14[sel0].item_weapon_row_index, 2);
            vendor_set_message((s32)text_get(((VendorPreviewRowCopy *)row_copy)->unk_42));
        } else {
            e0 = vendor_screen.v.e14[sel0].item_weapon_row_index;
            pq = weapon_table_l01;
            vendor_set_message((s32)text_get(((VendorPreviewDataEntry *)pq)[item_weapon_rows[e0]].unk_42));
        }
        disc_read_update(1);
        gadget_read_file(vendor_screen.v.e14[vendor_screen.cur].class_id, vendor_screen.f1c);
        vendor_screen.unk_89 = 1;
        vendor_screen.unk_70 = vendor_screen.cur;
        vendor_screen.unk_88 = 0;
        return;
    }
    }
    vendor_screen.unk_89 = 0;
    vendor_screen.unk_88 = 0;
}
/* localdecomp:end func_L01_004BF980 */
