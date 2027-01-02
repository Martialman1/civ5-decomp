// c5d-cflags: -/EHsc -/arch:SSE2 +/arch:SSE
// The work for one unit's model in a frame: moves its bones on and draws it.

// src: GUESS (confidence: low)
class Model_004f5b80;
// src: GUESS (confidence: low)
class Animator_00505430
{
public:
    // src: GUESS (confidence: low) [0x00505430]
    void Update(Model_004f5b80* pkModel);
};
// src: GUESS (confidence: low)
class Animator_00505320
{
public:
    // src: GUESS (confidence: low) [0x00505320]
    void Update(Model_004f5b80* pkModel);
};
// src: GUESS (confidence: low)
class Effect_00502740;
// src: GUESS (confidence: low)
class Player_00502740
{
public:
    // src: GUESS (confidence: low) [0x00502740]
    void Update(Effect_00502740* pkEffect);
};
// src: GUESS (confidence: low)
class UnkQueue_00503c70
{
public:
    // src: GUESS (confidence: low) [0x00503c70]
    void Flush_00503c70(int iThread);
};
// src: GUESS (confidence: low)
class CommandQueue_005792b0;
extern CommandQueue_005792b0 g_akCommands_02bf5880;  // src: GUESS (confidence: low) [0x02bf5880]
// src: GUESS (confidence: low)
struct ColorRGBA8_00502b70
{
    unsigned char m_b;  // src: GUESS (confidence: low)
    unsigned char m_g;  // src: GUESS (confidence: low)
    unsigned char m_r;  // src: GUESS (confidence: low)
    unsigned char m_a;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Color_00506a00
{
    float a, r, g, b;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct ColorParam_00502b70
{
    // src: GUESS (confidence: low) [0x00502b70]
    ColorParam_00502b70(int id, const ColorRGBA8_00502b70& color);
    Color_00506a00 m_kColor;  // src: GUESS (confidence: low)
    int m_id;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Item_00505d60;
// src: GUESS (confidence: low)
class Object_00505d60
{
public:
    // src: GUESS (confidence: low)
    __forceinline void SetColor(ColorParam_00502b70 kParam)
    {
        m_k28.m_kColor = kParam.m_kColor;
        m_k28.m_id = kParam.m_id;
        m_k08.m_kColor = kParam.m_kColor;
        m_k08.m_id = kParam.m_id;
    }
    // src: GUESS (confidence: low) [0x00505d60]
    void DrawAll(int iPass, int iList, const Item_00505d60* pkItem, int iCount, int iFlags);

    int m_ai00[2];                // src: GUESS (confidence: low)
    ColorParam_00502b70 m_k08;    // src: GUESS (confidence: low)
    int m_ai1c[3];                // src: GUESS (confidence: low)
    ColorParam_00502b70 m_k28;    // src: GUESS (confidence: low)
    int m_i3c;                    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Mesh_00506a00
{
    char m_ac00[0x30];             // src: GUESS (confidence: low)
    int m_i30;                     // src: GUESS (confidence: low)
    int m_i34;                     // src: GUESS (confidence: low)
    int m_i38;                     // src: GUESS (confidence: low)
    int m_i3c;                     // src: GUESS (confidence: low)
    int m_i40;                     // src: GUESS (confidence: low)
    int m_i44;                     // src: GUESS (confidence: low)
    int m_i48;                     // src: GUESS (confidence: low)
    int m_i4c;                     // src: GUESS (confidence: low)
    int m_i50;                     // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Unit_00506a00
{
    char m_ac00[0x14];             // src: GUESS (confidence: low)
    ColorRGBA8_00502b70 m_kColor;  // src: GUESS (confidence: low)
    char m_ac18[0x2c];             // src: GUESS (confidence: low)
    bool m_bBlend;                 // src: GUESS (confidence: low)
    char m_ac45[7];                // src: GUESS (confidence: low)
    Mesh_00506a00* m_pkMesh;       // +0x4c, src: GUESS (confidence: low)
    int m_i50;                     // src: GUESS (confidence: low)
    int m_i54;                     // src: GUESS (confidence: low)
};
// One thread's room for the bones.
// src: GUESS (confidence: low)
struct Room_00506a00
{
    char m_ac000[0x224];  // src: GUESS (confidence: low)
    char m_ac224[0x438];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Scene_00505d00
{
public:
    char m_ac000[0x20];            // src: GUESS (confidence: low)
    Object_00505d60 m_akDraws[4];  // src: GUESS (confidence: low)
    char m_ac120[0x730];           // src: GUESS (confidence: low)
    Room_00506a00 m_akRooms[1];    // +0x850, src: GUESS (confidence: low)
};
extern Scene_00505d00* g_pkJobs_00b877a0;  // src: GUESS (confidence: low) [0x00b877a0]
// src: GUESS (confidence: low)
class UnitJob_00506a00
{
public:
    // src: GUESS (confidence: low) [0x00506a00]
    void Run(int iThread);

    int m_ai00[4];             // src: GUESS (confidence: low)
    Unit_00506a00* m_pkUnit;   // src: GUESS (confidence: low)
    unsigned int m_uiSlot;     // src: GUESS (confidence: low)
};

void UnitJob_00506a00::Run(int iThread)
{
    Mesh_00506a00* pkMesh = m_pkUnit->m_pkMesh;
    Room_00506a00* pkRoom = &g_pkJobs_00b877a0->m_akRooms[iThread];
    if (m_pkUnit->m_bBlend)
        ((Animator_00505430*)pkRoom->m_ac224)->Update((Model_004f5b80*)pkMesh);
    else
        ((Animator_00505320*)pkRoom)->Update((Model_004f5b80*)pkMesh);
    ((UnkQueue_00503c70*)&g_akCommands_02bf5880)->Flush_00503c70(iThread);
    ((Player_00502740*)pkRoom)->Update((Effect_00502740*)m_pkUnit);
    if (!(m_uiSlot < 2))
        return;
    Object_00505d60& kDraw = g_pkJobs_00b877a0->m_akDraws[m_uiSlot + iThread * 2];
    ColorRGBA8_00502b70 kColor = m_pkUnit->m_kColor;
    const ColorParam_00502b70 kParam((int)&m_pkUnit->m_i54, kColor);
    kDraw.SetColor(kParam);
    kDraw.DrawAll(pkMesh->m_i50, pkMesh->m_i40, (const Item_00505d60*)pkMesh->m_i30, pkMesh->m_i38,
                  pkMesh->m_i48);
}
