// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// c5d-review: kCopy is not used. Without it the compiler orders the sums for the two ends of the edge differently.
// Gives the three points on a hex edge where a border line can pass: in the middle and 0.355 of its length to either side.
#include <new>

// src: SDK
struct D3DXVECTOR4
{
    // src: SDK
    __forceinline D3DXVECTOR4() {}
    // src: SDK
    __forceinline D3DXVECTOR4(float fX, float fY, float fZ, float fW) : x(fX), y(fY), z(fZ), w(fW) {}
    float x;  // src: SDK
    float y;  // src: SDK
    float z;  // src: SDK
    float w;  // src: SDK
};
// src: SDK
struct D3DXMATRIX
{
    // src: SDK
    float m[4][4];
};
// src: GUESS (confidence: low)
struct Vec2_004f5140
{
    // src: GUESS (confidence: low)
    __forceinline Vec2_004f5140() {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_004f5140(float fX, float fY) : x(fX), y(fY) {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_004f5140(const Vec2_004f5140& k) : x(k.x), y(k.y) {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_004f5140 operator+(const Vec2_004f5140& k) const { return Vec2_004f5140(x + k.x, y + k.y); }
    // src: GUESS (confidence: low)
    __forceinline Vec2_004f5140 operator*(float f) const { return Vec2_004f5140(x * f, y * f); }
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Elem_004e9b00
{
    // src: GUESS (confidence: low)
    __forceinline Elem_004e9b00(const Vec2_004f5140& k) : x(k.x), y(k.y), z(0.0f) {}
    // src: GUESS (confidence: low)
    __forceinline Elem_004e9b00(const Elem_004e9b00& k) : x(k.x), y(k.y), z(k.z) {}
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};

// FireWorks container pieces (FFastVector.h), only what this needs.
// src: SDK
template <class T, bool bPODType> class BaseVector
{
public:
    // src: SDK
    T* m_pData;
    // src: SDK
    unsigned int m_uiCurrSize;
    // src: SDK
    unsigned int m_uiCurrMaxSize;
};
// src: SDK
template <class T, unsigned int L, bool bPODType, unsigned int AllocPool, unsigned int nSubID>
class FStaticVector : public BaseVector<T, bPODType>
{
public:
    // src: SDK
    __forceinline unsigned int push_back(const T& element)
    {
        m_bIsResized = false;
        if (this->m_uiCurrSize == this->m_uiCurrMaxSize)
            GrowSize(this->m_uiCurrMaxSize);
        new ((void*)&this->m_pData[this->m_uiCurrSize]) T(element);
        return this->m_uiCurrSize++;
    }
    // src: SDK [0x004e9b00]
    void GrowSize(unsigned int uiFit);
    // src: SDK
    unsigned char m_aData[L * sizeof(T)];
    // src: SDK
    bool m_bIsResized;
};
// src: GUESS (confidence: low)
typedef FStaticVector<Elem_004e9b00, 4, false, 0x3b, 0> EdgePoints_004f5140;

// src: GUESS (confidence: medium)
struct HexVector_0060a330
{
    int x;  // src: GUESS (confidence: medium)
    int y;  // src: GUESS (confidence: medium)
    int z;  // src: GUESS (confidence: medium)
};
// An edge of a hex, once for each way along it: the hex and a direction (0-5 one way, 6-11 the other way).
// src: GUESS (confidence: low)
struct Edge_0062c830
{
    HexVector_0060a330 m_kHex;  // src: GUESS (confidence: low)
    int m_iSide;                // src: GUESS (confidence: low)
};
// src: GUESS (confidence: medium) [0x00b20ac8]
extern const HexVector_0060a330 g_akHexDirections_0060a330[];
// src: GUESS (confidence: low) [0x0094ee9c]
extern const unsigned char g_aucOppositeDirection_0094ee9c[];
// The direction that comes next around the hex.
// src: GUESS (confidence: low) [0x00951ab4]
extern const unsigned char g_aucSides_0062c830[];
// src: GUESS (confidence: low) [0x00c165e0]
extern D3DXMATRIX g_kFromWorld_007ae230;
// Gives the corner of the hex that the edge starts at.
// src: GUESS (confidence: low) [0x004e9000]
void GetCellColour_004e9000(const int* piCell, D3DXVECTOR4* pColour);

// src: GUESS (confidence: low)
__forceinline void GetOppositeEdge(const Edge_0062c830& kEdge, Edge_0062c830& kResult)
{
    const HexVector_0060a330& kDirection = g_akHexDirections_0060a330[kEdge.m_iSide % 6];
    HexVector_0060a330 kHex;
    kHex.x = kEdge.m_kHex.x + kDirection.x;
    kHex.y = kEdge.m_kHex.y + kDirection.y;
    kHex.z = kEdge.m_kHex.z + kDirection.z;
    kResult.m_kHex = kHex;
    kResult.m_iSide = g_aucOppositeDirection_0094ee9c[kEdge.m_iSide];
}
// src: GUESS (confidence: low)
__forceinline Vec2_004f5140 ToMap(const D3DXVECTOR4& k)
{
    return Vec2_004f5140(k.x * g_kFromWorld_007ae230.m[0][0] + k.z * g_kFromWorld_007ae230.m[2][0] + k.y * g_kFromWorld_007ae230.m[1][0]
                             + g_kFromWorld_007ae230.m[3][0],
                         k.x * g_kFromWorld_007ae230.m[0][1] + k.z * g_kFromWorld_007ae230.m[2][1] + k.y * g_kFromWorld_007ae230.m[1][1]
                             + g_kFromWorld_007ae230.m[3][1]);
}

// src: GUESS (confidence: low)
__forceinline Vec2_004f5140 Mix(const Vec2_004f5140& kA, const Vec2_004f5140& kB, float f)
{
    return kA * (0.5f + f) + kB * (0.5f - f);
}
// src: GUESS (confidence: low)
class Ribbon_004f5140
{
public:
    // src: GUESS (confidence: low) [0x004f5140]
    void GetEdgePoints(Edge_0062c830 kEdge, EdgePoints_004f5140* pkPoints);
};

void Ribbon_004f5140::GetEdgePoints(Edge_0062c830 kEdge, EdgePoints_004f5140* pkPoints)
{
    if (kEdge.m_iSide % 12 >= 6)
        GetOppositeEdge(kEdge, kEdge);
    D3DXVECTOR4 kFirst(0.0f, 0.0f, 0.0f, 1.0f);
    D3DXVECTOR4 kSecond(0.0f, 0.0f, 0.0f, 1.0f);
    GetCellColour_004e9000((const int*)&kEdge, &kFirst);
    kEdge.m_iSide = g_aucSides_0062c830[kEdge.m_iSide];
    GetCellColour_004e9000((const int*)&kEdge, &kSecond);
    Vec2_004f5140 kA = ToMap(kFirst);
    Vec2_004f5140 kB = ToMap(kSecond);
    const Vec2_004f5140 kCopy(kA);
    pkPoints->push_back(Elem_004e9b00(Mix(kA, kB, 0.355f)));
    pkPoints->push_back(Elem_004e9b00(Mix(kA, kB, 0.0f)));
    pkPoints->push_back(Elem_004e9b00(Mix(kA, kB, -0.355f)));
}
