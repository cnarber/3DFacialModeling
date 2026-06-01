#ifndef _GLWIDGET_H
#define _GLWIDGET_H


#include <GL/glew.h>
#include <QtOpenGL/QGLWidget>
#include <QTextStream>
#include "GL/glu.h"
#include <opencv/cv.h>
#include <opencv/ml.h>
#include <opencv/highgui.h>
#include "glm.h"

class GLDisplayPanel : public QGLWidget {

    Q_OBJECT // must include this if you use Qt signals/slots

public:
    GLDisplayPanel(QWidget *parent = NULL);

    void setTexture(cv::Mat texture_cv);
    void setFaceInfo(int* Coords,int nC, int** FaceTri, int nT, double*devs,int*surrInds,int nSurround);
    void removeFaceInfo();
    void toggleBackGround(bool isOn,int bts);
    void refreshRender();
    void setImageSavePath(QString path);

public slots:
    void modXAng(double v);
    void modYAng(double v);
    void modXTrans(double v);
    void modYTrans(double v);
    void modZoom(double v);

    void saveImage();

signals:
    void yAngChange(double v);
    void xAngChange(double v);
    void zoomChange(double v);
    void messageOut(QString msg);
    void xTransChange(double v);
    void yTransChange(double v);

protected:
    void initializeTextureCoords();
    void initializeGL();
    void resizeGL(int w, int h);
    void paintGL();
    void mousePressEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void keyPressEvent(QKeyEvent *event);
    void wheelEvent(QWheelEvent * event);
    double rotateBy[2];
    double translateBy[2];
    GLdouble modelview[16];
    double**points;
    double* texCoords;
    int* coords;
    int BackTriStart;
    bool displayBackgroundTris;
    bool leftButtonHeld,midButtonHeld;
    int **tris;
    int * surroundInds;
    int numSurround;
    double* deviation;
    int nCoords;
    int nTris;
    int imgWidth;
    int imgHeight;
    int saveFlag;
    double zoomAmt;
    double compDepth;
    QString savePath;

    uchar* data;
    int pointCount, faceCount;
    int lx,ly;
    GLuint texture[1];
    GLuint FramebufferName;
    GLuint renderedTexture;
    GLuint depthrenderbuffer;

    GLint viewVec[4];
    GLdouble modelMat[16];
    GLdouble projMat[16];

    GLMmodel * glassesModel;
    GLuint modelDList;
    double scale;
};

#endif  /* _GLWIDGET_H */
