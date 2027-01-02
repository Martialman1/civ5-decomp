// c5d-cflags: -/EHsc
// c5d-review: volatile keeps the stores of the 0, which the compiler otherwise drops because the memory starts as 0.
// Start-up code of a static counter.
// src: LIB
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)());
// src: GUESS (confidence: low) [0x00936900]
void __cdecl StopCounter_00936900();
// src: GUESS (confidence: low) [0x00a1a6ec]
extern void* const g_apfnCounter_00a1a6ec[];
// src: GUESS (confidence: low)
struct Counter_00927ee0
{
    // src: GUESS (confidence: low)
    __forceinline Counter_00927ee0()
    {
        m_i8 = 0;
        m_pkVtable = g_apfnCounter_00a1a6ec;
        atexit(StopCounter_00936900);
    }
    void* const* m_pkVtable;           // src: GUESS (confidence: low)
    int m_i4;                          // src: GUESS (confidence: low)
    volatile int m_i8;                 // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
Counter_00927ee0 g_kCounter_00b48840;
