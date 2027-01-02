// c5d-cflags: -/EHsc -/arch:SSE2 +/arch:SSE
// Calls a visitor for each of the track masks of a Granny model. Newer files list the masks in one place; in older ones
// they are the numbers of the bones' extra data with a name that starts with "TrackMask".
// c5d-review: push_back is declared noalias, because the original keeps the end of the list in a register there.
#include <string.h>
#include <vector>

// src: GUESS (confidence: low)
struct granny_data_type_definition
{
    int Type;  // src: GUESS (confidence: low)
    const char* Name;  // src: GUESS (confidence: low)
    granny_data_type_definition* ReferenceType;  // src: GUESS (confidence: low)
    int m_aiRest0c[5];  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct granny_variant
{
    granny_data_type_definition* Type;  // src: GUESS (confidence: low)
    void* Object;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct granny_bone
{
    char m_ac00[0x90];  // src: GUESS (confidence: low)
    granny_variant ExtendedData;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct granny_skeleton
{
    const char* Name;  // src: GUESS (confidence: low)
    int BoneCount;  // src: GUESS (confidence: low)
    granny_bone* Bones;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct granny_model
{
    const char* Name;  // src: GUESS (confidence: low)
    granny_skeleton* Skeleton;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct granny_track_mask;
// src: GUESS (confidence: low)
extern "C"
{
// src: SDK [0x0091fe40]
bool GrannyFindMatchingMember(const granny_data_type_definition* SourceType, const void* SourceObject,
                              const char* DestMemberName, granny_variant* Result);
// src: SDK [0x0091f810]
granny_track_mask* GrannyNewTrackMask(float DefaultWeight, int BoneCount);
// src: SDK [0x00920050]
void GrannyExtractTrackMask(granny_track_mask* TrackMask, int BoneCount, const granny_skeleton* Skeleton,
                            const char* MaskName, float DefaultWeight, bool UseParentForDefault);
}
// src: GUESS (confidence: low) [0x00848dd0]
int CompareVersion_00848dd0(int iMajor, int iMinor, int iBuild, int iCustom);

// src: GUESS (confidence: low)
struct Elem_00849b80;
// Says whether a name is the same as the given one.
// src: GUESS (confidence: low)
struct SameName_00849bd0
{
    // src: GUESS (confidence: low)
    __forceinline explicit SameName_00849bd0(const char* sz) : m_sz(sz) {}
    const char* m_sz;  // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x00849710]
std::vector<Elem_00849b80*>::iterator FindName_00849bd0(std::vector<Elem_00849b80*>::iterator kFirst,
                                                        std::vector<Elem_00849b80*>::iterator kLast,
                                                            SameName_00849bd0 kPred);
// src: GUESS (confidence: low) [0x00849b80]
template <> __declspec(noalias) void std::vector<Elem_00849b80*>::push_back(Elem_00849b80* const&);

// src: GUESS (confidence: low)
class Visitor_00852be0
{
public:
    // src: GUESS (confidence: low)
    virtual void Visit(granny_model* pkModel, granny_track_mask* pkMask, const char* szName);
};

// src: GUESS (confidence: low) [0x00849bd0]
void VisitAll_00852be0(int iModel, Visitor_00852be0* pkVisitor)
{
    granny_model* pkModel = (granny_model*)iModel;
    if (!pkModel || !pkModel->Skeleton)
        return;
    if (CompareVersion_00848dd0(2, 8, 21, 0) >= 0)
    {
        for (int i = 0; i < pkModel->Skeleton->BoneCount; ++i)
        {
            const granny_variant& kData = pkModel->Skeleton->Bones[i].ExtendedData;
            if (!kData.Type || !kData.Object)
                continue;
            granny_variant kMasks;
            if (GrannyFindMatchingMember(kData.Type, kData.Object, "GrannyTrackMasks", &kMasks))
            {
                for (granny_data_type_definition* pkType = kMasks.Type->ReferenceType; pkType; ++pkType)
                {
                    if (pkType->Type == 0)
                        return;
                    granny_track_mask* pkMask = GrannyNewTrackMask(0.0f, pkModel->Skeleton->BoneCount);
                    GrannyExtractTrackMask(pkMask, pkModel->Skeleton->BoneCount, pkModel->Skeleton, pkType->Name,
                        0.0f, true);
                    pkVisitor->Visit(pkModel, pkMask, pkType->Name);
                }
                return;
            }
        }
        return;
    }
    std::vector<Elem_00849b80*> kNames;
    for (int i = 0; i < pkModel->Skeleton->BoneCount; ++i)
    {
        const granny_variant& kData = pkModel->Skeleton->Bones[i].ExtendedData;
        if (!kData.Type || !kData.Object)
            continue;
        for (int iMember = 0; kData.Type[iMember].Type != 0; ++iMember)
        {
            if (kData.Type[iMember].Type != 10 || strncmp(kData.Type[iMember].Name, "TrackMask", 9) != 0)
                continue;
            const char*& szName = (const char*&)kData.Type[iMember].Name;
            if (FindName_00849bd0(kNames.begin(), kNames.end(), SameName_00849bd0(szName)) == kNames.end())
                kNames.push_back((Elem_00849b80*&)szName);
        }
    }
    for (std::vector<Elem_00849b80*>::iterator it = kNames.begin(); it != kNames.end(); it = it + 1)
    {
        granny_track_mask* pkMask = GrannyNewTrackMask(0.0f, pkModel->Skeleton->BoneCount);
        GrannyExtractTrackMask(pkMask, pkModel->Skeleton->BoneCount, pkModel->Skeleton, (const char*)*it, 0.0f, true);
        pkVisitor->Visit(pkModel, pkMask, (const char*)*it + 9);
    }
}
