// c5d-cflags: -/EHsc -/GL 
// Draws the borders that wait to be drawn, those of the city states in their own way.
// src: GUESS (confidence: low)
class Player_004edd70
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall Func00();
    // src: GUESS (confidence: low)
    virtual void __stdcall Release();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func08();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func0c();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func10();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func14();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func18();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func1c();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func20();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func24();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func28();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func2c();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func30();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func34();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func38();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func3c();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func40();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func44();
    // src: GUESS (confidence: low)
    virtual void __stdcall Func48();
    // src: GUESS (confidence: low)
    virtual bool __stdcall IsMinor();
};
// src: GUESS (confidence: low)
class PlayerHandle_004edd70
{
public:
    // src: GUESS (confidence: low)
    __forceinline ~PlayerHandle_004edd70()
    {
        if (m_pkPlayer)
            m_pkPlayer->Release();
    }
    // src: GUESS (confidence: low)
    __forceinline Player_004edd70* Detach()
    {
        Player_004edd70* pkPlayer = m_pkPlayer;
        m_pkPlayer = 0;
        return pkPlayer;
    }
    // src: GUESS (confidence: low)
    Player_004edd70* m_pkPlayer;
};
// src: GUESS (confidence: low)
enum PlayerType_004edd70
{
    NO_PLAYER_004edd70 = -1,  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x006c7fd0]
PlayerHandle_004edd70 CreatePlayer_004edd70(PlayerType_004edd70 iPlayer);
// src: GUESS (confidence: low)
struct Area_004edd70
{
    // src: GUESS (confidence: low)
    int m_ai00[2];
    // src: GUESS (confidence: low)
    unsigned char m_ucPlayer;
};
// src: GUESS (confidence: low)
struct Areas_004edd70
{
    // src: GUESS (confidence: low)
    __forceinline Area_004edd70* begin() { return m_akAreas; }
    // src: GUESS (confidence: low)
    __forceinline Area_004edd70* end() { return m_akAreas + m_uiAreas; }
    Area_004edd70* m_akAreas;  // src: GUESS (confidence: low)
    unsigned int m_uiAreas;    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Border_004ea520
{
public:
    // src: GUESS (confidence: low) [0x004ea520]
    void ClearDrawing();
};
// src: GUESS (confidence: low)
class Layer_004ee0f0
{
private:
    // src: GUESS (confidence: low) [0x004edd70]
    void Upload();
    // src: GUESS (confidence: low) [0x004ed370]
    void DrawMinor(const Area_004edd70* pkArea);
    // src: GUESS (confidence: low) [0x004eca60]
    void DrawMajor(const Area_004edd70* pkArea);
    // src: GUESS (confidence: low) [0x004ec7a0]
    void Flush(unsigned int* puiOut);
    char m_ac00000[0x9ce8];   // src: GUESS (confidence: low)
    Areas_004edd70 m_kAreas;  // +0x9ce8, src: GUESS (confidence: low)
    char m_ac09cf0[0x7078];   // src: GUESS (confidence: low)
    int m_iVisible;           // +0x10d68, src: GUESS (confidence: low)
    int m_iDrawn;             // +0x10d6c, src: GUESS (confidence: low)
    char m_ac10d70[0x2d0];    // src: GUESS (confidence: low)
    int m_iVertices;          // +0x11040, src: GUESS (confidence: low)
};

void Layer_004ee0f0::Upload()
{
    if (m_iVisible)
    {
        m_iVertices = 0;
        ((Border_004ea520*)this)->ClearDrawing();
        for (Area_004edd70* pkEnd = m_kAreas.end(), * pkArea = m_kAreas.begin(); pkArea != pkEnd; ++pkArea)
        {
            const PlayerType_004edd70 ePlayer = (PlayerType_004edd70)pkArea->m_ucPlayer;
            Player_004edd70* pkPlayer = CreatePlayer_004edd70(ePlayer).Detach();
            if (pkPlayer->IsMinor())
                DrawMinor(pkArea);
            else
                DrawMajor(pkArea);
            pkPlayer->Release();
        }
        if (m_iVertices)
            Flush(0);
        m_iDrawn = 1;
    }
}
