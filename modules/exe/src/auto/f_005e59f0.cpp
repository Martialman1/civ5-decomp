// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Draws the waves at the coasts: collects the meshes that are in sight, sets the constants for each view, and draws
// the collected meshes once for each view.

// src: LIB [0x00889ce8]
extern "C" void* __cdecl memcpy(void* pvTo, const void* pvFrom, unsigned int uiSize);

// src: GUESS (confidence: low)
struct Vec3_004c4c60
{
    // src: GUESS (confidence: low)
    __forceinline Vec3_004c4c60(const Vec3_004c4c60& k) { x = k.x; y = k.y; z = k.z; }
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Vec4_005e59f0
{
    // src: GUESS (confidence: low)
    __forceinline Vec4_005e59f0() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    // src: GUESS (confidence: low)
    __forceinline Vec4_005e59f0(float fX, float fY, float fZ, float fW) : x(fX), y(fY), z(fZ), w(fW) {}
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
    float w;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline Vec4_005e59f0 MakeRect_005e59f0(Vec3_004c4c60 kA, Vec3_004c4c60 kB)
{
    return Vec4_005e59f0(kA.x, kA.y, kB.x, kB.y);
}
// src: GUESS (confidence: low)
struct Matrix_00532a60
{
    float m_aaf[4][4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Rows_004c4c60
{
    Vec3_004c4c60 m_ak[4];  // src: GUESS (confidence: low)
};
// src: SDK [0x0080e73c]
extern "C" Matrix_00532a60* __stdcall D3DXMatrixMultiply(Matrix_00532a60* pOut, const Matrix_00532a60* pM1,
                                                         const Matrix_00532a60* pM2);
// src: GUESS (confidence: low)
__forceinline Matrix_00532a60 operator*(const Matrix_00532a60& kA, const Matrix_00532a60& kB)
{
    Matrix_00532a60 kOut;
    D3DXMatrixMultiply(&kOut, &kA, &kB);
    return kOut;
}
// src: GUESS (confidence: low) [0x00c27140]
extern Rows_004c4c60 g_kFourth_00c27140;
// src: GUESS (confidence: low) [0x00c27110]
extern Rows_004c4c60 g_kThird_00c27110;
// src: GUESS (confidence: low) [0x00c16554]
extern unsigned int g_uiViews_00532a60;
// src: GUESS (confidence: low) [0x00c268c0]
extern Matrix_00532a60 g_akViews_00532a60[4];
// src: GUESS (confidence: low) [0x00c26880]
extern Matrix_00532a60 g_kCamera_00532a60;
// src: GUESS (confidence: low) [0x00c16574]
extern int g_iUnk_004c5090;

// src: GUESS (confidence: low)
struct BatchVec4_008337a0
{
    // src: GUESS (confidence: low)
    BatchVec4_008337a0(float fX, float fY, float fZ, float fW) : x(fX), y(fY), z(fZ), w(fW) {}
    // src: GUESS (confidence: low)
    BatchVec4_008337a0(const BatchVec4_008337a0& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
    float w;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class DrawBatchQueue_008337a0
{
public:
    // src: GUESS (confidence: low) [0x00833720]
    unsigned int BeginBatch(void* pVB, unsigned int uiParam40, unsigned int uiParam44, void* pEffect, void* pTechnique,
                            BatchVec4_008337a0 vColor, float fSortKey, bool bFlag49, bool bFlag48,
                            unsigned int uiParam78);
};
// src: GUESS (confidence: low)
class Builder_008ccf20
{
public:
    // src: GUESS (confidence: low) [0x00832fa0]
    void Add(int a, int b);
};
// src: GUESS (confidence: low)
class RequestQueue_00832f10
{
public:
    // src: GUESS (confidence: low) [0x00832f10]
    void Add(int iId, int iParam);
};
// src: GUESS (confidence: low)
class UnkEntryWriter_00833ba0
{
public:
    // src: GUESS (confidence: low) [0x00833ba0]
    int Commit();
};
// src: GUESS (confidence: low)
struct Item_008334e0
{
    // src: GUESS (confidence: low) [0x008334e0]
    void EnqueueAll();
};
// src: GUESS (confidence: low)
class Host_008cd4f0
{
public:
    // src: GUESS (confidence: low) [0x00833570]
    void Reset();
};
// What the shader gets for one view.
// src: GUESS (confidence: low)
struct Constants_005e59f0
{
    Matrix_00532a60 m_kTransform;  // src: GUESS (confidence: low)
    float m_afScale[2];            // +0x40, src: GUESS (confidence: low)
    float m_f48;                   // src: GUESS (confidence: low)
    float m_fTime;                 // +0x4c, src: GUESS (confidence: low)
    float m_af50[4];               // src: GUESS (confidence: low)
    float m_afTexel[2];            // +0x60, src: GUESS (confidence: low)
    float m_af68[2];               // src: GUESS (confidence: low)
    Vec4_005e59f0 m_kColor;        // +0x70, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Resource_007e64b0
{
    // src: GUESS (confidence: low) [0x007e1320]
    Constants_005e59f0* Lock_005e59f0(int iFlags);
    // src: GUESS (confidence: low) [0x0084d8c0]
    void Unlock_005e59f0(int iFlags);
    int m_ai00[7];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x04daec48]
extern const Resource_007e64b0 g_akStates_007e64b0[];
// src: GUESS (confidence: low)
struct Constants_005c3490
{
    char m_ac00[0xa];       // src: GUESS (confidence: low)
    unsigned short m_usId;  // +0x0a, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x02c71390]
extern Constants_005c3490* g_pConstants_005e7230;

// One mesh to draw.
// src: GUESS (confidence: low)
struct Entry_005e59f0
{
    int m_iRecord;    // src: GUESS (confidence: low)
    int m_i04;        // src: GUESS (confidence: low)
    short m_s08;      // src: GUESS (confidence: low)
    int m_i0c;        // src: GUESS (confidence: low)
    int m_iMaterial;  // +0x10, src: GUESS (confidence: low)
    int m_i14;        // src: GUESS (confidence: low)
    short m_s18;      // src: GUESS (confidence: low)
    int m_ai1c[2];    // src: GUESS (confidence: low)
};
// The meshes to draw.
// src: GUESS (confidence: low)
struct Batch_005e59f0
{
    // src: GUESS (confidence: low)
    __forceinline void Add(int iRecord, int iMaterial)
    {
        m_pkEntries[m_iEntries].m_i04 = -1;
        m_pkEntries[m_iEntries].m_iRecord = iRecord;
        m_pkEntries[m_iEntries].m_s08 = 0;
        m_pkEntries[m_iEntries].m_i0c = 0;
        m_pkEntries[m_iEntries].m_i14 = m_i1c;
        m_pkEntries[m_iEntries].m_s18 = m_s20;
        m_pkEntries[m_iEntries].m_iMaterial = iMaterial;
        ++m_iEntries;
        m_i3c = -1;
    }
    int m_ai00[2];                // src: GUESS (confidence: low)
    int m_iEntries;               // +0x08, src: GUESS (confidence: low)
    int m_iId;                    // +0x0c, src: GUESS (confidence: low)
    Entry_005e59f0* m_pkEntries;  // +0x10, src: GUESS (confidence: low)
    int m_ai14[2];                // src: GUESS (confidence: low)
    int m_i1c;                    // src: GUESS (confidence: low)
    short m_s20;                  // src: GUESS (confidence: low)
    int m_ai24[6];                // src: GUESS (confidence: low)
    int m_i3c;                    // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Stream_005e59f0
{
public:
    // src: GUESS (confidence: low) [0x007e14b0]
    void* Lock_005e59f0(Batch_005e59f0* pkBatch);
    // src: GUESS (confidence: low) [0x0085b020]
    void Unlock_005e59f0();
};
// src: GUESS (confidence: low)
struct Rectangle_005e6000
{
    float m_fLeft;    // src: GUESS (confidence: low)
    float m_fTop;     // src: GUESS (confidence: low)
    float m_fRight;   // src: GUESS (confidence: low)
    float m_fBottom;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Mesh_005e6000
{
    unsigned int m_uiHandle;     // src: GUESS (confidence: low)
    int m_iPoints;               // src: GUESS (confidence: low)
    int m_iIndices;              // src: GUESS (confidence: low)
    unsigned int m_uiBefore;     // src: GUESS (confidence: low)
    unsigned int m_uiRest;       // src: GUESS (confidence: low)
    Rectangle_005e6000 m_kArea;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline bool Overlaps_005e59f0(const Vec4_005e59f0& kView, const Rectangle_005e6000& kArea)
{
    return kArea.m_fRight >= kView.x && kView.z >= kArea.m_fLeft && kArea.m_fBottom >= kView.y &&
           kView.w >= kArea.m_fTop;
}
// src: GUESS (confidence: low)
class Waves_005e7850
{
public:
    // src: GUESS (confidence: low) [0x005e59f0]
    void Draw_005e59f0(int iTarget);

    int m_ai00[2];                // src: GUESS (confidence: low)
    unsigned int m_uiWidth;       // +0x08, src: GUESS (confidence: low)
    unsigned int m_uiHeight;      // +0x0c, src: GUESS (confidence: low)
    int m_ai10[3];                // src: GUESS (confidence: low)
    float m_afScale[2];           // +0x1c, src: GUESS (confidence: low)
    float m_f24;                  // src: GUESS (confidence: low)
    float m_fNear;                // +0x28, src: GUESS (confidence: low)
    float m_fFar;                 // +0x2c, src: GUESS (confidence: low)
    float m_fFrom;                // +0x30, src: GUESS (confidence: low)
    float m_fTo;                  // +0x34, src: GUESS (confidence: low)
    int m_ai38[2];                // src: GUESS (confidence: low)
    Vec3_004c4c60 m_kColor;       // +0x40, src: GUESS (confidence: low)
    int m_i4c;                    // src: GUESS (confidence: low)
    float m_fSize;                // +0x50, src: GUESS (confidence: low)
    Mesh_005e6000* m_pkMeshes;    // +0x54, src: GUESS (confidence: low)
    unsigned int m_uiMeshes;      // +0x58, src: GUESS (confidence: low)
    Vec4_005e59f0* m_pkInstances; // +0x5c, src: GUESS (confidence: low)
    int m_i60;                    // src: GUESS (confidence: low)
    Batch_005e59f0* m_pkBatch;    // +0x64, src: GUESS (confidence: low)
    int m_i68;                    // src: GUESS (confidence: low)
    int m_aiStates[4];            // +0x6c, src: GUESS (confidence: low)
    int m_i7c;                    // src: GUESS (confidence: low)
    int m_iMaterial;              // +0x80, src: GUESS (confidence: low)
    int m_ai84[3];                // src: GUESS (confidence: low)
    Stream_005e59f0* m_pkStream;  // +0x90, src: GUESS (confidence: low)
    int m_ai94[6];                // src: GUESS (confidence: low)
    DrawBatchQueue_008337a0* m_pkQueue;  // +0xac, src: GUESS (confidence: low)
};

void Waves_005e7850::Draw_005e59f0(int iTarget)
{
    if (m_pkBatch == 0)
        return;
    Vec4_005e59f0 akViews[4];
    for (unsigned int i = 0; i < g_uiViews_00532a60; ++i)
        akViews[i] = MakeRect_005e59f0(g_kThird_00c27110.m_ak[i], g_kFourth_00c27140.m_ak[i]);
    ((Host_008cd4f0*)m_pkBatch)->Reset();
    Stream_005e59f0* pkStream = m_pkStream;
    for (unsigned int i = 0; i < m_uiMeshes; ++i)
    {
        for (unsigned int j = 0; j < g_uiViews_00532a60; ++j)
        {
            if (Overlaps_005e59f0(akViews[j], m_pkMeshes[i].m_kArea))
            {
                void* pvTo = pkStream->Lock_005e59f0(m_pkBatch);
                memcpy(pvTo, &m_pkInstances[m_pkMeshes[i].m_uiBefore], m_pkMeshes[i].m_uiRest * 16);
                pkStream->Unlock_005e59f0();
                m_pkBatch->Add(m_pkMeshes[i].m_uiHandle, m_iMaterial);
                break;
            }
        }
    }
    const float fTime = *(const float*)(g_iUnk_004c5090 + 4);
    for (unsigned int i = 0; i < g_uiViews_00532a60; ++i)
    {
        Resource_007e64b0& kState = (Resource_007e64b0&)g_akStates_007e64b0[m_aiStates[i]];
        Constants_005e59f0* pkConstants = kState.Lock_005e59f0(0);
        pkConstants->m_kTransform = g_akViews_00532a60[i] * g_kCamera_00532a60;
        float* pfScale = pkConstants->m_afScale;
        pfScale[0] = m_fSize * m_afScale[0];
        pfScale[1] = m_fSize * m_afScale[1];
        pkConstants->m_f48 = 1.0f / m_f24;
        pkConstants->m_fTime = fTime + 1.0f;
        pkConstants->m_af50[0] = m_fNear;
        pkConstants->m_af50[1] = 1.0f / (m_fFar - m_fNear);
        pkConstants->m_af50[2] = m_fFrom;
        pkConstants->m_af50[3] = 1.0f / (m_fTo - m_fFrom);
        pkConstants->m_afTexel[0] = 1.0f / (float)m_uiWidth;
        pkConstants->m_afTexel[1] = 1.0f / (float)m_uiHeight;
        pkConstants->m_kColor = Vec4_005e59f0(m_kColor.x, m_kColor.y, m_kColor.z, 1.0f);
        kState.Unlock_005e59f0(0);
    }
    for (unsigned int i = 0; i < g_uiViews_00532a60; ++i)
    {
        m_pkQueue->BeginBatch((void*)iTarget, 4, 10, 0, (void*)"Waves", BatchVec4_008337a0(0.0f, 0.0f, 0.0f, 0.0f),
                              1.0f, false, false, 0);
        ((Builder_008ccf20*)m_pkQueue)->Add(g_pConstants_005e7230->m_usId, m_aiStates[i]);
        ((RequestQueue_00832f10*)m_pkQueue)->Add(m_pkBatch->m_iId, -1);
        ((UnkEntryWriter_00833ba0*)m_pkQueue)->Commit();
    }
    ((Item_008334e0*)m_pkQueue)->EnqueueAll();
}
