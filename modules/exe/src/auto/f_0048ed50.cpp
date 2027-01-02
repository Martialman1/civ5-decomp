// c5d-cflags: -/EHsc -/GL +/GS-
// c5d-review: __forceinline says where the original has the body of a function and no call.
// c5d-review: iUnused is never read; it gives the function the original's 8-byte aligned frame.
// c5d-review: the factory is read once through a pointer to volatile, because the compiler otherwise keeps it in two
// registers, where the original loads it into one.
// Makes an object with the factory of the given name.
#include <stdlib.h>

// src: GUESS (confidence: medium) [0x0045dc20]
bool TryFreeSmallObject_0045dc20(void* pBlock);

// src: GUESS (confidence: low)
__forceinline void FreeBlock_0048ed50(void* pBlock)
{
    if (!TryFreeSmallObject_0045dc20(pBlock))
        free(pBlock);
}

// The header of a string's text.
// src: SDK (FString.h)
struct StringData_0048ed50
{
    int m_iAllocLength;  // src: GUESS (confidence: low)
    int m_iDataLength;  // src: GUESS (confidence: low)
    unsigned short m_bLocked;  // src: GUESS (confidence: low)
    unsigned short m_bFixed;  // src: GUESS (confidence: low)
};
// The one of the strings without a text of their own.
// src: GUESS (confidence: medium) [0x060274bc]
extern "C" StringData_0048ed50 s_kEmpty_0040a570;
// src: GUESS (confidence: medium) [0x060274c8]
extern char g_empty_00435a30;
// src: GUESS (confidence: medium)
class FStringRef_0040a6b0
{
public:
    // src: GUESS (confidence: medium) [0x0040a6b0]
    void Release();
};
// src: GUESS (confidence: medium)
class String_00429ae0
{
public:
    // src: GUESS (confidence: medium) [0x00422de0]
    String_00429ae0& operator=(const char* sz);
};
// FireWorks' narrow string (FString.h); only what this file needs.
// src: SDK (FString.h)
class StringA_0048ed50
{
public:
    // src: SDK (FString.h)
    __forceinline void Free()
    {
        StringData_0048ed50* pkData = (StringData_0048ed50*)m_pszString - 1;
        if (pkData && pkData != &s_kEmpty_0040a570 && !pkData->m_bFixed)
            FreeBlock_0048ed50(pkData);
        m_pszString = &g_empty_00435a30;
    }
    // src: SDK (FString.h)
    void operator=(const char* sz) { ((String_00429ae0*)this)->operator=(sz); }
    // src: SDK (FString.h)
    void SetFixedBuffer(StringData_0048ed50* pkData)
    {
        ((FStringRef_0040a6b0*)this)->Release();
        m_pszString = (char*)(pkData + 1);
    }
    char* m_pszString;  // src: SDK (FString.h)
};
// The same with a destructor.
// src: GUESS (confidence: low)
class FreedStringA_0048ed50 : public StringA_0048ed50
{
public:
    // src: SDK (FString.h)
    __forceinline FreedStringA_0048ed50() { m_pszString = &g_empty_00435a30; }
    // src: SDK (FString.h)
    __forceinline ~FreedStringA_0048ed50() { Free(); }
};
// Room for a text of a fixed length next to a string.
// src: SDK (FString.h)
template <int iSize>
class FixedBufferA_0048ed50
{
public:
    // src: SDK (FString.h)
    FixedBufferA_0048ed50(StringA_0048ed50& str)
    {
        m_kData.m_bLocked = 0;
        m_kData.m_bFixed = 1;
        m_kData.m_iAllocLength = iSize;
        m_kData.m_iDataLength = 0;
        m_acText[0] = 0;
        str.SetFixedBuffer(&m_kData);
    }

    StringData_0048ed50 m_kData;  // src: SDK (FString.h)
    char m_acText[iSize];         // src: SDK (FString.h)
};

// A counted maker of objects.
// src: GUESS (confidence: low)
class Factory_0048ed50
{
public:
    virtual ~Factory_0048ed50();  // src: GUESS (confidence: low)
    virtual void* Create();       // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline void Release()
    {
        --m_iReferences;
        if (m_iReferences <= 0)
            delete this;
    }

    int m_iReferences;  // src: GUESS (confidence: low)
};
// What Find gives back: a counted reference that the finder has to let go of.
// src: GUESS (confidence: low)
class FactoryRef_0048ed50
{
public:
    FactoryRef_0048ed50(const FactoryRef_0048ed50& kOther);  // src: GUESS (confidence: low)

    Factory_0048ed50* m_pkFactory;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Factories_0048ed50
{
public:
    // src: GUESS (confidence: low) [0x00481030]
    FactoryRef_0048ed50 Find(const char* szName) const;
};
// src: GUESS (confidence: low)
class Manager_0048ed50
{
public:
    virtual void Unused00();  // src: GUESS (confidence: low)
    virtual void Unused04();  // src: GUESS (confidence: low)
    virtual void Unused08();  // src: GUESS (confidence: low)
    virtual void Unused0c();  // src: GUESS (confidence: low)
    virtual void Unused10();  // src: GUESS (confidence: low)
    virtual Factories_0048ed50* GetFactories();  // +0x14, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Owner_0048ed50
{
public:
    virtual void Unused00();  // src: GUESS (confidence: low)
    virtual void Unused04();  // src: GUESS (confidence: low)
    virtual void Unused08();  // src: GUESS (confidence: low)
    virtual void Unused0c();  // src: GUESS (confidence: low)
    virtual void Unused10();  // src: GUESS (confidence: low)
    virtual void Unused14();  // src: GUESS (confidence: low)
    virtual void Unused18();  // src: GUESS (confidence: low)
    virtual void Unused1c();  // src: GUESS (confidence: low)
    virtual void Unused20();  // src: GUESS (confidence: low)
    virtual void Unused24();  // src: GUESS (confidence: low)
    virtual void Unused28();  // src: GUESS (confidence: low)
    virtual void Unused2c();  // src: GUESS (confidence: low)
    virtual void Unused30();  // src: GUESS (confidence: low)
    virtual void Unused34();  // src: GUESS (confidence: low)
    virtual void Unused38();  // src: GUESS (confidence: low)
    virtual void Unused3c();  // src: GUESS (confidence: low)
    virtual void Unused40();  // src: GUESS (confidence: low)
    virtual void Unused44();  // src: GUESS (confidence: low)
    virtual Manager_0048ed50* GetManager();  // +0x48, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Maker_0048ed50
{
public:
    virtual void Unused00();  // src: GUESS (confidence: low)
    virtual void Unused04();  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low) [0x0048ed50]
    virtual void* Create(const char* szName);

    Owner_0048ed50* m_pkOwner;  // src: GUESS (confidence: low)
};

void* Maker_0048ed50::Create(const char* szName)
{
    Manager_0048ed50* pkManager = m_pkOwner->GetManager();
    __declspec(align(8)) int iUnused = 0;
    FreedStringA_0048ed50 strName;
    FixedBufferA_0048ed50<128> kBuffer(strName);
    ((StringA_0048ed50&)strName) = szName;
    const char* szKey = strName.m_pszString;
    Factories_0048ed50* pkFactories = pkManager->GetFactories();
    FactoryRef_0048ed50 kFactory = pkFactories->Find(szKey);
    Factory_0048ed50* volatile* ppkFactory = &kFactory.m_pkFactory;
    Factory_0048ed50* pkFactory = *ppkFactory;
    void* pResult = pkFactory ? pkFactory->Create() : 0;
    if (pkFactory)
        pkFactory->Release();
    return pResult;
}
