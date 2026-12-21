#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_select_camera_fog */
__asm__(".extern mp_default_fog_red, 16");
__asm__(".extern mp_default_fog_green, 16");
__asm__(".extern mp_default_fog_blue, 16");
__asm__(".extern mp_default_fog_near_distance, 16");
__asm__(".extern mp_default_fog_far_distance, 16");
__asm__(".extern mp_default_fog_near_intensity, 16");
__asm__(".extern mp_default_fog_far_intensity, 16");
typedef struct {
    u8 pad[0x450];
    s32 alternateFog;
} FogCamera;

typedef struct {
    u8 p0[0x228];
    f32 nearDistance;
    f32 farDistance;
    u8 p230[8];
    f32 nearIntensity;
    f32 farIntensity;
    u8 p240[0x10];
    s32 red;
    s32 green;
    s32 blue;
} FogView;

extern u8 mp_camera_table_0027C3E8[];
extern FogView mp_view_parameters;
extern u8 mp_alternate_fog_red, mp_alternate_fog_green, mp_alternate_fog_blue;
extern u8 mp_default_fog_red, mp_default_fog_green, mp_default_fog_blue;
extern f32 mp_alternate_fog_near_distance, mp_alternate_fog_far_distance, mp_alternate_fog_near_intensity, mp_alternate_fog_far_intensity;
extern f32 mp_default_fog_near_distance, mp_default_fog_far_distance, mp_default_fog_near_intensity, mp_default_fog_far_intensity;
extern s32 mp_view_depth_limit, D_002441F8;
extern void mp_rebuild_projection();

/* mp_select_camera_fog: Choose the normal or alternate fog colour, distance limits and
   intensities for cameraIndex. Rebuild the projection with those settings. */
void mp_select_camera_fog(s32 cameraIndex) {
    s32 depthLimit;

    if (((FogCamera *)(cameraIndex * 0x460 + (s32)mp_camera_table_0027C3E8))->alternateFog != 0) {
        mp_view_parameters.red = mp_alternate_fog_red;
        mp_view_parameters.green = mp_alternate_fog_green;
        mp_view_parameters.blue = mp_alternate_fog_blue;
        mp_view_parameters.nearDistance = mp_alternate_fog_near_distance;
        mp_view_parameters.farDistance = mp_alternate_fog_far_distance;
        mp_view_parameters.nearIntensity = mp_alternate_fog_near_intensity;
        mp_view_parameters.farIntensity = mp_alternate_fog_far_intensity;
        depthLimit = 0x40000;
    } else {
        mp_view_parameters.red = mp_default_fog_red;
        mp_view_parameters.green = mp_default_fog_green;
        mp_view_parameters.blue = mp_default_fog_blue;
        mp_view_parameters.nearDistance = mp_default_fog_near_distance;
        mp_view_parameters.farDistance = mp_default_fog_far_distance;
        mp_view_parameters.nearIntensity = mp_default_fog_near_intensity;
        mp_view_parameters.farIntensity = mp_default_fog_far_intensity;
        depthLimit = 0x7D0000;
    }

    mp_view_depth_limit = depthLimit;
    mp_rebuild_projection();
    D_002441F8 = 0;
}
/* localdecomp:end mp_select_camera_fog */

/* localdecomp:start mp_find_visibility_cell */
extern unsigned char *mp_visibility_grid __attribute__((section(".sdata")));

/* mp_find_visibility_cell: Look up integer x, y and z in the sparse visibility grid. Return the
   address of the 128-byte mask, or zero for a missing cell. */
int mp_find_visibility_cell(int x, int y, int z)
{
    unsigned char *grid = mp_visibility_grid;
    unsigned char *masks = grid + *(int *)grid;
    unsigned short *node = (unsigned short *)(grid + 4);
    int zIndex;
    int yIndex;
    int xIndex;
    /* The grid stores word offsets at the Z and Y levels and mask indices at X. */
    zIndex = z - node[0];
    if (zIndex < 0) return 0;
    if (!(zIndex < node[1])) return 0;
    if (!node[zIndex + 2]) return 0;
    node = (unsigned short *)(grid + node[zIndex + 2] * 4);
    yIndex = y - node[0];
    if (yIndex < 0) return 0;
    if (!(yIndex < node[1])) return 0;
    if (!node[yIndex + 2]) return 0;
    node = (unsigned short *)(grid + node[yIndex + 2] * 4);
    xIndex = x - node[0];
    if (xIndex < 0 || !(xIndex < node[1])) return 0;
    if (node[xIndex + 2] == 0xFFFF) return 0;
    return (int)(masks + node[xIndex + 2] * 128);
}
/* localdecomp:end mp_find_visibility_cell */

/* localdecomp:start mp_probe_visibility_neighbors */
extern s32 mp_find_visibility_cell();
/* mp_probe_visibility_neighbors: Probe the closer of two grid positions first, using fraction
   along their axis. Try the other on a miss. The caller uses the last lookup result through a
   cast. */
void mp_probe_visibility_neighbors(s32 lowX, s32 lowY, s32 lowZ, s32 highX, s32 highY, s32 highZ, f32 fraction) {
    s32 fallbackX;
    s32 fallbackY;
    s32 fallbackZ;

    if (fraction < 0.5f) {
        if (((s32 (*)())mp_find_visibility_cell)() == 0) {
            fallbackX = highX;
            fallbackY = highY;
            fallbackZ = highZ;
            goto block_5;
        }
    } else if (((s32 (*)())mp_find_visibility_cell)(highX, highY, highZ) == 0) {
        fallbackX = lowX;
        fallbackY = lowY;
        fallbackZ = lowZ;
block_5:
        ((s32 (*)())mp_find_visibility_cell)(fallbackX, fallbackY, fallbackZ);
    }
}
/* localdecomp:end mp_probe_visibility_neighbors */

/* localdecomp:start mp_update_visibility_mask */
extern s32 mp_find_visibility_cell(s32, s32, s32);
extern void func_00280220(void *, void *, s32);
typedef struct { u8 bytes[16]; } __attribute__((aligned(16))) VisibilityWord;
extern VisibilityWord mp_camera_position_short[];
typedef struct { u8 pad[0x140]; f32 x, y, z; } VisibilityEye;
typedef struct { f32 x, y, z, w; u8 masks[1][0x80]; } DirectionalMasks;
extern VisibilityEye mp_active_camera;
extern DirectionalMasks *mp_octant_visibility, *mp_sector_visibility, *mp_alternate_sector_visibility;
extern u8 *mp_last_visibility_masks[2];
extern s32 mp_visibility_grid_miss;
extern s32 mp_visibility_fallback_mode_short;
extern s32 mp_visibility_view_index;
extern u8 mp_combined_visibility_mask[];
extern s32 mp_active_visibility_mask_short[];
extern void func_00280130(void *, s32, s32);
extern void func_00280158(void *, s32);
extern void func_00280248(void *, void *, s32, s32);
extern f32 func_00280380(void *, void *);
extern f32 func_002804C8(f32, f32);
extern void mp_probe_visibility_neighbors(s32, s32, s32, s32, s32, s32, f32);

/* mp_update_visibility_mask: Select the camera's visibility mask. On a grid miss combine
   neighbours or use a directional or cached mask. The caller uses the updated mask. There is no
   explicit return value. */
s32 mp_update_visibility_mask(void) {
    f32 origin[4];
    f32 delta[4];
    s32 cellX = mp_active_camera.x * 0.25f;
    s32 cellY = mp_active_camera.y * 0.25f;
    s32 cellZ = mp_active_camera.z * 0.25f;
    u8 *mask = (u8 *)mp_find_visibility_cell(cellX, cellY, cellZ);
    if (mask != 0) {
        mp_visibility_grid_miss = 0;
        func_00280220(mp_active_visibility_mask_short, mask, 0x80);
        mp_last_visibility_masks[mp_visibility_view_index] = mask;
    } else {
        mp_visibility_grid_miss = 1;
        if (mp_visibility_fallback_mode_short == 0) {
            s32 xChoice = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))mp_probe_visibility_neighbors)(cellX - 1, cellY, cellZ, cellX + 1, cellY, cellZ, mp_active_camera.x * 0.25f - cellX);
            s32 yChoice = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))mp_probe_visibility_neighbors)(cellX, cellY - 1, cellZ, cellX, cellY + 1, cellZ, mp_active_camera.y * 0.25f - cellY);
            s32 zChoice = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))mp_probe_visibility_neighbors)(cellX, cellY, cellZ - 1, cellX, cellY, cellZ + 1, mp_active_camera.z * 0.25f - cellZ);
            if (xChoice != 0 || yChoice != 0 || zChoice != 0) {
                func_00280158(mp_combined_visibility_mask, 0x80);
                if (xChoice != 0) func_00280248(mp_combined_visibility_mask, mp_combined_visibility_mask, xChoice, 0x80);
                if (yChoice != 0) func_00280248(mp_combined_visibility_mask, mp_combined_visibility_mask, yChoice, 0x80);
                if (zChoice != 0) func_00280248(mp_combined_visibility_mask, mp_combined_visibility_mask, zChoice, 0x80);
                mask = mp_combined_visibility_mask;
                mp_last_visibility_masks[mp_visibility_view_index] = mask;
                func_00280220(mp_active_visibility_mask_short, mask, 0x80);
            }
        }
        if (mask == 0) {
            switch (mp_visibility_fallback_mode_short) {
            case 2:
                if (mp_octant_visibility != 0) {
                    DirectionalMasks *octants = mp_octant_visibility;
                    s32 xChoice = mp_active_camera.x - octants->x > 0.0f;
                    s32 yChoice = mp_active_camera.y - octants->y > 0.0f;
                    s32 zChoice = mp_active_camera.z - octants->z > 0.0f;
                    func_00280220(mp_active_visibility_mask_short, octants->masks[zChoice + yChoice * 2 + xChoice * 4], 0x80);
                    break;
                }
                goto case0;
            case 3:
                if (mp_sector_visibility != 0) {
                    s32 sector = 0;
                    origin[0] = mp_sector_visibility->x;
                    origin[1] = mp_sector_visibility->y;
                    origin[2] = mp_sector_visibility->z;
                    origin[3] = 0.0f;
                    delta[0] = mp_active_camera.x - origin[0];
                    delta[1] = mp_active_camera.y - origin[1];
                    delta[2] = mp_active_camera.z - origin[2];
                    delta[3] = 0.0f;
                    if (delta[0] > 0.0f && delta[1] > 0.0f) {
                        sector = (s32)(func_002804C8(delta[0], delta[1]) * 32.0f / 3.1415927f) << 6;
                        delta[0] = func_00280380(&mp_active_camera.x, origin);
                    } else if (delta[0] <= 0.0f && delta[1] > 0.0f) {
                        sector = 0x400;
                        if (delta[0] == 0.0f) delta[0] = delta[1];
                        else {
                            sector = ((s32)(func_002804C8(delta[1], 0.0f - delta[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            delta[0] = func_00280380(mp_camera_position_short, origin);
                        }
                    } else if (delta[0] < 0.0f && delta[1] < 0.0f) {
                        sector = (s32)(func_002804C8(0.0f - delta[0], 0.0f - delta[1]) * 32.0f / 3.1415927f) << 6;
                        delta[0] = 0.0f - func_00280380(mp_camera_position_short, origin);
                    } else if (delta[0] >= 0.0f && delta[1] < 0.0f) {
                        sector = 0x400;
                        if (delta[0] == 0.0f) delta[0] = delta[1];
                        else {
                            sector = ((s32)(func_002804C8(0.0f - delta[1], delta[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            delta[0] = 0.0f - func_00280380(mp_camera_position_short, origin);
                        }
                    }
                    if (delta[2] > 0.0f && delta[0] > 0.0f) {
                        sector += (s32)(func_002804C8(delta[2], delta[0]) * 32.0f / 3.1415927f);
                    } else if (delta[2] <= 0.0f && delta[0] > 0.0f) {
                        sector += 0x10;
                        if (delta[2] != 0.0f) sector += (s32)(func_002804C8(delta[0], 0.0f - delta[2]) * 32.0f / 3.1415927f);
                    } else if (delta[2] < 0.0f && delta[0] <= 0.0f) {
                        sector += 0x20;
                        if (delta[0] != 0.0f) sector += (s32)(func_002804C8(0.0f - delta[2], 0.0f - delta[0]) * 32.0f / 3.1415927f);
                    } else if (delta[2] >= 0.0f && delta[0] < 0.0f) {
                        sector += 0x30;
                        if (delta[2] != 0.0f) sector += (s32)(func_002804C8(0.0f - delta[0], delta[2]) * 32.0f / 3.1415927f);
                    }
                    func_00280220(mp_active_visibility_mask_short, mp_sector_visibility->masks[sector], 0x80);
                    break;
                }
            case0:
            case 0:
                if (mp_last_visibility_masks[mp_visibility_view_index] != 0) {
                    func_00280220(mp_active_visibility_mask_short, mp_last_visibility_masks[mp_visibility_view_index], 0x80);
                    break;
                }
            case 1:
                func_00280130(mp_active_visibility_mask_short, -1, 0x80);
                break;
            case 4:
                if (mp_alternate_sector_visibility != 0) {
                    s32 sector = 0;
                    origin[0] = mp_alternate_sector_visibility->x;
                    origin[1] = mp_alternate_sector_visibility->y;
                    origin[2] = mp_alternate_sector_visibility->z;
                    origin[3] = 0.0f;
                    delta[0] = mp_active_camera.x - origin[0];
                    delta[1] = mp_active_camera.y - origin[1];
                    delta[2] = mp_active_camera.z - origin[2];
                    delta[3] = 0.0f;
                    if (delta[0] > 0.0f && delta[1] > 0.0f) {
                        sector = (s32)(func_002804C8(delta[0], delta[1]) * 32.0f / 3.1415927f) << 6;
                        delta[0] = func_00280380(&mp_active_camera.x, origin);
                    } else if (delta[0] <= 0.0f && delta[1] > 0.0f) {
                        sector = 0x400;
                        if (delta[0] == 0.0f) delta[0] = delta[1];
                        else {
                            sector = ((s32)(func_002804C8(delta[1], 0.0f - delta[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            delta[0] = func_00280380(mp_camera_position_short, origin);
                        }
                    } else if (delta[0] < 0.0f && delta[1] < 0.0f) {
                        sector = (s32)(func_002804C8(0.0f - delta[0], 0.0f - delta[1]) * 32.0f / 3.1415927f) << 6;
                        delta[0] = 0.0f - func_00280380(mp_camera_position_short, origin);
                    } else if (delta[0] >= 0.0f && delta[1] < 0.0f) {
                        sector = 0x400;
                        if (delta[0] == 0.0f) delta[0] = delta[1];
                        else {
                            sector = ((s32)(func_002804C8(0.0f - delta[1], delta[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            delta[0] = 0.0f - func_00280380(mp_camera_position_short, origin);
                        }
                    }
                    if (delta[2] > 0.0f && delta[0] > 0.0f) {
                        sector += (s32)(func_002804C8(delta[2], delta[0]) * 32.0f / 3.1415927f);
                    } else if (delta[2] <= 0.0f && delta[0] > 0.0f) {
                        sector += 0x10;
                        if (delta[2] != 0.0f) sector += (s32)(func_002804C8(delta[0], 0.0f - delta[2]) * 32.0f / 3.1415927f);
                    } else if (delta[2] < 0.0f && delta[0] <= 0.0f) {
                        sector += 0x20;
                        if (delta[0] != 0.0f) sector += (s32)(func_002804C8(0.0f - delta[2], 0.0f - delta[0]) * 32.0f / 3.1415927f);
                    } else if (delta[2] >= 0.0f && delta[0] < 0.0f) {
                        sector += 0x30;
                        if (delta[2] != 0.0f) sector += (s32)(func_002804C8(0.0f - delta[0], delta[2]) * 32.0f / 3.1415927f);
                    }
                    func_00280220(mp_active_visibility_mask_short, mp_alternate_sector_visibility->masks[sector], 0x80);
                } else if (mp_last_visibility_masks[mp_visibility_view_index] != 0) {
                    func_00280220(mp_active_visibility_mask_short, mp_last_visibility_masks[mp_visibility_view_index], 0x80);
                } else {
                    func_00280130(mp_active_visibility_mask_short, -1, 0x80);
                }
                break;
            }
        }
    }
    {
        u8 *bytes = (u8 *)mp_active_visibility_mask_short;
        /* Always include the last visibility bit. */
        bytes[0x7F] |= 0x80;
    }
}
/* localdecomp:end mp_update_visibility_mask */

/* localdecomp:start mp_select_visibility_mode */
__asm__(".extern mp_visibility_mode, 16");
extern s32 mp_visibility_mode;
extern s32 mp_active_visibility_mask[];

extern void func_00280130(void *, s32, s32);
extern s32 mp_update_visibility_mask(void);

/* mp_select_visibility_mode: Enable every visibility bit in mode 0 or update the mask from the
   camera in mode 2. Other modes preserve the current mask. */
void mp_select_visibility_mode(void)
{
    if (mp_visibility_mode == 0) {
        func_00280130(mp_active_visibility_mask, -1, 0x80);
    } else if (mp_visibility_mode == 2) {
        mp_update_visibility_mask();
    }
}
/* localdecomp:end mp_select_visibility_mode */
