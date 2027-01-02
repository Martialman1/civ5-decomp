// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Forgets the records of the view and what each place on the map shows.

// src: GUESS (confidence: low)
class RecordArray_006350c0
{
public:
    // src: GUESS (confidence: low) [0x006350c0]
    void Clear();
    // src: GUESS (confidence: low)
    int m_ai00[3];
};
// src: GUESS (confidence: low)
struct Records_006352a0
{
    // src: GUESS (confidence: low)
    __forceinline void clear()
    {
        m_uiFirstEmpty = 0xfffffff;
        m_kRecords.Clear();
        m_uiSize = 0;
    }
    // src: GUESS (confidence: low)
    unsigned int m_uiFirstEmpty;
    // src: GUESS (confidence: low)
    unsigned int m_uiSize;
    // src: GUESS (confidence: low)
    RecordArray_006350c0 m_kRecords;
};
// src: GUESS (confidence: low)
struct Index_006352a0
{
    // src: GUESS (confidence: low)
    Index_006352a0() : m_us(-1) {}
    short m_us;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Place_006352a0
{
    // src: GUESS (confidence: low)
    __forceinline Place_006352a0& operator=(const Place_006352a0& k)
    {
        for (int i = 0; i < 12; ++i)
            m_akIndices[i] = k.m_akIndices[i];
        return *this;
    }
    Index_006352a0 m_akIndices[12];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class View_006353a0
{
public:
    // src: GUESS (confidence: low) [0x006352a0]
    void Update();
    // src: GUESS (confidence: low)
    Records_006352a0 m_kRecords;
    // src: GUESS (confidence: low)
    int m_ai14[37];
    // src: GUESS (confidence: low)
    int m_iWidth;
    // src: GUESS (confidence: low)
    int m_iHeight;
    // src: GUESS (confidence: low)
    Place_006352a0 m_aakPlaces[200][200];
};

// src: GUESS (confidence: low) [0x006352a0]
void View_006353a0::Update()
{
    m_kRecords.clear();
    const Place_006352a0 kNone;
    const int iHeight = m_iHeight;
    const int iWidth = m_iWidth;
    for (int iX = 0; iX < iWidth; ++iX)
        for (int iY = 0; iY < iHeight; ++iY)
            m_aakPlaces[iY][iX] = kNone;
}
