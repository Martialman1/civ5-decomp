// c5d-cflags: -/EHsc -/GL
// Adds something to a list of things that have a number and a rank, and gives it a number if it has none.
// c5d-review: InsertOne_00464730 is the library's vector::_Insert_n, whose count (always 1) and register argument the
// linker changed, so it is declared here the way it is called. Its noalias keeps the list item in a register.

// Something with a number.
// src: GUESS (confidence: low)
class Numbered_0048ee50
{
public:
    virtual void v00();           // src: GUESS (confidence: low)
    virtual int GetId();          // src: GUESS (confidence: low)
    virtual void SetId(int iId);  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class RankedBase_0048ee50
{
public:
    virtual float GetRank();  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Ranked_0048ee50 : public RankedBase_0048ee50, public Numbered_0048ee50
{
};
// src: GUESS (confidence: low)
struct Items_0048ee50;
// Puts one pointer into a list that is full, or at a place before the end.
// src: LIB [0x00464730]
__declspec(noalias) void __stdcall InsertOne_00464730(Items_0048ee50* pkItems, Ranked_0048ee50** ppkWhere,
                                                      Ranked_0048ee50* const& pkItem);
// src: GUESS (confidence: low)
struct Items_0048ee50
{
    // src: LIB
    unsigned int capacity() const { return m_ppkFirst == 0 ? 0 : m_ppkEnd - m_ppkFirst; }
    // src: LIB
    unsigned int size() const { return m_ppkLast - m_ppkFirst; }
    // src: LIB
    __forceinline void push_back(Ranked_0048ee50* const& pkItem)
    {
        if (size() < capacity())
        {
            Ranked_0048ee50** ppkLast = m_ppkLast;
            *ppkLast = pkItem;
            m_ppkLast = ppkLast + 1;
        }
        else
            InsertOne_00464730(this, m_ppkLast, pkItem);
    }

    int m_i00;                     // src: LIB
    Ranked_0048ee50** m_ppkFirst;  // src: LIB
    Ranked_0048ee50** m_ppkLast;   // src: LIB
    Ranked_0048ee50** m_ppkEnd;    // src: LIB
};

// src: GUESS (confidence: low)
class RankedList_0048ee50
{
public:
    virtual void v00();  // src: GUESS (confidence: low)
    virtual void v01();  // src: GUESS (confidence: low)
    virtual void v02();  // src: GUESS (confidence: low)
    virtual void v03();  // src: GUESS (confidence: low)
    virtual void v04();  // src: GUESS (confidence: low)
    virtual void v05();  // src: GUESS (confidence: low)
    virtual void v06();  // src: GUESS (confidence: low)
    virtual void v07();  // src: GUESS (confidence: low)
    virtual void v08();  // src: GUESS (confidence: low)
    virtual void v09();  // src: GUESS (confidence: low)
    virtual void v10();  // src: GUESS (confidence: low)
    virtual void v11();  // src: GUESS (confidence: low)
    virtual void v12();  // src: GUESS (confidence: low)
    virtual void v13();  // src: GUESS (confidence: low)
    virtual void v14();  // src: GUESS (confidence: low)
    virtual void v15();  // src: GUESS (confidence: low)
    virtual void v16();  // src: GUESS (confidence: low)
    virtual Ranked_0048ee50* Find(int iId);  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low) [0x0048ee50]
    int Add(Ranked_0048ee50* pkItem);

private:
    int m_ai04[3];           // src: GUESS (confidence: low)
    int m_iLastId;           // src: GUESS (confidence: low)
    int m_ai14[2];           // src: GUESS (confidence: low)
    Items_0048ee50 m_kItems;  // src: GUESS (confidence: low)
};

int RankedList_0048ee50::Add(Ranked_0048ee50* pkItem)
{
    Ranked_0048ee50& kItem = *pkItem;
    if (kItem.GetId() <= 0)
    {
        do
        {
            ++m_iLastId;
        } while (m_iLastId == 0 || Find(m_iLastId));
        kItem.SetId(m_iLastId);
    }
    m_kItems.push_back(pkItem);
    return kItem.GetId();
}
