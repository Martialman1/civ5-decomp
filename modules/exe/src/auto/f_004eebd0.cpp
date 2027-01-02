// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
#include <string.h>
// Empties the overlay's texts: each of the sixteen grids starts again, over the whole map, and no text is left.
// src: GUESS (confidence: low) [0x00c16594]
extern float g_fMapWidth_0055c100;
// src: GUESS (confidence: low) [0x00c16598]
extern float g_fMapHeight_00c16598;
// src: GUESS (confidence: low) [0x00a2b694]
extern float g_fCellWidth_00a2b694;
// src: GUESS (confidence: low) [0x00a2b698]
extern float g_fCellHeight_00a2b698;
// src: GUESS (confidence: low)
struct Point_004eebd0
{
    // src: GUESS (confidence: low)
    __forceinline Point_004eebd0() {}
    // src: GUESS (confidence: low)
    __forceinline Point_004eebd0(float fX, float fY) : y(fY), x(fX) {}
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Bounds_004eebd0
{
    // src: GUESS (confidence: low)
    __forceinline Bounds_004eebd0(Point_004eebd0 a, Point_004eebd0 b) : m_fLeft(a.x), m_fTop(a.y), m_fRight(b.x),
        m_fBottom(b.y) {}
    float m_fLeft;  // src: GUESS (confidence: low)
    float m_fTop;  // src: GUESS (confidence: low)
    float m_fRight;  // src: GUESS (confidence: low)
    float m_fBottom;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class FBin2D
{
public:
    // src: GUESS (confidence: low) [0x004ee270]
    void Init_004ee270();
};
// src: GUESS (confidence: low)
class Grid_004ee820
{
public:
    // src: GUESS (confidence: low) [0x004ee820]
    void Clear();
    // src: GUESS (confidence: low)
    __forceinline void Start(Bounds_004eebd0 kBounds, int iColumns, int iRows)
    {
        Clear();
        m_kBounds = kBounds;
        m_iColumns = iColumns;
        m_iRows = iRows;
        ((FBin2D*)this)->Init_004ee270();
    }  // src: GUESS (confidence: low)
    Bounds_004eebd0 m_kBounds;  // src: GUESS (confidence: low)
    int m_ai10[3];  // src: GUESS (confidence: low)
    int m_iColumns;  // src: GUESS (confidence: low)
    int m_iRows;  // src: GUESS (confidence: low)
    int m_i24;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Third_00651e50
{
public:
    // src: GUESS (confidence: low) [0x004eebd0]
    void Clear();
    int m_ai00[6];  // src: GUESS (confidence: low)
    char m_acGrids[16 * sizeof(Grid_004ee820)];  // +0x18, src: GUESS (confidence: low)
    int m_i298;  // src: GUESS (confidence: low)
    int m_i29c;  // src: GUESS (confidence: low)
    int m_i2a0;  // src: GUESS (confidence: low)
    int m_i2a4;  // src: GUESS (confidence: low)
};
void Third_00651e50::Clear()
{
    Point_004eebd0 kMin;
    Point_004eebd0 kMax;
    float fWidth = g_fMapWidth_0055c100 / g_fCellWidth_00a2b694;
    kMin.x = fWidth * -0.5f;
    float fHeight = g_fMapHeight_00c16598 / g_fCellHeight_00a2b698;
    kMin.y = fHeight * -0.5f;
    kMax.x = fWidth * 0.5f;
    kMax.y = fHeight * 0.5f;
    Bounds_004eebd0 kBounds(kMin, kMax);
    for (int i = 0; i < 16; ++i)
        ((Grid_004ee820*)m_acGrids)[i].Start(kBounds, 0x100, 0x100);
    memset(&m_i298, 0, 16);
}
