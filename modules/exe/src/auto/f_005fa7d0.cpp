// c5d-cflags: -/GL -/arch:SSE2 +/arch:SSE
// The small, noise-driven displacement of a map point: two layers of simplex noise give an angle,
// and the result is a vector of fixed length in that direction.
#include <math.h>

// src: GUESS (confidence: low)
struct Vec2_006122e0
{
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)

    __forceinline Vec2_006122e0() {}
    __forceinline Vec2_006122e0(const Vec2_006122e0& k) : x(k.x), y(k.y) {}
    __forceinline Vec2_006122e0(float fX, float fY) : x(fX), y(fY) {}
};

// src: GUESS (confidence: low)
__forceinline Vec2_006122e0 operator*(const Vec2_006122e0& a, float f) { return Vec2_006122e0(a.x * f, a.y * f); }
// src: GUESS (confidence: low)
__forceinline Vec2_006122e0 operator+(const Vec2_006122e0& a, const Vec2_006122e0& b) { return Vec2_006122e0(a.x + b.x, a.y + b.y); }

// src: GUESS (confidence: low)
struct Cell_006122e0
{
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)

    __forceinline Cell_006122e0(float fX, float fY) : x(fX), y(fY) {}
};

// src: GUESS (confidence: low) [0x8593c0]
float SimplexNoise_008593c0(const float* pfPoint);

// src: GUESS (confidence: low)
struct Map_006122e0
{
    char m_acHead[0x4068];  // src: GUESS (confidence: low)
    float m_fAngle;         // src: GUESS (confidence: low)
    Vec2_006122e0 m_kAt;    // src: GUESS (confidence: low)

    // src: GUESS (confidence: low) [0x5fa7d0]
    Cell_006122e0 GetCell(Vec2_006122e0 kPoint);
};

Cell_006122e0 Map_006122e0::GetCell(Vec2_006122e0 kPoint)
{
    const Vec2_006122e0 kCoarse = Vec2_006122e0(kPoint) * 0.0066666668f + Vec2_006122e0(m_kAt);
    Vec2_006122e0 kFine(Vec2_006122e0(m_kAt).x + Vec2_006122e0(kPoint).x * 0.025f,
                        Vec2_006122e0(m_kAt).y + Vec2_006122e0(kPoint).y * 0.025f);
    float fAngle = 0.0f;
    fAngle += SimplexNoise_008593c0(&kCoarse.x) * 0.39269909f;
    fAngle += SimplexNoise_008593c0(&kFine.x) * 0.19634954f;
    fAngle += m_fAngle;
    return Cell_006122e0(cosf(fAngle) * 64.0f, sinf(fAngle) * 64.0f);
}
