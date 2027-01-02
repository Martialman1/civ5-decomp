// c5d-cflags: -/EHsc -/GL
// Sets the network's time limit and remembers the connection of the own player.
// src: GUESS (confidence: low)
class Lobby_00432250
{
public:
    // src: GUESS (confidence: low) [0x00431f90]
    int* GetSlot(int iPlayer);

    int m_ai00[2];     // src: GUESS (confidence: low)
    int m_iOwnPlayer;  // +0x08, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Network_007d37d0
{
public:
    // src: GUESS (confidence: low)
    virtual void v00();
    // src: GUESS (confidence: low)
    virtual void v01();
    // src: GUESS (confidence: low)
    virtual void v02();
    // src: GUESS (confidence: low)
    virtual void v03();
    // src: GUESS (confidence: low)
    virtual void v04();
    // src: GUESS (confidence: low)
    virtual void v05();
    // src: GUESS (confidence: low)
    virtual void v06();
    // src: GUESS (confidence: low)
    virtual void v07();
    // src: GUESS (confidence: low)
    virtual void v08();
    // src: GUESS (confidence: low)
    virtual void v09();
    // src: GUESS (confidence: low)
    virtual void v10();
    // src: GUESS (confidence: low)
    virtual void v11();
    // src: GUESS (confidence: low)
    virtual void v12();
    // src: GUESS (confidence: low)
    virtual void v13();
    // src: GUESS (confidence: low)
    virtual void v14();
    // src: GUESS (confidence: low)
    virtual void v15();
    // src: GUESS (confidence: low)
    virtual void v16();
    // src: GUESS (confidence: low)
    virtual void v17();
    // src: GUESS (confidence: low)
    virtual void v18();
    // src: GUESS (confidence: low)
    virtual void v19();
    // src: GUESS (confidence: low)
    virtual void v20();
    // src: GUESS (confidence: low)
    virtual void v21();
    // src: GUESS (confidence: low)
    virtual void v22();
    // src: GUESS (confidence: low)
    virtual void v23();
    // src: GUESS (confidence: low)
    virtual void v24();
    // src: GUESS (confidence: low)
    virtual void v25();
    // src: GUESS (confidence: low)
    virtual void v26();
    // src: GUESS (confidence: low)
    virtual void v27();
    // src: GUESS (confidence: low)
    virtual void v28();
    // src: GUESS (confidence: low)
    virtual void v29();
    // src: GUESS (confidence: low)
    virtual void v30();
    // src: GUESS (confidence: low)
    virtual void v31();
    // src: GUESS (confidence: low)
    virtual void v32();
    // src: GUESS (confidence: low)
    virtual void v33();
    // src: GUESS (confidence: low)
    virtual void v34();
    // src: GUESS (confidence: low)
    virtual void v35();
    // src: GUESS (confidence: low)
    virtual void v36();
    // src: GUESS (confidence: low)
    virtual void v37();
    // src: GUESS (confidence: low)
    virtual void v38();
    virtual void SetTimeout(float fSeconds);  // +0x9c, src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    virtual void v40();
    // src: GUESS (confidence: low)
    virtual void v41();
    // src: GUESS (confidence: low)
    virtual void v42();
    // src: GUESS (confidence: low)
    virtual void v43();
    // src: GUESS (confidence: low)
    virtual void v44();
    // src: GUESS (confidence: low)
    virtual void v45();
    // src: GUESS (confidence: low)
    virtual void v46();
    // src: GUESS (confidence: low)
    virtual void v47();
    // src: GUESS (confidence: low)
    virtual void v48();
    // src: GUESS (confidence: low)
    virtual void v49();
    // src: GUESS (confidence: low)
    virtual void v50();
    // src: GUESS (confidence: low)
    virtual void v51();
    // src: GUESS (confidence: low)
    virtual void v52();
    // src: GUESS (confidence: low)
    virtual void v53();
    // src: GUESS (confidence: low)
    virtual void v54();
    // src: GUESS (confidence: low)
    virtual void v55();
    // src: GUESS (confidence: low)
    virtual void v56();
    // src: GUESS (confidence: low)
    virtual void v57();
    // src: GUESS (confidence: low)
    virtual void v58();
    // src: GUESS (confidence: low)
    virtual void v59();
    // src: GUESS (confidence: low)
    virtual void v60();
    // src: GUESS (confidence: low)
    virtual void v61();
    // src: GUESS (confidence: low)
    virtual void v62();
    // src: GUESS (confidence: low)
    virtual void v63();
    // src: GUESS (confidence: low)
    virtual void v64();
    // src: GUESS (confidence: low)
    virtual void v65();
    // src: GUESS (confidence: low)
    virtual void v66();
    // src: GUESS (confidence: low)
    virtual void v67();
    // src: GUESS (confidence: low)
    virtual void v68();
    // src: GUESS (confidence: low)
    virtual void v69();
    // src: GUESS (confidence: low)
    virtual void v70();
    // src: GUESS (confidence: low)
    virtual void v71();
    // src: GUESS (confidence: low)
    virtual void v72();
    virtual Lobby_00432250* GetLobby();  // +0x124, src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline int GetOwnPlayer() { return GetLobby()->m_iOwnPlayer; }
};
// src: GUESS (confidence: low)
class NetSession_007d6870
{
public:
    // src: GUESS (confidence: low) [0x007d37d0]
    void SetTimeout_007d37d0(float fSeconds);

    Network_007d37d0* m_pkNetwork;  // src: GUESS (confidence: low)
    char m_ac04[0x10c];             // src: GUESS (confidence: low)
    int m_iOwnConnection;           // +0x110, src: GUESS (confidence: low)
};
void NetSession_007d6870::SetTimeout_007d37d0(float fSeconds)
{
    m_pkNetwork->SetTimeout(fSeconds);
    const int iPlayer = m_pkNetwork ? m_pkNetwork->GetOwnPlayer() : -1;
    if (iPlayer >= 0)
    {
        int iConnection = 0;
        const int* piSlot = m_pkNetwork->GetLobby()->GetSlot(iPlayer);
        if (piSlot)
            iConnection = *piSlot;
        m_iOwnConnection = iConnection + 1;
    }
}
