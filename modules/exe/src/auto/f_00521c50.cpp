// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// c5d-review: noalias on two called functions (0x0051aca0, 0x0051ea90) for the order of a load and a store around each call
// Splits a road at a point: the points after the given one go to a new road, and both roads meet in a new corner. Close
// to one of the road's ends that corner is given instead. Gives the number of the new road, or 0xfffffff if there is none.
#include <iterator>

// src: GUESS (confidence: low)
struct Vector2_00521180
{
    // src: GUESS (confidence: low)
    __forceinline Vector2_00521180(const Vector2_00521180& k) : m_fX(k.m_fX), m_fY(k.m_fY) {}
    // src: GUESS (confidence: low)
    __forceinline Vector2_00521180(const struct Point_00521c50& k);

    float m_fX;  // src: GUESS (confidence: low)
    float m_fY;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Point_00521c50
{
    // src: GUESS (confidence: low)
    __forceinline Point_00521c50(const Point_00521c50& k) : x(k.x), y(k.y) {}
    // src: GUESS (confidence: low)
    __forceinline Point_00521c50 operator-(const Point_00521c50& k) const { Point_00521c50 r(*this); r.x -= k.x; r.y -= k.y; return r; }
    // src: GUESS (confidence: low)
    __forceinline float GetLengthSquared() const { return x * x + y * y; }

    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline Vector2_00521180::Vector2_00521180(const Point_00521c50& k) : m_fX(k.x), m_fY(k.y) {}
// src: GUESS (confidence: low)
struct Block_00521c50
{
    // src: GUESS (confidence: low)
    __forceinline Point_00521c50& front() { return m_akPoints[0]; }
    // src: GUESS (confidence: low)
    __forceinline Point_00521c50& back() { return m_akPoints[m_uiCount - 1]; }

    unsigned int m_uiPrevious;  // src: GUESS (confidence: low)
    unsigned int m_uiNext;  // src: GUESS (confidence: low)
    unsigned int m_uiCount : 31;  // src: GUESS (confidence: low)
    unsigned int m_bDeleted : 1;  // src: GUESS (confidence: low)
    Point_00521c50 m_akPoints[6];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct SlotPool_0051dcf0
{
    // src: GUESS (confidence: low)
    __forceinline Block_00521c50& operator[](const unsigned int& ui) { return m_pkBlocks[ui]; }

    int m_ai00[2];  // src: GUESS (confidence: low)
    Block_00521c50* m_pkBlocks;  // src: GUESS (confidence: low)
};
// A place in a road: its block, that block's size, and the number in the block.
// src: GUESS (confidence: low)
struct Handle_0051dcf0
{
    // src: GUESS (confidence: low)
    typedef std::bidirectional_iterator_tag iterator_category;
    // src: GUESS (confidence: low)
    typedef Point_00521c50 value_type;
    // src: GUESS (confidence: low)
    typedef int difference_type;
    // src: GUESS (confidence: low)
    typedef Point_00521c50* pointer;
    // src: GUESS (confidence: low)
    typedef Point_00521c50& reference;

    // src: GUESS (confidence: low), at 0x0051dcf0
    Handle_0051dcf0(unsigned int uiId, SlotPool_0051dcf0** ppPool);
    // src: GUESS (confidence: low)
    __forceinline Handle_0051dcf0() {}
    // src: GUESS (confidence: low)
    static __forceinline Handle_0051dcf0 AtBlock(SlotPool_0051dcf0** ppPool, unsigned int uiBlock)
    {
        Handle_0051dcf0 kResult;
        kResult.m_ppPool = ppPool;
        kResult.m_uiSlot = uiBlock;
        kResult.m_uiExtra = 0;
        kResult.m_uSerial = 0;
        return kResult;
    }

    SlotPool_0051dcf0** m_ppPool;  // src: GUESS (confidence: low)
    unsigned int m_uSerial;  // src: GUESS (confidence: low)
    unsigned int m_uiSlot;  // src: GUESS (confidence: low)
    unsigned int m_uiExtra;  // src: GUESS (confidence: low)
};
// src: LIB [0x0051f3a0]
template <> void std::_Advance<Handle_0051dcf0, unsigned int>(Handle_0051dcf0&, unsigned int,
                                                              std::bidirectional_iterator_tag);

// src: GUESS (confidence: low)
class Points_005203d0
{
public:
    // src: GUESS (confidence: low) [0x00521600]
    void InsertRange(Handle_0051dcf0 kPlace, Handle_0051dcf0 kFirst, Handle_0051dcf0 kLast);
    // src: GUESS (confidence: low) [0x00521700]
    Handle_0051dcf0 RemoveRange(Handle_0051dcf0 kFirst, Handle_0051dcf0 kLast);
};
// The points of a road.
// src: GUESS (confidence: low)
struct Points_00521c50 : public Points_005203d0
{
    // src: GUESS (confidence: low)
    __forceinline explicit Points_00521c50(SlotPool_0051dcf0* pkPool) : m_pkPool(pkPool), m_iBlocks(0),
        m_uiFirst(0xfffffff), m_uiLast(0xfffffff), m_iPoints(0) {}
    // src: GUESS (confidence: low)
    __forceinline Point_00521c50& front() { return (*m_pkPool)[m_uiFirst].front(); }
    // src: GUESS (confidence: low)
    __forceinline Point_00521c50& back() { return m_pkPool->m_pkBlocks[m_uiLast].back(); }
    // src: GUESS (confidence: low)
    __forceinline Handle_0051dcf0 begin()
    {
        if (m_uiFirst == 0xfffffff)
            return Handle_0051dcf0::AtBlock(&m_pkPool, m_uiFirst);
        return Handle_0051dcf0(m_uiFirst << 8, &m_pkPool);
    }
    // src: GUESS (confidence: low)
    __forceinline Handle_0051dcf0 end() { return Handle_0051dcf0::AtBlock(&m_pkPool, 0xfffffff); }

    SlotPool_0051dcf0* m_pkPool;  // src: GUESS (confidence: low)
    int m_iBlocks;  // src: GUESS (confidence: low)
    unsigned int m_uiFirst;  // src: GUESS (confidence: low)
    unsigned int m_uiLast;  // src: GUESS (confidence: low)
    int m_iPoints;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Info_0051fc00
{
    int m_iKind;  // src: GUESS (confidence: low)
    unsigned short m_usCell;  // src: GUESS (confidence: low)
    unsigned char m_uc06;  // src: GUESS (confidence: low)
    unsigned char m_uc07;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Line_00521180
{
    // src: GUESS (confidence: low)
    __forceinline explicit Line_00521180(SlotPool_0051dcf0* pkPool) : m_kPoints(pkPool), m_f18(0.0f), m_f1c(0.0f),
        m_f20(0.0f), m_f24(0.0f) {}

    Points_00521c50 m_kPoints;  // src: GUESS (confidence: low)
    unsigned short m_usEnd;  // +0x14, src: GUESS (confidence: low)
    unsigned short m_usStart;  // +0x16, src: GUESS (confidence: low)
    float m_f18;  // src: GUESS (confidence: low)
    float m_f1c;  // src: GUESS (confidence: low)
    float m_f20;  // src: GUESS (confidence: low)
    float m_f24;  // src: GUESS (confidence: low)
    unsigned int m_uiNext;  // +0x28, src: GUESS (confidence: low)
    unsigned int m_ui2c;  // src: GUESS (confidence: low)
    Info_0051fc00 m_kInfo;  // +0x30, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x005213e0]
void AddFirstPoint_005213e0(Line_00521180* pkLine, Vector2_00521180 kPoint, float fTolerance);
// src: GUESS (confidence: low) [0x00520c20]
void AddPoint_00521180(Line_00521180* pkLine, Vector2_00521180 kPoint, float fTolerance);

// src: GUESS (confidence: low)
struct Handle_0051aca0
{
    // src: GUESS (confidence: low)
    __forceinline Handle_0051aca0(const Handle_0051aca0& k) { *(unsigned int*)this = *(const unsigned int*)&k; }
    unsigned int m_uiId : 28;  // src: GUESS (confidence: low)
    unsigned int m_uiType : 3;  // src: GUESS (confidence: low)
    unsigned int m_bFlag : 1;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class HandleSet_0051aca0
{
public:
    // src: GUESS (confidence: low) [0x0051aca0]
    __declspec(noalias) Handle_0051aca0 Find(unsigned int uiId) const;
};
// src: GUESS (confidence: low)
class IdList_0051ac10
{
public:
    // src: GUESS (confidence: low) [0x0051ac10]
    bool Remove(unsigned int uiId);
};
// One end of a road, as a corner knows it.
// src: GUESS (confidence: low)
struct LineEnd_00521c50
{
    // src: GUESS (confidence: low)
    __forceinline LineEnd_00521c50() {}
    // src: GUESS (confidence: low)
    __forceinline void Reset()
    {
        m_uiLine = 0xfffffff;
        m_bStart = 1;
    }
    // src: GUESS (confidence: low)
    __forceinline LineEnd_00521c50(unsigned int uiLine, bool bStart, unsigned char ucKind) : m_uiLine(uiLine),
        m_bStart(bStart), m_uiKind(ucKind) {}

    unsigned int m_uiLine : 28;  // src: GUESS (confidence: low)
    unsigned int m_bStart : 1;  // src: GUESS (confidence: low)
    unsigned int m_uiKind : 2;  // src: GUESS (confidence: low)
    unsigned int m_uiTop : 1;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Corner_00521180
{
    // src: GUESS (confidence: low)
    __forceinline void Reset()
    {
        for (int i = 0; i < 4; ++i)
            m_akEnds[i].Reset();
        m_uiEnds = 0;
    }
    // src: GUESS (confidence: low)
    __forceinline void Add(const LineEnd_00521c50& k)
    {
        m_akEnds[m_uiEnds] = k;
        ++m_uiEnds;
    }

    LineEnd_00521c50 m_akEnds[4];  // src: GUESS (confidence: low)
    unsigned int m_uiEnds : 31;  // +0x10, src: GUESS (confidence: low)
    unsigned int m_bDeleted : 1;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
template <class T> class Pool_00521c50
{
public:
    // src: GUESS (confidence: low)
    __forceinline T& operator[](unsigned int ui) { return m_pBegin[ui]; }

    unsigned int m_uiFirstEmpty;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;  // src: GUESS (confidence: low)
    T* m_pBegin;  // src: GUESS (confidence: low)
    unsigned int m_uiCount;  // src: GUESS (confidence: low)
    unsigned int m_uiCapacity;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Corners_00521180 : public Pool_00521c50<Corner_00521180>
{
public:
    // src: GUESS (confidence: low) [0x0051ea90]
    __declspec(noalias) unsigned int Alloc(const Corner_00521180& k);
};
// src: GUESS (confidence: low)
class Lines_00521180 : public Pool_00521c50<Line_00521180>
{
public:
    // src: GUESS (confidence: low) [0x005210d0]
    unsigned int Alloc(const Line_00521180& k);
};
// src: GUESS (confidence: low)
struct BlockPool_00521c50 : public SlotPool_0051dcf0
{
    int m_ai0c[2];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class RoadNetwork_0051fc00
{
public:
    // src: GUESS (confidence: low) [0x0051fc00]
    void UpdateRoad_0051fc00(unsigned int uiLine, const Info_0051fc00& kInfo);
    // src: GUESS (confidence: low) [0x00521c50]
    unsigned int SplitRoad_00521c50(unsigned int uiLine, unsigned int uiPoint, Point_00521c50 kPoint,
                                    unsigned int* puiCorner);

    char m_ac00[0x94];  // src: GUESS (confidence: low)
    Corners_00521180 m_kCorners;  // +0x94, src: GUESS (confidence: low)
    BlockPool_00521c50 m_kBlocks;  // +0xa8, src: GUESS (confidence: low)
    Lines_00521180 m_kLines;  // +0xbc, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00957288]
extern const float g_fNear_00957288;

// src: GUESS (confidence: low)
__forceinline bool IsNear_00521c50(const Point_00521c50& a, const Point_00521c50& b) { return (a - b).GetLengthSquared() < g_fNear_00957288; }

unsigned int RoadNetwork_0051fc00::SplitRoad_00521c50(unsigned int uiLine, unsigned int uiPoint,
                                                      Point_00521c50 kPoint, unsigned int* puiCorner)
{
    {
        Line_00521180& kLine = m_kLines[uiLine];
        if (IsNear_00521c50(kLine.m_kPoints.back(), kPoint))
        {
            *puiCorner = kLine.m_usEnd;
            return 0xfffffff;
        }
        if (IsNear_00521c50(kLine.m_kPoints.front(), kPoint))
        {
            *puiCorner = kLine.m_usStart;
            return 0xfffffff;
        }
    }
    const unsigned int uiNew = m_kLines.Alloc(Line_00521180(&m_kBlocks));
    Line_00521180& kNew = m_kLines[uiNew];
    Line_00521180& kLine = m_kLines[uiLine];
    kNew.m_kInfo.m_usCell = 0xffff;
    kNew.m_kInfo.m_uc06 = kLine.m_kInfo.m_uc06;
    kNew.m_kInfo.m_iKind = kLine.m_kInfo.m_iKind;
    kNew.m_kInfo.m_uc07 = 0;
    unsigned int uiCorner;
    {
        Corner_00521180 kEmpty;
        kEmpty.Reset();
        uiCorner = m_kCorners.Alloc(kEmpty);
    }
    const unsigned int uiEnd = kLine.m_usEnd;
    Corner_00521180& kCorner = m_kCorners[uiCorner];
    Corner_00521180& kEnd = m_kCorners[uiEnd];
    Handle_0051dcf0 kPlace = kLine.m_kPoints.begin();
    std::advance(kPlace, uiPoint + 1);
    kNew.m_kPoints.InsertRange(kNew.m_kPoints.end(), kPlace, kLine.m_kPoints.end());
    kLine.m_kPoints.RemoveRange(kPlace, kLine.m_kPoints.end());
    AddFirstPoint_005213e0(&kNew, kPoint, 0.004f);
    AddPoint_00521180(&kLine, kPoint, 0.004f);
    const Handle_0051aca0 kOld = ((const HandleSet_0051aca0&)kEnd).Find(uiLine);
    ((IdList_0051ac10&)kEnd).Remove(uiLine);
    kLine.m_usEnd = (unsigned short)uiCorner;
    kCorner.Add(LineEnd_00521c50(uiLine, false, 0));
    kNew.m_usStart = (unsigned short)uiCorner;
    kCorner.Add(LineEnd_00521c50(uiNew, true, 0));
    kNew.m_usEnd = (unsigned short)uiEnd;
    kEnd.Add(LineEnd_00521c50(uiNew, false, ((const LineEnd_00521c50&)kOld).m_uiKind));
    UpdateRoad_0051fc00(uiLine, kLine.m_kInfo);
    UpdateRoad_0051fc00(uiNew, kNew.m_kInfo);
    *puiCorner = uiCorner;
    return uiNew;
}
