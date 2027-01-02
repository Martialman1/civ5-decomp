// c5d-cflags: -/EHsc
// Start-up code of a static object: a record and two empty lists.
// src: LIB
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)());
// src: GUESS (confidence: low) [0x00936fa0]
void __cdecl Destroy_00936fa0();
// src: GUESS (confidence: low)
class SlotRecord_007950f0
{
public:
    // src: GUESS (confidence: low) [0x007950f0]
    SlotRecord_007950f0();
    char m_acData[0x22c];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct List_00928fa0
{
    // src: GUESS (confidence: low)
    __forceinline List_00928fa0()
    {
        m_uiSize = 0;
        m_uiCapacity = 0;
        m_pkItems = 0;
    }
    void* m_pkItems;            // src: GUESS (confidence: low)
    unsigned int m_uiSize;      // src: GUESS (confidence: low)
    unsigned int m_uiCapacity;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct StaticRecord_00928fa0
{
    // src: GUESS (confidence: low)
    __forceinline StaticRecord_00928fa0() { atexit(Destroy_00936fa0); }
    SlotRecord_007950f0 m_kRecord;  // src: GUESS (confidence: low)
    List_00928fa0 m_kFirst;         // src: GUESS (confidence: low)
    List_00928fa0 m_kSecond;        // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
StaticRecord_00928fa0 g_kRecord_00a2d454;
