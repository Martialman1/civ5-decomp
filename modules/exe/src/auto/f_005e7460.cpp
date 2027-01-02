// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Makes one wave along a piece of the coast: gives it a random time, picture and width, then a strip of nine pairs of points
// along the curve, with the six point numbers of each of the eight pieces between them.

// src: SDK
struct D3DXFLOAT16;
// src: SDK [0x0080e78a]
extern "C" D3DXFLOAT16* __stdcall D3DXFloat32To16Array(D3DXFLOAT16* pOut, const float* pIn, unsigned int n);
// src: SDK
struct D3DXFLOAT16
{
    // src: SDK
    __forceinline D3DXFLOAT16() {}
    // src: SDK
    __forceinline D3DXFLOAT16(float f) { D3DXFloat32To16Array(this, &f, 1); }

    unsigned short value;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Vector3_0065fbf0
{
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Vec2_005e72b0
{
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x0065fbf0]
float GetCurveLength_0065fbf0(const Vector3_0065fbf0* pBegin, const Vector3_0065fbf0* pEnd);
// src: GUESS (confidence: low)
struct Curve_005e72b0
{
    const Vector3_0065fbf0* m_pkPoints;  // src: GUESS (confidence: low)
    int m_iPoints;                       // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline const Vector3_0065fbf0* Begin() const { return m_pkPoints; }
    // src: GUESS (confidence: low)
    __forceinline const Vector3_0065fbf0* End() const { return m_pkPoints + m_iPoints; }
};
// src: GUESS (confidence: low) [0x005e72b0]
void GetCurvePlace_005e72b0(const Curve_005e72b0* pkCurve, float fPart, Vec2_005e72b0* pkPlace,
                            Vec2_005e72b0* pkAcross);

// A linear congruential generator (the MSVC rand() constants).
// src: GUESS (confidence: low)
class Random_005e7460
{
public:
    // src: GUESS (confidence: low)
    __forceinline void Step()
    {
        ++m_uiCalls;
        m_uiSeed = m_uiSeed * 214013 + 2531011;
        if (m_uiModulus > 0)
            m_uiSeed %= m_uiModulus;
    }
    // src: GUESS (confidence: low)
    __forceinline unsigned int Next()
    {
        Step();
        return m_uiSeed;
    }
    // src: GUESS (confidence: low)
    __forceinline float GetFraction()
    {
        Step();
        return (float)((double)m_uiSeed * m_dScale);
    }
    // src: GUESS (confidence: low)
    __forceinline float Range(float fMin, float fMax) { return GetFraction() * (fMax - fMin) + fMin; }

private:
    unsigned int m_uiSeed;     // +0x00, src: GUESS (confidence: low)
    unsigned int m_uiCalls;    // +0x04, src: GUESS (confidence: low)
    int m_i08;                 // src: GUESS (confidence: low)
    unsigned int m_uiModulus;  // +0x0c, src: GUESS (confidence: low)
    double m_dScale;           // +0x10, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Grid_005e5900
{
    // src: GUESS (confidence: low) [0x005e5900]
    void GetCellUV(unsigned int uiCell, float* pfU, float* pfV) const;
};
// One wave: the corner of its picture and its time.
// src: GUESS (confidence: low)
struct Wave_005e7460
{
    float m_fU;     // src: GUESS (confidence: low)
    float m_fV;     // src: GUESS (confidence: low)
    float m_fTime;  // src: GUESS (confidence: low)
    int m_i0c;      // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct WavePoint_005e7460
{
    D3DXFLOAT16 x;            // src: GUESS (confidence: low)
    D3DXFLOAT16 y;            // src: GUESS (confidence: low)
    unsigned char m_ucNX;     // +0x04, src: GUESS (confidence: low)
    unsigned char m_ucNY;     // +0x05, src: GUESS (confidence: low)
    unsigned char m_ucSide;   // +0x06, src: GUESS (confidence: low)
    unsigned char m_ucPart;   // +0x07, src: GUESS (confidence: low)
    unsigned char m_ucWave;   // +0x08, src: GUESS (confidence: low)
    unsigned char m_auc09[3]; // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Waves_005e7850
{
public:
    // src: GUESS (confidence: low) [0x005e7460]
    unsigned int AddWave(unsigned int uiWave, const Curve_005e72b0* pkCurve, float fPart, Random_005e7460* pkRandom,
                         WavePoint_005e7460* pkPoints, unsigned short* pusIndices, unsigned int uiFirst);

private:
    int m_ai00[4];             // src: GUESS (confidence: low)
    unsigned int m_uiCells;    // +0x10, src: GUESS (confidence: low)
    float m_fMinWidth;         // +0x14, src: GUESS (confidence: low)
    float m_fMaxWidth;         // +0x18, src: GUESS (confidence: low)
    int m_ai1c[2];             // src: GUESS (confidence: low)
    float m_fLast;             // +0x24, src: GUESS (confidence: low)
    int m_ai28[9];             // src: GUESS (confidence: low)
    float m_fWidth;            // +0x4c, src: GUESS (confidence: low)
    int m_ai50[3];             // src: GUESS (confidence: low)
    Wave_005e7460* m_pkWaves;  // +0x5c, src: GUESS (confidence: low)
    unsigned int m_uiWaves;    // +0x60, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline unsigned char PackSigned_005e7460(float f) { return (unsigned char)((f + 1.0f) * 127.5f); }

unsigned int Waves_005e7850::AddWave(unsigned int uiWave, const Curve_005e72b0* pkCurve, float fPart,
                                     Random_005e7460* pkRandom,
                                     WavePoint_005e7460* pkPoints, unsigned short* pusIndices, unsigned int uiFirst)
{
    const float fRange = pkRandom->Range(m_fMinWidth, m_fMaxWidth);
    float fWidth = GetCurveLength_0065fbf0(pkCurve->Begin(), pkCurve->End());
    fWidth *= fRange;
    fWidth *= m_fWidth;
    fWidth *= 0.4f;
    m_pkWaves[uiWave].m_fTime = pkRandom->Range(0.0f, m_fLast);
    ((Grid_005e5900*)this)->GetCellUV(pkRandom->Next() % m_uiCells, &m_pkWaves[uiWave].m_fU, &m_pkWaves[uiWave].m_fV);
    const unsigned char ucWave = (unsigned char)(uiWave % 248);
    fPart = 0.0f;  // the time that was handed in is not used
    for (int i = 0; i < 9; ++i)
    {
        Vec2_005e72b0 kPlace;
        Vec2_005e72b0 kAcross;
        GetCurvePlace_005e72b0(pkCurve, fPart, &kPlace, &kAcross);
        const unsigned char aucN[2] = { PackSigned_005e7460(kAcross.x), PackSigned_005e7460(kAcross.y) };
        const float fAcrossX = kAcross.x * fWidth;
        pkPoints[0].x = D3DXFLOAT16(kPlace.x + fAcrossX * 1.2f);
        const float fAcrossY = kAcross.y * fWidth;
        pkPoints[0].y = D3DXFLOAT16(kPlace.y + fAcrossY * 1.2f);
        const unsigned char ucPart = (unsigned char)(fPart * 255.0f);
        pkPoints[0].m_ucSide = 0;
        pkPoints[0].m_ucPart = ucPart;
        pkPoints[0].m_ucNX = aucN[0];
        pkPoints[0].m_ucNY = aucN[1];
        pkPoints[0].m_ucWave = ucWave;
        pkPoints[1].x = D3DXFLOAT16(kPlace.x - fAcrossX * 0.1f);
        pkPoints[1].y = D3DXFLOAT16(kPlace.y - fAcrossY * 0.1f);
        pkPoints[1].m_ucSide = 255;
        pkPoints[1].m_ucPart = ucPart;
        pkPoints[1].m_ucNX = aucN[0];
        pkPoints[1].m_ucNY = aucN[1];
        pkPoints[1].m_ucWave = ucWave;
        pkPoints += 2;
        fPart += 0.125f;
    }
    for (unsigned int i = 0; i < 8; ++i)
    {
        pusIndices[0] = (unsigned short)(uiFirst + i * 2);
        pusIndices[1] = (unsigned short)(uiFirst + i * 2 + 2);
        pusIndices[2] = (unsigned short)(uiFirst + i * 2 + 1);
        pusIndices[3] = (unsigned short)(uiFirst + i * 2 + 2);
        pusIndices[4] = (unsigned short)(uiFirst + i * 2 + 3);
        pusIndices[5] = (unsigned short)(uiFirst + i * 2 + 1);
        pusIndices += 6;
    }
    return 8;
}
