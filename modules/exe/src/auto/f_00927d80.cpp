// c5d-cflags: -/EHsc
// Start-up code of a static object: makes its tree and registers the function that frees it at exit.
// src: LIB
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)());
// src: GUESS (confidence: low) [0x00443c00]
void InitTree_00443c00();
// src: GUESS (confidence: low) [0x009364a0]
void __cdecl FreeTree_009364a0();

// src: GUESS (confidence: low)
struct StaticTree_00927d80
{
    // src: GUESS (confidence: low)
    __forceinline StaticTree_00927d80()
    {
        InitTree_00443c00();
        atexit(FreeTree_009364a0);
    }
};
// src: GUESS (confidence: low)
StaticTree_00927d80 g_kTree_06027608;
