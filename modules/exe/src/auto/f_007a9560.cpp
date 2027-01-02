// c5d-cflags: -/EHsc -/GL
// Draws the picture anew as its kind asks: from the shared source, or from one of its two own textures, which it then replaces.
// src: GUESS (confidence: low)
class FieldOwner_00510a20;
// src: GUESS (confidence: low) [0x00c16820]
extern FieldOwner_00510a20 g_kFields_00c16820;

// src: GUESS (confidence: low)
class Cache_004b8280
{
public:
    // src: GUESS (confidence: low) [0x0045a540]
    void Release(int iHandle);
};
// src: GUESS (confidence: low) [0x03fcf180]
extern Cache_004b8280 g_kCache_03fcf180;

// src: GUESS (confidence: low)
class RenderItem_007a57a0
{
public:
    // src: GUESS (confidence: low) [0x007a57a0]
    void Rebuild(int iTexture);
};

// src: GUESS (confidence: low)
struct Page_007a9560
{
    int m_ai000[0x102];  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Point_007a9560
{
    // src: GUESS (confidence: low)
    __forceinline Point_007a9560() {}
    // src: GUESS (confidence: low)
    __forceinline Point_007a9560(int iX, int iY) : m_iX(iX), m_iY(iY) {}

    int m_iX;  // src: GUESS (confidence: low)
    int m_iY;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Target_007a9560
{
    Page_007a9560* m_pkPage;  // src: GUESS (confidence: low)
    Point_007a9560 m_kPlace;  // src: GUESS (confidence: low)
    Point_007a9560 m_kEnd;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
struct Source_007a9560
{
    // src: GUESS (confidence: low)
    Source_007a9560(FieldOwner_00510a20* pkFields, bool bFlag) : m_bFlag(bFlag) { m_pkFields = pkFields; }

    FieldOwner_00510a20* m_pkFields;  // src: GUESS (confidence: low)
    bool m_bFlag;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class Drawing_007a9560
{
public:
    // src: GUESS (confidence: low) [0x007a93e0]
    void Draw(const Target_007a9560& kTarget, const Source_007a9560& kSource);
};

// src: GUESS (confidence: low) [0x00652100]
int MakeTexture_00652100(int iPicture, int* piInfo);

// src: GUESS (confidence: low)
class Picture_007a9560
{
public:
    // src: GUESS (confidence: low) [0x007a9560]
    void Redraw(int iUnknown);
    // src: GUESS (confidence: low) [0x007a5930]
    void Paint(int iPicture, int iUnknown);

    char m_ac00000[0x50c];  // src: GUESS (confidence: low)
    Drawing_007a9560 m_kDrawing;  // src: GUESS (confidence: low)
    char m_ac0050d[0x17];  // src: GUESS (confidence: low)
    RenderItem_007a57a0 m_kItem;  // src: GUESS (confidence: low)
    char m_ac00525[0xb8c - 0x525];  // src: GUESS (confidence: low)
    int m_iKind;  // src: GUESS (confidence: low)
    char m_ac00b90[0x13910 - 0xb90];  // src: GUESS (confidence: low)
    int m_i13910;  // src: GUESS (confidence: low)
    int m_i13914;  // src: GUESS (confidence: low)
    int m_iPage;  // src: GUESS (confidence: low)
    int m_ai1391c[3];  // src: GUESS (confidence: low)
    int m_iWidth;  // src: GUESS (confidence: low)
    int m_iHeight;  // src: GUESS (confidence: low)
    bool m_b13930;  // src: GUESS (confidence: low)
    int m_ai13934[4];  // src: GUESS (confidence: low)
    int m_iFirst;  // src: GUESS (confidence: low)
    int m_iSecond;  // src: GUESS (confidence: low)
    int m_iFirstTexture;  // src: GUESS (confidence: low)
    int m_iSecondTexture;  // src: GUESS (confidence: low)
    Page_007a9560 m_akPages[4];  // src: GUESS (confidence: low)
};

void Picture_007a9560::Redraw(int iUnknown)
{
    if (m_iKind == 0 && 0 != m_i13910)
    {
        Target_007a9560 kTarget;
        kTarget.m_pkPage = &m_akPages[m_iPage];
        kTarget.m_kEnd.m_iX = m_iWidth - 16;
        kTarget.m_kEnd.m_iY = m_iHeight - 16;
        kTarget.m_kPlace = Point_007a9560(32, 32);
        m_kDrawing.Draw(kTarget, Source_007a9560(&g_kFields_00c16820, m_b13930));
        return;
    }
    if (m_iKind == 2)
    {
        Paint(m_iFirst, iUnknown);
        g_kCache_03fcf180.Release(m_iFirstTexture);
        m_iFirstTexture = MakeTexture_00652100(m_iFirst, m_ai13934);
        m_kItem.Rebuild(m_iFirstTexture);
    }
    else if (3 == m_iKind)
    {
        Paint(m_iSecond, iUnknown);
        g_kCache_03fcf180.Release(m_iSecondTexture);
        m_iSecondTexture = MakeTexture_00652100(m_iSecond, m_ai13934);
        m_kItem.Rebuild(m_iSecondTexture);
    }
}
