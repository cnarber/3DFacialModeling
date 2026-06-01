#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QtGui>
#include <stdio.h>
#include "MatToQImage.h"
#include <png.h>
#include "gldisplaypanel.h"
#include "stasm.hpp"
#include "imfile.hpp"


namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
    
public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

public slots:
    void SetImage(QString val);
    void renderAllImages();

    void setExtrusion(double val);
    void setFaceBuffer(int val);
    void setSmoothingPasses(int val);

    void changeBackgroundDisplay(bool isOn);
    void changeDisplayBuffer(bool isOn);
    void changeDisplayMesh(bool isOn);

    void messageIn(QString msg);
    void changeWorkingDirectory();

    void setPointToDisplay(int v);
    void loadSpecificImage();

    void changeNoseThresh(int v);

protected:
    void resizeEvent(QResizeEvent * event);

private:

  //  cv::Mat rotateImage(const Mat input,double alpha, double beta, double gamma, double dx, double dy, double dz, double f);
    void subdivideTriangles();

    ////////////////////////////////////////
    //Variables
    Ui::MainWindow *ui;
    IplImage *mainImage;
    cv::Mat mainImg;
    QString imgDirectory;
    int startingBackgroundIndex;
    void constructAndDisplay3DFace();
    QString tempPGMFile;
    QString fullImagePath,dataForProjectsPath;

    //Tweak Variables
    int smoothingPasses;
    double extrusionAmount;
    int FaceBufferAmt;
    bool displayBackground;
    bool displayMesh;
    bool displayBuffer;

    double noseThresh;

    //Facial Structure Variables
    int * coords;
    int *surroundInds;
    double *deviation;
    int** FaceTri;
    int** FaceEdges;
    int coords2[200];
    int numCoords2;
    int pointToDisplay;

    QString imgDirPath;
    int numCoords;
    int numSurround;
    int numEdges;
    int edgesAllocated;
    int numTris;
};

#endif // MAINWINDOW_H
