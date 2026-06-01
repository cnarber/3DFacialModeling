#include "delaunaygroup.h"

DelaunayGroup::DelaunayGroup(double * pList,int nPList){
    size=2;
    startIndex=0;
    pointList=pList;
    sizeOfPointList=nPList;
    edgeList=new int[2];
    edgeList[0]=0; edgeList[1]=1;
    numEdges=1;
}

DelaunayGroup::DelaunayGroup(double * pList,int nPList, int sInd, int sz){
    size=sz;
    startIndex=sInd;
    pointList=pList;
    sizeOfPointList=nPList;
    edgeList=new int[2*size]; //initially start with edges tracking over all points,closing loop
    for(int i=0; i<size; i++){
        edgeList[2*i]=sInd+i; edgeList[2*i+1]=sInd+i+1;
    }
    edgeList[2*(size-1)]=sInd+size-1; edgeList[2*(size-1)+1]=sInd;
    numEdges=1;
}
DelaunayGroup::~DelaunayGroup(){
    delete [] edgeList;
}

void DelaunayGroup::setLocInPointList(int sInd, int sz){
    size=sz;
    startIndex=sInd;
    delete [] edgeList;
    edgeList=new int[2];
    edgeList[0]=sInd; edgeList[1]=sInd+1;
    numEdges=1;
}

void DelaunayGroup::setLowestAsBase(){
    baseInd=startIndex;
    double baseY = pointList[3*baseInd+1]; //+1 is y value
    for(int i=startIndex+1; i<startIndex+size; i++){
        if(pointList[3*baseInd+1]<baseY){
            baseInd=i;
            baseY=pointList[3*baseInd+1];
        }
    }
    //baseInd Is Set
}

void DelaunayGroup::findLCandidate(int pInd){
    //Have all edges from pInd
    double baseVec[2];
    lCandidate=-1;
    baseVec[0] = pointList[3*baseInd]-pointList[3*pInd];
    baseVec[1] = pointList[3*baseInd+1]-pointList[3*pInd+1];
    double mag = sqrt(baseVec[0]*baseVec[0]+baseVec[1]*baseVec[1]);
    baseVec[0]/=mag; baseVec[1]/=mag;

    int connectedEdges[250];
    double angles[250];
    int nConnected=0;
    for(int i=0; i<numEdges; i++){
        if(edgeList[2*i]==baseInd){
            double candVec[2];
            candVec[0] = pointList[3*baseInd]-pointList[3*edgeList[2*i+1]];
            candVec[1] = pointList[3*baseInd+1]-pointList[3*edgeList[2*i+1]+1];
            mag = sqrt(candVec[0]*candVec[0]+candVec[1]*candVec[1]);
            candVec[0]/=mag; candVec[1]/=mag;
            double angle = acos(candVec[0]*baseVec[0]+ candVec[1]*baseVec[1]);

            double crossZ = candVec[1]*baseVec[0]-candVec[0]*baseVec[1];
            if(crossZ>0){
                angles[nConnected]=angle;
                connectedEdges[nConnected++]=i;
            }
        }
        if(edgeList[2*i+1]==baseInd){ //reorder edge so baseInd is first in edge order
            edgeList[2*i+1] = edgeList[2*i];
            edgeList[2*i]=baseInd;

            double candVec[2];
            candVec[0] = pointList[3*baseInd]-pointList[3*edgeList[2*i+1]];
            candVec[1] = pointList[3*baseInd+1]-pointList[3*edgeList[2*i+1]+1];
            mag = sqrt(candVec[0]*candVec[0]+candVec[1]*candVec[1]);
            candVec[0]/=mag; candVec[1]/=mag;
            double angle = acos(candVec[0]*baseVec[0]+ candVec[1]*baseVec[1]);

            double crossZ = candVec[1]*baseVec[0]-candVec[0]*baseVec[1];
            if(crossZ>0){
                angles[nConnected]=angle;
                connectedEdges[nConnected++]=i;
            }
        }
    }

    //Sort connected edges by angles, only angles <180 were added
    for(int i=1; i<nConnected; i++){
        for(int j=0; j<i; j++)
            if(angles[i]<angles[j]){
                int tempEdge=connectedEdges[i];
                double tempAng=angles[i];
                connectedEdges[i]=connectedEdges[j];    connectedEdges[j]=tempEdge;
                angles[i]=angles[j];                    angles[j]=tempAng;
            }
    }

    for(int i=0; i<nConnected; i++){
        int cInd = edgeList[2*connectedEdges[i]+1];
        int bInd = edgeList[2*connectedEdges[i]];


        double circX,circY,radius;

        compInscribedCircle(pInd,bInd,cInd,&circX,&circY,&radius);

        bool pointInside=false;

        for(int j=i+1; j<nConnected; j++){
            bInd = edgeList[2*connectedEdges[j]+1];
            double dToNPoint = sqrt((pointList[3*bInd]-circX)*(pointList[3*bInd]-circX) + (pointList[3*bInd+1]-circY)*(pointList[3*bInd+1]-circY));

            if(dToNPoint<radius){ //within circle must remove edge
                pointInside=true;
                j=nConnected;
            }
        }

        if(pointInside){
            edgeList[2*connectedEdges[i]]=-1;
            edgeList[2*connectedEdges[i]+1]=-1; //removed edge, clean up data structure later
            //candidate not found
        } else {
            lCandidate = cInd;
            i=nConnected;
        }
    }
    //clean up any edges that were removed
    while(numEdges>0 && edgeList[2*(numEdges-1)]==-1) numEdges--; //remove -1 edges at end of list

    for(int i=0; i<numEdges; i++){
        if(edgeList[2*i]==-1){
            edgeList[2*i]=edgeList[2*(numEdges-1)];
            edgeList[2*i+1]=edgeList[2*(numEdges-1)+1];

            while(numEdges>0 && edgeList[2*(numEdges-1)]==-1) numEdges--; //remove -1 edges at end of list (there is guarenteed to be 1, now)
        }
    }
}

void DelaunayGroup::findRCandidate(int pInd){
    //Have all edges from pInd
    double baseVec[2];
    rCandidate=-1;
    baseVec[0] = pointList[3*baseInd]-pointList[3*pInd];
    baseVec[1] = pointList[3*baseInd+1]-pointList[3*pInd+1];
    double mag = sqrt(baseVec[0]*baseVec[0]+baseVec[1]*baseVec[1]);
    baseVec[0]/=mag; baseVec[1]/=mag;

    int connectedEdges[250];
    double angles[250];
    int nConnected=0;
    for(int i=0; i<numEdges; i++){
        if(edgeList[2*i]==baseInd){
            double candVec[2];
            candVec[0] = pointList[3*baseInd]-pointList[3*edgeList[2*i+1]];
            candVec[1] = pointList[3*baseInd+1]-pointList[3*edgeList[2*i+1]+1];
            mag = sqrt(candVec[0]*candVec[0]+candVec[1]*candVec[1]);
            candVec[0]/=mag; candVec[1]/=mag;
            double angle = acos(candVec[0]*baseVec[0]+ candVec[1]*baseVec[1]);

            double crossZ = candVec[1]*baseVec[0]-candVec[0]*baseVec[1];
            if(crossZ<0){
                angles[nConnected]=angle;
                connectedEdges[nConnected++]=i;
            }
        }
        if(edgeList[2*i+1]==baseInd){ //reorder edge so baseInd is first in edge order
            edgeList[2*i+1] = edgeList[2*i];
            edgeList[2*i]=baseInd;

            double candVec[2];
            candVec[0] = pointList[3*baseInd]-pointList[3*edgeList[2*i+1]];
            candVec[1] = pointList[3*baseInd+1]-pointList[3*edgeList[2*i+1]+1];
            mag = sqrt(candVec[0]*candVec[0]+candVec[1]*candVec[1]);
            candVec[0]/=mag; candVec[1]/=mag;
            double angle = acos(candVec[0]*baseVec[0]+ candVec[1]*baseVec[1]);

            double crossZ = candVec[1]*baseVec[0]-candVec[0]*baseVec[1];
            if(crossZ<0){
                angles[nConnected]=angle;
                connectedEdges[nConnected++]=i;
            }
        }
    }

    //Sort connected edges by angles, only angles <180 were added
    for(int i=1; i<nConnected; i++){
        for(int j=0; j<i; j++)
            if(angles[i]<angles[j]){
                int tempEdge=connectedEdges[i];
                double tempAng=angles[i];
                connectedEdges[i]=connectedEdges[j];    connectedEdges[j]=tempEdge;
                angles[i]=angles[j];                    angles[j]=tempAng;
            }
    }

    for(int i=0; i<nConnected; i++){
        int cInd = edgeList[2*connectedEdges[i]+1];
        int bInd = edgeList[2*connectedEdges[i]];

        double circX,circY,radius;

        compInscribedCircle(pInd,bInd,cInd,&circX,&circY,&radius);

        bool pointInside=false;

        for(int j=i+1; j<nConnected; j++){
            bInd = edgeList[2*connectedEdges[j]+1];
            double dToNPoint = sqrt((pointList[3*bInd]-circX)*(pointList[3*bInd]-circX) + (pointList[3*bInd+1]-circY)*(pointList[3*bInd+1]-circY));

            if(dToNPoint<radius){ //within circle must remove edge
                pointInside=true;
                j=nConnected;
            }
        }

        if(pointInside){
            edgeList[2*connectedEdges[i]]=-1;
            edgeList[2*connectedEdges[i]+1]=-1; //removed edge, clean up data structure later
            //candidate not found
        } else {
            rCandidate = cInd;
            i=nConnected;
        }
    }
    //clean up any edges that were removed
    while(numEdges>0 && edgeList[2*(numEdges-1)]==-1) numEdges--; //remove -1 edges at end of list

    for(int i=0; i<numEdges; i++){
        if(edgeList[2*i]==-1){
            edgeList[2*i]=edgeList[2*(numEdges-1)];
            edgeList[2*i+1]=edgeList[2*(numEdges-1)+1];

            while(numEdges>0 && edgeList[2*(numEdges-1)]==-1) numEdges--; //remove -1 edges at end of list (there is guarenteed to be 1, now)
        }
    }
}

void DelaunayGroup::setBaseInd(int ind){
    baseInd=ind;
}

void DelaunayGroup::compInscribedCircle(int b1Ind, int b2Ind, int cInd, double * circX, double * circY, double * circRad){
    double mid1X = (pointList[3*b1Ind]+pointList[3*b2Ind])/2;
    double mid1Y = (pointList[3*b1Ind+1]+pointList[3*b2Ind+1])/2;
    double mid2X = (pointList[3*cInd]+pointList[3*b2Ind])/2;
    double mid2Y = (pointList[3*cInd+1]+pointList[3*b2Ind+1])/2;

    double m1 = -(pointList[3*b1Ind]-pointList[3*b2Ind])/(pointList[3*b1Ind+1]-pointList[3*b2Ind+1]);
    double m2 = -(pointList[3*cInd]-pointList[3*b2Ind])/(pointList[3*cInd+1]-pointList[3*b2Ind+1]);

    (*circX) = (m1*mid1X-m2*mid2X-mid1Y+mid2Y)/(m1-m2);
    (*circY) = m1*(*circX)-m1*mid1X+mid1Y;

    (*circRad)=sqrt(((*circX)-pointList[3*b2Ind])*((*circX)-pointList[3*b2Ind])+((*circY)-pointList[3*b2Ind+1])*((*circY)-pointList[3*b2Ind+1]));
}

void DelaunayGroup::mergeGroups(DelaunayGroup* grp1, DelaunayGroup* grp2 ){
    int sharedEdges[5000];
    int nSharedEdges=0;

    if(grp1->size==2) grp1->setLowestAsBase();
    if(grp2->size==2) grp2->setLowestAsBase();

    int currLCand = grp1->baseInd;
    int currRCand = grp2->baseInd;

    if(pointList[3*currLCand+1]<pointList[3*currRCand+1]) baseInd=currLCand;
    else baseInd=currRCand;

    while(currLCand!=-1 && currRCand!=-1){
        sharedEdges[2*nSharedEdges] = currLCand;
        sharedEdges[2*nSharedEdges+1] = currRCand;
        nSharedEdges++;

        grp1->setBaseInd(currLCand);
        grp2->setBaseInd(currRCand);

        grp1->findLCandidate(currRCand);
        grp2->findRCandidate(currLCand);

        if(grp1->lCandidate!=-1 && grp2->rCandidate!=-1){
            //need to comp inscribed circles
            int nLCandidate = grp1->lCandidate;
            int nRCandidate = grp1->lCandidate;

            double circXL,circYL,radiusL;
            double circXR,circYR,radiusR;

            compInscribedCircle(currLCand,currRCand,nLCandidate,&circXL,&circYL,&radiusL); //left side
            compInscribedCircle(currLCand,currRCand,nRCandidate,&circXR,&circYR,&radiusR); //right side

            double distR = sqrt((circXL-pointList[3*nRCandidate])*(circXL-pointList[3*nRCandidate])+(circYL-pointList[3*nRCandidate+1])*(circYL-pointList[3*nRCandidate+1]));
            if(distR>=radiusL)
                currLCand=nLCandidate;
            else
                currRCand=nRCandidate;
        } else if(grp1->lCandidate!=-1){
            currLCand=grp1->lCandidate;
        }else if(grp2->rCandidate!=-1){
            currRCand=grp2->rCandidate;
        } else {
            currLCand=-1;
            currRCand=-1;
        }
    }

    delete [] edgeList;
    edgeList = new int[2*(grp1->numEdges+grp2->numEdges+nSharedEdges)];
    for(int i=0; i<nSharedEdges; i++){
        edgeList[2*i]=sharedEdges[2*i];
        edgeList[2*i+1]=sharedEdges[2*i+1];
    }
    for(int i=0; i<grp1->numEdges; i++){
        edgeList[2*i+nSharedEdges]=grp1->edgeList[2*i];
        edgeList[2*i+1+nSharedEdges]=grp1->edgeList[2*i+1];
    }
    for(int i=0; i<grp2->numEdges; i++){
        edgeList[2*(i+nSharedEdges+grp1->numEdges)]=grp2->edgeList[2*i];
        edgeList[2*(i+nSharedEdges+grp1->numEdges)+1]=grp2->edgeList[2*i+1];
    }
}

