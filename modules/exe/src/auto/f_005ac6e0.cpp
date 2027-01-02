// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// c5d-review: noalias on the two functions that draw the layers: without it the registers of the two minus signs are swapped.
// Draws the clouds over the unknown part of the map: the layers below and, with more detail, the particles above them.

// src: GUESS (confidence: low)
struct Matrix_005ac6e0
{
    float m_aaf[4][4];  // src: GUESS (confidence: low)
};
// src: LIB [0x0080e772]
extern "C" Matrix_005ac6e0* __stdcall D3DXMatrixScaling(Matrix_005ac6e0* pkOut, float fX, float fY, float fZ);
// src: LIB [0x0080e76c]
extern "C" Matrix_005ac6e0* __stdcall D3DXMatrixTranslation(Matrix_005ac6e0* pkOut, float fX, float fY, float fZ);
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
    unsigned int BeginBatch(void* pTarget, unsigned int uiPass, unsigned int uiState, void* pFlags, void* pName,
                            BatchVec4_008337a0 kColor, float fDepth, bool b1, bool b2, unsigned int uiMore);
    // src: GUESS (confidence: low) [0x00833ba0]
    int Commit();
    // src: GUESS (confidence: low) [0x008334c0]
    void Enqueue(int iEntry);
};
// src: GUESS (confidence: low)
struct Place_005ac6e0
{
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Range_007ae230
{
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
extern Range_007ae230 g_kMapMin_007ae230;   // src: GUESS (confidence: low) [0x00c1657c]
extern Range_007ae230 g_kMapSize_007ae230;  // src: GUESS (confidence: low) [0x00c16594]
extern const float g_fLowPart_00a2b69c;     // src: GUESS (confidence: low) [0x00a2b69c]
// src: GUESS (confidence: low)
class Queue_005b2620;
// src: GUESS (confidence: low)
class Owner_005b2620
{
public:
    // src: GUESS (confidence: low) [0x005b2620]
    void Draw(Queue_005b2620* pkQueue);
};
// src: GUESS (confidence: low)
class View_005ad7d0
{
public:
    // src: GUESS (confidence: low) [0x005ac6e0]
    void Draw_005ac6e0(int iTarget);

private:
    // src: GUESS (confidence: low) [0x005abfa0]
    __declspec(noalias) void DrawBase_005abfa0(int iTarget, float fDepth, const Place_005ac6e0& kPlace);
    // src: GUESS (confidence: low) [0x005ab150]
    __declspec(noalias) void DrawLayer_005ab150(int iTexture, float fDepth, const Place_005ac6e0& kPlace, float fScale);

    int m_i00;                            // src: GUESS (confidence: low)
    DrawBatchQueue_008337a0* m_pkQueue;   // src: GUESS (confidence: low)
    Owner_005b2620 m_kParticles;          // +0x08, src: GUESS (confidence: low)
    char m_ac0c[0x94c - 0x0c];            // src: GUESS (confidence: low)
    int m_iFirst;                         // +0x94c, src: GUESS (confidence: low)
    int m_i950;                           // src: GUESS (confidence: low)
    int m_iSecond;                        // +0x954, src: GUESS (confidence: low)
    int m_iThird;                         // +0x958, src: GUESS (confidence: low)
    char m_ac95c[0x12f8 - 0x95c];         // src: GUESS (confidence: low)
    int m_i12f8;                          // src: GUESS (confidence: low)
    int m_i12fc;                          // src: GUESS (confidence: low)
    char m_ac1300[0x132c - 0x1300];       // src: GUESS (confidence: low)
    float m_fSecondScale;                 // +0x132c, src: GUESS (confidence: low)
    float m_fThirdScale;                  // +0x1330, src: GUESS (confidence: low)
    char m_ac1334[0x134c - 0x1334];       // src: GUESS (confidence: low)
    unsigned int m_uiDetail;              // +0x134c, src: GUESS (confidence: low)
};

void View_005ad7d0::Draw_005ac6e0(int iTarget)
{
    if (!m_i12f8 || !m_i12fc)
        return;
    Place_005ac6e0 kPlace = { g_kMapMin_007ae230.x, g_kMapMin_007ae230.y };
    Matrix_005ac6e0 kScale;
    const float fX = 1.0f / g_kMapSize_007ae230.x;
    const float fY = -1.0f / g_kMapSize_007ae230.y;
    D3DXMatrixScaling(&kScale, fX, fY, 255.0f / (g_fLowPart_00a2b69c * 65535.0f));
    Matrix_005ac6e0 kMove;
    D3DXMatrixTranslation(&kMove, -kPlace.x, -kPlace.y, 0.0f);
    if (m_uiDetail >= 1)
    {
        DrawBase_005abfa0(iTarget, g_fLowPart_00a2b69c * 510.0f, kPlace);
        const float fFirst = g_fLowPart_00a2b69c * 56.0f;
        const unsigned int uiBatch =
            m_pkQueue->BeginBatch((void*)iTarget, 8, 3, 0, (void*)"FOW Base Layer",
                                  BatchVec4_008337a0(0.0f, 0.0f, 0.0f, 0.0f), 1.0f, false, false, 0);
        DrawLayer_005ab150(m_iFirst, fFirst, kPlace, 1.0f);
        DrawLayer_005ab150(m_iSecond, g_fLowPart_00a2b69c * 191.25f, kPlace, m_fSecondScale);
        const float fThird = g_fLowPart_00a2b69c * 255.0f;
        DrawLayer_005ab150(m_iThird, fThird, kPlace, m_fThirdScale);
        m_pkQueue->Commit();
        m_pkQueue->Enqueue(uiBatch);
    }
    if (m_uiDetail >= 3)
    {
        const unsigned int uiBatch =
            m_pkQueue->BeginBatch((void*)iTarget, 8, 10, 0, (void*)"FOW Particles",
                                  BatchVec4_008337a0(0.0f, 0.0f, 0.0f, 0.0f), 1.0f, false, false, 0);
        m_kParticles.Draw((Queue_005b2620*)m_pkQueue);
        m_pkQueue->Commit();
        m_pkQueue->Enqueue(uiBatch);
    }
}
