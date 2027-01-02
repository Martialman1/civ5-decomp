// c5d-cflags: -/EHsc
// Passes a message that introduces two players to each other on to the host's list of peers.

// src: GUESS (confidence: low)
class Session_00426bf0;
// src: GUESS (confidence: low) [0x0043cbc0]
void __stdcall Introduce_0043cbc0(Session_00426bf0* pkSession, int iPeerA, int iPeerB);

// src: GUESS (confidence: low)
class Handler_00426bf0
{
public:
    virtual void Slot00() = 0; // src: GUESS (confidence: low)
    virtual void Slot01() = 0; // src: GUESS (confidence: low)
    virtual void Slot02() = 0; // src: GUESS (confidence: low)
    virtual void Slot03() = 0; // src: GUESS (confidence: low)
    virtual void Slot04() = 0; // src: GUESS (confidence: low)
    virtual void Slot05() = 0; // src: GUESS (confidence: low)
    virtual void Slot06() = 0; // src: GUESS (confidence: low)
    virtual void Slot07() = 0; // src: GUESS (confidence: low)
    virtual void Slot08() = 0; // src: GUESS (confidence: low)
    virtual void Slot09() = 0; // src: GUESS (confidence: low)
    virtual void Slot10() = 0; // src: GUESS (confidence: low)
    virtual void Slot11() = 0; // src: GUESS (confidence: low)
    virtual void Slot12() = 0; // src: GUESS (confidence: low)
    virtual void Slot13() = 0; // src: GUESS (confidence: low)
    virtual void Slot14() = 0; // src: GUESS (confidence: low)
    virtual void Slot15() = 0; // src: GUESS (confidence: low)
    virtual void Slot16() = 0; // src: GUESS (confidence: low)
    virtual void Slot17() = 0; // src: GUESS (confidence: low)
    virtual void Slot18() = 0; // src: GUESS (confidence: low)
    virtual void Slot19() = 0; // src: GUESS (confidence: low)
    virtual void Slot20() = 0; // src: GUESS (confidence: low)
    virtual void Slot21() = 0; // src: GUESS (confidence: low)
    virtual void Slot22() = 0; // src: GUESS (confidence: low)
    virtual void Slot23() = 0; // src: GUESS (confidence: low)
    virtual void Slot24() = 0; // src: GUESS (confidence: low)
    virtual void Slot25() = 0; // src: GUESS (confidence: low)
    virtual void Slot26() = 0; // src: GUESS (confidence: low)
    virtual void Slot27() = 0; // src: GUESS (confidence: low)
    virtual void Slot28() = 0; // src: GUESS (confidence: low)
    virtual void Slot29() = 0; // src: GUESS (confidence: low)
    virtual void Slot30() = 0; // src: GUESS (confidence: low)
    virtual void Slot31() = 0; // src: GUESS (confidence: low)
    virtual void Slot32() = 0; // src: GUESS (confidence: low)
    virtual void Slot33() = 0; // src: GUESS (confidence: low)
    virtual void Slot34() = 0; // src: GUESS (confidence: low)
    virtual void Slot35() = 0; // src: GUESS (confidence: low)
    virtual void Slot36() = 0; // src: GUESS (confidence: low)
    virtual void Slot37() = 0; // src: GUESS (confidence: low)
    virtual void Slot38() = 0; // src: GUESS (confidence: low)
    virtual void Slot39() = 0; // src: GUESS (confidence: low)
    virtual void Slot40() = 0; // src: GUESS (confidence: low)
    virtual void Slot41() = 0; // src: GUESS (confidence: low)
    virtual void Slot42() = 0; // src: GUESS (confidence: low)
    virtual void Slot43() = 0; // src: GUESS (confidence: low)
    virtual void Slot44() = 0; // src: GUESS (confidence: low)
    virtual void Slot45() = 0; // src: GUESS (confidence: low)
    virtual void Slot46() = 0; // src: GUESS (confidence: low)
    virtual void Slot47() = 0; // src: GUESS (confidence: low)
    virtual void Slot48() = 0; // src: GUESS (confidence: low)
    virtual void Slot49() = 0; // src: GUESS (confidence: low)
    virtual void Slot50() = 0; // src: GUESS (confidence: low)
    virtual void Slot51() = 0; // src: GUESS (confidence: low)
    virtual void Slot52() = 0; // src: GUESS (confidence: low)
    virtual void Slot53() = 0; // src: GUESS (confidence: low)
    virtual void Slot54() = 0; // src: GUESS (confidence: low)
    virtual void Slot55() = 0; // src: GUESS (confidence: low)
    virtual void Slot56() = 0; // src: GUESS (confidence: low)
    virtual void Slot57() = 0; // src: GUESS (confidence: low)
    virtual void Slot58() = 0; // src: GUESS (confidence: low)
    virtual void Slot59() = 0; // src: GUESS (confidence: low)
    virtual void Slot60() = 0; // src: GUESS (confidence: low)
    virtual void Slot61() = 0; // src: GUESS (confidence: low)
    virtual void Slot62() = 0; // src: GUESS (confidence: low)
    virtual void Slot63() = 0; // src: GUESS (confidence: low)
    virtual void Slot64() = 0; // src: GUESS (confidence: low)
    virtual void Slot65() = 0; // src: GUESS (confidence: low)
    virtual void Slot66() = 0; // src: GUESS (confidence: low)
    virtual void Slot67() = 0; // src: GUESS (confidence: low)
    virtual void Slot68() = 0; // src: GUESS (confidence: low)
    virtual void Slot69() = 0; // src: GUESS (confidence: low)
    virtual void Slot70() = 0; // src: GUESS (confidence: low)
    virtual void Slot71() = 0; // src: GUESS (confidence: low)
    virtual void Slot72() = 0; // src: GUESS (confidence: low)
    virtual void Slot73() = 0; // src: GUESS (confidence: low)
    virtual void Slot74() = 0; // src: GUESS (confidence: low)
    virtual void Slot75() = 0; // src: GUESS (confidence: low)
    virtual void Slot76() = 0; // src: GUESS (confidence: low)
    virtual Session_00426bf0* GetSession() = 0; // +0x134, src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class NetIntroduction_00426bf0
{
public:
    // src: GUESS (confidence: low) [0x00426bf0]
    void Execute(Handler_00426bf0* pkHandler);

    char m_ac00[0x30]; // src: GUESS (confidence: low)
    int m_iPeerA;      // +0x30, src: GUESS (confidence: low)
    int m_iPeerB;      // +0x34, src: GUESS (confidence: low)
};

void NetIntroduction_00426bf0::Execute(Handler_00426bf0* pkHandler)
{
    if (pkHandler)
    {
        const int iPeerB = m_iPeerB;
        const int iPeerA = m_iPeerA;
        Introduce_0043cbc0(pkHandler->GetSession(), iPeerA, iPeerB);
    }
}

// What the session keeps about its players.
// src: GUESS (confidence: low)
class Lobby_00431650
{
public:
    // src: GUESS (confidence: low) [0x00431d40]
    int AddOwnPlayer(int iPlayer);

    int m_i00; // src: GUESS (confidence: low)
    int m_iHost; // src: GUESS (confidence: low)
    int m_i08; // src: GUESS (confidence: low)
    unsigned int m_uiNumPlayers; // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Net_00426060
{
public:
    virtual void Slot00() = 0; // src: GUESS (confidence: low)
    virtual void Slot01() = 0; // src: GUESS (confidence: low)
    virtual void Slot02() = 0; // src: GUESS (confidence: low)
    virtual void Slot03() = 0; // src: GUESS (confidence: low)
    virtual void Slot04() = 0; // src: GUESS (confidence: low)
    virtual void Slot05() = 0; // src: GUESS (confidence: low)
    virtual void Slot06() = 0; // src: GUESS (confidence: low)
    virtual void Slot07() = 0; // src: GUESS (confidence: low)
    virtual void Slot08() = 0; // src: GUESS (confidence: low)
    virtual void Slot09() = 0; // src: GUESS (confidence: low)
    virtual void Slot10() = 0; // src: GUESS (confidence: low)
    virtual void Slot11() = 0; // src: GUESS (confidence: low)
    virtual void Slot12() = 0; // src: GUESS (confidence: low)
    virtual void Slot13() = 0; // src: GUESS (confidence: low)
    virtual void Slot14() = 0; // src: GUESS (confidence: low)
    virtual void Slot15() = 0; // src: GUESS (confidence: low)
    virtual void Slot16() = 0; // src: GUESS (confidence: low)
    virtual void Slot17() = 0; // src: GUESS (confidence: low)
    virtual void Slot18() = 0; // src: GUESS (confidence: low)
    virtual void Slot19() = 0; // src: GUESS (confidence: low)
    virtual void Slot20() = 0; // src: GUESS (confidence: low)
    virtual void Slot21() = 0; // src: GUESS (confidence: low)
    virtual void Slot22() = 0; // src: GUESS (confidence: low)
    virtual void Slot23() = 0; // src: GUESS (confidence: low)
    virtual void Slot24() = 0; // src: GUESS (confidence: low)
    virtual void Slot25() = 0; // src: GUESS (confidence: low)
    virtual void Slot26() = 0; // src: GUESS (confidence: low)
    virtual void Slot27() = 0; // src: GUESS (confidence: low)
    virtual void Slot28() = 0; // src: GUESS (confidence: low)
    virtual void Slot29() = 0; // src: GUESS (confidence: low)
    virtual void Slot30() = 0; // src: GUESS (confidence: low)
    virtual void Slot31() = 0; // src: GUESS (confidence: low)
    virtual void Slot32() = 0; // src: GUESS (confidence: low)
    virtual void Slot33() = 0; // src: GUESS (confidence: low)
    virtual void Slot34() = 0; // src: GUESS (confidence: low)
    virtual void Slot35() = 0; // src: GUESS (confidence: low)
    virtual void Slot36() = 0; // src: GUESS (confidence: low)
    virtual void Slot37() = 0; // src: GUESS (confidence: low)
    virtual void Slot38() = 0; // src: GUESS (confidence: low)
    virtual void Slot39() = 0; // src: GUESS (confidence: low)
    virtual void Slot40() = 0; // src: GUESS (confidence: low)
    virtual void Slot41() = 0; // src: GUESS (confidence: low)
    virtual void Slot42() = 0; // src: GUESS (confidence: low)
    virtual void Slot43() = 0; // src: GUESS (confidence: low)
    virtual void Slot44() = 0; // src: GUESS (confidence: low)
    virtual void Slot45() = 0; // src: GUESS (confidence: low)
    virtual void Slot46() = 0; // src: GUESS (confidence: low)
    virtual void Slot47() = 0; // src: GUESS (confidence: low)
    virtual void Slot48() = 0; // src: GUESS (confidence: low)
    virtual void Slot49() = 0; // src: GUESS (confidence: low)
    virtual void Slot50() = 0; // src: GUESS (confidence: low)
    virtual void Slot51() = 0; // src: GUESS (confidence: low)
    virtual void Slot52() = 0; // src: GUESS (confidence: low)
    virtual void Slot53() = 0; // src: GUESS (confidence: low)
    virtual void Slot54() = 0; // src: GUESS (confidence: low)
    virtual void Slot55() = 0; // src: GUESS (confidence: low)
    virtual void Slot56() = 0; // src: GUESS (confidence: low)
    virtual void Slot57() = 0; // src: GUESS (confidence: low)
    virtual void Slot58() = 0; // src: GUESS (confidence: low)
    virtual void Slot59() = 0; // src: GUESS (confidence: low)
    virtual void Slot60() = 0; // src: GUESS (confidence: low)
    virtual void Slot61() = 0; // src: GUESS (confidence: low)
    virtual void Slot62() = 0; // src: GUESS (confidence: low)
    virtual void Slot63() = 0; // src: GUESS (confidence: low)
    virtual void Slot64() = 0; // src: GUESS (confidence: low)
    virtual void Slot65() = 0; // src: GUESS (confidence: low)
    virtual void Slot66() = 0; // src: GUESS (confidence: low)
    virtual void Slot67() = 0; // src: GUESS (confidence: low)
    virtual void Slot68() = 0; // src: GUESS (confidence: low)
    virtual void Slot69() = 0; // src: GUESS (confidence: low)
    virtual void Slot70() = 0; // src: GUESS (confidence: low)
    virtual void Slot71() = 0; // src: GUESS (confidence: low)
    virtual void Slot72() = 0; // src: GUESS (confidence: low)
    virtual Lobby_00431650* GetLobby() = 0; // +0x124, src: GUESS (confidence: low)
    virtual void Slot74() = 0; // src: GUESS (confidence: low)
    virtual void Slot75() = 0; // src: GUESS (confidence: low)
    virtual void Slot76() = 0; // src: GUESS (confidence: low)
    virtual void Slot77() = 0; // src: GUESS (confidence: low)
    virtual void Slot78() = 0; // src: GUESS (confidence: low)
    virtual void SetKey(unsigned int uiKey) = 0; // +0x13c, src: GUESS (confidence: low)
};

// The host's welcome, from which a new player takes over the session's numbers (see f_00426380.cpp).
// src: GUESS (confidence: low)
class Welcome_00426060
{
public:
    // src: GUESS (confidence: low) [0x00426060]
    void Execute(Net_00426060* pkNet);

    char m_ac00[0x30]; // src: GUESS (confidence: low)
    unsigned int m_uiKey; // src: EXE
    unsigned int m_uiNumPlayers; // src: EXE
    int m_iHostID; // src: EXE
    int m_iPlayerID; // src: EXE
};

void Welcome_00426060::Execute(Net_00426060* pkNet)
{
    if (pkNet)
    {
        pkNet->SetKey(m_uiKey);
        const unsigned int uiNumPlayers = m_uiNumPlayers;
        pkNet->GetLobby()->m_uiNumPlayers = uiNumPlayers;
        const int iPlayer = m_iPlayerID;
        pkNet->GetLobby()->AddOwnPlayer(iPlayer);
        const int iHost = m_iHostID;
        pkNet->GetLobby()->m_iHost = iHost;
    }
}
