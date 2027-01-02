// c5d-cflags: -/EHsc
// Start-up code of a static object: 18 empty records.
// src: LIB
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)());
// src: GUESS (confidence: low) [0x00936550]
void __cdecl FreeRecords_00936550();
// src: GUESS (confidence: low)
struct Record_00927dc0
{
    // src: GUESS (confidence: low)
    __forceinline Record_00927dc0()
    {
        m_i4 = 0;
        m_i8 = 0;
        m_i0 = 0;
    }
    int m_i0;  // src: GUESS (confidence: low)
    int m_i4;  // src: GUESS (confidence: low)
    int m_i8;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Records_00927dc0
{
    // src: GUESS (confidence: low)
    __forceinline Records_00927dc0() { atexit(FreeRecords_00936550); }
    Record_00927dc0 m_akRecords[18];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
Records_00927dc0 g_kRecords_06027638;
