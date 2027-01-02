// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// c5d-review: noalias on one called function (0x0051dcf0), which decides where a pointer is saved
// Moves all points of a road sideways by the width of the map, and keeps them between its left and right edges.
#include <xmmintrin.h>

// src: GUESS (confidence: low)
struct Point_0051eb20
{
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Block_0051eb20
{
    unsigned int m_uiPrevious;  // src: GUESS (confidence: low)
    unsigned int m_uiNext;  // src: GUESS (confidence: low)
    unsigned int m_uiCount : 31;  // src: GUESS (confidence: low)
    unsigned int m_bDeleted : 1;  // src: GUESS (confidence: low)
    Point_0051eb20 m_akPoints[6];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct SlotPool_0051dcf0
{
    int m_ai00[2];  // src: GUESS (confidence: low)
    Block_0051eb20* m_pkBlocks;  // src: GUESS (confidence: low)
};
// A place in a road: its block, that block's size, and the number in the block.
// src: GUESS (confidence: low)
struct Handle_0051dcf0
{
    // src: GUESS (confidence: low), at 0x0051dcf0
    __declspec(noalias) Handle_0051dcf0(unsigned int uiId, SlotPool_0051dcf0** ppPool);
    // src: GUESS (confidence: low)
    __forceinline Handle_0051dcf0() {}
    // src: GUESS (confidence: low)
    __forceinline Handle_0051dcf0(SlotPool_0051dcf0** ppPool, unsigned int uiBlock)
    {
        m_ppPool = ppPool;
        m_uiSlot = uiBlock;
        m_uiExtra = 0;
        m_uSerial = 0;
    }

    // src: GUESS (confidence: low)
    __forceinline bool operator!=(const Handle_0051dcf0& k) const { return m_uiSlot != k.m_uiSlot || m_uiExtra != k.m_uiExtra; }
    // src: GUESS (confidence: low)
    __forceinline void Next(Block_0051eb20* pkBlocks, const Block_0051eb20& kBlock)
    {
        if (++m_uiExtra >= m_uSerial)
        {
            const unsigned int uiNext = kBlock.m_uiNext;
            if (uiNext == 0xfffffff)
            {
                m_uiSlot = uiNext;
                m_uiExtra = 0;
                m_uSerial = 0;
            }
            else
            {
                m_uiSlot = uiNext;
                m_uiExtra = 0;
                m_uSerial = pkBlocks[uiNext].m_uiCount;
            }
        }
    }

    SlotPool_0051dcf0** m_ppPool;  // src: GUESS (confidence: low)
    unsigned int m_uSerial;  // src: GUESS (confidence: low)
    unsigned int m_uiSlot;  // src: GUESS (confidence: low)
    unsigned int m_uiExtra;  // src: GUESS (confidence: low)
};
// The points of a road.
// src: GUESS (confidence: low)
struct Points_0051eb20
{
    // src: GUESS (confidence: low)
    __forceinline Handle_0051dcf0 begin()
    {
        if (m_uiFirst == 0xfffffff)
            return Handle_0051dcf0(&m_pkPool, m_uiFirst);
        return Handle_0051dcf0(m_uiFirst << 8, &m_pkPool);
    }
    // src: GUESS (confidence: low)
    __forceinline Handle_0051dcf0 end() { return Handle_0051dcf0(&m_pkPool, 0xfffffff); }

    SlotPool_0051dcf0* m_pkPool;  // src: GUESS (confidence: low)
    int m_iBlocks;  // src: GUESS (confidence: low)
    unsigned int m_uiFirst;  // src: GUESS (confidence: low)
    unsigned int m_uiLast;  // src: GUESS (confidence: low)
    int m_iPoints;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Line_0051eb20
{
    Points_0051eb20 m_kPoints;  // src: GUESS (confidence: low)
    char m_ac14[0x24];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline float Min_0051eb20(float fA, float fB)
{
    float fResult;
    _mm_store_ss(&fResult, _mm_min_ss(_mm_load_ss(&fA), _mm_load_ss(&fB)));
    return fResult;
}
// src: GUESS (confidence: low)
__forceinline float Max_0051eb20(float fA, float fB)
{
    float fResult;
    _mm_store_ss(&fResult, _mm_max_ss(_mm_load_ss(&fA), _mm_load_ss(&fB)));
    return fResult;
}
// src: GUESS (confidence: low)
class RoadNetwork_0051fc00
{
public:
    // src: GUESS (confidence: low) [0x0051eb20]
    void MoveRoad_0051eb20(unsigned int uiLine);
    // src: GUESS (confidence: low)
    __forceinline float GetWidth() const { return m_iWidth * m_fCellX; }

    char m_ac00[0x6c];  // src: GUESS (confidence: low)
    float m_fCellX;  // +0x6c, src: GUESS (confidence: low)
    float m_fCellY;  // src: GUESS (confidence: low)
    float m_fMinX;  // +0x74, src: GUESS (confidence: low)
    float m_fMinY;  // src: GUESS (confidence: low)
    float m_fMaxX;  // +0x7c, src: GUESS (confidence: low)
    float m_fMaxY;  // src: GUESS (confidence: low)
    char m_ac84[0xc];  // src: GUESS (confidence: low)
    int m_iWidth;  // +0x90, src: GUESS (confidence: low)
    char m_ac94[0x30];  // src: GUESS (confidence: low)
    Line_0051eb20* m_pkLines;  // +0xc4, src: GUESS (confidence: low)
};

void RoadNetwork_0051fc00::MoveRoad_0051eb20(unsigned int uiLine)
{
    Line_0051eb20& kLine = m_pkLines[uiLine];
    Handle_0051dcf0 it;
    for (it = kLine.m_kPoints.begin(); it != kLine.m_kPoints.end();)
    {
        Block_0051eb20* pkBlocks = (*it.m_ppPool)->m_pkBlocks;
        Block_0051eb20& kBlock = pkBlocks[it.m_uiSlot];
        Point_0051eb20& k = kBlock.m_akPoints[it.m_uiExtra];
        k.x += GetWidth();
        const float fMaxX = m_fMaxX;
        k.x = Min_0051eb20(fMaxX, k.x);
        const float fMinX = m_fMinX;
        k.x = Max_0051eb20(fMinX, k.x);
        it.Next(pkBlocks, kBlock);
    }
}
