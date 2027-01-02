// c5d-cflags: -/EHsc
// c5d-review: erase is called through a map of plain numbers: the linker has merged it with that map's one, which is
// the one that the other files know.
// Closes and deletes the server with this number and takes it out of the table.
#include <hash_map>

// src: GUESS (confidence: low)
struct Item_0043a3f0
{
    virtual ~Item_0043a3f0(); // src: GUESS (confidence: low)
    virtual void v01(); // src: GUESS (confidence: low)
    virtual void v02(); // src: GUESS (confidence: low)
    virtual void v03(); // src: GUESS (confidence: low)
    virtual void Close(); // +0x10, src: GUESS (confidence: low)
};
// src: LIB
typedef stdext::hash_map<int, Item_0043a3f0*> HashMap_0043a3f0;
// src: LIB
typedef stdext::hash_map<unsigned int, int> HashMap_0043a5a0;

// src: GUESS (confidence: low)
class Host_007d3e70
{
public:
    // src: GUESS (confidence: low) [0x0043a5a0]
    void Close(int iId);

    HashMap_0043a3f0 m_kFirst; // src: GUESS (confidence: low)
    HashMap_0043a3f0 m_kSecond; // src: GUESS (confidence: low)
    HashMap_0043a3f0 m_kServers; // src: GUESS (confidence: low)
};

void Host_007d3e70::Close(int iId)
{
    HashMap_0043a3f0::iterator it = m_kServers.find(iId);
    if (it != m_kServers.end())
    {
        Item_0043a3f0* const pkItem = it->second;
        if (pkItem)
        {
            pkItem->Close();
            delete pkItem;
        }
        ((HashMap_0043a5a0&)m_kServers).erase((HashMap_0043a5a0::iterator&)it);
    }
}
