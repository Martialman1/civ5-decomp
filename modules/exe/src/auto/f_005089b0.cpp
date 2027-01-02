// c5d-cflags: -/EHsc -/GL +/GS-
// Lays the stamps of a piece of terrain over its points: every stamp is unpacked for the part that meets the piece and
// adds its heights, by weight, to the points of its own sort.
#include <stdlib.h>

// src: GUESS (confidence: low)
struct Coord_005089b0
{
    int m_x;  // src: GUESS (confidence: low)
    int m_y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Picture_00515810
{
public:
    // src: GUESS (confidence: low) [0x00515810]
    void Unpack(int iFirstRow, int iLeft, int iTop, int iRight, int iBottom, unsigned char* pTo, int bSmall);
};
// src: GUESS (confidence: low)
class Picture_00515710
{
public:
    // src: GUESS (confidence: low) [0x00515710]
    void Unpack(int iFirstRow, int iLeft, int iTop, int iRight, int iBottom, unsigned char* pTo, bool bSmall);
};
// src: GUESS (confidence: low)
class RleLayers_00515530
{
public:
    // src: GUESS (confidence: low) [0x00515620]
    void Unpack(int iFirstRow, int iLeft, int iTop, int iRight, int iBottom, unsigned short* pTo, bool bSmall);
};
// src: GUESS (confidence: low) [0x00b9bb74]
extern RleLayers_00515530* g_pkStampLayers_00b9bb74;
// src: GUESS (confidence: low) [0x00a2a434]
extern unsigned int g_gridSize_00a2a434;

// src: GUESS (confidence: low)
struct Point_005089b0
{
    float m_fHeight;          // src: GUESS (confidence: low)
    float m_fScale;           // src: GUESS (confidence: low)
    unsigned char m_ucSort;   // src: GUESS (confidence: low)
    unsigned char m_ucKind;   // src: GUESS (confidence: low)
    unsigned char m_ucOrder;  // src: GUESS (confidence: low)
    unsigned char m_uc0b;     // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Stamp_005089b0
{
    int m_iSmall;            // src: GUESS (confidence: low)
    int m_iKindRow;          // +0x04  src: GUESS (confidence: low)
    int m_iHeightRow;        // +0x08  src: GUESS (confidence: low)
    int m_iWeightRow;        // +0x0c  src: GUESS (confidence: low)
    int m_iOrderRow;         // +0x10  src: GUESS (confidence: low)
    Coord_005089b0 m_kFrom;  // +0x14  src: GUESS (confidence: low)
    Coord_005089b0 m_kTo;    // +0x1c  src: GUESS (confidence: low)
    int m_ai24[2];           // src: GUESS (confidence: low)
    int m_iSort;             // +0x2c  src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct StampList_005089b0
{
    Stamp_005089b0* m_pkStamps;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline int Min_005089b0(int a, int b) { return a < b ? a : b; }
// src: GUESS (confidence: low)
__forceinline int Max_005089b0(int a, int b) { return a > b ? a : b; }

// src: GUESS (confidence: low)
class Piece_005089b0
{
public:
    // src: GUESS (confidence: low) [0x005089b0]
    void AddStamps();

    int m_ai000[4];                // src: GUESS (confidence: low)
    unsigned int m_uiStamps;       // +0x010  src: GUESS (confidence: low)
    int m_aiStamps[0x1f4];         // +0x014  src: GUESS (confidence: low)
    Point_005089b0* m_pkPoints;    // +0x7e4  src: GUESS (confidence: low)
    StampList_005089b0* m_pkList;  // +0x7e8  src: GUESS (confidence: low)
    float m_fBase;                 // +0x7ec  src: GUESS (confidence: low)
    int m_i7f0;                    // src: GUESS (confidence: low)
    Coord_005089b0 m_kSize;        // +0x7f4  src: GUESS (confidence: low)
    Coord_005089b0 m_kMin;         // +0x7fc  src: GUESS (confidence: low)
    Coord_005089b0 m_kMax;         // +0x804  src: GUESS (confidence: low)
};

void Piece_005089b0::AddStamps()
{
    for (unsigned int ui = 0; ui < m_uiStamps; ++ui)
    {
        const Stamp_005089b0& kStamp = m_pkList->m_pkStamps[m_aiStamps[ui]];
        Coord_005089b0 kStep;
        kStep.m_x = kStamp.m_kTo.m_x > kStamp.m_kFrom.m_x ? 1 : -1;
        kStep.m_y = kStamp.m_kTo.m_y > kStamp.m_kFrom.m_y ? 1 : -1;
        Coord_005089b0 kFrom = kStamp.m_kFrom;
        Coord_005089b0 kTo = kStamp.m_kTo;
        if (Min_005089b0(kTo.m_x, kFrom.m_x) > m_kMax.m_x)
        {
            kFrom.m_x -= m_kSize.m_x;
            kTo.m_x -= m_kSize.m_x;
        }
        if (Max_005089b0(kTo.m_x, kFrom.m_x) < m_kMin.m_x)
        {
            kFrom.m_x += m_kSize.m_x;
            kTo.m_x += m_kSize.m_x;
        }
        Coord_005089b0 kStart;
        Coord_005089b0 kEnd;
        Coord_005089b0 kLow;
        Coord_005089b0 kHigh;
        if (kStep.m_x == 1)
        {
            const int iMax = Min_005089b0(m_kMax.m_x, kTo.m_x);
            const int iMin = Max_005089b0(m_kMin.m_x, kFrom.m_x);
            kStart.m_x = iMin;
            kEnd.m_x = iMax;
            kLow.m_x = iMin - kFrom.m_x;
            kHigh.m_x = kLow.m_x + abs(iMin - iMax);
        }
        else
        {
            const int iMax = Min_005089b0(m_kMax.m_x, kFrom.m_x);
            const int iMin = Max_005089b0(m_kMin.m_x, kTo.m_x);
            kStart.m_x = iMax - 1;
            kEnd.m_x = iMin - 1;
            kLow.m_x = kFrom.m_x - iMax;
            kHigh.m_x = kLow.m_x + abs(iMin - iMax);
        }
        if (kStep.m_y == 1)
        {
            const int iMax = Min_005089b0(m_kMax.m_y, kTo.m_y);
            const int iMin = Max_005089b0(m_kMin.m_y, kFrom.m_y);
            kStart.m_y = iMin;
            kEnd.m_y = iMax;
            kLow.m_y = iMin - kFrom.m_y;
            kHigh.m_y = kLow.m_y + abs(iMin - iMax);
        }
        else
        {
            const int iMax = Min_005089b0(m_kMax.m_y, kFrom.m_y);
            const int iMin = Max_005089b0(m_kMin.m_y, kTo.m_y);
            kStart.m_y = iMax - 1;
            kEnd.m_y = iMin - 1;
            kLow.m_y = kFrom.m_y - iMax;
            kHigh.m_y = kLow.m_y + abs(iMin - iMax);
        }
        kStart.m_x += m_kSize.m_x * 10;
        kEnd.m_x += m_kSize.m_x * 10;

        unsigned char aucOrders[0x1000];
        unsigned char aucWeights[0x1000];
        unsigned char aucKinds[0x1000];
        unsigned short ausHeights[0x1000];
        Coord_005089b0 kWidth;
        kWidth.m_x = kHigh.m_x - kLow.m_x;
        kWidth.m_y = kHigh.m_y - kLow.m_y;
        ((Picture_00515810*)g_pkStampLayers_00b9bb74)->Unpack(kStamp.m_iKindRow, kLow.m_x, kLow.m_y, kHigh.m_x,
                                                              kHigh.m_y, aucKinds, kStamp.m_iSmall);
        ((Picture_00515710*)g_pkStampLayers_00b9bb74)->Unpack(kStamp.m_iOrderRow, kLow.m_x, kLow.m_y, kHigh.m_x,
                                                              kHigh.m_y, aucOrders, kStamp.m_iSmall != 0);
        ((Picture_00515710*)g_pkStampLayers_00b9bb74)->Unpack(kStamp.m_iWeightRow, kLow.m_x, kLow.m_y, kHigh.m_x,
                                                              kHigh.m_y, aucWeights, kStamp.m_iSmall != 0);
        g_pkStampLayers_00b9bb74->Unpack(kStamp.m_iHeightRow, kLow.m_x, kLow.m_y, kHigh.m_x, kHigh.m_y, ausHeights,
                                         kStamp.m_iSmall != 0);

        Coord_005089b0 kPos;
        Coord_005089b0 kIndex;
        kIndex.m_y = 0;
        for (kPos.m_y = kStart.m_y; kPos.m_y != kEnd.m_y; kPos.m_y += kStep.m_y)
        {
            for (kPos.m_x = kStart.m_x, kIndex.m_x = 0; kPos.m_x != kEnd.m_x; kPos.m_x += kStep.m_x)
            {
                const int iX = kPos.m_x % m_kSize.m_x;
                if (iX >= m_kMin.m_x && kPos.m_y >= m_kMin.m_y && iX < m_kMax.m_x && kPos.m_y < m_kMax.m_y)
                {
                    Point_005089b0& kPoint = m_pkPoints[kPos.m_y % g_gridSize_00a2a434 * 64 + iX % g_gridSize_00a2a434];
                    if (kPoint.m_ucSort == kStamp.m_iSort)
                    {
                        const int iIndex = kIndex.m_y * kWidth.m_x + kIndex.m_x;
                        if (aucOrders[iIndex] > kPoint.m_ucOrder)
                        {
                            kPoint.m_ucOrder = aucOrders[iIndex];
                            kPoint.m_ucKind = aucKinds[iIndex];
                        }
                        const float fWeight = aucWeights[iIndex] / 255.0f;
                        kPoint.m_fHeight += (ausHeights[iIndex] / 65535.0f - m_fBase) * fWeight;
                        kPoint.m_fScale += fWeight;
                    }
                }
                ++kIndex.m_x;
            }
            ++kIndex.m_y;
        }
    }
}
