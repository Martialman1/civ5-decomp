// c5d-cflags: -/EHsc -/GL
// Deletes the module's only manager object.
// src: GUESS (confidence: low)
class Manager_004e4390
{
public:
    // src: GUESS (confidence: low)
    virtual ~Manager_004e4390();
    // src: GUESS (confidence: low) [0x00b4a3c0]
    static Manager_004e4390* ms_pInstance;
};
// src: GUESS (confidence: low) [0x00842f90]
void DeleteManager_00842f90()
{
    if (Manager_004e4390::ms_pInstance != 0)
    {
        delete Manager_004e4390::ms_pInstance;
        Manager_004e4390::ms_pInstance = 0;
    }
}
