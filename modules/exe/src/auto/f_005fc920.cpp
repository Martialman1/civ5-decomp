// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE +/GS-
// c5d-pch: limits
// Cuts a closed line of points into triangles: cuts off one corner after the other and writes down the three point
// numbers of each.
#include <limits>
#include <new>
#include <malloc.h>

// src: GUESS (confidence: low)
template <class T, bool bPODType> class BaseVector
{
public:
    struct FDefaultFastVectorAllocator;  // src: GUESS (confidence: low)
    T* m_pData;  // src: GUESS (confidence: low)
    unsigned int m_uiCurrSize;  // src: GUESS (confidence: low)
    unsigned int m_uiCurrMaxSize;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
template <class T, unsigned int nCapacity, bool bPODType, unsigned int AllocPool, unsigned int nSubID>
class FStaticVector : public BaseVector<T, bPODType>
{
public:
    // src: GUESS (confidence: low)
    void GrowSize(unsigned int uiFit);
    // src: GUESS (confidence: low)
    unsigned int size() const { return this->m_uiCurrSize; }
    // src: GUESS (confidence: low)
    unsigned int push_back(const T& element)
    {
        m_bIsResized = false;
        if (this->m_uiCurrSize == this->m_uiCurrMaxSize)
            GrowSize(this->m_uiCurrMaxSize);
        new ((void*)(this->m_pData + this->m_uiCurrSize)) T(element);
        return this->m_uiCurrSize++;
    }
    char m_acLocal[nCapacity * sizeof(T)];  // src: GUESS (confidence: low)
    bool m_bIsResized;  // +0x4c, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Elem_005fa570
{
    // src: GUESS (confidence: low)
    Elem_005fa570(unsigned int ui) { m_as[0] = (short)ui; }
    short m_as[1];  // src: GUESS (confidence: low)
};
typedef FStaticVector<Elem_005fa570, 32, true, 0x37, 0> Indices_005fc920;

// src: GUESS (confidence: low)
struct Vec2_005fc920
{

    // src: GUESS (confidence: low)
    Vec2_005fc920() {}
    float m_fX;  // src: GUESS (confidence: low)
    float m_fY;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x005fa610]
float GetArea_005fc920(const Vec2_005fc920* pBegin, const Vec2_005fc920* pEnd);
// src: GUESS (confidence: low) [0x005fa680]
bool IsInside_005fc920(const Vec2_005fc920* pFirst, const Vec2_005fc920* pEnd, const Vec2_005fc920& kPoint);
// src: GUESS (confidence: low) [0x006644e0]
float TriangleArea_005fc920(const Vec2_005fc920* a, const Vec2_005fc920* b, const Vec2_005fc920* c);

// src: GUESS (confidence: low) [0x005fc920]
unsigned int Triangulate_005fc920(const Vec2_005fc920* pBegin, const Vec2_005fc920* pEnd, Indices_005fc920& kIndices)
{
    const float fArea = GetArea_005fc920(pBegin, pEnd);
    unsigned int uiPoints = 0;
    for (const Vec2_005fc920* it = pBegin; it != pEnd; ++it, ++uiPoints)
        ;
    Vec2_005fc920* const pkPoints = (Vec2_005fc920*)_alloca(uiPoints * sizeof(Vec2_005fc920));
    uiPoints = 0;
    for (const Vec2_005fc920* it = pBegin; it != pEnd; ++it, ++uiPoints)
        pkPoints[uiPoints] = *it;
    unsigned int uiLeft = uiPoints - 2;
    while (uiLeft > 0)
    {
        unsigned int i = 0;
        for (; i < uiPoints; ++i)
        {
            if (pkPoints[i].m_fX != pkPoints[i].m_fX)
                continue;
            unsigned int j = (i + 1) % uiPoints;
            while (pkPoints[j].m_fX != pkPoints[j].m_fX)
                j = (j + 1) % uiPoints;
            unsigned int k = (j + 1) % uiPoints;
            while (pkPoints[k].m_fX != pkPoints[k].m_fX)
                k = (k + 1) % uiPoints;
            Vec2_005fc920 akCorner[3];
            akCorner[0] = pkPoints[i];
            akCorner[1] = pkPoints[j];
            akCorner[2] = pkPoints[k];
            int iInside = 0;
            for (unsigned int m = 0; m < uiPoints; ++m)
            {
                if (m != i && m != j && m != k && IsInside_005fc920(akCorner, akCorner + 3, pkPoints[m]))
                {
                    iInside = 1;
                    break;
                }
            }
            if (TriangleArea_005fc920(&pkPoints[i], &pkPoints[j], &pkPoints[k]) * fArea > 0.0f && iInside == 0)
            {
                pkPoints[j].m_fX = std::numeric_limits<float>::quiet_NaN();
                kIndices.push_back(i);
                kIndices.push_back(j);
                kIndices.push_back(k);
                --uiLeft;
                break;
            }
        }
        if (i == uiPoints)
            return 0;
    }
    return kIndices.size();
}
