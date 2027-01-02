// c5d-cflags: -/EHsc +/GS- +/Oy-
// c5d-review: noalias on the map's look-up, and the map's element and traits as classes of our own: as in f_00408740.cpp.
// Runs the actions that a mod has for the creation of its user data: looks them up in the mods database and hands them to the
// handlers. Tells whether all of them succeeded.
#include <string>
#include <string.h>
#include <unordered_map>
#include "Database/Connection.h"
#include "Database/Results.h"

// src: LIB (Visual C++ 2008 SP1 <functional>)
class StringHash_0040a510
{
public:
    // src: LIB [0x0040a510]
    size_t operator()(const std::string& strKey) const;
};

// src: GUESS (confidence: low)
class Mods_007b46f0;

// What a handler gets to know about an action.
// src: GUESS (confidence: medium)
struct ModAction_00408d50
{
    // src: GUESS (confidence: low)
    ModAction_00408d50(const char* szModID, int iVersion, const char* szParam)
        : m_szModID(szModID), m_szParam(szParam), m_iVersion(iVersion)
    {
    }

    const char* m_szModID;      // +0x00, src: GUESS (confidence: high)
    const char* m_szParam;      // +0x04, src: GUESS (confidence: high)
    int m_iVersion;             // +0x08, src: GUESS (confidence: high)
};

// src: GUESS (confidence: medium)
class ModActionHandler_00408d50
{
public:
    // src: GUESS (confidence: medium)
    virtual bool Run(Mods_007b46f0* pMods, const char* szEvent, const ModAction_00408d50& kAction) = 0;
};

// The function to call. The name is that of f_004086f0.cpp, which has the library's functions for the buckets.
// src: GUESS (confidence: low)
class BucketAction_004086f0;
// An element of the map: what std::pair<const std::string, BucketAction_004086f0*> is in the original. This class and the next one
// only keep the names of the library's functions short enough for the assembler.
// src: GUESS (confidence: low)
struct Item_00409890
{
    // src: LIB
    Item_00409890(const std::string& strKey, BucketAction_004086f0* pkAction) : first(strKey), second(pkAction) {}
    const std::string first;        // src: LIB
    BucketAction_004086f0* second;  // src: LIB
};
// What the library's hash table has to know about the map, as std::tr1::_Umap_traits tells it.
// src: GUESS (confidence: low)
class Traits_00409890 : public std::_Container_base
{
public:
    typedef std::string key_type;  // src: LIB
    typedef Item_00409890 value_type;  // src: LIB
    typedef stdext::_Hash_compare<std::string, StringHash_0040a510, std::equal_to<std::string> > key_compare;  // src: LIB
    typedef std::allocator<Item_00409890> allocator_type;  // src: LIB
    typedef allocator_type::pointer _ITptr;     // src: LIB
    typedef allocator_type::reference _IReft;   // src: LIB
    enum { _Multi = false };  // src: LIB
    // src: LIB
    class value_compare;
    // src: LIB
    Traits_00409890() : comp() {}
    // src: LIB
    Traits_00409890(const key_compare& kCompare) : comp(kCompare) {}
    // src: LIB
    static const std::string& _Kfn(const Item_00409890& kEntry) { return kEntry.first; }
    key_compare comp;  // src: LIB
};
// The handlers by name, a map like that of f_00409890.cpp, which has the library's _Insert.
typedef stdext::_Hash<Traits_00409890> Hash_00409890;
// src: LIB [0x00409890]
template <>
Hash_00409890::_Pairib Hash_00409890::_Insert(const value_type& kValue, iterator itWhere);
// The map itself, with the library's lower_bound, which f_004096f0.cpp has: gives the element with a key, or the end.
// src: GUESS (confidence: low)
class Map_00409890 : public Hash_00409890
{
public:
    // src: LIB [0x004096f0]
    __declspec(noalias) iterator __stdcall FindItem(const std::string& strKey);
};
// src: GUESS (confidence: low)
class Handlers_00408d50 : public Map_00409890
{
public:
    // src: LIB (the map's operator[])
    __forceinline BucketAction_004086f0*& Get(const std::string& strKey)
    {
        iterator itWhere = FindItem(strKey);
        if (itWhere == end())
            itWhere = insert(value_type(strKey, 0)).first;
        return itWhere->second;
    }
};

// src: GUESS (confidence: low)
class Mods_007b46f0
{
public:
    // Runs the actions of one mod for the event "OnCreateModUserData".
    // src: GUESS (confidence: medium) [0x00408d50]
    static bool __stdcall CreateUserData(Mods_007b46f0* pMods, const char* szModID, int iVersion);

    char m_ac00[0x3c];                  // src: GUESS (confidence: low)
    Database::Connection m_db;          // +0x3c, src: GUESS (confidence: medium)
    Database::Results m_kResults;       // +0xb8, src: GUESS (confidence: medium)
    Handlers_00408d50 m_kHandlers;  // +0xf8, src: GUESS (confidence: medium)
};
// "OnCreateModUserData"
extern const char g_szEvent_00a159d0[];  // src: EXE [0x00a159d0]

bool __stdcall Mods_007b46f0::CreateUserData(Mods_007b46f0* pMods, const char* szModID, int iVersion)
{
    bool bSuccess = true;
    Database::Results kResults(0);
    if (pMods->m_db.Execute(kResults, "SELECT ModID, Mods.Version, ModActions.Action, ModActions.Param1 from ModActions natural join Mods where Location = ? and Mods.Installed = 1 and Mods.ModID = ? and Mods.Version = ?", -1))
    {
        kResults.Bind(1, g_szEvent_00a159d0, -1, false);
        kResults.Bind(2, szModID, -1, false);
        kResults.Bind(3, iVersion);
        // The original also takes the values from the other query, not from the one it steps through.
        while (kResults.Step())
        {
            ModAction_00408d50 kAction(pMods->m_kResults.GetText(0), pMods->m_kResults.GetInt(1), pMods->m_kResults.GetText(3));
            std::string strAction(pMods->m_kResults.GetText(2));
            ModActionHandler_00408d50* pHandler = (ModActionHandler_00408d50*)pMods->m_kHandlers.Get(strAction);
            if (pHandler)
                bSuccess &= pHandler->Run(pMods, g_szEvent_00a159d0, kAction);
        }
    }
    return bSuccess;
}
