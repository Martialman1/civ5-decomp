// c5d-cflags: -/EHsc
// Start-up code that looks up the registered types' links once, keeps the pointers and notes each type's base type.
#include "StaticLink_00b897ec.h"

// src: GUESS (confidence: low)
class RegisteredType_00928180
{
public:
    // src: GUESS (confidence: low)
    virtual void Unused0();

    // src: GUESS (confidence: low)
    __forceinline void SetBase(RegisteredType_00928180* pkBase) { m_kLink.m_iFlags = (int)pkBase; }

    StaticLink_00b897ec m_kLink;  // +0x04, src: GUESS (confidence: low)
};

// The type that all of these are based on.
// src: GUESS (confidence: low)
class Registered_0048cc80 : public RegisteredType_00928180
{
};
// src: GUESS (confidence: low) [0x0048cc80]
StaticRef_00b897ec<Registered_0048cc80>* GetInstance_0048cc80();

// Notes the base type in a type's link and returns the link.
// src: GUESS (confidence: low)
__forceinline StaticLink_00b897ec* Register_00928180(StaticLink_00b897ec* pkLink)
{
    StaticRef_00b897ec<Registered_0048cc80>* const pkRef = GetInstance_0048cc80();
    ((RegisteredType_00928180*)pkLink->m_pOwner)->SetBase(pkRef->m_p);
    return pkLink;
}

// Declares one type with this base type and its GetInstance function, and defines the pointer to its link.
#define REGISTERED_TYPE(AtGetInstance, AtPointer) \
    class Registered_##AtGetInstance : public RegisteredType_00928180 \
    { \
    }; \
    StaticRef_00b897ec<Registered_##AtGetInstance>* GetInstance_##AtGetInstance(); \
    static StaticLink_00b897ec* g_pkLink_##AtPointer = Register_00928180(&GetInstance_##AtGetInstance()->m_p->m_kLink)

// All names: src: GUESS (confidence: low)
REGISTERED_TYPE(0048cd40, 060278e8);
REGISTERED_TYPE(0048cda0, 060278ec);
REGISTERED_TYPE(0048ce00, 060278f0);
REGISTERED_TYPE(0048ce60, 060278f4);
REGISTERED_TYPE(0048cec0, 060278f8);
REGISTERED_TYPE(0048cf20, 060278fc);
