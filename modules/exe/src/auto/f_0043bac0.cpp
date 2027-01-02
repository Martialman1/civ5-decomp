// c5d-cflags: -/EHsc +/GS- -/arch:SSE2
// c5d-review: __declspec(noinline) on ReadPlayer, because the original calls it.
// What the lobby of a local network does when another machine wants to connect: it checks the session's key, or asks the
// session, and says whether to let it in. (The same function for Steam is in f_00435e10.cpp.)
#include <stdlib.h>
#include <string.h>
#include <hash_map>
#include "FSmallObjectAllocator.h"

// FireWorks' operator new: small blocks come from its own allocator.
// src: GUESS (confidence: low)
__forceinline void* Allocate_00433b60(size_t uiSize)
{
    FSmallObjectAllocator* pkAllocator = GetSmallObjectAllocator(1);
    void* pBlock;
    if (!pkAllocator || pkAllocator->m_bDisabled || !pkAllocator->GetAllocatorForSize(uiSize)
        || !(pBlock = pkAllocator->Allocate(uiSize)))
        pBlock = malloc(uiSize);
    return pBlock;
}

// Gives a block back to the small-block allocator; false if it isn't one of its blocks.
// src: GUESS (confidence: low) [0x0045dc20]
bool TryFreeSmallObject_0045dc20(void* pBlock);
// src: GUESS (confidence: low)
inline void Free_00433b60(void* pBlock)
{
    if (!TryFreeSmallObject_0045dc20(pBlock))
        free(pBlock);
}

// src: GUESS (confidence: low)
class FILogFile
{
public:
    virtual void v00();                             // src: GUESS (confidence: low)
    virtual void Msg(const char* szFormat, ...);  // src: GUESS (confidence: low)
};
// src: SDK
class FLogFileMgr
{
public:
    virtual void v00();  // src: GUESS (confidence: low)
    virtual void v01();  // src: GUESS (confidence: low)
    virtual void v02();  // src: GUESS (confidence: low)
    virtual FILogFile* GetLog(const char* szName, int iFlags, int iUnknown);  // src: SDK
    virtual void v04();  // src: GUESS (confidence: low)
    virtual void v05();  // src: GUESS (confidence: low)
    virtual void v06();  // src: GUESS (confidence: low)
    virtual bool IsLogging();  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x060274f4]
extern "C" FLogFileMgr* s_pLogFileMgr;
// src: GUESS (confidence: low)
static inline FILogFile* GetNetConnectionLog_00433b60()
{
    FLogFileMgr* pkLogFileMgr = s_pLogFileMgr;
    if (pkLogFileMgr && pkLogFileMgr->IsLogging())
        return pkLogFileMgr->GetLog("net_connection_debug.log", 0, 0);
    return 0;
}

// What streams have in common.
// src: GUESS (confidence: low)
class StreamBase_00433b60
{
public:
    // src: GUESS (confidence: low)
    StreamBase_00433b60() : m_b04(true), m_i08(1), m_i0c(0), m_i10(0) {}
    virtual void v00();  // src: GUESS (confidence: low)

    bool m_b04;  // src: GUESS (confidence: low)
    int m_i08;   // src: GUESS (confidence: low)
    int m_i0c;   // src: GUESS (confidence: low)
    int m_i10;   // src: GUESS (confidence: low)
};
// A stream in memory.
// src: GUESS (confidence: low) [0x00a1b438]
class Stream_00424040 : public StreamBase_00433b60
{
public:
    // src: GUESS (confidence: low)
    __forceinline Stream_00424040()
        : m_pcData(0), m_i18(0), m_i1c(0), m_i20(0), m_bOwned(true), m_b25(false), m_i28(2), m_i2c(0)
    {
    }
    virtual void v00();  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline ~Stream_00424040()
    {
        if (m_bOwned)
            Free_00433b60(m_pcData);
    }
    // Reads 8 bytes.
    // src: GUESS (confidence: low) [0x004293c0]
    Stream_00424040& operator>>(unsigned __int64& ullValue);
    // src: GUESS (confidence: low) [0x004795d0]
    void Read32(void* pValue);

    char* m_pcData;   // src: GUESS (confidence: low)
    int m_i18;        // src: GUESS (confidence: low)
    int m_i1c;        // src: GUESS (confidence: low)
    int m_i20;        // src: GUESS (confidence: low)
    bool m_bOwned;    // src: GUESS (confidence: low)
    bool m_b25;       // src: GUESS (confidence: low)
    int m_i28;        // src: GUESS (confidence: low)
    int m_i2c;        // src: GUESS (confidence: low)
};
// One that reads data that is elsewhere.
// src: GUESS (confidence: low)
class InputStream_00433b60
{
public:
    // src: GUESS (confidence: low) [0x0047e320]
    InputStream_00433b60(int iSize, const char* pcData);
    // src: GUESS (confidence: low) [0x0047e450]
    ~InputStream_00433b60();
    // src: GUESS (confidence: low)
    Stream_00424040& GetStream() { return *(Stream_00424040*)this; }
    // src: GUESS (confidence: low)
    static __forceinline void* operator new(size_t uiSize) { return Allocate_00433b60(uiSize); }
    // src: GUESS (confidence: low)
    static void operator delete(void*) {}

    int m_ai00[12];  // src: GUESS (confidence: low)
};

// What a player looks like to the others: a number and 64 bytes.
// src: GUESS (confidence: low)
struct PlayerData_00424040
{
    // src: GUESS (confidence: low)
    PlayerData_00424040()
    {
        memset(m_acData, 0, sizeof(m_acData));
        m_iID = -1;
    }
    // src: GUESS (confidence: low)
    static __forceinline void* operator new(size_t uiSize) { return Allocate_00433b60(uiSize); }
    // src: GUESS (confidence: low)
    static void operator delete(void*) {}

    int m_iID;          // src: GUESS (confidence: low)
    char m_acData[64];  // src: GUESS (confidence: low)
};
// Reads 64 bytes.
// src: GUESS (confidence: low) [0x0043bb20]
Stream_00424040& operator>>(Stream_00424040& kStream, char (&acData)[64]);
// The stream's virtual functions.
// src: GUESS (confidence: low)
class StreamCalls_0043bac0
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
    virtual unsigned int GetSize();  // src: GUESS (confidence: low)
};
// Reads what a player looks like, if the stream holds that much.
// src: GUESS (confidence: low) [0x0043bac0]
__declspec(noinline) void ReadPlayer_0043bac0(PlayerData_00424040* pkData, Stream_00424040& kStream)
{
    if (((StreamCalls_0043bac0&)kStream).GetSize() >= sizeof(PlayerData_00424040))
    {
        kStream.Read32(&pkData->m_iID);
        kStream >> pkData->m_acData;
    }
}

// The network session, with what this file needs of it.
// src: GUESS (confidence: low)
class Session_00433b60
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
    // Whether a player may join; the answer for it goes into the stream.
    // src: GUESS (confidence: low)
    virtual bool CheckPlayer(PlayerData_00424040* pkData, Stream_00424040* pkStream,
                             Stream_00424040* pkAnswer);  // src: GUESS (confidence: low)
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
    virtual bool ChecksPlayers();  // src: GUESS (confidence: low)
    virtual void v50();  // src: GUESS (confidence: low)
    virtual void v51();  // src: GUESS (confidence: low)
    virtual void v52();  // src: GUESS (confidence: low)
    virtual void v53();  // src: GUESS (confidence: low)
    virtual void v54();  // src: GUESS (confidence: low)
    virtual void v55();  // src: GUESS (confidence: low)
    virtual void v56();  // src: GUESS (confidence: low)
    virtual void v57();  // src: GUESS (confidence: low)
    virtual void v58();  // src: GUESS (confidence: low)
    virtual void v59();  // src: GUESS (confidence: low)
    virtual void v60();  // src: GUESS (confidence: low)
    virtual void v61();  // src: GUESS (confidence: low)
    virtual void v62();  // src: GUESS (confidence: low)
    virtual void v63();  // src: GUESS (confidence: low)
    virtual void v64();  // src: GUESS (confidence: low)
    virtual void v65();  // src: GUESS (confidence: low)
    virtual void v66();  // src: GUESS (confidence: low)
    virtual void v67();  // src: GUESS (confidence: low)
    virtual void v68();  // src: GUESS (confidence: low)
    virtual void v69();  // src: GUESS (confidence: low)
    virtual void v70();  // src: GUESS (confidence: low)
    virtual void v71();  // src: GUESS (confidence: low)
    virtual void v72();  // src: GUESS (confidence: low)
    virtual void v73();  // src: GUESS (confidence: low)
    virtual void v74();  // src: GUESS (confidence: low)
    virtual void v75();  // src: GUESS (confidence: low)
    virtual void v76();  // src: GUESS (confidence: low)
    virtual void v77();  // src: GUESS (confidence: low)
    virtual void v78();  // src: GUESS (confidence: low)
    virtual void v79();  // src: GUESS (confidence: low)
    virtual int GetSessionKey();  // src: GUESS (confidence: low)
};
// A map from an int to a pointer; the item type is a stand-in, since the maps share their code.
// src: GUESS (confidence: low)
struct Item_0043a3f0;
// src: LIB
typedef stdext::hash_map<int, Item_0043a3f0*> IntMap_00433b60;
// All sessions (see f_00422ff0.cpp).
// src: GUESS (confidence: low)
class Host_0042d3d0
{
public:
    // src: GUESS (confidence: low)
    __forceinline Session_00433b60* FindSession(int iSession)
    {
        IntMap_00433b60::iterator itSession = m_kSessions.find(iSession);
        if (itSession != m_kSessions.end())
            return (Session_00433b60*)itSession->second;
        return 0;
    }

    IntMap_00433b60 m_kSessions;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x060273e8]
extern Host_0042d3d0* g_pkHost_0042d3d0;
// src: GUESS (confidence: low)
inline Host_0042d3d0* GetHost_00433b60() { return g_pkHost_0042d3d0; }

// The lobby of a game in a local network.
// src: GUESS (confidence: low)
class FLANLobby_00433b60
{
public:
    // Another machine wants to connect: 2 if it may, 0 if not.
    // src: GUESS (confidence: low) [0x00433b60]
    int ConnectionAttempt(int iConnection, const char* pcData, unsigned int uiSize);

    int m_ai00[3];   // src: GUESS (confidence: low)
    int m_iSession;  // src: GUESS (confidence: low)
};

int FLANLobby_00433b60::ConnectionAttempt(int iConnection, const char* pcData, unsigned int uiSize)
{
    int iResult = 0;
    int iKey = 0;
    FILogFile* pkLog = GetNetConnectionLog_00433b60();
    Session_00433b60* pkSession = GetHost_00433b60()->FindSession(m_iSession);
    if (pkSession)
    {
        Stream_00424040 kAnswer;
        if (pkSession->ChecksPlayers())
        {
            if (uiSize > 4)
            {
                InputStream_00433b60* pkStream = 0;
                PlayerData_00424040* pkData = 0;
                if (pcData && uiSize)
                {
                    pkStream = new InputStream_00433b60(uiSize, pcData);
                    pkData = new PlayerData_00424040;
                    if (pkData)
                        ReadPlayer_0043bac0(pkData, pkStream->GetStream());
                }
                if (pkSession->CheckPlayer(pkData, (Stream_00424040*)pkStream, &kAnswer))
                    iResult = 2;
                Free_00433b60(pkData);
            }
            else if (pkLog)
                pkLog->Msg("FLANLobby::ConnectionAttempt, unexpectedly small connection data, %d bytes", uiSize);
        }
        else
        {
            if (uiSize == 4)
            {
                InputStream_00433b60 kStream(4, pcData);
                kStream.GetStream().Read32(&iKey);
            }
            else if (pkLog)
                pkLog->Msg("FLANLobby::ConnectionAttempt, Invalid data passed on peer connection attempt.  Expecting data size %d, got %d", 4, uiSize);
            iResult = iKey == pkSession->GetSessionKey() ? 2 : 0;
            if (iResult)
            {
                if (pkLog)
                    pkLog->Msg("FLANLobby::ConnectionAttempt, client session keys match");
            }
            else if (pkLog)
                pkLog->Msg("FLANLobby::ConnectionAttempt, client session keys *do not* match");
        }
    }
    return iResult;
}
