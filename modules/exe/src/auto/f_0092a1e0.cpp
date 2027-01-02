// c5d-cflags: -/EHsc
// Start-up code of the game's network session object: a file that also has room for messages.
#include <string.h>

void FireFreeAligned(void* pBlock);  // src: GUESS (confidence: medium) [0x0045e080]

// src: GUESS (confidence: low)
class Elems_0092a1e0
{
public:
    void Reserve(unsigned int uiCount);  // src: GUESS (confidence: low) [0x005f20f0]
    // src: GUESS (confidence: low)
    __forceinline Elems_0092a1e0() : m_pBegin(0), m_pEnd(0), m_pCapacityEnd(0) {}
    // src: GUESS (confidence: low)
    __forceinline ~Elems_0092a1e0()
    {
        if (m_pBegin)
            FireFreeAligned(m_pBegin);
        m_pBegin = 0;
        m_pEnd = 0;
        m_pCapacityEnd = 0;
    }

    int m_i00;             // src: GUESS (confidence: low)
    void* m_pBegin;        // src: GUESS (confidence: low)
    void* m_pEnd;          // src: GUESS (confidence: low)
    void* m_pCapacityEnd;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Owner_005f2180
{
    Owner_005f2180();  // src: GUESS (confidence: low) [0x005f2180]

    unsigned char m_ac00[0x28];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Part_0092a1e0
{
public:
    // src: GUESS (confidence: low)
    __forceinline Part_0092a1e0() : m_iLock(0) { memset(m_acBlock, 0, sizeof(m_acBlock)); }
    ~Part_0092a1e0();  // src: GUESS (confidence: low) [0x005f3300]

    int m_i000;                 // src: GUESS (confidence: low)
    int m_i004;                 // src: GUESS (confidence: low)
    char m_acBlock[0x80];       // src: GUESS (confidence: low)
    Owner_005f2180 m_kBuffers;  // +0x088, src: GUESS (confidence: low)
    char m_ac0b0[0x50];         // src: GUESS (confidence: low)
    int m_iLock;                // +0x100, src: GUESS (confidence: low)
    char m_ac104[0x7c];         // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Queue_0092a1e0 : public Part_0092a1e0
{
public:
    // src: GUESS (confidence: low)
    __forceinline Queue_0092a1e0() : m_pkSession(0)
    {
        m_kElems.Reserve(0x8000);
        m_iMode = -1;
    }
    // src: GUESS (confidence: low)
    __forceinline ~Queue_0092a1e0() {}

    void* m_pkSession;        // +0x180, src: GUESS (confidence: low)
    Elems_0092a1e0 m_kElems;  // +0x184, src: GUESS (confidence: low)
    int m_iMode;              // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class File_0046cc20
{
public:
    // src: GUESS (confidence: low) [0x0046cc20]
    File_0046cc20(const wchar_t* szName, int i1, int i2, int i3);
    virtual ~File_0046cc20();  // src: GUESS (confidence: low)

    char m_ac004[0x230];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Table_0092a1e0
{
    // src: GUESS (confidence: low)
    __forceinline Table_0092a1e0()
    {
        m_uiCount = 0;
        m_uiCapacity = 0;
        m_pData = 0;
    }

    void* m_pData;              // src: GUESS (confidence: low)
    unsigned int m_uiCount;     // src: GUESS (confidence: low)
    unsigned int m_uiCapacity;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class File_0092a1e0 : public File_0046cc20
{
public:
    // src: GUESS (confidence: low)
    __forceinline File_0092a1e0()
        : File_0046cc20(0, 1, 0, 0), m_i280(0), m_i284(0), m_i288(-1), m_i28c(-1), m_i290(0), m_i2a0(0), m_i2a4(0),
          m_i2a8(0), m_i2ac(0), m_i2b0(0)
    {
    }
    virtual ~File_0092a1e0();  // src: GUESS (confidence: low) [0x0045a1c0]

    Table_0092a1e0 m_kTable;  // +0x234, src: GUESS (confidence: low)
    char m_ac240[0x40];       // src: GUESS (confidence: low)
    int m_i280;               // src: GUESS (confidence: low)
    int m_i284;               // src: GUESS (confidence: low)
    int m_i288;               // src: GUESS (confidence: low)
    int m_i28c;               // src: GUESS (confidence: low)
    int m_i290;               // src: GUESS (confidence: low)
    char m_ac294[0xc];        // src: GUESS (confidence: low)
    int m_i2a0;               // src: GUESS (confidence: low)
    int m_i2a4;               // src: GUESS (confidence: low)
    int m_i2a8;               // src: GUESS (confidence: low)
    int m_i2ac;               // src: GUESS (confidence: low)
    int m_i2b0;               // src: GUESS (confidence: low)
    char m_ac2b4[0x4c];       // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Session_0092a1e0 : public Queue_0092a1e0, public File_0092a1e0
{
public:
    // src: GUESS (confidence: low)
    __forceinline Session_0092a1e0() {}
    virtual __forceinline ~Session_0092a1e0() {}  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x02895200]
Session_0092a1e0 g_kSession_02895200;
