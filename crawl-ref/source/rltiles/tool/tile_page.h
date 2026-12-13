#ifndef TILE_PAGE_H
#define TILE_PAGE_H

#include <vector>
#include <string>
using namespace std;

class tile;

class tile_page
{
public:
    tile_page();
    virtual ~tile_page();

    int width() const { return m_width; }
    int height() const { return m_height; }
    bool place_images();
    bool write_image(const char *filename);

    int find(const string &enumname) const;
    int find_ctg_start(const string &ctgname) const;
    int find_ctg_end(const string &ctgname) const;
    bool add_synonym(int idx, const string &syn);

    vector<tile*> m_tiles;
    vector<unsigned int> m_counts;
    vector<int> m_texcoords;
    vector<int> m_offsets;
    vector<unsigned int> m_probs;
    vector<unsigned int> m_base_tiles;

protected:
    bool pack_images();
    int m_width;
    int m_height;
};

#endif
