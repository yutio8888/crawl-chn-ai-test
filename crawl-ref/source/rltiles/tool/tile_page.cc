#include "tile_page.h"
#include "tile_colour.h"
#include <stdio.h>
#include <string.h>
#include <cassert>
#include "tile.h"
#include <algorithm>
#include <map>

static_assert(TILE_GUTTER >= 0 && TILE_GUTTER <= 2, "Use TILE_GUTTER=0, 1 or 2");
static_assert(TILE_DEDUP == 0 || TILE_DEDUP == 1, "Use TILE_DEDUP=0 or 1");

tile_page::tile_page() : m_width(1024), m_height(0)
{
}

tile_page::~tile_page()
{
    for (unsigned int i = 0; i < m_tiles.size(); i++)
        delete m_tiles[i];

    m_tiles.clear();
    m_counts.clear();
    m_probs.clear();
    m_base_tiles.clear();
}

bool tile_page::place_images()
{
    // locate all the tiles on the page, so we can determine its size
    // and the tex coords.

    m_offsets.clear();
    m_texcoords.clear();

    int ymin, ycur, ymax;
    int xmin, xcur, xmax;
    ymin = ycur = ymax = xmin = xcur = xmax = 0;

    for (unsigned int i = 0; i < m_tiles.size(); i++)
    {
        int ofs_x, ofs_y, tilew, tileh;
        if (m_tiles[i]->shrink())
            m_tiles[i]->get_bounding_box(ofs_x, ofs_y, tilew, tileh);
        else
        {
            ofs_x = 0;
            ofs_y = 0;
            tilew = m_tiles[i]->width();
            tileh = m_tiles[i]->height();
        }

        m_offsets.push_back(ofs_x);
        m_offsets.push_back(ofs_y);
        m_offsets.push_back(m_tiles[i]->width());
        m_offsets.push_back(m_tiles[i]->height());

        if (TILE_GUTTER || TILE_DEDUP)
        {
            m_texcoords.insert(m_texcoords.end(), {0, 0, tilew, tileh});
            continue;
        }

        if (xcur + tilew > m_width)
        {
            ycur = ymin = ymax;
            xcur = xmin = xmax = 0;
        }

        if (tileh + ycur >= ymax)
        {
            if (ycur != ymin)
            {
                ycur = ymin;
                xcur = xmax;
                xmin = xmax = xcur;
            }

            if (xcur + tilew > m_width)
            {
                ycur = ymin = ymax;
                xcur = xmin = xmax = 0;
            }

            if (ycur == ymin)
                ymax = max(ymin + (int)tileh, ymax);
        }

        m_height = ymax;

        m_texcoords.push_back(xcur);
        m_texcoords.push_back(ycur);
        m_texcoords.push_back(xcur + tilew);
        m_texcoords.push_back(ycur + tileh);

        // Only add downwards, stretching out xmax as we go.
        xmax = max(xmax, xcur + (int)tilew);
        xcur = xmin;
        ycur += tileh;
    }

    if (TILE_GUTTER || TILE_DEDUP)
        return pack_images();
    return true;
}

// Physical order is independent of enumeration order. For equal sizes,
// stable_sort preserves the input order and equal skyline heights prefer left.
bool tile_page::pack_images()
{
    vector<size_t> order;
    m_height = 0;
    for (size_t i = 0; i < m_tiles.size(); ++i)
    {
        if (m_texcoords[i*4+2] && m_texcoords[i*4+3])
            order.push_back(i);
    }
    stable_sort(order.begin(), order.end(), [&](size_t a, size_t b) {
        const int *lhs = &m_texcoords[a*4];
        const int *rhs = &m_texcoords[b*4];
        return lhs[3] != rhs[3] ? lhs[3] > rhs[3] : lhs[2] > rhs[2];
    });

    vector<int> skyline(m_width);
    map<pair<int, string>, size_t> seen;
    constexpr int g = TILE_GUTTER;
    for (size_t i : order)
    {
        int *rect = &m_texcoords[i*4];
        const int w = rect[2], h = rect[3];
        if (w + 2*g > m_width)
        {
            fprintf(stderr, "Tile %zu exceeds atlas width with gutter\n", i);
            return false;
        }
        if (TILE_DEDUP)
        {
            // Compare exact emitted bytes, including the canonical transparent
            // colour. Width plus byte count uniquely identifies the shape.
            string body;
            body.reserve(w * h * 4);
            for (int y = 0; y < h; ++y)
                for (int x = 0; x < w; ++x)
                {
                    const auto &pixel = m_tiles[i]->get_pixel(
                        m_offsets[i*4] + x, m_offsets[i*4+1] + y);
                    for (int c = 0; c < 4; ++c)
                        body += pixel.a ? pixel[c] : 0;
                }
            auto match = seen.emplace(make_pair(w, move(body)), i);
            if (!match.second)
            {
                copy_n(&m_texcoords[match.first->second*4], 4, rect);
                continue;
            }
        }

        int left = 0, top = m_height + 1;
        for (int x = 0; x + w + 2*g <= m_width && top; ++x)
        {
            int y = 0;
            for (int j = x; j < x + w + 2*g && y < top; ++j)
                y = max(y, skyline[j]);
            if (y < top)
            {
                left = x;
                top = y;
            }
        }
        const int bottom = top + h + 2*g;
        fill_n(skyline.begin() + left, w + 2*g, bottom);
        m_height = max(m_height, bottom);
        rect[0] = left + g;
        rect[1] = top + g;
        rect[2] = rect[0] + w;
        rect[3] = rect[1] + h;
    }
    return true;
}

int tile_page::find(const string &enumname) const
{
    for (size_t i = 0; i < m_tiles.size(); ++i)
    {
        for (int c = 0; c < m_tiles[i]->enumcount(); ++c)
        {
            if (m_tiles[i]->enumname(c) == enumname)
                return i;
        }
    }

    return -1;
}

int tile_page::find_ctg_start(const string &ctgname) const
{
    for (size_t i = 0; i < m_tiles.size(); ++i)
        if (m_tiles[i]->parts_ctg() == ctgname)
            return i;

    return -1;
}

int tile_page::find_ctg_end(const string &ctgname) const
{
    for (int i = (int)m_tiles.size() - 1; i >= 0; --i)
        if (m_tiles[i]->parts_ctg() == ctgname)
            return i;

    return -1; // dubious...
}

bool tile_page::add_synonym(int idx, const string &syn)
{
    if (idx < 0 || idx >= (int)m_tiles.size())
        return false;

    m_tiles[idx]->add_enumname(syn);
    return true;
}

bool tile_page::write_image(const char *filename)
{
#ifdef USE_TILE
    if (m_width * m_height <= 0)
    {
        fprintf(stderr, "Error: failed to write image. No images placed?\n");
        return false;
    }

    tile_colour *pixels = new tile_colour[m_width * m_height];
    memset(pixels, 0, m_width * m_height * sizeof(tile_colour));

    for (unsigned int i = 0; i < m_tiles.size(); i++)
    {
        int sx = m_texcoords[i*4];
        int sy = m_texcoords[i*4+1];
        int ex = m_texcoords[i*4+2];
        int ey = m_texcoords[i*4+3];
        int wx = ex - sx;
        int wy = ey - sy;
        int ofs_x = m_offsets[i*4];
        int ofs_y = m_offsets[i*4+1];

        if (!wx || !wy)
            continue;
        constexpr int g = TILE_GUTTER;
        for (int y = -g; y < wy + g; y++)
            for (int x = -g; x < wx + g; x++)
            {
                tile_colour &dest = pixels[(sx+x) + (sy+y)*m_width];
                dest = m_tiles[i]->get_pixel(ofs_x + max(0, min(x, wx-1)),
                                             ofs_y + max(0, min(y, wy-1)));

                // Clear colour from transparent areas.
                if (!dest.a)
                    dest = tile_colour::transparent;
            }
    }

    bool success = write_png(filename, pixels, m_width, m_height);
    delete[] pixels;
    return success;
#else
    return true;
#endif
}
