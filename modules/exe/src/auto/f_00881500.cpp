// c5d-cflags: -/EHsc -/GL
// Hands out the sound data that has come in: each piece goes to the sound that waits for it, or back to the engine when
// none does any more.
#include <vector>
#include <algorithm>

// src: GUESS (confidence: low)
struct Entry_00880c20
{
    int m_iId;  // src: GUESS (confidence: low)
    void* m_pBuffer;  // src: GUESS (confidence: low)
    int m_iSize;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Owner_00880c20
{
public:
    // src: GUESS (confidence: low) [0x00880c20]
    bool PopEntry(Entry_00880c20* pOut);
};
// src: GUESS (confidence: low)
class Sound_008842b0
{
public:
    // src: GUESS (confidence: low) [0x00884390]
    bool AddBuffer(void* pBuffer, int iSize);
    char m_ac00[0x9c];  // src: GUESS (confidence: low)
    bool m_bWaits;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Node_00881500
{
    Node_00881500* m_pNext;  // src: GUESS (confidence: low)
    Node_00881500* m_pPrev;  // src: GUESS (confidence: low)
    int m_iId;  // src: GUESS (confidence: low)
    int m_iTexture;  // src: GUESS (confidence: low)
    Sound_008842b0* m_pkSound;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Table_00881500
{
public:
    // src: GUESS (confidence: low)
    struct Iterator
    {
        // src: GUESS (confidence: low)
        Iterator(Node_00881500* pNode) : m_pNode(pNode) {}
        Node_00881500* m_pNode;  // src: GUESS (confidence: low)
    };
    // src: GUESS (confidence: low) [0x0087f570]
    Iterator LowerBound(const int& iId);
    // src: GUESS (confidence: low) [0x00880b50]
    Iterator Erase(Iterator itWhere);
    int m_ai00[2];  // src: GUESS (confidence: low)
    Node_00881500* m_pHead;  // src: GUESS (confidence: low)
    char m_ac0c[0x20];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Engine_00665d50;
// src: GUESS (confidence: low) [0x05efc9b0]
extern Engine_00665d50* g_pkEngine_00665d50;
// src: GUESS (confidence: low)
class Manager_0090e9c0
{
public:
    // src: GUESS (confidence: low) [0x0086c5d0]
    void ReleaseBuffer(void* pBuffer);
};
// src: GUESS (confidence: low)
class Texture_00881320
{
public:
    // src: GUESS (confidence: low) [0x00881140]
    void Prepare_00881500(int iLevel, int iMode);
};
// src: GUESS (confidence: low)
struct Settings_00881500
{
    char m_ac000[0x104];  // src: GUESS (confidence: low)
    bool m_bPaused;  // src: GUESS (confidence: low)
};
// Passes the value by value, so that remove keeps a copy of it.
// src: GUESS (confidence: low)
__forceinline std::vector<int>::iterator Remove_00881500(std::vector<int>::iterator itFirst,
                                                         std::vector<int>::iterator itEnd, int iValue)
{
    return std::remove(itFirst, itEnd, iValue);
}
// src: GUESS (confidence: low)
class Buffer_00881660
{
private:
    // src: GUESS (confidence: low) [0x00881500]
    void Prepare();

    const Settings_00881500* m_pkSettings;  // src: GUESS (confidence: low)
    Table_00881500 m_kWaiting;  // src: GUESS (confidence: low)
    std::vector<int> m_aiRemoved;  // src: GUESS (confidence: low)
};

void Buffer_00881660::Prepare()
{
    Entry_00880c20 kEntry;
    while (((Owner_00880c20*)this)->PopEntry(&kEntry))
    {
        Sound_008842b0* pkSound = 0;
        int iTexture = 0;
        bool bFound = false;
        Table_00881500::Iterator it = m_kWaiting.LowerBound(kEntry.m_iId);
        if (it.m_pNode != m_kWaiting.m_pHead)
        {
            iTexture = it.m_pNode->m_iTexture;
            pkSound = it.m_pNode->m_pkSound;
            m_kWaiting.Erase(it);
            bFound = true;
        }
        std::vector<int>::iterator itRemoved = Remove_00881500(m_aiRemoved.begin(), m_aiRemoved.end(), kEntry.m_iId);
        if (itRemoved != m_aiRemoved.end())
        {
            m_aiRemoved.erase(itRemoved, m_aiRemoved.end());
            ((Manager_0090e9c0*)g_pkEngine_00665d50)->ReleaseBuffer(kEntry.m_pBuffer);
        }
        else if (!bFound)
            ((Manager_0090e9c0*)g_pkEngine_00665d50)->ReleaseBuffer(kEntry.m_pBuffer);
        else if (pkSound && pkSound->m_bWaits)
        {
            if (m_pkSettings && !m_pkSettings->m_bPaused && iTexture)
                ((Texture_00881320*)this)->Prepare_00881500(iTexture, 1);
            pkSound->AddBuffer(kEntry.m_pBuffer, kEntry.m_iSize);
        }
        else
            ((Manager_0090e9c0*)g_pkEngine_00665d50)->ReleaseBuffer(kEntry.m_pBuffer);
    }
}
