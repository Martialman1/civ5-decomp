// c5d-cflags: -/EHsc
// Passes a request on to the socket of a session.
#include <hash_map>

// What the session's socket is asked through.
// src: GUESS (confidence: low)
class Socket_0044bf60
{
public:
    virtual void v00(); // src: GUESS (confidence: low)
    virtual void v01(); // src: GUESS (confidence: low)
    virtual void v02(); // src: GUESS (confidence: low)
    virtual void v03(); // src: GUESS (confidence: low)
    virtual void v04(); // src: GUESS (confidence: low)
    virtual int Ask(int iA, int iB, int iC); // +0x14, src: GUESS (confidence: low)
    virtual int AskState(int iA, int iB, int iC); // +0x18, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Session_00435db0
{
public:
    // src: GUESS (confidence: low) [0x0043c9c0]
    int GetSocket();
};
// src: LIB
typedef stdext::hash_map<int, Session_00435db0*> SessionMap_0044bf60;

// The host's table of sessions.
// src: GUESS (confidence: low)
class Host_0044bf60
{
public:
    // src: GUESS (confidence: low)
    Session_00435db0* FindSession(int iId)
    {
        Session_00435db0* pkSession = 0;
        SessionMap_0044bf60::iterator it = m_kSessions.find(iId);
        if (it != m_kSessions.end())
            pkSession = it->second;
        return pkSession;
    }

    SessionMap_0044bf60 m_kSessions; // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x060273e8]
extern Host_0044bf60* g_pkHost_0044bf60;
// src: GUESS (confidence: low)
inline Host_0044bf60* GetHost_0044bf60() { return g_pkHost_0044bf60; }

// src: GUESS (confidence: low)
class SessionUser_0044bf60
{
public:
    // src: GUESS (confidence: low) [0x0044bf60]
    int Ask(int iA, int iB, int iC);

    void* m_pVtable; // src: GUESS (confidence: low)
    int m_iSessionId; // src: GUESS (confidence: low)
};

int SessionUser_0044bf60::Ask(int iA, int iB, int iC)
{
    int iResult = 0;
    Session_00435db0* pkSession = GetHost_0044bf60()->FindSession(m_iSessionId);
    if (pkSession)
    {
        Socket_0044bf60* pkSocket = (Socket_0044bf60*)pkSession->GetSocket();
        if (pkSocket)
            iResult = pkSocket->Ask(iA, iB, iC);
    }
    return iResult;
}
