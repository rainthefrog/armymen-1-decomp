#ifndef AM_MAP_LAYERS_H
#define AM_MAP_LAYERS_H

struct MapTileLayer {
    uint8_t unknown_0x000[8];
    uint16_t *tiles;
};
AM_STATIC_ASSERT(sizeof(struct MapTileLayer) == 12, "0x4e306c: stride 12 (0x40c3f3..0x40c40f)");

#define g_mapTileLayers_typed ((struct MapTileLayer *)am_addr_0x4e306c)

#endif
