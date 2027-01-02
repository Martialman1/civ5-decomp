// c5d-cflags: -/EHsc +/GS-
// c5d-review: the functions named Draft_ are not finished and have no row; they stay because they call functions of this file.
// c5d-review: an aligned local that nothing uses gives a function the original's aligned frame.
// c5d-review: four helpers are static and noinline; they take their arguments in registers because all callers are in this file.
// Loads what a model's file names into its asset: the pictures, the model files (each in a job of its own) and the textures
// of the meshes. A file that is an engine model itself is loaded straight away.
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "FStringA.h"

// src: SDK [0x0045e080]
void FireFreeAligned(void* pBlock);
// src: GUESS (confidence: medium) [0x0045e060]
void FStringFree(void* pBlock);
// src: GUESS (confidence: low) [0x007975e0]
class SaveString_0083fce0 : public FStringA
{
public:
    // src: GUESS (confidence: low)
    __forceinline SaveString_0083fce0() { m_pszData = (char*)GetInitData() + 0x0c; }
    // src: GUESS (confidence: low)
    __forceinline SaveString_0083fce0(const char* szText)
    {
        m_pszData = (char*)GetInitData() + 0x0c;
        Assign(szText ? (int)strlen(szText) : 0, szText, 0);
    }
    // src: GUESS (confidence: low)
    __forceinline SaveString_0083fce0(const SaveString_0083fce0& kOther)
    {
        m_pszData = (char*)GetInitData() + 0x0c;
        const int iLength = ((const Header*)kOther.m_pszData - 1)->m_iLength;
        Assign(iLength, kOther.m_pszData, 0);
    }
    // src: GUESS (confidence: low)
    __forceinline ~SaveString_0083fce0()
    {
        Header* pBlock = (Header*)m_pszData - 1;
        if (pBlock != 0 && pBlock != GetInitData() && pBlock->m_sNoFree == 0)
            FStringFree(pBlock);
        m_pszData = 0;
        m_pszData = (char*)GetInitData() + 0x0c;
    }
    // src: GUESS (confidence: low)
    __forceinline SaveString_0083fce0& operator=(const SaveString_0083fce0& kOther)
    {
        const int iLength = ((const Header*)kOther.m_pszData - 1)->m_iLength;
        Assign(iLength, kOther.m_pszData, 0);
        return *this;
    }
    // src: GUESS (confidence: low)
    __forceinline SaveString_0083fce0& operator=(const char* szText)
    {
        Assign(szText ? (int)strlen(szText) : 0, szText, 0);
        return *this;
    }
    // src: GUESS (confidence: low)
    int GetLength() const { return ((const Header*)m_pszData - 1)->m_iLength; }
    // src: GUESS (confidence: low)
    const char* c_str() const { return m_pszData; }
    // src: EXE [0x0045e5c0]
    static void* GetInitData();
    // src: GUESS (confidence: low) [0x0045fda0]
    void Assign(int iLength, const char* szText, int iStart);
    // src: GUESS (confidence: low) [0x0045e5f0]
    void Insert(int iAt, int iLength, const char* szText, int iMode);
    // src: GUESS (confidence: low) [0x0045f830]
    int Find(const char* szText, int iFrom) const;
};
// src: GUESS (confidence: low) [0x00009c8e20]
extern const char g_szDds_009c8e20[];
// src: GUESS (confidence: low) [0x00009c8e38]
extern const char g_szGr2_009c8e38[];
// src: GUESS (confidence: low) [0x00009c8e40]
extern const char g_szDge_009c8e40[];
// src: GUESS (confidence: low) [0x00009c8f04]
extern const char g_szRejected_009c8f04[];
// src: GUESS (confidence: low) [0x00009c8f4c]
extern const char g_szFile_009c8f4c[];
// src: GUESS (confidence: low) [0x00009c8f54]
extern const char g_szRejected_009c8f54[];
// src: GUESS (confidence: low) [0x00009c8f60]
extern const char g_szFile_009c8f60[];
// src: GUESS (confidence: low) [0x00009c8f68]
extern const char g_szKinds_009c8f68[];
// src: GUESS (confidence: low) [0x00009c8f6c]
extern const char g_szRejected_009c8f6c[];
// src: GUESS (confidence: low) [0x00009c8f80]
extern const char g_szFile_009c8f80[];
// src: GUESS (confidence: low) [0x00009c8f88]
extern const char g_szKinds_009c8f88[];
// src: GUESS (confidence: low) [0x00009c8fb4]
extern const char g_szFile_009c8fb4[];
// src: GUESS (confidence: low)
class FStringRef_0045ecf0
{
public:
    // src: GUESS (confidence: low) [0x0045ecf0]
    void GetExtension(FStringRef_0045ecf0* pkOut, char cSeparator) const;
};
// src: GUESS (confidence: low)
class FStringRef_0040a6b0
{
public:
    // src: GUESS (confidence: low) [0x0040a6b0]
    void Release();
};
// src: GUESS (confidence: low)
class String_0045eb70
{
public:
    // src: GUESS (confidence: low) [0x0045eb70]
    void Tokenize(String_0045eb70* pkOut, int* piFrom, char cEnd) const;
};
// src: GUESS (confidence: low)
class Text_0045da80;
// src: GUESS (confidence: low)
class FixedBuffer_0045da80
{
public:
    // src: GUESS (confidence: low) [0x0045da80]
    FixedBuffer_0045da80(Text_0045da80& kText);
    int m_ai[0x44];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Text_0045d690;
// src: GUESS (confidence: low)
class FixedBuffer_0045d690
{
public:
    // src: GUESS (confidence: low) [0x0045d690]
    FixedBuffer_0045d690(Text_0045d690& kText);
    int m_ai[0x13];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Text_00466be0;
// src: GUESS (confidence: low)
class FixedBuffer_00466be0
{
public:
    // src: GUESS (confidence: low) [0x00466be0]
    FixedBuffer_00466be0(Text_00466be0& kText);
    int m_ai[0x83];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00422eb0]
bool AlwaysFalse_007f35a0(int iLevel, const char* szFormat, ...);
// A list of numbers.
// src: GUESS (confidence: low)
class Kinds_0083fce0
{
public:
    // src: GUESS (confidence: low)
    __forceinline Kinds_0083fce0() : m_piFirst(0), m_piLast(0), m_piEnd(0) {}
    // src: GUESS (confidence: low)
    __forceinline ~Kinds_0083fce0()
    {
        if (m_piFirst)
            FireFreeAligned(m_piFirst);
    }
    // src: GUESS (confidence: low)
    __forceinline unsigned int size() const { return m_piLast - m_piFirst; }
    // src: GUESS (confidence: low)
    __forceinline unsigned int capacity() const { return m_piFirst == 0 ? 0 : m_piEnd - m_piFirst; }
    // src: GUESS (confidence: low)
    __forceinline void clear()
    {
        if (m_piFirst != m_piLast)
            m_piLast = m_piFirst;
    }
    // src: GUESS (confidence: low)
    __forceinline void push_back(const int& i)
    {
        if (size() < capacity())
        {
            int* piLast = m_piLast;
            *piLast = i;
            ++piLast;
            m_piLast = piLast;
        }
        else
            InsertMany_0084ef50(m_piLast, 1, i);
    }
    // src: GUESS (confidence: low) [0x00856800]
    void Reserve_00856800(unsigned int uiCount);
    // src: GUESS (confidence: low) [0x0084ef50]
    void InsertMany_0084ef50(int* piAt, unsigned int uiCount, const int& i);
    int m_i00;       // src: GUESS (confidence: low)
    int* m_piFirst;  // src: GUESS (confidence: low)
    int* m_piLast;   // src: GUESS (confidence: low)
    int* m_piEnd;    // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Filter_00841170
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall Slot0();
    // src: GUESS (confidence: low)
    virtual void __stdcall Slot1();
    // src: GUESS (confidence: low)
    virtual bool Accepts(const char* szFile);
    // src: GUESS (confidence: low)
    virtual void __stdcall Slot3();
    // src: GUESS (confidence: low)
    virtual bool AcceptsKind(int iKind);
    // src: GUESS (confidence: low)
    virtual bool AcceptsPicture(const char* szFile);
};
// src: GUESS (confidence: low)
class String_004e53a0;
// src: GUESS (confidence: low)
class XmlAttributeRef_0047a6d0
{
public:
    // src: GUESS (confidence: low) [0x0047a4c0]
    XmlAttributeRef_0047a6d0();
    // src: GUESS (confidence: low) [0x0047a370]
    bool ReadString(String_004e53a0& kOut);
    int m_ai[2];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Unk_00b8971c
{
public:
    // src: GUESS (confidence: low) [0x0047a500]
    void Destroy();
};
// src: GUESS (confidence: low)
struct Attribute_0083fce0 : public XmlAttributeRef_0047a6d0
{
    // src: GUESS (confidence: low)
    __forceinline ~Attribute_0083fce0() { ((Unk_00b8971c*)this)->Destroy(); }
};
// src: GUESS (confidence: low)
class XmlReader_0047a6d0
{
public:
    // src: GUESS (confidence: low) [0x0047a6d0]
    bool FirstAttribute(XmlAttributeRef_0047a6d0* pkOut, const char* szName, unsigned int uiLength) const;
};
// src: GUESS (confidence: low)
class XmlNode_004e53a0
{
public:
    // src: GUESS (confidence: low) [0x004e2b70]
    bool GetAttribute(String_004e53a0& kOut, const char* szName, unsigned int uiLength) const;
};
// One "file" element of the model's table.
// src: GUESS (confidence: low)
class Element_0083fce0
{
public:
    // src: GUESS (confidence: low)
    virtual void Slot0();
    // src: GUESS (confidence: low)
    virtual void Slot1();
    // src: GUESS (confidence: low)
    virtual ~Element_0083fce0();
    int m_i04;  // src: GUESS (confidence: low)
};
// The elements, the first 512 in the list itself.
// src: GUESS (confidence: low)
struct Elements_0083fce0
{
    // src: GUESS (confidence: low)
    __forceinline Elements_0083fce0() : m_uiSize(0), m_uiMax(0x200) { m_pkData = (Element_0083fce0*)m_ac0c; }
    // src: GUESS (confidence: low)
    __forceinline ~Elements_0083fce0()
    {
        Element_0083fce0* pkData = m_pkData;
        const unsigned int uiSize = m_uiSize;
        for (unsigned int ui = 0; ui < uiSize; ++ui)
            pkData[ui].~Element_0083fce0();
        if (pkData != (Element_0083fce0*)m_ac0c)
            FireFreeAligned(pkData);
    }
    // src: GUESS (confidence: low)
    __forceinline unsigned int Size() const { return m_uiSize; }
    // src: GUESS (confidence: low)
    __forceinline Element_0083fce0* begin() { return m_pkData; }
    // src: GUESS (confidence: low)
    __forceinline Element_0083fce0* end() { return m_pkData + m_uiSize; }
    Element_0083fce0* m_pkData;  // src: GUESS (confidence: low)
    unsigned int m_uiSize;       // src: GUESS (confidence: low)
    unsigned int m_uiMax;        // src: GUESS (confidence: low)
    char m_ac0c[0x1000];         // src: GUESS (confidence: low)
    int m_i100c;                 // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Finder_0082c630;
// src: GUESS (confidence: low)
struct List_0083fc50;
// src: GUESS (confidence: low) [0x0083fc50]
void CollectFiles_0083fc50(const Finder_0082c630* pDocument, List_0083fc50* pList);
// src: GUESS (confidence: low)
class Model_00841170;

// Whether the filter lets one of the kinds through; without a filter or kinds, everything passes.
// src: GUESS (confidence: low) [0x0083da70]
static __declspec(noinline) bool AcceptsAny_0083da70(const Kinds_0083fce0& kKinds, Filter_00841170* pkFilter)
{
    if (pkFilter && kKinds.size() != 0)
    {
        for (unsigned int ui = 0; ui < kKinds.size(); ++ui)
        {
            if (pkFilter->AcceptsKind(kKinds.m_piFirst[ui]))
                return true;
        }
        return false;
    }
    return true;
}

// Reads a text of numbers with commas between them.
// src: GUESS (confidence: low) [0x0083f9f0]
static __declspec(noinline) void ReadKinds_0083f9f0(const char* szText, Kinds_0083fce0& kKinds)
{
    SaveString_0083fce0 strText;
    FixedBuffer_00466be0 kTextBuffer((Text_00466be0&)strText);
    strText = szText;
    const int iLength = strText.GetLength();
    if (iLength > 0)
    {
        int iFrom = 0;
        SaveString_0083fce0 strNumber;
        FixedBuffer_0045d690 kNumberBuffer((Text_0045d690&)strNumber);
        int iEnd;
        do
        {
            iEnd = strText.FStringA::Find(',', iFrom);
            if (iEnd < 0)
                iEnd = iLength;
            ((const String_0045eb70&)strText).Tokenize((String_0045eb70*)&strNumber, &iFrom, (char)(iEnd - 1));
            kKinds.push_back(atoi(strNumber.c_str()));
            iFrom = iEnd + 1;
        } while (iEnd < iLength);
    }
}

// src: GUESS (confidence: low)
__forceinline bool IsPicture(const SaveString_0083fce0& k)
{
    return _stricmp(k.c_str(), g_szDds_009c8e20) == 0 || _stricmp(k.c_str(), ".bmp") == 0 || _stricmp(k.c_str(),
            ".tga") == 0;
}
// src: GUESS (confidence: low)
__forceinline bool IsModel(const SaveString_0083fce0& k)
{
    return _stricmp(k.c_str(), g_szGr2_009c8e38) == 0 || _stricmp(k.c_str(), g_szDge_009c8e40) == 0;
}
// src: GUESS (confidence: low)
__forceinline bool ReadAttribute(const Element_0083fce0* pk, const char* szName, unsigned int uiLength,
                                 SaveString_0083fce0& kOut)
{
    Attribute_0083fce0 kAttribute;
    if (((const XmlReader_0047a6d0*)pk)->FirstAttribute(&kAttribute, szName, uiLength) &&
        kAttribute.ReadString((String_004e53a0&)kOut))
        return true;
    return false;
}
// src: GUESS (confidence: low)
struct Elem_0083dbd0
{
    // src: GUESS (confidence: low)
    int m_ai[1];
};
// src: GUESS (confidence: low)
struct Elem_0083e5b0
{
    // src: GUESS (confidence: low)
    int m_ai[1];
};
// src: SDK
template <class T, bool bPODType> class BaseVector
{
public:
    // src: SDK
    T* m_pData;
    // src: SDK
    unsigned int m_uiCurrSize;
    // src: SDK
    unsigned int m_uiCurrMaxSize;
};
// src: SDK
template <class T, unsigned int L, bool bPODType, unsigned int AllocPool, unsigned int nSubID>
class FStaticVector : public BaseVector<T, bPODType>
{
public:
    // src: SDK
    void GrowSize(unsigned int uiFit);
    // src: SDK
    unsigned char m_aData[L * sizeof(T)];
    // src: SDK
    bool m_bIsResized;
};
// A list of plain 4-byte values with room for the first ones in itself.
// src: GUESS (confidence: low)
template <class V, class T, unsigned int L> struct ShortList_008404e0 : public FStaticVector<T, L, true, 0x1b, 0>
{
    // src: GUESS (confidence: low)
    __forceinline ShortList_008404e0()
    {
        this->m_uiCurrSize = 0;
        this->m_uiCurrMaxSize = L;
        this->m_pData = (T*)this->m_aData;
    }
    // src: GUESS (confidence: low)
    __forceinline ~ShortList_008404e0()
    {
        if (this->m_pData != (T*)this->m_aData)
            FireFreeAligned(this->m_pData);
    }
    // src: GUESS (confidence: low)
    __forceinline void push_back(const V& k)
    {
        this->m_bIsResized = false;
        if (this->m_uiCurrSize == this->m_uiCurrMaxSize)
            this->GrowSize(this->m_uiCurrMaxSize);
        V* p = (V*)this->m_pData + this->m_uiCurrSize;
        if (p)
            *p = k;
        ++this->m_uiCurrSize;
    }
    // src: GUESS (confidence: low)
    __forceinline V& operator[](const unsigned int& ui) { return ((V*)this->m_pData)[ui]; }
    // src: GUESS (confidence: low)
    __forceinline V& back() { return ((V*)this->m_pData)[this->m_uiCurrSize - 1]; }
};
// src: GUESS (confidence: low)
typedef ShortList_008404e0<int, Elem_0083dbd0, 4> States_008404e0;

// An object whose users are counted.
// src: GUESS (confidence: low)
class Resource_008404e0
{
public:
    // src: GUESS (confidence: low)
    virtual ~Resource_008404e0();
    // src: GUESS (confidence: low)
    virtual void V1();
    // src: GUESS (confidence: low)
    virtual void V2();
    // src: GUESS (confidence: low)
    virtual void GetReader(const Finder_0082c630** ppkReader, int iMode);
    // src: GUESS (confidence: low)
    __forceinline void AddRef() { ++m_iRefs; }
    // src: GUESS (confidence: low)
    __forceinline void Release()
    {
        --m_iRefs;
        if (m_iRefs <= 0)
            delete this;
    }
    int m_iRefs;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class ResourceRef_008404e0
{
public:
    // src: GUESS (confidence: low)
    __forceinline ResourceRef_008404e0(Resource_008404e0* p) : m_p(p)
    {
        if (m_p)
            m_p->AddRef();
    }
    // src: GUESS (confidence: low)
    __forceinline ResourceRef_008404e0(const ResourceRef_008404e0& k) : m_p(k.m_p)
    {
        if (m_p)
            m_p->AddRef();
    }
    // src: GUESS (confidence: low)
    __forceinline ~ResourceRef_008404e0()
    {
        if (m_p)
            m_p->Release();
    }
    Resource_008404e0* m_p;  // src: GUESS (confidence: low)
};
// The path of the source file, passed on for tracking.
// src: GUESS (confidence: low) [0x0093e228]
extern const char g_szFile_004e4390[];
// The engine's tagged operator new.
// src: SDK [0x0045e0a0]
void* operator new(size_t uiSize, int iPool, const char* szFile, int iLine, int iTag, int iFlags);
// The manager of everything that is loaded from files.
// src: GUESS (confidence: low)
class Manager_004e4390
{
public:
    // src: GUESS (confidence: low) [0x00844730]
    Manager_004e4390(int iMode);
    // src: GUESS (confidence: low) [0x00492fd0]
    static Manager_004e4390* GetOrCreate();
    // src: GUESS (confidence: low) [0x00844ff0]
    ResourceRef_008404e0 Load_008404e0(int iKind, const char* szName, int iA, int iB);
    // src: GUESS (confidence: low) [0x008449a0]
    void Forget_008404e0(Resource_008404e0* pkResource, int iMode, float fTime);
    // src: GUESS (confidence: low) [0x00b4a3c0]
    static Manager_004e4390* ms_pInstance;
    char m_acData[0x17c];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline Manager_004e4390* GetManager_008404e0()
{
    if (Manager_004e4390::ms_pInstance == 0)
        Manager_004e4390::ms_pInstance = new (1, g_szFile_004e4390, 0x22, 2, 0) Manager_004e4390(0);
    return Manager_004e4390::ms_pInstance;
}
// src: GUESS (confidence: low) [0x00847730]
ResourceRef_008404e0 LoadPicture_008404e0(const char* szName, int iA, int iB);

// An asset: its meshes, pictures, animations and so on.
// src: GUESS (confidence: low)
class Target_008404e0
{
public:
    // src: GUESS (confidence: low)
    virtual void V00();
    // src: GUESS (confidence: low)
    virtual void V01();
    // src: GUESS (confidence: low)
    virtual void Add(ResourceRef_008404e0 kFile, const char* szName, int iIndex);
    // src: GUESS (confidence: low)
    virtual void V03();
    // src: GUESS (confidence: low)
    virtual void V04();
    // src: GUESS (confidence: low)
    virtual void V05();
    // src: GUESS (confidence: low)
    virtual void V06();
    // src: GUESS (confidence: low)
    virtual void V07();
    // src: GUESS (confidence: low)
    virtual void V08();
    // src: GUESS (confidence: low)
    virtual void V09();
    // src: GUESS (confidence: low)
    virtual void V0a();
    // src: GUESS (confidence: low)
    virtual void V0b();
    // src: GUESS (confidence: low)
    virtual void V0c();
    // src: GUESS (confidence: low)
    virtual void V0d();
    // src: GUESS (confidence: low)
    virtual void V0e();
    // src: GUESS (confidence: low)
    virtual void V0f();
    // src: GUESS (confidence: low)
    virtual void V10();
    // src: GUESS (confidence: low)
    virtual void V11();
    // src: GUESS (confidence: low)
    virtual unsigned int GetCount(int iKind);
    // src: GUESS (confidence: low) [0x008558a0]
    bool SetTexture_008558a0(unsigned int uiModel, int iState, unsigned int uiPicture);
    // src: GUESS (confidence: low) [0x00856fe0]
    void Finish_00856fe0();
};
// src: GUESS (confidence: low)
class Unk_008ed270
{
public:
    // src: GUESS (confidence: low) [0x00852d20]
    int FindIndex(const char* szName);
};
// src: GUESS (confidence: low)
class Animations_0083ded0
{
public:
    // src: GUESS (confidence: low) [0x00852dd0]
    int GetId(unsigned int uiIndex) const;
};
// src: GUESS (confidence: low) [0x0083ddd0]
void SetValues_0083ded0(Animations_0083ded0* pSet, int iId, int iFirst, int iSecond, const char* szName);
// src: GUESS (confidence: low) [0x0083de40]
void Finish_0083ded0(Animations_0083ded0* pSet, unsigned int uiIndex);
// src: GUESS (confidence: low)
class List_00852ef0
{
public:
    // src: GUESS (confidence: low) [0x00852cd0]
    void* GetSlotValue(unsigned int uiSlot) const;
};
// src: GUESS (confidence: low)
class Target_0083e9c0;
// src: GUESS (confidence: low)
class String_0083e9c0;
// src: GUESS (confidence: low) [0x0083e9c0]
bool CreateFromPicture_0083e9c0(Target_0083e9c0* pkTarget, const String_0083e9c0& strFile, const void* pFlags, int iResult);
// src: GUESS (confidence: low)
struct ItemList_008589b0;
// src: GUESS (confidence: low) [0x00848e60]
bool HasItems_008589b0(void* pData);
// src: GUESS (confidence: low) [0x009201b0]
ItemList_008589b0* GetItems_008589b0(void* pData);

// The head of a Granny file.
// src: GUESS (confidence: low)
struct FileHead_008404e0
{
    char m_ac00[0x24];           // src: GUESS (confidence: low)
    unsigned int m_uiKind : 28;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct File_008404e0
{
    int m_i00;                    // src: GUESS (confidence: low)
    FileHead_008404e0* m_pkHead;  // src: GUESS (confidence: low)
};
// src: LIB
struct granny_data_type_definition;
// The game's functions keep these on 8-byte boundaries.
// src: LIB
struct __declspec(align(8)) granny_variant
{
    granny_data_type_definition* Type;  // src: LIB
    void* Object;                       // src: LIB
};
// src: GUESS (confidence: low) [0x0091f970]
void GetContent_0091f970(void* pFile, granny_variant* pkOut);
// src: GUESS (confidence: low)
struct Reader_0083f100;
// src: GUESS (confidence: low) [0x0083f240]
void ReadGroups_0083f240(granny_variant* pkVariant, Reader_0083f100* pkReader);
// Finds the names of the source files in a Granny file.
// src: GUESS (confidence: low)
struct NameReader_008404e0
{
    // src: GUESS (confidence: low)
    __forceinline NameReader_008404e0(Target_008404e0* pkTarget, int iFile)
        : m_iFile(iFile), m_i04(0), m_i08(0), m_pkTarget(pkTarget),
          m_pszLast(0)
    {
        m_pkItems = GetItems_008589b0(((const List_00852ef0*)pkTarget)->GetSlotValue(iFile));
    }
    int m_iFile;                  // src: GUESS (confidence: low)
    int m_i04;                    // src: GUESS (confidence: low)
    int m_i08;                    // src: GUESS (confidence: low)
    Target_008404e0* m_pkTarget;  // src: GUESS (confidence: low)
    ItemList_008589b0* m_pkItems; // src: GUESS (confidence: low)
    const char** m_pszLast;       // src: GUESS (confidence: low)
};
// A job that reads a file.
// src: GUESS (confidence: low)
struct Item_00863b80
{
    int m_aiPad00[4];              // src: GUESS (confidence: low)
    Item_00863b80* m_pNextFree;    // src: GUESS (confidence: low)
    Resource_008404e0* m_pObject;  // src: GUESS (confidence: low)
    void* m_18;                    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00863ae0]
Item_00863b80* NewItem_00863ae0(const void* pFile, void* pTarget);
// src: GUESS (confidence: low) [0x00863b80]
void FreeItem_00863b80(Item_00863b80* pItem);
// src: GUESS (confidence: low)
class FJobSetImpl
{
public:
    // src: GUESS (confidence: low) [0x00468f70]
    FJobSetImpl();
    // src: GUESS (confidence: low) [0x00468f80]
    ~FJobSetImpl();
    // src: GUESS (confidence: low) [0x00468fa0]
    void AddJob(void* pJob, const char* szName, int iMode);
    // src: GUESS (confidence: low) [0x00468fc0]
    void Wait();
    void* m_p;  // src: GUESS (confidence: low)
};
// Told about files that couldn't be read.
// src: GUESS (confidence: low)
class Listener_008404e0
{
public:
    // src: GUESS (confidence: low)
    virtual void OnMissing(const char* szFile);
};
// src: GUESS (confidence: low)
class Options_008404e0
{
public:
    // src: GUESS (confidence: low)
    virtual void V0();
    // src: GUESS (confidence: low)
    virtual void V1();
    // src: GUESS (confidence: low)
    virtual void V2();
    // src: GUESS (confidence: low)
    virtual Target_008404e0* MakeTarget();
    int m_ai04[3];                      // src: GUESS (confidence: low)
    Filter_00841170* m_pkFilter;        // src: GUESS (confidence: low)
    Listener_008404e0* m_pkListener;    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Cache_008404e0
{
public:
    // src: GUESS (confidence: low)
    virtual void V0();
    // src: GUESS (confidence: low)
    virtual void V1();
    // src: GUESS (confidence: low)
    virtual void V2();
    // src: GUESS (confidence: low)
    virtual void V3();
    // src: GUESS (confidence: low)
    virtual Target_008404e0* MakeTarget();
};
// src: GUESS (confidence: low) [0x05de5dd8]
extern Cache_008404e0* g_pCache_008404e0;
// src: GUESS (confidence: low)
class Errors_00841170
{
public:
    // src: GUESS (confidence: low) [0x007da720]
    void Report(int iKind, const char* szText);
};
// A text that the function gives back by hand, in one of two ways.
// src: GUESS (confidence: low)
struct HandText_008404e0 : public FStringA
{
    // src: GUESS (confidence: low)
    __forceinline HandText_008404e0() { m_pszData = (char*)SaveString_0083fce0::GetInitData() + 0x0c; }
    // src: GUESS (confidence: low)
    __forceinline void Release() { ((FStringRef_0040a6b0*)this)->Release(); }
    // src: GUESS (confidence: low)
    __forceinline void Free() { ((SaveString_0083fce0*)this)->~SaveString_0083fce0(); }
    // src: GUESS (confidence: low)
    __forceinline const char* c_str() const { return m_pszData; }
};
// src: GUESS (confidence: low) [0x0045e5d0]
SaveString_0083fce0 Format_008404e0(int iKind, const char* szFormat, ...);
// The same room as FixedBuffer_0045da80, made in line.
// src: GUESS (confidence: low)
struct Room_008404e0
{
    // src: GUESS (confidence: low)
    __forceinline Room_008404e0(SaveString_0083fce0& strOwner)
    {
        m_sReferences = 0;
        m_sNoFree = 1;
        m_iSize = 0x104;
        m_iLength = 0;
        m_acData[0] = 0;
        ((HandText_008404e0&)strOwner).Free();
        strOwner.m_pszData = m_acData;
    }
    int m_iSize;            // src: GUESS (confidence: low)
    int m_iLength;          // src: GUESS (confidence: low)
    short m_sReferences;    // src: GUESS (confidence: low)
    short m_sNoFree;        // src: GUESS (confidence: low)
    char m_acData[0x104];   // src: GUESS (confidence: low)
};
// No kinds at all.
// src: GUESS (confidence: low)
struct NoKinds_008404e0
{
    // src: GUESS (confidence: low)
    __forceinline NoKinds_008404e0() : m_piFirst(0), m_piLast(0), m_piEnd(0) {}
    int m_i00;       // src: GUESS (confidence: low)
    int* m_piFirst;  // src: GUESS (confidence: low)
    int* m_piLast;   // src: GUESS (confidence: low)
    int* m_piEnd;    // src: GUESS (confidence: low)
};

// Reads a text of numbers with commas between them.
// src: GUESS (confidence: low) [0x0083ec60]
static __declspec(noinline) void ReadStates_0083ec60(const char* szText, States_008404e0& kStates)
{
    SaveString_0083fce0 strText;
    FixedBuffer_00466be0 kTextBuffer((Text_00466be0&)strText);
    strText = szText;
    const int iLength = strText.GetLength();
    if (iLength > 0)
    {
        int iFrom = 0;
        SaveString_0083fce0 strNumber;
        FixedBuffer_0045d690 kNumberBuffer((Text_0045d690&)strNumber);
        int iEnd;
        do
        {
            iEnd = strText.FStringA::Find(',', iFrom);
            if (iEnd < 0)
                iEnd = iLength;
            ((const String_0045eb70&)strText).Tokenize((String_0045eb70*)&strNumber, &iFrom, (char)(iEnd - 1));
            kStates.push_back(atoi(strNumber.c_str()));
            iFrom = iEnd + 1;
        } while (iEnd < iLength);
    }
}

// src: EXE [0x009c8e58]
extern const char g_szModel_009c8e58[];
// src: EXE [0x009c8e60]
extern const char g_szState_009c8e60[];
// Hangs a picture on the model that an element names, for the states that it lists.
// src: GUESS (confidence: low) [0x0083ef80]
static __declspec(noinline) void AddPicture_0083ef80(const Element_0083fce0* pkElement, Target_008404e0* pkTarget,
                                                     unsigned int uiPicture)
{
    SaveString_0083fce0 strModel;
    FixedBuffer_0045da80 kModelBuffer((Text_0045da80&)strModel);
    if (((const XmlNode_004e53a0*)pkElement)->GetAttribute((String_004e53a0&)strModel, g_szModel_009c8e58, 5))
    {
        const int iModel = ((Unk_008ed270*)pkTarget)->FindIndex(strModel.c_str());
        SaveString_0083fce0 strStates;
        FixedBuffer_0045da80 kStatesBuffer((Text_0045da80&)strStates);
        if (((const XmlNode_004e53a0*)pkElement)->GetAttribute((String_004e53a0&)strStates, g_szState_009c8e60, 5))
        {
            States_008404e0 kStates;
            ReadStates_0083ec60(strStates.c_str(), kStates);
            if (kStates.m_uiCurrSize == 0)
                pkTarget->SetTexture_008558a0(iModel, 0, uiPicture);
            else
            {
                const unsigned int uiStates = kStates.m_uiCurrSize;
                for (unsigned int ui = 0; ui < uiStates; ++ui)
                    pkTarget->SetTexture_008558a0(iModel, kStates[ui], uiPicture);
            }
        }
        else
            pkTarget->SetTexture_008558a0(iModel, 0, uiPicture);
    }
}

// src: GUESS (confidence: low)
class Loader_008404e0
{
public:
    // src: GUESS (confidence: low)
    virtual void V0();
    // src: GUESS (confidence: low)
    virtual void V1();
    // src: GUESS (confidence: low) [0x008404e0]
    virtual Target_008404e0* Load(const char* szFile, unsigned int uiFlags, Options_008404e0* pkOptions);
    // src: GUESS (confidence: low)
    virtual Target_008404e0* Draft_008404e0(const char* szFile, unsigned int uiFlags, Options_008404e0* pkOptions);
    // src: GUESS (confidence: low) [0x0083ded0]
    bool LoadAnimations(Target_008404e0* pkTarget, const HandText_008404e0& strFile, const NoKinds_008404e0& kKinds, int iZero, unsigned int uiFlags);
    int m_ai04[2];                 // src: GUESS (confidence: low)
    Errors_00841170* m_pkErrors;   // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low) [0x008404e0]
Target_008404e0* Loader_008404e0::Draft_008404e0(const char* szFile, unsigned int uiFlags, Options_008404e0* pkOptions)
{
    HandText_008404e0 strFile;
    FixedBuffer_0045da80 kFileBuffer((Text_0045da80&)strFile);
    (SaveString_0083fce0&)strFile = szFile;
    HandText_008404e0 strExtension;
    FixedBuffer_0045da80 kExtensionBuffer((Text_0045da80&)strExtension);
    ((const FStringRef_0045ecf0&)strFile).GetExtension((FStringRef_0045ecf0*)&strExtension, '\\');
    Filter_00841170* pkFilter = 0;
    Listener_008404e0* pkListener = 0;
    if (pkOptions)
    {
        pkListener = pkOptions->m_pkListener;
        pkFilter = pkOptions->m_pkFilter;
    }
    Target_008404e0* pkTarget;
    if (IsModel((const SaveString_0083fce0&)strExtension))
    {
        if (pkFilter && !pkFilter->Accepts(strFile.c_str()))
        {
            AlwaysFalse_007f35a0(2, g_szRejected_009c8f04, strFile.c_str());
            strExtension.Release();
            strFile.Release();
            return 0;
        }
        Target_008404e0* pkOne = pkOptions ? pkOptions->MakeTarget() : g_pCache_008404e0->MakeTarget();
        if (!LoadAnimations(pkOne, strFile, NoKinds_008404e0(), 0, uiFlags) && pkListener)
            pkListener->OnMissing(strFile.c_str());
        pkTarget = pkOne;
    }
    else
    {
        ResourceRef_008404e0 kResource = GetManager_008404e0()->Load_008404e0(9, szFile, 0, 0);
        if (!kResource.m_p)
        {
            m_pkErrors->Report(0, Format_008404e0(1, "Error parsing %s, in FGrannyAssetResource::LoadGrannyAsset", szFile).c_str());
            if (pkListener)
                pkListener->OnMissing(szFile);
            goto Failed;
        }
        const Finder_0082c630* pkDocument = 0;
        kResource.m_p->GetReader(&pkDocument, 0);
        if (uiFlags & 2)
            Manager_004e4390::GetOrCreate()->Forget_008404e0(kResource.m_p, 1, 0.0f);
        Elements_0083fce0 kElements;
        CollectFiles_0083fc50(pkDocument, (List_0083fc50*)&kElements);
        Target_008404e0* pkAsset = pkOptions ? pkOptions->MakeTarget() : g_pCache_008404e0->MakeTarget();
        SaveString_0083fce0 strPath;
        FixedBuffer_0045da80 kPathBuffer((Text_0045da80&)strPath);
        SaveString_0083fce0 strKind;
        FixedBuffer_0045da80 kKindBuffer((Text_0045da80&)strKind);
        Kinds_0083fce0 kKinds;
        if (kElements.Size() != 0)
            kKinds.Reserve_00856800(8);
        Element_0083fce0* pk = kElements.begin();
        Element_0083fce0* const pkEnd = kElements.end();
        for (; pk != pkEnd; ++pk)
        {
            if (!ReadAttribute(pk, g_szFile_009c8f4c, 4, strPath))
                continue;
            ((const FStringRef_0045ecf0&)strPath).GetExtension((FStringRef_0045ecf0*)&strKind, '\\');
            if (!IsPicture(strKind))
                break;
            if (pkFilter && !pkFilter->AcceptsPicture(strPath.c_str()))
            {
                AlwaysFalse_007f35a0(2, g_szRejected_009c8f54, strPath.c_str());
                continue;
            }
            const bool bMissing = LoadPicture_008404e0(strPath.c_str(), uiFlags & ~3, 0).m_p == 0;
            if (bMissing && pkListener)
                pkListener->OnMissing(strPath.c_str());
        }
        ShortList_008404e0<Item_00863b80*, Elem_0083e5b0, 512> kJobs;
        FJobSetImpl kJobSet;
        Element_0083fce0* pkModel = pk;
        for (; pk != pkEnd; ++pk)
        {
            if (!ReadAttribute(pk, g_szFile_009c8f60, 4, strPath))
                continue;
            ((const FStringRef_0045ecf0&)strPath).GetExtension((FStringRef_0045ecf0*)&strKind, '\\');
            if (!IsModel(strKind))
                break;
            if (pkFilter && !pkFilter->Accepts(strPath.c_str()))
                continue;
            kKinds.clear();
            SaveString_0083fce0 strKinds;
            FixedBuffer_0045da80 kKindsBuffer((Text_0045da80&)strKinds);
            if (ReadAttribute(pk, g_szKinds_009c8f68, 2, strKinds))
                ReadKinds_0083f9f0(strKinds.c_str(), kKinds);
            if (!AcceptsAny_0083da70(kKinds, pkFilter))
                AlwaysFalse_007f35a0(2, g_szRejected_009c8f6c, strPath.c_str());
            else
            {
                kJobs.push_back(NewItem_00863ae0(pk, pkAsset));
                kJobSet.AddJob(kJobs.back(), "GR2Load", 0);
            }
        }
        kJobSet.Wait();
        unsigned int uiJob = 0;
        for (; pkModel != pk; ++pkModel)
        {
            ReadAttribute(pkModel, g_szFile_009c8f80, 4, strPath);
            Item_00863b80* pkItem = kJobs[uiJob++];
            ResourceRef_008404e0 kFile(pkItem->m_pObject);
            if (kFile.m_p)
            {
                kKinds.clear();
                SaveString_0083fce0 strKinds;
                Room_008404e0 kKindsBuffer(strKinds);
                if (ReadAttribute(pkModel, g_szKinds_009c8f88, 2, strKinds))
                    ReadKinds_0083f9f0(strKinds.c_str(), kKinds);
                const unsigned int uiOld = pkAsset->GetCount(3);
                pkAsset->Add(kFile, strPath.c_str(), -1);
                const unsigned int uiNew = pkAsset->GetCount(3);
                for (unsigned int ui = uiOld; ui < uiNew; ++ui)
                {
                    const int iId = ((const Animations_0083ded0*)pkAsset)->GetId(ui);
                    SetValues_0083ded0((Animations_0083ded0*)pkAsset, iId, (int)&kKinds, 0, strPath.c_str());
                    Finish_0083ded0((Animations_0083ded0*)pkAsset, ui);
                }
            }
            else if (pkListener)
                pkListener->OnMissing(strPath.c_str());
            else
                AlwaysFalse_007f35a0(0, "A granny file named: %s failed to load", strPath.c_str());
            FreeItem_00863b80(pkItem);
        }
        for (; pk != pkEnd; ++pk)
        {
            if (!ReadAttribute(pk, g_szFile_009c8fb4, 4, strPath))
                continue;
            int iPicture = -1;
            if (CreateFromPicture_0083e9c0((Target_0083e9c0*)pkAsset, (const String_0083e9c0&)strPath, (const void*)uiFlags, (int)&iPicture))
                AddPicture_0083ef80(pk, pkAsset, iPicture);
            else if (pkListener)
                pkListener->OnMissing(strPath.c_str());
        }
        pkTarget = pkAsset;
        const int iFiles = pkTarget->GetCount(0);
        for (int i = 0; i < iFiles; ++i)
        {
            void* pFile = ((const List_00852ef0*)pkTarget)->GetSlotValue(i);
            if (HasItems_008589b0(pFile) && ((File_008404e0*)pFile)->m_pkHead->m_uiKind <= 6)
            {
                granny_variant kContent;
                GetContent_0091f970(pFile, &kContent);
                NameReader_008404e0 kReader(pkTarget, i);
                ReadGroups_0083f240(&kContent, (Reader_0083f100*)&kReader);
            }
        }
        pkTarget->Finish_00856fe0();
    }
    strExtension.Free();
    strFile.Free();
    return pkTarget;
Failed:
    strExtension.Free();
    strFile.Free();
    return 0;
}
#pragma comment(linker, "/include:?Draft_008404e0@Loader_008404e0@@UAEPAVTarget_008404e0@@PBDIPAVOptions_008404e0@@@Z")
