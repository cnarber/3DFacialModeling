#include "meshtri.h"

MeshTri::MeshTri()
{
    u=v=w=0;
    p1=p2=p3=0;
}

void MeshTri::recalcNorm(){
    if(p1==0 || p2==0 || p3==0){
        u=v=w=0;
    }
    double v1[]={0,0,0};
    v1[0]=(p1->getX()-p2->getX());
    v1[1]=(p1->getY()-p2->getY());
    v1[2]=(p1->getZ()-p2->getZ());
    double mag=sqrt(v1[0]*v1[0]+v1[1]*v1[1]+v1[2]*v1[2]);
    v1[0]/=mag;v1[1]/=mag;v1[2]/=mag;

    double v2[]={0,0,0};
    v2[0]=(p3->getX()-p2->getX());
    v2[1]=(p3->getY()-p2->getY());
    v2[2]=(p3->getZ()-p2->getZ());
    mag=sqrt(v2[0]*v2[0]+v2[1]*v2[1]+v2[2]*v2[2]);
    v2[0]/=mag;v2[1]/=mag;v2[2]/=mag;

    u=v1[1]*v2[2]-v1[2]*v2[1];
    v=v1[2]*v2[0]-v1[0]*v2[2];
    w=v1[0]*v2[1]-v1[1]*v2[0];
    mag = sqrt(u*u+v*v+w*w);
    u/=mag;  v/=mag;  w/=mag;

    if(w>0){
        u=-u;
        v=-v;
        w=-w;
    }
}
