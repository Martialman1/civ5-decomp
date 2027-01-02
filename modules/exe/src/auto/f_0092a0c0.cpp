// c5d-cflags: -/EHsc
// Start-up code of a static object: the message banners.
// src: LIB
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)());
// src: GUESS (confidence: low) [0x00937240]
void __cdecl Destroy_00937240();
// src: GUESS (confidence: low)
class Context_005d5e30
{
public:
    // src: GUESS (confidence: low) [0x005d5e30]
    Context_005d5e30();
};
// src: GUESS (confidence: low)
struct StaticContext_0092a0c0
{
    // src: GUESS (confidence: low)
    __forceinline StaticContext_0092a0c0() { atexit(Destroy_00937240); }
    Context_005d5e30 m_kContext;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
StaticContext_0092a0c0 g_kContext_01890328;
