// c5d-cflags: -/EHsc -/GL +/GS-
// c5d-review: ListDraws_005c7c10 is repeated here as a static noinline function, and Create_005cb1f0 is one too,
// because their arguments come in registers.
// c5d-review: Post is declared noalias, because the original keeps the order of the stores around its call only then.
// Makes the model of a finished job: lists what is to be drawn, sets the object up with it, and takes the entry out of the
// list again when something is missing.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// src: SDK [0x0045e080]
void FireFreeAligned(void* pBlock);
// src: SDK
template <class T, bool bPODType> class BaseVector
{
public:
    // src: SDK
    struct FDefaultFastVectorAllocator
    {
        // src: SDK
        static void FreeAligned(void* pBlock) { FireFreeAligned(pBlock); }
    };
    // src: SDK
    T* m_pData;
    // src: SDK
    unsigned int m_uiCurrSize;
    // src: SDK
    unsigned int m_uiCurrMaxSize;
};
// src: SDK
template <class T, bool bPODType, unsigned int AllocPool, unsigned int nSubID,
          class FAST_VEC_ALLOC = typename BaseVector<T, bPODType>::FDefaultFastVectorAllocator>
class FFastVector : public BaseVector<T, bPODType>
{
public:
    // src: SDK
    __forceinline FFastVector()
    {
        this->m_uiCurrSize = 0;
        this->m_uiCurrMaxSize = 0;
        this->m_pData = 0;
    }
    // src: SDK
    __forceinline ~FFastVector() { FAST_VEC_ALLOC::FreeAligned(this->m_pData); }
    // src: SDK
    void GrowSize(unsigned int uiFit);
    // src: SDK
    __forceinline unsigned int Fit(unsigned int uiSize)
    {
        if (uiSize > this->m_uiCurrMaxSize)
            GrowSize(uiSize);
        return uiSize < this->m_uiCurrMaxSize ? uiSize : this->m_uiCurrMaxSize;
    }
    // src: SDK
    __forceinline unsigned int size() const { return this->m_uiCurrSize; }
};
// A mesh of a model.
// src: GUESS (confidence: low)
struct Mesh_005c7c10
{
    int m_ai00[80];  // src: GUESS (confidence: low)
    int m_iFirstIndex;  // src: GUESS (confidence: low)
    unsigned int m_uiCount;  // src: GUESS (confidence: low)
    int m_iFirstVertex;  // src: GUESS (confidence: low)
    int m_iLastVertex;  // src: GUESS (confidence: low)
    int m_i150;  // src: GUESS (confidence: low)
    int m_i154;  // src: GUESS (confidence: low)
    unsigned short m_us158;  // src: GUESS (confidence: low)
    unsigned short m_usBones;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
// src: GUESS (confidence: low)
// src: GUESS (confidence: low)
struct Mesh_005cac60
{
    char m_ac00[0x60];  // src: GUESS (confidence: low)
    char m_ac60[0x10];  // src: GUESS (confidence: low)
    char m_ac70[0x10];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Model_005c7c10
{
    Mesh_005c7c10 m_akMeshes[16];  // src: GUESS (confidence: low)
    char m_ac15c0[0x180];  // src: GUESS (confidence: low)
    unsigned int m_uiMeshes;  // src: GUESS (confidence: low)
    int m_i1744;  // src: GUESS (confidence: low)
    int m_iBonesPerKind;  // src: GUESS (confidence: low)
    char m_ac174c[0x24];  // src: GUESS (confidence: low)
    bool m_bOwnBones;  // src: GUESS (confidence: low)
    char m_ac1771[0xf];  // src: GUESS (confidence: low)
    Mesh_005cac60 m_kMesh;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Instance_005c7c10
{
    int m_ai00[16];  // src: GUESS (confidence: low)
    unsigned int m_uiMesh;  // src: GUESS (confidence: low)
};
// What one draw needs.
// src: GUESS (confidence: low)
struct Draw_005c7c10
{
    unsigned int m_uiInstance;  // src: GUESS (confidence: low)
    int m_iFirstIndex;  // src: GUESS (confidence: low)
    unsigned int m_uiCount;  // src: GUESS (confidence: low)
    int m_iFirstVertex;  // src: GUESS (confidence: low)
    int m_iVertices;  // src: GUESS (confidence: low)
    int m_i14;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Elem_005c8660
{
    int m_ai[6];  // src: GUESS (confidence: low)
};
// The attachments of a model.
// src: GUESS (confidence: low)
class Attachments_005cac60
{
public:
    Draw_005c7c10* m_pkDraws;  // src: GUESS (confidence: low)
    int m_i04;  // src: GUESS (confidence: low)
    const Model_005c7c10* m_pkModel;  // src: GUESS (confidence: low)
    const Instance_005c7c10* m_pkInstances;  // src: GUESS (confidence: low)
    int m_i10;  // src: GUESS (confidence: low)
    unsigned int m_uiCount;  // src: GUESS (confidence: low)
    int m_iFirstBone;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Matrix_005c9ab0;
// src: GUESS (confidence: low)
struct Shader_005c9ab0;
// src: GUESS (confidence: low)
class Class_0066d1d0;
// src: GUESS (confidence: low)
class Lists_008eb230
{
public:
    // src: GUESS (confidence: low) [0x00850e90]
    bool HasEntries() const;
};
// src: GUESS (confidence: low)
struct Asset_004e8950;
// src: GUESS (confidence: low)
struct Holder_004e8950;
// src: GUESS (confidence: low)
struct Order_008504c0;
// src: GUESS (confidence: low)
class Models_004e8950
{
public:
    // src: GUESS (confidence: low) [0x004e8950]
    bool Create(const Asset_004e8950* pkAsset, Holder_004e8950& kHolder, int iFirst, int iCount,
                const Order_008504c0* pkOrder);
};
// src: GUESS (confidence: low)
class VectorA_005cb1f0
{
public:
    // src: GUESS (confidence: low)
    VectorA_005cb1f0& operator=(const VectorA_005cb1f0& k);
};
// src: GUESS (confidence: low)
class VectorB_005cb1f0
{
public:
    // src: GUESS (confidence: low)
    VectorB_005cb1f0& operator=(const VectorB_005cb1f0& k);
};
// src: GUESS (confidence: low)
class FieldHolder_00717ec0
{
public:
    // src: GUESS (confidence: low) [0x00680350]
    int GetValue() const;
};
// src: GUESS (confidence: low)
class Object_005c79f0
{
public:
    // src: GUESS (confidence: low) [0x005c79f0]
    bool Allocate(int iItems);
    // src: GUESS (confidence: low) [0x005c76d0]
    void SetLayer(unsigned char ucLayer, float fTime, float fFrom);
    int m_ai00[2];  // src: GUESS (confidence: low)
    float m_fStart;  // src: GUESS (confidence: low)
    float m_fSpeed;  // src: GUESS (confidence: low)
    unsigned int m_uiSort;  // src: GUESS (confidence: low)
    int m_ai14[2];  // src: GUESS (confidence: low)
    unsigned int m_uiBones;  // src: GUESS (confidence: low)
    unsigned int m_uiModel;  // src: GUESS (confidence: low)
    int m_i24;  // src: GUESS (confidence: low)
    unsigned char m_ucKind : 2;  // src: GUESS (confidence: low)
    unsigned char m_ucPasses : 4;  // src: GUESS (confidence: low)
    unsigned char m_bAttached : 1;  // src: GUESS (confidence: low)
    unsigned char m_ucUnknown : 1;  // src: GUESS (confidence: low)
    int m_iKind;  // src: GUESS (confidence: low)
    Instance_005c7c10 m_akParts[16];  // src: GUESS (confidence: low)
    int m_ai470[2];  // src: GUESS (confidence: low)
    unsigned int m_uiParts;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Class_00527ee0
{
public:
    // src: GUESS (confidence: low) [0x005c7440]
    char* GetOffset();
};
// src: GUESS (confidence: low)
class Class_00470fd0
{
public:
    // src: GUESS (confidence: low) [0x005c7470]
    void SetBits(unsigned char uc);
};
// src: GUESS (confidence: low) [0x005cac60]
bool AddAttachments_005cac60(const Mesh_005cac60& kFrom, Mesh_005cac60& kTo, Attachments_005cac60& kAttachments);
// src: GUESS (confidence: low) [0x005c9ab0]
void AddParts_005c9ab0(Class_0066d1d0* pkModel, Shader_005c9ab0* pkShader, const Matrix_005c9ab0* pkWorld);

// src: GUESS (confidence: low) [0x005c7c10]
static __declspec(noinline) void ListDraws_005c7c10(const Model_005c7c10* pkModel,
                                                    const Instance_005c7c10* pkInstances, Draw_005c7c10* pkDraws,
                        unsigned int uiInstances, unsigned int& uiDraws, unsigned int& uiBones)
{
    uiBones = 0;
    uiDraws = 0;
    if (!pkModel || !pkInstances || !pkDraws)
        return;
    unsigned int uiMeshes = pkModel->m_uiMeshes;
    for (unsigned int i = 0; i < uiInstances; ++i)
    {
        if (pkInstances[i].m_uiMesh < uiMeshes)
        {
            const Mesh_005c7c10& kMesh = pkModel->m_akMeshes[pkInstances[i].m_uiMesh];
            if (kMesh.m_uiCount > 0)
            {
                Draw_005c7c10& kDraw = pkDraws[uiDraws];
                kDraw.m_uiInstance = i;
                kDraw.m_iFirstIndex = kMesh.m_iFirstIndex;
                kDraw.m_uiCount = kMesh.m_uiCount;
                kDraw.m_iFirstVertex = kMesh.m_iFirstVertex;
                kDraw.m_iVertices = kMesh.m_iLastVertex + 1;
                kDraw.m_i14 = kMesh.m_i150;
                ++uiDraws;
            }
            uiBones += kMesh.m_usBones;
        }
    }
}
// src: GUESS (confidence: low) [0x00b9bb90]
class Pool_005208d0;
// src: GUESS (confidence: low) [0x00b9bb90]
extern Pool_005208d0 g_kObject_00b9bb90;
// What an object is made from.
// src: GUESS (confidence: low)
struct Order_005cb1f0
{
    Object_005c79f0* m_pkObject;  // src: GUESS (confidence: low)
    const Model_005c7c10* m_pkModel;  // src: GUESS (confidence: low)
    Pool_005208d0* m_pkPool;  // src: GUESS (confidence: low)
    const Matrix_005c9ab0* m_pkWorld;  // src: GUESS (confidence: low)
    Attachments_005cac60 m_kAttachments;  // src: GUESS (confidence: low)
    unsigned int m_uiBones;  // src: GUESS (confidence: low)
    float m_fSpeed;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x005cb1f0]
static __declspec(noinline) bool Create_005cb1f0(Order_005cb1f0* pkOrder)
{
    const Model_005c7c10* pkModel = pkOrder->m_pkModel;
    bool bMade = false;
    if (pkModel && pkModel->m_uiMeshes != 0)
    {
        Object_005c79f0* pkObject = pkOrder->m_pkObject;
        if (pkObject->Allocate(pkOrder->m_uiBones))
        {
            const Mesh_005cac60* const pkFrom = &pkModel->m_kMesh;
            Mesh_005cac60* pkMesh = (Mesh_005cac60*)((const FieldHolder_00717ec0*)pkObject)->GetValue();
            if (AddAttachments_005cac60(*pkFrom, *pkMesh, pkOrder->m_kAttachments))
            {
                pkObject->m_bAttached = true;
                if (pkModel->m_bOwnBones)
                {
                    *(VectorA_005cb1f0*)pkMesh->m_ac70 = *(const VectorA_005cb1f0*)pkFrom->m_ac70;
                    *(VectorB_005cb1f0*)pkMesh->m_ac60 = *(const VectorB_005cb1f0*)pkFrom->m_ac60;
                    Holder_004e8950& kHolder = *(Holder_004e8950*)((Class_00527ee0*)pkObject)->GetOffset();
                    Models_004e8950 kModels;
                    kModels.Create((const Asset_004e8950*)pkMesh, kHolder, 0, -1, 0);
                }
            }
            pkObject->m_fSpeed = pkOrder->m_fSpeed;
            const float fRandom = (float)rand() * (1.0f / 32767.0f);
            pkObject->m_fStart = fRandom * 25.0f;
            pkObject->SetLayer(pkObject->m_ucPasses, pkObject->m_fSpeed, 0.0f);
            ((Class_00470fd0*)pkObject)->SetBits(pkObject->m_ucKind);
            AddParts_005c9ab0((Class_0066d1d0*)pkOrder->m_pkObject, (Shader_005c9ab0*)pkOrder->m_pkModel,
                pkOrder->m_pkWorld);
            bMade = ((const Lists_008eb230*)((const FieldHolder_00717ec0*)pkObject)->GetValue())->HasEntries();
            if (pkObject->m_uiBones > 0)
                bMade = bMade || pkObject->m_uiSort <= pkObject->m_uiBones;
        }
    }
    return bMade;
}
typedef void (*Call_0065a5d0)();
// src: GUESS (confidence: low)
struct Block_0065a5d0
{
    void* m_pkOwner;  // src: GUESS (confidence: low)
    Call_0065a5d0 m_pfnRun;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Id_0065a5d0
{
    // src: GUESS (confidence: low)
    Id_0065a5d0(int iId) : m_iId(iId) {}
    int m_iId;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Commands_0065a5d0
{
public:
    // src: GUESS (confidence: low) [0x0065a5d0]
    __declspec(noalias) void Post(Id_0065a5d0 kId, const Block_0065a5d0* pkSecond, const Block_0065a5d0* pkFirst,
                                  Call_0065a5d0 pfnCall, int iBuffer);
    char m_ac00[0x30];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x005ca520]
void RemoveEntry_005ca520();
// src: GUESS (confidence: low)
class World_005ca2f0
{
public:
    // src: GUESS (confidence: low) [0x005ca8a0]
    void Remove(int* piIndex);
};
// src: GUESS (confidence: low)
struct Handle_005cb5a0
{
    int m_iNode;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class PathHolder_0053a8f0
{
public:
    // src: GUESS (confidence: low) [0x005c3610]
    const char* GetFileName() const;
};
// src: GUESS (confidence: low)
class Jobs_005cb600
{
public:
    // src: GUESS (confidence: low) [0x005cb340]
    bool Create_005cb340(char* pcObject, Handle_005cb5a0* pkHandle);
    // src: GUESS (confidence: low)
    __forceinline const Model_005c7c10* GetModel(unsigned int ui) const { return ui < m_uiModels ? &m_pkModels[ui]
        : 0; }
    // src: GUESS (confidence: low)
    __forceinline void Remove_005cb340(int* piIndex)
    {
        if (*piIndex != -1)
        {
            Block_0065a5d0 kBlock;
            kBlock.m_pfnRun = RemoveEntry_005ca520;
            kBlock.m_pkOwner = this;
            m_kCommands.Post(*piIndex, (const Block_0065a5d0*)piIndex, &kBlock, 0, 0);
        }
        *piIndex = -1;
    }
    char m_ac0000[0xd8];  // src: GUESS (confidence: low)
    Commands_0065a5d0 m_kCommands;  // src: GUESS (confidence: low)
    char m_ac0108[0x840];  // src: GUESS (confidence: low)
    int m_i0948;  // src: GUESS (confidence: low)
    char m_ac094c[0x20c];  // src: GUESS (confidence: low)
    Model_005c7c10* m_pkModels;  // src: GUESS (confidence: low)
    char m_ac0b5c[0xac];  // src: GUESS (confidence: low)
    unsigned int m_uiModels;  // src: GUESS (confidence: low)
    char m_ac0c0c[0x186d8];  // src: GUESS (confidence: low)
    float m_aaf192e4[4][4];  // src: GUESS (confidence: low)
    int m_i19324;  // src: GUESS (confidence: low)
    float m_fSpeed;  // src: GUESS (confidence: low)
    char m_ac1932c[9];  // src: GUESS (confidence: low)
    bool m_bChanged;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x005cb340]
bool Jobs_005cb600::Create_005cb340(char* pcObject, Handle_005cb5a0* pkHandle)
{
    Object_005c79f0* pkObject = (Object_005c79f0*)pcObject;
    char szText[0x100];
    const Model_005c7c10* pkModel = GetModel(pkObject->m_uiModel);
    if (pkModel)
    {
        {
        FFastVector<Elem_005c8660, true, 0x36, 0> kDraws;
        const unsigned int uiRoom = kDraws.Fit(pkObject->m_uiParts);
        if (uiRoom != 0)
        {
            unsigned int uiBones = 0;
            unsigned int uiDraws = 0;
            ListDraws_005c7c10(pkModel, pkObject->m_akParts, (Draw_005c7c10*)kDraws.m_pData, pkObject->m_uiParts,
                uiDraws, uiBones);
            Order_005cb1f0 kOrder;
            kOrder.m_pkObject = pkObject;
            kOrder.m_pkModel = pkModel;
            kOrder.m_pkPool = &g_kObject_00b9bb90;
            kOrder.m_pkWorld = (const Matrix_005c9ab0*)&m_aaf192e4;
            kOrder.m_fSpeed = m_fSpeed;
            kOrder.m_uiBones = uiBones;
            kOrder.m_kAttachments.m_pkDraws = (Draw_005c7c10*)kDraws.m_pData;
            kOrder.m_kAttachments.m_i04 = m_i0948;
            kOrder.m_kAttachments.m_pkInstances = pkObject->m_akParts;
            kOrder.m_kAttachments.m_pkModel = pkModel;
            kOrder.m_kAttachments.m_i10 = pkObject->m_i24;
            kOrder.m_kAttachments.m_uiCount = uiDraws;
            kOrder.m_kAttachments.m_iFirstBone = 0;
            if (pkObject->m_iKind >= 0 && pkObject->m_iKind < 5)
                kOrder.m_kAttachments.m_iFirstBone = pkModel->m_iBonesPerKind * pkObject->m_iKind;
            if (!Create_005cb1f0(&kOrder))
            {
                sprintf(szText, "Failed to create visualizer of type %d (%s), it could not be initialized.",
                        pkObject->m_uiModel,
                        ((const PathHolder_0053a8f0*)pkModel)->GetFileName());
                ((World_005ca2f0*)this)->Remove(&pkHandle->m_iNode);
                return false;
            }
        }
        else
        {
            const char* szName = pkModel->m_ac15c0;
            const char* szLast = strrchr(szName, '\\');
            if (szLast || (szLast = strrchr(szName, '//')))
                szName = szLast + 1;
            sprintf(szText, "Failed to create visualizer of type %d (%s), because the sim requested %d elements.",
                    pkObject->m_uiModel, szName, pkObject->m_uiParts);
            ((World_005ca2f0*)this)->Remove(&pkHandle->m_iNode);
            return false;
        }
        }
        return m_bChanged = true;
    }
    sprintf(szText, "Failed to create landmark visualizer of type %d, because its library entry could not be found.",
            pkObject->m_uiModel);
    Remove_005cb340(&pkHandle->m_iNode);
    return false;
}
