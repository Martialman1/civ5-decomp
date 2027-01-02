// c5d-cflags: -/EHsc -/GL
// Writes the two colours of every player into the picture that the fog of war takes them from: the first ones into its
// first row, the second ones into the row below.

// src: GUESS (confidence: low)
struct Color_005d7260
{
    float m_fR;  // src: GUESS (confidence: low)
    float m_fG;  // src: GUESS (confidence: low)
    float m_fB;  // src: GUESS (confidence: low)
};
// A colour in the picture, one byte for each part.
// src: GUESS (confidence: low)
struct Pixel_00459870
{
    unsigned char m_ucR;  // src: GUESS (confidence: low)
    unsigned char m_ucG;  // src: GUESS (confidence: low)
    unsigned char m_ucB;  // src: GUESS (confidence: low)
    unsigned char m_ucA;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class TextureData_00533410
{
public:
    int m_ai00[17];              // src: GUESS (confidence: low)
    unsigned char* m_pucData;    // +0x44  src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Renderer_00533410
{
public:
    // src: GUESS (confidence: low) [0x008250d0]
    void UpdateTexture(int hTexture, TextureData_00533410* pkData, int iFlags);
};
// src: GUESS (confidence: low) [0x02ea1430]
extern Renderer_00533410* g_pkRenderer_00533410;

// src: GUESS (confidence: low)
class ColorTable_005d7260
{
public:
    // src: GUESS (confidence: low) [0x00459870]
    void SetColors(const Color_005d7260* pkFirst, const Color_005d7260* pkSecond, unsigned int uiCount);

    char m_ac00[0xdc];               // src: GUESS (confidence: low)
    TextureData_00533410* m_pkData;  // +0xdc  src: GUESS (confidence: low)
    int m_hTexture;                  // +0xe0  src: GUESS (confidence: low)
};

void ColorTable_005d7260::SetColors(const Color_005d7260* pkFirst, const Color_005d7260* pkSecond, unsigned int uiCount)
{
    Pixel_00459870* pkTop = (Pixel_00459870*)m_pkData->m_pucData;
    Pixel_00459870* pkBottom = pkTop + 128;
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        Pixel_00459870& kTop = pkTop[i];
        Pixel_00459870& kBottom = pkBottom[i];
        kTop.m_ucA = 255;
        kTop.m_ucR = (unsigned char)(pkFirst[i].m_fR * 255.0f);
        kTop.m_ucG = (unsigned char)(pkFirst[i].m_fG * 255.0f);
        kTop.m_ucB = (unsigned char)(pkFirst[i].m_fB * 255.0f);
        kBottom.m_ucA = 255;
        kBottom.m_ucR = (unsigned char)(pkSecond[i].m_fR * 255.0f);
        kBottom.m_ucG = (unsigned char)(pkSecond[i].m_fG * 255.0f);
        kBottom.m_ucB = (unsigned char)(pkSecond[i].m_fB * 255.0f);
    }
    g_pkRenderer_00533410->UpdateTexture(m_hTexture, m_pkData, 0);
}
