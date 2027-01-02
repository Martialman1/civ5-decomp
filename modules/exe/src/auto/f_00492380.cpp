// c5d-cflags: -/EHsc -/GL
// Adds up sixteen times a number's square and the number itself, as often as the number says.

// src: GUESS (confidence: low)
class SumCounter_00492380
{
public:
    // src: GUESS (confidence: low) [0x00492380]
    virtual void Advance(int iCount);

    int m_ai04[3];  // +0x04, src: GUESS (confidence: low)
    int m_iSum;     // +0x10, src: GUESS (confidence: low)
};

void SumCounter_00492380::Advance(int iCount)
{
    const int iSize = 16 * iCount;
    for (int i = 0; i < iCount; ++i)
    {
        int iAdd = 0;
        for (int j = 0; j < iCount; ++j)
            ++iAdd;
        iAdd += iCount * iSize;
        m_iSum += iAdd;
    }
}
