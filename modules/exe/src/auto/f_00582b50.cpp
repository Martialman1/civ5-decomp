// c5d-cflags: -/EHsc -/GL +/GS-
// c5d-review: volatile on the text's last reset keeps that store, which the compiler leaves out otherwise.
// Unpacks the picture of a leader's scene, on the graphics card when it can, else in the memory of the program.
#include <string.h>

// src: GUESS (confidence: low) [0x0045e060]
void FStringFree(void* pBlock);
// src: GUESS (confidence: low) [0x0045e5c0]
void* GetInitData_005171e0();
// src: GUESS (confidence: low)
struct Header_005171e0
{
    int m_iSize;
    int m_iLength;
    short m_sReferences;
    short m_sNoFree;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct String_005171e0
{
    // src: GUESS (confidence: low)
    __forceinline String_005171e0() { m_pszData = (char*)((Header_005171e0*)GetInitData_005171e0() + 1); }
    // src: GUESS (confidence: low)
    __forceinline ~String_005171e0() { Release(); }
    // Gives the block back; the shared empty text and fixed buffers stay.
    // src: GUESS (confidence: low)
    __forceinline void Release()
    {
        Header_005171e0* pkHeader = (Header_005171e0*)m_pszData - 1;
        if (pkHeader != 0 && pkHeader != GetInitData_005171e0() && pkHeader->m_sNoFree == 0)
            FStringFree(pkHeader);
        m_pszData = 0;
        *(char* volatile*)&m_pszData = (char*)((Header_005171e0*)GetInitData_005171e0() + 1);
    }
    // src: GUESS (confidence: low) [0x0045f8c0]
    void __cdecl Format(const char* szFormat, ...);
    char* m_pszData;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class FixedBuffer_005171e0
{
public:
    // src: GUESS (confidence: low) [0x00423ec0]
    explicit FixedBuffer_005171e0(String_005171e0& kOwner);
    int m_ai00[0x43];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Owner_004928f0
{
public:
    // src: GUESS (confidence: low) [0x004928f0]
    void Post(void* pText);
};
// src: GUESS (confidence: low) [0x00b49338]
extern Owner_004928f0* g_pkMessages_00582b50;

// The program holds these texts more than once.
// src: EXE [0x0095d948]
extern const char g_szTechnique_0095d948[];
// src: EXE [0x0095d95c]
extern const char g_szTechnique_0095d95c[];
// src: EXE [0x0095d970]
extern const char g_szTechnique_0095d970[];
// src: EXE [0x0095d984]
extern const char g_szTechnique_0095d984[];
// src: EXE [0x0095d998]
extern const char g_szTechnique_0095d998[];

// src: GUESS (confidence: low)
struct Color_00582b50
{
    __forceinline Color_00582b50(float fR, float fG, float fB, float fA) : m_fR(fR), m_fG(fG), m_fB(fB), m_fA(fA) {}
    __forceinline Color_00582b50(const Color_00582b50& k) : m_fR(k.m_fR), m_fG(k.m_fG), m_fB(k.m_fB), m_fA(k.m_fA) {}
    float m_fR;
    float m_fG;
    float m_fB;
    float m_fA;
};
struct CmdBuf_008cfdc0;
class Queue_005e43e0;
// src: GUESS (confidence: low)
class DrawBatchQueue_008339b0
{
public:
    // src: GUESS (confidence: low) [0x008339b0]
    unsigned int BeginBatch(void* pTarget, void* pTarget1, void* pTarget2, void* pTarget3, void* pDepth,
                            unsigned int uiKind, void* pState, void* pTechnique, float fSortKey, bool bA, bool bB,
                            unsigned int uiPass);
};
// src: GUESS (confidence: low)
class CmdQueue_008ccd80 : public DrawBatchQueue_008339b0
{
public:
    // src: GUESS (confidence: low) [0x00832e00]
    void PushEntry(int iMesh, int iEffect, short sTechnique);
};
// src: GUESS (confidence: low)
class UnkEntryWriter_00833ba0 : public CmdQueue_008ccd80
{
public:
    // src: GUESS (confidence: low) [0x00833ba0]
    int Commit();
};
// The list of things to draw.
// src: GUESS (confidence: low)
class Queue_00582b50 : public UnkEntryWriter_00833ba0
{
public:
    // src: GUESS (confidence: low) [0x008338b0]
    unsigned int BeginBatch(int iTarget, int iSlice, int iLevel, int iDepth, unsigned int uiKind, unsigned int uiState,
                            const char* szTechnique, Color_00582b50 kClear, float fSortKey, bool bA, bool bB,
                            unsigned int uiPass);
};

// src: GUESS (confidence: low)
struct D3DXMATRIX
{
    float m[4][4];
};
// The first constants of the technique.
// src: GUESS (confidence: low)
struct Base_00582b50
{
    float m_af00[28];
    float m_fLevel;    // +0x70, src: GUESS (confidence: low)
    float m_af74[3];
};
// src: GUESS (confidence: low)
struct Constants_006c00c0
{
    Base_00582b50 m_kBase;
    float m_fPass;     // +0x80, src: GUESS (confidence: low)
    float m_af84[3];
};
// src: GUESS (confidence: low)
class ConstantBuffer_005e43e0
{
public:
    // src: GUESS (confidence: low) [0x007e1470]
    D3DXMATRIX* Map(Queue_005e43e0* pkQueue);
    // src: GUESS (confidence: low) [0x0085b020]
    void Unmap();
};
// src: GUESS (confidence: low)
class ConstantBuffer_006c00c0
{
public:
    // src: GUESS (confidence: low) [0x007e1450]
    Constants_006c00c0* Lock(CmdBuf_008cfdc0* pkQueue);
    // src: GUESS (confidence: low) [0x0085b020]
    void Unlock();
};
// src: GUESS (confidence: low)
template <class T> struct Effect_00582b50
{
    int m_i00;
    int m_iEffect;      // src: GUESS (confidence: low)
    int m_ai08[2];
    T* m_pkConstants;   // src: GUESS (confidence: low)
};

// What to draw with.
// src: GUESS (confidence: low)
struct UnkRecord80_0313de88
{
    int m_i00;
    int m_i04;
    int m_i08;
    int m_i0c;
    char m_ac10[0x8];
    short m_sTarget;     // +0x18, src: GUESS (confidence: low)
    short m_sSource;     // +0x1a, src: GUESS (confidence: low)
    char m_ac1c[0x30];
    short m_sSampler;    // +0x4c, src: GUESS (confidence: low)
    char m_ac4e[0x2e];
    unsigned char m_uc7c;  // src: GUESS (confidence: low)
    bool m_b7d;            // src: GUESS (confidence: low)
    bool m_b7e;            // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Record_00560780
{
    char m_ac000[0x28c];
    unsigned int m_uiWidth;   // src: GUESS (confidence: low)
    unsigned int m_uiHeight;  // src: GUESS (confidence: low)
    unsigned int m_uiLevels;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Game_00560780
{
public:
    // src: GUESS (confidence: low) [0x00822900]
    Record_00560780* GetRecord(unsigned int uiTexture);
};
// src: GUESS (confidence: low)
class Textures_0082c5b0
{
public:
    // src: GUESS (confidence: low) [0x0082c5b0]
    int Create(int iTexture, int iLevel);
};
// src: GUESS (confidence: low)
class HandleUser_0082a0e0
{
public:
    // src: GUESS (confidence: low) [0x0082ca50]
    void AcquireRecord(UnkRecord80_0313de88** ppkRecord, unsigned int* puiHandle, short sFlags);
    // src: GUESS (confidence: low) [0x0082a0e0]
    int ReleaseHandle(unsigned int uiHandle);
};
// src: GUESS (confidence: low) [0x02ea1430]
extern HandleUser_0082a0e0* g_pkRenderer_00582b50;
// src: GUESS (confidence: low)
class Cache_004b8280
{
public:
    // src: GUESS (confidence: low) [0x0045a540]
    void Release(int iItem);
};
// src: GUESS (confidence: low) [0x03fcf180]
extern Cache_004b8280 g_kCache_03fcf180;
// src: GUESS (confidence: low) [0x00c2e4f4]
extern int g_iTarget_00c2e4f4;
// src: GUESS (confidence: low) [0x00c164c1]
extern bool g_bOldDecompress_00c164c1;

// src: GUESS (confidence: low)
class BufferOwner_0082f4f0
{
public:
    // src: GUESS (confidence: low) [0x0082f4f0]
    void FreeBuffer();
};
// A picture in the memory.
// src: GUESS (confidence: low)
class TextureData_0082f020
{
public:
    // src: GUESS (confidence: low) [0x0082f020]
    TextureData_0082f020(int iFormat, int iType, unsigned int uiWidth, unsigned int uiHeight, unsigned int uiDepth,
                         unsigned int uiLevels, unsigned int uiFlags, unsigned char* pucData, int iUnused);
    // src: GUESS (confidence: low)
    __forceinline ~TextureData_0082f020() { ((BufferOwner_0082f4f0*)this)->FreeBuffer(); }

    char m_ac000[0x328];  // src: GUESS (confidence: low)
};
class Source_0083ae00;
struct Description_0083d840;
// src: GUESS (confidence: low)
class Owner_0083a9e0
{
public:
    // src: GUESS (confidence: low) [0x0083a9a0]
    void AllocBlock(unsigned int uiSize);
    // src: GUESS (confidence: low) [0x0083a9e0]
    void ReleaseBlock();
};
// src: GUESS (confidence: low)
class Owner_0083ae00
{
public:
    // src: GUESS (confidence: low) [0x0083ae00]
    void SetSource(Source_0083ae00* pkSource);
};
// src: GUESS (confidence: low)
class Texture_0083d8f0
{
public:
    // src: GUESS (confidence: low) [0x0083d8f0]
    bool Load(int iSize, int iFlags);
};
// src: GUESS (confidence: low)
class LayerStack_0083d730
{
public:
    // src: GUESS (confidence: low) [0x0083d840]
    bool Finish(Description_0083d840* pkOut);
};
// Unpacks a picture in the memory.
// src: GUESS (confidence: low)
struct Unpacker_00c2e158
{
    int m_ai00[2];
    int m_i08;           // src: GUESS (confidence: low)
    int m_i0c;
    int m_i10;           // src: GUESS (confidence: low)
    int m_ai14[0x7f];
    void* m_pBlock;      // +0x210, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00c2e158]
extern Unpacker_00c2e158 g_kUnpacker_00c2e158;

// The packed picture.
// src: GUESS (confidence: low)
struct Info_00582b50
{
    int m_ai00[3];
    int m_iLevels;       // src: GUESS (confidence: low)
    int m_ai10[7];
    int m_iFirstSmall;   // +0x2c, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Source_00582b50
{
    int m_iTexture;                  // src: GUESS (confidence: low)
    int m_i04;
    Source_0083ae00* m_pkData;       // src: GUESS (confidence: low)
    int m_iMesh;                     // src: GUESS (confidence: low)
    Info_00582b50* m_pkInfo;         // src: GUESS (confidence: low)
    int m_ai14[3];
    Constants_006c00c0 m_kConstants;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Decompressor_00582b50
{
public:
    // src: GUESS (confidence: low) [0x00582b50]
    void Run(int iUnused);

private:
    int m_ai00[4];
    Source_00582b50* m_pkSource;     // src: GUESS (confidence: low)
    unsigned char* m_pucData;        // src: GUESS (confidence: low)
    unsigned int m_uiPassFirst;      // src: GUESS (confidence: low)
    unsigned int m_uiPassSecond;     // src: GUESS (confidence: low)
    unsigned int m_auiPasses[12];    // src: GUESS (confidence: low)
    Queue_00582b50* m_pkQueue;       // src: GUESS (confidence: low)
    Effect_00582b50<ConstantBuffer_005e43e0>* m_pkUnpack;  // src: GUESS (confidence: low)
    Effect_00582b50<ConstantBuffer_006c00c0>* m_pkLevels;  // src: GUESS (confidence: low)
    int m_iFlags;                    // src: GUESS (confidence: low)
    bool m_bBusy;                    // src: GUESS (confidence: low)
};

void Decompressor_00582b50::Run(int)
{
    if (m_pkSource->m_iMesh != 0)
    {
        m_pkQueue->DrawBatchQueue_008339b0::BeginBatch((void*)g_iTarget_00c2e4f4, 0, 0, 0, 0, 9, (void*)0x20,
                                                       (void*)g_szTechnique_0095d948, 1.0f, false, false,
                                        m_uiPassFirst);
        Base_00582b50* pkFirstBase = (Base_00582b50*)m_pkUnpack->m_pkConstants->Map((Queue_005e43e0*)m_pkQueue);
        *pkFirstBase = m_pkSource->m_kConstants.m_kBase;
        m_pkUnpack->m_pkConstants->Unmap();
        m_pkQueue->PushEntry(m_pkSource->m_iMesh, m_pkUnpack->m_iEffect, 0);
        m_pkQueue->Commit();

        m_pkQueue->DrawBatchQueue_008339b0::BeginBatch((void*)g_iTarget_00c2e4f4, 0, 0, 0, 0, 9, (void*)0x20,
                                                       (void*)g_szTechnique_0095d95c, 1.0f, false, false,
                                        m_uiPassSecond);
        Base_00582b50* pkSecondBase = (Base_00582b50*)m_pkUnpack->m_pkConstants->Map((Queue_005e43e0*)m_pkQueue);
        *pkSecondBase = m_pkSource->m_kConstants.m_kBase;
        m_pkUnpack->m_pkConstants->Unmap();
        m_pkQueue->PushEntry(m_pkSource->m_iMesh, m_pkUnpack->m_iEffect, 1);
        m_pkQueue->Commit();

        if (g_bOldDecompress_00c164c1)
        {
            const int iSmall = m_pkSource->m_pkInfo->m_iFirstSmall;
            for (int i = m_pkSource->m_pkInfo->m_iLevels - 1; i >= 0; --i)
            {
                m_pkQueue->BeginBatch(m_pkSource->m_iTexture, 0, i, 0, 9, 0x20, g_szTechnique_0095d970,
                                      Color_00582b50(0.0f, 0.0f, 0.0f, 0.0f), 1.0f, false, false, 0);
                Constants_006c00c0* pkConstants = m_pkLevels->m_pkConstants->Lock((CmdBuf_008cfdc0*)m_pkQueue);
                *pkConstants = m_pkSource->m_kConstants;
                pkConstants->m_kBase.m_fLevel = (float)i;
                m_pkLevels->m_pkConstants->Unlock();

                const int iView = i >= iSmall ? 0
                    : ((Textures_0082c5b0*)g_pkRenderer_00582b50)->Create(m_pkSource->m_iTexture, i + 1);
                UnkRecord80_0313de88* pkMesh;
                unsigned int uiMesh;
                g_pkRenderer_00582b50->AcquireRecord(&pkMesh, &uiMesh, 0x40);
                pkMesh->m_i0c = 2;
                pkMesh->m_i04 = 1;
                pkMesh->m_i08 = 1;
                pkMesh->m_uc7c = 2;
                pkMesh->m_sTarget = (short)g_iTarget_00c2e4f4;
                pkMesh->m_sSource = (short)iView;
                pkMesh->m_b7e = true;
                pkMesh->m_sSampler = 5;
                if (i >= iSmall)
                    m_pkQueue->PushEntry(uiMesh, m_pkLevels->m_iEffect, 0);
                else
                    m_pkQueue->PushEntry(uiMesh, m_pkLevels->m_iEffect, 1);
                m_pkQueue->Commit();
                g_pkRenderer_00582b50->ReleaseHandle(uiMesh);
                g_kCache_03fcf180.Release(iView);
            }
        }
        else
        {
            UnkRecord80_0313de88* pkFirst;
            unsigned int uiFirst;
            g_pkRenderer_00582b50->AcquireRecord(&pkFirst, &uiFirst, 0x40);
            pkFirst->m_i0c = 2;
            pkFirst->m_i04 = 1;
            pkFirst->m_i08 = 1;
            pkFirst->m_uc7c = 0;
            const int iSmall = m_pkSource->m_pkInfo->m_iFirstSmall;
            const int iLevels = m_pkSource->m_pkInfo->m_iLevels;
            for (int i = iLevels - 1; i >= 0; --i)
            {
                m_pkQueue->DrawBatchQueue_008339b0::BeginBatch((void*)g_iTarget_00c2e4f4, 0, 0, 0, 0, 9, (void*)0x20,
                                                               (void*)g_szTechnique_0095d984, 1.0f, false, false,
                                        m_auiPasses[i]);
                float fLevel;
                Constants_006c00c0* pkConstants = m_pkLevels->m_pkConstants->Lock((CmdBuf_008cfdc0*)m_pkQueue);
                pkConstants->m_kBase = m_pkSource->m_kConstants.m_kBase;
                fLevel = (float)i;
                pkConstants->m_kBase.m_fLevel = fLevel;
                pkConstants->m_fPass = 0.0f;
                m_pkLevels->m_pkConstants->Unlock();
                if (i >= iSmall)
                    m_pkQueue->PushEntry(uiFirst, m_pkLevels->m_iEffect, 3);
                else if (i == iSmall - 1)
                    m_pkQueue->PushEntry(uiFirst, m_pkLevels->m_iEffect, 4);
                else
                {
                    m_pkQueue->PushEntry(uiFirst, m_pkLevels->m_iEffect, 5);
                    for (unsigned int ui = 1; ui < 4; ++ui)
                    {
                        pkConstants = m_pkLevels->m_pkConstants->Lock((CmdBuf_008cfdc0*)m_pkQueue);
                        pkConstants->m_kBase = m_pkSource->m_kConstants.m_kBase;
                        pkConstants->m_kBase.m_fLevel = fLevel;
                        pkConstants->m_fPass = (float)(int)ui;
                        m_pkLevels->m_pkConstants->Unlock();
                        m_pkQueue->PushEntry(uiFirst, m_pkLevels->m_iEffect, 5);
                    }
                }
                m_pkQueue->Commit();
            }

            UnkRecord80_0313de88* pkSecond;
            unsigned int uiSecond;
            g_pkRenderer_00582b50->AcquireRecord(&pkSecond, &uiSecond, 0x40);
            pkSecond->m_i0c = 2;
            pkSecond->m_i04 = 1;
            pkSecond->m_i08 = 1;
            pkSecond->m_uc7c = 1;
            pkSecond->m_sTarget = (short)g_iTarget_00c2e4f4;
            for (int i = 0; i < iLevels; ++i)
            {
                m_pkQueue->BeginBatch(m_pkSource->m_iTexture, 0, i, 0, 9, 0x20, g_szTechnique_0095d998,
                                      Color_00582b50(0.0f, 0.0f, 0.0f, 0.0f), 1.0f, false, false, 0);
                Constants_006c00c0* pkConstants = m_pkLevels->m_pkConstants->Lock((CmdBuf_008cfdc0*)m_pkQueue);
                *pkConstants = m_pkSource->m_kConstants;
                pkConstants->m_kBase.m_fLevel = (float)i;
                m_pkLevels->m_pkConstants->Unlock();
                if (i >= iSmall)
                    m_pkQueue->PushEntry(uiSecond, m_pkLevels->m_iEffect, 6);
                else
                    m_pkQueue->PushEntry(uiSecond, m_pkLevels->m_iEffect, 7);
                m_pkQueue->Commit();
            }
            g_pkRenderer_00582b50->ReleaseHandle(uiFirst);
            g_pkRenderer_00582b50->ReleaseHandle(uiSecond);
        }
    }
    else
    {
        Record_00560780* pkRecord = ((Game_00560780*)g_pkRenderer_00582b50)->GetRecord(m_pkSource->m_iTexture);
        const unsigned int uiSize = pkRecord->m_uiWidth > pkRecord->m_uiHeight ? pkRecord->m_uiWidth
            : pkRecord->m_uiHeight;
        TextureData_0082f020 kData(0x1c, 0, pkRecord->m_uiWidth, pkRecord->m_uiHeight, 1, pkRecord->m_uiLevels, 1,
                                   m_pucData, 0);
        ((Owner_0083a9e0*)&g_kUnpacker_00c2e158)->AllocBlock(pkRecord->m_uiWidth * pkRecord->m_uiHeight);
        if (g_kUnpacker_00c2e158.m_pBlock != 0)
        {
            g_kUnpacker_00c2e158.m_i08 = m_pkSource->m_i04;
            g_kUnpacker_00c2e158.m_i10 = 0;
            ((Owner_0083ae00*)&g_kUnpacker_00c2e158)->SetSource(m_pkSource->m_pkData);
            ((Texture_0083d8f0*)&g_kUnpacker_00c2e158)->Load(uiSize, m_iFlags);
            ((LayerStack_0083d730*)&g_kUnpacker_00c2e158)->Finish((Description_0083d840*)&kData);
            ((Owner_0083a9e0*)&g_kUnpacker_00c2e158)->ReleaseBlock();
        }
        else
        {
            String_005171e0 strText;
            FixedBuffer_005171e0 kBuffer(strText);
            strText.Format("Unable to allocate temp space for decompression: width %d, height %d, total %d ",
                           pkRecord->m_uiWidth, pkRecord->m_uiHeight,
                           (pkRecord->m_uiWidth * pkRecord->m_uiHeight * 4 - 1) * 8 / 3);
            g_pkMessages_00582b50->Post(strText.m_pszData);
        }
    }
    m_bBusy = false;
}
