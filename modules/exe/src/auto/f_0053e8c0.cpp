// c5d-review: the temporary heap's offset is volatile because its own class has it so; the code loads it again for that.
// The last step of building the ice: picks the settings file by how much room the temporary heap has left, loads it and builds the
// meshes.

// The shared temporary heap (TempHeap in FireWorks); only the fields read here. The offset is volatile there too, because
// every thread moves it on.
// src: GUESS (confidence: medium)
struct HeapView_0053e8c0
{
    int m_ai00[5];                       // src: GUESS (confidence: low)
    volatile unsigned long m_uiCurrent;  // +0x14, src: GUESS (confidence: medium)
    unsigned int m_uiCapacity;           // +0x18, src: GUESS (confidence: medium)
};
// src: GUESS (confidence: low)
struct FTempHeap;
// src: GUESS (confidence: low) [0x004769c0]
extern "C" FTempHeap* GetTempHeap();
extern int g_pending_00c16524;  // src: GUESS (confidence: low) [0x00c16524]

// src: GUESS (confidence: low)
class IceSettings_0053bd60
{
public:
    // src: GUESS (confidence: low) [0x0053bd60]
    bool Load(const char* szFile);
};
// src: GUESS (confidence: low)
struct Source_0053e0c0;
// src: GUESS (confidence: low)
struct Params_0053e0c0;
// src: GUESS (confidence: low)
class Overlay_0053e0c0
{
public:
    // src: GUESS (confidence: low) [0x0053e0c0]
    void Build_0053e0c0(Source_0053e0c0* pkSource, const Params_0053e0c0* pkParams);
};
// src: GUESS (confidence: low)
class Table_0053e920
{
private:
    // src: GUESS (confidence: low) [0x0053e8c0]
    void Finish(int iMode);

    char m_ac0000[0xfea5];  // src: GUESS (confidence: low)
    bool m_bBuilt;          // +0xfea5, src: GUESS (confidence: low)
    char m_acfea6[0xaa];    // src: GUESS (confidence: low)
    int m_iSettings;        // +0xff50, src: GUESS (confidence: low)
};

void Table_0053e920::Finish(int iMode)
{
    const HeapView_0053e8c0* pkHeap = (const HeapView_0053e8c0*)GetTempHeap();
    if (0x4000000 <= pkHeap->m_uiCapacity - pkHeap->m_uiCurrent && (unsigned int)g_pending_00c16524 > 1)
        ((IceSettings_0053bd60*)&m_iSettings)->Load("IceSettings.xml");
    else
        ((IceSettings_0053bd60*)&m_iSettings)->Load("IceSettings_Low.xml");
    ((Overlay_0053e0c0*)this)->Build_0053e0c0((Source_0053e0c0*)&m_iSettings, (const Params_0053e0c0*)iMode);
    m_bBuilt = true;
}
