// c5d-cflags: -/EHsc
// c5d-review: volatile keeps the stores of the 0, which the compiler otherwise drops because the memory starts as 0.
// Start-up code of a static temporary heap, and its destructor, which does nothing.
// src: GUESS (confidence: low)
struct Heap_06027810
{
    // src: GUESS (confidence: low)
    __forceinline Heap_06027810() { m_i00 = 0; m_i10 = 0; m_i14 = 0; m_i18 = 0; m_i1c = 0; }
    // src: GUESS (confidence: low)
    __forceinline ~Heap_06027810() {}
    volatile int m_i00;  // src: GUESS (confidence: low)
    int m_ai04[3];       // src: GUESS (confidence: low)
    volatile int m_i10;           // src: GUESS (confidence: low)
    volatile int m_i14;           // src: GUESS (confidence: low)
    int m_i18;           // src: GUESS (confidence: low)
    int m_i1c;           // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
Heap_06027810 g_kHeap_06027810;
