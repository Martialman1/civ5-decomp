// c5d-cflags: -/EHsc
// Start-up code of a static object: 512 records whose list at the end starts out empty.

// src: GUESS (confidence: low)
struct Record_00935d70
{
    // src: GUESS (confidence: low)
    __forceinline Record_00935d70()
    {
        m_i500 = 0;
        m_i504 = 0;
        m_i510 = 0;
        m_i508 = 0;
        m_i50c = 0;
    }

    char m_ac000[0x500];  // src: GUESS (confidence: low)
    int m_i500;           // src: GUESS (confidence: low)
    int m_i504;           // src: GUESS (confidence: low)
    int m_i508;           // src: GUESS (confidence: low)
    int m_i50c;           // src: GUESS (confidence: low)
    int m_i510;           // src: GUESS (confidence: low)
    char m_ac514[0xc];    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x05baf480]
Record_00935d70 g_akRecords_05baf480[512];
