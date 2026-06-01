#ifndef MESHTRI_H
#define MESHTRI_H

#include "meshpoint.h"

class MeshTri
{
public:
    MeshTri();

    double getU(){return u;}
    double getV(){return v;}
    double getW(){return w;}

    void setP1(MeshPoint* p){p1=p;}
    void setP2(MeshPoint* p){p2=p;}
    void setP3(MeshPoint* p){p3=p;}

    MeshPoint* getP1(){return p1;}
    MeshPoint* getP2(){return p2;}
    MeshPoint* getP3(){return p3;}

    void recalcNorm();
private:
    MeshPoint* p1;
    MeshPoint* p2;
    MeshPoint* p3;

    double u,v,w;
};

#endif // MESHTRI_H
