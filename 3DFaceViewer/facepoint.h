#ifndef FACEPOINT_H
#define FACEPOINT_H

#include <QtGui>
#include <QtOpenGL/QGLWidget>
#include <QTextStream>
#include "GL/glu.h"
#include <math.h>
#include "delaunaygroup.h"

class FacePoint
{
public:
    FacePoint();
    FacePoint(int id);

    void recalcVertNorms();
    void compSmoothed(double lambda, double * nPoints);
    void recalcCurvature();
    double getCircumCircleRad(double x1, double y1,double x2, double y2,double x3, double y3);

    int getID(){return id;}
    void setID(int i){id=i;}
    int getTempID(){return tempID;}
    void setTempID(int i){tempID=i;}

    double getX(){return x;}
    double getY(){return y;}
    double getZ(){return z;}

    double getPos(int i);
    void setPosition(double x,double y,double z){this->x=x;this->y=y;this->z=z;}

    double getU(){return u;}
    double getV(){return v;}
    double getW(){return w;}

    FacePoint * getNorth(){return north;}
    FacePoint * getSouth(){return south;}
    FacePoint * getEast(){return east;}
    FacePoint * getWest(){return west;}

    double getCurvatureX(){return curvatureX;}
    double getCurvatureY(){return curvatureY;}


    void setNorth(FacePoint*n){north=n;}
    void setEast(FacePoint*e){east=e;}
    void setSouth(FacePoint*s){south=s;}
    void setWest(FacePoint*w){west=w;}

    void setSeen(bool s){seen=s;}
    bool getSeen(){return seen;}

private:
    double x,y,z;
    double u,v,w;
    double curvatureX, curvatureY;
    FacePoint * north;
    FacePoint * east;
    FacePoint * south;
    FacePoint * west;
    int id;
    int tempID;
    bool seen;
};

#endif // FACEPOINT_H
