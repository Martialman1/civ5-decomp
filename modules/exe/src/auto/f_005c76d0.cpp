// c5d-cflags: -/EHsc -/GL +/GS- -/arch:SSE2 +/arch:SSE
// c5d-review: SetSize and GrowSize are declared noalias, because the original keeps values loaded around their calls only then.
// Moves a model's trees to a time, blended from two sequences, and looks up which effect each of them gets.
// src: GUESS (confidence: low)
struct Step_005c76d0
{
    // src: GUESS (confidence: low)
    __forceinline void Set(int iNode, float fBlend)
    {
        m_iNode = iNode;
        m_fBlend = fBlend;
        m_i08 = 0;
    }
    int m_iNode;  // src: GUESS (confidence: low)
    float m_fBlend;  // src: GUESS (confidence: low)
    int m_i08;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Table_00855300
{
public:
    // src: GUESS (confidence: low) [0x00855300]
    int Find(unsigned int uiEntry, int iKey, int iTag) const;
};
// src: GUESS (confidence: low)
struct Item_005c76d0
{
    // src: GUESS (confidence: low) [0x004db3a0]
    bool Follow(float fTime, const Step_005c76d0* pkSteps, unsigned int uiSteps);
    const Table_00855300* m_pkTable;  // src: GUESS (confidence: low)
    int m_ai04[3];  // src: GUESS (confidence: low)
    int m_i10;  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline unsigned short GetEntry() const { return m_usEntry; }
    unsigned short m_usEntry;  // src: GUESS (confidence: low)
    int m_ai18[3];  // src: GUESS (confidence: low)
    int m_iEffect;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Trees_005c76d0
{
public:
    // src: GUESS (confidence: low) [0x0084d8d0]
    Item_005c76d0* GetItem(unsigned int uiItem);
    char m_ac00[0x34];  // src: GUESS (confidence: low)
    unsigned short m_usItems;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct TreeOwner_005c76d0
{
    int m_i00;  // src: GUESS (confidence: low)
    Trees_005c76d0* m_pkTrees;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Model_005c76d0
{
public:
    // src: GUESS (confidence: low) [0x00850e90]
    bool HasEntries() const;
    char m_ac00[0x80];  // src: GUESS (confidence: low)
    TreeOwner_005c76d0 m_kTrees;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class TempHeap_005c76d0
{
public:
    // src: GUESS (confidence: low) [0x00476b80]
    int Contains(void* pBlock) const;
    // src: GUESS (confidence: low) [0x00476b30]
    void Release(void* pBlock);
};
// src: GUESS (confidence: low) [0x004769c0]
TempHeap_005c76d0* GetTempHeap_005c76d0();
// src: SDK [0x0045e080]
void FireFreeAligned(void* pBlock);
// src: GUESS (confidence: low)
struct Elem_005c7480;
// src: GUESS (confidence: low)
struct Elem_005c75f0;
// src: GUESS (confidence: low)
struct TempHeapAllocator_0050cdf0;
// FireWorks container pieces (FFastVector.h), only what this needs.
// src: SDK
template <class T, bool bPODType, unsigned int nPoolType, unsigned int nPoolTag, class Allocator> class FFastVector
{
public:
    // src: SDK [0x005c74d0]
    __declspec(noalias) void SetSize(unsigned int uiSize);
    // src: SDK [0x005c75f0]
    __declspec(noalias) void GrowSize(unsigned int uiFit);
};
// src: GUESS (confidence: low)
typedef FFastVector<Elem_005c7480, true, 54, 0, TempHeapAllocator_0050cdf0> SetSizeVector_005c76d0;
// src: GUESS (confidence: low)
typedef FFastVector<Elem_005c75f0, true, 54, 0, TempHeapAllocator_0050cdf0> GrowVector_005c76d0;
// src: GUESS (confidence: low)
class Values_005c76d0
{
public:
    // src: GUESS (confidence: low)
    __forceinline Values_005c76d0() { m_uiCurrSize = 0; m_uiCurrMaxSize = 0; m_pData = 0; }
    // src: GUESS (confidence: low)
    __forceinline ~Values_005c76d0()
    {
        TempHeap_005c76d0* pkHeap = GetTempHeap_005c76d0();
        if (pkHeap->Contains(m_pData))
            pkHeap->Release(m_pData);
        else
            FireFreeAligned(m_pData);
    }
    // src: GUESS (confidence: low)
    __forceinline void Reserve(unsigned int uiSize)
    {
        if (uiSize > m_uiCurrMaxSize)
            ((SetSizeVector_005c76d0*)this)->SetSize(uiSize);
    }
    // src: GUESS (confidence: low)
    __forceinline void push_back(int* const& piValue)
    {
        if (m_uiCurrSize == m_uiCurrMaxSize)
            ((GrowVector_005c76d0*)this)->GrowSize(m_uiCurrMaxSize);
        int** ppiNew = m_pData + m_uiCurrSize;
        if (ppiNew)
            *ppiNew = piValue;
        {
            ++m_uiCurrSize;
        }
    }
    int** m_pData;                 // src: SDK
    unsigned int m_uiCurrSize;     // src: SDK
    unsigned int m_uiCurrMaxSize;  // src: SDK
};
// src: GUESS (confidence: low) [0x005c73f0]
int GetNode_005c73f0(unsigned char ucMode);
// src: GUESS (confidence: low)
class Buffer_005c76d0
{
public:
    // src: GUESS (confidence: low) [0x00836460]
    void Fill(char cValue);
    // src: GUESS (confidence: low) [0x00836320]
    void SetValues(int** ppiValues, unsigned int uiValues);
    // src: GUESS (confidence: low) [0x0083a0c0]
    int Setup(Model_005c76d0* pkModel);
    char m_ac00[0x20];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Effects_005c76d0
{
public:
    // src: GUESS (confidence: low) [0x005c76d0]
    void SetTime(unsigned char ucMode, float fTime, float fBlend);
private:
    int m_ai00[5];  // src: GUESS (confidence: low)
    int m_iState;  // src: GUESS (confidence: low)
    Model_005c76d0* m_pkModel;  // src: GUESS (confidence: low)
    int m_ai1c[2];  // src: GUESS (confidence: low)
    int m_iSecond;  // src: GUESS (confidence: low)
    unsigned char m_ucBits;  // src: GUESS (confidence: low)
    char m_ac2c[0x453];  // src: GUESS (confidence: low)
    Buffer_005c76d0 m_kBuffer;  // src: GUESS (confidence: low)
};

void Effects_005c76d0::SetTime(unsigned char ucMode, float fTime, float fBlend)
{
    m_ucBits = (unsigned char)((m_ucBits & 0xc3) | (ucMode << 2));
    if (0 == m_pkModel)
        return;
    Model_005c76d0* const pkModel = m_pkModel;
    if (!pkModel->HasEntries())
        return;
    Values_005c76d0 kValues;
    Trees_005c76d0* pkTrees;
    if ((m_pkModel ? &m_pkModel->m_kTrees : 0) != 0 && (pkTrees = (m_pkModel ? &m_pkModel->m_kTrees
        : 0)->m_pkTrees) != 0)
    {
        kValues.Reserve(pkTrees->m_usItems);
        for (unsigned int ui = 0; ui < pkTrees->m_usItems; ui++)
        {
            Item_005c76d0* pkItem = pkTrees->GetItem(ui);
            if (pkItem)
                kValues.push_back(&pkItem->m_i10);
        }
        int uiItems = pkTrees->m_usItems;
        int iNode = GetNode_005c73f0(ucMode);
        const Table_00855300* pkTable = 0;
        int iEntry = -1;
        int iEffect = 0;
        for (unsigned int ui = 0; uiItems > ui; ui = ui + 1)
        {
            Item_005c76d0* pkItem = pkTrees->GetItem(ui);
            Step_005c76d0 akSteps[2];
            akSteps[0].Set(iNode, fBlend);
            akSteps[1].Set(m_iSecond, fBlend);
            pkItem->Follow(fTime, akSteps, 2);
            {
                const Table_00855300* pkNew = pkItem->m_pkTable;
                const int iItemEntry = pkItem->m_usEntry;
                if (pkNew != pkTable || iEntry != iItemEntry)
                {
                    const int iWanted = pkItem->m_usEntry;
                    iEffect = pkNew->Find(iWanted, iNode, 'sttf');
                    iEntry = pkItem->m_usEntry;
                    pkTable = pkNew;
                }
                pkItem->m_iEffect = iEffect;
            }
        }
    }
    m_kBuffer.Fill(ucMode);
    m_kBuffer.SetValues(kValues.m_pData, kValues.m_uiCurrSize);
    m_iState = m_kBuffer.Setup(pkModel);
}
