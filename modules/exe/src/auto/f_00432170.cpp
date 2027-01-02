// c5d-cflags: -/EHsc +/GS- -/arch:SSE2
// c5d-review: the exported caller only stands in for the real one.
// Makes another player the host of a network session's lobby, or ends the session if that cannot be done.
#include <hash_map>

// src: GUESS (confidence: low)
struct Item_0043a3f0;
// src: LIB
typedef stdext::hash_map<int, Item_0043a3f0*> IntMap_00432170;

// src: GUESS (confidence: low)
class Observer_00432170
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
    virtual void OnMigrated(int iHost, int iOldHost);  // +0x4c, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Socket_00432170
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
    virtual void v51();  // src: GUESS (confidence: low)
    virtual void v52();  // src: GUESS (confidence: low)
    virtual void v53();  // src: GUESS (confidence: low)
    virtual void v54();  // src: GUESS (confidence: low)
    virtual void v55();  // src: GUESS (confidence: low)
    virtual void v56();  // src: GUESS (confidence: low)
    virtual void v57();  // src: GUESS (confidence: low)
    virtual int SetPublic(bool bPublic);  // +0xe8, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class FNetSession_004455a0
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
    virtual void Shutdown(int iReason);  // +0x70, src: GUESS (confidence: low)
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
    virtual void v80();  // src: GUESS (confidence: low)
    virtual void v81();  // src: GUESS (confidence: low)
    virtual void v82();  // src: GUESS (confidence: low)
    virtual void v83();  // src: GUESS (confidence: low)
    virtual void v84();  // src: GUESS (confidence: low)
    virtual void v85();  // src: GUESS (confidence: low)
    virtual void v86();  // src: GUESS (confidence: low)
    virtual void v87();  // src: GUESS (confidence: low)
    virtual bool CanBeHost(int iPlayer);  // +0x160, src: GUESS (confidence: low)

    int m_i04;                       // src: GUESS (confidence: low)
    int m_iSocket;                   // +0x08, src: GUESS (confidence: low)
    int m_i0c;                       // src: GUESS (confidence: low)
    Observer_00432170* m_pkObserver;  // +0x10, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Host_0042d3d0
{
public:
    // src: GUESS (confidence: low)
    __forceinline FNetSession_004455a0* FindSession(int iSession)
    {
        FNetSession_004455a0* pkFound = 0;
        IntMap_00432170::iterator it = m_kSessions.find(iSession);
        if (it != m_kSessions.end())
            pkFound = (FNetSession_004455a0*)it->second;
        return pkFound;
    }

    IntMap_00432170 m_kSessions;  // +0x00, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x060273e8]
extern Host_0042d3d0* g_pkHost_0042d3d0;
// src: GUESS (confidence: low)
inline Host_0042d3d0* GetHost_00432170() { return g_pkHost_0042d3d0; }
// src: GUESS (confidence: low)
class Table_0043a3f0
{
public:
    // src: GUESS (confidence: low) [0x0043a560]
    struct Item_0043a480* FindThird(int iSocket);
};
// src: GUESS (confidence: low)
class Lobby_004455a0
{
public:
    // src: GUESS (confidence: low) [0x00432250]
    bool IsReady();
};
// src: GUESS (confidence: low)
class Lobby_00431650
{
public:
    // src: GUESS (confidence: low) [0x00432660]
    FNetSession_004455a0* GetSession();
};

// src: GUESS (confidence: low)
class Lobby_00432170
{
public:
    // src: GUESS (confidence: low) [0x00432170]
    bool MigrateTo(int iPlayer);

    int m_iSession;  // +0x00, src: GUESS (confidence: low)
    int m_iHost;     // +0x04, src: GUESS (confidence: low)
};

// src: GUESS (confidence: low) [0x00432170]
bool Lobby_00432170::MigrateTo(int iPlayer)
{
    bool bDone = false;
    FNetSession_004455a0* pkSession = GetHost_00432170()->FindSession(m_iSession);
    if (pkSession)
    {
        const int iOldHost = m_iHost;
        if (iPlayer >= 0 && pkSession->CanBeHost(iPlayer))
        {
            m_iHost = iPlayer;
            const int iSocket = pkSession->m_iSocket;
            Socket_00432170* pkSocket = (Socket_00432170*)((Table_0043a3f0*)g_pkHost_0042d3d0)->FindThird(iSocket);
            if (pkSocket)
                bDone = pkSocket->SetPublic(((Lobby_004455a0*)this)->IsReady()) != 4;
        }
        if (bDone)
        {
            Observer_00432170* pkObserver = pkSession->m_pkObserver;
            if (pkObserver)
                pkObserver->OnMigrated(m_iHost, iOldHost);
        }
        else
        {
            FNetSession_004455a0* pkOwner = ((Lobby_00431650*)this)->GetSession();
            if (pkOwner)
                pkOwner->Shutdown(1);
        }
    }
    return bDone;
}

// src: GUESS (confidence: low)
__declspec(dllexport) bool MigrateCaller_00432170(Lobby_00432170* pkLobby, int iPlayer)
{
    return pkLobby->MigrateTo(iPlayer);
}
