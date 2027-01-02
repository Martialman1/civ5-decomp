// c5d-cflags: -/EHsc
// c5d-review: the exported caller only stands in for the real ones (0x007c51d0, 0x007cf520): like them it has an 8-byte
// aligned frame (from a local that is never read), and the linker pads this function for it.
// Lets go of a memory stream's buffer: frees it if the stream owns it.
#include <stdlib.h>

// src: GUESS (confidence: low) [0x0045dc20]
bool TryFreeSmallObject_0045dc20(void* p);

// The FireWorks free, inlined: small-object blocks go back to their allocator, the rest to free().
// src: GUESS (confidence: low)
inline void FireFree_0045dc20(void* p)
{
    if (!TryFreeSmallObject_0045dc20(p))
        free(p);
}

// src: GUESS (confidence: low)
class Stream_007c51d0
{
public:
    // src: GUESS (confidence: low) [0x0047e720]
    void Clear();

    int m_ai00[5];      // src: GUESS (confidence: low)
    char* m_pBegin;     // +0x14, src: GUESS (confidence: low)
    char* m_pCurrent;   // +0x18, src: GUESS (confidence: low)
    char* m_pEnd;       // +0x1c, src: GUESS (confidence: low)
    char* m_pLimit;     // +0x20, src: GUESS (confidence: low)
    bool m_bOwnsBuffer; // +0x24, src: GUESS (confidence: low)
};

void Stream_007c51d0::Clear()
{
    if (m_bOwnsBuffer)
    {
        FireFree_0045dc20(m_pBegin);
        m_pBegin = 0;
    }
}

// src: GUESS (confidence: low)
__declspec(dllexport) void ClearCaller_0047e720(Stream_007c51d0* pkStream)
{
    __declspec(align(8)) int iUnused = 0;
    pkStream->Clear();
}
