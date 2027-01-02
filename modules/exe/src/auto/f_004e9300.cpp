// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// A point of a smooth curve along a row of points (a quadratic B-spline) at a given place along it.
#include <math.h>
#include <xmmintrin.h>

// src: GUESS (confidence: low)
struct Vec3_004e9300
{
    // src: GUESS (confidence: low)
    __forceinline Vec3_004e9300() {}
    // src: GUESS (confidence: low)
    __forceinline Vec3_004e9300(const Vec3_004e9300& k) : x(k.x), y(k.y), z(k.z) {}
    // src: GUESS (confidence: low)
    __forceinline Vec3_004e9300 operator*(float f) const
    {
        Vec3_004e9300 k(*this);
        k.x *= f;
        k.y *= f;
        k.z *= f;
        return Vec3_004e9300(k);
    }
    // src: GUESS (confidence: low)
    __forceinline Vec3_004e9300 operator+(Vec3_004e9300 k) const
    {
        Vec3_004e9300 kSum;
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
struct Iterator_004e9300
{
    // src: GUESS (confidence: low)
    __forceinline Iterator_004e9300() {}
    // src: GUESS (confidence: low)
    __forceinline Iterator_004e9300& operator+=(const int& iSteps)
    {
        m_pkAt += iSteps;
        return *this;
    }
    // src: GUESS (confidence: low)
    __forceinline Iterator_004e9300& operator++()
    {
        *this += 1;
        return *this;
    }
    // src: GUESS (confidence: low)
    __forceinline Iterator_004e9300& operator--()
    {
        --m_pkAt;
        return *this;
    }
    // src: GUESS (confidence: low)
    __forceinline const Vec3_004e9300& operator*() const { return *m_pkAt; }
    const Vec3_004e9300* m_pkAt;  // src: GUESS (confidence: low)
};
// Where the result goes.
// src: GUESS (confidence: low)
struct Result_004e9300
{
    // src: GUESS (confidence: low)
    __forceinline Vec3_004e9300& operator*() const { return *m_pkPoint; }
    Vec3_004e9300* m_pkPoint;  // src: GUESS (confidence: low)
};
// What each of the three points counts, by the powers of the place between them.
// src: EXE [0x00a29ae4]
extern const float g_aafWeights_00a29ae4[3][3];

// src: GUESS (confidence: low)
__forceinline int ToInt_004e9300(float f) { return _mm_cvttss_si32(_mm_load_ss(&f)); }
// src: GUESS (confidence: low)
__forceinline float Evaluate_004e9300(float fConstant, float fLinear, float fQuadratic, float fPart, float fSquare)
{
    return fQuadratic * fSquare + fLinear * fPart + fConstant;
}
// src: GUESS (confidence: low)
__forceinline Iterator_004e9300 MoveTo_004e9300(Iterator_004e9300 kFirst, int& iFirst, int iAt)
{
    Iterator_004e9300 k;
    if (iFirst > iAt)
    {
        const int iBack = iFirst - iAt;
        iFirst -= iBack;
        const int& iNumbers = iBack * -3;
        k.m_pkAt = (const Vec3_004e9300*)((const float*)kFirst.m_pkAt + iNumbers);
    }
    else
        k = kFirst;
    if (iFirst < iAt)
        k.m_pkAt += iAt - iFirst;
    return k;
}
// src: GUESS (confidence: low)
__forceinline Vec3_004e9300 Sum_004e9300(Iterator_004e9300& kAt, float fPart)
{
    const float fSquare = fPart * fPart;
    const Vec3_004e9300 kFirst = *kAt * Evaluate_004e9300(g_aafWeights_00a29ae4[0][0], g_aafWeights_00a29ae4[0][1],
                                                 g_aafWeights_00a29ae4[0][2], fPart, fSquare);
    ++kAt;
    const Vec3_004e9300 kSecond = *kAt * Evaluate_004e9300(g_aafWeights_00a29ae4[1][0], g_aafWeights_00a29ae4[1][1],
                                                 g_aafWeights_00a29ae4[1][2], fPart, fSquare);
    const Vec3_004e9300* const& pkThird = ++kAt.m_pkAt;
    const Vec3_004e9300 kThird = *pkThird * Evaluate_004e9300(g_aafWeights_00a29ae4[2][0], g_aafWeights_00a29ae4[2][1],
                                                 g_aafWeights_00a29ae4[2][2], fPart, fSquare);
    return kFirst + kSecond + kThird;
}

// src: GUESS (confidence: low) [0x004e9300]
void GetCurvePoint_004e9300(Result_004e9300 kResult, int iPoints, Iterator_004e9300 kPoints, float fAt, int iFirst)
{
    float fPart = (float)(fAt - floor(fAt));
    const int iAt = ToInt_004e9300(fAt);
    Iterator_004e9300 kAt = MoveTo_004e9300(kPoints, iFirst, iAt);
    if (iAt >= iPoints - 2)
    {
        fPart = 1.0f;
        --kAt;
    }
    const Vec3_004e9300 kPoint = Sum_004e9300(kAt, fPart);
    Vec3_004e9300& kOut = *kResult;
    kOut.Set(kPoint.x, kPoint.y, kPoint.z);
}
