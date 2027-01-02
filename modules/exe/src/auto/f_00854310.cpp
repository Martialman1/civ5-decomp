// c5d-cflags: -/EHsc -/GL
// Loads the pieces of an asset's files again that were let go after use: reads the missing parts of each file, unpacks the
// pieces of its meshes, and turns its models the right way.

// src: GUESS (confidence: low)
struct ToolInfo_00852750
{
    char m_ac00[0x10];       // src: GUESS (confidence: low)
    float m_fUnitsPerMeter;  // src: GUESS (confidence: low), +0x10
};
// What a Granny file's header says about one of its parts.
// src: GUESS (confidence: low)
struct Section_00854310
{
    int m_ai00[3];          // src: GUESS (confidence: low)
    unsigned int m_uiSize;  // src: GUESS (confidence: low), +0x0c
    int m_ai10[7];          // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Unk_009bbee0;
// A Granny file in memory.
// src: GUESS (confidence: low)
struct File_00854310
{
    // Where a packed place is, from the part's number and the distance in it.
    // src: GUESS (confidence: low)
    __forceinline char* Unpack(unsigned int uiPlace) const
    {
        return uiPlace ? m_ppcSections[uiPlace >> 24] + (uiPlace & 0xffffff) : 0;
    }

    int m_i00;                    // src: GUESS (confidence: low)
    Unk_009bbee0* m_pkHeader;  // src: GUESS (confidence: low)
    int m_i08;                    // src: GUESS (confidence: low)
    int m_iSections;              // src: GUESS (confidence: low), +0x0c
    char** m_ppcSections;         // src: GUESS (confidence: low)
};
// The number of a part that the file has but that isn't in memory, or -1.
// src: GUESS (confidence: low)
static __forceinline int GetMissing_00854310(const File_00854310* pkFile, const Section_00854310* pkSections, int i)
{
    return pkFile->m_iSections > i && !pkFile->m_ppcSections[i] && pkSections[i].m_uiSize > 0 ? i : -1;
}

// Reference-counted object (as in f_00843500).
// src: GUESS (confidence: low)
class RefCounted_00843500
{
public:
    // src: GUESS (confidence: low)
    virtual ~RefCounted_00843500();
    // src: GUESS (confidence: low)
    void IncRef() { ++m_iRefCount; }
    // src: GUESS (confidence: low)
    void DecRef()
    {
        --m_iRefCount;
        if (m_iRefCount <= 0)
            delete this;
    }

    // src: GUESS (confidence: low)
    __forceinline File_00854310* GetData() const { return m_pvData; }

    int m_iRefCount;             // src: GUESS (confidence: low), +0x04
    File_00854310* m_pvData;     // +0x08, src: GUESS (confidence: low)
    ToolInfo_00852750* m_pTool;  // +0x0c, src: GUESS (confidence: low)
};
// The same reference, given by value.
// src: GUESS (confidence: low)
struct FileRef_00853600
{
    // src: GUESS (confidence: low)
    __forceinline FileRef_00853600(RefCounted_00843500* pkFile) : m_pkFile(pkFile)
    {
        if (m_pkFile)
            m_pkFile->IncRef();
    }
    // src: GUESS (confidence: low)
    __forceinline ~FileRef_00853600()
    {
        if (m_pkFile)
            m_pkFile->DecRef();
    }
    // src: GUESS (confidence: low)
    __forceinline RefCounted_00843500* operator->() const { return m_pkFile; }

    RefCounted_00843500* m_pkFile;  // src: GUESS (confidence: low)
};
// A file and the number of its name.
// src: GUESS (confidence: low)
struct Elem_00853400
{
    // src: GUESS (confidence: low)
    __forceinline File_00854310* GetData() const
    {
        File_00854310* pkData = m_pkFile ? m_pkFile->GetData() : 0;
        return pkData;
    }
    // src: GUESS (confidence: low)
    __forceinline FileRef_00853600 GetFile() const { return FileRef_00853600(m_pkFile); }

    RefCounted_00843500* m_pkFile;  // src: GUESS (confidence: low)
    int m_iName;                    // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Vector_00852750
{
    // src: GUESS (confidence: low)
    __forceinline Vector_00852750() {}
    // src: GUESS (confidence: low)
    __forceinline Vector_00852750(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    float x, y, z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct PieceA_00854310
{
    int m_ai00[2];      // src: GUESS (confidence: low)
    int m_iIndexSize;   // src: GUESS (confidence: low)
    char* m_pcIndexes;  // src: GUESS (confidence: low)
    int m_iVertexSize;  // src: GUESS (confidence: low)
    char* m_pcVertexes; // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct PieceB_00854310
{
    int m_i00;       // src: GUESS (confidence: low)
    int m_iSize;     // src: GUESS (confidence: low)
    char* m_pcData;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Mesh_00854310
{
    int m_i00;              // src: GUESS (confidence: low)
    PieceB_00854310* m_pkB; // src: GUESS (confidence: low)
    int m_ai08[2];          // src: GUESS (confidence: low)
    PieceA_00854310* m_pkA; // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Handler_004e1830
{
    int m_i00;          // src: GUESS (confidence: low)
    void* m_pSkeleton;  // src: GUESS (confidence: low)
};
// The contents of a Granny file.
// src: GUESS (confidence: low)
struct Info_00852750
{
    ToolInfo_00852750* m_pTool;     // src: GUESS (confidence: low)
    char m_ac04[0x30];              // src: GUESS (confidence: low)
    int m_iMeshes;                  // +0x34, src: GUESS (confidence: low)
    Mesh_00854310** m_ppMeshes;     // src: GUESS (confidence: low)
    int m_iModels;                  // +0x3c, src: GUESS (confidence: low)
    Handler_004e1830** m_apModels;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x0091fb70]
void GetBasis_00852750(Info_00852750* pInfo, float fUnitsPerMeter, const Vector_00852750* pOrigin,
                       const Vector_00852750* pRight, const Vector_00852750* pUp, const Vector_00852750* pBack,
                       Vector_00852750* pMove, float* pafTurn, float* pafTurnBack);
// src: GUESS (confidence: low) [0x00920180]
void TransformModel_00920180(Handler_004e1830* pModel, const Vector_00852750* pMove, const float* pafTurn,
                             const float* pafTurnBack, float fTurnLimit, float fScaleLimit, int iFlags);
// src: GUESS (confidence: low) [0x00848e60]
bool HasItems_008589b0(void* pvData);
// src: GUESS (confidence: low) [0x00920150]
Info_00852750* GetSingle_00853600(void* pvData);
// src: GUESS (confidence: low) [0x0091f2c0]
char* CalcPtr_009bbee0(Unk_009bbee0* pkHeader);
// src: GUESS (confidence: low) [0x0091f980]
void FreeMemory_0091f980(void* pModel, int iKind);
// An open file, as Granny reads it.
// src: GUESS (confidence: low)
struct Node_00849a00
{
    // src: GUESS (confidence: low)
    __forceinline void Close() { m_pfnClose(this); }

    void (*m_pfnClose)(Node_00849a00*);  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00849a30]
Node_00849a00* OpenFile_00849a30(const char* szName);
// src: GUESS (confidence: low) [0x0091fec0]
bool LoadSection_0091fec0(Node_00849a00* pkReader, File_00854310* pkFile, int iSection);

// src: GUESS (confidence: low)
class StringPool_00481740;
// src: GUESS (confidence: low)
class Map_004fc6b0
{
public:
    // src: GUESS (confidence: low) [0x004817f0]
    const char* Find(int iName);
};
extern StringPool_00481740 g_kNames_05df4700;  // src: GUESS (confidence: low) [0x05df4700]

// src: GUESS (confidence: low)
class FGrannyAsset_00853600
{
public:
    // src: GUESS (confidence: low)
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    // src: GUESS (confidence: low)
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    // src: GUESS (confidence: low)
    virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d();
    // 0: nothing to do, 1: something is missing, 2: loaded, -1: failed.
    // src: GUESS (confidence: low) [0x00854310]
    virtual int Reload(bool bOnlyLook);

    // src: GUESS (confidence: low)
    __forceinline void TransformModel(const int& iModel, Info_00852750* pkInfo)
    {
        float fScale = m_fScale;
        Vector_00852750 kOrigin(0.0f, 0.0f, 0.0f);
        Vector_00852750 kRight(1.0f, 0.0f, 0.0f);
        Vector_00852750 kUp(0.0f, 0.0f, 1.0f);
        Vector_00852750 kBack(0.0f, -1.0f, 0.0f);
        float fUnits = 39.37008f;
        if (pkInfo->m_pTool)
            fUnits = pkInfo->m_pTool->m_fUnitsPerMeter;
        Vector_00852750 kMove;
        float afTurn[9];
        float afTurnBack[9];
        GetBasis_00852750(pkInfo, fUnits * fScale, &kOrigin, &kRight, &kUp, &kBack, &kMove, afTurn, afTurnBack);
        TransformModel_00920180(pkInfo->m_apModels[iModel], &kMove, afTurn, afTurnBack, 1e-5f, 1e-5f, 0);
    }

    // src: GUESS (confidence: low)
    __forceinline Elem_00853400* Begin() { return m_pFirst; }
    // src: GUESS (confidence: low)
    __forceinline Elem_00853400* End() { return m_pLast; }

    char m_ac04[0x30];        // src: GUESS (confidence: low)
    Elem_00853400* m_pFirst;  // +0x34, src: GUESS (confidence: low)
    Elem_00853400* m_pLast;   // +0x38, src: GUESS (confidence: low)
    char m_ac3c[0x80];        // src: GUESS (confidence: low)
    float m_fScale;           // +0xbc, src: GUESS (confidence: low)
};

int FGrannyAsset_00853600::Reload(bool bOnlyLook)
{
    for (Elem_00853400* pkElem = m_pFirst; pkElem != m_pLast; ++pkElem)
    {
        File_00854310* pkFile = pkElem->GetData();
        if (!pkFile || HasItems_008589b0(pkFile))
            continue;
        Info_00852750* pkInfo = GetSingle_00853600(pkFile);
        if (!pkInfo || !pkInfo->m_iModels)
            continue;
        const Section_00854310* pkSections =
            (const Section_00854310*)CalcPtr_009bbee0(pkFile->m_pkHeader);
        int aiMissing[4];
        aiMissing[0] = GetMissing_00854310(pkFile, pkSections, 1);
        aiMissing[1] = GetMissing_00854310(pkFile, pkSections, 2);
        aiMissing[2] = GetMissing_00854310(pkFile, pkSections, 3);
        aiMissing[3] = GetMissing_00854310(pkFile, pkSections, 4);
        if (bOnlyLook)
        {
            for (int i = 0; i < 4; ++i)
            {
                if (aiMissing[i] != -1)
                    return 1;
            }
            return 0;
        }
        bool bLoaded = false;
        Node_00849a00* pkReader = 0;
        for (int i = 0; i < 4; ++i)
        {
            if (aiMissing[i] == -1)
                continue;
            if (!pkReader)
            {
                pkReader = OpenFile_00849a30(((Map_004fc6b0&)g_kNames_05df4700).Find(pkElem->m_iName));
                if (!pkReader)
                    return -1;
            }
            if (!LoadSection_0091fec0(pkReader, pkFile, aiMissing[i]))
            {
                for (int j = 0; j < 4; ++j)
                {
                    if (aiMissing[j] != -1)
                        FreeMemory_0091f980(pkFile, aiMissing[j]);
                }
                if (pkReader)
                    pkReader->Close();
                return -1;
            }
            bLoaded = true;
        }
        if (!bLoaded)
            continue;
        for (int i = 0; i < pkInfo->m_iMeshes; ++i)
        {
            Mesh_00854310* pkMesh = pkInfo->m_ppMeshes[i];
            if (pkMesh)
            {
                PieceA_00854310* pkA = pkMesh->m_pkA;
                if (pkA)
                {
                    if (pkA->m_iVertexSize < 0)
                    {
                        pkA->m_iVertexSize = -pkA->m_iVertexSize;
                        pkA->m_pcVertexes = pkFile->Unpack((unsigned int)pkA->m_pcVertexes);
                    }
                    if (pkA->m_iIndexSize < 0)
                    {
                        pkA->m_iIndexSize = -pkA->m_iIndexSize;
                        pkA->m_pcIndexes = pkFile->Unpack((unsigned int)pkA->m_pcIndexes);
                    }
                }
                PieceB_00854310* pkB = pkMesh->m_pkB;
                if (pkB && pkB->m_iSize < 0)
                {
                    pkB->m_iSize = -pkB->m_iSize;
                    pkB->m_pcData = pkFile->Unpack((unsigned int)pkB->m_pcData);
                }
            }
        }
        if (pkReader)
            pkReader->Close();
        if (!pkInfo->m_pTool)
            pkInfo->m_pTool = pkElem->GetFile()->m_pTool;
        for (int i = 0; i < pkInfo->m_iModels; ++i)
        {
            void* pSkeleton = pkInfo->m_apModels[i]->m_pSkeleton;
            pkInfo->m_apModels[i]->m_pSkeleton = 0;
            if (pkInfo->m_pTool)
                TransformModel(i, pkInfo);
            pkInfo->m_apModels[i]->m_pSkeleton = pSkeleton;
        }
        pkInfo->m_pTool = 0;
        return 2;
    }
    return 0;
}
