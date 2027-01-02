// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Gets the bins of the terrain's tiles ready for the map's size: 256 steps of the map's scale to a bin, one more for the
// rest, and no tiles in them.
#include <xmmintrin.h>

// src: GUESS (confidence: low)
struct Range_007ae230
{
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00c16594]
extern Range_007ae230 g_kMapSize_007ae230;
// src: GUESS (confidence: low) [0x00a2b694]
extern Range_007ae230 g_kExtra_00a2b694;

// src: GUESS (confidence: low)
struct Vec2_005142b0
{
    // src: GUESS (confidence: low)
    __forceinline Vec2_005142b0() {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_005142b0(float fX, float fY) : x(fX), y(fY) {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_005142b0 operator/(const Vec2_005142b0& k) const { return Vec2_005142b0(x / k.x, y / k.y); }
    // src: GUESS (confidence: low)
    __forceinline Vec2_005142b0 operator*(float f) const { return Vec2_005142b0(x * f, y * f); }
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Rect_005142b0
{
    // src: GUESS (confidence: low)
    __forceinline Rect_005142b0() {}
    // src: GUESS (confidence: low)
    __forceinline Rect_005142b0(const Vec2_005142b0& kA, const Vec2_005142b0& kB) : m_kMin(kA), m_kMax(kB) {}
    Vec2_005142b0 m_kMin;  // src: GUESS (confidence: low)
    Vec2_005142b0 m_kMax;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Grid_005133c0
{
public:
    // src: GUESS (confidence: low) [0x005133c0]
    void Clear();
};
// src: GUESS (confidence: low)
class FBin2D
{
public:
    // src: GUESS (confidence: low) [0x00512990]
    void Init_00512990();
    // src: GUESS (confidence: low)
    __forceinline void Resize(const Rect_005142b0& kArea, int iColumns, int iRows)
    {
        ((Grid_005133c0*)this)->Clear();
        m_kArea = kArea;
        m_iColumns = iColumns;
        m_iRows = iRows;
        Init_00512990();
    }
    Rect_005142b0 m_kArea;    // src: GUESS (confidence: low)
    Vec2_005142b0 m_kScale;   // +0x10, src: GUESS (confidence: low)
    int* m_piCells;           // +0x18, src: GUESS (confidence: low)
    int m_iColumns;           // +0x1c, src: GUESS (confidence: low)
    int m_iRows;              // +0x20, src: GUESS (confidence: low)
    int* m_piOwner;           // +0x24, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class PooledList_0077d5c0
{
public:
    // src: GUESS (confidence: low) [0x0077d5c0]
    void Erase(unsigned int uiFirst, unsigned int uiLast);
    char m_ac00[0x18];       // src: GUESS (confidence: low)
    unsigned int m_uiFirst;  // +0x18, src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline void Clear() { Erase(m_uiFirst, 0xfffffff); }
};
// src: GUESS (confidence: low)
class Scene_00653560
{
public:
    // src: GUESS (confidence: low) [0x005142b0]
    void MakeTiles_005142b0();

private:
    char m_ac00[0x6c];            // src: GUESS (confidence: low)
    FBin2D m_kBins;               // +0x6c, src: GUESS (confidence: low)
    PooledList_0077d5c0 m_kTiles; // +0x94, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Cells_005142b0
{
    int x;  // src: GUESS (confidence: low)
    int y;  // src: GUESS (confidence: low)
};
// Truncates towards zero.
// src: GUESS (confidence: low)
__forceinline int ToInt_005142b0(float f) { return _mm_cvttss_si32(_mm_load_ss(&f)); }

void Scene_00653560::MakeTiles_005142b0()
{
    const float fX = g_kMapSize_007ae230.x / g_kExtra_00a2b694.x;
    const float fY = g_kMapSize_007ae230.y / g_kExtra_00a2b694.y;
    const Vec2_005142b0 kSize(fX, fY);
    Cells_005142b0 kCells;
    kCells.x = ToInt_005142b0(g_kMapSize_007ae230.x / (g_kExtra_00a2b694.x * 256.0f)) + 1;
    kCells.y = ToInt_005142b0(g_kMapSize_007ae230.y / (g_kExtra_00a2b694.y * 256.0f)) + 1;
    const int iColumns = kCells.x;
    const int iRows = kCells.y;
    Rect_005142b0 kArea;
    kArea.m_kMin.x = 0.0f;
    kArea.m_kMin.y = 0.0f;
    kArea.m_kMax.x = kSize.x;
    kArea.m_kMax.y = kSize.y;
    m_kBins.Resize(kArea, iColumns, iRows);
    m_kTiles.Clear();
}
