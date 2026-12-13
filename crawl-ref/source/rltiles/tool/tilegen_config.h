#pragma once

// IDE projects build tilegen directly, without the rltiles Makefile.
#ifndef TILE_GUTTER
#define TILE_GUTTER 0
#endif
#ifndef TILE_DEDUP
#define TILE_DEDUP 0
#endif
#ifndef TILE_PNG_OPT
#define TILE_PNG_OPT 0
#endif

static_assert(TILE_GUTTER >= 0 && TILE_GUTTER <= 2, "Use TILE_GUTTER=0, 1 or 2");
static_assert(TILE_DEDUP == 0 || TILE_DEDUP == 1, "Use TILE_DEDUP=0 or 1");
static_assert(TILE_PNG_OPT == 0 || TILE_PNG_OPT == 1, "Use TILE_PNG_OPT=0 or 1");
