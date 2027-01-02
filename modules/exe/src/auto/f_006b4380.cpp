// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE +/GS-
// Works out how large a scroll panel's contents are and how far they can be scrolled, sizes the scroll bar's thumb and
// hides the buttons and the bar when everything fits.
#include <algorithm>

// src: GUESS (confidence: low)
struct Vec2_006b4380
{
    // src: GUESS (confidence: low)
    Vec2_006b4380() {}
    // src: GUESS (confidence: low)
    Vec2_006b4380(float fX, float fY) : x(fX), y(fY) {}
    // src: GUESS (confidence: low)
    Vec2_006b4380(const Vec2_006b4380& k) { x = k.x; y = k.y; }
    // src: GUESS (confidence: low)
    __forceinline void Set(float fX, float fY) { x = fX; y = fY; }
    float x;  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    float y;
};

// src: GUESS (confidence: low)
struct Box_006b4380
{
    // src: GUESS (confidence: low)
    __forceinline void Set(float a, float b, float c, float d) { m_fLeft = a; m_fRight = b; m_fTop = c; m_fBottom = d; }
    float m_fLeft;  // src: GUESS (confidence: low)
    float m_fRight;  // src: GUESS (confidence: low)
    float m_fTop;  // src: GUESS (confidence: low)
    float m_fBottom;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low)
class ControlBase_006b4380
{
public:
    // src: GUESS (confidence: low)
    virtual void Func000();
    // src: GUESS (confidence: low)
    virtual void Func004();
    // src: GUESS (confidence: low)
    virtual void Func008();
    // src: GUESS (confidence: low)
    virtual void Func00c();
    // src: GUESS (confidence: low)
    virtual void Func010();
    // src: GUESS (confidence: low)
    virtual void Func014();
    // src: GUESS (confidence: low)
    virtual void Func018();
    // src: GUESS (confidence: low)
    virtual void Func01c();
    // src: GUESS (confidence: low)
    virtual void Func020();
    // src: GUESS (confidence: low)
    virtual void Func024();
    // src: GUESS (confidence: low)
    virtual void Func028();
    // src: GUESS (confidence: low)
    virtual void Func02c();
    // src: GUESS (confidence: low)
    virtual void Func030();
    // src: GUESS (confidence: low)
    virtual void Func034();
    // src: GUESS (confidence: low)
    virtual void Func038();
    // src: GUESS (confidence: low)
    virtual void Func03c();
    // src: GUESS (confidence: low)
    virtual void Func040();
    // src: GUESS (confidence: low)
    virtual void Func044();
    // src: GUESS (confidence: low)
    virtual void Func048();
    // src: GUESS (confidence: low)
    virtual void Func04c();
    // src: GUESS (confidence: low)
    virtual void Func050();
    // src: GUESS (confidence: low)
    virtual void Func054();
    // src: GUESS (confidence: low)
    virtual void Func058();
    // src: GUESS (confidence: low)
    virtual void Func05c();
    // src: GUESS (confidence: low)
    virtual void Func060();
    // src: GUESS (confidence: low)
    virtual void Func064();
    // src: GUESS (confidence: low)
    virtual void Func068();
    // src: GUESS (confidence: low)
    virtual void Func06c();
    // src: GUESS (confidence: low)
    virtual void Func070();
    // src: GUESS (confidence: low)
    virtual void Func074();
    // src: GUESS (confidence: low)
    virtual void Func078();
    // src: GUESS (confidence: low)
    virtual void Func07c();
    // src: GUESS (confidence: low)
    virtual void Func080();
    // src: GUESS (confidence: low)
    virtual void Func084();
    // src: GUESS (confidence: low)
    virtual void SetHidden(bool bHidden);
    // src: GUESS (confidence: low)
    int m_ai04[7];
    // src: GUESS (confidence: low)
    Vec2_006b4380 m_kExtent;
    // src: GUESS (confidence: low)
    int m_ai28[2];
    // src: GUESS (confidence: low)
    Vec2_006b4380 m_kSize;
    // src: GUESS (confidence: low)
    int m_ai38[2];
    // src: GUESS (confidence: low)
    unsigned int m_uiFlags;
};

// src: GUESS (confidence: low)
struct Children_006b4380
{
    // src: GUESS (confidence: low)
    int m_i00;
    // src: GUESS (confidence: low)
    __forceinline ControlBase_006b4380** Begin() const { return m_apkItems; }
    // src: GUESS (confidence: low)
    __forceinline ControlBase_006b4380** End() const { return m_apkItems + m_uiCount; }
    // src: GUESS (confidence: low)
    ControlBase_006b4380** m_apkItems;
    // src: GUESS (confidence: low)
    unsigned int m_uiCount;
};

// src: GUESS (confidence: low)
class SliderControl : public ControlBase_006b4380
{
public:
    // src: GUESS (confidence: low) [0x006b4d60]
    void SetThumbRatio(float fRatio);
    // src: GUESS (confidence: low)
    char m_ac44[0x628 - 0x44];
    // src: GUESS (confidence: low)
    float m_fSteps;
};

// src: GUESS (confidence: low)
class ScrollPanelControl : public ControlBase_006b4380
{
public:
    // src: GUESS (confidence: low) [0x006b4380]
    void CalculateInternalSize();
    // src: GUESS (confidence: low)
    void Measure();
    // src: GUESS (confidence: low)
    void SetSteps(float fVisible, const float& fContent);
    // src: GUESS (confidence: low) [0x006b39a0]
    void SetScrollValue(float fValue);
    // src: GUESS (confidence: low)
    int m_ai44[13];
    // src: GUESS (confidence: low)
    Children_006b4380* m_pkChildren;
    // src: GUESS (confidence: low)
    int m_ai7c[2];
    // src: GUESS (confidence: low)
    Vec2_006b4380 m_kInternal;
    Box_006b4380 m_kBox;  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    float m_fOffsetX;
    // src: GUESS (confidence: low)
    float m_fOffsetY;
    // src: GUESS (confidence: low)
    float m_fScrollValue;
    // src: GUESS (confidence: low)
    float m_fRatio;
    // src: GUESS (confidence: low)
    float m_fMin;
    // src: GUESS (confidence: low)
    float m_fMax;
    // src: GUESS (confidence: low)
    float m_fStep;
    // src: GUESS (confidence: low)
    int m_aib8[4];
    // src: GUESS (confidence: low)
    ControlBase_006b4380* m_pkFirst;
    // src: GUESS (confidence: low)
    ControlBase_006b4380* m_pkSecond;
    // src: GUESS (confidence: low)
    SliderControl* m_pkScrollBar;
};

// src: GUESS (confidence: low)
__forceinline void ScrollPanelControl::Measure()
{
    if (m_pkChildren)
    {
        ControlBase_006b4380** ppkEnd = m_pkChildren->End();
        for (ControlBase_006b4380** ppk = m_pkChildren->Begin(); ppk != ppkEnd; ++ppk)
        {
            ControlBase_006b4380* pkChild = *ppk;
            if (pkChild && !(pkChild->m_uiFlags & 2))
            {
                if (!(pkChild->m_uiFlags & 0x200) && !(pkChild->m_uiFlags & 0x40))
                {
                    m_kBox.m_fRight = std::max(m_kBox.m_fRight, pkChild->m_kExtent.x);
                    m_kBox.m_fBottom = std::max(m_kBox.m_fBottom, pkChild->m_kExtent.y);
                }
                else
                    m_uiFlags |= 0x2000000;
            }
        }
    }
}

// src: GUESS (confidence: low)
__forceinline void ScrollPanelControl::SetSteps(float fVisible, const float& fContent)
{
    if (fContent == 0.0f)
        m_fRatio = fVisible;
    else
        m_fRatio = fVisible / fContent;
    if (m_fRatio < 0.7f)
    {
        const float fLine = fVisible * 0.1f;
        m_fStep = fLine / fContent;
    }
    else
        m_fStep = 0.5f;
    if (m_pkScrollBar)
    {
        m_pkScrollBar->SetThumbRatio(m_fRatio);
        m_pkScrollBar->m_fSteps = (float)(unsigned int)(1.0f / m_fStep);
    }
}

void ScrollPanelControl::CalculateInternalSize()
{
    m_kBox.Set(0.0f, m_kSize.x, 0.0f, m_kSize.y);
    Measure();
    m_fRatio = 1.0f;
    if (m_uiFlags & 0x400000)
    {
        m_fMin = m_kBox.m_fTop;
        m_fMax = m_kSize.y - m_kBox.m_fBottom;
        m_kInternal.Set(m_kSize.x, m_kBox.m_fBottom - m_kBox.m_fTop);
        const float fContent = m_kInternal.y;
        SetSteps(m_kSize.y, fContent);
    }
    else
    {
        m_fMin = m_kBox.m_fLeft;
        m_fMax = m_kSize.x - m_kBox.m_fRight;
        m_kInternal.Set(m_kBox.m_fRight - m_kBox.m_fLeft, m_kSize.y);
        const float fContent = m_kInternal.x;
        SetSteps(m_kSize.x, fContent);
    }
    if (m_fRatio >= 1.0f || m_fRatio == 0.0f)
    {
        if (m_uiFlags & 0x800000)
        {
            if (m_pkFirst)
                m_pkFirst->SetHidden(true);
            if (m_pkSecond)
                m_pkSecond->SetHidden(true);
            if (m_pkScrollBar)
                m_pkScrollBar->SetHidden(true);
        }
        else
            m_uiFlags |= 0x1000000;
    }
    else
    {
        if (m_uiFlags & 0x800000)
        {
            if (m_pkFirst)
                m_pkFirst->SetHidden(false);
            if (m_pkSecond)
                m_pkSecond->SetHidden(false);
            if (m_pkScrollBar)
                m_pkScrollBar->SetHidden(false);
        }
        else
            m_uiFlags &= ~0x1000000;
    }
    SetScrollValue(m_fScrollValue);
}
