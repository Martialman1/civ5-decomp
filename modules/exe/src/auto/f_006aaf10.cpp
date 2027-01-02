// c5d-cflags: -/EHsc -/GL +/GS- -/arch:SSE2 +/arch:SSE
// Works out the four corners of a line that's drawn on the screen: a strip along the line, as wide as it asks for, which
// reaches over both its ends.
#include <math.h>

// src: GUESS (confidence: low)
struct Vec2_006aaf10
{
    // src: GUESS (confidence: low)
    __forceinline Vec2_006aaf10() {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_006aaf10(const Vec2_006aaf10& k) : x(k.x) { y = k.y; }
    // src: GUESS (confidence: low)
    __forceinline Vec2_006aaf10(float fX, float fY) : x(fX), y(fY) {}
    // src: GUESS (confidence: low)
    __forceinline Vec2_006aaf10 operator-() const { return Vec2_006aaf10(-x, -y); }
    // src: GUESS (confidence: low)
    __forceinline Vec2_006aaf10& operator+=(const Vec2_006aaf10& k) { x += k.x; y += k.y; return *this; }
    // src: GUESS (confidence: low)
    __forceinline Vec2_006aaf10& operator*=(const float& f) { x *= f; y *= f; return *this; }
    // src: GUESS (confidence: low)
    __forceinline Vec2_006aaf10 operator+(const Vec2_006aaf10& k) const { return Vec2_006aaf10(x + k.x, y + k.y); }
    // src: GUESS (confidence: low)
    __forceinline Vec2_006aaf10 operator-(const Vec2_006aaf10& k) const { Vec2_006aaf10 n = -k; n += *this; return n; }
    // src: GUESS (confidence: low)
    __forceinline Vec2_006aaf10 operator*(float f) const { return Vec2_006aaf10(x * f, y * f); }
    // src: GUESS (confidence: low)
    __forceinline Vec2_006aaf10 operator*(const Vec2_006aaf10& k) const { return Vec2_006aaf10(x * k.x, y * k.y); }
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Vec3_006aaf10
{
    // src: GUESS (confidence: low)
    __forceinline Vec3_006aaf10() {}
    // src: GUESS (confidence: low)
    __forceinline Vec3_006aaf10(float fX, float fY, float fZ) : z(fZ), x(fX), y(fY) {}
    // src: GUESS (confidence: low)
    __forceinline Vec3_006aaf10(Vec2_006aaf10 k, float fZ) : x(k.x), y(k.y) { z = fZ; }
    // src: GUESS (confidence: low)
    __forceinline float GetLength() const { return sqrtf(x * x + y * y + z * z); }
    // src: GUESS (confidence: low)
    __forceinline Vec3_006aaf10& operator/=(float f) { x /= f; y /= f; z /= f; return *this; }
    // src: GUESS (confidence: low)
    __forceinline void Normalize() { *this /= GetLength(); }
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline Vec3_006aaf10 Cross_006aaf10(const Vec3_006aaf10& a, const Vec3_006aaf10& b)
{
    return Vec3_006aaf10(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
// src: GUESS (confidence: low)
struct Vertex_006aaf10
{
    Vec3_006aaf10 m_kPos;  // src: GUESS (confidence: low)
    Vec2_006aaf10 m_kTex;  // src: GUESS (confidence: low)
    int m_i14;  // src: GUESS (confidence: low)
    int m_i18;  // src: GUESS (confidence: low)
    int m_iColor;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Renderer_005b2620
{
public:
    // src: GUESS (confidence: low) [0x00821ba0]
    void* LockVertexBuffer(int iBuffer, int iContext);
};
// src: GUESS (confidence: low)
class Textures_0044d0f0
{
public:
    // src: GUESS (confidence: low) [0x00824dc0]
    void UnlockVertexBuffer(int iBuffer, int iContext, int iUnused);
};
// src: GUESS (confidence: low) [0x02ea1430]
extern Textures_0044d0f0* g_pkTextures_0044d0f0;
// src: GUESS (confidence: low)
class UIManager_004d3970
{
public:
    char m_ac000[0x6e8];  // src: GUESS (confidence: low)
    int m_iContext;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x02c5941c]
extern UIManager_004d3970* g_pUI_004d3970;

// src: GUESS (confidence: low)
__forceinline void SetTex_006aaf10(Vec2_006aaf10* pkTex, float u, const float& v)
{
    pkTex->x = u;
    pkTex->y = v;
}
// src: GUESS (confidence: low)
__forceinline void SetColor_006aaf10(Vertex_006aaf10* pkVertices, int iColor)
{
    for (int i = 0; i < 4; ++i)
        pkVertices[i].m_iColor = iColor;
}
// src: GUESS (confidence: low)
class LineControl
{
public:
    // src: GUESS (confidence: low) [0x006aaf10]
    void UpdateLine_006aaf10();

    char m_ac000[0x30];  // src: GUESS (confidence: low)
    Vec2_006aaf10 m_kSize;   // src: GUESS (confidence: low), +0x30
    char m_ac038[0x84 - 0x38];  // src: GUESS (confidence: low)
    Vec2_006aaf10 m_kStart;  // src: GUESS (confidence: low), +0x84
    Vec2_006aaf10 m_kEnd;    // src: GUESS (confidence: low), +0x8c
    char m_ac094[0x10c - 0x94];  // src: GUESS (confidence: low)
    float m_fWidth;          // src: GUESS (confidence: low), +0x10c
    int m_i110;  // src: GUESS (confidence: low)
    int m_iVertexBuffer;     // src: GUESS (confidence: low), +0x114
};

// src: GUESS (confidence: low) [0x006aaf10]
void LineControl::UpdateLine_006aaf10()
{
    m_kSize = m_kEnd - m_kStart;
    m_kSize.x = fabsf(m_kSize.x);
    m_kSize.y = fabsf(m_kSize.y);
    Vertex_006aaf10* pkVertices =
        (Vertex_006aaf10*)((Renderer_005b2620*)g_pkTextures_0044d0f0)->LockVertexBuffer(m_iVertexBuffer,
                g_pUI_004d3970->m_iContext);
    SetTex_006aaf10(&pkVertices[0].m_kTex, 1.0f, 1.0f);
    SetTex_006aaf10(&pkVertices[1].m_kTex, 0.0f, 1.0f);
    SetTex_006aaf10(&pkVertices[2].m_kTex, 1.0f, 0.0f);
    SetTex_006aaf10(&pkVertices[3].m_kTex, 0.0f, 0.0f);
    SetColor_006aaf10(pkVertices, -1);
    const Vec2_006aaf10 kStart = m_kStart;
    Vec2_006aaf10 kDir = m_kEnd - kStart;
    const Vec2_006aaf10 kSquares = kDir * kDir;
    const float& fLength = sqrtf(kSquares.x + kSquares.y);
    kDir *= 1.0f / fLength;
    Vec3_006aaf10 kCross = Cross_006aaf10(Vec3_006aaf10(kDir, 0.0f), Vec3_006aaf10(0.0f, 0.0f, 1.0f));
    kCross.Normalize();
    const Vec2_006aaf10 kSide(kCross.x, kCross.y);
    pkVertices[0].m_kPos = Vec3_006aaf10((kDir - kSide) * m_fWidth + m_kEnd, 0.0f);
    pkVertices[1].m_kPos = Vec3_006aaf10((-kDir - kSide) * m_fWidth + m_kStart, 0.0f);
    pkVertices[2].m_kPos = Vec3_006aaf10((kSide + kDir) * m_fWidth + m_kEnd, 0.0f);
    pkVertices[3].m_kPos = Vec3_006aaf10((kSide - kDir) * m_fWidth + m_kStart, 0.0f);
    g_pkTextures_0044d0f0->UnlockVertexBuffer(m_iVertexBuffer, g_pUI_004d3970->m_iContext, 0);
}
