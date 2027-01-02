// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// c5d-review: __declspec(noalias) on Pop and IsPossible: the original keeps the request's side in a register over the call of Start.
// c5d-review: Start_00613040 is a second name of Start, whose own name has bool where this function passes the kinds as bytes.
// Plans the edges of the fields in an area: works through a queue of free places, free line ends and branches, and traces new
// lines from each of them until the queue is empty.
#include <stdlib.h>

// src: GUESS (confidence: low)
struct Vec2_00615870
{
    // src: GUESS (confidence: low)
    __forceinline Vec2_00615870() {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_00615870(float fX, float fY) : m_fX(fX), m_fY(fY) {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_00615870(const Vec2_00615870& k) : m_fX(k.m_fX), m_fY(k.m_fY) {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_00615870 operator*(float f) const { Vec2_00615870 k; k.m_fX = m_fX * f; k.m_fY = m_fY * f; return k; }
    // src: GUESS (confidence: low)
    __forceinline Vec2_00615870 operator+(const Vec2_00615870& k) const { return Vec2_00615870(m_fX + k.m_fX,
            m_fY + k.m_fY); }
    float m_fX;  // src: GUESS (confidence: low)
    float m_fY;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Rect_00611b00
{
    float m_af[4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Rect_00614640;
// src: GUESS (confidence: low)
struct Rect_006143b0
{
    // src: GUESS (confidence: low)
    __forceinline Rect_006143b0(const Rect_006143b0& k) : m_fMinX(k.m_fMinX), m_fMinY(k.m_fMinY), m_fMaxX(k.m_fMaxX),
        m_fMaxY(k.m_fMaxY) {}
    float m_fMinX;  // src: GUESS (confidence: low)
    float m_fMinY;  // src: GUESS (confidence: low)
    float m_fMaxX;  // src: GUESS (confidence: low)
    float m_fMaxY;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct SharedTable_004c9ef0;
// src: GUESS (confidence: low) [0x00a2ed60]
extern SharedTable_004c9ef0 g_kTable_00a2ed60;
// src: GUESS (confidence: low)
struct Range_00613040
{
    // src: GUESS (confidence: low)
    __forceinline Range_00613040(const Rect_00611b00& k)
        : m_pkTable(&g_kTable_00a2ed60), m_fMinX(k.m_af[0]), m_fMinY(k.m_af[1]), m_fMaxX(k.m_af[2]),
            m_fMaxY(k.m_af[3]) {}
    // src: GUESS (confidence: low)
    __forceinline Range_00613040(const Range_00613040& k)
        : m_pkTable(&g_kTable_00a2ed60), m_fMinX(k.m_fMinX), m_fMinY(k.m_fMinY), m_fMaxX(k.m_fMaxX),
            m_fMaxY(k.m_fMaxY) {}
    SharedTable_004c9ef0* m_pkTable;  // src: GUESS (confidence: low)
    float m_fMinX;  // src: GUESS (confidence: low)
    float m_fMinY;  // src: GUESS (confidence: low)
    float m_fMaxX;  // src: GUESS (confidence: low)
    float m_fMaxY;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Track_00613040
{
public:
    // src: GUESS (confidence: low) [0x00613040]
    void Start_00613040(Range_00613040 kRange, unsigned char ucSide, unsigned char ucKind, Vec2_00615870 kPlace);

    int m_ai00[0x1b];  // src: GUESS (confidence: low)
    unsigned char m_ucSide;  // src: GUESS (confidence: low)
    unsigned char m_ucKind;  // src: GUESS (confidence: low)
    int m_iCurrent;  // src: GUESS (confidence: low)
    int m_iLast;  // src: GUESS (confidence: low)
    Range_00613040 m_kRange;  // src: GUESS (confidence: low)
    void* m_pkKeys;  // src: GUESS (confidence: low)
    unsigned int m_uiKeys;  // src: GUESS (confidence: low)
    unsigned int m_uiMaxKeys;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Link_00615870
{
    // src: GUESS (confidence: low)
    __forceinline Link_00615870() : m_uiLine(0xfffffff), m_bEnd(1) {}
    unsigned int m_uiLine : 28;  // src: GUESS (confidence: low)
    unsigned int m_bEnd : 1;  // src: GUESS (confidence: low)
    unsigned int m_uiRest : 3;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Node_00615870
{
    // src: GUESS (confidence: low)
    __forceinline Node_00615870() : m_uiLinks(0) {}
    Link_00615870 m_akLinks[4];  // src: GUESS (confidence: low)
    unsigned int m_uiLinks : 31;  // src: GUESS (confidence: low)
    unsigned int m_bDeleted : 1;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Elem_0051ea90;
// src: SDK
template <class T, bool bPODType> class BaseVector
{
public:
    // src: SDK
    struct FDefaultFastVectorAllocator;
};
// src: SDK
template <class T, bool bPODType, unsigned int AllocPool, unsigned int nSubID,
          class BASE_ALLOC = typename BaseVector<T, bPODType>::FDefaultFastVectorAllocator>
class FFastAllocator
{
public:
    // src: SDK [0x0051ea90]
    unsigned int Alloc(const T& x);
};
// src: GUESS (confidence: low)
class SlotPool_0051bec0
{
public:
    // src: GUESS (confidence: medium) [0x0051bec0]
    void Release(unsigned int index);
};
// src: GUESS (confidence: low)
struct Nodes_00615870
{
    // src: GUESS (confidence: low)
    __forceinline unsigned int Alloc(const Node_00615870& k)
    {
        return ((FFastAllocator<Elem_0051ea90, false, 52, 0>*)this)->Alloc((const Elem_0051ea90&)k);
    }
    // src: GUESS (confidence: low)
    __forceinline void Release(unsigned int ui) { ((SlotPool_0051bec0*)this)->Release(ui); }
    // src: GUESS (confidence: low)
    __forceinline const Node_00615870& operator[](unsigned int ui) const { return m_pkNodes[ui]; }
    unsigned int m_uiFirstFree;  // src: GUESS (confidence: low)
    unsigned int m_uiUsed;  // src: GUESS (confidence: low)
    Node_00615870* m_pkNodes;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;  // src: GUESS (confidence: low)
    unsigned int m_uiMaxSize;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Line_00615870
{
    int m_ai00[13];  // src: GUESS (confidence: low)
    short m_s34;  // src: GUESS (confidence: low)
    unsigned char m_ucKind;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Lines_00615870
{
    unsigned int m_uiFirstFree;  // src: GUESS (confidence: low)
    unsigned int m_uiUsed;  // src: GUESS (confidence: low)
    Line_00615870* m_pkLines;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;  // src: GUESS (confidence: low)
    unsigned int m_uiMaxSize;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Item_00612310
{
    unsigned char m_ucKind;  // src: GUESS (confidence: low)
    unsigned char m_ucLineKind;  // src: GUESS (confidence: low)
    unsigned char m_ucSide;  // src: GUESS (confidence: low)
    Vec2_00615870 m_kPlace;  // src: GUESS (confidence: low)
    Vec2_00615870 m_kSize;  // src: GUESS (confidence: low)
    int m_ai14[2];  // src: GUESS (confidence: low)
    int m_iOwner;  // src: GUESS (confidence: low)
    unsigned int m_uiNode;  // src: GUESS (confidence: low)
    int m_i24;  // src: GUESS (confidence: low)
};
// src: SDK
template <class T> struct MultiListNodePolicy
{
    unsigned int m_uiNext;  // src: GUESS (confidence: low)
    unsigned int m_uiPrev;  // src: GUESS (confidence: low)
    T data;  // src: GUESS (confidence: low)
};
typedef MultiListNodePolicy<Item_00612310> Item_00615870;
// src: GUESS (confidence: low)
struct RequestList_00615870
{
    void* m_pkAlloc;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;  // src: GUESS (confidence: low)
    unsigned int m_uiFirst;  // src: GUESS (confidence: low)
    unsigned int m_uiLast;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Requests_00612f50
{
public:
    // src: GUESS (confidence: low) [0x00612f50]
    __declspec(noalias) Item_00615870& Pop(Item_00615870& kRequest);
    // src: GUESS (confidence: low)
    __forceinline unsigned int GetSize() const
    {
        const unsigned int uiFirst = m_pkLists[0].m_uiSize;
        const unsigned int uiSecond = m_pkLists[1].m_uiSize;
        const unsigned int uiThird = m_pkLists[2].m_uiSize;
        return uiThird + uiSecond + uiFirst;
    }

    unsigned int m_uiCount;  // src: GUESS (confidence: low)
    int m_ai04[5];  // src: GUESS (confidence: low)
    RequestList_00615870* m_pkLists;  // src: GUESS (confidence: low)
    int m_ai1c[3];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Fields_00614640
{
public:
    // src: GUESS (confidence: low) [0x00614640]
    void QueuePoints(const Rect_00614640& kArea);
};
// src: GUESS (confidence: low)
class Lines_006143b0
{
public:
    // src: GUESS (confidence: low) [0x006143b0]
    void QueueFreeEnds_006143b0(Rect_006143b0 kArea);
};
// src: GUESS (confidence: low)
class Loops_00614d30
{
public:
    // src: GUESS (confidence: low) [0x00614d30]
    void Join(unsigned int uiFirst, unsigned int uiSecond);
};
// src: GUESS (confidence: low)
class Panel_00614630
{
public:
    // src: GUESS (confidence: low) [0x00615870]
    void Plan_00615870(const Rect_00611b00& kRect);

private:
    // src: GUESS (confidence: low) [0x00613360]
    __declspec(noalias) bool IsPossible(const Item_00615870& kItem);
    // src: GUESS (confidence: low) [0x00615790]
    int Trace(Track_00613040* pkTrack, int iOwner, unsigned int uiNode, unsigned int uiEnd, bool bBack);
    // src: GUESS (confidence: low) [0x00613230]
    void Finish_00613230();
    // src: GUESS (confidence: low)
    __forceinline unsigned int CountSame(unsigned int uiNode, unsigned char ucKind) const
    {
        const Node_00615870& kNode = m_kNodes[uiNode];
        unsigned int uiSame = 0;
        for (unsigned int uiLink = 0; uiLink < kNode.m_uiLinks; ++uiLink)
        {
            const Line_00615870& kLine = m_kLines.m_pkLines[kNode.m_akLinks[uiLink].m_uiLine];
            if (kLine.m_ucKind != 0 && kLine.m_ucKind == ucKind)
                ++uiSame;
        }
        return uiSame;
    }

    int m_iOwner;  // src: GUESS (confidence: low)
    Item_00615870 m_kItem;  // src: GUESS (confidence: low)
    int m_ai034[13];  // src: GUESS (confidence: low)
    int m_iFirstOwner;  // src: GUESS (confidence: low)
    int m_ai06c[11];  // src: GUESS (confidence: low)
    Nodes_00615870 m_kNodes;  // src: GUESS (confidence: low)
    int m_ai0ac[5];  // src: GUESS (confidence: low)
    Lines_00615870 m_kLines;  // src: GUESS (confidence: low)
    Requests_00612f50 m_kRequests;  // src: GUESS (confidence: low)
    Track_00613040 m_kTrack;  // src: GUESS (confidence: low)
    int m_ai194;  // src: GUESS (confidence: low)
    unsigned int m_uiFound;  // src: GUESS (confidence: low)
    int m_i19c;  // src: GUESS (confidence: low)
    unsigned int* m_puiLines;  // src: GUESS (confidence: low)
    unsigned int m_uiLines;  // src: GUESS (confidence: low)
};

void Panel_00614630::Plan_00615870(const Rect_00611b00& kRect)
{
    ((Fields_00614640*)this)->QueuePoints((const Rect_00614640&)kRect);
    ((Lines_006143b0*)this)->QueueFreeEnds_006143b0((const Rect_006143b0&)kRect);
    unsigned int* puiFound = &m_uiFound;
    *puiFound = 0;
    const int iFirst = m_iOwner;
    const Range_00613040 kRange(kRect);
    m_iFirstOwner = iFirst;
    while (m_kRequests.GetSize() != 0)
    {
        Item_00615870 kItem;
        m_kRequests.Pop(kItem);
        m_kItem = kItem;
        if (!IsPossible(kItem))
            continue;
        Vec2_00615870 kPlace;
        unsigned char ucKind = 0;
        if (kItem.data.m_ucKind == 2)
        {
            if (CountSame(kItem.data.m_uiNode, kItem.data.m_ucLineKind) == 1)
            {
                m_uiLines = 0;
                m_kTrack.Start_00613040(kRange, kItem.data.m_ucSide, kItem.data.m_ucLineKind, kItem.data.m_kPlace);
                Trace(&m_kTrack, kItem.data.m_iOwner, kItem.data.m_uiNode, 0xffff, kItem.data.m_ucSide == 8);
            }
            continue;
        }
        if (kItem.data.m_ucKind == 0)
        {
            kPlace = kItem.data.m_kPlace;
            ucKind = rand() % 2 ? 1 : 2;
        }
        else if (kItem.data.m_ucKind == 1)
        {
            kPlace = kItem.data.m_kSize * 1.3f * 0.5f + kItem.data.m_kPlace;
            ucKind = kItem.data.m_ucLineKind;
        }
        ++m_iOwner;
        const unsigned int uiNode = m_kNodes.Alloc(Node_00615870());
        m_uiLines = 0;
        m_kTrack.Start_00613040(kRange, 4, ucKind, kPlace);
        unsigned int uiFirst;
        const bool bFirst = Trace(&m_kTrack, m_iOwner, uiNode, 0xffff, false) != 0;
        if (bFirst)
            uiFirst = m_puiLines[0];
        else
            uiFirst = 0xfffffff;
        m_uiLines = 0;
        m_kTrack.Start_00613040(kRange, 8, ucKind, kPlace);
        if (Trace(&m_kTrack, m_iOwner, uiNode, 0xffff, true) && uiFirst != 0xfffffff)
            ((Loops_00614d30*)&m_kItem)->Join(m_puiLines[0], uiFirst);
        if (m_kNodes[uiNode].m_uiLinks == 0)
            m_kNodes.Release(uiNode);
    }
    Finish_00613230();
}
