// c5d-cflags: -/EHsc -/GL
// Gives both textures of a set their name, kinds and place, and sorts them into the resource owners.
// src: GUESS (confidence: low)
struct Unk_0046f570;
// src: GUESS (confidence: low)
class Named_0046f5e0
{
public:
    // src: GUESS (confidence: low) [0x0046f5e0]
    void SetName(const char* szName);
};
// src: GUESS (confidence: low)
class Unk_008229d0
{
public:
    // src: GUESS (confidence: low) [0x0046f620]
    void SetVal(int iValue);
};
// src: GUESS (confidence: low)
class Class_008229e0
{
public:
    // src: GUESS (confidence: low) [0x0046f630]
    void SetVal(int iValue);
};
// src: GUESS (confidence: low) [0x00464400]
void SortIn_00464400(Unk_0046f570* pkResource);
// src: GUESS (confidence: low)
class Textures_00628a20
{
public:
    // src: GUESS (confidence: low) [0x006211d0]
    void Register(const char* szName, unsigned int uiKinds, int iPriority);

    void* m_apkResources[2];  // src: GUESS (confidence: low)
};
void Textures_00628a20::Register(const char* szName, unsigned int uiKinds, int iPriority)
{
    const int iFirst = iPriority * 2;
    for (int i = 0; i < 2; ++i)
    {
        void* pkResource = m_apkResources[i];
        if (pkResource)
        {
            ((Named_0046f5e0*)pkResource)->SetName(szName);
            ((Unk_008229d0*)pkResource)->SetVal(uiKinds);
            ((Class_008229e0*)pkResource)->SetVal(iFirst + i);
            SortIn_00464400((Unk_0046f570*)pkResource);
        }
    }
}
