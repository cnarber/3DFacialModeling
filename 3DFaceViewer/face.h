#ifndef FACE_H
#define FACE_H

#include "face.h"
#include "facepoint.h"

class Face
{
public:
    Face();

    void calcCurvature();
    void loadFace(QString loadPath);
    void fullSmooth(double lambda=0.33, double mu=-0.34, int steps=60);

    void drawFace();
    void simplify();
    double getApproxDepth(double x, double y, double z, int numSamps);

    void toggleColored(bool b){useColored=b;}
    void toggleEdgeEnhanced(bool b){edgeEnhanced=b;}
    void toggleCurvXDisp(bool b){curvXDisp=b;}
    void toggleCurvYDisp(bool b){curvYDisp=b;}
    void toggleCurvMagDisp(bool b){curvMagDisp=b;}

    void tweakDepth(double v){depthShift=(zExtrema[1]-zExtrema[0])/100*v;}
    void align();
    void setAlignValueAt(int ind, double x, double y, double z);

private:
    int fpListContains(QList<FacePoint*> list, FacePoint*fp);
    int fpListContains(FacePoint*fp);
    void smoothAllPoints(double lambda);

    QList<FacePoint*> points;
    double alignPts[9]; //3 points (leye,reye,nose)
    double zExtrema[2];
    double depthShift;
    bool useColored;
    bool edgeEnhanced;
    bool curvXDisp;
    bool curvYDisp;
    bool curvMagDisp;
    double maxCurvatureX,maxCurvatureY;
};

#endif // FACE_H
