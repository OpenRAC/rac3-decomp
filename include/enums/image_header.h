#ifndef IMAGE_HEADER_H
#define IMAGE_HEADER_H

/* PAL 00397FE8, 003983C8 and 00285A68 read the header at the fixed
 * destination of the image load. See docs/build/targets.md. */
enum { IMAGE_HEADER_ADDRESS = 0x01000000 };

#endif
