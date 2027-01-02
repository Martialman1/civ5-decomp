// c5d-cflags: -/EHsc +/GS- -/arch:SSE2
// c5d-review: __declspec(noinline) keeps SwapPlayers a call, as in the original.
// Moves the players of a network session to other seats.
#include <hash_map>

// A player of the session (as in f_00444ac0.cpp).
// src: GUESS (confidence: low)
struct Item_0043a3f0
{
    int m_ai00[5];  // src: GUESS (confidence: low)
    int m_iSeat;    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
typedef stdext::hash_map<int, Item_0043a3f0*> ItemMap_004322d0;
// The library's table under the map; its erase is in f_00444ac0.cpp.
// src: LIB
typedef stdext::_Hash<stdext::_Hmap_traits<int, Item_0043a3f0*, stdext::hash_compare<int, std::less<int> >,
    std::allocator<std::pair<const int, Item_0043a3f0*> >, false> > ItemTable_004322d0;
// src: LIB [0x004326b0]
template <> ItemTable_004322d0::size_type ItemTable_004322d0::erase(const int& _Keyval);
// The map's operator[].
// src: LIB
class HashMap_0042f0a0
{
public:
    // src: LIB [0x0042f0a0]
    int& GetOrAdd(const int& iKey);
};

// Who hears about what happens to the players.
// src: GUESS (confidence: low)
class Observer_004322d0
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
    // src: GUESS (confidence: low)
    virtual void OnSwapped(int iFirst, int iSecond);
    // src: GUESS (confidence: low)
    virtual void OnMoved(int iFrom, int iTo);
};
// src: GUESS (confidence: low)
class FNetSession_004455a0
{
public:
    int m_ai00[4];                     // src: GUESS (confidence: low)
    Observer_004322d0* m_pkObserver;  // src: GUESS (confidence: low)
};
// The network's host.
// src: GUESS (confidence: low)
class Host_0042d3d0
{
public:
    // src: GUESS (confidence: low)
    __forceinline FNetSession_004455a0* FindSession(int iSession)
    {
        FNetSession_004455a0* pkFound = 0;
        ItemMap_004322d0::iterator it = m_kSessions.find(iSession);
        if (it != m_kSessions.end())
            pkFound = (FNetSession_004455a0*)it->second;
        return pkFound;
    }

private:
    ItemMap_004322d0 m_kSessions;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x060273e8]
extern Host_0042d3d0* g_pkHost_0042d3d0;
// src: GUESS (confidence: low)
__forceinline Host_0042d3d0* GetHost_004322d0() { return g_pkHost_0042d3d0; }

// src: GUESS (confidence: low)
class Lobby_00431650
{
public:
    // src: GUESS (confidence: low) [0x00432660]
    FNetSession_004455a0* GetSession();
};
// What the session keeps about its players (as in f_00444ac0.cpp).
// src: GUESS (confidence: low)
class Lobby_007cbdc0
{
public:
    // src: GUESS (confidence: low) [0x004324b0]
    void SwapSeats(int iFirst, int iSecond);
    // src: GUESS (confidence: low) [0x00432370]
    static void __stdcall SwapPlayers(Lobby_007cbdc0* pkThis, int iFirst, int iSecond);
    // src: GUESS (confidence: low)
    __forceinline Item_0043a3f0* Find(int iPlayer)
    {
        Item_0043a3f0* pkFound = 0;
        ItemMap_004322d0::iterator it = m_kPlayers.find(iPlayer);
        if (it != m_kPlayers.end())
            pkFound = it->second;
        return pkFound;
    }
    // src: GUESS (confidence: low)
    __forceinline bool Has(int iPlayer)
    {
        ItemMap_004322d0::iterator it = m_kPlayers.find(iPlayer);
        return it != m_kPlayers.end() && it->second != 0;
    }
    // src: GUESS (confidence: low)
    __forceinline void Put(const int& iSeat, Item_0043a3f0* pkPlayer)
    {
        pkPlayer->m_iSeat = iSeat;
        (Item_0043a3f0*&)((HashMap_0042f0a0&)m_kPlayers).GetOrAdd(iSeat) = pkPlayer;
    }

    int m_iSession;               // src: GUESS (confidence: low)
    int m_iHost;                  // src: GUESS (confidence: low)
    int m_iOwn;                   // src: GUESS (confidence: low)
    unsigned int m_uiNumPlayers;  // src: GUESS (confidence: low)
    int m_ai10[2];                // src: GUESS (confidence: low)
    ItemMap_004322d0 m_kPlayers;  // src: GUESS (confidence: low)
};

// Changes the seats of two players.
__declspec(noinline) void __stdcall Lobby_007cbdc0::SwapPlayers(Lobby_007cbdc0* pkThis, int iFirst, int iSecond)
{
    Item_0043a3f0* const pkFirst = pkThis->Find(iFirst);
    Item_0043a3f0* const pkSecond = pkThis->Find(iSecond);
    pkThis->m_kPlayers.erase(iFirst);
    pkThis->m_kPlayers.erase(iSecond);
    if (pkFirst)
        pkThis->Put(iSecond, pkFirst);
    if (pkSecond)
        pkThis->Put(iFirst, pkSecond);
    if (pkThis->m_iOwn == iFirst)
        pkThis->m_iOwn = iSecond;
    else if (pkThis->m_iOwn == iSecond)
        pkThis->m_iOwn = iFirst;
    if (pkThis->m_iHost == iFirst)
        pkThis->m_iHost = iSecond;
    else if (pkThis->m_iHost == iSecond)
        pkThis->m_iHost = iFirst;
    FNetSession_004455a0* pkSession = GetHost_004322d0()->FindSession(pkThis->m_iSession);
    Observer_004322d0* pkObserver;
    if (pkSession && (pkObserver = pkSession->m_pkObserver) != 0)
        pkObserver->OnSwapped(iFirst, iSecond);
}

// Moves a player to a seat; someone who sits there gets the player's own.
void Lobby_007cbdc0::SwapSeats(int iFirst, int iSecond)
{
    if (Has(iSecond))
    {
        SwapPlayers(this, iFirst, iSecond);
        return;
    }
    Item_0043a3f0* const pkPlayer = Find(iFirst);
    m_kPlayers.erase(iFirst);
    if (pkPlayer)
        Put(iSecond, pkPlayer);
    if (m_iOwn == iFirst)
        m_iOwn = iSecond;
    if (m_iHost == iFirst)
        m_iHost = iSecond;
    FNetSession_004455a0* pkSession = ((Lobby_00431650*)this)->GetSession();
    Observer_004322d0* pkObserver;
    if (pkSession && (pkObserver = pkSession->m_pkObserver) != 0)
        pkObserver->OnMoved(iFirst, iSecond);
}

// Moves the players up, so that no seat between them stays free.
// src: GUESS (confidence: low) [0x004322d0]
void __stdcall Use_00446f90(int iLobby)
{
    Lobby_007cbdc0* const pkLobby = (Lobby_007cbdc0*)iLobby;
    for (iLobby = 0; iLobby < (int)pkLobby->m_kPlayers.size(); ++iLobby)
    {
        int iPlayer = iLobby;
        if (!pkLobby->Has(iPlayer))
        {
            ++iPlayer;
            while (!pkLobby->Has(iPlayer))
            {
                if (++iPlayer >= 64)
                    return;
            }
            Lobby_007cbdc0::SwapPlayers(pkLobby, iLobby, iPlayer);
        }
    }
}
