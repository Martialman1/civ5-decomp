// c5d-cflags: -/EHsc -/GL -/arch:SSE2 +/arch:SSE
// Writes the profiler's list of frames into an open file, one line for each profiled item, as a table for a spreadsheet or for a wiki.
// c5d-review: the exe has nine copies of the text ", " (this file was built without shared string literals); the name of the
// c5d-review: literal already belongs to the copy at 0x00a179c0, so the copy used here is declared by its address. The two
// c5d-review: formats for the rate are there twice for this function alone; the first copy of each is declared in the same way.
// c5d-review: #pragma comment keeps the function, which only another file calls.
#include <string.h>

// src: GUESS (confidence: medium) [0x0045e060]
void FStringFree(void* pBlock);
// src: GUESS (confidence: medium)
class FStringA
{
public:
    // src: GUESS (confidence: low)
    struct Header
    {
        int m_iCapacity;  // src: GUESS (confidence: low)
        int m_iLength;    // src: GUESS (confidence: low)
        short m_sField08; // src: GUESS (confidence: low)
        short m_sNoFree;  // src: GUESS (confidence: low)
    };
    char* m_pszData;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x007975e0]
class SaveString_007975e0 : public FStringA
{
public:
    // src: GUESS (confidence: low)
    __forceinline SaveString_007975e0() { m_pszData = (char*)GetInitData() + 0x0c; }
    // src: GUESS (confidence: low)
    __forceinline ~SaveString_007975e0()
    {
        Header* pBlock = (Header*)m_pszData - 1;
        if (pBlock != 0 && pBlock != GetInitData() && pBlock->m_sNoFree == 0)
            FStringFree(pBlock);
        m_pszData = 0;
        m_pszData = (char*)GetInitData() + 0x0c;
    }
    // src: EXE [0x0045e5c0]
    static void* GetInitData();
    // src: GUESS (confidence: low) [0x0045f8c0]
    void Format(const char* szFormat, ...);
    // src: GUESS (confidence: low) [0x0045e5f0]
    void Insert(int iPosition, int iLength, const char* szText, int iUnused);
    // src: GUESS (confidence: low) [0x0045fda0]
    void Assign(int iLength, const char* szText, int iUnused);
    // src: GUESS (confidence: low)
    __forceinline int GetLength() const { return ((const Header*)m_pszData - 1)->m_iLength; }
    // src: GUESS (confidence: low)
    __forceinline void Append(const char* szText) { Insert(GetLength(), szText ? strlen(szText) : 0, szText, 0); }
    // src: GUESS (confidence: low)
    __forceinline void Set(const char* szText)
    {
        Assign(szText ? strlen(szText) : 0, szText, 0);
    }
};
// src: GUESS (confidence: low)
class Text_00422de0
{
public:
    // src: GUESS (confidence: low) [0x00422de0]
    Text_00422de0& operator=(const char* szText);
};
// src: GUESS (confidence: low)
class String_0040a570
{
public:
    // src: GUESS (confidence: low) [0x00460580]
    void Reserve(int iLength);
};
// src: GUESS (confidence: low)
class Text_0045fd20
{
public:
    // src: GUESS (confidence: low) [0x0045fd20]
    void Grow(int iLength);
};
// src: GUESS (confidence: low)
class Text_00423ec0;
// src: GUESS (confidence: low)
class FixedBuffer_00423ec0
{
public:
    // src: GUESS (confidence: low) [0x00423ec0]
    FixedBuffer_00423ec0(Text_00423ec0& strOwner);

private:
    int m_ai00[0x43];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class FStringA_00483b00;
// src: GUESS (confidence: low)
class Lookup_00483b00
{
    friend class Profiler_00793730;

private:
    // src: GUESS (confidence: low) [0x00483b90]
    int FindNarrow_00483b90(const FStringA_00483b00& strLine);
};
// src: GUESS (confidence: low)
class NamedFile_0046aa20
{
public:
    // src: GUESS (confidence: low)
    virtual void V00();
    // src: GUESS (confidence: low)
    virtual void V04();
    // src: GUESS (confidence: low)
    virtual void V08();
    // src: GUESS (confidence: low)
    virtual void Close();
    // src: GUESS (confidence: low)
    virtual void V10();
    // src: GUESS (confidence: low)
    virtual void V14();
    // src: GUESS (confidence: low)
    virtual void V18();
    // src: GUESS (confidence: low)
    virtual void V1c();
    // src: GUESS (confidence: low)
    virtual void V20();
    // src: GUESS (confidence: low)
    virtual void V24();
    // src: GUESS (confidence: low)
    virtual bool IsReady();
};
// The text ", ".
// src: GUESS (confidence: low) [0x009a5db4]
extern const char g_szComma_009a5db4[];
// The text ", %.3f".
// src: GUESS (confidence: low) [0x009a5d9c]
extern const char g_szRate_009a5d9c[];
// The text "%.3f |".
// src: GUESS (confidence: low) [0x009a5da4]
extern const char g_szWikiRate_009a5da4[];
// src: GUESS (confidence: low) [0x00793c00]
const char* Get_00793c00(unsigned int uiItem);

// src: GUESS (confidence: low)
struct Sample_00792e90
{
    float m_fTime;        // src: GUESS (confidence: low)
    unsigned int m_uiItem;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Profiler_00793730
{
private:
    // src: GUESS (confidence: low) [0x00792e90]
    void WriteFrames(NamedFile_0046aa20& kFile, int iWhat, int iFormat);
    // src: GUESS (confidence: low)
    __forceinline void WriteLine(NamedFile_0046aa20& kFile, const SaveString_007975e0& strLine)
    {
        ((Lookup_00483b00&)kFile).FindNarrow_00483b90((const FStringA_00483b00&)strLine);
    }

    static const unsigned int MAX_SAMPLES = 36000;  // src: GUESS (confidence: low)
    int m_ai00[5];                // src: GUESS (confidence: low)
    Sample_00792e90* m_pkBegin;   // src: GUESS (confidence: low)
    Sample_00792e90* m_pkEnd;     // src: GUESS (confidence: low)
    int m_i1c;                    // src: GUESS (confidence: low)
    unsigned int m_uiFirst;       // src: GUESS (confidence: low)
    unsigned int m_uiFrame;       // src: GUESS (confidence: low)
};
#pragma comment(linker, "/include:?WriteFrames@Profiler_00793730@@AAEXAAVNamedFile_0046aa20@@HH@Z")

void Profiler_00793730::WriteFrames(NamedFile_0046aa20& kFile, int iWhat, int iFormat)
{
    if (kFile.IsReady())
    {
        const unsigned int uiCount = m_pkEnd - m_pkBegin;
        if (uiCount != 0)
        {
            const unsigned int uiColumns = iWhat;
            unsigned int uiStep = 1;
            if (uiColumns > 0)
            {
                uiStep = uiCount / uiColumns;
                if (uiCount % uiColumns)
                    ++uiStep;
            }
            SaveString_007975e0 strLine;
            if (iFormat == 0)
                (Text_00422de0&)strLine = "Frame";
            else if (iFormat == 1)
                (Text_00422de0&)strLine = "|| Frame ||";
            const unsigned int uiFrame = m_uiFrame - uiCount;
            SaveString_007975e0 strItem;
            FixedBuffer_00423ec0 kBuffer((Text_00423ec0&)strItem);
            if (uiStep == 1)
            {
                for (unsigned int i = 0; i < uiCount; ++i)
                {
                    if (iFormat == 0)
                        strItem.Format(", %d", uiFrame + i);
                    else if (iFormat == 1)
                        strItem.Format(" %d ||", uiFrame + i);
                }
            }
            else
            {
                unsigned int uiAt = m_uiFirst;
                unsigned int i = 0;
                while (i < uiCount)
                {
                    unsigned int uiNum = 0;
                    unsigned int uiLeft = uiStep;
                    const Sample_00792e90* pkSamples = m_pkBegin;
                    const unsigned int uiThis = pkSamples[uiAt].m_uiItem;
                    unsigned int j = uiAt;
                    while (uiLeft)
                    {
                        --uiLeft;
                        if (i >= uiCount)
                            break;
                        if (j != uiAt && pkSamples[j].m_uiItem != uiThis)
                            break;
                        ++j;
                        ++uiNum;
                        if (j >= MAX_SAMPLES)
                            j = 0;
                        ++i;
                    }
                    if (iFormat == 0)
                        strItem.Format(", %d-%d", i + uiFrame, i + uiNum + uiFrame - 1);
                    else if (iFormat == 1)
                        strItem.Format(" %d-%d ||", i + uiFrame, i + uiNum + uiFrame - 1);
                    strLine.Append(strItem.m_pszData);
                    uiAt += uiNum;
                    if (uiAt >= MAX_SAMPLES)
                        uiAt -= MAX_SAMPLES;
                }
            }
            WriteLine(kFile, strLine);

            unsigned int uiItem = 0;
            unsigned int uiPos = 0;
            unsigned int uiPrinted = 0;
            ((String_0040a570&)strLine).Reserve(0);
            unsigned int uiAt = m_uiFirst;
            while (uiPos < uiCount)
            {
                unsigned int uiNum = uiStep;
                const Sample_00792e90* const pkSamples = m_pkBegin;
                float fRate;
                if (uiStep == 1)
                {
                    fRate = 1.0f / pkSamples[uiAt].m_fTime;
                }
                else
                {
                    float fSum = 0.0f;
                    uiNum = 0;
                    unsigned int uiLeft = uiPos + uiStep <= uiCount ? uiStep : uiCount - uiPos;
                    const unsigned int uiThis = pkSamples[uiAt].m_uiItem;
                    unsigned int j = uiAt;
                    while (uiLeft)
                    {
                        --uiLeft;
                        if (j != uiAt && pkSamples[j].m_uiItem != uiThis)
                            break;
                        fSum += pkSamples[j].m_fTime;
                        ++j;
                        ++uiNum;
                        if (j >= MAX_SAMPLES)
                            j = 0;
                    }
                    fRate = 1.0f / (fSum / (float)uiNum);
                }
                const Sample_00792e90& kNext = pkSamples[uiAt];
                if (kNext.m_uiItem != uiItem)
                {
                    if (strLine.GetLength() != 0)
                    {
                        if (iFormat == 0)
                            strItem.Format(g_szRate_009a5d9c, fRate);
                        else if (iFormat == 1)
                            strItem.Format(g_szWikiRate_009a5da4, fRate);
                        strLine.Append(strItem.m_pszData);
                        WriteLine(kFile, strLine);
                    }
                    if (iFormat == 0)
                        strLine.Set(Get_00793c00(kNext.m_uiItem));
                    else if (iFormat == 1)
                        strLine.Format("| %s |", Get_00793c00(kNext.m_uiItem));
                    if (uiPrinted != 0)
                    {
                        unsigned int uiLength = strLine.GetLength();
                        ((Text_0045fd20&)strLine).Grow(uiLength + uiPrinted * 2);
                        if (iFormat == 0)
                        {
                            for (unsigned int k = 0; k < uiPrinted; ++k)
                            {
                                strLine.Insert(uiLength, 2, g_szComma_009a5db4, 0);
                                uiLength += 2;
                            }
                        }
                        else if (iFormat == 1)
                        {
                            for (unsigned int k = 0; k < uiPrinted; ++k)
                            {
                                strLine.Insert(uiLength, 2, " |", 0);
                                uiLength += 2;
                            }
                        }
                    }
                    uiItem = kNext.m_uiItem;
                }
                if (iFormat == 0)
                    strItem.Format(", %.3f", fRate);
                else if (iFormat == 1)
                    strItem.Format("%.3f |", fRate);
                strLine.Append(strItem.m_pszData);
                uiAt += uiNum;
                if (uiAt >= MAX_SAMPLES)
                    uiAt -= MAX_SAMPLES;
                ++uiPrinted;
                uiPos += uiNum;
            }
            WriteLine(kFile, strLine);
        }
        kFile.Close();
    }
}
