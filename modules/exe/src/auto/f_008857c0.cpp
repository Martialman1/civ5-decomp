// c5d-cflags: -/GL -/arch:SSE2 +/arch:SSE +/GS-
// Picks a random value for an effect from its settings' two optional ranges: a random value in
// whichever range is valid (a coin flip when both are), mapped to a 0..1 weight, or 0.5 when
// neither is. Skipped while flag 4 is set.

// The random generator of f_004603a0.cpp.
// src: GUESS (confidence: low)
struct RandomGenerator_004603a0
{
    unsigned int m_uiSeed;  // src: GUESS (confidence: low)
    unsigned int m_uiCalls;  // src: GUESS (confidence: low)
    int m_i08;  // src: GUESS (confidence: low)
    unsigned int m_uiModulus;  // src: GUESS (confidence: low)
    double m_dScale;  // src: GUESS (confidence: low)

    // src: GUESS (confidence: low) [0x004603a0]
    unsigned int NextScaled(unsigned int uiMax);
};

// src: GUESS (confidence: low) [0x00885550]
int* GetGlobal_00ca18c0();

// c5d-review: GetGlobal_00ca18c0 is already named as returning int*; the object it returns is the
// generator, so the calls below cast it.

// As in f_008749d0.cpp.
// src: GUESS (confidence: low)
class Class_0090e9f0
{
public:
    char pad[0x98];  // src: GUESS (confidence: low)
    int m_flags;  // src: GUESS (confidence: low)

    // src: GUESS (confidence: low) [0x008749d0]
    char __thiscall HasFlag(int mask);
};

// src: GUESS (confidence: low)
struct EffectSettings_008857c0
{
    // src: GUESS (confidence: low)
    __forceinline bool LacksRangeB() const { return m_iRangeBMin == -1 || m_iRangeBMax == -1 || m_iRangeBMax - m_iRangeBMin < 0; }
    // src: GUESS (confidence: low)
    __forceinline bool LacksRangeA() const { return m_iRangeAMin == -1 || m_iRangeAMax == -1 || m_iRangeAMax - m_iRangeAMin < 0; }
    char m_pad00[0x3c];  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    int m_iRangeAMin;   // +0x3c
    // src: GUESS (confidence: low)
    int m_iRangeAMax;   // +0x40
    // src: GUESS (confidence: low)
    int m_iRangeBMin;   // +0x44
    // src: GUESS (confidence: low)
    int m_iRangeBMax;   // +0x48
};

// src: GUESS (confidence: low) [0x009d331c]
extern const float g_fHalf_00885570;
// src: GUESS (confidence: low)
class Effect_008857c0 : public Class_0090e9f0
{
public:
    // src: GUESS (confidence: low) [0x008857c0]
    void PickRandomWeight();

    char m_pad09c[0xa4 - 0x9c];  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    EffectSettings_008857c0* m_pSettings;   // +0xa4
    // src: GUESS (confidence: low)
    float m_fWeight;                        // +0xa8
};

void Effect_008857c0::PickRandomWeight()
{
    if (HasFlag(4))
        return;
    EffectSettings_008857c0* pSettings = m_pSettings;
    float fA = 0.0f;
    float fB = 0.0f;
    int iMinA = pSettings->m_iRangeAMin;
    bool bHasA = true;
    bool bHasB = true;
    if (pSettings->LacksRangeA())
        bHasA = false;
    if (pSettings->LacksRangeB())
        bHasB = false;
    if (bHasA)
    {
        const unsigned int uiRange = pSettings->m_iRangeAMax - iMinA;
        const float fRandom = (float)reinterpret_cast<RandomGenerator_004603a0*>(GetGlobal_00ca18c0())->NextScaled(uiRange);
        const float fMax = (float)-pSettings->m_iRangeAMax;
        fA = (fRandom + fMax + 100.0f) * 0.005f;
    }
    if (bHasB)
    {
        fB = (float)pSettings->m_iRangeBMax;
        fB = (fB - (float)reinterpret_cast<RandomGenerator_004603a0*>(GetGlobal_00ca18c0())->NextScaled(pSettings->m_iRangeBMax - pSettings->m_iRangeBMin) + 100.0f) * 0.005f;
    }
    if (!bHasA && !bHasB)
        m_fWeight = g_fHalf_00885570;
    else if (bHasA && (!bHasB || reinterpret_cast<RandomGenerator_004603a0*>(GetGlobal_00ca18c0())->NextScaled(2) == 0))
        m_fWeight = fA;
    else
        m_fWeight = fB;
}
