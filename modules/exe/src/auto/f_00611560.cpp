// c5d-cflags: -/EHsc -/GL -/GS +/GS- -/arch:SSE2 +/arch:SSE +/Z7   (debug information: it keeps a copy of the return address when the stack is aligned)
// Gives every loop the hex that its middle lies on, counts the loops of each hex, and hands them to the map's lists.
#include <malloc.h>
#include <string.h>
#include <xmmintrin.h>

// c5d-review: this class's own members are named on other classes elsewhere, so this and its lists are cast to them.
// src: GUESS (confidence: low)
enum { NOTHING_00611470 = 0xfffffff };
// src: GUESS (confidence: low)
struct Hex_0060edb0
{
    // src: GUESS (confidence: low)
    __forceinline Hex_0060edb0() {}
    // src: GUESS (confidence: low)
    __forceinline Hex_0060edb0(int iX, int iY) : x(iX), y(iY), z(-(iX + iY)) {}
    // src: GUESS (confidence: low)
    __forceinline Hex_0060edb0(int iX, int iY, int iZ) : x(iX), y(iY), z(iZ) {}
    // src: GUESS (confidence: low)
    __forceinline Hex_0060edb0(const Hex_0060edb0& k) : x(k.x), y(k.y), z(k.z) {}
    // src: GUESS (confidence: low)
    __forceinline bool operator==(const Hex_0060edb0& k) const { return x == k.x && y == k.y && z == k.z; }
    int x;  // src: GUESS (confidence: low)
    int y;  // src: GUESS (confidence: low)
    int z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct HexMatrix_004c0190
{
    // src: GUESS (confidence: low)
    __forceinline Hex_0060edb0 Apply(Hex_0060edb0 v) const
    {
        const int iX = m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z + m[3][0];
        const int iY = m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z + m[3][1];
        return Hex_0060edb0(iX, iY);
    }
    int m[4][4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Coord_004b68e0
{
    // src: GUESS (confidence: low)
    __forceinline Coord_004b68e0() {}
    // src: GUESS (confidence: low)
    __forceinline Coord_004b68e0(int iX, int iY) : x(iX), y(iY) {}
    int x;  // src: GUESS (confidence: low)
    int y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct EdgeRef_0060f8f0
{
    unsigned int m_uiEdge : 28;  // src: GUESS (confidence: low)
    unsigned int m_uiFlags : 4;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct ShortCoord_00611560
{
    // src: GUESS (confidence: low)
    __forceinline ShortCoord_00611560() {}
    // src: GUESS (confidence: low)
    __forceinline ShortCoord_00611560(short sX, short sY) : m_sX(sX), m_sY(sY) {}
    short m_sX;  // src: GUESS (confidence: low)
    short m_sY;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Face_0060ea10
{
    unsigned int m_uNext : 31;  // src: GUESS (confidence: low)
    unsigned int m_uDeleted : 1;  // src: GUESS (confidence: low)
    unsigned int m_uPrev : 31;  // src: GUESS (confidence: low)
    unsigned int m_uPlaced : 1;  // src: GUESS (confidence: low)
    ShortCoord_00611560 m_kPlot;  // src: GUESS (confidence: low)
    unsigned short m_usEdges;  // src: GUESS (confidence: low)
    EdgeRef_0060f8f0 m_akEdges[12];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct FacePool_0060ea10
{
    // src: GUESS (confidence: low)
    __forceinline Face_0060ea10& operator[](unsigned int ui) { return m_pkEntries[ui]; }
    unsigned int m_uiFirstFree;  // src: GUESS (confidence: low)
    int m_iUsed;  // src: GUESS (confidence: low)
    Face_0060ea10* m_pkEntries;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;  // src: GUESS (confidence: low)
    unsigned int m_uiMaxSize;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class PoolHost_00610c10
{
public:
    // src: GUESS (confidence: low) [0x0060ebe0]
    void LinkNode(unsigned int uiNode, unsigned int uiTarget);
};
// src: GUESS (confidence: low)
class List_0060ec80
{
public:
    // src: GUESS (confidence: low)
    __forceinline void PushBack(unsigned int ui)
    {
        const unsigned int uiLast = m_uiLast;
        m_uiLast = ui;
        m_uiSize++;
        if (m_uiFirst == NOTHING_00611470)
            m_uiFirst = m_uiLast;
        ((PoolHost_00610c10*)this)->LinkNode(m_uiLast, uiLast);
    }
    FacePool_0060ea10* m_pkPool;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;  // src: GUESS (confidence: low)
    unsigned int m_uiFirst;  // src: GUESS (confidence: low)
    unsigned int m_uiLast;  // src: GUESS (confidence: low)
    int m_i10;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class MapView_004f3560
{
public:
    // src: GUESS (confidence: low) [0x004f3560]
    bool IsOnMap(const struct Hex_004f3560& kHex) const;
};
// src: GUESS (confidence: low)
struct Entry_0060edb0
{
    int m_ai00[4];  // src: GUESS (confidence: low)
    int m_i10;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Grid_0060edb0
{
public:
    // src: GUESS (confidence: low) [0x0060edb0]
    Entry_0060edb0& Get(const Hex_0060edb0& kHex) const;
    // src: GUESS (confidence: low)
    __forceinline Coord_004b68e0 CellAt(Hex_0060edb0 kHex) const
    {
        Hex_0060edb0 kCell = m_kToGrid.Apply(kHex);
        return Coord_004b68e0(kCell.x + (kCell.y >> 1), kCell.y);
    }
    // src: GUESS (confidence: low)
    __forceinline Coord_004b68e0 Wrap(Coord_004b68e0 k) const
    {
        if (m_bWrap)
        {
            while (k.x < 0)
                k.x += m_iWidth;
            k.x %= m_iWidth;
        }
        return k;
    }
    // src: GUESS (confidence: low)
    __forceinline List_0060ec80& At(Coord_004b68e0 k)
    {
        k = Wrap(k);
        return m_pkEntries[m_iHeight * k.x + k.y];
    }
    // src: GUESS (confidence: low)
    __forceinline List_0060ec80& GetList(const Hex_0060edb0& kHex) { return At(CellAt(kHex)); }
    HexMatrix_004c0190 m_kToGrid;  // src: GUESS (confidence: low)
    HexMatrix_004c0190 m_kFromGrid;  // src: GUESS (confidence: low)
    int m_ai80[5];  // src: GUESS (confidence: low)
    int m_iWidth;  // src: GUESS (confidence: low)
    int m_iHeight;  // src: GUESS (confidence: low)
    bool m_bWrap;  // src: GUESS (confidence: low)
    List_0060ec80* m_pkEntries;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Vec2_0060f3e0
{
    // src: GUESS (confidence: low)
    __forceinline Vec2_0060f3e0() {}
    // src: GUESS (confidence: low)
    __forceinline void Set(float fX, float fY) { m_fX = fX; m_fY = fY; }
    float m_fX;  // src: GUESS (confidence: low)
    float m_fY;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Chunk_0060f3e0
{
    unsigned int m_uiPrev;  // src: GUESS (confidence: low)
    unsigned int m_uiNext;  // src: GUESS (confidence: low)
    unsigned int m_uiCount : 31;  // src: GUESS (confidence: low)
    unsigned int m_bDeleted : 1;  // src: GUESS (confidence: low)
    Vec2_0060f3e0 m_akItems[20];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct ChunkPool_0060f3e0
{
    int m_i00;  // src: GUESS (confidence: low)
    int m_i04;  // src: GUESS (confidence: low)
    Chunk_0060f3e0* m_pkChunks;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Node_0060eb60;
// src: GUESS (confidence: low)
struct Iterator_0060f3e0
{
    // src: GUESS (confidence: low)
    __forceinline Iterator_0060f3e0(Node_0060eb60* pkList, unsigned int uiCount, unsigned int uiChunk,
                                    unsigned int uiItem)
    {
        m_pkList = pkList;
        m_uiChunk = uiChunk;
        m_uiItem = uiItem;
        m_uiCount = uiCount;
    }
    // src: GUESS (confidence: low)
    __forceinline Iterator_0060f3e0(unsigned int uiPosition, Node_0060eb60* pkList);
    Node_0060eb60* m_pkList;  // src: GUESS (confidence: low)
    unsigned int m_uiCount;  // src: GUESS (confidence: low)
    unsigned int m_uiChunk;  // src: GUESS (confidence: low)
    unsigned int m_uiItem;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Map_0060faf0
{
    friend struct Node_0060eb60;

private:
    // src: GUESS (confidence: low) [0x0060f120]
    void Unlink(unsigned int uiList, int iNext);
};
// src: GUESS (confidence: low)
struct Node_0060eb60
{
    // src: GUESS (confidence: low)
    __forceinline Iterator_0060f3e0 Begin()
    {
        if (m_uiFirst == NOTHING_00611470)
            return Iterator_0060f3e0(this, 0, m_uiFirst, 0);
        return Iterator_0060f3e0(m_uiFirst << 8, this);
    }
    // src: GUESS (confidence: low)
    __forceinline Iterator_0060f3e0 End() { return Iterator_0060f3e0(this, 0, NOTHING_00611470, 0); }
    // src: GUESS (confidence: low)
    __forceinline void Clear()
    {
        ((Map_0060faf0*)this)->Unlink(m_uiFirst, NOTHING_00611470);
        m_iCount = 0;
    }
    // src: GUESS (confidence: low)
    __forceinline bool IsDeleted() const { return m_bDeleted; }
    ChunkPool_0060f3e0* m_pkPool;  // src: GUESS (confidence: low)
    int m_i04;  // src: GUESS (confidence: low)
    unsigned int m_uiFirst;  // src: GUESS (confidence: low)
    unsigned int m_uiLast;  // src: GUESS (confidence: low)
    int m_iCount;  // src: GUESS (confidence: low)
    unsigned int m_uiNext : 31;  // src: GUESS (confidence: low)
    unsigned int m_bDeleted : 1;  // src: GUESS (confidence: low)
    unsigned int m_uiFace;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline Iterator_0060f3e0::Iterator_0060f3e0(unsigned int uiPosition, Node_0060eb60* pkList) : m_pkList(pkList)
{
    if (uiPosition == NOTHING_00611470)
    {
        m_uiChunk = uiPosition;
        m_uiItem = 0;
        m_uiCount = 0;
    }
    else
    {
        m_uiChunk = uiPosition >> 8;
        m_uiItem = uiPosition & 0xff;
        m_uiCount = pkList->m_pkPool->m_pkChunks[m_uiChunk].m_uiCount;
    }
}
// src: GUESS (confidence: low) [0x0060f3e0]
Vec2_0060f3e0 GetCenter_0060f3e0(Iterator_0060f3e0 itBegin, Iterator_0060f3e0 itEnd);
// src: GUESS (confidence: low)
template <class T> class FFastAllocator
{
public:
    // src: SDK [0x0060eb60]
    void Free(unsigned int uiIndex);
};
// src: GUESS (confidence: low)
struct Pool_00611a50
{
    // src: GUESS (confidence: low) [0x0060eb30]
    bool IsUsed_0060eb30(unsigned int ui) const;
    // src: GUESS (confidence: low)
    __forceinline bool IsUsed(unsigned int ui) const { return ui < m_uiSize && !m_pkNodes[ui].IsDeleted(); }
    // src: GUESS (confidence: low)
    __forceinline Node_0060eb60& operator[](unsigned int ui) { return m_pkNodes[ui]; }
    // src: GUESS (confidence: low)
    __forceinline void Free(unsigned int ui) { ((FFastAllocator<Node_0060eb60>*)this)->Free(ui); }
    unsigned int m_uiFirstFree;  // src: GUESS (confidence: low)
    unsigned int m_uiCount;  // src: GUESS (confidence: low)
    Node_0060eb60* m_pkNodes;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;  // src: GUESS (confidence: low)
    unsigned int m_uiMaxSize;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct HexVector_004c0190;
// src: GUESS (confidence: low)
class Nodes_00611470
{
public:
    // src: GUESS (confidence: low) [0x00611470]
    void Draw(int iKind, unsigned int uiNode, const HexVector_004c0190& kHex, int iStyle);
    // src: GUESS (confidence: low) [0x0060f8f0]
    void RemoveFace(unsigned int uiFace);
};
// src: GUESS (confidence: low)
struct D3DXVECTOR4
{
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
    float w;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct D3DXMATRIX
{
    float m[4][4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
extern "C" {
// src: SDK [0x0080e742]
D3DXVECTOR4* __stdcall D3DXVec4Transform(D3DXVECTOR4* pOut, const D3DXVECTOR4* pV, const D3DXMATRIX* pM);
}
// src: GUESS (confidence: low) [0x00c165a0]
extern D3DXMATRIX g_kScreenMatrix_0050d010;
// src: GUESS (confidence: low)
struct Vector4_00789580 : public D3DXVECTOR4
{
    // src: GUESS (confidence: low)
    __forceinline Vector4_00789580() { x = 0.0f; y = 0.0f; z = 0.0f; w = 1.0f; }
    // src: GUESS (confidence: low)
    __forceinline Vector4_00789580(float fX, float fY, float fZ, float fW) { x = fX; y = fY; z = fZ; w = fW; }
};
// src: GUESS (confidence: low)
struct HexPoint_004c0200
{
    // src: GUESS (confidence: low)
    __forceinline HexPoint_004c0200() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
    float w;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x004c0200]
HexPoint_004c0200* RoundHexes_004c0200(HexPoint_004c0200* pkOut, const HexPoint_004c0200* pkIn, unsigned int uiCount);
// src: GUESS (confidence: low)
__forceinline int ToInt_00789580(float f) { return _mm_cvttss_si32(_mm_load_ss(&f)); }
// src: GUESS (confidence: low)
__forceinline Hex_0060edb0 Round_00611560(const Vector4_00789580& kAt)
{
    HexPoint_004c0200 kPoint;
    RoundHexes_004c0200(&kPoint, (const HexPoint_004c0200*)&kAt, 1);
    const int iX = ToInt_00789580(kPoint.x);
    const int iY = ToInt_00789580(kPoint.y);
    const int iZ = ToInt_00789580(kPoint.z);
    return Hex_0060edb0(iX, iY, iZ);
}
// src: GUESS (confidence: low)
__forceinline Vector4_00789580 Map_00611560(const Vec2_0060f3e0& kPos)
{
    Vector4_00789580 kIn(kPos.m_fX, kPos.m_fY, 0.0f, 1.0f);
    Vector4_00789580 kOut;
    D3DXVec4Transform(&kOut, &kIn, &g_kScreenMatrix_0050d010);
    return kOut;
}
// src: GUESS (confidence: low)
struct Vec3_00611560
{
    // src: GUESS (confidence: low)
    __forceinline Vec3_00611560(float fX, float fY) : m_fX(fX), m_fY(fY) {}
    float m_fX;  // src: GUESS (confidence: low)
    float m_fY;  // src: GUESS (confidence: low)
    float m_fZ;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class ScreenMapper_00789580
{
public:
    char m_ac00[0xb4];  // src: GUESS (confidence: low)
    Vec2_0060f3e0 m_kOffset;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00c16574]
extern ScreenMapper_00789580* g_pkMapper_00c16574;
// src: GUESS (confidence: low)
class Outlines_00611a50
{
private:
    // src: GUESS (confidence: low) [0x00611560]
    void EmitLoops(Pool_00611a50* pkLoops, Hex_0060edb0 kHex);
    Pool_00611a50 m_kPoints;  // src: GUESS (confidence: low)
    Pool_00611a50 m_kLoops;  // src: GUESS (confidence: low)
    FacePool_0060ea10 m_kFaces;  // src: GUESS (confidence: low)
    void* m_pkMesh;  // src: GUESS (confidence: low)
    Grid_0060edb0 m_kGrid;  // src: GUESS (confidence: low)
};
#pragma comment(linker, "/include:?EmitLoops@Outlines_00611a50@@AAEXPAUPool_00611a50@@UHex_0060edb0@@@Z")

void Outlines_00611a50::EmitLoops(Pool_00611a50* pkLoops, Hex_0060edb0 kHex)
{
    const Vec3_00611560 kOffset(g_pkMapper_00c16574->m_kOffset.m_fX, g_pkMapper_00c16574->m_kOffset.m_fY);
    const unsigned int uiLoops = pkLoops->m_uiSize;
    Hex_0060edb0* akHexes = (Hex_0060edb0*)_alloca(uiLoops * sizeof(Hex_0060edb0));
    for (unsigned int i = 0; i < uiLoops; ++i)
    {
        if (!pkLoops->IsUsed(i))
        {
            akHexes[i] = Hex_0060edb0(0x7fffffff, 0x7fffffff);
            continue;
        }
        Node_0060eb60& kLoop = (*pkLoops)[i];
        Vec2_0060f3e0 kCenter = GetCenter_0060f3e0(kLoop.Begin(), kLoop.End());
        kCenter.Set(kCenter.m_fX + kOffset.m_fX, (kCenter.m_fY + kOffset.m_fY) * 1.15473437f);
        akHexes[i] = Round_00611560(Map_00611560(kCenter));
        if (!((MapView_004f3560&)m_kGrid).IsOnMap((const Hex_004f3560&)akHexes[i]) || m_kGrid.Get(akHexes[i]).m_i10 == -1)
        {
            akHexes[i] = Hex_0060edb0(0x7fffffff, 0x7fffffff);
            ((Nodes_00611470*)this)->RemoveFace(kLoop.m_uiFace);
            kLoop.Clear();
            pkLoops->Free(i);
        }
    }
    int* aiCounts = (int*)_alloca(uiLoops * sizeof(int));
    memset(aiCounts, 0, uiLoops * sizeof(int));
    for (unsigned int i = 0; i < uiLoops; ++i)
    {
        for (unsigned int j = 0; j < uiLoops; ++j)
        {
            if (pkLoops->IsUsed_0060eb30(i) && pkLoops->IsUsed(j) && akHexes[i] == akHexes[j])
                ++aiCounts[i];
        }
    }
    for (unsigned int i = 0; i < uiLoops; ++i)
    {
        if (aiCounts[i] == 0 && akHexes[i].x == 0x7fffffff)
            aiCounts[i] = 1;
    }
    for (unsigned int i = 0; i < uiLoops; ++i)
    {
        if (!pkLoops->IsUsed(i))
            continue;
        Node_0060eb60& kLoop = (*pkLoops)[i];
        Face_0060ea10& kFace = m_kFaces[kLoop.m_uiFace];
        List_0060ec80& kList = m_kGrid.GetList(akHexes[i]);
        kFace.m_uPlaced = 1;
        kFace.m_kPlot = ShortCoord_00611560((short)akHexes[i].x, (short)akHexes[i].y);
        kList.PushBack(kLoop.m_uiFace);
        ((Nodes_00611470*)this)->Draw(kLoop.m_uiFace, i, (const HexVector_004c0190&)akHexes[i], aiCounts[i]);
        kLoop.Clear();
        pkLoops->Free(i);
    }
}
