// c5d-cflags: -/EHsc -/arch:SSE2 +/arch:SSE
// c5d-review: __declspec(noalias) on the curve's three functions: without it the curve's members are read again in
// every loop.
// Makes the lines of the rivers less even: every line of more than six points is brought to a coarser level, its
// points are moved a little at random, and after the way back to the full number of points moved a little once more.
#include <stdlib.h>

// src: GUESS (confidence: medium) [0x0045e080]
void FireFreeAligned(void* pBlock);
// src: SDK
class TempHeap
{
public:
    // src: SDK [0x00476b80]
    int Contains(void* pBlock) const;
    // src: SDK [0x00476b30]
    void Release(int iBlock);
};
// src: SDK [0x004769c0]
extern "C" TempHeap* GetTempHeap();

// src: GUESS (confidence: low)
struct Vec2_00631db0
{
    __forceinline Vec2_00631db0() {}  // src: GUESS (confidence: low)
    __forceinline Vec2_00631db0(const Vec2_00631db0& k) : x(k.x), y(k.y) {}  // src: GUESS (confidence: low)
    __forceinline Vec2_00631db0(float fX, float fY) : x(fX), y(fY) {}  // src: GUESS (confidence: low)

    float x, y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline void Shake_00631db0(float& f)
{
    f += rand() % 15 - 7.5f;
}
// src: GUESS (confidence: low)
class Vector_00631db0
{
public:
    // src: GUESS (confidence: low)
    __forceinline ~Vector_00631db0()
    {
        TempHeap* pkHeap = GetTempHeap();
        void* pBlock = m_pData;
        if (pkHeap->Contains(pBlock))
            pkHeap->Release((int)pBlock);
        else
            FireFreeAligned(pBlock);
    }

    Vec2_00631db0* m_pData;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;   // src: GUESS (confidence: low)
    unsigned int m_uiMax;    // src: GUESS (confidence: low)
};
// The points of a line, at a level of detail that can be changed.
// src: GUESS (confidence: low)
class Curve_00631db0
{
public:
    // src: GUESS (confidence: low) [0x00631390]
    __declspec(noalias) Curve_00631db0(unsigned int uiCount, Vec2_00631db0 kStart);
    // src: GUESS (confidence: low) [0x0062c0e0]
    __declspec(noalias) void MakeCoarser();
    // src: GUESS (confidence: low) [0x00631400]
    __declspec(noalias) void MakeFiner();
    // src: GUESS (confidence: low)
    __forceinline Vec2_00631db0& operator[](unsigned int ui) { return m_kElems.m_pData[m_uiOffset + ui]; }

    int m_iLevel;              // src: GUESS (confidence: low)
    unsigned int m_uiOffset;   // src: GUESS (confidence: low)
    unsigned int m_uiCount;    // src: GUESS (confidence: low)
    Vector_00631db0 m_kElems;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Point_00631db0
{
    float x, y, z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Line_00631db0
{
    Point_00631db0* m_pkPoints;  // src: GUESS (confidence: low)
    unsigned int m_uiPoints;     // src: GUESS (confidence: low)
    int m_ai08[2];               // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class RiverLines_00631db0
{
public:
    void MakeUneven();  // src: GUESS (confidence: low) [0x00631db0]

    int m_i00;                  // src: GUESS (confidence: low)
    Line_00631db0* m_pkLines;   // src: GUESS (confidence: low)
    unsigned int m_uiLines;     // src: GUESS (confidence: low)
};

void RiverLines_00631db0::MakeUneven()
{
    const unsigned int uiLines = m_uiLines;
    for (unsigned int uiLine = 0; uiLine < uiLines; ++uiLine)
    {
        Line_00631db0& kLine = m_pkLines[uiLine];
        const unsigned int uiPoints = kLine.m_uiPoints / 2 * 2;
        if (uiPoints > 6)
        {
            Curve_00631db0 kCurve(uiPoints, Vec2_00631db0());
            for (unsigned int ui = 0; ui < uiPoints; ++ui)
                kCurve[ui] = Vec2_00631db0(kLine.m_pkPoints[ui].x, kLine.m_pkPoints[ui].y);
            kCurve.MakeCoarser();
            const unsigned int uiLast = kCurve.m_uiCount - 1;
            for (unsigned int ui = 1; ui < uiLast; ++ui)
            {
                if (rand() % 2 == 0)
                {
                    kCurve[ui].x += rand() % 10 - 5.0f;
                    kCurve[ui].y += rand() % 10 - 5.0f;
                }
            }
            kCurve.MakeFiner();
            for (unsigned int ui = 0; ui < uiPoints; ++ui)
            {
                kLine.m_pkPoints[ui].x = kCurve[ui].x;
                kLine.m_pkPoints[ui].y = kCurve[ui].y;
            }
            for (unsigned int ui = 0; ui < uiPoints; ++ui)
            {
                if (rand() % 2 == 0)
                {
                    Shake_00631db0(kLine.m_pkPoints[ui].x);
                    Shake_00631db0(kLine.m_pkPoints[ui].y);
                }
            }
        }
    }
}
