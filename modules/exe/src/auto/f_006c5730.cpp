// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Places a control that belongs to a point in the world: looks in each view of the map whether the point is on the
// screen, and moves the control there, or hides it when no view shows the point.
#include <math.h>

// src: GUESS (confidence: medium)
struct Vector2
{
    // src: GUESS (confidence: low)
    __forceinline Vector2() {}
    // src: GUESS (confidence: low)
    __forceinline Vector2(float fX, float fY) : x(fX), y(fY) {}
    // src: GUESS (confidence: low)
    __forceinline Vector2(const Vector2& k) : x(k.x), y(k.y) {}
    float x;  // src: GUESS (confidence: medium)
    float y;  // src: GUESS (confidence: medium)
};
// src: GUESS (confidence: low)
struct Vec3_006c5730
{
    // src: GUESS (confidence: low)
    __forceinline Vec3_006c5730() {}
    // src: GUESS (confidence: low)
    __forceinline Vec3_006c5730(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    // src: GUESS (confidence: low)
    __forceinline Vec3_006c5730(const Vec3_006c5730& k) : x(k.x), y(k.y), z(k.z) {}
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
__forceinline Vec3_006c5730 operator+(const Vec3_006c5730& kA, Vec3_006c5730 kB)
{
    kB.x += kA.x;
    kB.y += kA.y;
    kB.z += kA.z;
    return kB;
}
// src: GUESS (confidence: low)
struct Vec4_006c5730
{
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
    float w;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct UnkFloat3_00803790
{
    // src: GUESS (confidence: low) [0x0044cf40]
    UnkFloat3_00803790();
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Row_00928ad0
{
    float m_fX, m_fY, m_fZ, m_fW;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Matrix_00532a60
{
    float m_aaf[4][4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct ViewSettings_006c54f0
{
    int m_ai00[6];                // src: GUESS (confidence: low)
    Matrix_00532a60 m_transform;  // +0x18, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x02c627c8]
extern ViewSettings_006c54f0 g_viewSettings_02c627c8;
// src: GUESS (confidence: low) [0x00c16554]
extern unsigned int g_uiViews_00532a60;
// src: GUESS (confidence: low) [0x00c268c0]
extern Matrix_00532a60 g_akViews_00532a60[4];
// src: GUESS (confidence: low) [0x00c26880]
extern Matrix_00532a60 g_kCamera_00532a60;
// src: GUESS (confidence: low) [0x00c27080]
extern Row_00928ad0 g_akRows_00c27080[3];
// src: GUESS (confidence: low) [0x0189151c]
extern float g_fTime_00682d80;
// src: SDK [0x0080e7e4]
extern "C" Vec3_006c5730* __stdcall D3DXVec3Project(Vec3_006c5730* pOut, const Vec3_006c5730* pV, const void* pViewport,
                                                    const Matrix_00532a60* pProjection, const Matrix_00532a60* pView,
                                                    const Matrix_00532a60* pWorld);
// src: SDK [0x0080e778]
extern "C" Vec4_006c5730* __stdcall D3DXVec3Transform(Vec4_006c5730* pOut, const Vec3_006c5730* pV,
                                                      const Matrix_00532a60* pM);
// src: SDK [0x0080e742]
extern "C" Vec4_006c5730* __stdcall D3DXVec4Transform(Vec4_006c5730* pOut, const Vec4_006c5730* pV,
                                                      const Matrix_00532a60* pM);
// src: GUESS (confidence: low)
struct Mode_006c5730
{
    char m_ac000[0x758];  // src: GUESS (confidence: low)
    int m_iMode;          // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct EngineOwner_0076c1c0
{
    char m_ac00[0xc0];        // src: GUESS (confidence: low)
    Mode_006c5730* m_pkMode;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00b49338]
extern EngineOwner_0076c1c0* g_pEngineOwner_0076c1c0;
// src: GUESS (confidence: low)
struct ScreenSize_006c5730
{
    int m_iWidth;   // src: GUESS (confidence: low)
    int m_iHeight;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class UIManager_004d3970
{
public:
    char m_ac000[0x644];          // src: GUESS (confidence: low)
    ScreenSize_006c5730 m_kSize;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x02c5941c]
extern UIManager_004d3970* g_pUI_004d3970;
// src: GUESS (confidence: low)
struct Vec2_005d6fc0;
// src: GUESS (confidence: low)
class Map_005d7490
{
public:
    // src: GUESS (confidence: low) [0x005d6fc0]
    int Find(int iKind, const Vec2_005d6fc0* pPosition, int iFlags);
};
// src: GUESS (confidence: low)
class Banners_005dbc10;
// src: GUESS (confidence: low) [0x01890328]
extern Banners_005dbc10 g_kObject_01890328;
// src: GUESS (confidence: low)
class Control_006c55c0
{
public:
    // src: GUESS (confidence: low) [0x006c55c0]
    void SetOffset_006c5730(float fX, float fY);
};
// src: GUESS (confidence: low)
__forceinline float Round_006c5730(float f)
{
    return f >= 0.0f ? (float)floor(f + 0.5f) : (float)ceil(f - 0.5f);
}
// src: GUESS (confidence: low)
struct Bounds_006c5730
{
    // src: GUESS (confidence: low)
    __forceinline bool IsOnScreen(const Vec3_006c5730& k, const ScreenSize_006c5730& kSize) const
    {
        if (m_fLeft + k.x > kSize.m_iWidth || m_fRight + k.x < 0.0f || m_fTop + k.y > kSize.m_iHeight ||
            m_fBottom + k.y < 0.0f)
            return false;
        return true;
    }
    float m_fLeft;    // src: GUESS (confidence: low)
    float m_fRight;   // src: GUESS (confidence: low)
    float m_fTop;     // src: GUESS (confidence: low)
    float m_fBottom;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Panel_006c5c20
{
public:
    // src: GUESS (confidence: low) [0x006c5730]
    void Layout();

    int m_ai00[16];             // src: GUESS (confidence: low)
    unsigned int m_ui40 : 13;   // src: GUESS (confidence: low)
    unsigned int m_bHidden : 1;  // src: GUESS (confidence: low)
    unsigned int m_ui41 : 8;    // src: GUESS (confidence: low)
    unsigned int m_bWorld : 1; // places the control in the world, src: GUESS (confidence: low)
    int m_ai44[16];             // src: GUESS (confidence: low)
    float m_fDepth;             // +0x84, src: GUESS (confidence: low)
    int m_i88;                  // src: GUESS (confidence: low)
    Bounds_006c5730 m_kBounds;  // +0x8c, src: GUESS (confidence: low)
    Vec3_006c5730 m_kWorld;     // +0x9c, src: GUESS (confidence: low)
    Vec3_006c5730 m_kPlace;     // +0xa8, src: GUESS (confidence: low)
};

void Panel_006c5c20::Layout()
{
    Vec3_006c5730 kScreen(0.0f, 0.0f, 0.0f);
    bool bVisible = false;
    const ScreenSize_006c5730& kSize = g_pUI_004d3970->m_kSize;
    if (g_pEngineOwner_0076c1c0->m_pkMode->m_iMode == 2)
    {
        const float fHeight = g_fTime_00682d80;
        for (unsigned int i = 0; i < g_uiViews_00532a60; ++i)
        {
            UnkFloat3_00803790 kCentre;
            (Vector2&)kCentre = Vector2((const Vector2&)((const Vec3_006c5730*)g_akRows_00c27080)[i]);
            kCentre.z = fHeight;
            Vector2 kPoint(m_kWorld.x, m_kWorld.y);
            Vector2 kOut;
            ((Map_005d7490&)g_kObject_01890328).Find((int)&kCentre, (const Vec2_005d6fc0*)&kPoint, (int)&kOut);
            kScreen.x = kOut.x;
            kScreen.y = kOut.y;
            kScreen.z = 0.0f;
            if (m_kBounds.IsOnScreen(kScreen, kSize))
            {
                bVisible = true;
                m_bHidden = false;
                if (!m_bWorld)
                    ((Control_006c55c0*)this)->SetOffset_006c5730(Round_006c5730(kScreen.x), Round_006c5730(kScreen.y));
                else
                    m_kPlace = kScreen;
            }
        }
    }
    else
    {
        for (unsigned int i = 0; i < g_uiViews_00532a60; ++i)
        {
            D3DXVec3Project(&kScreen, &m_kWorld, &g_viewSettings_02c627c8, &g_kCamera_00532a60, &g_akViews_00532a60[i],
                            &g_viewSettings_02c627c8.m_transform);
            if (m_kBounds.IsOnScreen(kScreen, kSize))
            {
                bVisible = true;
                m_bHidden = false;
                if (!m_bWorld)
                {
                    ((Control_006c55c0*)this)->SetOffset_006c5730(Round_006c5730(kScreen.x), Round_006c5730(kScreen.y));
                    Vec4_006c5730 kA;
                    D3DXVec3Transform(&kA, &m_kWorld, &g_viewSettings_02c627c8.m_transform);
                    Vec4_006c5730 kB;
                    D3DXVec4Transform(&kB, &kA, &g_akViews_00532a60[i]);
                    D3DXVec4Transform(&kA, &kB, &g_kCamera_00532a60);
                    m_fDepth = kA.w;
                }
                else
                    m_kPlace = m_kWorld + ((const Vec3_006c5730*)g_akRows_00c27080)[i];
            }
        }
    }
    if (!bVisible)
    {
        m_bHidden = true;
        if (!m_bWorld)
            ((Control_006c55c0*)this)->SetOffset_006c5730(Round_006c5730(kScreen.x), Round_006c5730(kScreen.y));
    }
}
