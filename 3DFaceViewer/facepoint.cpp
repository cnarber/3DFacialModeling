#include "facepoint.h"

FacePoint::FacePoint()
{
    north=0;
    south=0;
    east=0;
    west=0;
    tempID=id=0;
    curvatureX=curvatureY=0;
    x=y=z=0;
    u=v=w=0;
    seen=false;
}

double FacePoint::getPos(int i){
    if(i==0) return x;
    if(i==1) return y;
    if(i==2) return z;
    return -1;
}

FacePoint::FacePoint(int id)
{
    north=0;
    south=0;
    east=0;
    west=0;
    tempID=this->id=id;
    curvatureX=curvatureY=0;
    x=y=z=0;
    u=v=w=0;
    seen=false;
}

void FacePoint::compSmoothed(double lambda, double * nPoints){
    int count=0;
    double delta[]={0,0,0};
    if(north!=0){
        count++;
        delta[0]+=north->getX()-x;
        delta[1]+=north->getY()-y;
        delta[2]+=north->getZ()-z;
    }
    if(west!=0){
        count++;
        delta[0]+=west->getX()-x;
        delta[1]+=west->getY()-y;
        delta[2]+=west->getZ()-z;
    }
    if(east!=0){
        count++;
        delta[0]+=east->getX()-x;
        delta[1]+=east->getY()-y;
        delta[2]+=east->getZ()-z;
    }
    if(south!=0){
        count++;
        delta[0]+=south->getX()-x;
        delta[1]+=south->getY()-y;
        delta[2]+=south->getZ()-z;
    }
    nPoints[0]=x+lambda*delta[0]/count;
    nPoints[1]=y+lambda*delta[1]/count;
    nPoints[2]=z+lambda*delta[2]/count;
}

void FacePoint::recalcVertNorms(){
    double nu=0;
    double nv=0;
    double nw=0;
    double nVec[]={0,0,0};
    double eVec[]={0,0,0};
    double sVec[]={0,0,0};
    double wVec[]={0,0,0};
    int count=0;
    if(north!=0){
        nVec[0] = north->getX() - x;
        nVec[1] = north->getY() - y;
        nVec[2] = north->getZ() - z;
        double mag = sqrt(nVec[0]*nVec[0]+nVec[1]*nVec[1]+nVec[2]*nVec[2]);
        nVec[0]/=mag; nVec[1]/=mag; nVec[2]/=mag;
    }

    if(west!=0){
        wVec[0] = west->getX() - x;
        wVec[1] = west->getY() - y;
        wVec[2] = west->getZ() - z;
        double mag = sqrt(wVec[0]*wVec[0]+wVec[1]*wVec[1]+wVec[2]*wVec[2]);
        wVec[0]/=mag; wVec[1]/=mag; wVec[2]/=mag;
    }

    if(east!=0){
        eVec[0] = east->getX() - x;
        eVec[1] = east->getY() - y;
        eVec[2] = east->getZ() - z;
        double mag = sqrt(eVec[0]*eVec[0]+eVec[1]*eVec[1]+eVec[2]*eVec[2]);
        eVec[0]/=mag; eVec[1]/=mag; eVec[2]/=mag;
    }

    if(south!=0){
        sVec[0] = south->getX() - x;
        sVec[1] = south->getY() - y;
        sVec[2] = south->getZ() - z;
        double mag = sqrt(sVec[0]*sVec[0]+sVec[1]*sVec[1]+sVec[2]*sVec[2]);
        sVec[0]/=mag; sVec[1]/=mag; sVec[2]/=mag;
    }

    //Have vectorc compute normals
    if(north!=0 && east!=0){
        count++;
        double cross[3];
        cross[0]=nVec[1]*eVec[2]-nVec[2]*eVec[1];
        cross[1]=nVec[2]*eVec[0]-nVec[0]*eVec[2];
        cross[2]=nVec[0]*eVec[1]-nVec[1]*eVec[0];
        double mag = sqrt(cross[0]*cross[0]+cross[1]*cross[1]+cross[2]*cross[2]);
        cross[0]/=mag;  cross[1]/=mag;  cross[2]/=mag;

        if(cross[2]>0){
            cross[0]=-cross[0];
            cross[1]=-cross[1];
            cross[2]=-cross[2];
        }
        nu+=cross[0];
        nv+=cross[1];
        nw+=cross[2];
    }
    if(south!=0 && east!=0){
        count++;
        double cross[3];
        cross[0]=sVec[1]*eVec[2]-sVec[2]*eVec[1];
        cross[1]=sVec[2]*eVec[0]-sVec[0]*eVec[2];
        cross[2]=sVec[0]*eVec[1]-sVec[1]*eVec[0];
        double mag = sqrt(cross[0]*cross[0]+cross[1]*cross[1]+cross[2]*cross[2]);
        cross[0]/=mag;  cross[1]/=mag;  cross[2]/=mag;

        if(cross[2]>0){
            cross[0]=-cross[0];
            cross[1]=-cross[1];
            cross[2]=-cross[2];
        }
        nu+=cross[0];
        nv+=cross[1];
        nw+=cross[2];
    }
    if(south!=0 && west!=0){
        count++;
        double cross[3];
        cross[0]=sVec[1]*wVec[2]-sVec[2]*wVec[1];
        cross[1]=sVec[2]*wVec[0]-sVec[0]*wVec[2];
        cross[2]=sVec[0]*wVec[1]-sVec[1]*wVec[0];
        double mag = sqrt(cross[0]*cross[0]+cross[1]*cross[1]+cross[2]*cross[2]);
        cross[0]/=mag;  cross[1]/=mag;  cross[2]/=mag;

        if(cross[2]>0){
            cross[0]=-cross[0];
            cross[1]=-cross[1];
            cross[2]=-cross[2];
        }
        nu+=cross[0];
        nv+=cross[1];
        nw+=cross[2];
    }
    if(north!=0 && west!=0){
        count++;
        double cross[3];
        cross[0]=nVec[1]*wVec[2]-nVec[2]*wVec[1];
        cross[1]=nVec[2]*wVec[0]-nVec[0]*wVec[2];
        cross[2]=nVec[0]*wVec[1]-nVec[1]*wVec[0];
        double mag = sqrt(cross[0]*cross[0]+cross[1]*cross[1]+cross[2]*cross[2]);
        cross[0]/=mag;  cross[1]/=mag;  cross[2]/=mag;

        if(cross[2]>0){
            cross[0]=-cross[0];
            cross[1]=-cross[1];
            cross[2]=-cross[2];
        }
        nu+=cross[0];
        nv+=cross[1];
        nw+=cross[2];
    }

    u=nu/count;
    v=nv/count;
    w=nw/count;
}


void FacePoint::recalcCurvature(){
    if(north!=0 && east!=0 && south!=0 && west!=0){
        double** vectors=new double*[5];
        for(int j=0; j<5; j++){
            vectors[j]=new double[3];
        }

        vectors[0][0] = north->getX()-x; vectors[0][1]=north->getY()-y; vectors[0][2] = north->getZ()-z;
        vectors[1][0] = east->getX()-x; vectors[1][1]=east->getY()-y; vectors[1][2] = east->getZ()-z;
        vectors[2][0] = south->getX()-x; vectors[2][1]=south->getY()-y; vectors[2][2] = south->getZ()-z;
        vectors[3][0] = west->getX()-x; vectors[3][1]=west->getY()-y; vectors[3][2] = west->getZ()-z;
        vectors[4][0] = north->getX()-x; vectors[4][1]=north->getY()-y; vectors[4][2] = north->getZ()-z;

        double top[]={0,0};
        double bottom[]={0,0};
        double right[]={0,0};
        double left[]={0,0};

        for(int j=0; j<4; j++){
            if(((vectors[j][0]>0 && vectors[j+1][0]<0) || (vectors[j][0]<0 && vectors[j+1][0]>0)) && vectors[j][1]>0){
                double length=(vectors[j][0]-vectors[j+1][0]);
                if(length!=0){
                    double t=vectors[j][0]/length;
                    top[0]=t*(vectors[j+1][1]-vectors[j][1])+vectors[j][1]+y;
                    top[1]=t*(vectors[j+1][2]-vectors[j][2])+vectors[j][2]+z;
                }
            }
            if(((vectors[j][0]>0 && vectors[j+1][0]<0) || (vectors[j][0]<0 && vectors[j+1][0]>0)) && vectors[j][1]<0){
                double length=(vectors[j][0]-vectors[j+1][0]);
                if(length!=0){
                    double t=vectors[j][0]/length;
                    bottom[0]=t*(vectors[j+1][1]-vectors[j][1])+vectors[j][1]+y;
                    bottom[1]=t*(vectors[j+1][2]-vectors[j][2])+vectors[j][2]+z;
                }
            }
            if(((vectors[j][1]>0 && vectors[j+1][1]<0) || (vectors[j][1]<0 && vectors[j+1][1]>0)) && vectors[j][0]<0){
                double length=(vectors[j][1]-vectors[j+1][1]);
                if(length!=0){
                    double t=vectors[j][1]/length;
                    left[0]=t*(vectors[j+1][0]-vectors[j][0])+vectors[j][0]+x;
                    left[1]=t*(vectors[j+1][2]-vectors[j][2])+vectors[j][2]+z;
                }
            }
            if(((vectors[j][1]>0 && vectors[j+1][1]<0) || (vectors[j][1]<0 && vectors[j+1][1]>0)) && vectors[j][0]>0){
                double length=(vectors[j][1]-vectors[j+1][1]);
                if(length!=0){
                    double t=vectors[j][1]/length;
                    right[0]=t*(vectors[j+1][0]-vectors[j][0])+vectors[j][0]+x;
                    right[1]=t*(vectors[j+1][2]-vectors[j][2])+vectors[j][2]+z;
                }
            }
        }

        curvatureY=getCircumCircleRad(top[0],top[1],y,z,bottom[0],bottom[1]);
        if(curvatureY!=0)curvatureY=1/curvatureY;

        curvatureX=getCircumCircleRad(left[0],left[1],x,z,right[0],right[1]);
        if(curvatureX!=0)curvatureX=1/curvatureX;

    } else {
        curvatureX=curvatureY=0;//no curvature can be estimated need. 4 adjacent polys
    }
}



double FacePoint::getCircumCircleRad(double x1, double y1,double x2, double y2,double x3, double y3){
  double v1[]={x1-x2,y1-y2};
  double v2[]={x3-x2,y3-y2};

  double mag = sqrt(v1[0]*v1[0]+v1[1]*v1[1]);
  if(mag==0) return 0;
  v1[0]/=mag; v1[1]/=mag;

  mag = sqrt(v2[0]*v2[0]+v2[1]*v2[1]);
  if(mag==0) return 0;
  v2[0]/=mag; v2[1]/=mag;

  if((v1[0]*v2[1]-v1[1]*v2[0])==0)
    return 0;

  double mid1[]={(x1+x2)/2,(y1+y2)/2};
  double mid2[]={(x3+x2)/2,(y3+y2)/2};

  double slope1[]={y1-y2,x2-x1};
  mag = sqrt(slope1[0]*slope1[0]+slope1[1]*slope1[1]);
  if(mag==0) return 0;
  slope1[0]/=mag; slope1[1]/=mag;

  double slope2[]={y3-y2,x2-x3};
  mag = sqrt(slope2[0]*slope2[0]+slope2[1]*slope2[1]);
  if(mag==0) return 0;
  slope2[0]/=mag; slope2[1]/=mag;

  double t = ((mid2[1]-mid1[1])*slope1[0]-(mid2[0]-mid1[0])*slope1[1])/(slope2[0]*slope1[1]-slope2[1]*slope1[0]);
  double intX = slope2[0]*t+mid2[0];
  double intY = slope2[1]*t+mid2[1];

  double rad = sqrt((intX-x1)*(intX-x1)+(intY-y1)*(intY-y1));
  return rad;
}
