// Four small functions: room for the parts of a pool, a flag, and the sizes of two kinds of objects.

// The size of a pool's part.
// src: GUESS (confidence: low)
struct Size_00409590
{
    int m_ai00[64]; // src: GUESS (confidence: low)
    int m_iCount;   // src: GUESS (confidence: low)
    int m_iSize;    // src: GUESS (confidence: low)
};

// Hands out parts of that size.
// src: GUESS (confidence: low)
struct Pool_00409590
{
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual void* Allocate(int iBytes);  // src: GUESS (confidence: low)

    // src: GUESS (confidence: low) [0x00409590]
    void* AllocatePart();

    Size_00409590* m_pkSize; // src: GUESS (confidence: low)
};

void* Pool_00409590::AllocatePart()
{
    int iBytes = m_pkSize->m_iSize * m_pkSize->m_iCount + 8;
    return Allocate(iBytes);
}

// Something with a flag that the caller sets, whatever it passes.
// src: GUESS (confidence: low)
struct Flag_004141f0
{
    // src: GUESS (confidence: low) [0x004141f0]
    void Mark(int);

    int m_ai00[19]; // src: GUESS (confidence: low)
    bool m_bMarked; // src: GUESS (confidence: low)
};

void Flag_004141f0::Mark(int)
{
    m_bMarked = true;
}

// Sizes of two kinds of objects.
// src: GUESS (confidence: low) [0x0041a8e0]
int GetObjectSize_0041a8e0()
{
    return 0x268;
}

// src: GUESS (confidence: low) [0x0041ab50]
int GetObjectSize_0041ab50()
{
    return 0x2618;
}
