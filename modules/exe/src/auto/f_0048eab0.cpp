// c5d-cflags: -/EHsc
// Makes one of the machines that the owner hands out: no number yet, and an empty list of items.
#include <vector>

// src: GUESS (confidence: low)
struct Unk_0046f570;
// src: GUESS (confidence: low)
class Machines_00865d00;

// The list's Reserve, as the file with its body names it.
// src: GUESS (confidence: low)
template <typename T>
class Array_00464370
{
public:
    // src: GUESS (confidence: low) [0x0048f090]
    void Reserve(size_t uiCount);
};

// A vector that can also grow by a fixed step.
// src: GUESS (confidence: low)
class Items_0048eab0 : public std::vector<Unk_0046f570*>
{
public:
    explicit Items_0048eab0(int iReserve = 0, int iGrow = 0)
    {
        ((Array_00464370<Unk_0046f570*>*)this)->Reserve(iReserve);
        m_iGrow = iGrow;
    }

    int m_iGrow; // +0x10, src: GUESS (confidence: low)
};

// src: GUESS (confidence: low) [0x00a1bbf0]
class Object_0048eab0
{
public:
    // src: GUESS (confidence: low) [0x0048eab0]
    Object_0048eab0(Machines_00865d00* pkOwner);
    virtual ~Object_0048eab0(); // src: GUESS (confidence: low)

private:
    Machines_00865d00* m_pkOwner; // +0x04, src: GUESS (confidence: low)
    int m_i08;                    // src: GUESS (confidence: low)
    int m_iId;                    // +0x0c, src: GUESS (confidence: low)
    int m_i10;                    // src: GUESS (confidence: low)
    int m_i14;                    // src: GUESS (confidence: low)
    bool m_b18;                   // src: GUESS (confidence: low)
    Items_0048eab0 m_kItems;      // +0x1c, src: GUESS (confidence: low)
};

Object_0048eab0::Object_0048eab0(Machines_00865d00* pkOwner)
    : m_pkOwner(pkOwner), m_i08(0), m_iId(-1), m_i10(0), m_i14(0), m_b18(false)
{
}
