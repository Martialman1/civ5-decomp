// Tells which of two triangles on the screen lies above the other. If a corner of one lies inside the other, the depths at that
// place are compared, else those where two of their sides cross. Corners and sides that both share don't count as overlapping.

// src: GUESS (confidence: low)
struct Vec3_00590c90
{
    // src: GUESS (confidence: low)
    __forceinline bool operator==(const Vec3_00590c90& k) const { return x == k.x && y == k.y && z == k.z; }

    float x, y, z;
};
// src: GUESS (confidence: low)
struct Plane_00590c90
{
    // The depth of the plane at a place on the screen.
    // src: GUESS (confidence: low)
    __forceinline float GetDepth(const Vec3_00590c90& k) const { return (k.x * a + k.y * b + d) * (-1.0f / c); }
    // The same with the products the other way round.
    // src: GUESS (confidence: low)
    __forceinline float GetDepthAt(const Vec3_00590c90& k) const { return (a * k.x + b * k.y + d) * (-1.0f / c); }

    float a, b, c, d;
};
// How far a place lies on the inner side of a line on the screen (x and y are the line's normal, z its distance).
// src: GUESS (confidence: low)
__forceinline float GetDistance_00590c90(float fX, float fY, const Vec3_00590c90& kSide) { return fX * kSide.x + fY * kSide.y + kSide.z; }
// src: GUESS (confidence: low)
struct Part_00594f50
{
    // For each side, whether a corner lies inside of it; a bit is always set for a side that has the shared corner.
    // src: GUESS (confidence: low)
    __forceinline unsigned int GetInside(const Vec3_00590c90& k) const
    {
        const float f0 = GetDistance_00590c90(k.x, k.y, m_akSides[0]);
        const float f1 = GetDistance_00590c90(k.x, k.y, m_akSides[1]);
        const float f2 = GetDistance_00590c90(k.x, k.y, m_akSides[2]);
        unsigned int uiInside = f0 > 0.0f ? 1 : 0;
        uiInside |= f1 > 0.0f ? 2 : 0;
        uiInside |= f2 > 0.0f ? 4 : 0;
        return uiInside;
    }

    const Vec3_00590c90* m_apkPoints[3];  // src: GUESS (confidence: low)
    char m_ac0c[0x18];
    Plane_00590c90 m_kPlane;              // +0x24, src: GUESS (confidence: low)
    Vec3_00590c90 m_akSides[3];           // +0x34, src: GUESS (confidence: low)
    char m_ac58[0x18];
};

// The corners of each side, one bit for each.
// src: GUESS (confidence: low) [0x0095f3f4]
extern const unsigned int g_auiSideCorners_0095f3f4[4];
// The sides at each corner, one bit for each; the last is for a corner that isn't shared.
// src: GUESS (confidence: low) [0x0095f404]
extern const unsigned int g_auiCornerSides_0095f404[4];

// Where on the way from one place to another a line is crossed (0 at the start, 1 at the end).
// src: GUESS (confidence: low)
__forceinline float GetCrossing_00590c90(const Vec3_00590c90& kFrom, const Vec3_00590c90& kTo, float fX, float fY,
                                         float fZ)
{
    const float& fPart = -((kFrom.x * fX + kFrom.y * fY + fZ) / ((kTo.x - kFrom.x) * fX + (kTo.y - kFrom.y) * fY));
    return fPart;
}
// The depth at which the way from kFrom to kTo crosses the line through kA and kB.
// src: GUESS (confidence: low)
__forceinline float GetFirstDepth_00590c90(const Vec3_00590c90& kFrom, const Vec3_00590c90& kTo,
                                           const Vec3_00590c90& kA, const Vec3_00590c90& kB)
{
    const float fX = kB.y - kA.y;
    const float fY = kA.x - kB.x;
    const float fZ = -(fX * kA.x + fY * kA.y);
    const float fPart = GetCrossing_00590c90(kFrom, kTo, fX, fY, fZ);
    return (kTo.z - kFrom.z) * fPart + kFrom.z;
}
// The same, written out in one.
// src: GUESS (confidence: low)
__forceinline float GetSecondDepth_00590c90(const Vec3_00590c90& kFrom, const Vec3_00590c90& kTo,
                                            const Vec3_00590c90& kA, const Vec3_00590c90& kB)
{
    const float fX = kB.y - kA.y;
    const float fY = kA.x - kB.x;
    const float fZ = -(fX * kA.x + fY * kA.y);
    const float fPart = -((kFrom.x * fX + kFrom.y * fY + fZ) / ((kTo.x - kFrom.x) * fX + (kTo.y - kFrom.y) * fY));
    return (kTo.z - kFrom.z) * fPart + kFrom.z;
}
// src: GUESS (confidence: low) [0x00590c90]
int Compare_00590c90(const Part_00594f50* pkFirst, const Part_00594f50* pkSecond)
{
    unsigned int auiSameA[3] = { 3, 3, 3 };
    unsigned int auiSameB[3] = { 3, 3, 3 };
    unsigned int auiInA[3] = { 0, 0, 0 };
    for (unsigned int ui = 0; ui < 3; ++ui)
    {
        const Vec3_00590c90& kPoint = *pkFirst->m_apkPoints[ui];
        for (unsigned int uiOther = 0; uiOther < 3; ++uiOther)
        {
            if (kPoint == *pkSecond->m_apkPoints[uiOther])
            {
                auiSameA[ui] = uiOther;
                auiSameB[uiOther] = ui;
                break;
            }
        }
        auiInA[ui] = g_auiCornerSides_0095f404[auiSameA[ui]];
        auiInA[ui] |= pkSecond->GetInside(kPoint);
        if (auiInA[ui] == 0)
        {
            if (kPoint.z > pkSecond->m_kPlane.GetDepth(kPoint))
                return -1;
            return 1;
        }
    }
    if (auiInA[0] & auiInA[1] & auiInA[2])
        return 0;
    unsigned int auiInB[3] = { 0, 0, 0 };
    for (unsigned int ui = 0; ui < 3; ++ui)
    {
        const Vec3_00590c90& kPoint = *pkSecond->m_apkPoints[ui];
        auiInB[ui] = g_auiCornerSides_0095f404[auiSameB[ui]];
        auiInB[ui] |= pkFirst->GetInside(kPoint);
        if (auiInB[ui] == 0)
        {
            if (kPoint.z > pkFirst->m_kPlane.GetDepthAt(kPoint))
                return 1;
            return -1;
        }
    }
    if (auiInB[0] & auiInB[1] & auiInB[2])
        return 0;
    const unsigned int auiCutA[3] = { auiInA[0] ^ auiInA[1], auiInA[1] ^ auiInA[2], auiInA[2] ^ auiInA[0] };
    const unsigned int auiCutB[3] = { auiInB[0] ^ auiInB[1], auiInB[1] ^ auiInB[2], auiInB[2] ^ auiInB[0] };
    for (int i = 0; i < 3; ++i)
    {
        for (unsigned int ui = 0; ui < 3; ++ui)
        {
            if ((auiCutA[i] & (1 << ui)) && (auiCutB[ui] & (1 << i)))
            {
                if ((g_auiSideCorners_0095f3f4[ui] & ((1 << auiSameA[i]) | (1 << auiSameA[(i + 1) % 3]))) == 0)
                {
                    const Vec3_00590c90& kFromA = *pkFirst->m_apkPoints[i];
                    const Vec3_00590c90& kToA = *pkFirst->m_apkPoints[(i + 1) % 3];
                    const Vec3_00590c90& kFromB = *pkSecond->m_apkPoints[ui];
                    const Vec3_00590c90& kToB = *pkSecond->m_apkPoints[(ui + 1) % 3];
                    const float fDepthA = GetFirstDepth_00590c90(kFromA, kToA, kFromB, kToB);
                    const float fDepthB = GetSecondDepth_00590c90(kFromB, kToB, kFromA, kToA);
                    return fDepthA < fDepthB ? 1 : -1;
                }
            }
        }
    }
    return 0;
}
