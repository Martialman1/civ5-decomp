// c5d-cflags: -/EHsc
// c5d-review: erase is called through a map of plain numbers: the linker has merged it with that map's one, which is
// the one that the other files know.
// Closes and deletes the client with this number and takes it out of the table.
#include <hash_map>

// src: GUESS (confidence: low)
struct Item_0043a3f0
{
    virtual ~Item_0043a3f0(); // src: GUESS (confidence: low)
    virtual void v01(); // src: GUESS (confidence: low)
    virtual void v02(); // src: GUESS (confidence: low)
    virtual void Close(); // +0x0c, src: GUESS (confidence: low)
};
// src: LIB
typedef stdext::hash_map<int, Item_0043a3f0*> HashMap_0043a3f0;
// src: LIB
typedef stdext::hash_map<unsigned int, int> HashMap_0043a4c0;

// src: GUESS (confidence: low)
class Manager_007d78f0
{
public:
    // src: GUESS (confidence: low) [0x0043a4c0]
    void RemoveClient(int iId);

    HashMap_0043a3f0 m_kFirst; // src: GUESS (confidence: low)
    HashMap_0043a3f0 m_kClients; // src: GUESS (confidence: low)
};

void Manager_007d78f0::RemoveClient(int iId)
{
    HashMap_0043a3f0::iterator it = m_kClients.find(iId);
    if (it != m_kClients.end())
    {
        Item_0043a3f0* const pkItem = it->second;
        if (pkItem)
        {
            pkItem->Close();
            delete pkItem;
        }
        ((HashMap_0043a4c0&)m_kClients).erase((HashMap_0043a4c0::iterator&)it);
    }
}
