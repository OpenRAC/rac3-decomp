#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_render.h"
#include "structs/moby.h"
#include "structs/shared_render_records.h"
#include "vu0.h"


/* declared by functions of L01_003002A8.c, which this file was cut from */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(struct Moby *);

/* localdecomp:start func_L01_003006C0 */
extern void moby_lights_from_hero(struct Moby *);
/* Spawns a light moby (class 0x27F) at pos, copying its settings (radius and color animation,
   timings and flags) from template_data. It follows parent, offset by the vector in offset, or
   by the template's own when offset is 0. Returns the moby, or 0 when none is free. */
struct Moby *light_moby_spawn(struct LightMobyRecord *template_data, vu0_q *position, s32 parent, vu0_q *offset) {
    struct Moby *moby;
    struct LightMobyVars *pvars;
    moby = moby_spawn(639, 128);
    if (moby != 0) {
        moby->update_dist = 255;
        moby->in_view = 1;
        moby->mode_flags |= 1;
        moby->state = 0;
        moby->class_byte = 0;
        pvars = moby->pvar;
        *(vu0_q *)&moby->position = *position;
        if (offset != 0)
            *(vu0_q *)&pvars->unk_00 = *offset;
        else
            pvars->unk_00 = template_data->unk_00;
        pvars->parent = parent;
        moby->draw_dist = template_data->draw_dist;
        pvars->unk_24 = template_data->unk_10;
        pvars->unk_25 = template_data->unk_11;
        pvars->unk_26 = template_data->unk_12;
        pvars->unk_27 = template_data->unk_13;
        pvars->unk_28 = template_data->unk_14;
        pvars->unk_29 = template_data->unk_15;
        pvars->unk_68 = template_data->unk_3D;
        pvars->unk_6C = template_data->unk_40;
        pvars->unk_2A = template_data->unk_16;
        pvars->unk_2B = template_data->unk_17;
        pvars->unk_2C = template_data->unk_18;
        pvars->unk_2D = template_data->unk_19;
        pvars->unk_2E = template_data->unk_1A;
        pvars->unk_69 = template_data->unk_3E;
        pvars->unk_6E = template_data->unk_42;
        pvars->unk_2F = template_data->unk_1B;
        pvars->unk_30 = template_data->unk_1C;
        pvars->unk_31 = template_data->unk_1D;
        pvars->unk_32 = template_data->unk_1E;
        pvars->unk_33 = template_data->unk_1F;
        pvars->unk_6A = template_data->unk_3F;
        pvars->unk_70 = template_data->unk_44;
        pvars->unk_34 = template_data->unk_20;
        pvars->unk_38 = template_data->unk_24;
        pvars->unk_3C = template_data->unk_28;
        pvars->unk_40 = template_data->unk_2C;
        pvars->unk_44 = template_data->unk_30;
        pvars->unk_6B = template_data->unk_48;
        pvars->unk_72 = template_data->unk_46;
        pvars->unk_48 = template_data->unk_34;
        pvars->unk_4C = template_data->unk_38;
        pvars->unk_1C = template_data->unk_49;
        pvars->unk_64 = -1;
        moby_update_bounds(moby);
        moby_lights_from_hero(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_003006C0 */
