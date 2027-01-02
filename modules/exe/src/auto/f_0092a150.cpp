// c5d-cflags: -/EHsc
// c5d-review: volatile keeps the store of the 0, which the compiler otherwise drops because the memory starts as 0.
// Start-up code of a static object, and its destructor, which does nothing.
// src: GUESS (confidence: low)
struct StaticSlots_0092a150
{
    // src: GUESS (confidence: low)
    __forceinline StaticSlots_0092a150() { m_i00 = 0; }
    // src: GUESS (confidence: low)
    __forceinline ~StaticSlots_0092a150() {}
    volatile int m_i00;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
StaticSlots_0092a150 g_kSlots_01893958;
