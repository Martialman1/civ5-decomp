// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Adds a point at the front of a line. A point equal to the first one is left out, and the first one is replaced when
// the line from the one after it to the new point passes close enough by it.
// c5d-review: GetDistanceSquared_0051c0b0, Next and Handle_0051dcf0 are declared noalias: the original's stack places show
// that the compiler knew these calls write to nothing else.
// src: GUESS (confidence: low)
struct Pair8_0060ead0
{
    int m_a;  // src: GUESS (confidence: low)
    int m_b;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Vector2_00521180
{
    float m_fX;  // src: GUESS (confidence: low)
    float m_fY;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Vec2_0051bf30;
// src: GUESS (confidence: low)
class Segment_0051bf30
{
public:
    // src: GUESS (confidence: low) [0x0051c0b0]
    __declspec(noalias) float GetDistanceSquared_0051c0b0(const Vec2_0051bf30& kPoint) const;
};
// A point.
// src: GUESS (confidence: low)
struct Point_005213e0
{
    // src: GUESS (confidence: low)
    __forceinline Point_005213e0() {}
    // src: GUESS (confidence: low)
    __forceinline Point_005213e0(const Vector2_00521180& k) : x(k.m_fX), y(k.m_fY) {}
    // src: GUESS (confidence: low)
    __forceinline Point_005213e0(const Point_005213e0& k) : x(k.x), y(k.y) {}
    // src: GUESS (confidence: low)
    __forceinline bool operator==(const Point_005213e0& k) const { return x == k.x && y == k.y; }
    // src: GUESS (confidence: low)
    __forceinline bool operator!=(const Point_005213e0& k) const { return x != k.x || y != k.y; }
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// The line between two points.
// src: GUESS (confidence: low)
struct Segment_005213e0
{
    // src: GUESS (confidence: low)
    __forceinline Segment_005213e0() {}
    // src: GUESS (confidence: low)
    __forceinline Segment_005213e0(Point_005213e0 kA, Point_005213e0 kB)
    {
        m_kA = kA;
        m_kB = kB;
    }
    // src: GUESS (confidence: low)
    __forceinline float GetDistanceSquared(const Point_005213e0& k) const
    {
        return ((const Segment_0051bf30*)this)->GetDistanceSquared_0051c0b0((const Vec2_0051bf30&)k);
    }
    Point_005213e0 m_kA;  // src: GUESS (confidence: low)
    Point_005213e0 m_kB;  // src: GUESS (confidence: low)
};
// Up to six points of a line.
// src: GUESS (confidence: low)
struct Block_005213e0
{
    // src: GUESS (confidence: low)
    __forceinline unsigned int size() const { return m_uiCount; }
    // src: GUESS (confidence: low)
    __forceinline Point_005213e0& operator[](unsigned int ui) { return m_akPoints[ui]; }
    // src: GUESS (confidence: low)
    __forceinline Point_005213e0& back() { return m_akPoints[m_uiCount - 1]; }
    unsigned int m_uiPrevious;  // src: GUESS (confidence: low)
    unsigned int m_uiNext;  // src: GUESS (confidence: low)
    unsigned int m_uiCount : 31;  // src: GUESS (confidence: low)
    unsigned int m_bDeleted : 1;  // src: GUESS (confidence: low)
    Point_005213e0 m_akPoints[6];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Pool_005213e0
{
    int m_ai00[2];  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline Block_005213e0& operator[](unsigned int ui) { return m_pkBlocks[ui]; }
    Block_005213e0* m_pkBlocks;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class BlockIterator_0051dc90
{
public:
    // src: GUESS (confidence: low) [0x0051dc90]
    __declspec(noalias) BlockIterator_0051dc90& Next();
};
// src: GUESS (confidence: low)
struct SlotPool_0051dcf0;
// src: GUESS (confidence: low)
struct Handle_0051dcf0
{
    // src: GUESS (confidence: low) [0x0051dcf0]
    __declspec(noalias) Handle_0051dcf0(unsigned int uiId, SlotPool_0051dcf0** ppPool);

    SlotPool_0051dcf0** m_ppPool;  // src: GUESS (confidence: low)
    unsigned int m_uSerial;  // src: GUESS (confidence: low)
    unsigned int m_uiSlot;  // src: GUESS (confidence: low)
    unsigned int m_uiExtra;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class PoolRef_0051e7b0
{
public:
    // src: GUESS (confidence: low) [0x0051e7b0]
    Handle_0051dcf0 GetFirst();
};
// A place in a line.
// src: GUESS (confidence: low)
struct Place_005213e0
{
    // src: GUESS (confidence: low)
    __forceinline Place_005213e0(Pool_005213e0** ppPool)
    {
        m_ppPool = ppPool;
        m_uiBlock = 0xfffffff;
        m_uiIndex = 0;
        m_uiCount = 0;
    }
    // src: GUESS (confidence: low)
    __forceinline Place_005213e0() {}
    // src: GUESS (confidence: low)
    __forceinline Place_005213e0(unsigned int uiId, Pool_005213e0** ppPool)
    {
        ((Handle_0051dcf0*)this)->Handle_0051dcf0::Handle_0051dcf0(uiId, (SlotPool_0051dcf0**)ppPool);
    }
    // src: GUESS (confidence: low)
    __forceinline Place_005213e0(const Place_005213e0& k) : m_ppPool(k.m_ppPool), m_uiCount(k.m_uiCount),
        m_uiBlock(k.m_uiBlock), m_uiIndex(k.m_uiIndex) {}
    // src: GUESS (confidence: low)
    __forceinline Place_005213e0& operator++()
    {
        ((BlockIterator_0051dc90*)this)->Next();
        return *this;
    }
    // src: GUESS (confidence: low)
    __forceinline Point_005213e0& operator*() const { Block_005213e0* p = (*m_ppPool)->m_pkBlocks; return p[m_uiBlock].m_akPoints[m_uiIndex]; }
    Pool_005213e0** m_ppPool;  // src: GUESS (confidence: low)
    unsigned int m_uiCount;  // src: GUESS (confidence: low)
    unsigned int m_uiBlock;  // src: GUESS (confidence: low)
    unsigned int m_uiIndex;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Points_005203d0
{
public:
    // src: GUESS (confidence: low) [0x005203d0]
    unsigned int Add(const Pair8_0060ead0& kPoint);
    // src: GUESS (confidence: low) [0x00520f30]
    unsigned int AddFirst(const Pair8_0060ead0& kPoint);
};
// The points of a line.
// src: GUESS (confidence: low)
struct Line_00521180
{
    Pool_005213e0* m_pkPool;  // src: GUESS (confidence: low)
    int m_iBlocks;  // src: GUESS (confidence: low)
    unsigned int m_uiFirst;  // src: GUESS (confidence: low)
    unsigned int m_uiLast;  // src: GUESS (confidence: low)
    int m_iPoints;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Points_005213e0 : public Line_00521180
{
    // src: GUESS (confidence: low)
    __forceinline int size() const { return m_iPoints; }
    // src: GUESS (confidence: low)
    __forceinline Point_005213e0& front() { return m_pkPool->m_pkBlocks[m_uiFirst].m_akPoints[0]; }
    // src: GUESS (confidence: low)
    __forceinline Place_005213e0 begin()
    {
        Place_005213e0 kResult;
        if (m_uiFirst == 0xfffffff)
        {
            kResult.m_ppPool = &m_pkPool;
            kResult.m_uiBlock = m_uiFirst;
            kResult.m_uiIndex = 0;
            kResult.m_uiCount = 0;
        }
        else
            ((Handle_0051dcf0*)&kResult)->Handle_0051dcf0::Handle_0051dcf0(m_uiFirst << 8,
                    (SlotPool_0051dcf0**)&m_pkPool);
        return kResult;
    }
    // src: GUESS (confidence: low)
    __forceinline Point_005213e0& back() { return m_pkPool->m_pkBlocks[m_uiLast].back(); }
    // src: GUESS (confidence: low)
    __forceinline Block_005213e0& Block(const unsigned int& ui) { return (*m_pkPool)[ui]; }
    // src: GUESS (confidence: low)
    __forceinline void Add(Point_005213e0 k) { ((Points_005203d0*)this)->Add((const Pair8_0060ead0&)k); }
    // src: GUESS (confidence: low)
    __forceinline void AddFirst(Point_005213e0 k) { ((Points_005203d0*)this)->AddFirst((const Pair8_0060ead0&)k); }
    // src: GUESS (confidence: low)
    __forceinline void PushFront(const Point_005213e0& k) { ((Points_005203d0*)this)->AddFirst((const Pair8_0060ead0&)k); }
    // src: GUESS (confidence: low)
    __forceinline void PushBack(const Point_005213e0& k) { ((Points_005203d0*)this)->Add((const Pair8_0060ead0&)k); }
};

// src: GUESS (confidence: low) [0x005213e0]
void AddFirstPoint_005213e0(Line_00521180* pkLine, Vector2_00521180 kPoint, float fTolerance)
{
    Points_005213e0& kPoints = *(Points_005213e0*)pkLine;
    if (kPoints.size() == 0)
    {
        kPoints.AddFirst(Point_005213e0(kPoint));
    }
    else if (kPoints.size() == 1)
    {
        if (kPoints.front() != (const Point_005213e0&)kPoint)
        {
            const Point_005213e0 kNew(kPoint);
            kPoints.PushFront(kNew);
        }
    }
    else
    {
        Place_005213e0 kPlace = ++kPoints.begin();
        Segment_005213e0 kSegment((const Point_005213e0&)kPoint, *kPlace);
        if ((const Point_005213e0&)kPoint != kPoints.back() && kSegment.m_kB == (const Point_005213e0&)kPoint)
            kPoints.Add(Point_005213e0(kPoint));
        if (kSegment.GetDistanceSquared(kPoints.front()) < fTolerance)
        {
            *(Place_005213e0&)((PoolRef_0051e7b0*)&kPoints)->GetFirst() = Point_005213e0(kPoint);
        }
        else
            kPoints.AddFirst(Point_005213e0(kPoint));
    }
}
