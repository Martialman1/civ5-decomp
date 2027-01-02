// c5d-cflags: -/EHsc -/arch:SSE2 +/arch:SSE
// Finds the kinds of ground in one cell of the terrain: counts them over the cell's tiles and a border of two tiles, and
// keeps the eight most frequent ones. Steep tiles count for the kind that shows on their side.
#include <math.h>
#include <string.h>

// src: GUESS (confidence: low)
struct Vec3_0053a4d0
{
    // src: GUESS (confidence: low)
    __forceinline Vec3_0053a4d0() : x(0.0f), y(0.0f), z(0.0f) {}
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: medium)
struct Coord_00548980
{
    // src: GUESS (confidence: medium)
    __forceinline Coord_00548980(int x, int y) : m_x(x), m_y(y) {}
    // src: GUESS (confidence: medium)
    __forceinline Coord_00548980(const Coord_00548980& o) : m_x(o.m_x), m_y(o.m_y) {}
    int m_x;  // src: GUESS (confidence: low)
    int m_y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
template <class VALUE> struct Block_0053a4d0
{
    short m_sFlat;  // src: GUESS (confidence: low)
    short m_sPad;   // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    union
    {
        VALUE m_kValue;  // src: GUESS (confidence: low)
        int m_iBlock;    // src: GUESS (confidence: low)
    };
};
// src: GUESS (confidence: low)
template <class VALUE> struct Layer_0053a4d0
{
    // src: GUESS (confidence: low)
    __forceinline VALUE Get(const Coord_00548980& kAt) const
    {
        unsigned int y = kAt.m_y;
        unsigned int x = kAt.m_x;
        const Block_0053a4d0<VALUE>* pBlock = &m_pBlocks[(y >> 4) * m_uBlocksWide + (x >> 4)];
        if (pBlock->m_sFlat != 0)
            return pBlock->m_kValue;
        unsigned int uIndex = (((pBlock->m_iBlock << 4) + (y & 0xf)) << 4) + (x & 0xf);
        return m_pkTiles[uIndex];
    }
    int m_iWidth;                      // src: GUESS (confidence: low)
    int m_iHeight;                     // src: GUESS (confidence: low)
    unsigned int m_uBlocksWide;        // src: GUESS (confidence: low)
    int m_i0c;                         // src: GUESS (confidence: low)
    Block_0053a4d0<VALUE>* m_pBlocks;  // src: GUESS (confidence: low)
    int m_i14;                         // src: GUESS (confidence: low)
    int m_i18;                         // src: GUESS (confidence: low)
    VALUE* m_pkTiles;                  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: medium)
struct MapGrid_00548980
{
    // src: GUESS (confidence: medium) [0x0050cf00]
    Coord_00548980 WrapCoord(int x, int y) const;
};
// src: GUESS (confidence: low)
struct Place_0050dcf0
{
    int m_iX;  // src: GUESS (confidence: low)
    int m_iY;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Size_0050dcf0
{
    // src: GUESS (confidence: low)
    __forceinline Size_0050dcf0(int iWide, int iHigh) : m_iWide(iWide), m_iHigh(iHigh) {}
    int m_iWide;  // src: GUESS (confidence: low)
    int m_iHigh;  // src: GUESS (confidence: low)
};
class Points_0050d0e0;
// src: GUESS (confidence: low)
class Terrain_0050dcf0
{
public:
    // src: GUESS (confidence: low) [0x0050dcf0]
    void GetPoints(const Place_0050dcf0& kPlace, Size_0050dcf0 kSize, Points_0050d0e0* pkPoints);
};
// src: GUESS (confidence: low)
struct Map_0053a4d0 : public MapGrid_00548980
{
    // src: GUESS (confidence: low)
    __forceinline unsigned char GetKind(int x, int y) const { return m_kKinds.Get(WrapCoord(x, y)); }

    int m_ai00[19];                         // src: GUESS (confidence: low)
    Layer_0053a4d0<unsigned char> m_kKinds;  // +0x4c, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Ground_0053a4d0
{
    int m_ai000[335];            // src: GUESS (confidence: low)
    Map_0053a4d0* m_pkMap;       // +0x53c, src: GUESS (confidence: low)
    int m_ai540[178];            // src: GUESS (confidence: low)
    int m_aiBumpy[194];          // +0x808, src: GUESS (confidence: low)
    int m_aiSteep[64];           // +0xb10, src: GUESS (confidence: low)
    unsigned int m_auiFirst[192];  // +0xc10, src: GUESS (confidence: low)
    int m_aiTexture[128];        // +0xf10, src: GUESS (confidence: low)
    unsigned int m_uiKinds;      // +0x1110, src: GUESS (confidence: low)
    int m_ai1114[613];           // src: GUESS (confidence: low)
    unsigned int m_uiWide;       // +0x1aa8, src: GUESS (confidence: low)
    unsigned int m_uiHigh;       // +0x1aac, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00c164d8]
extern int g_iTessellation_00c164d8;

// src: GUESS (confidence: low)
class Map_0053b700
{
public:
    // src: GUESS (confidence: low) [0x0053a4d0]
    void Rebuild();

    int m_ai000[53];              // src: GUESS (confidence: low)
    int m_iWide;                  // +0xd4, src: GUESS (confidence: low)
    int m_iHigh;                  // +0xd8, src: GUESS (confidence: low)
    Place_0050dcf0 m_kPlace;      // +0xdc, src: GUESS (confidence: low)
    int m_ai0e4[22];              // src: GUESS (confidence: low)
    Ground_0053a4d0* m_pkGround;  // +0x13c, src: GUESS (confidence: low)
    int m_ai140[46];              // src: GUESS (confidence: low)
    unsigned int m_uiKinds;       // +0x1f8, src: GUESS (confidence: low)
    unsigned int m_auiKinds[64];  // +0x1fc, src: GUESS (confidence: low)
    int m_iBumpy;                 // +0x2fc, src: GUESS (confidence: low)
    int m_iForced;                // +0x300, src: GUESS (confidence: low)
};

void Map_0053b700::Rebuild()
{
    memset(m_auiKinds, 0, sizeof(m_auiKinds));
    unsigned int auiCount[128];
    memset(auiCount, 0, sizeof(auiCount));
    const int iEndY = m_iHigh + m_kPlace.m_iY + 1;
    const int iEndX = m_iWide + m_kPlace.m_iX + 1;
    Vec3_0053a4d0 akPoints[69 * 69];
    reinterpret_cast<Terrain_0050dcf0*>(m_pkGround->m_pkMap)->GetPoints(m_kPlace, Size_0050dcf0(69, 69),
                                                                       reinterpret_cast<Points_0050d0e0*>(akPoints));
    for (int y = m_kPlace.m_iY - 2; y < iEndY; ++y)
    {
        const unsigned int uiY = (m_pkGround->m_uiHigh + y) % m_pkGround->m_uiHigh;
        for (int x = m_kPlace.m_iX - 2; x < iEndX; ++x)
        {
            const unsigned int uiX = (m_pkGround->m_uiWide + x) % m_pkGround->m_uiWide;
            const unsigned int uiKind = m_pkGround->m_pkMap->GetKind(uiX, uiY);
            unsigned int uiFirst = m_pkGround->m_auiFirst[uiKind];
            Vec3_0053a4d0 kPoint;
            const unsigned int uiCol = x - m_kPlace.m_iX + 2;
            const unsigned int uiRow = y - m_kPlace.m_iY + 2;
            if (uiCol <= 68 && uiRow <= 68)
                kPoint = akPoints[uiRow * 69 + uiCol];
            if (m_pkGround->m_aiSteep[uiKind] == 1)
            {
                if (!(kPoint.z > 0.9f))
                {
                    if (fabsf(kPoint.x) < fabsf(kPoint.y))
                        uiFirst += 1;
                    else
                        uiFirst += 2;
                }
                ++auiCount[uiFirst];
                ++auiCount[uiFirst + 1];
                ++auiCount[uiFirst + 2];
            }
            ++auiCount[uiFirst];
        }
    }
    unsigned int auiSorted[128];
    m_uiKinds = 0;
    for (unsigned int ui = 0; ui < m_pkGround->m_uiKinds; ++ui)
    {
        if (auiCount[ui])
        {
            m_auiKinds[m_uiKinds] = ui;
            auiSorted[m_uiKinds] = auiCount[ui];
            ++m_uiKinds;
        }
    }
    if (m_uiKinds > 8)
    {
        bool bSwapped;
        do
        {
            bSwapped = false;
            for (unsigned int ui = 0; ui < m_uiKinds - 1; ++ui)
            {
                if (auiSorted[ui] < auiSorted[ui + 1])
                {
                    const unsigned int uiCount = auiSorted[ui];
                    auiSorted[ui] = auiSorted[ui + 1];
                    auiSorted[ui + 1] = uiCount;
                    const unsigned int uiKind = m_auiKinds[ui];
                    m_auiKinds[ui] = m_auiKinds[ui + 1];
                    m_auiKinds[ui + 1] = uiKind;
                    bSwapped = true;
                }
            }
        } while (bSwapped);
        m_uiKinds = 8;
    }
    m_iBumpy = 0;
    if (g_iTessellation_00c164d8)
    {
        if (m_iForced)
            m_iBumpy = 1;
        for (unsigned int ui = 0; ui < m_uiKinds; ++ui)
        {
            if (m_pkGround->m_aiBumpy[m_pkGround->m_aiTexture[m_auiKinds[ui]]])
                m_iBumpy = 1;
        }
    }
}
