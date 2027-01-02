// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Adds a point at the end of a line. A point equal to the last one is left out, and the last one is replaced when the
// line from the one before it to the new point passes close enough by it.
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
    float GetDistanceSquared_0051c0b0(const Vec2_0051bf30& kPoint) const;
};
// A point.
// src: GUESS (confidence: low)
struct Point_00520c20
{
    // src: GUESS (confidence: low)
    __forceinline Point_00520c20() {}
    // src: GUESS (confidence: low)
    __forceinline Point_00520c20(const Vector2_00521180& k) : x(k.m_fX), y(k.m_fY) {}
    // src: GUESS (confidence: low)
    __forceinline Point_00520c20(const Point_00520c20& k) : x(k.x), y(k.y) {}
    // src: GUESS (confidence: low)
    __forceinline bool operator==(const Point_00520c20& k) const { return x == k.x && y == k.y; }
    // src: GUESS (confidence: low)
    __forceinline bool operator!=(const Point_00520c20& k) const { return x != k.x || y != k.y; }
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// The line between two points.
// src: GUESS (confidence: low)
struct Segment_00520c20
{
    // src: GUESS (confidence: low)
    __forceinline Segment_00520c20() {}
    // src: GUESS (confidence: low)
    __forceinline Segment_00520c20(Point_00520c20 kA, Point_00520c20 kB)
    {
        m_kA = kA;
        m_kB = kB;
    }
    // src: GUESS (confidence: low)
    __forceinline float GetDistanceSquared(const Point_00520c20& k) const
    {
        return ((const Segment_0051bf30*)this)->GetDistanceSquared_0051c0b0((const Vec2_0051bf30&)k);
    }
    Point_00520c20 m_kA;  // src: GUESS (confidence: low)
    Point_00520c20 m_kB;  // src: GUESS (confidence: low)
};
// Up to six points of a line.
// src: GUESS (confidence: low)
struct Block_00520c20
{
    // src: GUESS (confidence: low)
    __forceinline unsigned int size() const { return m_uiCount; }
    // src: GUESS (confidence: low)
    __forceinline Point_00520c20& operator[](const unsigned int& ui) { return m_akPoints[ui]; }
    // src: GUESS (confidence: low)
    __forceinline Point_00520c20& back() { return m_akPoints[m_uiCount - 1]; }
    // src: GUESS (confidence: low)
    unsigned int m_uiPrevious;  // src: GUESS (confidence: low)
    unsigned int m_uiNext;  // src: GUESS (confidence: low)
    unsigned int m_uiCount : 31;  // src: GUESS (confidence: low)
    unsigned int m_bDeleted : 1;  // src: GUESS (confidence: low)
    Point_00520c20 m_akPoints[6];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Pool_00520c20
{
    int m_ai00[2];  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline Block_00520c20& operator[](const unsigned int& ui) { return m_pkBlocks[ui]; }
    // src: GUESS (confidence: low)
    __forceinline Point_00520c20& Get(unsigned int uiBlock, unsigned int uiIndex) { return m_pkBlocks[uiBlock].m_akPoints[uiIndex]; }
    Block_00520c20* m_pkBlocks;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class BlockIterator_0051e960
{
public:
    // src: GUESS (confidence: low) [0x0051e960]
    BlockIterator_0051e960& Prev();
};
// A place in a line.
// src: GUESS (confidence: low)
struct Place_00520c20
{
    // src: GUESS (confidence: low)
    __forceinline Place_00520c20(Pool_00520c20** ppPool)
    {
        m_ppPool = ppPool;
        m_uiBlock = 0xfffffff;
        m_uiIndex = 0;
        m_uiCount = 0;
    }
    // src: GUESS (confidence: low)
    __forceinline Place_00520c20& operator--()
    {
        ((BlockIterator_0051e960*)this)->Prev();
        return *this;
    }
    // src: GUESS (confidence: low)
    __forceinline Point_00520c20& operator*() const { return (*m_ppPool)->Get(m_uiBlock, m_uiIndex); }
    Pool_00520c20** m_ppPool;  // src: GUESS (confidence: low)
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
};
// The points of a line.
// src: GUESS (confidence: low)
struct Line_00521180
{
    Pool_00520c20* m_pkPool;  // src: GUESS (confidence: low)
    int m_iBlocks;  // src: GUESS (confidence: low)
    unsigned int m_uiFirst;  // src: GUESS (confidence: low)
    unsigned int m_uiLast;  // src: GUESS (confidence: low)
    int m_iPoints;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Points_00520c20 : public Line_00521180
{
    // src: GUESS (confidence: low)
    __forceinline int size() const { return m_iPoints; }
    // src: GUESS (confidence: low)
    __forceinline Place_00520c20 end() { return Place_00520c20(&m_pkPool); }
    // src: GUESS (confidence: low)
    __forceinline Point_00520c20& back() { return m_pkPool->m_pkBlocks[m_uiLast].back(); }
    // src: GUESS (confidence: low)
    __forceinline Block_00520c20& Block(const unsigned int& ui) { return (*m_pkPool)[ui]; }
    // src: GUESS (confidence: low)
    __forceinline void Add(Point_00520c20 k) { ((Points_005203d0*)this)->Add((const Pair8_0060ead0&)k); }
    // src: GUESS (confidence: low)
    __forceinline void PushBack(const Point_00520c20& k) { ((Points_005203d0*)this)->Add((const Pair8_0060ead0&)k); }
};

// src: GUESS (confidence: low) [0x00520c20]
void AddPoint_00521180(Line_00521180* pkLine, Vector2_00521180 kPoint, float fTolerance)
{
    Points_00520c20& kPoints = *(Points_00520c20*)pkLine;
    if (kPoints.size() == 0)
    {
        kPoints.Add(Point_00520c20(kPoint));
        return;
    }
    else if (kPoints.size() == 1)
    {
        if (kPoints.back() != (const Point_00520c20&)kPoint)
            kPoints.Add(Point_00520c20(kPoint));
        return;
    }
    else
    {
        Place_00520c20 kPlace = kPoints.end();
        --kPlace;
        --kPlace;
        Segment_00520c20 kSegment((const Point_00520c20&)kPoint, *kPlace);
        if ((const Point_00520c20&)kPoint != kPoints.back() && kSegment.m_kB == (const Point_00520c20&)kPoint)
            kPoints.Add(Point_00520c20(kPoint));
        if (kSegment.GetDistanceSquared(kPoints.back()) < fTolerance)
        {
            kPlace = kPoints.end();
            --kPlace;
            *kPlace = Point_00520c20(kPoint);
        }
        else
            kPoints.PushBack(Point_00520c20(kPoint));
    }
}
