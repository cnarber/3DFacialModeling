#ifndef MESH_H
#define MESH_H

#include "meshtri.h"

class Mesh
{
public:
    Mesh();

    void loadMesh(QString fullPath);
    void saveMesh(QString meshSPath,QString normDevSPath);
    void reCalcVertNorms();

    void drawMesh();
    void drawNormals();
    void drawSmoothMesh();

    void toggleColored(bool b){useColored=b;}
    void toggleFaceNormals(bool b){showFaceNormals=b;}
    void toggleMeshPoints(bool b){showLPoints=b;}
    void setDeviationAmount(double d){devAmount=d;}

    void updateDataForProjectsPath(QString path){dataForProjectsPath=path;}
private:
    QList<MeshPoint*>points;
    QList<MeshPoint*>surroundPts;
    QList<MeshTri*>tris;

    int numSmoothPasses;
    QString dataForProjectsPath;

    bool useColored;
    bool showFaceNormals;
    bool showLPoints;
    double devAmount;

    int selMPInd;
};

#endif // MESH_H
