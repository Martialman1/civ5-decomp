// c5d-cflags: -/EHsc -/GL
// Ice polygon fix-up: for every new corner finds the two edges that leave it and the new corners they lead to, collects
// the loops these make, and gives each edge along a loop that loop's number.

// src: GUESS (confidence: low)
struct PathRecord_0054b0f0;
// A corner that the fix-up adds.
// src: GUESS (confidence: low)
struct PathNode_0054b0f0
{
    int m_iIndex;                       // src: GUESS (confidence: low)
    int m_iVisited;                     // src: GUESS (confidence: low)
    PathRecord_0054b0f0* m_apkPaths[2]; // +0x08, src: GUESS (confidence: low)
    int m_aiEdges[2];                   // +0x10, src: GUESS (confidence: low)
    PathNode_0054b0f0* m_apkNext[2];    // +0x18, src: GUESS (confidence: low)
};
// One loop: its number, where it starts, its length, and the new corners on it.
// src: GUESS (confidence: low)
struct PathRecord_0054b0f0
{
    int m_iId;                       // src: GUESS (confidence: low)
    unsigned int m_uiCorner;         // src: GUESS (confidence: low)
    int m_iEdge;                     // src: GUESS (confidence: low)
    unsigned int m_uiLength;         // src: GUESS (confidence: low)
    unsigned int m_uiNodes;          // +0x10, src: GUESS (confidence: low)
    PathNode_0054b0f0** m_apkNodes;  // +0x14, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low) [0x0054b0f0]
bool FindPath_0054b0f0(PathNode_0054b0f0* pkNode, PathNode_0054b0f0* pkNext, PathRecord_0054b0f0* pkPath,
                       PathNode_0054b0f0** apkNodes);

// src: GUESS (confidence: low)
struct Corner_0054b250
{
    int m_ai00[2];         // src: GUESS (confidence: low)
    int* m_piEdges;        // +0x08, src: GUESS (confidence: low)
    unsigned int m_uiEdges;  // +0x0c, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Edge_0054b250
{
    unsigned int m_uiFrom;  // src: GUESS (confidence: low)
    unsigned int m_uiTo;    // src: GUESS (confidence: low)
    int m_iPath;            // src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct Mesh_0054b250
{
    // The other one of the first two edges at a corner.
    // src: GUESS (confidence: low)
    __forceinline int GetOther(unsigned int ui, int iEdge) const
    {
        const int* pi = m_akCorners[ui].m_piEdges;
        const int iNext = pi[0];
        return iNext != iEdge ? iNext : pi[1];
    }
    Corner_0054b250* m_akCorners;  // src: GUESS (confidence: low)
    int m_ai04[2];                 // src: GUESS (confidence: low)
    Edge_0054b250* m_akEdges;      // +0x0c, src: GUESS (confidence: low)
    int m_ai10[5];                 // src: GUESS (confidence: low)
    int m_iPaths;                  // +0x24, src: GUESS (confidence: low)
};
// src: GUESS (confidence: low)
struct FixupBuffers_0054b090
{
    // src: GUESS (confidence: low) [0x0054b090]
    void Allocate(unsigned int uiCount);

    PathRecord_0054b0f0* m_akPaths;   // src: GUESS (confidence: low)
    PathNode_0054b0f0* m_akNodes;     // src: GUESS (confidence: low)
    PathNode_0054b0f0** m_apkPlaces;  // src: GUESS (confidence: low)
    unsigned int m_uiPaths;           // +0x0c, src: GUESS (confidence: low)
    unsigned int m_uiNodes;           // +0x10, src: GUESS (confidence: low)
};

// The mesh, as it is handed over.
// src: GUESS (confidence: low)
struct MeshHandle_0054b250
{
    Mesh_0054b250* m_pkMesh;  // src: GUESS (confidence: low)
};

// src: GUESS (confidence: low) [0x0054b250]
void FindPaths_0054b250(unsigned int uiFirst, unsigned int uiCount, MeshHandle_0054b250 kHandle,
                        FixupBuffers_0054b090* pkBuffers)
{
    Mesh_0054b250* pkGiven = kHandle.m_pkMesh;
    pkBuffers->Allocate(uiCount);
    Mesh_0054b250* pkMesh = pkGiven;
    pkBuffers->m_uiPaths = 0;
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        pkBuffers->m_akNodes[i].m_iIndex = i;
        const unsigned int uiCorner = uiFirst + i;
        pkBuffers->m_akNodes[i].m_apkNext[0] = 0;
        pkBuffers->m_akNodes[i].m_apkNext[1] = 0;
        pkBuffers->m_akNodes[i].m_apkPaths[0] = 0;
        pkBuffers->m_akNodes[i].m_apkPaths[1] = 0;
        pkBuffers->m_akNodes[i].m_iVisited = 0;
        unsigned int uiEdges = 0;
        for (unsigned int j = 0; j < pkMesh->m_akCorners[uiCorner].m_uiEdges; ++j)
        {
            const int iEdge = pkMesh->m_akCorners[uiCorner].m_piEdges[j];
            if (pkMesh->m_akEdges[iEdge].m_uiFrom == uiCorner)
                pkBuffers->m_akNodes[i].m_aiEdges[uiEdges++] = iEdge;
        }
    }
    for (unsigned int i = 0; i < pkBuffers->m_uiNodes; ++i)
    {
        for (unsigned int j = 0; j < 2; ++j)
        {
            int iEdge = pkBuffers->m_akNodes[i].m_aiEdges[j];
            unsigned int uiTo = pkMesh->m_akEdges[iEdge].m_uiTo;
            while (uiTo < uiFirst)
            {
                iEdge = pkMesh->GetOther(uiTo, iEdge);
                uiTo = pkMesh->m_akEdges[iEdge].m_uiTo;
            }
            pkBuffers->m_akNodes[i].m_apkNext[j] = &pkBuffers->m_akNodes[uiTo - uiFirst];
        }
    }
    PathNode_0054b0f0** apkPlaces = pkBuffers->m_apkPlaces;
    for (unsigned int i = 0; i < pkBuffers->m_uiNodes; ++i)
    {
        PathNode_0054b0f0* pkNode = &pkBuffers->m_akNodes[i];
        for (unsigned int j = 0; j < 2; ++j)
        {
            if (pkNode->m_apkNext[j])
            {
                PathRecord_0054b0f0* pkPath = &pkBuffers->m_akPaths[pkBuffers->m_uiPaths++];
                pkPath->m_iEdge = pkNode->m_aiEdges[j];
                pkPath->m_uiCorner = uiFirst + i;
                const int iId = pkMesh->m_iPaths++;
                pkPath->m_iId = iId;
                pkPath->m_uiLength = 0;
                pkPath->m_uiNodes = 0;
                pkPath->m_apkNodes = apkPlaces;
                apkPlaces[0] = pkNode;
                FindPath_0054b0f0(pkNode, pkNode->m_apkNext[j], pkPath, apkPlaces + 1);
                apkPlaces += pkPath->m_uiNodes;
                pkNode->m_apkPaths[j] = pkPath;
                pkNode->m_apkNext[j] = 0;
            }
        }
    }
    for (unsigned int i = 0; i < pkBuffers->m_uiPaths; ++i)
    {
        PathRecord_0054b0f0* pkPath = &pkBuffers->m_akPaths[i];
        for (unsigned int j = 0; j < pkPath->m_uiNodes; ++j)
        {
            const PathNode_0054b0f0* pkNode = pkPath->m_apkNodes[j];
            int iEdge = pkNode->m_apkPaths[0] == pkPath ? pkNode->m_aiEdges[0] : pkNode->m_aiEdges[1];
            const unsigned int uiEnd = pkPath->m_apkNodes[(j + 1) % pkPath->m_uiNodes]->m_iIndex + uiFirst;
            Edge_0054b250* pkEdge = &pkMesh->m_akEdges[iEdge];
            unsigned int uiTo = pkEdge->m_uiTo;
            pkEdge->m_iPath = pkPath->m_iId;
            ++pkPath->m_uiLength;
            while (uiTo != uiEnd)
            {
                iEdge = pkMesh->GetOther(uiTo, iEdge);
                pkEdge = &pkMesh->m_akEdges[iEdge];
                uiTo = pkEdge->m_uiTo;
                pkEdge->m_iPath = pkPath->m_iId;
                ++pkPath->m_uiLength;
            }
        }
    }
}
