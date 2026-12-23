#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/map_calibration_for_level.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void copy_level_object_positions();
/* --- end of declarations from other files --- */

/* localdecomp:start func_0039FDA0 */
typedef struct { u8 b[0x20]; } MapCalibration;
typedef struct { u8 p0[0x80]; f32 f80; f32 f84; f32 f88; } HeroMapPosition;
__asm__(".extern D_001D68E0, 8");
__asm__(".extern D_001D6900, 8");
__asm__(".extern D_001D6920, 8");
__asm__(".extern D_001D6960, 8");
__asm__(".extern D_001D69A0, 8");
__asm__(".extern D_001D69E0, 8");
__asm__(".extern D_001D6A20, 8");
__asm__(".extern D_001D6A40, 8");
__asm__(".extern D_001D6A60, 8");
extern u8 D_001D68E0[8];
extern u8 D_001D6900[8];
extern u8 D_001D6920[8];
extern u8 D_001D6960[8];
extern u8 D_001D6980[8];
extern u8 D_001D69A0[8];
extern u8 D_001D69C0[8];
extern u8 D_001D69E0[8];
extern u8 D_001D6A00[8];
extern u8 D_001D6A20[8];
extern u8 D_001D6A40[8];
extern u8 D_001D6A60[8];
extern MapCalibration level_map_calibrations[];
extern MapCalibration D_00334398;
extern MapCalibration D_00334378;
extern MapCalibration D_00334358;
extern MapCalibration D_00333CD8;
extern MapCalibration D_00333E18;
extern MapCalibration D_00333E58;
extern MapCalibration D_00333E98;
extern s32 map_sub_area_current[];
extern f32 hero_position[];
extern u8 hero_body_kind[];
extern HeroMapPosition hero;
/* Returns the 32-byte map calibration record (two pairs of world points and their map points)
   for a level. Some levels pick a different record by area (-1 for the current area) or by where
   the hero is. */
MapCalibration *map_calibration_for_level(s32 level, s32 area) {
    s32 area_index;
    f32 x, y;
    if (area == -1) area_index = map_sub_area_current[0] - 1; else area_index = area;
    if (area == -1) area = map_sub_area_current[0];
    switch (level) {
    case 1:
        if (hero_position[0] <= 300.0f) return (MapCalibration *)D_001D68E0;
        return &level_map_calibrations[level];
    case 2:
        x = hero.f80;
        if (116.91f <= x) {
            y = hero.f84;
            if (y <= 331.38f && x <= 276.94f && 155.16f <= y) return (MapCalibration *)D_001D6900;
        }
        return &level_map_calibrations[level];
    case 3:
        x = hero_position[0];
        if (452.0f < x) return &D_00334398;
        if (261.0f < x) return &D_00334378;
        return &D_00334358;
    case 4:
        if (area > 0) return (MapCalibration *)D_001D6920 + area_index;
        break;
    case 7:
        if (hero.f88 < 130.0f) return (MapCalibration *)D_001D6980;
        if (600.0f < hero.f84) return (MapCalibration *)D_001D6960;
        return &level_map_calibrations[level];
    case 9:
        if (area == 2) return (MapCalibration *)D_001D69A0;
        if (area == 1) return (MapCalibration *)D_001D69C0;
        return &D_00333CD8;
    case 10:
        if (area > 0) return (MapCalibration *)D_001D6A00;
        return (MapCalibration *)D_001D69E0;
    case 19:
        if (area > 0) return (MapCalibration *)D_001D6A20;
        return &D_00333E18;
    case 21:
        if (525.0f < hero_position[0]) return (MapCalibration *)D_001D6A40;
        return &D_00333E58;
    case 23:
        if (hero_body_kind[0] == 2) return (MapCalibration *)D_001D6A60;
        return &D_00333E98;
    case 5: case 6: case 8: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 20: case 22:
        break;
    }
    return &level_map_calibrations[level];
}
/* localdecomp:end func_0039FDA0 */

LINKER_REMNANT("asm/remnants", func_003A0080);

/* `copy_level_object_positions`: from the US C of func_0039B0F8 (rac3-uya-decomp, commit 13cf5c5), matched here with
   this file's flags. */


/* localdecomp:start func_003A0090 */
extern u32 level_current;
__asm__(".extern D_001D545C_003A0090, 16");
typedef struct { u8 pad[0x10]; f32 f10; f32 f14; u8 pad2[0xE0]; f32 fF8; } MapMarkerMoby;
typedef struct { f32 x, y, z, w; } MapMarkerPosition;
/* retail reaches 0x1D545C with lui/lw (destination reused), not through $gp:
   the load goes through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did) */
extern s32 map_marker_level_ranges[];
extern MapMarkerMoby *map_marker_mobys[];
extern MapMarkerPosition map_saved_icon_positions[];
/* For levels below 19, copies the current position of each of the level's mobys listed for it
   into the point table at `map_saved_icon_positions`, probably the map markers. */
void copy_level_object_positions(void) {
    u32 level = level_current;
    s32 i;
    if (level < 0x13) {
        for (i = map_marker_level_ranges[level]; i < map_marker_level_ranges[level + 1]; i++) {
            MapMarkerMoby *moby = map_marker_mobys[i];
            if (moby) {
                map_saved_icon_positions[i].x = moby->f10;
                map_saved_icon_positions[i].y = moby->f14;
                map_saved_icon_positions[i].z = moby->fF8;
            }
        }
    }
}
/* localdecomp:end func_003A0090 */

LINKER_REMNANT("asm/remnants", func_003A0130);

ASM_FUNC("asm/handwritten", func_003A0138);
