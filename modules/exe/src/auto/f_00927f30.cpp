// c5d-cflags: -/EHsc
// Start-up code of a static object: makes its tree and registers the function that frees it at exit.
// src: LIB
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)());
// src: GUESS (confidence: low) [0x00474c30]
void InitTree_00474c30();
// src: GUESS (confidence: low) [0x00936920]
void __cdecl FreeTree_00936920();

// src: GUESS (confidence: low)
struct StaticTree_00927f30
{
    // src: GUESS (confidence: low)
    __forceinline StaticTree_00927f30()
    {
        InitTree_00474c30();
        atexit(FreeTree_00936920);
    }
};
// src: GUESS (confidence: low)
StaticTree_00927f30 g_kTree_060277f8;
