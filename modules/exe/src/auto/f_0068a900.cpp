// c5d-cflags: -/EHsc -/GL
// Shows the plots that a player may choose from: those around a place, the ones a city works, could work or could buy. While the
// whole map is shown the choice is only remembered.

// src: GUESS (confidence: low)
struct Coord_0068aeb0
{
    // src: GUESS (confidence: low)
    Coord_0068aeb0() : m_sX(0), m_sY(0) {}
    // src: GUESS (confidence: low)
    Coord_0068aeb0(int iX, int iY) : m_sX((short)iX), m_sY((short)iY) {}
    short m_sX;  // src: GUESS (confidence: low)
    short m_sY;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Placed_0068aeb0
{
    void* m_pvNode;  // src: GUESS (confidence: low)
    bool m_bNew;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Places_0068aeb0
{
public:
    // src: GUESS (confidence: low) [0x006899a0]
    Placed_0068aeb0 Insert(const Coord_0068aeb0& kPlace);
    // src: GUESS (confidence: low) [0x00668a90]
    void Clear();
    int m_ai00[3];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Change_0068aeb0
{
    Coord_0068aeb0 m_kPlace;  // src: GUESS (confidence: low)
    bool m_bShown;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Callback_0068aeb0
{
    void (*m_pfnCall)(const Change_0068aeb0& kChange, void* pvUser);  // src: GUESS (confidence: low)
    void* m_pvUser;  // src: GUESS (confidence: low)
    char m_ac008[0x5f8];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x01893980]
extern int g_iFirstSlot_0079e860;
// src: GUESS (confidence: low) [0x01893c48]
extern Callback_0068aeb0 g_akCallbacks_01893c48[];
// src: GUESS (confidence: low)
class ICvPlot1_006c8230
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall V00();
    virtual void __stdcall Release();  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    virtual void __stdcall V02();
    // src: GUESS (confidence: low)
    virtual void __stdcall V03();
    // src: GUESS (confidence: low)
    virtual void __stdcall V04();
    // src: GUESS (confidence: low)
    virtual void __stdcall V05();
    // src: GUESS (confidence: low)
    virtual void __stdcall V06();
    // src: GUESS (confidence: low)
    virtual void __stdcall V07();
    // src: GUESS (confidence: low)
    virtual void __stdcall V08();
    // src: GUESS (confidence: low)
    virtual void __stdcall V09();
    // src: GUESS (confidence: low)
    virtual void __stdcall V10();
    // src: GUESS (confidence: low)
    virtual void __stdcall V11();
    // src: GUESS (confidence: low)
    virtual void __stdcall V12();
    // src: GUESS (confidence: low)
    virtual void __stdcall V13();
    // src: GUESS (confidence: low)
    virtual void __stdcall V14();
    virtual void __stdcall GetPosition(int& iX, int& iY);  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    virtual void __stdcall V16();
    // src: GUESS (confidence: low)
    virtual void __stdcall V17();
    // src: GUESS (confidence: low)
    virtual void __stdcall V18();
    // src: GUESS (confidence: low)
    virtual void __stdcall V19();
    // src: GUESS (confidence: low)
    virtual void __stdcall V20();
    // src: GUESS (confidence: low)
    virtual void __stdcall V21();
    // src: GUESS (confidence: low)
    virtual void __stdcall V22();
    // src: GUESS (confidence: low)
    virtual void __stdcall V23();
    // src: GUESS (confidence: low)
    virtual void __stdcall V24();
    // src: GUESS (confidence: low)
    virtual void __stdcall V25();
    // src: GUESS (confidence: low)
    virtual void __stdcall V26();
    // src: GUESS (confidence: low)
    virtual void __stdcall V27();
    // src: GUESS (confidence: low)
    virtual void __stdcall V28();
    // src: GUESS (confidence: low)
    virtual void __stdcall V29();
    // src: GUESS (confidence: low)
    virtual void __stdcall V30();
    // src: GUESS (confidence: low)
    virtual void __stdcall V31();
    // src: GUESS (confidence: low)
    virtual void __stdcall V32();
    // src: GUESS (confidence: low)
    virtual void __stdcall V33();
    // src: GUESS (confidence: low)
    virtual void __stdcall V34();
    // src: GUESS (confidence: low)
    virtual void __stdcall V35();
    // src: GUESS (confidence: low)
    virtual void __stdcall V36();
    // src: GUESS (confidence: low)
    virtual void __stdcall V37();
    virtual class City_0068a900* __stdcall GetPlotCity();  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class City_0068a900
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall V00();
    virtual void __stdcall Release();  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    virtual void __stdcall V02();
    // src: GUESS (confidence: low)
    virtual void __stdcall V03();
    // src: GUESS (confidence: low)
    virtual void __stdcall V04();
    // src: GUESS (confidence: low)
    virtual void __stdcall V05();
    // src: GUESS (confidence: low)
    virtual void __stdcall V06();
    // src: GUESS (confidence: low)
    virtual void __stdcall V07();
    // src: GUESS (confidence: low)
    virtual void __stdcall V08();
    virtual bool __stdcall CanBuyPlot(int iX, int iY, bool bIgnoreCost);  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    virtual void __stdcall V10();
    // src: GUESS (confidence: low)
    virtual void __stdcall V11();
    // src: GUESS (confidence: low)
    virtual void __stdcall V12();
    // src: GUESS (confidence: low)
    virtual void __stdcall V13();
    // src: GUESS (confidence: low)
    virtual void __stdcall V14();
    // src: GUESS (confidence: low)
    virtual void __stdcall V15();
    // src: GUESS (confidence: low)
    virtual void __stdcall V16();
    // src: GUESS (confidence: low)
    virtual void __stdcall V17();
    // src: GUESS (confidence: low)
    virtual void __stdcall V18();
    // src: GUESS (confidence: low)
    virtual void __stdcall V19();
    // src: GUESS (confidence: low)
    virtual void __stdcall V20();
    // src: GUESS (confidence: low)
    virtual void __stdcall V21();
    virtual bool __stdcall IsWorkingPlot(ICvPlot1_006c8230* pkPlot);  // src: GUESS (confidence: low)
    virtual bool __stdcall CanWork(ICvPlot1_006c8230* pkPlot);  // src: GUESS (confidence: low)
    virtual ICvPlot1_006c8230* __stdcall GetCityIndexPlot(int iIndex);  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Map_0068a900
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall V00();
    virtual void __stdcall Release();  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    virtual void __stdcall V02();
    // src: GUESS (confidence: low)
    virtual void __stdcall V03();
    // src: GUESS (confidence: low)
    virtual void __stdcall V04();
    // src: GUESS (confidence: low)
    virtual void __stdcall V05();
    // src: GUESS (confidence: low)
    virtual void __stdcall V06();
    // src: GUESS (confidence: low)
    virtual void __stdcall V07();
    // src: GUESS (confidence: low)
    virtual void __stdcall V08();
    // src: GUESS (confidence: low)
    virtual void __stdcall V09();
    virtual int __stdcall GetGridWidth();  // src: GUESS (confidence: low)
    virtual int __stdcall GetGridHeight();  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    virtual void __stdcall V12();
    // src: GUESS (confidence: low)
    virtual void __stdcall V13();
    // src: GUESS (confidence: low)
    virtual void __stdcall V14();
    virtual ICvPlot1_006c8230* __stdcall GetPlot(int iX, int iY);  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class Game_0068a900
{
public:
    // src: GUESS (confidence: low)
    virtual void __stdcall V00();
    virtual void __stdcall Release();  // src: GUESS (confidence: low)
    // src: GUESS (confidence: low)
    virtual void __stdcall V02();
    // src: GUESS (confidence: low)
    virtual void __stdcall V03();
    // src: GUESS (confidence: low)
    virtual void __stdcall V04();
    // src: GUESS (confidence: low)
    virtual void __stdcall V05();
    // src: GUESS (confidence: low)
    virtual void __stdcall V06();
    // src: GUESS (confidence: low)
    virtual void __stdcall V07();
    // src: GUESS (confidence: low)
    virtual void __stdcall V08();
    // src: GUESS (confidence: low)
    virtual void __stdcall V09();
    // src: GUESS (confidence: low)
    virtual void __stdcall V10();
    // src: GUESS (confidence: low)
    virtual void __stdcall V11();
    // src: GUESS (confidence: low)
    virtual void __stdcall V12();
    // src: GUESS (confidence: low)
    virtual void __stdcall V13();
    // src: GUESS (confidence: low)
    virtual void __stdcall V14();
    // src: GUESS (confidence: low)
    virtual void __stdcall V15();
    // src: GUESS (confidence: low)
    virtual void __stdcall V16();
    // src: GUESS (confidence: low)
    virtual void __stdcall V17();
    // src: GUESS (confidence: low)
    virtual void __stdcall V18();
    // src: GUESS (confidence: low)
    virtual void __stdcall V19();
    // src: GUESS (confidence: low)
    virtual void __stdcall V20();
    // src: GUESS (confidence: low)
    virtual void __stdcall V21();
    // src: GUESS (confidence: low)
    virtual void __stdcall V22();
    // src: GUESS (confidence: low)
    virtual void __stdcall V23();
    // src: GUESS (confidence: low)
    virtual void __stdcall V24();
    // src: GUESS (confidence: low)
    virtual void __stdcall V25();
    // src: GUESS (confidence: low)
    virtual void __stdcall V26();
    // src: GUESS (confidence: low)
    virtual void __stdcall V27();
    // src: GUESS (confidence: low)
    virtual void __stdcall V28();
    // src: GUESS (confidence: low)
    virtual void __stdcall V29();
    // src: GUESS (confidence: low)
    virtual void __stdcall V30();
    // src: GUESS (confidence: low)
    virtual void __stdcall V31();
    // src: GUESS (confidence: low)
    virtual void __stdcall V32();
    // src: GUESS (confidence: low)
    virtual void __stdcall V33();
    // src: GUESS (confidence: low)
    virtual void __stdcall V34();
    // src: GUESS (confidence: low)
    virtual void __stdcall V35();
    // src: GUESS (confidence: low)
    virtual void __stdcall V36();
    // src: GUESS (confidence: low)
    virtual void __stdcall V37();
    // src: GUESS (confidence: low)
    virtual void __stdcall V38();
    // src: GUESS (confidence: low)
    virtual void __stdcall V39();
    // src: GUESS (confidence: low)
    virtual void __stdcall V40();
    // src: GUESS (confidence: low)
    virtual void __stdcall V41();
    // src: GUESS (confidence: low)
    virtual void __stdcall V42();
    // src: GUESS (confidence: low)
    virtual void __stdcall V43();
    // src: GUESS (confidence: low)
    virtual void __stdcall V44();
    // src: GUESS (confidence: low)
    virtual void __stdcall V45();
    // src: GUESS (confidence: low)
    virtual void __stdcall V46();
    // src: GUESS (confidence: low)
    virtual void __stdcall V47();
    // src: GUESS (confidence: low)
    virtual void __stdcall V48();
    // src: GUESS (confidence: low)
    virtual void __stdcall V49();
    // src: GUESS (confidence: low)
    virtual void __stdcall V50();
    // src: GUESS (confidence: low)
    virtual void __stdcall V51();
    // src: GUESS (confidence: low)
    virtual void __stdcall V52();
    // src: GUESS (confidence: low)
    virtual void __stdcall V53();
    // src: GUESS (confidence: low)
    virtual void __stdcall V54();
    // src: GUESS (confidence: low)
    virtual void __stdcall V55();
    // src: GUESS (confidence: low)
    virtual void __stdcall V56();
    // src: GUESS (confidence: low)
    virtual void __stdcall V57();
    // src: GUESS (confidence: low)
    virtual void __stdcall V58();
    // src: GUESS (confidence: low)
    virtual void __stdcall V59();
    // src: GUESS (confidence: low)
    virtual void __stdcall V60();
    // src: GUESS (confidence: low)
    virtual void __stdcall V61();
    // src: GUESS (confidence: low)
    virtual void __stdcall V62();
    // src: GUESS (confidence: low)
    virtual void __stdcall V63();
    // src: GUESS (confidence: low)
    virtual void __stdcall V64();
    // src: GUESS (confidence: low)
    virtual void __stdcall V65();
    // src: GUESS (confidence: low)
    virtual void __stdcall V66();
    // src: GUESS (confidence: low)
    virtual void __stdcall V67();
    // src: GUESS (confidence: low)
    virtual void __stdcall V68();
    // src: GUESS (confidence: low)
    virtual void __stdcall V69();
    // src: GUESS (confidence: low)
    virtual void __stdcall V70();
    // src: GUESS (confidence: low)
    virtual void __stdcall V71();
    // src: GUESS (confidence: low)
    virtual void __stdcall V72();
    // src: GUESS (confidence: low)
    virtual void __stdcall V73();
    // src: GUESS (confidence: low)
    virtual void __stdcall V74();
    // src: GUESS (confidence: low)
    virtual void __stdcall V75();
    // src: GUESS (confidence: low)
    virtual void __stdcall V76();
    // src: GUESS (confidence: low)
    virtual void __stdcall V77();
    // src: GUESS (confidence: low)
    virtual void __stdcall V78();
    // src: GUESS (confidence: low)
    virtual void __stdcall V79();
    // src: GUESS (confidence: low)
    virtual void __stdcall V80();
    // src: GUESS (confidence: low)
    virtual void __stdcall V81();
    // src: GUESS (confidence: low)
    virtual void __stdcall V82();
    // src: GUESS (confidence: low)
    virtual void __stdcall V83();
    // src: GUESS (confidence: low)
    virtual void __stdcall V84();
    // src: GUESS (confidence: low)
    virtual void __stdcall V85();
    // src: GUESS (confidence: low)
    virtual void __stdcall V86();
    // src: GUESS (confidence: low)
    virtual void __stdcall V87();
    // src: GUESS (confidence: low)
    virtual void __stdcall V88();
    virtual int __stdcall GetNumCityPlots();  // src: GUESS (confidence: low)
};
// What the functions below return.
// src: GUESS (confidence: low)
template <class T> struct Created_0068a900
{
    // src: GUESS (confidence: low)
    Created_0068a900(const Created_0068a900& kOther);
    // src: GUESS (confidence: low)
    __forceinline ~Created_0068a900()
    {
        if (m_pk != 0)
            m_pk->Release();
    }
    // src: GUESS (confidence: low)
    __forceinline T* Detach()
    {
        T* pk = m_pk;
        m_pk = 0;
        return pk;
    }
    // src: GUESS (confidence: low)
    __forceinline T* operator->() const { return m_pk; }
    T* m_pk;  // src: GUESS (confidence: low)
};
// Holds an object for as long as it is in use.
// src: GUESS (confidence: low)
template <class T> class Ref_0068a900
{
public:
    // src: GUESS (confidence: low)
    __forceinline explicit Ref_0068a900(T* pk) : m_pk(pk) {}
    // src: GUESS (confidence: low)
    __forceinline ~Ref_0068a900()
    {
        if (m_pk)
            m_pk->Release();
    }
    // src: GUESS (confidence: low)
    __forceinline T* operator->() const { return m_pk; }
    // src: GUESS (confidence: low)
    __forceinline T* Get() const { return m_pk; }
    T* m_pk;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x006c7f60]
Created_0068a900<Map_0068a900> CreateMap_0068a900();
// src: GUESS (confidence: low) [0x006c7ea0]
Created_0068a900<Game_0068a900> CreateGame_0068a900();
// src: GUESS (confidence: low) [0x006c8230]
Created_0068a900<ICvPlot1_006c8230> GetCityPlotAtIndex_0068a900(int iX, int iY, int iIndex);
// Number of plots within so many steps of a place.
// src: GUESS (confidence: low) [0x00b2208c]
extern const int g_aiRingPlots_00b2208c[];
// src: GUESS (confidence: low)
enum Choice_0068a900
{
    CHOICE_LOCK_0068a900 = 0,  // src: GUESS (confidence: low)
    CHOICE_UNLOCK_0068a900 = 1,  // src: GUESS (confidence: low)
    CHOICE_NONE_0068a900 = 4,  // src: GUESS (confidence: low)
    CHOICE_CAN_WORK_0068a900 = 5,  // src: GUESS (confidence: low)
    CHOICE_WORKED_0068a900 = 6,  // src: GUESS (confidence: low)
    CHOICE_CAN_BUY_0068a900 = 7,  // src: GUESS (confidence: low)
    CHOICE_AROUND_0068a900 = 8  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Message_0068a900
{
    short m_sX;  // src: GUESS (confidence: low)
    short m_sY;  // src: GUESS (confidence: low)
    int m_iSteps;  // src: GUESS (confidence: low)
    int m_eChoice;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
class PlotSet_00689d40
{
public:
    // src: GUESS (confidence: low) [0x00689d40]
    void PostPlots(bool bFlag);
};
// src: GUESS (confidence: low)
class Selector_00689f00
{
public:
    // src: GUESS (confidence: low) [0x00689f00]
    void SetMode(int iMode);
};
// src: GUESS (confidence: low)
class Chooser_0068a900
{
public:
    // src: GUESS (confidence: low) [0x0068a900]
    void OnChoice(const Message_0068a900& kMessage);

private:
    // src: GUESS (confidence: low)
    __forceinline void Post(bool bShown) { ((PlotSet_00689d40*)this)->PostPlots(bShown); }
    // src: GUESS (confidence: low)
    __forceinline void Hide()
    {
        if (!m_bLocked)
            Post(false);
    }
    // src: GUESS (confidence: low)
    __forceinline void SetMode(int iMode)
    {
        if (m_bLocked)
        {
            m_iPendingMode = iMode;
            return;
        }
        switch (iMode)
        {
        case 0:
            m_pkCurrent = &m_kShown;
            m_iMode = 0;
            break;
        case 1:
            m_pkCurrent = &m_kPlaces;
            m_iMode = 1;
            break;
        case 2:
            m_pkCurrent = &m_kChoice;
            m_iMode = 2;
            break;
        }
        Post(true);
    }

    // src: GUESS (confidence: low)
    __forceinline void Add(const Coord_0068aeb0& kPlace) { m_kChoice.Insert(kPlace); }
    // src: GUESS (confidence: low)
    __forceinline void Add(int iX, int iY) { m_kChoice.Insert(Coord_0068aeb0(iX, iY)); }

    Places_0068aeb0 m_kPlaces;  // src: GUESS (confidence: low)
    Places_0068aeb0 m_kChoice;  // src: GUESS (confidence: low)
    Places_0068aeb0 m_kShown;  // src: GUESS (confidence: low)
    Places_0068aeb0* m_pkCurrent;  // src: GUESS (confidence: low)
    int m_iMode;  // src: GUESS (confidence: low)
    int m_iPendingMode;  // src: GUESS (confidence: low)
    char m_ac30[0x40];  // src: GUESS (confidence: low)
    bool m_bLocked;  // src: GUESS (confidence: low)
};

void Chooser_0068a900::OnChoice(const Message_0068a900& kMessage)
{
    switch (kMessage.m_eChoice)
    {
    case CHOICE_AROUND_0068a900:
    {
        Hide();
        m_kChoice.Clear();
        if (kMessage.m_iSteps > 0)
        {
            Add((const Coord_0068aeb0&)kMessage);
            for (int i = 0; i < g_aiRingPlots_00b2208c[kMessage.m_iSteps]; ++i)
            {
                Ref_0068a900<ICvPlot1_006c8230> pkPlot(GetCityPlotAtIndex_0068a900(kMessage.m_sX, kMessage.m_sY,
                        i).Detach());
                if (pkPlot.Get())
                {
                    int iX;
                    int iY;
                    pkPlot->GetPosition(iX, iY);
                    Add(iX, iY);
                }
            }
        }
        SetMode(2);
        break;
    }
    case CHOICE_WORKED_0068a900:
    case CHOICE_CAN_WORK_0068a900:
    {
        int iX;
        int iY;
        Hide();
        m_kChoice.Clear();
        Ref_0068a900<Map_0068a900> pkMap(CreateMap_0068a900().Detach());
        Ref_0068a900<ICvPlot1_006c8230> pkCenter(pkMap->GetPlot(kMessage.m_sX, kMessage.m_sY));
        if (!pkCenter.Get())
            return;
        Ref_0068a900<City_0068a900> pkCity(pkCenter->GetPlotCity());
        if (!pkCity.Get())
            return;
        const int iPlots = CreateGame_0068a900()->GetNumCityPlots();
        for (int i = 0; i < iPlots; ++i)
        {
            Ref_0068a900<ICvPlot1_006c8230> pkPlot(pkCity->GetCityIndexPlot(i));
            if (pkPlot.Get())
            {
                if ((kMessage.m_eChoice == CHOICE_WORKED_0068a900 && pkCity->IsWorkingPlot(pkPlot.Get()))
                    || (kMessage.m_eChoice == CHOICE_CAN_WORK_0068a900 && pkCity->CanWork(pkPlot.Get())))
                {
                    pkPlot->GetPosition(iX, iY);
                    Add(iX, iY);
                }
            }
        }
        SetMode(2);
        break;
    }
    case CHOICE_CAN_BUY_0068a900:
    {
        Hide();
        m_kChoice.Clear();
        Ref_0068a900<Map_0068a900> pkMap(CreateMap_0068a900().Detach());
        Ref_0068a900<ICvPlot1_006c8230> pkCenter(pkMap->GetPlot(kMessage.m_sX, kMessage.m_sY));
        if (!pkCenter.Get())
            return;
        Ref_0068a900<City_0068a900> pkCity(pkCenter->GetPlotCity());
        if (!pkCity.Get())
            return;
        int iPlots = CreateGame_0068a900()->GetNumCityPlots();
        for (int i = 0; i < iPlots; ++i)
        {
            Ref_0068a900<ICvPlot1_006c8230> pkPlot(pkCity->GetCityIndexPlot(i));
            if (pkPlot.Get())
            {
                int iX;
                int iY;
                pkPlot->GetPosition(iX, iY);
                if (pkCity->CanBuyPlot(iX, iY, true))
                    Add(iX, iY);
            }
        }
        SetMode(2);
        break;
    }
    case CHOICE_NONE_0068a900:
        Hide();
        SetMode(1);
        break;
    case CHOICE_LOCK_0068a900:
        m_iPendingMode = m_iMode;
        SetMode(0);
        m_bLocked = true;
        break;
    case CHOICE_UNLOCK_0068a900:
    {
        Ref_0068a900<Map_0068a900> pkMap(CreateMap_0068a900().Detach());
        const int iHeight = pkMap->GetGridHeight();
        const int iWidth = pkMap->GetGridWidth();
        Change_0068aeb0 kChange;
        for (int iY = 0; iY < iHeight; ++iY)
        {
            for (int iX = 0; iX < iWidth; ++iX)
            {
                kChange.m_kPlace.m_sX = (short)iX;
                kChange.m_kPlace.m_sY = (short)iY;
                kChange.m_bShown = false;
                const Callback_0068aeb0& kCallback = g_akCallbacks_01893c48[g_iFirstSlot_0079e860];
                kCallback.m_pfnCall(kChange, kCallback.m_pvUser);
            }
        }
        m_bLocked = false;
        ((Selector_00689f00*)this)->SetMode(m_iPendingMode);
        break;
    }
    }
}
