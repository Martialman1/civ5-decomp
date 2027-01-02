// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// A point of a smooth curve along a row of points (a quadratic B-spline) at a given place along it.
#include <math.h>
#include <xmmintrin.h>

// src: GUESS (confidence: low)
struct Vec3_005de210
{
    // src: GUESS (confidence: low)
    __forceinline Vec3_005de210() {}
    // src: GUESS (confidence: low)
    __forceinline Vec3_005de210(const Vec3_005de210& k) : x(k.x), y(k.y), z(k.z) {}
    // src: GUESS (confidence: low)
    __forceinline Vec3_005de210 operator*(float f) const
    {
        Vec3_005de210 k(*this);
        k.x *= f;
        k.y *= f;
        k.z *= f;
        return Vec3_005de210(k);
    }
    // src: GUESS (confidence: low)
    __forceinline Vec3_005de210 operator+(Vec3_005de210 k) const
    {
        Vec3_005de210 kSum;
        kSum.Set(x + k.x, y + k.y, z + k.z);
        return kSum;
    }
    // src: GUESS (confidence: low)
    __forceinline void Set(float fX, float fY, float fZ)
    {
        x = fX;
        y = fY;
        z = fZ;
    }
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};
// Where the walk along the points is.
// src: GUESS (confidence: low)
struct Iterator_005de210
{
    // src: GUESS (confidence: low)
    __forceinline Iterator_005de210() {}
    // src: GUESS (confidence: low)
    __forceinline Iterator_005de210& operator+=(const int& iSteps)
    {
        m_pkAt += iSteps;
        return *this;
    }
    // src: GUESS (confidence: low)
    __forceinline Iterator_005de210& operator++()
    {
        *this += 1;
        return *this;
    }
    // src: GUESS (confidence: low)
    __forceinline Iterator_005de210& operator--()
    {
        --m_pkAt;
        return *this;
    }
    // src: GUESS (confidence: low)
    __forceinline const Vec3_005de210& operator*() const { return *m_pkAt; }
    const Vec3_005de210* m_pkAt;  // src: GUESS (confidence: low)
};
// Where the result goes.
// src: GUESS (confidence: low)
struct Result_005de210
{
    // src: GUESS (confidence: low)
    __forceinline Vec3_005de210& operator*() const { return *m_pkPoint; }
    Vec3_005de210* m_pkPoint;  // src: GUESS (confidence: low)
};
// What each of the three points counts, by the powers of the place between them.
// src: EXE [0x00a2df44]
extern const float g_aafWeights_00a2df44[3][3];

// src: GUESS (confidence: low)
__forceinline int ToInt_005de210(float f) { return _mm_cvttss_si32(_mm_load_ss(&f)); }
// src: GUESS (confidence: low)
__forceinline float Evaluate_005de210(float fConstant, float fLinear, float fQuadratic, float fPart, float fSquare)
{
    return fQuadratic * fSquare + fLinear * fPart + fConstant;
}
// src: GUESS (confidence: low)
__forceinline Iterator_005de210 MoveTo_005de210(Iterator_005de210 kFirst, int& iFirst, int iAt)
{
    Iterator_005de210 k;
    if (iFirst > iAt)
    {
        const int iBack = iFirst - iAt;
        iFirst -= iBack;
        const int& iNumbers = iBack * -3;
        k.m_pkAt = (const Vec3_005de210*)((const float*)kFirst.m_pkAt + iNumbers);
    }
    else
        k = kFirst;
    if (iFirst < iAt)
        k.m_pkAt += iAt - iFirst;
    return k;
}
// src: GUESS (confidence: low)
__forceinline Vec3_005de210 Sum_005de210(Iterator_005de210& kAt, float fPart)
{
    const float fSquare = fPart * fPart;
    const Vec3_005de210 kFirst = *kAt * Evaluate_005de210(g_aafWeights_00a2df44[0][0], g_aafWeights_00a2df44[0][1],
                                                 g_aafWeights_00a2df44[0][2], fPart, fSquare);
    ++kAt;
    const Vec3_005de210 kSecond = *kAt * Evaluate_005de210(g_aafWeights_00a2df44[1][0], g_aafWeights_00a2df44[1][1],
                                                 g_aafWeights_00a2df44[1][2], fPart, fSquare);
    const Vec3_005de210* const& pkThird = ++kAt.m_pkAt;
    const Vec3_005de210 kThird = *pkThird * Evaluate_005de210(g_aafWeights_00a2df44[2][0], g_aafWeights_00a2df44[2][1],
                                                 g_aafWeights_00a2df44[2][2], fPart, fSquare);
    return kFirst + kSecond + kThird;
}

// src: GUESS (confidence: low) [0x005de210]
void GetCurvePoint_005de210(Result_005de210 kResult, int iPoints, Iterator_005de210 kPoints, float fAt, int iFirst)
{
    float fPart = (float)(fAt - floor(fAt));
    const int iAt = ToInt_005de210(fAt);
    Iterator_005de210 kAt = MoveTo_005de210(kPoints, iFirst, iAt);
    if (iAt >= iPoints - 2)
    {
        fPart = 1.0f;
        --kAt;
    }
    const Vec3_005de210 kPoint = Sum_005de210(kAt, fPart);
    Vec3_005de210& kOut = *kResult;
    kOut.Set(kPoint.x, kPoint.y, kPoint.z);
}
