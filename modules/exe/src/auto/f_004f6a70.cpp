// c5d-cflags: -/EHsc -/GL -/arch:SSE2
// c5d-review: WrapHex_004f6a70 and GetNextEdge_004f5ef0 are declared noalias: the original shows that the compiler knew
// that they change only what they get by pointer.
// Makes the points of a border line from its list of edges, and closes the line if its end meets its start.
#include <new>

// src: GUESS (confidence: low) [0x0045e080]
void FireFreeAligned(void* pBlock);

// src: GUESS (confidence: low)
struct Elem_004e9b00
{
    // src: GUESS (confidence: low)
    __forceinline Elem_004e9b00(const Elem_004e9b00& k) : x(k.x), y(k.y), z(k.z) {}
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};

// FireWorks container pieces (FFastVector.h), only what this needs.
// src: SDK
template <class T, bool bPODType> class BaseVector
{
public:
    // src: SDK
    struct FDefaultFastVectorAllocator {};
    // src: SDK
    __forceinline T& operator[](unsigned int i) { return m_pData[i]; }
    // src: SDK
    __forceinline const T& operator[](unsigned int i) const { return m_pData[i]; }
    // src: SDK
    __forceinline unsigned int size() const { return m_uiCurrSize; }
    // src: SDK
    __forceinline void clear() { m_uiCurrSize = 0; }
    // src: SDK
    T* m_pData;
    // src: SDK
    unsigned int m_uiCurrSize;
    // src: SDK
    unsigned int m_uiCurrMaxSize;
};
// src: SDK
template <class T, bool bPODType, unsigned int AllocPool, unsigned int nSubID,
          class FAST_VEC_ALLOC = typename BaseVector<T, bPODType>::FDefaultFastVectorAllocator>
// src: SDK
class FFastVector : public BaseVector<T, bPODType>
{
public:
    // src: SDK
    __forceinline void push_back(const T& element)
    {
        if (this->m_uiCurrSize == this->m_uiCurrMaxSize)
            GrowSize(this->m_uiCurrMaxSize);
        new ((void*)(this->m_pData + this->m_uiCurrSize)) T(element);
        ++this->m_uiCurrSize;
    }
    // src: SDK [0x004e9bd0]
    void GrowSize(unsigned int uiFit);
};
// src: SDK
template <class T, unsigned int L, bool bPODType, unsigned int AllocPool, unsigned int nSubID>
class FStaticVector : public BaseVector<T, bPODType>
{
public:
    // src: SDK
    __forceinline FStaticVector()
    {
        this->m_uiCurrSize = 0;
        this->m_uiCurrMaxSize = L;
        this->m_pData = (T*)m_aData;
    }
    // src: SDK
    __forceinline ~FStaticVector()
    {
        if (this->m_pData != (T*)m_aData)
            FireFreeAligned(this->m_pData);
    }
    // src: SDK
    unsigned char m_aData[L * sizeof(T)];
    // src: SDK
    bool m_bIsResized;
};
// src: GUESS (confidence: low)
typedef FStaticVector<Elem_004e9b00, 4, false, 0x3b, 0> EdgePoints_004f5140;
// src: GUESS (confidence: low)
struct Points_004f6a70 : public EdgePoints_004f5140
{
    // src: GUESS (confidence: low)
    __forceinline Points_004f6a70() : m_bClosed(false) {}
    // src: GUESS (confidence: low)
    __forceinline void Reset()
    {
        m_uiCurrSize = 0;
        m_bClosed = false;
    }
    bool m_bClosed;  // +0x40, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
typedef FFastVector<Elem_004e9b00, true, 42, 0> Line_004f6a70;

// src: GUESS (confidence: medium)
struct HexVector_0060a330
{
    // src: GUESS (confidence: low)
    __forceinline HexVector_0060a330() : x(0), y(0), z(0) {}
    // src: GUESS (confidence: low)
    __forceinline HexVector_0060a330(int iX, int iY, int iZ) : x(iX), y(iY), z(iZ) {}
    // src: GUESS (confidence: low)
    __forceinline HexVector_0060a330(const HexVector_0060a330& k) : x(k.x), y(k.y), z(k.z) {}
    // src: GUESS (confidence: low)
    __forceinline bool operator==(const HexVector_0060a330& o) const { return x == o.x && y == o.y && z == o.z; }
    int x;  // src: GUESS (confidence: medium)
    int y;  // src: GUESS (confidence: medium)
    int z;  // src: GUESS (confidence: medium)
};
// src: GUESS (confidence: medium) [0x00b20ac8]
extern const HexVector_0060a330 g_akHexDirections_0060a330[];
// src: GUESS (confidence: low) [0x0094ee9c]
extern const unsigned char g_aucOppositeDirection_0094ee9c[];
// An edge of a hex, once for each way along it: the hex and a direction (0-5 one way, 6-11 the other way).
// src: GUESS (confidence: low)
struct Edge_0062c830
{
    // src: GUESS (confidence: low)
    __forceinline Edge_0062c830() {}
    // src: GUESS (confidence: low)
    __forceinline Edge_0062c830(const HexVector_0060a330& kHex, int iSide) : m_kHex(kHex), m_iSide(iSide) {}
    // src: GUESS (confidence: low)
    __forceinline bool operator==(const Edge_0062c830& o) const { return m_kHex == o.m_kHex && m_iSide == o.m_iSide; }
    // Gets the same edge as seen from the neighbour hex.
    // src: GUESS (confidence: low)
    __forceinline Edge_0062c830 GetOpposite() const
    {
        const HexVector_0060a330& kDirection = g_akHexDirections_0060a330[m_iSide % 6];
        return Edge_0062c830(HexVector_0060a330(m_kHex.x + kDirection.x, m_kHex.y + kDirection.y,
                                                m_kHex.z + kDirection.z),
                             g_aucOppositeDirection_0094ee9c[m_iSide]);
    }
    HexVector_0060a330 m_kHex;  // src: GUESS (confidence: low)
    int m_iSide;                // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline void GetOppositeEdge(const Edge_0062c830& kEdge, Edge_0062c830& kResult)
{
    const HexVector_0060a330& kDirection = g_akHexDirections_0060a330[kEdge.m_iSide % 6];
    HexVector_0060a330 kHex;
    kHex.z = kEdge.m_kHex.z + kDirection.z;
    kHex.y = kEdge.m_kHex.y + kDirection.y;
    kHex.x = kEdge.m_kHex.x + kDirection.x;
    kResult.m_kHex = kHex;
    kResult.m_iSide = g_aucOppositeDirection_0094ee9c[kEdge.m_iSide];
}
// src: GUESS (confidence: low)
typedef BaseVector<Edge_0062c830, true> EdgeList_004f6a70;

// src: GUESS (confidence: low)
class EdgeOrder_004f5ef0
{
public:
    // src: GUESS (confidence: low)
    __forceinline EdgeOrder_004f5ef0(char* pMap) : m_pMap(pMap) {}
    char* m_pMap;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x004f5ef0]
__declspec(noalias) bool GetNextEdge_004f5ef0(Edge_0062c830 kEdge, Edge_0062c830* pkResult,
                                              EdgeOrder_004f5ef0* pkOrder);
// Wraps a hex around the edges of the map, in both directions.
// src: GUESS (confidence: low) [0x004d0cf0]
__declspec(noalias) void WrapHex_004f6a70(HexVector_0060a330* pkHex);

// src: GUESS (confidence: low)
struct Highlights_004f6830
{
    char m_ac00[0xa0];  // src: GUESS (confidence: low)
    char m_kMarked[4];  // +0xa0, src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Ribbon_004f5140
{
public:
    // src: GUESS (confidence: low) [0x004f5140]
    void GetEdgePoints(Edge_0062c830 kEdge, EdgePoints_004f5140* pkPoints);
    // src: GUESS (confidence: low) [0x004f6a70]
    void MakeLine(Highlights_004f6830* pkHighlights, Line_004f6a70* pkLine, const EdgeList_004f6a70& kEdges);
};

void Ribbon_004f5140::MakeLine(Highlights_004f6830* pkHighlights, Line_004f6a70* pkLine,
                               const EdgeList_004f6a70& kEdges)
{
    const unsigned int uiEdges = kEdges.size();
    if (uiEdges < 3)
        return;
    pkLine->clear();
    static Points_004f6a70 s_kPoints;
    for (unsigned int i = 0; i < uiEdges; ++i)
    {
        s_kPoints.Reset();
        GetEdgePoints(kEdges[i], &s_kPoints);
        const unsigned int uiPoints = s_kPoints.size();
        for (unsigned int j = 0; j < uiPoints; ++j)
            pkLine->push_back(s_kPoints[j]);
    }
    const Edge_0062c830* const pkEdges = kEdges.m_pData;
    const Edge_0062c830& kLast = pkEdges[uiEdges - 1];
    EdgeOrder_004f5ef0 kOrder(pkHighlights->m_kMarked);
    Edge_0062c830 kNext;
    GetNextEdge_004f5ef0(kLast, &kNext, &kOrder);
    Edge_0062c830 kHere = kNext;
    Edge_0062c830 kOther;
    GetOppositeEdge(kNext, kOther);
    Edge_0062c830 kStart = pkEdges[0];
    WrapHex_004f6a70(&kStart.m_kHex);
    WrapHex_004f6a70(&kHere.m_kHex);
    WrapHex_004f6a70(&kOther.m_kHex);
    if (kHere == kStart || kOther == kStart)
    {
        s_kPoints.Reset();
        GetEdgePoints(kNext, &s_kPoints);
        for (unsigned int j = 0; j < 2; ++j)
            pkLine->push_back(s_kPoints[j]);
    }
}
