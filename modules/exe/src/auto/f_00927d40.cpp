// c5d-cflags: -/EHsc
// Start-up code of a static object: makes its tree and registers the function that frees it at exit.
// src: LIB
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)());
// src: GUESS (confidence: low) [0x0043f530]
void InitTree_0043f530();
// src: GUESS (confidence: low) [0x00936400]
void __cdecl FreeTree_00936400();

// src: GUESS (confidence: low)
struct StaticTree_00927d40
{
    // src: GUESS (confidence: low)
    __forceinline StaticTree_00927d40()
    {
        InitTree_0043f530();
        atexit(FreeTree_00936400);
    }
};
// src: GUESS (confidence: low)
StaticTree_00927d40 g_kTree_060275f0;
