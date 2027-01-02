// c5d-cflags: -/EHsc -/GL
// How much of a length an item's animation covers: its own length against that of the named part, at most 1.
// src: GUESS (confidence: low)
class Animation_00849420
{
public:
    // src: GUESS (confidence: low)
    virtual void Unused0(); virtual void Unused1(); virtual void Unused2(); virtual void Unused3();
    // src: GUESS (confidence: low)
    virtual void Unused4(); virtual void Unused5(); virtual void Unused6(); virtual void Unused7();
    // src: GUESS (confidence: low)
    virtual void Unused8(); virtual void Unused9(); virtual void Unused10(); virtual void Unused11();
    // src: GUESS (confidence: low)
    virtual float GetLength();  // +0x30
};
// src: GUESS (confidence: low)
struct Item_0056c820
{
    char m_ac00[0x16];  // src: GUESS (confidence: low)
    short m_sTrack;     // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Part_00849420
{
    int m_i00;         // src: GUESS (confidence: low)
    float m_fLength;   // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Owner_00855390
{
public:
    // src: GUESS (confidence: low) [0x00855390]
    int GetValue(unsigned short usKey);
};
// src: GUESS (confidence: low)
class Host_008e7ca0
{
public:
    // src: GUESS (confidence: low) [0x0084daa0]
    int GetItemVal(int iItem) const;
};
// src: GUESS (confidence: low)
class Model_0056c820
{
public:
    // src: GUESS (confidence: low) [0x0084d7c0]
    Item_0056c820* GetItem(int iItem);

    char m_ac00[0x50];                    // src: GUESS (confidence: low)
    Animation_00849420** m_ppAnimations;  // +0x50, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
inline const float& Min_00849420(const float& fFirst, const float& fSecond)
{
    return fFirst < fSecond ? fFirst : fSecond;
}
// src: GUESS (confidence: low) [0x00849420]
float GetPartOf_00849420(int, int, int, int, int, const float*, void* pvModel, int iItem, float fPart)
{
    Model_0056c820* pkModel = (Model_0056c820*)pvModel;
    const int iTrack = pkModel->GetItem(iItem)->m_sTrack;
    const Part_00849420* pkPart =
        (const Part_00849420*)((Owner_00855390*)((const Host_008e7ca0*)pkModel)->GetItemVal(iTrack))->GetValue((unsigned short)fPart);
    if (pkPart)
    {
        float fCovered = pkModel->m_ppAnimations[iTrack]->GetLength();
        float fWhole = 1.0f;
        fCovered /= pkPart->m_fLength;
        return Min_00849420(fWhole, fCovered);
    }
    return 0.0f;
}
