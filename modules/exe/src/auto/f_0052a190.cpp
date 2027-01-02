// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// A point of a smooth curve along a row of points (a quadratic B-spline), at a given place along it.
#include <math.h>
#include <xmmintrin.h>

// src: GUESS (confidence: low)
struct Vec2_0052a190
{
    // src: GUESS (confidence: low)
    __forceinline Vec2_0052a190() {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_0052a190(const Vec2_0052a190& k) : x(k.x), y(k.y) {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_0052a190 operator*(float f) const
    {
        Vec2_0052a190 k(*this);
        k *= f;
        return k;
    }
    // src: GUESS (confidence: low)
    __forceinline Vec2_0052a190 operator+(const Vec2_0052a190& k) const
    {
        Vec2_0052a190 kSum;
        kSum.x = x + k.x;
        kSum.y = y + k.y;
        return kSum;
    }
    // src: GUESS (confidence: low)
    __forceinline Vec2_0052a190& operator*=(float f)
    {
        x *= f;
        y *= f;
        return *this;
    }
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// Where the walk along the points is.
// src: GUESS (confidence: low)
struct Iterator_0052a190
{
    // src: GUESS (confidence: low)
    __forceinline Iterator_0052a190() {}
    // src: GUESS (confidence: low)
    __forceinline Iterator_0052a190& operator+=(const int& iSteps)
    {
        m_pkAt += iSteps;
        return *this;
    }
    // src: GUESS (confidence: low)
    __forceinline Iterator_0052a190& operator++()
    {
        *this += 1;
        return *this;
    }
    // src: GUESS (confidence: low)
    __forceinline Iterator_0052a190& operator--()
    {
        --m_pkAt;
        return *this;
    }
    // src: GUESS (confidence: low)
    __forceinline const Vec2_0052a190& operator*() const { return *m_pkAt; }
    const Vec2_0052a190* m_pkAt;  // src: GUESS (confidence: low)
};
// Where the result goes.
// src: GUESS (confidence: low)
struct Result_0052a190
{
    // src: GUESS (confidence: low)
    __forceinline Vec2_0052a190& operator*() const { return *m_pkPoint; }
    Vec2_0052a190* m_pkPoint;  // src: GUESS (confidence: low)
};
// What each of the three points counts, by the powers of the place between them.
// src: GUESS (confidence: low) [0x00a2ae44]
extern const float g_aafWeights_00a2ae44[3][3];

// src: GUESS (confidence: low)
__forceinline int ToInt_0052a190(float f) { return _mm_cvttss_si32(_mm_load_ss(&f)); }
// src: GUESS (confidence: low)
__forceinline float GetWeight_0052a190(const float* pfWeights, float fPart, const float& fSquare)
{
    float f = pfWeights[2] * fSquare;
    f += pfWeights[1] * fPart;
    f += pfWeights[0];
    return f;
}
// src: GUESS (confidence: low)
__forceinline Iterator_0052a190 MoveTo_0052a190(const Iterator_0052a190& kFirst, int iFirst, int iAt)
{
    Iterator_0052a190 k;
    if (iFirst > iAt)
    {
        const int iBack = iFirst - iAt;
        iFirst -= iBack;
        const int& iSteps = -iBack;
        k.m_pkAt = kFirst.m_pkAt + iSteps;
    }
    else
        k = kFirst;
    if (iFirst < iAt)
        k.m_pkAt += iAt - iFirst;
    return k;
}
// src: GUESS (confidence: low)
__forceinline Vec2_0052a190 First_0052a190(Iterator_0052a190& kAt, const float& fWeight) { return *kAt * fWeight; }
// src: GUESS (confidence: low)
__forceinline Vec2_0052a190 Next_0052a190(Iterator_0052a190& kAt, const float& fWeight) { return *++kAt * fWeight; }
// src: GUESS (confidence: low)
__forceinline Vec2_0052a190 Last_0052a190(Iterator_0052a190& kAt, const float& fWeight)
{
    const Vec2_0052a190* const& pk = ++kAt.m_pkAt;
    return *pk * fWeight;
}
// src: GUESS (confidence: low)
__forceinline Vec2_0052a190 Sum_0052a190(Iterator_0052a190& kAt, float fPart)
{
    const float fSquare = fPart * fPart;
    const Vec2_0052a190 kFirst = First_0052a190(kAt, GetWeight_0052a190(g_aafWeights_00a2ae44[0], fPart, fSquare));
    const Vec2_0052a190 kSecond = Next_0052a190(kAt, GetWeight_0052a190(g_aafWeights_00a2ae44[1], fPart, fSquare));
    return kFirst + kSecond + Last_0052a190(kAt, GetWeight_0052a190(g_aafWeights_00a2ae44[2], fPart, fSquare));
}
// src: GUESS (confidence: low)
__forceinline Vec2_0052a190 GetAt_0052a190(int iPoints, Iterator_0052a190 kPoints, float fAt, int iFirst)
{
    float fPart = (float)(fAt - floor(fAt));
    const int iAt = ToInt_0052a190(fAt);
    Iterator_0052a190 kAt = MoveTo_0052a190(kPoints, iFirst, iAt);
    if (iAt >= iPoints - 2)
    {
        fPart = 1.0f;
        --kAt;
    }
    return Sum_0052a190(kAt, fPart);
}

// src: GUESS (confidence: low)
void GetCurvePoint_0052a190(Result_0052a190 kResult, int iPoints, Iterator_0052a190 kPoints, float fAt, int iFirst)
{
    const Vec2_0052a190 kPoint = GetAt_0052a190(iPoints, kPoints, fAt, iFirst);
    Vec2_0052a190& kOut = *kResult;
    kOut.x = kPoint.x;
    kOut.y = kPoint.y;
}
