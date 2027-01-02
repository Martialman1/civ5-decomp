// c5d-cflags: -/EHsc
// c5d-review: erase is called through a map of plain numbers: the linker has merged it with that map's one, which is
// the one that the other files know.
// Deletes the session with this number and takes it out of the table.
#include <hash_map>

// src: GUESS (confidence: low)
struct Item_0043a3f0
{
    virtual ~Item_0043a3f0(); // src: GUESS (confidence: low)
};
// src: LIB
typedef stdext::hash_map<int, Item_0043a3f0*> HashMap_0043a3f0;
// src: LIB
typedef stdext::hash_map<unsigned int, int> HashMap_0043a430;

// src: GUESS (confidence: low)
class Host_0042d3d0
{
public:
    // src: GUESS (confidence: low) [0x0043a430]
    void CloseSession(int iId);

    HashMap_0043a3f0 m_kItems; // src: GUESS (confidence: low)
};

void Host_0042d3d0::CloseSession(int iId)
{
    HashMap_0043a3f0::iterator it = m_kItems.find(iId);
    if (it != m_kItems.end())
    {
        delete it->second;
        it->second = 0;
        ((HashMap_0043a430&)m_kItems).erase((HashMap_0043a430::iterator&)it);
    }
}
