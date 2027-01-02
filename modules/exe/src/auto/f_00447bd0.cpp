// c5d-cflags: -/EHsc +/GS- -/arch:SSE2
// c5d-review: the exported caller only stands in for the real one; the unused aligned local gives the function the stack
// alignment it has in the original.
// Gets the name of a network session, or the user's own name if it has none.
#include <hash_map>
#include <stdlib.h>

// src: GUESS (confidence: medium) [0x0045dc20]
bool TryFreeSmallObject_0045dc20(void* pBlock);
// src: GUESS (confidence: medium) [0x060274c8]
extern char g_empty_00435a30;
// src: GUESS (confidence: medium) [0x060274bc]
extern "C" int s_kEmpty_0040a570;

// src: GUESS (confidence: medium)
class String_00422d30
{
public:
    // src: GUESS (confidence: medium) [0x00422d30]
    String_00422d30& operator=(const String_00422d30& kOther);
};
// src: GUESS (confidence: medium)
class String_0040a570
{
public:
    // src: GUESS (confidence: medium) [0x0040a570]
    String_0040a570(const String_0040a570& kOther);
    // src: GUESS (confidence: medium)
    __forceinline ~String_0040a570()
    {
        int* pkHeader = (int*)(m_pszData - 12);
        if (pkHeader && pkHeader != &s_kEmpty_0040a570 && ((short*)pkHeader)[5] == 0)
        {
            if (!TryFreeSmallObject_0045dc20(pkHeader))
                free(pkHeader);
        }
        m_pszData = &g_empty_00435a30;
    }
    char* m_pszData;  // src: GUESS (confidence: medium)
};
// src: GUESS (confidence: medium)
class String_00422650
{
public:
    // src: GUESS (confidence: low)
    String_00422650() : m_pszData(&g_empty_00435a30) {}
    // src: GUESS (confidence: medium) [0x0040a6b0]
    ~String_00422650();
    // src: GUESS (confidence: medium)
    int GetLength() const { return ((const int*)m_pszData)[-2]; }
    char* m_pszData;  // src: GUESS (confidence: medium)
};

// src: GUESS (confidence: low)
struct Item_0043a3f0;
// src: LIB
typedef stdext::hash_map<int, Item_0043a3f0*> IntMap_00447bd0;

// src: GUESS (confidence: low)
struct Name_00447bd0
{
    int m_ai00[2];            // src: GUESS (confidence: low)
    int m_i08;                // +0x08, src: GUESS (confidence: low)
    String_00422d30 m_kName;  // +0x0c, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Host_0042d3d0
{
public:
    // src: GUESS (confidence: low)
    __forceinline Name_00447bd0* FindName(int iName)
    {
        Name_00447bd0* pkFound = 0;
        IntMap_00447bd0::iterator it = m_kNames.find(iName);
        IntMap_00447bd0::iterator itEnd = m_kNames.end();
        if (it != itEnd)
            pkFound = (Name_00447bd0*)it->second;
        return pkFound;
    }
    // src: GUESS (confidence: low) [0x0043a680]
    String_0040a570 GetUserName(int iUnknown, bool bNoSteam);

    IntMap_00447bd0 m_kSessions;  // +0x00, src: GUESS (confidence: low)
    IntMap_00447bd0 m_kNames;     // +0x2c, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x060273e8]
extern Host_0042d3d0* g_pkHost_0042d3d0;
// src: GUESS (confidence: low)
inline Host_0042d3d0* GetHost_00447bd0() { return g_pkHost_0042d3d0; }

// src: GUESS (confidence: low)
class NameSource_00447bd0
{
public:
    virtual void v00();  // src: GUESS (confidence: low)
    virtual void v01();  // src: GUESS (confidence: low)
    virtual void v02();  // src: GUESS (confidence: low)
    virtual void v03();  // src: GUESS (confidence: low)
    virtual void v04();  // src: GUESS (confidence: low)
    virtual void v05();  // src: GUESS (confidence: low)
    virtual void v06();  // src: GUESS (confidence: low)
    virtual void v07();  // src: GUESS (confidence: low)
    virtual void v08();  // src: GUESS (confidence: low)
    virtual void v09();  // src: GUESS (confidence: low)
    virtual void v10();  // src: GUESS (confidence: low)
    virtual void v11();  // src: GUESS (confidence: low)
    virtual void v12();  // src: GUESS (confidence: low)
    virtual void v13();  // src: GUESS (confidence: low)
    virtual void v14();  // src: GUESS (confidence: low)
    virtual void v15();  // src: GUESS (confidence: low)
    virtual void v16();  // src: GUESS (confidence: low)
    virtual void v17();  // src: GUESS (confidence: low)
    virtual void v18();  // src: GUESS (confidence: low)
    virtual void v19();  // src: GUESS (confidence: low)
    virtual void v20();  // src: GUESS (confidence: low)
    virtual void v21();  // src: GUESS (confidence: low)
    virtual void v22();  // src: GUESS (confidence: low)
    virtual void v23();  // src: GUESS (confidence: low)
    virtual void v24();  // src: GUESS (confidence: low)
    virtual void v25();  // src: GUESS (confidence: low)
    virtual void v26();  // src: GUESS (confidence: low)
    virtual void v27();  // src: GUESS (confidence: low)
    virtual void v28();  // src: GUESS (confidence: low)
    virtual void v29();  // src: GUESS (confidence: low)
    virtual void v30();  // src: GUESS (confidence: low)
    virtual void v31();  // src: GUESS (confidence: low)
    virtual void v32();  // src: GUESS (confidence: low)
    virtual void v33();  // src: GUESS (confidence: low)
    virtual void v34();  // src: GUESS (confidence: low)
    virtual void v35();  // src: GUESS (confidence: low)
    virtual void v36();  // src: GUESS (confidence: low)
    virtual void v37();  // src: GUESS (confidence: low)
    virtual void v38();  // src: GUESS (confidence: low)
    virtual void v39();  // src: GUESS (confidence: low)
    virtual void v40();  // src: GUESS (confidence: low)
    virtual void v41();  // src: GUESS (confidence: low)
    virtual void v42();  // src: GUESS (confidence: low)
    virtual void v43();  // src: GUESS (confidence: low)
    virtual void v44();  // src: GUESS (confidence: low)
    virtual void v45();  // src: GUESS (confidence: low)
    virtual void v46();  // src: GUESS (confidence: low)
    virtual void v47();  // src: GUESS (confidence: low)
    virtual void v48();  // src: GUESS (confidence: low)
    virtual void v49();  // src: GUESS (confidence: low)
    virtual void v50();  // src: GUESS (confidence: low)
    virtual int GetKind();  // +0xcc, src: GUESS (confidence: low)
    // src: GUESS (confidence: low) [0x00447bd0]
    String_00422650 GetName();

    int m_i04;      // src: GUESS (confidence: low)
    int m_i08;      // src: GUESS (confidence: low)
    int m_iName;    // +0x0c, src: GUESS (confidence: low)
};

// src: GUESS (confidence: low) [0x00447bd0]
String_00422650 NameSource_00447bd0::GetName()
{
    __declspec(align(8)) int iUnused = 0;
    String_00422650 kName;
    Name_00447bd0* pkName = GetHost_00447bd0()->FindName(m_iName);
    if (pkName)
        *(String_00422d30*)&kName = pkName->m_kName;
    if (kName.GetLength() == 0)
    {
        int iUnknown = 0;
        if (pkName)
            iUnknown = pkName->m_i08;
        const bool bNoSteam = GetKind() != 2;
        *(String_00422d30*)&kName =
            *(const String_00422d30*)&(const String_0040a570&)g_pkHost_0042d3d0->GetUserName(iUnknown, bNoSteam);
    }
    return kName;
}

// src: GUESS (confidence: low)
__declspec(dllexport) int NameCaller_00447bd0(NameSource_00447bd0* pkSource)
{
    __declspec(align(8)) int iUnused = 0;
    return pkSource->GetName().GetLength();
}
