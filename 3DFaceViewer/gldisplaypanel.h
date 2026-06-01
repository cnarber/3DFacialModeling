#ifndef _GLWIDGET_H
#define _GLWIDGET_H

#include <QtGui>
#include <QtOpenGL/QGLWidget>
#include <QTextStream>
#include "GL/glu.h"
#include <math.h>
#include "delaunaygroup.h"
#include "face.h"
#include "mesh.h"

class GLDisplayPanel : public QGLWidget {

    Q_OBJECT // must include this if you use Qt signals/slots

public:
    GLDisplayPanel(QWidget *parent = NULL);
    void setFacePath(QString path);
    void changeFaceNumber(int num);
    void changeMFaceNumber(int num);
    void toggleShiftHold(bool b);
    void changeFaceInd(int v);
    int getFacePointInd(){return facePointInd;}
    double getFPointX(){return FacePoints[3*facePointInd];}
    double getFPointY(){return FacePoints[3*facePointInd+1];}
    double getFPointZ(){return FacePoints[3*facePointInd+2];}
    void setAutoUpdate(bool b){autoUpdate=b;}
    void reCalcVertNorms();

    double getApproxDepth(double x, double y, double z, int numSamps);
    bool isSurround(int pindex);
    void setVertexSelection(bool b);

    void setAlignValueAt(int ind, double x, double y, double z);
    void setSelAlign(int ind);

public slots:
    void smoothTriangles();
    void toggleLightMove(bool b);
    void resetLightPos();
    void changeDepthSmoothFactor(int);
    void modXAng(double v);
    void modYAng(double v);
    void modXTrans(double v);
    void modYTrans(double v);
    void modZoom(double v);
    void tweakDepth(double v);
    void updateSTASMPoints();
    void modFPointX(double v);
    void modFPointY(double v);
    void modFPointZ(double v);
    void updateSmoothShading(bool b);
    void updateShowNormals(bool b);
    void updateShowScanned(bool b);
    void updateShowMesh(bool b);
    void updateFPDeviation(double v);
    void smooth();
    void savePoints();
    void loadPoints();
    void changeUseColor(bool b);
    void changeEdgeEnhanced(bool b);
    void smoothScanned();
    void simplifyScanned();

    void changeCurvXUse(bool b);
    void changeCurvYUse(bool b);
    void changeCurvMagUse(bool b);
    void toggleAlignment(bool b);

    void rotateScan();

signals:
    void yAngChange(double v);
    void xAngChange(double v);
    void zoomChange(double v);
    void messageOut(QString msg);
    void xTransChange(double v);
    void yTransChange(double v);
    void modDepthColor(double v);
    void newXYZCoordsAt(int ind,double x,double y,double z);
    void newXYZAlignCoords(double x,double y,double z);
    void newXYZAlignCoordsAt(int ind,double x,double y,double z);
    void newXYZAlignCoordsAll(double x1,double y1,double z1,double x2,double y2,double z2,double x3,double y3,double z3);
    void updateFaceInd(int ind);

protected:
    void loadPoints(QString fullPath);
    void initializeGL();
    void loadFace();
    void loadMFace();
    void resizeGL(int w, int h);
    void paintGL();
    void mouseDoubleClickEvent(QMouseEvent* event);
    void mousePressEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);

    bool alignScan;

    void calcCurvature();
    void addConnP2Edge(int pInd,int adjInd, int dir);
    void addConnP2Face(int pInd,int faceInd);
    int getSharedFace(int currFace, int dir);
    double getCircumCircleRad(double x1, double y1,double x2, double y2,double x3, double y3);

    void wheelEvent(QWheelEvent * event);
    bool showMesh;
    double rotateBy[2];
    double translateBy[2];
    GLint viewVec[4];
    GLdouble modelMat[16];
    GLdouble projMat[16];
    int currentAlign;


    double**points;
    int**connPFaces;
    int**connFFaces;
    int**connPEdges;
    double ** pNormals;
    int **faces;
    int pointCount, faceCount;
    int lx,ly;
    double depthShift;
    bool holdingShift;
    bool disableRendering;
    bool updatedOnce;
    bool vertexSelection;
    bool autoUpdate;
    bool showLPoints;
    bool lightMoving;
    int surroundInds[1000];
    int numSurround;
    int depthSmoothFactor;
    double lightPosX,lightPosY,lightPosZ;
    bool curvXDisp,curvYDisp,curvMagDisp;

    double maxCurvature[2];

    double zExtrema[2];
    int facePointInd;
    bool UpdateFacePoint;
    bool ShowNormals,showScanned;
    int dx,dy;

    int faceNumber,mfaceNumber;
    int numSmoothPasses;
    QString facePath,dataForProjectsPath;

    double FacePoints[9000];
    double *curvatureX;
    double *curvatureY;
    double VertNorms[9000];
    double TriNorms[9000];
    int triCount[9000];
    int numFacePoints;
    int FaceTris[9000];
    double fpDevDir[9000];
    bool useColored,edgeEnhanced;
    int numEdges;
    int edgesAllocated;
    int numFaceTris;
    double devAmount;

    double xRatio,yRatio;

    double zoomAmt;
    bool leftButtonHeld,midButtonHeld,smoothShaded;


    Face *currFace;
    Mesh *currMesh;
};

#endif  /* _GLWIDGET_H */
