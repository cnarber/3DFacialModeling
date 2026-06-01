#ifndef MESHPOINT_H
#define MESHPOINT_H

#include <QtGui>
#include <QtOpenGL/QGLWidget>
#include <QTextStream>
#include "GL/glu.h"
#include <math.h>
#include "delaunaygroup.h"

class MeshPoint
{
public:
    MeshPoint();
    MeshPoint(int i);

    int getID(){return id;}
    void setID(int i){id=i;}

    double getX(){return x;}
    double getY(){return y;}
    double getZ(){return z;}

    double getPos(int i);
    void setPosition(double x,double y,double z){this->x=x;this->y=y;this->z=z;}

    double getU(){return u;}
    double getV(){return v;}
    double getW(){return w;}
    void setNormal(double vx, double vy, double vz){u=vx;v=vy;w=vz;}
    void setNumTris(int nt){numTris=nt;}
    int getNumTris(){return numTris;}

    void copyTo(MeshPoint*mp){mp->setPosition(x,y,z);}

    double getCurvatureX(){return curvatureX;}
    double getCurvatureY(){return curvatureY;}

private:
    double x,y,z;
    double u,v,w;
    double curvatureX, curvatureY;
    int id;
    int numTris;
};

#endif // MESHPOINT_H
