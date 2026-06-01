#ifndef DELAUNAYGROUP_H
#define DELAUNAYGROUP_H

#include <math.h>

class DelaunayGroup
{
public:
    DelaunayGroup(double * pList,int nPList);
    DelaunayGroup(double * pList,int nPList, int sInd, int sz);
    ~DelaunayGroup();
    void setLocInPointList(int sInd, int sz);
    void setLowestAsBase();
    void setBaseInd(int ind);

    void findRCandidate(int pInd);
    void findLCandidate(int pInd);
    void mergeGroups(DelaunayGroup* grp1, DelaunayGroup* grp2 );
    void compInscribedCircle(int b1Ind, int b2Ind, int cInd, double * circX, double * circY, double * circRad);
    int getSize(){return size;}
private:
    int size;
    int startIndex;
    double * pointList;
    int sizeOfPointList;
    int * edgeList;
    int numEdges;

    int baseInd;
    int rCandidate;
    int lCandidate;
};

#endif // DELAUNAYGROUP_H
