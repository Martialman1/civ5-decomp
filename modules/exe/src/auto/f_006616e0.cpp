// c5d-cflags: -/EHsc -/GL -/GS +/GS- +/Z7 -/arch:SSE2 +/arch:SSE
// Lays the shapes of a road along a curve: each of its points is moved onto the curve, turned with it and lifted to the
// height of the ground.
#include <float.h>
#include <malloc.h>
#include <math.h>
#include <xmmintrin.h>
#include <new>
// src: SDK
struct D3DXMATRIX_006616e0
{
    float m[4][4];
};
// src: SDK
struct D3DXVECTOR4_006616e0
{
    float x, y, z, w;
};
// src: GUESS (confidence: low)
struct Vector3_0065fbf0
{
    float x, y, z;
};
// src: GUESS (confidence: low)
struct Vec3_00635a10
{
    float m_fX;
    float m_fY;
    float m_fZ;
};
// src: GUESS (confidence: low)
struct Vec3_006616e0
{
    // src: GUESS (confidence: low)
    __forceinline Vec3_006616e0() {}
    // src: GUESS (confidence: low)
    __forceinline Vec3_006616e0(float fX, float fY, float fZ) : x(fX), z(fZ), y(fY) {}
    // src: GUESS (confidence: low)
    __forceinline Vec3_006616e0(const Vec3_006616e0& k) : y(k.y) { z = k.z; x = k.x; }
    // src: GUESS (confidence: low)
    __forceinline Vec3_006616e0& operator+=(Vec3_006616e0 o) { x += o.x; y += o.y; z += o.z; return *this; }
    // src: GUESS (confidence: low)
    __forceinline Vec3_006616e0 operator+(Vec3_006616e0 o) const { o += *this; return o; }
    // src: GUESS (confidence: low)
    __forceinline Vec3_006616e0 operator*(float f) const { Vec3_006616e0 o(*this); o.x *= f; o.y *= f; o.z *= f; return o; }
    // src: GUESS (confidence: low)
    __forceinline float Length() const { return sqrtf(x * x + y * y + z * z); }
    // src: GUESS (confidence: low)
    __forceinline void Normalize() { const float f = Length(); x *= (1.0f / f); y *= (1.0f / f); z *= (1.0f / f); }
    float x, y, z;
};
// src: GUESS (confidence: low)
struct Vec2_006416a0
{
    float m_fX;
    float m_fY;
};
// src: GUESS (confidence: low)
struct Vec2_006616e0
{
    // src: GUESS (confidence: low)
    __forceinline Vec2_006616e0() {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_006616e0(float fX, float fY) : y(fY) { x = fX; }
    // src: GUESS (confidence: low)
    __forceinline Vec2_006616e0(const Vec2_006616e0& k) : y(k.y), x(k.x) {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_006616e0& operator+=(Vec2_006616e0 o) { x += o.x; y += o.y; return *this; }
    // src: GUESS (confidence: low)
    __forceinline Vec2_006616e0 operator+(Vec2_006616e0 o) const { o += *this; return o; }
    // src: GUESS (confidence: low)
    __forceinline Vec2_006616e0 operator-() const { Vec2_006616e0 o(*this); o.x = -o.x; o.y = -o.y; return o; }
    // src: GUESS (confidence: low)
    __forceinline Vec2_006616e0 operator-(Vec2_006616e0 o) const { return *this + (-o); }
    // src: GUESS (confidence: low)
    __forceinline Vec2_006616e0 operator*(float f) const { Vec2_006616e0 o(*this); o.x *= f; o.y *= f; return o; }
    // src: GUESS (confidence: low)
    static __forceinline float DotC(Vec2_006616e0 a, Vec2_006616e0 b) { a.x *= b.x; a.y *= b.y; return a.x + a.y; }
    // src: GUESS (confidence: low)
    __forceinline float Length() const { return sqrtf(DotC(*this, *this)); }
    float x, y;
};
// src: SDK [0x0080e772]
extern "C" D3DXMATRIX_006616e0* __stdcall D3DXMatrixScaling(D3DXMATRIX_006616e0* pOut, float sx, float sy, float sz);
// src: SDK [0x0080e736]
extern "C" D3DXMATRIX_006616e0* __stdcall D3DXMatrixRotationZ(D3DXMATRIX_006616e0* pOut, float fAngle);
// src: SDK [0x0080e778]
extern "C" D3DXVECTOR4_006616e0* __stdcall D3DXVec3Transform(D3DXVECTOR4_006616e0* pOut, const Vec3_006616e0* pV,
                                                             const D3DXMATRIX_006616e0* pM);
// src: GUESS (confidence: low) [0x0065fbf0]
float GetCurveLength_0065fbf0(const Vector3_0065fbf0* pBegin, const Vector3_0065fbf0* pEnd);
// src: GUESS (confidence: low) [0x004c24b0]
void GetClosedPoint_004c24b0(Vec3_00635a10* pkResult, int iPoints, const Vec3_00635a10* pkPoints, float fTime,
                             int iDerivative);
// src: GUESS (confidence: low) [0x004c2650]
void GetClosedDirection_004c2650(Vec3_00635a10* pkResult, int iPoints, const Vec3_00635a10* pkPoints, float fTime,
                                 int iDerivative);
// src: GUESS (confidence: low)
class Ground_00637530
{
public:
    // src: GUESS (confidence: low) [0x0050d520]
    float GetHeight(const Vec2_006416a0* pkPlace);
};
// src: GUESS (confidence: low) [0x00c16574]
extern Ground_00637530* g_pkGround_00c16574;

struct TempHeapAllocator_0050cdf0;
// FireWorks container pieces (FFastVector.h), only what this needs.
// src: SDK
template <class T, bool bPODType, unsigned int AllocPool, unsigned int nSubID, class FAST_VEC_ALLOC>
class FFastVector
{
public:
    // src: SDK
    void GrowSize(unsigned int uiFit);
    // src: SDK
    __forceinline void push_back(const T& kElement)
    {
        if (m_uiCurrSize == m_uiCurrMaxSize)
            GrowSize(m_uiCurrMaxSize);
        new ((void*)&m_pData[m_uiCurrSize]) T(kElement);
        ++m_uiCurrSize;
    }
    T* m_pData;
    unsigned int m_uiCurrSize;
    unsigned int m_uiCurrMaxSize;
};
// src: GUESS (confidence: low)
struct Elem_0065f7e0
{
    // src: GUESS (confidence: low)
    __forceinline Elem_0065f7e0(const Elem_0065f7e0& k) { m_kPosition.x = k.m_kPosition.x; m_kPosition.y = k.m_kPosition.y; m_kPosition.z = k.m_kPosition.z;
        m_kNormal.x = k.m_kNormal.x; m_kNormal.y = k.m_kNormal.y; m_kNormal.z = k.m_kNormal.z; m_fU = k.m_fU; m_fV = k.m_fV; }
    Vec3_006616e0 m_kPosition;
    Vec3_006616e0 m_kNormal;
    float m_fU;
    float m_fV;
};
// src: GUESS (confidence: low)
struct Elem_0065fa80
{
    // src: GUESS (confidence: low)
    __forceinline Elem_0065fa80(unsigned int uiIndex) : m_uiIndex(uiIndex) {}
    unsigned int m_uiIndex;
};
// src: GUESS (confidence: low)
struct Shape_006616e0
{
    unsigned int m_uiFirstPoint;
    // src: GUESS (confidence: low)
    unsigned int m_uiPoints;
    unsigned int m_uiFirstIndex;
    unsigned int m_uiTriangles;
    Vec3_006616e0 m_kMin;
    Vec3_006616e0 m_kMax;
};
// src: GUESS (confidence: low)
__forceinline int ToInt_006616e0(float f) { return _mm_cvttss_si32(_mm_load_ss(&f)); }
// src: GUESS (confidence: low)
__forceinline float Min_006616e0(float fA, float fB) { _mm_store_ss(&fA, _mm_min_ss(_mm_load_ss(&fA),
        _mm_load_ss(&fB))); return fA; }
// src: GUESS (confidence: low)
__forceinline float Max_006616e0(float fA, float fB) { _mm_store_ss(&fA, _mm_max_ss(_mm_load_ss(&fA),
        _mm_load_ss(&fB))); return fA; }
// src: GUESS (confidence: low)
__forceinline float Clamp_006616e0(float f, float fLow, float fHigh) { return Max_006616e0(fLow, Min_006616e0(fHigh,
        f)); }
// Which place of the row of lengths a length belongs to, with its part between two places.
// src: GUESS (confidence: low)
__forceinline float FindTime_006616e0(const float* pfLengths, unsigned int uiLengths, float fLength)
{
    for (unsigned int ui = 0; ui < uiLengths; ++ui)
    {
        if (pfLengths[ui] > fLength)
        {
            const float fPart = 1.0f - (pfLengths[ui] - fLength) / (pfLengths[ui] - pfLengths[ui - 1]);
            --ui;
            return (float)(int)ui + Clamp_006616e0(fPart, 0.0f, 1.0f);
        }
    }
    return FLT_MAX;
}

// src: GUESS (confidence: low)
__forceinline Vec3_006616e0 GetPlace_006616e0(unsigned int uiCorners, const Vector3_0065fbf0* pkCorners,
                                              float fTime) { Vec3_006616e0 k; GetClosedPoint_004c24b0((Vec3_00635a10*)&k, uiCorners, (const Vec3_00635a10*)pkCorners, fTime, 0); return k; }
// src: GUESS (confidence: low)
__forceinline Vec3_006616e0 GetAhead_006616e0(const unsigned int& uiCorners, const Vector3_0065fbf0* pkCorners,
                                              float fTime) { Vec3_006616e0 k; GetClosedDirection_004c2650((Vec3_00635a10*)&k, uiCorners, (const Vec3_00635a10*)pkCorners, fTime, 0); return k; }
// src: GUESS (confidence: low)
__forceinline float GetPart_006616e0(int i, int iCount) { return (float)i / (float)iCount; }
// src: GUESS (confidence: low)
class Roads_00661e30
{
public:
    // src: GUESS (confidence: low) [0x006616e0]
    void BuildFlat2(const Shape_006616e0* pkFirst, const Shape_006616e0* pkShapes, const Shape_006616e0* pkLast,
                    const Vector3_0065fbf0* pkCorners, unsigned int uiCorners, float fScale);
    FFastVector<Elem_0065f7e0, true, 0x40, 0, TempHeapAllocator_0050cdf0> m_kPoints;
    int m_ai0c[6];
    FFastVector<Elem_0065fa80, true, 0x40, 0, TempHeapAllocator_0050cdf0> m_kIndices;
    char m_ac30[0xc0 - 0x30];
    Elem_0065f7e0* m_pkSourcePoints;
    int m_aic4[2];
    unsigned short* m_pusSourceIndices;
};

void Roads_00661e30::BuildFlat2(const Shape_006616e0* pkFirst, const Shape_006616e0* pkShapes,
                                const Shape_006616e0* pkLast, const Vector3_0065fbf0* pkCorners,
                                    unsigned int uiCorners, float fScale)
{
    if (uiCorners < 4)
        return;
    D3DXMATRIX_006616e0 kScale;
    D3DXMatrixScaling(&kScale, fScale, fScale, fScale);
    const float& fLength = GetCurveLength_0065fbf0(pkCorners, pkCorners + uiCorners);
    float fSize = (pkShapes->m_kMax.y - pkShapes->m_kMin.y) * fScale;
    float fFirst = pkShapes->m_kMin.y * fScale;
    int uiCount = ToInt_006616e0(fLength / fSize) < 1 ? 1 : ToInt_006616e0(fLength / fSize);
    float fPart = 1.0f / ((float)(int)uiCount);
    unsigned int uiLengths = uiCorners - 1;
    float* pfLengths = (float*)_alloca(uiLengths * sizeof(float));
    Vec2_006616e0 kLast((*(const Vec2_006616e0*)&pkCorners[0] + *(const Vec2_006616e0*)&pkCorners[1]) * 0.5f);
    pfLengths[0] = 0.0f;
    for (unsigned int ui = 2; ui < uiCorners; ++ui)
    {
        const Vec2_006616e0 kNext((*(const Vec2_006616e0*)&pkCorners[ui] + *(const Vec2_006616e0*)&pkCorners[ui - 1]) * 0.5f);
        pfLengths[ui - 1] = pfLengths[ui - 2] + (kNext - kLast).Length();
        kLast = kNext;
    }
    pfLengths[uiLengths - 1] = fLength;
    float fTo = 0.0f;
    float fMaxTime = (float)(int)(uiCorners - 2);
    for (unsigned int ui = 0; ui < uiCount; ++ui)
    {
        const Shape_006616e0* pkShape = pkShapes;
        if (ui == 0)
            pkShape = pkFirst;
        if (ui == uiCount - 1)
            pkShape = pkLast;
        const float fFrom = fTo;
        fTo = Min_006616e0(GetPart_006616e0(ui + 1, uiCount), 1.0f);
        int uiFirst = m_kPoints.m_uiCurrSize;
        for (unsigned int j = 0; j < pkShape->m_uiPoints; ++j)
        {
            m_kPoints.push_back(m_pkSourcePoints[pkShape->m_uiFirstPoint + j]);
            Vec3_006616e0& kPosition = m_kPoints.m_pData[m_kPoints.m_uiCurrSize - 1].m_kPosition;
            Vec3_006616e0& kNormal = m_kPoints.m_pData[m_kPoints.m_uiCurrSize - 1].m_kNormal;
            kPosition.x *= fScale;
            kPosition.y *= fScale;
            kPosition.z *= fScale;
            float fTime = FindTime_006616e0(pfLengths, uiCorners - 1,
                                            ((kPosition.y - fFirst) / fSize * fPart + fFrom) * fLength);
            if (fTime == FLT_MAX)
                fTime = fMaxTime;
            fTime = Clamp_006616e0(fTime, 0.0f, fMaxTime);
            const Vec3_006616e0 kPlace = GetPlace_006616e0(uiCorners, pkCorners, fTime);
            const Vec3_006616e0 kAhead = GetAhead_006616e0(uiCorners, pkCorners, fTime);
            Vec3_006616e0 kUnit(kAhead.y, -kAhead.x, 0.0f);
            kUnit.Normalize();
            const float fZ = kPosition.z + kPlace.z;
            const Vec3_006616e0 kMove = kUnit * kPosition.x;
            kPosition = kPlace + kMove;
            kPosition.z = fZ;
            D3DXMATRIX_006616e0 kTurn;
            D3DXMatrixRotationZ(&kTurn, atan2f(kUnit.y, kUnit.x));
            D3DXVECTOR4_006616e0 kResult;
            D3DXVec3Transform(&kResult, &kNormal, &kTurn);
            kNormal = Vec3_006616e0(kResult.x, kResult.y, kResult.z);
        }
        for (unsigned int j = 0; j < pkShape->m_uiTriangles * 3; ++j)
            m_kIndices.push_back(m_pusSourceIndices[pkShape->m_uiFirstIndex + j] + uiFirst);
    }
}
