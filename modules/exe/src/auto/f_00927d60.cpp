// c5d-cflags: -/EHsc
// Start-up code of a static object: makes its tree and registers the function that frees it at exit.
// src: LIB
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)());
// src: GUESS (confidence: low) [0x00443790]
void InitTree_00443790();
// src: GUESS (confidence: low) [0x00936450]
void __cdecl FreeTree_00936450();

// src: GUESS (confidence: low)
struct StaticTree_00927d60
{
    // src: GUESS (confidence: low)
    __forceinline StaticTree_00927d60()
    {
        InitTree_00443790();
        atexit(FreeTree_00936450);
    }
};
// src: GUESS (confidence: low)
StaticTree_00927d60 g_kTree_060275fc;
