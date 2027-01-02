// c5d-cflags: -/EHsc +/GS- -/arch:SSE2
// c5d-review: the exported caller only stands in for the real one.
// Passes a message of a network session on to the player it is for.
#include <hash_map>

// src: GUESS (confidence: low)
struct Item_0043a3f0;
// src: LIB
typedef stdext::hash_map<int, Item_0043a3f0*> IntMap_0043cfc0;

// src: GUESS (confidence: low)
struct Message_0043cfc0
{
    int m_ai00[5];  // src: GUESS (confidence: low)
    int m_iVia;     // +0x14, src: GUESS (confidence: low)
    int m_iTo;      // +0x18, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Player_0043cfc0
{
    int m_ai00[4];      // src: GUESS (confidence: low)
    int m_iConnection;  // +0x10, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Lobby_00432250
{
public:
    // src: GUESS (confidence: low) [0x00431f90]
    int* GetSlot(int iSlot);
};

// src: GUESS (confidence: low)
class Session_0043cfc0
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
    virtual void SendNow(Message_0043cfc0* pkMessage, int iConnection, bool bReliable);  // +0x48, src: GUESS (confidence: low)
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
    virtual bool IsHost();  // +0xc4, src: GUESS (confidence: low)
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
    virtual Lobby_00432250* GetLobby();  // +0x124, src: GUESS (confidence: low)
    int m_i04;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Host_0042d3d0
{
public:
    // src: GUESS (confidence: low)
    __forceinline Session_0043cfc0* FindSession(int iSession)
    {
        Session_0043cfc0* pkFound = 0;
        IntMap_0043cfc0::iterator it = m_kSessions.find(iSession);
        if (it != m_kSessions.end())
            pkFound = (Session_0043cfc0*)it->second;
        return pkFound;
    }

    IntMap_0043cfc0 m_kSessions;  // +0x00, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x060273e8]
extern Host_0042d3d0* g_pkHost_0042d3d0;
// src: GUESS (confidence: low)
inline Host_0042d3d0* GetHost_0043cfc0() { return g_pkHost_0042d3d0; }

// src: GUESS (confidence: low)
class Registry_0043cfc0
{
public:
    // src: GUESS (confidence: low) [0x0043cfc0]
    bool PassOn(Message_0043cfc0* pkMessage, int iFrom, bool bReliable);

    int m_ai00[11];  // src: GUESS (confidence: low)
    int m_iSession;  // +0x2c, src: GUESS (confidence: low)
};

// src: GUESS (confidence: low) [0x0043cfc0]
bool Registry_0043cfc0::PassOn(Message_0043cfc0* pkMessage, int iFrom, bool bReliable)
{
    const int iTo = pkMessage->m_iTo;
    bool bDone = false;
    Session_0043cfc0* pkSession = GetHost_0043cfc0()->FindSession(m_iSession);
    if (pkSession)
    {
        if (iTo >= 0 && pkSession->IsHost())
        {
            Player_0043cfc0* pkPlayer = (Player_0043cfc0*)pkSession->GetLobby()->GetSlot(iTo);
            if (pkPlayer)
            {
                pkMessage->m_iVia = iFrom;
                pkSession->SendNow(pkMessage, pkPlayer->m_iConnection, bReliable);
            }
            bDone = true;
        }
    }
    return bDone;
}

// src: GUESS (confidence: low)
__declspec(dllexport) bool PassCaller_0043cfc0(Registry_0043cfc0* pkRegistry, Message_0043cfc0* pkMessage, int iFrom, bool bReliable)
{
    return pkRegistry->PassOn(pkMessage, iFrom, bReliable);
}
