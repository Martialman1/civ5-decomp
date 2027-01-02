// c5d-cflags: -/EHsc -/GL
// Takes one part of the scene apart: its skin, its vectors, its two pools and its table of blocks.

// src: SDK [0x0045e080]
void FireFreeAligned(void* pBlock);

// A table that frees its memory and forgets it.
// src: GUESS (confidence: low)
struct Table_0061f2a0
{
    // src: GUESS (confidence: low)
    ~Table_0061f2a0()
    {
        if (m_pvData)
            FireFreeAligned(m_pvData);
        m_pvData = 0;
        m_uiSize = 0;
        m_uiCapacity = 0;
    }

    void* m_pvData;             // +0x00, src: GUESS (confidence: low)
    unsigned int m_uiSize;      // +0x04, src: GUESS (confidence: low)
    unsigned int m_uiCapacity;  // +0x08, src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Block_0061f2a0
{
    // src: GUESS (confidence: low)
    ~Block_0061f2a0()
    {
        if (m_pvData)
            FireFreeAligned(m_pvData);
    }

    int m_i00;       // src: GUESS (confidence: low)
    void* m_pvData;  // +0x04, src: GUESS (confidence: low)
    int m_i08;       // src: GUESS (confidence: low)
};

// Destroyed by the function at 0x00617ac0.
// src: GUESS (confidence: low)
class Owner_00617a80
{
public:
    // src: GUESS (confidence: low) [0x00617ac0]
    ~Owner_00617a80();

private:
    char m_ac000[0x33c];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Slot_0061f2a0
{
    int m_ai00[2];            // src: GUESS (confidence: low)
    Owner_00617a80 m_kOwner;  // +0x08, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Slots_0061f2a0
{
    // src: GUESS (confidence: low)
    ~Slots_0061f2a0()
    {
        const unsigned int uiSize = m_uiSize;
        Slot_0061f2a0* const pkSlots = m_pkSlots;
        DestroyRange(pkSlots, uiSize);
        FireFreeAligned(pkSlots);
    }

    // src: GUESS (confidence: low)
    void DestroyRange(Slot_0061f2a0* pkSlots, unsigned int uiCount)
    {
        for (unsigned int ui = 0; ui < uiCount; ++ui)
            pkSlots[ui].~Slot_0061f2a0();
    }

    Slot_0061f2a0* m_pkSlots;   // src: GUESS (confidence: low)
    unsigned int m_uiSize;      // src: GUESS (confidence: low)
    unsigned int m_uiCapacity;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Pool_00619210
{
public:
    // src: GUESS (confidence: low)
    ~Pool_00619210() { Clear(); }

    // src: GUESS (confidence: low) [0x00619210]
    void Clear();

private:
    unsigned int m_uiFree;    // src: GUESS (confidence: low)
    int m_iCount;             // src: GUESS (confidence: low)
    Slots_0061f2a0 m_kSlots;  // +0x08, src: GUESS (confidence: low)
};

struct Record_0061b880;
// src: GUESS (confidence: low)
struct RecordVector_0061b880
{
    // src: GUESS (confidence: low)
    ~RecordVector_0061b880()
    {
        Record_0061b880* const pkRecords = m_pkRecords;
        DestroyRange(pkRecords, m_uiSize);
        FireFreeAligned(pkRecords);
    }

    // src: GUESS (confidence: low)
    void Clear()
    {
        DestroyRange(m_pkRecords, m_uiSize);
        m_uiSize = 0;
    }

    // src: GUESS (confidence: low) [0x0061b880]
    void DestroyRange(Record_0061b880* pRecords, unsigned int uiCount);

    Record_0061b880* m_pkRecords;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;         // src: GUESS (confidence: low)
    unsigned int m_uiCapacity;     // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct RecordPool_0061f2a0
{
    // src: GUESS (confidence: low)
    ~RecordPool_0061f2a0()
    {
        m_uiFree = 0xfffffff;
        m_kRecords.Clear();
        m_uiCount = 0;
    }

    unsigned int m_uiFree;             // src: GUESS (confidence: low)
    unsigned int m_uiCount;            // src: GUESS (confidence: low)
    RecordVector_0061b880 m_kRecords;  // +0x08, src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Skin_005a3fe0
{
public:
    // src: GUESS (confidence: low) [0x004d73c0]
    ~Skin_005a3fe0();

private:
    int m_i00;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Part_0061f2a0
{
public:
    // src: GUESS (confidence: low) [0x0061f2a0]
    ~Part_0061f2a0();

private:
    int m_ai000[2];                  // src: GUESS (confidence: low)
    Block_0061f2a0 m_akBlocks[16];   // +0x008, src: GUESS (confidence: low)
    Pool_00619210 m_kPool;           // +0x0c8, src: GUESS (confidence: low)
    int m_ai0dc[4];                  // src: GUESS (confidence: low)
    Table_0061f2a0 m_kFirst;         // +0x0ec, src: GUESS (confidence: low)
    RecordPool_0061f2a0 m_kRecords;  // +0x0f8, src: GUESS (confidence: low)
    int m_ai10c[4];                  // src: GUESS (confidence: low)
    Table_0061f2a0 m_kSecond;        // +0x11c, src: GUESS (confidence: low)
    char m_ac128[0x304 - 0x128];     // src: GUESS (confidence: low)
    Skin_005a3fe0 m_kSkin;           // +0x304, src: GUESS (confidence: low)
};

Part_0061f2a0::~Part_0061f2a0()
{
}
