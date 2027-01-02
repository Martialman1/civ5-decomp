// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Adds the next corner of a loop, and the piece of outline that leads to it; a corner with more than one link is moved inwards.
// c5d-review: noalias on the direction function and a __restrict corner pointer keep the order of reads round the call.
#include <math.h>
#include <new>

// src: GUESS (confidence: low)
struct Vec2_0054a440
{
    // src: GUESS (confidence: low)
    __forceinline Vec2_0054a440() {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_0054a440(const float& fX, const float& fY) : x(fX), y(fY) {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_0054a440(const Vec2_0054a440& k) : x(k.x), y(k.y) {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_0054a440 operator-() const { return Vec2_0054a440(-x, -y); }
    // src: GUESS (confidence: low)
    __forceinline Vec2_0054a440 operator+(const Vec2_0054a440& k) const { return Vec2_0054a440(x + k.x, y + k.y); }
    // src: GUESS (confidence: low)
    __forceinline Vec2_0054a440 operator-(Vec2_0054a440 k) const { k = -k; return *this + k; }
    // src: GUESS (confidence: low)
    __forceinline Vec2_0054a440 operator*(float f) const { return Vec2_0054a440(x * f, y * f); }
    // src: GUESS (confidence: low)
    __forceinline float Length() const { return sqrtf(x * x + y * y); }
    // src: GUESS (confidence: low)
    __forceinline Vec2_0054a440& operator+=(const Vec2_0054a440& k) { x += k.x; y += k.y; return *this; }
    // src: GUESS (confidence: low)
    __forceinline Vec2_0054a440& operator*=(const float& f) { x *= f; y *= f; return *this; }
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x0054a440]
__declspec(noalias) Vec2_0054a440 GetCornerDirection_0054a440(const Vec2_0054a440& kFrom, const Vec2_0054a440& kTo);
// src: GUESS (confidence: low)
struct Vec2_0054a580;
// src: GUESS (confidence: low)
__forceinline const float& Min_0054a5f0(const float& a, const float& b) { return b < a ? b : a; }

// FireWorks' growing array, only what this needs.
// src: SDK
template <class T, bool bPODType> class BaseVector
{
public:
    // src: SDK
    struct FDefaultFastVectorAllocator;
    T* m_pData;                    // src: SDK
    unsigned int m_uiCurrSize;     // src: SDK
    unsigned int m_uiCurrMaxSize;  // src: SDK
};
// src: SDK
template <class T, bool bPODType, unsigned int AllocPool, unsigned int nSubID,
          class FAST_VEC_ALLOC = typename BaseVector<T, bPODType>::FDefaultFastVectorAllocator>
class FFastVector : public BaseVector<T, bPODType>
{
public:
    // src: SDK
    void GrowSize(unsigned int uiFit);
    // src: SDK
    __forceinline void push_back(const T& kElem)
    {
        if (this->m_uiCurrSize == this->m_uiCurrMaxSize)
            GrowSize(this->m_uiCurrMaxSize);
        new ((void*)&this->m_pData[this->m_uiCurrSize]) T(kElem);
        ++this->m_uiCurrSize;
    }
};
// src: GUESS (confidence: low)
struct Elem_0054a080
{
    int m_iA;  // the loop's first corner  // src: GUESS (confidence: low)
    int m_iB;  // src: GUESS (confidence: low)
    int m_iC;  // how many pieces  // src: GUESS (confidence: low)
    bool m_bD;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Elem_0054a110
{
    // src: GUESS (confidence: low)
    __forceinline Elem_0054a110(int iFrom, int iTo, int iLoop) : m_iFrom(iFrom), m_iTo(iTo), m_iLoop(iLoop) {}
    // src: GUESS (confidence: low)
    __forceinline Elem_0054a110(const Elem_0054a110& k) : m_iFrom(k.m_iFrom), m_iTo(k.m_iTo), m_iLoop(k.m_iLoop) {}
    int m_iFrom;  // src: GUESS (confidence: low)
    int m_iTo;  // src: GUESS (confidence: low)
    int m_iLoop;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Edge_0054aa60
{
    unsigned int m_uiFrom;  // src: GUESS (confidence: low)
    unsigned int m_uiTo;  // src: GUESS (confidence: low)
    bool m_bBorder;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Point_0054aa60
{
    Vec2_0054a440 m_kAt;  // src: GUESS (confidence: low)
    Edge_0054aa60** m_apkEdges;  // src: GUESS (confidence: low)
    bool* m_abUsed;  // src: GUESS (confidence: low)
    unsigned int m_uiEdges;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Graph_0054aa60
{
    Point_0054aa60* m_akPoints;  // src: GUESS (confidence: low)
    int m_ai04[3];  // src: GUESS (confidence: low)
    unsigned int m_uiPoints;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Corner_0054a5f0
{
    Vec2_0054a440 m_kAt;  // src: GUESS (confidence: low)
    int m_ai08[2];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class List_0054a580
{
public:
    // src: GUESS (confidence: low) [0x0054a580]
    int Add(const Vec2_0054a580& kPosition);
    Corner_0054a5f0* m_pkData;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;  // src: GUESS (confidence: low)
    unsigned int m_uiMax;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Result_0054aa60
{
    List_0054a580 m_kCorners;  // src: GUESS (confidence: low)
    FFastVector<Elem_0054a110, true, 44, 8> m_kPieces;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class LoopMaker_0054aa60
{
public:
    // src: GUESS (confidence: low) [0x0054a5f0]
    void Add(Graph_0054aa60* pkGraph, unsigned int uiFrom, unsigned int uiTo);

    FFastVector<Elem_0054a080, true, 0x2c, 8>* m_pkLoops;  // src: GUESS (confidence: low)
    Result_0054aa60* m_pkResult;  // src: GUESS (confidence: low)
    float m_fInset;  // src: GUESS (confidence: low)
    unsigned int m_uiLength;  // src: GUESS (confidence: low)
    unsigned int m_uiFirstLinks;  // src: GUESS (confidence: low)
    int m_iLoop;  // src: GUESS (confidence: low)
    bool m_bClosed;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
__forceinline Vec2_0054a440 MoveIn_0054a5f0(const Vec2_0054a440& kAt, const Vec2_0054a440& kA,
                                            const Vec2_0054a440& kB, const LoopMaker_0054aa60* pkMaker)
{
    const float fOut = kB.Length();
    const float fIn = kA.Length();
    const float fLength = Min_0054a5f0(fIn, fOut);
    const float fInset = pkMaker->m_fInset;
    Vec2_0054a440 kNew = GetCornerDirection_0054a440(kA, kB) * fInset * fLength;
    kNew += kAt;
    return Vec2_0054a440(kNew.x, kNew.y);
}
// src: GUESS (confidence: low) [0x0054a5f0]
void LoopMaker_0054aa60::Add(Graph_0054aa60* pkGraph, unsigned int uiFrom, unsigned int uiTo)
{
    Elem_0054a080* const pkLoop = &m_pkLoops->m_pData[m_pkLoops->m_uiCurrSize - 1];
    const Point_0054aa60* const pkPoint = pkGraph->m_akPoints + uiFrom;
    const int iCorner = m_pkResult->m_kCorners.Add((const Vec2_0054a580&)pkPoint->m_kAt);
    ++m_uiLength;
    const unsigned int uiEdges = pkPoint->m_uiEdges;
    for (unsigned int ui = 0; ui < uiEdges; ++ui)
    {
        if (pkPoint->m_apkEdges[ui]->m_bBorder)
        {
            m_bClosed = true;
            break;
        }
    }
    if (m_uiLength > 1)
    {
        {
            const Elem_0054a110 kPiece(m_uiLength + pkLoop->m_iA - 2, m_uiLength + pkLoop->m_iA - 1, m_iLoop);
            m_pkResult->m_kPieces.push_back(kPiece);
        }
        ++pkLoop->m_iC;
        if (pkPoint->m_uiEdges > 1)
        {
            const unsigned int uiSize = m_pkResult->m_kCorners.m_uiSize;
            const Point_0054aa60& kNext = pkGraph->m_akPoints[uiTo];
            const Corner_0054a5f0* __restrict const pkCorners = m_pkResult->m_kCorners.m_pkData;
            Vec2_0054a440 kInF = pkCorners[uiSize - 1].m_kAt;
            Vec2_0054a440 kInBack(-kInF.x, -kInF.y);
            Vec2_0054a440 kInBack2(kInBack);
            kInBack2 = pkCorners[uiSize - 2].m_kAt + kInBack2;
            const Vec2_0054a440 kIn = kInBack2;
            Vec2_0054a440 kOutF = pkPoint->m_kAt;
            Vec2_0054a440 kOutBack(-kOutF.x, -kOutF.y);
            kOutBack += kNext.m_kAt;
            const Vec2_0054a440 kOut(kOutBack);
            Vec2_0054a440 kCorner = pkCorners[iCorner].m_kAt;
            m_pkResult->m_kCorners.m_pkData[iCorner].m_kAt = MoveIn_0054a5f0(kCorner, kIn, kOut, this);
        }
    }
    else
        m_uiFirstLinks = pkPoint->m_uiEdges;
}
