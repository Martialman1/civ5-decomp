// c5d-cflags: -/EHsc
// Start-up code of a static object: 512 empty records, which count their users and refer to another object.
// src: LIB
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)());
// src: GUESS (confidence: low) [0x00938480]
void __cdecl ReleaseItems_00938480();
// src: GUESS (confidence: low)
struct Ref_00936130
{
    // src: GUESS (confidence: low)
    __forceinline Ref_00936130() : m_pk(0) {}
    void* m_pk;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Counted_00936130
{
    // src: GUESS (confidence: low)
    __forceinline Counted_00936130() : m_i4(0) {}
    // src: GUESS (confidence: low)
    virtual void Call();
    int m_i4;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Item_00936130 : Counted_00936130
{
    // src: GUESS (confidence: low)
    __forceinline Item_00936130() {}
    // src: GUESS (confidence: low)
    virtual void Call();
    int m_ai08[3];  // src: GUESS (confidence: low)
    Ref_00936130 m_kRef;  // src: GUESS (confidence: low)
    int m_i18;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Items_00936130
{
    // src: GUESS (confidence: low)
    __forceinline Items_00936130() { atexit(ReleaseItems_00938480); }
    Item_00936130 m_akItems[512];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
Items_00936130 g_kItems_05df8118;
