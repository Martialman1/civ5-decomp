// c5d-cflags: -/EHsc -/GL
// Moves a leader scene's lights on: steps the clips of the scene's instance, places the bones from them (or from the rest
// pose if none plays), gives the lights that flicker a new random offset and works out every light's weight again.
#include <algorithm>
#include <string.h>
#include <vector>

// src: GUESS (confidence: low)
struct Mesh_004f5b80
{
    int m_ai00[10];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Item_00901af0
{
public:
    // src: GUESS (confidence: low)
    virtual void v00();
    // src: GUESS (confidence: low)
    virtual int GetId();
};
// src: GUESS (confidence: low)
struct HasId_0056e5a0
{
    // src: GUESS (confidence: low)
    bool operator()(Item_00901af0* item) const { return item->GetId() == m_id; }
    int m_id;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct ClipList_0056e5a0
{
    unsigned char m_pad0[0x10];            // src: GUESS (confidence: low)
    bool m_bDirty;                         // +0x10, src: GUESS (confidence: low)
    std::vector<Item_00901af0*> m_kItems;  // +0x14, src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline Item_00901af0* Find(int iId)
    {
        HasId_0056e5a0 kHasId;
        kHasId.m_id = iId;
        Item_00901af0** ppk = std::find_if(m_kItems.begin()._Myptr, m_kItems.end()._Myptr, kHasId);
        if (ppk != m_kItems.end()._Myptr)
            return *ppk;
        return 0;
    }
};
// src: GUESS (confidence: low)
class Clip_0056e5a0
{
public:
    // src: GUESS (confidence: low)
    virtual void v00();
    virtual void v01();                // src: GUESS (confidence: low)
    virtual void v02();                // src: GUESS (confidence: low)
    virtual void v03();                // src: GUESS (confidence: low)
    virtual void v04();                // src: GUESS (confidence: low)
    virtual bool IsSelectionCurrent(); // +0x14, src: GUESS (confidence: low)
    virtual void v06();                // src: GUESS (confidence: low)
    virtual void v07();                // src: GUESS (confidence: low)
    virtual void v08();                // src: GUESS (confidence: low)
    virtual void Step(float fTime, float fTotal);  // +0x24, src: GUESS (confidence: low)
    virtual void v0a();                // src: GUESS (confidence: low)
    virtual void v0b();                // src: GUESS (confidence: low)
    virtual float GetWeight();         // +0x30, src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    __forceinline Item_00901af0* GetSelected()
    {
        if (IsSelectionCurrent())
            return m_pSelected;
        return m_pList->Find(m_iSelectedId);
    }
    // src: GUESS (confidence: low)
    __forceinline bool IsPlaying() { return m_iSelectedId != -1 && GetSelected() != 0; }
    unsigned char m_pad4[0x28 - 4];  // src: GUESS (confidence: low)
    int m_iSelectedId;               // +0x28, src: GUESS (confidence: low)
    unsigned char m_pad2c[0x50 - 0x2c];  // src: GUESS (confidence: low)
    ClipList_0056e5a0* m_pList;      // +0x50, src: GUESS (confidence: low)
    Item_00901af0* m_pSelected;      // +0x54, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class MemberGetter_008f43d0
{
public:
    // src: GUESS (confidence: low) [0x00859ea0]
    int GetMember() const;
};
// src: GUESS (confidence: low)
class Pose_004f4440
{
public:
    // src: GUESS (confidence: low) [0x004f4440]
    void Mix(int iFirst, struct Mesh_004f5b80* pkMesh, void* pOut);
};
extern int g_ai_05df6038[];  // src: GUESS (confidence: low) [0x05df6038]
extern int g_ai_05df6058[];  // src: GUESS (confidence: low) [0x05df6058]
// src: GUESS (confidence: low)
struct Layers_00579100
{
    // src: GUESS (confidence: low)
    __forceinline Layers_00579100() {}
    float* m_pfWeights;  // src: GUESS (confidence: low)
    int* m_piItems;      // src: GUESS (confidence: low)
    int* m_piA;          // src: GUESS (confidence: low)
    int* m_piB;          // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class InstanceDrawer_005030b0
{
public:
    // src: GUESS (confidence: low) [0x00567a60]
    void PlaceTree(int iNode, Mesh_004f5b80* pkTree, int iPass);
    Layers_00579100 m_kLayers;  // src: GUESS (confidence: low)
};
// A linear congruential generator (the MSVC rand() constants).
// src: GUESS (confidence: low)
class Random_0056e5a0
{
public:
    // src: GUESS (confidence: low)
    __forceinline float Range(float fMin, float fMax)
    {
        ++m_iCalls;
        m_uiSeed = m_uiSeed * 214013 + 2531011;
        if (m_uiModulus > 0)
            m_uiSeed %= m_uiModulus;
        float fFraction = (float)((double)m_uiSeed * m_dScale);
        return fFraction * (fMax - fMin) + fMin;
    }

private:
    unsigned int m_uiSeed;     // +0x00, src: GUESS (confidence: low)
    int m_iCalls;              // +0x04, src: GUESS (confidence: low)
    int m_pad08;               // src: GUESS (confidence: low)
    unsigned int m_uiModulus;  // +0x0c, src: GUESS (confidence: low)
    double m_dScale;           // +0x10, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Light_0056e5a0
{
    char m_ac00[0x40];  // src: GUESS (confidence: low)
    bool m_bFlickers;   // +0x40, src: GUESS (confidence: low)
    char m_ac41[0x1f];  // src: GUESS (confidence: low)
    float m_fX;         // +0x60, src: GUESS (confidence: low)
    float m_fY;         // +0x64, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Instance_0056e5a0
{
    char m_ac00[0x4c];                         // src: GUESS (confidence: low)
    std::vector<Clip_0056e5a0*> m_kClips;  // +0x4c, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class LightSet_0056ca10
{
public:
    // src: GUESS (confidence: low) [0x0056ca10]
    void WeighLights();
};
// src: GUESS (confidence: low)
class Scene_005853d0
{
public:
    // src: GUESS (confidence: low) [0x0056e5a0]
    void Advance(float fTime);

private:
    char m_ac000[0x84];               // src: GUESS (confidence: low)
    Instance_0056e5a0* m_pkInstance;  // +0x084, src: GUESS (confidence: low)
    char m_ac088[8];                  // src: GUESS (confidence: low)
    Mesh_004f5b80 m_kNodes;           // +0x090, src: GUESS (confidence: low)
    char m_ac0b8[0x28];               // src: GUESS (confidence: low)
    Light_0056e5a0* m_pkLights;       // +0x0e0, src: GUESS (confidence: low)
    unsigned int m_uiLights;          // +0x0e4, src: GUESS (confidence: low)
    char m_ac0e8[0x400];              // src: GUESS (confidence: low)
    float m_fTotal;                   // +0x4e8, src: GUESS (confidence: low)
    Random_0056e5a0 m_kRandom;        // +0x4f0, src: GUESS (confidence: low)
};

void Scene_005853d0::Advance(float fTime)
{
    Instance_0056e5a0* const pkInstance = m_pkInstance;
    if (!pkInstance)
        return;
    m_fTotal += fTime;
    for (std::vector<Clip_0056e5a0*>::iterator it = pkInstance->m_kClips.begin(); it != pkInstance->m_kClips.end(); ++it)
        (*it)->Step(fTime, m_fTotal);
    void* apOut[128];
    memset(apOut, 0, sizeof(apOut));
    std::vector<Clip_0056e5a0*>& kClips = pkInstance->m_kClips;
    int iClips = kClips.size();
    if (iClips != 0)
    {
        int aiItems[64];
        float afWeights[64];
        memset(aiItems, 0, sizeof(aiItems));
        InstanceDrawer_005030b0 kDrawer;
        for (unsigned int i = 0; i < kClips.size(); ++i)
        {
            Clip_0056e5a0* const pkClip = kClips[i];
            if (pkClip->IsPlaying())
            {
                aiItems[i] = ((MemberGetter_008f43d0*)pkClip)->GetMember();
                afWeights[i] = pkClip->GetWeight();
            }
        }
        kDrawer.m_kLayers.m_pfWeights = afWeights;
        kDrawer.m_kLayers.m_piItems = aiItems;
        kDrawer.m_kLayers.m_piA = g_ai_05df6058;
        kDrawer.m_kLayers.m_piB = g_ai_05df6038;
        kDrawer.PlaceTree(0, &m_kNodes, (int)apOut);
    }
    else
    {
        Pose_004f4440 kPose;
        kPose.Mix(0, &m_kNodes, apOut);
    }
    for (unsigned int i = 0; i < m_uiLights; ++i)
    {
        if (m_pkLights[i].m_bFlickers)
        {
            m_pkLights[i].m_fX = m_kRandom.Range(-1.0f, 1.0f);
            m_pkLights[i].m_fY = m_kRandom.Range(-1.0f, 1.0f);
        }
    }
    ((LightSet_0056ca10*)this)->WeighLights();
}
