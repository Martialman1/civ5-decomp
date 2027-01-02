// c5d-cflags: -/EHsc +/GS-
// What a player's Steam number means to the others: the player is added to the session's list of events, with the own number
// if the session runs through Steam (the class and the other functions of this message are in f_00426380.cpp).

// Steam's id of a user or a game (as in f_0043b1d0.cpp).
// src: GUESS (confidence: low)
struct SteamId_0043b1d0
{
    // src: GUESS (confidence: low) [0x00429470]
    bool IsValid() const;
    // src: GUESS (confidence: low)
    SteamId_0043b1d0() {}
    // src: GUESS (confidence: low)
    __forceinline bool IsUser() const { return m_uiType == 1 || m_uiType == 9; }
    // src: GUESS (confidence: low)
    __forceinline bool IsServer() const { return m_uiType == 3 || m_uiType == 4; }

    unsigned int m_uiAccount;        // src: GUESS (confidence: low)
    unsigned int m_uiInstance : 20;  // src: GUESS (confidence: low)
    unsigned int m_uiType : 4;       // src: GUESS (confidence: low)
    int m_iUniverse : 8;             // src: GUESS (confidence: low)
};

// What the session reports to its owner.
// src: GUESS (confidence: low)
class EventQueue_0043c030
{
public:
    // src: GUESS (confidence: low) [0x0043c030]
    void Add(int iPlayer, bool bLogin, unsigned __int64 ullOwn, const void* pData, unsigned int uiSize,
             SteamId_0043b1d0 kUser);
};
// src: GUESS (confidence: low)
class Socket_00435db0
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
    virtual void v58();  // src: GUESS (confidence: low)
    virtual SteamId_0043b1d0 GetOwnId();  // src: GUESS (confidence: low)

    int m_i04;    // src: GUESS (confidence: low)
    int m_iKind;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Session_00435db0
{
public:
    // src: GUESS (confidence: low) [0x0043c9c0]
    int GetSocket();
};
// src: GUESS (confidence: low)
class Net_00426970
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
    virtual EventQueue_0043c030* GetEvents() = 0; // +0x120, src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class SteamInfo_00426970
{
public:
    // src: GUESS (confidence: low) [0x00426970]
    void Execute(Net_00426970* pkNet);

    char m_ac00[0x30]; // src: GUESS (confidence: low)
    int m_iPlayerID; // src: EXE
    SteamId_0043b1d0 m_steamID; // src: EXE
};

void SteamInfo_00426970::Execute(Net_00426970* pkNet)
{
    if (pkNet && m_steamID.IsValid() && (m_steamID.IsUser() || m_steamID.IsServer()))
    {
        unsigned __int64 ullOwn = 0;
        Socket_00435db0* pkSocket = (Socket_00435db0*)((Session_00435db0*)pkNet)->GetSocket();
        if (pkSocket->m_iKind == 2 || pkSocket->m_iKind == 3)
            ullOwn = *(const unsigned __int64*)&(const SteamId_0043b1d0&)pkSocket->GetOwnId();
        const int iPlayer = m_iPlayerID;
        pkNet->GetEvents()->Add(iPlayer, false, ullOwn, 0, 0, m_steamID);
    }
}
