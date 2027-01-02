// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// c5d-review: two noalias marks (the step back in the chunk list, the distance) keep the order of reads around their calls.
// Adds a point at the end of a line. A point equal to the last one is left out, and the last one is replaced when the
// line from the one before it to the new point passes close enough by it.
// src: GUESS (confidence: low)
struct Pair8_0060ead0
{
    int m_a;  // src: GUESS (confidence: low)
    int m_b;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Vector2_0060ffe0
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
struct Point_0060ffe0
{
    // src: GUESS (confidence: low)
    __forceinline Point_0060ffe0() {}
    // src: GUESS (confidence: low)
    __forceinline Point_0060ffe0(const Vector2_0060ffe0& k) : x(k.m_fX), y(k.m_fY) {}
    // src: GUESS (confidence: low)
    __forceinline Point_0060ffe0(const Point_0060ffe0& k) : x(k.x), y(k.y) {}
    // src: GUESS (confidence: low)
    __forceinline bool operator==(const Point_0060ffe0& k) const { return x == k.x && y == k.y; }
    // src: GUESS (confidence: low)
    __forceinline bool operator!=(const Point_0060ffe0& k) const { return x != k.x || y != k.y; }
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// The line between two points.
// src: GUESS (confidence: low)
struct Segment_0060ffe0
{
    // src: GUESS (confidence: low)
    __forceinline Segment_0060ffe0() {}
    // src: GUESS (confidence: low)
    __forceinline Segment_0060ffe0(Point_0060ffe0 kA, Point_0060ffe0 kB)
    {
        m_kA = kA;
        m_kB = kB;
    }
    // src: GUESS (confidence: low)
    __forceinline float GetDistanceSquared(const Point_0060ffe0& k) const
    {
        return ((const Segment_0051bf30*)this)->GetDistanceSquared_0051c0b0((const Vec2_0051bf30&)k);
    }
    Point_0060ffe0 m_kA;  // src: GUESS (confidence: low)
    Point_0060ffe0 m_kB;  // src: GUESS (confidence: low)
};
// Up to twenty points of a line.
// src: GUESS (confidence: low)
struct Block_0060ffe0
{
    // src: GUESS (confidence: low)
    __forceinline unsigned int size() const { return m_uiCount; }
    // src: GUESS (confidence: low)
    __forceinline Point_0060ffe0& operator[](const unsigned int& ui) { return m_akPoints[ui]; }
    // src: GUESS (confidence: low)
    __forceinline Point_0060ffe0& back() { return m_akPoints[m_uiCount - 1]; }
    // src: GUESS (confidence: low)
    unsigned int m_uiPrevious;  // src: GUESS (confidence: low)
    unsigned int m_uiNext;  // src: GUESS (confidence: low)
    unsigned int m_uiCount : 31;  // src: GUESS (confidence: low)
    unsigned int m_bDeleted : 1;  // src: GUESS (confidence: low)
    Point_0060ffe0 m_akPoints[20];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Pool_0060ffe0
{
    int m_ai00[2];  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline Block_0060ffe0& operator[](unsigned int ui) { return m_pkBlocks[ui]; }
    // src: GUESS (confidence: low)
    __forceinline Point_0060ffe0& Get(unsigned int uiBlock, unsigned int uiIndex) { return m_pkBlocks[uiBlock].m_akPoints[uiIndex]; }
    Block_0060ffe0* m_pkBlocks;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Iter_0060f2d0
{
public:
    // src: GUESS (confidence: low) [0x0060f2d0]
    __declspec(noalias) Iter_0060f2d0& fn_0060f2d0();
};
// A place in a line.
// src: GUESS (confidence: low)
struct Place_0060ffe0
{
    // src: GUESS (confidence: low)
    __forceinline Place_0060ffe0(Pool_0060ffe0** ppPool)
    {
        m_ppPool = ppPool;
        m_uiBlock = 0xfffffff;
        m_uiIndex = 0;
        m_uiCount = 0;
    }
    // src: GUESS (confidence: low)
    __forceinline Place_0060ffe0& operator--()
    {
        ((Iter_0060f2d0*)this)->fn_0060f2d0();
        return *this;
    }
    // src: GUESS (confidence: low)
    __forceinline Point_0060ffe0& operator*() const { return (*m_ppPool)->Get(m_uiBlock, m_uiIndex); }
    Pool_0060ffe0** m_ppPool;  // src: GUESS (confidence: low)
    unsigned int m_uiCount;  // src: GUESS (confidence: low)
    unsigned int m_uiBlock;  // src: GUESS (confidence: low)
    unsigned int m_uiIndex;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class ChunkList_0060fea0
{
public:
    // src: GUESS (confidence: low) [0x0060fea0]
    unsigned int PushBack(const Pair8_0060ead0& kPoint);
};
// The points of a line.
// src: GUESS (confidence: low)
struct Loop_0060ffe0
{
    Pool_0060ffe0* m_pkPool;  // src: GUESS (confidence: low)
    int m_iBlocks;  // src: GUESS (confidence: low)
    unsigned int m_uiFirst;  // src: GUESS (confidence: low)
    unsigned int m_uiLast;  // src: GUESS (confidence: low)
    int m_iPoints;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Points_0060ffe0 : public Loop_0060ffe0
{
    // src: GUESS (confidence: low)
    __forceinline int size() const { return m_iPoints; }
    // src: GUESS (confidence: low)
    __forceinline Place_0060ffe0 end() { return Place_0060ffe0(&m_pkPool); }
    // src: GUESS (confidence: low)
    __forceinline Point_0060ffe0& back() { return m_pkPool->m_pkBlocks[m_uiLast].back(); }
    // src: GUESS (confidence: low)
    __forceinline Block_0060ffe0& Block(const unsigned int& ui) { return (*m_pkPool)[ui]; }
    // src: GUESS (confidence: low)
    __forceinline void Add(Point_0060ffe0 k) { ((ChunkList_0060fea0*)this)->PushBack((const Pair8_0060ead0&)k); }
    // src: GUESS (confidence: low)
    __forceinline void PushBack(const Point_0060ffe0& k) { ((ChunkList_0060fea0*)this)->PushBack((const Pair8_0060ead0&)k); }
};

// src: GUESS (confidence: low) [0x0060ffe0]
void AddPoint_0060ffe0(Loop_0060ffe0* pkLine, Vector2_0060ffe0 kPoint, float fTolerance)
{
    Points_0060ffe0& kPoints = *(Points_0060ffe0*)pkLine;
    if (kPoints.size() == 0)
    {
        kPoints.Add(Point_0060ffe0(kPoint));
        return;
    }
    else if (kPoints.size() == 1)
    {
        if (kPoints.back() != (const Point_0060ffe0&)kPoint)
            kPoints.Add(Point_0060ffe0(kPoint));
        return;
    }
    else
    {
        Place_0060ffe0 kPlace = kPoints.end();
        --kPlace;
        --kPlace;
        Segment_0060ffe0 kSegment((const Point_0060ffe0&)kPoint, *kPlace);
        if ((const Point_0060ffe0&)kPoint != kPoints.back() && kSegment.m_kB == (const Point_0060ffe0&)kPoint)
            kPoints.Add(Point_0060ffe0(kPoint));
        if (kSegment.GetDistanceSquared(kPoints.back()) < fTolerance)
        {
            kPlace = kPoints.end();
            --kPlace;
            *kPlace = Point_0060ffe0(kPoint);
        }
        else
            kPoints.PushBack(Point_0060ffe0(kPoint));
    }
}
