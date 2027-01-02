// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Moves the camera along while the map is being dragged with the mouse. The camera stays inside the map and inside the
// rectangle it is allowed to show; the map can wrap around sideways.
// src: GUESS (confidence: low)
struct D3DXVECTOR3
{
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
    float z;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct D3DXMATRIX
{
    float m[4][4];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct D3DXPLANE
{
    // src: GUESS (confidence: low)
    __forceinline D3DXPLANE(float fA, float fB, float fC, float fD) { a = fA; b = fB; c = fC; d = fD; }
    float a;  // src: GUESS (confidence: low)
    float b;  // src: GUESS (confidence: low)
    float c;  // src: GUESS (confidence: low)
    float d;  // src: GUESS (confidence: low)
};
// src: SDK [0x0080e75a]
extern "C" D3DXVECTOR3* __stdcall D3DXVec3Unproject(D3DXVECTOR3* pOut, const D3DXVECTOR3* pV, const void* pViewport,
                                                    const D3DXMATRIX* pProjection, const D3DXMATRIX* pView,
                                                    const D3DXMATRIX* pWorld);
// src: SDK [0x0080e754]
extern "C" D3DXVECTOR3* __stdcall D3DXPlaneIntersectLine(D3DXVECTOR3* pOut, const D3DXPLANE* pP, const D3DXVECTOR3* pV1,
                                                         const D3DXVECTOR3* pV2);

// src: GUESS (confidence: low)
struct Vec2_005d6e60
{
    float x;  // src: GUESS (confidence: low)
    float y;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Vec3_0055c6b0 : public D3DXVECTOR3
{
    // src: GUESS (confidence: low)
    __forceinline Vec3_0055c6b0() { x = 0.0f; y = 0.0f; z = 0.0f; }
    // src: GUESS (confidence: low)
    __forceinline Vec3_0055c6b0(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    // src: GUESS (confidence: low)
    __forceinline Vec3_0055c6b0(const Vec3_0055c6b0& o) { x = o.x; y = o.y; z = o.z; }
    // src: GUESS (confidence: low)
    __forceinline Vec3_0055c6b0 operator-() const { return Vec3_0055c6b0(-x, -y, -z); }
    // src: GUESS (confidence: low)
    __forceinline Vec3_0055c6b0 operator-(const Vec3_0055c6b0& o) const { return *this + -o; }
    // src: GUESS (confidence: low)
    __forceinline Vec3_0055c6b0 operator+(const Vec3_0055c6b0& o) const { return Vec3_0055c6b0(x + o.x, y + o.y,
            z + o.z); }
};
// src: GUESS (confidence: low)
struct Vec3_008e4a50;
// src: GUESS (confidence: low)
class PointSet_008e4a50
{
public:
    // src: GUESS (confidence: low)
    virtual void Handle0() = 0;
    // src: GUESS (confidence: low)
    virtual void Handle1() = 0;
    // src: GUESS (confidence: low)
    virtual void GetMatrices(D3DXMATRIX* pkView, D3DXMATRIX* pkProjection) = 0;
    // src: GUESS (confidence: low) [0x0084a9f0]
    void GetPoint(Vec3_008e4a50& kPoint, int iPoint) const;
};
// src: GUESS (confidence: low)
struct Vec3_005d6e60;
// src: GUESS (confidence: low)
class View_005d6e60
{
public:
    // src: GUESS (confidence: low) [0x005d6e60]
    void GetPlace(const Vec2_005d6e60* pkScreen, Vec3_005d6e60* pkPlace);
};
// src: GUESS (confidence: low)
class Banners_005dbc10
{
    int m_i00;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x01890328]
extern Banners_005dbc10 g_kObject_01890328;
// src: GUESS (confidence: low)
struct Mode_0055ce60
{
    char m_ac000[0x758];  // src: GUESS (confidence: low)
    int m_i758;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct EngineOwner_0076c1c0
{
    char m_ac00[0xc0];  // src: GUESS (confidence: low)
    Mode_0055ce60* m_pkMode;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00b49338]
extern EngineOwner_0076c1c0* g_pEngineOwner_0076c1c0;
// src: GUESS (confidence: low) [0x00c168d0]
extern float g_fGroundScale_00c168d0;
// src: GUESS (confidence: low) [0x00b4f72c]
extern float g_fOption_00b4f72c;
// src: GUESS (confidence: low) [0x00c1656c]
extern int g_wrapMode_00d90fbc;
// src: GUESS (confidence: low) [0x00c1657c]
extern float g_fDefaultLeft_0055bbf0;
// src: GUESS (confidence: low) [0x00c16580]
extern float g_fDefaultRight_0055bbf0;
// src: GUESS (confidence: low) [0x00c16584]
extern float g_fZeroHeight_0055c100;
// src: GUESS (confidence: low) [0x00c16588]
extern float g_fDefaultTop_0055bbf0;
// src: GUESS (confidence: low) [0x00c1658c]
extern float g_fDefaultBottom_0055bbf0;
// src: GUESS (confidence: low) [0x00c16594]
extern float g_fMapWidth_0055c100;

// Where the mouse is and where it was.
// src: GUESS (confidence: low)
struct DragEvent_0055ce60
{
    Vec2_005d6e60 m_kNow;  // src: GUESS (confidence: low)
    Vec2_005d6e60 m_kBefore;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Camera_0055c6b0
{
public:
    // src: GUESS (confidence: low) [0x0055ce60]
    void OnDrag_0055ce60(const DragEvent_0055ce60* pkEvent);
private:
    // src: GUESS (confidence: low) [0x0055c100]
    int IsValid(const Vec3_0055c6b0& kPosition);
    // src: GUESS (confidence: low)
    __forceinline void Clamp(Vec3_0055c6b0& kPoint)
    {
        Vec3_0055c6b0 kView;
        GetPoints().GetPoint((Vec3_008e4a50&)kView, 2);
        float fSlope;
        if (kView.z == 0.0f)
            fSlope = 0.0f;
        else
        {
            fSlope = -1.0f / kView.z;
            fSlope *= kView.y;
        }
        const float& fHeight = kPoint.z - g_fZeroHeight_0055c100;
        const float fOffset = fHeight * fSlope;
        const float fBottom = g_fDefaultBottom_0055bbf0 - fOffset;
        const float fTop = g_fDefaultRight_0055bbf0 - fOffset;
        if (kPoint.y > fBottom)
            kPoint.y = fBottom - 0.001f;
        else if (kPoint.y < fTop)
            kPoint.y = fTop + 0.001f;
        float fX = kPoint.x;
        const float fY = fOffset + kPoint.y;
        if (g_wrapMode_00d90fbc == 1)
        {
            while (fX < g_fDefaultLeft_0055bbf0)
                fX += g_fMapWidth_0055c100;
            while (fX >= g_fDefaultTop_0055bbf0)
                fX -= g_fMapWidth_0055c100;
        }
        if (fX < m_fLeft)
            kPoint.x = m_fLeft + 0.001f;
        else if (fX > m_fRight)
            kPoint.x = m_fRight - 0.001f;
        if (fY < m_fLow)
            kPoint.y = m_fLow + 0.001f - fOffset;
        else if (fY > m_fHigh)
            kPoint.y = m_fHigh - 0.001f - fOffset;
    }
    // src: GUESS (confidence: low)
    __forceinline PointSet_008e4a50& GetPoints() { return *(PointSet_008e4a50*)m_acPoints; }

    int m_i00;  // src: GUESS (confidence: low)
    char m_acPoints[0x60];  // src: GUESS (confidence: low)
    float m_f64;  // src: GUESS (confidence: low)
    float m_f68;  // src: GUESS (confidence: low)
    float m_f6C;  // src: GUESS (confidence: low)
    int m_ai70[27];  // src: GUESS (confidence: low)
    Vec3_0055c6b0 m_kPosition;  // +0xdc, src: GUESS (confidence: low)
    char m_acE8[0x1d];  // src: GUESS (confidence: low)
    unsigned char m_uc105;  // src: GUESS (confidence: low)
    bool m_b106;  // src: GUESS (confidence: low)
    bool m_b107;  // src: GUESS (confidence: low)
    bool m_b108;  // src: GUESS (confidence: low)
    char m_ac109[7];  // src: GUESS (confidence: low)
    float m_fLeft;  // +0x110, src: GUESS (confidence: low)
    float m_fRight;  // src: GUESS (confidence: low)
    float m_fLow;  // src: GUESS (confidence: low)
    float m_fHigh;  // src: GUESS (confidence: low)
};

void Camera_0055c6b0::OnDrag_0055ce60(const DragEvent_0055ce60* pkEvent)
{
    Vec3_0055c6b0 kPosition;
    if (g_pEngineOwner_0076c1c0 && g_pEngineOwner_0076c1c0->m_pkMode && g_pEngineOwner_0076c1c0->m_pkMode->m_i758 == 2)
    {
        Vec3_0055c6b0 kNow;
        Vec3_0055c6b0 kBefore;
        ((View_005d6e60*)&g_kObject_01890328)->GetPlace(&pkEvent->m_kBefore, (Vec3_005d6e60*)&kBefore);
        ((View_005d6e60*)&g_kObject_01890328)->GetPlace(&pkEvent->m_kNow, (Vec3_005d6e60*)&kNow);
        const Vec3_0055c6b0 kWay = kNow - kBefore;
        kPosition.x = m_f64 + kWay.x;
        kPosition.y = m_f68 + kWay.y;
        kPosition.z = m_f6C;
    }
    else if (m_b108)
    {
        Vec2_005d6e60 akMouse[2];
        akMouse[0] = pkEvent->m_kBefore;
        akMouse[1] = pkEvent->m_kNow;
        Vec3_0055c6b0 akPlace[2];
        D3DXMATRIX kView;
        D3DXMATRIX kProjection;
        GetPoints().GetMatrices(&kView, &kProjection);
        for (unsigned int ui = 0; ui < 2; ++ui)
        {
            const Vec3_0055c6b0 kNearPlane(akMouse[ui].x, akMouse[ui].y, 0.0f);
            const Vec3_0055c6b0 kFarPlane(akMouse[ui].x, akMouse[ui].y, 1.0f);
            Vec3_0055c6b0 kFar;
            Vec3_0055c6b0 kNear;
            D3DXVec3Unproject(&kFar, &kFarPlane, 0, &kProjection, &kView, 0);
            D3DXVec3Unproject(&kNear, &kNearPlane, 0, &kProjection, &kView, 0);
            const D3DXPLANE kGround(0.0f, 0.0f, 1.0f, g_fGroundScale_00c168d0 * -60.0f);
            D3DXPlaneIntersectLine(&akPlace[ui], &kGround, &kFar, &kNear);
        }
        const Vec3_0055c6b0 kStep = akPlace[1] - akPlace[0];
        const float fOption = g_fOption_00b4f72c;
        kPosition.x = kStep.x * fOption + m_f64;
        kPosition.y = kStep.y * fOption + m_f68;
        kPosition.z = m_f6C;
    }
    Clamp(kPosition);
    if (IsValid(kPosition))
    {
        m_kPosition = kPosition;
        m_f64 = kPosition.x;
        m_f68 = kPosition.y;
    }
    m_uc105 &= 0xfe;
    m_b107 = true;
}
