// c5d-cflags: -/EHsc -/GL
// Destructor of a screen panel with a list of its own room and a list of items.
// src: GUESS (confidence: low) [0x0045e060]
void FStringFree(void* pBlock);
// src: SDK [0x0045e080]
void FireFreeAligned(void* pBlock);
// src: GUESS (confidence: low)
class Panel_004bb170
{
public:
    // src: GUESS (confidence: low) [0x006bce10]
    void Shut_006bce10();
};
// src: GUESS (confidence: low)
class Base_0068d0f0
{
public:
    // src: GUESS (confidence: low) [0x0069f5a0]
    virtual ~Base_0068d0f0();

    char m_ac004[0x120];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Items_006bd1a0
{
    // src: GUESS (confidence: low)
    __forceinline ~Items_006bd1a0()
    {
        if (m_pvFirst != 0)
            FStringFree(m_pvFirst);
        m_pvFirst = 0;
        m_pvLast = 0;
        m_pvEnd = 0;
    }
    int m_i00;        // src: GUESS (confidence: low)
    void* m_pvFirst;  // src: GUESS (confidence: low)
    void* m_pvLast;   // src: GUESS (confidence: low)
    void* m_pvEnd;    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct StaticList_006bd1a0
{
    // src: GUESS (confidence: low)
    __forceinline ~StaticList_006bd1a0()
    {
        if (m_pvData != m_aiRoom)
            FireFreeAligned(m_pvData);
    }
    void* m_pvData;        // src: GUESS (confidence: low)
    unsigned int m_uiSize; // src: GUESS (confidence: low)
    unsigned int m_uiMax;  // src: GUESS (confidence: low)
    int m_aiRoom[4];       // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00983338]
class Base_006bd1a0 : public Base_0068d0f0
{
public:
    // src: GUESS (confidence: low) [0x006bd1a0]
    virtual ~Base_006bd1a0();

    Items_006bd1a0 m_kItems;      // +0x124, src: GUESS (confidence: low)
    StaticList_006bd1a0 m_kRuns;  // +0x134, src: GUESS (confidence: low)
};
Base_006bd1a0::~Base_006bd1a0()
{
    ((Panel_004bb170*)this)->Shut_006bce10();
}
