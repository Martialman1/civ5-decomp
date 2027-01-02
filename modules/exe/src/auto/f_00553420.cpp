// c5d-cflags: -/EHsc -/GL +/GS- -/arch:SSE2 +/arch:SSE
// c5d-review: __declspec(noinline) on the static function, because the original calls it; the exported one stands in for its caller.
// The angle at one corner of a triangle, as a part of a half turn. The exported function stands in for the caller at 0x00553570.
#include <math.h>

// src: GUESS (confidence: low)
struct Vec3_00553420
{
    // src: GUESS (confidence: low)
    Vec3_00553420() {}
    // src: GUESS (confidence: low)
    Vec3_00553420(const Vec3_00553420& k) : x(k.x), y(k.y), z(k.z) {}
    // src: GUESS (confidence: low)
    Vec3_00553420(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    // src: GUESS (confidence: low)
    __forceinline void Negate()
    {
        x = -x;
        y = -y;
        z = -z;
    }
    // src: GUESS (confidence: low)
    __forceinline Vec3_00553420 operator+(Vec3_00553420 k) const { return Vec3_00553420(x + k.x, y + k.y, z + k.z); }
    // src: GUESS (confidence: low)
    __forceinline Vec3_00553420 operator-(const Vec3_00553420& k) const
    {
        Vec3_00553420 kNegative(k);
        kNegative.Negate();
        return *this + kNegative;
    }
    // src: GUESS (confidence: low)
    __forceinline float Length() const { return sqrtf(x * x + y * y + z * z); }
    // src: GUESS (confidence: low)
    __forceinline Vec3_00553420& operator/=(float f)
    {
        const float fScale = 1.0f / f;
        x *= fScale;
        y *= fScale;
        z *= fScale;
        return *this;
    }

    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
__forceinline float Dot_00553420(const Vec3_00553420& kA, const Vec3_00553420& kB)
{
    return kA.x * kB.x + kA.y * kB.y + kA.z * kB.z;
}
// src: GUESS (confidence: low)
__forceinline Vec3_00553420 Normalized_00553420(const Vec3_00553420& k)
{
    const float fScale = 1.0f / k.Length();
    return Vec3_00553420(k.x * fScale, k.y * fScale, k.z * fScale);
}

// src: GUESS (confidence: low) [0x00553420]
static __declspec(noinline) float GetAngle_00553420(const Vec3_00553420& kCorner, const Vec3_00553420& kB,
                                                    const Vec3_00553420& kA)
{
    Vec3_00553420 kToA = kA - kCorner;
    Vec3_00553420 kSideA(kToA);
    kSideA /= kToA.Length();
    Vec3_00553420 kSideB = Normalized_00553420(kB - kCorner);
    return fabsf(acosf(Dot_00553420(kSideA, kSideB))) * 0.3183099f;
}

// src: GUESS (confidence: low)
__declspec(dllexport) float CallGetAngle_00553420(const Vec3_00553420* akPoints)
{
    return GetAngle_00553420(akPoints[1], akPoints[2], akPoints[0]);
}
