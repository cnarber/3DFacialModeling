#include <QtGui/QMouseEvent>
#include "gldisplaypanel.h"

//TODO: Read in FACE_tris...

GLDisplayPanel::GLDisplayPanel(QWidget *parent) : QGLWidget(parent) {
    dataForProjectsPath="/home/<home_dir>/Desktop/DataForProjects/";
    disableRendering=false;

    currFace=new Face();
    currMesh=new Mesh();

    setMouseTracking(true);
    rotateBy[1]=rotateBy[0]=0;
    translateBy[1]=translateBy[0]=0;
    pointCount=0;
    faceCount=0;
    leftButtonHeld=midButtonHeld=false;
    mfaceNumber=faceNumber=1;
    lx=-1000;
    devAmount=0.1;
    depthShift=0;
    vertexSelection=false;
    numFacePoints=0;
    depthSmoothFactor=12;
    numSmoothPasses=2;
    numSurround=0;
    showMesh=showLPoints=true;
    facePointInd=0;
    lightPosX=lightPosY=lightPosZ=0;
    lightMoving=false;
    holdingShift=false;
    curvatureX=0;
    curvatureY=0;
    UpdateFacePoint=false;
    facePath=dataForProjectsPath+"3D Faces/AllFaces/";
    autoUpdate=false;

    useColored=false;edgeEnhanced=true;

    QFile f2(dataForProjectsPath+"NormalizedSTASMCoords.txt");
    f2.open(QIODevice::ReadOnly);

    QTextStream instream(&f2);

    QStringList parts=instream.readLine().split(" ");
    xRatio=parts[0].toDouble();
    yRatio=parts[1].toDouble();

    while(!instream.atEnd()){
        parts=instream.readLine().split(" ");
        FacePoints[3*numFacePoints]=parts[0].toDouble();
        FacePoints[3*numFacePoints+1]=parts[1].toDouble();
        FacePoints[3*numFacePoints+2]=0;
        numFacePoints++;
    }

    f2.close();

    numSurround=0;
    for(int i=75; i<81; i++)
        surroundInds[numSurround++]=i;
    for(int i=15; i>2; i--)
        surroundInds[numSurround++]=i;
    for(int i=70; i<75; i++)
        surroundInds[numSurround++]=i;

    QFile file3(dataForProjectsPath+"stasmFaceTriangulationSmooth0.txt");
    file3.open(QIODevice::ReadOnly);

    numFaceTris=0;
    ShowNormals=false;
    //FaceEdges=new int*[2500];
    numEdges=0;
    edgesAllocated=0;

    QTextStream reader3(&file3);
    QString rline2="";
    while((rline2=reader3.readLine())!=NULL){
        QStringList verts = rline2.split(",");
        FaceTris[3*numFaceTris]=verts[0].toInt();
        FaceTris[3*numFaceTris+1]=verts[1].toInt();
        FaceTris[3*numFaceTris+2]=verts[2].toInt();
        numFaceTris++;
    }

    file3.close();

    showScanned=true;

    int ind=0;
    emit(newXYZCoordsAt(ind,FacePoints[3*ind+0],FacePoints[3*ind+1],FacePoints[3*ind+2]));
    ind=1;
    emit(newXYZCoordsAt(ind,FacePoints[3*ind+0],FacePoints[3*ind+1],FacePoints[3*ind+2]));
    ind=69;
    emit(newXYZCoordsAt(ind,FacePoints[3*ind+0],FacePoints[3*ind+1],FacePoints[3*ind+2]));

    //printf("\n%d\n",numFacePoints);


//    for(int faceNum=1; faceNum<31; faceNum++){
//        faceNumber=faceNum;
//        for(int smPasses=0; smPasses<3; smPasses++){
//            QString loadPath=facePath+"face"+QString::number(faceNumber)+"/GenCoords"+QString::number(numSmoothPasses)+".txt";
//            if(faceNumber<10)loadPath=facePath+"face0"+QString::number(faceNumber)+"/GenCoords"+QString::number(numSmoothPasses)+".txt";
//            this->loadPoints(loadPath);
//            this->savePoints();
//        }
//    }

}


void GLDisplayPanel::updateShowMesh(bool b){
    showMesh=b;
    updateGL();
}

void GLDisplayPanel::toggleLightMove(bool b){
    lightMoving=b;
}

void GLDisplayPanel::resetLightPos(){
    lightPosX=0;
    lightPosY=0;
}

void GLDisplayPanel::updateSmoothShading(bool b){
    smoothShaded=b;
    if(b) reCalcVertNorms();
    updateGL();
}

double GLDisplayPanel::getApproxDepth(double x, double y, double z, int numSamps){
    return 0;
}

void GLDisplayPanel::changeDepthSmoothFactor(int v){
    depthSmoothFactor=v;
}

void GLDisplayPanel::setVertexSelection(bool b){
    this->vertexSelection=b;
}

void GLDisplayPanel::setAlignValueAt(int ind, double x, double y, double z){
    currFace->setAlignValueAt(ind,x,y,z);
}

void GLDisplayPanel::setSelAlign(int ind){
    currentAlign=ind;
    updateGL();
}

bool GLDisplayPanel::isSurround(int pindex){
    for(int i=0; i<numSurround; i++){
        if(pindex==surroundInds[i]) return true;
    }
    return false;
}





void GLDisplayPanel::smooth(){
    numSmoothPasses++;

    int JEdges[9000];
    int numEdges=0;
    for(int i=0; i<numFaceTris; i++){
        int e11 = FaceTris[3*i];
        int e12 = FaceTris[3*i+1];
        int e21 = FaceTris[3*i+1];
        int e22 = FaceTris[3*i+2];
        int e31 = FaceTris[3*i+2];
        int e32 = FaceTris[3*i];
        int temp=0;
        if(e12<e11){
            temp=e11;
            e11=e12;
            e12=temp;
        }
        if(e22<e21){
            temp=e21;
            e21=e22;
            e22=temp;
        }
        if(e32<e31){
            temp=e31;
            e31=e32;
            e32=temp;
        }
        //Edge coords are sorted.
        bool found1=false;
        bool found2=false;
        bool found3=false;
        for(int j=0; j<numEdges; j++){
            if(JEdges[3*j]==e11 && JEdges[3*j+1]==e12) found1=true;
            if(JEdges[3*j]==e21 && JEdges[3*j+1]==e22) found2=true;
            if(JEdges[3*j]==e31 && JEdges[3*j+1]==e32) found3=true;
        }
        if(!found1){
            JEdges[3*numEdges]=e11;
            JEdges[3*numEdges+1]=e12;
            //JEdges[3*numEdges+2]=ENFORCED EDGE?
            numEdges++;
        }
        if(!found2){
            JEdges[3*numEdges]=e21;
            JEdges[3*numEdges+1]=e22;
            //JEdges[3*numEdges+2]=ENFORCED EDGE?
            numEdges++;
        }
        if(!found3){
            JEdges[3*numEdges]=e31;
            JEdges[3*numEdges+1]=e32;
            //JEdges[3*numEdges+2]=ENFORCED EDGE?
            numEdges++;
        }
    }


    //Edges extracted finding new points, TODO: Only mid points now
    for(int i=0; i<numEdges; i++){
        //Here check for enforced edges to smooth out?
        int e1=JEdges[3*i];
        int e2=JEdges[3*i+1];
        FacePoints[3*numFacePoints]=(FacePoints[3*e1]+FacePoints[3*e2])/2;
        FacePoints[3*numFacePoints+1]=(FacePoints[3*e1+1]+FacePoints[3*e2+1])/2;
        FacePoints[3*numFacePoints+2]=(FacePoints[3*e1+2]+FacePoints[3*e2+2])/2;
        double d = getApproxDepth(FacePoints[3*numFacePoints],FacePoints[3*numFacePoints+1],FacePoints[3*numFacePoints+2],depthSmoothFactor);
        FacePoints[3*numFacePoints+2]=d;
        numFacePoints++;
    }

    //Load in new triangles for smoothed ones
    QFile fileTri(dataForProjectsPath+"stasmFaceTriangulationSmooth"+QString::number(numSmoothPasses)+".txt");
    fileTri.open(QIODevice::ReadOnly);
    numFaceTris=0;

    QTextStream triStream(&fileTri);
    QString line="";
    while((line=triStream.readLine())!=NULL){
        QStringList verts = line.split(",");
        FaceTris[3*numFaceTris]=verts[0].toInt();
        FaceTris[3*numFaceTris+1]=verts[1].toInt();
        FaceTris[3*numFaceTris+2]=verts[2].toInt();

        numFaceTris++;
    }

    fileTri.close();

    reCalcVertNorms();

    printf("%d %d\n",numFacePoints,numFaceTris);

    //destroy and create edges


//    int currNTri = numFaceTris;
//    for(int i=0; i<currNTri; i++){

//        int p11 = std::min(FaceTris[3*i],FaceTris[3*i+1]);
//        int p12 = std::max(FaceTris[3*i],FaceTris[3*i+1]);

//        int p21 = std::min(FaceTris[3*i+1],FaceTris[3*i+2]);
//        int p22 = std::max(FaceTris[3*i+1],FaceTris[3*i+2]);

//        int p31 = std::min(FaceTris[3*i+2],FaceTris[3*i]);
//        int p32 = std::max(FaceTris[3*i+2],FaceTris[3*i]);

//        double tpt1[]={(FacePoints[3*FaceTris[3*i]]+FacePoints[3*FaceTris[3*i+1]])/2,(FacePoints[3*FaceTris[3*i]+1]+FacePoints[3*FaceTris[3*i+1]+1])/2,(FacePoints[3*FaceTris[3*i]+2]+FacePoints[3*FaceTris[3*i+1]+2])/2};
//        double tpt2[]={(FacePoints[3*FaceTris[3*i+1]]+FacePoints[3*FaceTris[3*i+2]])/2,(FacePoints[3*FaceTris[3*i+1]+1]+FacePoints[3*FaceTris[3*i+2]+1])/2,(FacePoints[3*FaceTris[3*i+1]+2]+FacePoints[3*FaceTris[3*i+2]+2])/2};
//        double tpt3[]={(FacePoints[3*FaceTris[3*i+2]]+FacePoints[3*FaceTris[3*i]])/2,(FacePoints[3*FaceTris[3*i+2]+1]+FacePoints[3*FaceTris[3*i]+1])/2,(FacePoints[3*FaceTris[3*i+2]+2]+FacePoints[3*FaceTris[3*i]+2])/2};


//        //P1
//        int p1Ind=-1;
//        for(int j=0; j<newFacePointLength; j++){ //scan to see if point is added
//            if(NewFacePoints[3*j]==p11 && NewFacePoints[3*j+1]==p12){
//                p1Ind=NewFacePoints[3*j+2];
//                j=newFacePointLength;
//            }
//        }
//        if(p1Ind==-1){ //not found add to points
//            FacePoints[3*numFacePoints]=tpt1[0];
//            FacePoints[3*numFacePoints+1]=tpt1[1];
//            FacePoints[3*numFacePoints+2]=tpt1[2];

//            if(isSurround(p11) && isSurround(p12)){
//                surroundInds[numSurround]=numFacePoints;
//                numSurround++;
//            }

//            NewFacePoints[3*newFacePointLength]=p11;
//            NewFacePoints[3*newFacePointLength+1]=p12;
//            NewFacePoints[3*newFacePointLength+2]=numFacePoints;
//            p1Ind=numFacePoints;

//            //int numToAvg
//            double d = getApproxDepth(FacePoints[3*numFacePoints],FacePoints[3*numFacePoints+1],FacePoints[3*numFacePoints+2],depthSmoothFactor);
////            fpDevDir[3*numFacePoints]=pNormals[closestZInd][0];
////            fpDevDir[3*numFacePoints+1]=pNormals[closestZInd][1];
////            fpDevDir[3*numFacePoints+2]=pNormals[closestZInd][2];
//            FacePoints[3*numFacePoints+2]=d;

//            numFacePoints++;
//            newFacePointLength++;
//        }

//        //P2
//        int p2Ind=-1;
//        for(int j=0; j<newFacePointLength; j++){ //scan to see if point is added
//            if(NewFacePoints[3*j]==p21 && NewFacePoints[3*j+1]==p22){
//                p2Ind=NewFacePoints[3*j+2];
//                j=newFacePointLength;
//            }
//        }
//        if(p2Ind==-1){ //not found add to points
//            FacePoints[3*numFacePoints]=tpt2[0];
//            FacePoints[3*numFacePoints+1]=tpt2[1];
//            FacePoints[3*numFacePoints+2]=tpt2[2];

//            if(isSurround(p21) && isSurround(p22)){
//                surroundInds[numSurround]=numFacePoints;
//                numSurround++;
//            }

//            NewFacePoints[3*newFacePointLength]=p21;
//            NewFacePoints[3*newFacePointLength+1]=p22;
//            NewFacePoints[3*newFacePointLength+2]=numFacePoints;
//            p2Ind=numFacePoints;

//            double d = getApproxDepth(FacePoints[3*numFacePoints],FacePoints[3*numFacePoints+1],FacePoints[3*numFacePoints+2],depthSmoothFactor);
////            fpDevDir[3*numFacePoints]=pNormals[closestZInd][0];
////            fpDevDir[3*numFacePoints+1]=pNormals[closestZInd][1];
////            fpDevDir[3*numFacePoints+2]=pNormals[closestZInd][2];
//            FacePoints[3*numFacePoints+2]=d;

//            numFacePoints++;
//            newFacePointLength++;
//        }

//        //P3
//        int p3Ind=-1;
//        for(int j=0; j<newFacePointLength; j++){ //scan to see if point is added
//            if(NewFacePoints[3*j]==p31 && NewFacePoints[3*j+1]==p32){
//                p3Ind=NewFacePoints[3*j+2];
//                j=newFacePointLength;
//            }
//        }
//        if(p3Ind==-1){ //not found add to points
//            FacePoints[3*numFacePoints]=tpt3[0];
//            FacePoints[3*numFacePoints+1]=tpt3[1];
//            FacePoints[3*numFacePoints+2]=tpt3[2];

//            if(isSurround(p31) && isSurround(p32)){
//                surroundInds[numSurround]=numFacePoints;
//                numSurround++;
//            }

//            NewFacePoints[3*newFacePointLength]=p31;
//            NewFacePoints[3*newFacePointLength+1]=p32;
//            NewFacePoints[3*newFacePointLength+2]=numFacePoints;
//            p3Ind=numFacePoints;

//            double d = getApproxDepth(FacePoints[3*numFacePoints],FacePoints[3*numFacePoints+1],FacePoints[3*numFacePoints+2],depthSmoothFactor);
////            fpDevDir[3*numFacePoints]=pNormals[closestZInd][0];
////            fpDevDir[3*numFacePoints+1]=pNormals[closestZInd][1];
////            fpDevDir[3*numFacePoints+2]=pNormals[closestZInd][2];
//            FacePoints[3*numFacePoints+2]=d;

//            numFacePoints++;
//            newFacePointLength++;
//        }

//        int tempTri[] = {FaceTris[3*i],FaceTris[3*i+1],FaceTris[3*i+2]};
//        FaceTris[3*i]=tempTri[0]; FaceTris[3*i+1]=p1Ind; FaceTris[3*i+2]=p3Ind;
//        FaceTris[3*numFaceTris]=p1Ind; FaceTris[3*numFaceTris+1]=tempTri[1]; FaceTris[3*numFaceTris+2]=p2Ind; numFaceTris++;
//        FaceTris[3*numFaceTris]=p3Ind; FaceTris[3*numFaceTris+1]=p2Ind; FaceTris[3*numFaceTris+2]=tempTri[2];numFaceTris++;
//        FaceTris[3*numFaceTris]=p3Ind; FaceTris[3*numFaceTris+1]=p1Ind; FaceTris[3*numFaceTris+2]=p2Ind;numFaceTris++;
//    }

//    if(smoothShaded) reCalcVertNorms();

//    QFile outTris(dataForProjectsPath+"stasmFaceTriangulationSmooth"+QString::number(numSmoothPasses)+".txt");
//    outTris.open(QIODevice::WriteOnly);

//    QTextStream outT(&outTris);
//    for(int i=0; i<numFaceTris; i++){
//        if(i!=0) outT << "\n";
//        outT << FaceTris[3*i] << ","  << FaceTris[3*i+1] << ","  << FaceTris[3*i+2];
//    }

//    outTris.close();
    updateGL();
}


double GLDisplayPanel::getCircumCircleRad(double x1, double y1,double x2, double y2,double x3, double y3){
  double v1[]={x1-x2,y1-y2};
  double v2[]={x3-x2,y3-y2};


 // printf("%f %f\n",v1[0],v1[1]);
//  printf("%f %f\n",v2[0],v2[1]);
 // return 0;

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

void GLDisplayPanel::calcCurvature(){
//    delete [] pNormals;

//    pNormals=new double*[pointCount];

//    for(int j=0; j<pointCount; j++){
//        pNormals[j]=new double[3];
//        pNormals[j][0]=pNormals[j][1]=pNormals[j][2]=0;
//        int nFaces=0;
//        for(int i=0; i<faceCount; i++){
//            double * a;
//            double * b;
//            double * o=0;
//            if(faces[i][0]==j){
//                a = points[faces[i][1]];
//                b = points[faces[i][3]];
//                o = points[faces[i][0]];
//            }
//            if(faces[i][1]==j){
//                a = points[faces[i][2]];
//                b = points[faces[i][0]];
//                o = points[faces[i][1]];
//            }
//            if(faces[i][2]==j){
//                a = points[faces[i][3]];
//                b = points[faces[i][1]];
//                o = points[faces[i][2]];
//            }
//            if(faces[i][3]==j){
//                a = points[faces[i][0]];
//                b = points[faces[i][2]];
//                o = points[faces[i][3]];
//            }
//            if(o!=0){
//                double nX = (a[1]-o[1])*(b[2]-o[2])-(a[2]-o[2])*(b[1]-o[1]);
//                double nY = (a[2]-o[2])*(b[0]-o[0])-(a[0]-o[0])*(b[2]-o[2]);
//                double nZ = (a[0]-o[0])*(b[1]-o[1])-(a[1]-o[1])*(b[0]-o[0]);
//                double mag=sqrt(nX*nX+nY*nY+nZ*nZ);
//                pNormals[j][0]+=nX/mag;
//                pNormals[j][1]+=nY/mag;
//                pNormals[j][2]+=nZ/mag;
//                nFaces++;
//            }
//        }
//        pNormals[j][0]/=nFaces;
//        pNormals[j][1]/=nFaces;
//        pNormals[j][2]/=nFaces;
//        double mag = sqrt(pNormals[j][0]*pNormals[j][0]+pNormals[j][1]*pNormals[j][1]+pNormals[j][2]*pNormals[j][2]);
//        pNormals[j][0]/=mag;
//        pNormals[j][1]/=mag;
//        pNormals[j][2]/=mag;
//    }


//    maxCurvature[0]=maxCurvature[1]=0;
//    for(int i=0; i<pointCount; i++){

//        if(connPEdges[i][0]!=-1 && connPEdges[i][1]!=-1 && connPEdges[i][2]!=-1 && connPEdges[i][3]!=-1){
//            double* p1=points[connPEdges[i][0]];
//            double* p2=points[connPEdges[i][1]];
//            double* p3=points[connPEdges[i][2]];
//            double* p4=points[connPEdges[i][3]];

//            double** vectors=new double*[5];
//            for(int j=0; j<5; j++){
//                vectors[j]=new double[3];
//            }

//            vectors[0][0] = p1[0]-points[i][0]; vectors[0][1]=p1[1]-points[i][1]; vectors[0][2] = p1[2]-points[i][2];
//            vectors[1][0] = p2[0]-points[i][0]; vectors[1][1]=p2[1]-points[i][1]; vectors[1][2] = p2[2]-points[i][2];
//            vectors[2][0] = p3[0]-points[i][0]; vectors[2][1]=p3[1]-points[i][1]; vectors[2][2] = p3[2]-points[i][2];
//            vectors[3][0] = p4[0]-points[i][0]; vectors[3][1]=p4[1]-points[i][1]; vectors[3][2] = p4[2]-points[i][2];
//            vectors[4][0] = p1[0]-points[i][0]; vectors[4][1]=p1[1]-points[i][1]; vectors[4][2] = p1[2]-points[i][2];

//            double top[]={0,0};
//            double bottom[]={0,0};
//            double right[]={0,0};
//            double left[]={0,0};

//            for(int j=0; j<4; j++){
//                if((vectors[j][0]>0 && vectors[j+1][0]<0 || vectors[j][0]<0 && vectors[j+1][0]>0) && vectors[j][1]>0){
//                    double length=(vectors[j][0]-vectors[j+1][0]);
//                    if(length!=0){
//                        double t=vectors[j][0]/length;
//                        top[0]=t*(vectors[j+1][1]-vectors[j][1])+vectors[j][1]+points[i][1];
//                        top[1]=t*(vectors[j+1][2]-vectors[j][2])+vectors[j][2]+points[i][2];
//                    }
//                }
//                if((vectors[j][0]>0 && vectors[j+1][0]<0 || vectors[j][0]<0 && vectors[j+1][0]>0) && vectors[j][1]<0){
//                    double length=(vectors[j][0]-vectors[j+1][0]);
//                    if(length!=0){
//                        double t=vectors[j][0]/length;
//                        bottom[0]=t*(vectors[j+1][1]-vectors[j][1])+vectors[j][1]+points[i][1];
//                        bottom[1]=t*(vectors[j+1][2]-vectors[j][2])+vectors[j][2]+points[i][2];
//                    }
//                }
//                if((vectors[j][1]>0 && vectors[j+1][1]<0 || vectors[j][1]<0 && vectors[j+1][1]>0) && vectors[j][0]<0){
//                    double length=(vectors[j][1]-vectors[j+1][1]);
//                    if(length!=0){
//                        double t=vectors[j][1]/length;
//                        left[0]=t*(vectors[j+1][0]-vectors[j][0])+vectors[j][0]+points[i][0];
//                        left[1]=t*(vectors[j+1][2]-vectors[j][2])+vectors[j][2]+points[i][2];
//                    }
//                }
//                if((vectors[j][1]>0 && vectors[j+1][1]<0 || vectors[j][1]<0 && vectors[j+1][1]>0) && vectors[j][0]>0){
//                    double length=(vectors[j][1]-vectors[j+1][1]);
//                    if(length!=0){
//                        double t=vectors[j][1]/length;
//                        right[0]=t*(vectors[j+1][0]-vectors[j][0])+vectors[j][0]+points[i][0];
//                        right[1]=t*(vectors[j+1][2]-vectors[j][2])+vectors[j][2]+points[i][2];
//                    }
//                }
//            }

//            curvatureY[i]=getCircumCircleRad(top[0],top[1],points[i][1],points[i][2],bottom[0],bottom[1]);
//            if(curvatureY[i]!=0)curvatureY[i]=1/curvatureY[i];

//            curvatureX[i]=getCircumCircleRad(left[0],left[1],points[i][0],points[i][2],right[0],right[1]);
//            if(curvatureX[i]!=0)curvatureX[i]=1/curvatureX[i];

//           // printf("%f\n",curvatureX[i]);
//            if(curvatureX[i]>maxCurvature[0])maxCurvature[0]=curvatureX[i];
//            if(curvatureY[i]>maxCurvature[1])maxCurvature[1]=curvatureY[i];

//        } else {
//            curvatureX[i]=curvatureY[i]=0;//no curvature can be estimated need. 4 adjacent polys
//        }

//        maxCurvature[0]=2;
//        maxCurvature[1]=2;



////        if(connEdges[i][0]==4){
////            //find curvatures
////            //NOTE: Assume scanned, thus ensuring ordered points
////            double* p1=points[connEdges[i][1]];
////            double* p2=points[connEdges[i][2]];
////            double* p3=points[connEdges[i][3]];
////            double* p4=points[connEdges[i][4]];
////            double x=points[i][0];
////            double y=points[i][1];
////            double xP[6];
////            int cxInd=0;
////            double yP[6];
////            int cyInd=0;

////            if(p1[0]<x && p2[0]>=x){
////                double t = (x-p1[0])/(p2[0]-p1[0]);
////                xP[cxInd]=x;
////                xP[cxInd+1]=(p2[1]-p1[1])*t+p1[1];
////                xP[cxInd+2]=(p2[2]-p1[2])*t+p1[2];
////                cxInd+=3;
////            }
////            if(p2[0]<x && p3[0]>=x){
////                double t = (x-p2[0])/(p3[0]-p2[0]);
////                xP[cxInd]=x;
////                xP[cxInd+1]=(p3[1]-p2[1])*t+p2[1];
////                xP[cxInd+2]=(p3[2]-p2[2])*t+p2[2];
////                cxInd+=3;
////            }
////            if(p3[0]<x && p4[0]>=x){
////                double t = (x-p3[0])/(p4[0]-p3[0]);
////                xP[cxInd]=x;
////                xP[cxInd+1]=(p4[1]-p3[1])*t+p3[1];
////                xP[cxInd+2]=(p4[2]-p3[2])*t+p3[2];
////                cxInd+=3;
////            }
////            if(p4[0]<x && p1[0]>=x){
////                double t = (x-p4[0])/(p1[0]-p4[0]);
////                xP[cxInd]=x;
////                xP[cxInd+1]=(p1[1]-p4[1])*t+p4[1];
////                xP[cxInd+2]=(p1[2]-p4[2])*t+p4[2];
////                cxInd+=3;
////            }



////            if(cyInd==6){

////            } else curvatureY[i]=0;

////            if(cxInd==6){
////                printf("(%f %f %f), (%f %f %f), (%f %f %f) - %f\n",xP[0],xP[1],xP[2],points[i][0],points[i][1],points[i][2],xP[3],xP[4],xP[5],getCircumCircleRad(xP[1],xP[2],points[i][1],points[i][2],xP[4],xP[5]));
////            } else curvatureY[i]=0;







////        } else {
////            curvatureX[i]=curvatureY[i]=0;//no curvature can be estimated need. 4 adjacent polys
////        }


//    }//end the point




}



void GLDisplayPanel::setFacePath(QString path){
    facePath=path;
}


void GLDisplayPanel::changeMFaceNumber(int num){
    mfaceNumber=num;
    loadMFace();
    updateGL();
}

void GLDisplayPanel::changeFaceNumber(int num){
    faceNumber=num;
    loadFace();
    updateGL();
}

void GLDisplayPanel::mouseDoubleClickEvent(QMouseEvent* event){
    dx=event->x();
    dy=event->y();
    UpdateFacePoint=true;

    updateGL();
}

void GLDisplayPanel::addConnP2Face(int pInd, int faceInd){
    for(int i=0; i<connPFaces[pInd][0]; i++){
        if(connPFaces[pInd][i+1]==faceInd) return;
    }
    connPFaces[pInd][0]+=1;
    connPFaces[pInd][connPFaces[pInd][0]]=faceInd;
}

void GLDisplayPanel::addConnP2Edge(int pInd, int adjInd,int dir){
    connPEdges[pInd][dir]=adjInd;
}



int GLDisplayPanel::getSharedFace(int currFace, int dir){
    int v1 = faces[currFace][0]; int v2 = faces[currFace][1]; int v3 = faces[currFace][2]; int v4 = faces[currFace][3];
    int nCF1 = connPFaces[v1][0];  int nCF2 = connPFaces[v2][0]; int nCF3 = connPFaces[v3][0];  int nCF4 = connPFaces[v4][0];
   // printf("%d %d %d %d : ",nCF1,nCF2,nCF3,nCF4);
    int nFace=-1;
    for(int f1i=0; f1i<nCF1;f1i++){
        for(int f2i=0; f2i<nCF2;f2i++){
            if(connPFaces[v1][f1i+1]==connPFaces[v2][f2i+1] && connPFaces[v1][f1i+1]!=currFace)
                nFace=connPFaces[v1][f1i+1];
        }
    }

    int eFace=-1;
    for(int f1i=0; f1i<nCF2;f1i++){
        for(int f2i=0; f2i<nCF3;f2i++){
            if(connPFaces[v2][f1i+1]==connPFaces[v3][f2i+1] && connPFaces[v2][f1i+1]!=currFace)
                eFace=connPFaces[v2][f1i+1];
        }
    }

    int sFace=-1;
    for(int f1i=0; f1i<nCF3;f1i++){
        for(int f2i=0; f2i<nCF4;f2i++){
            if(connPFaces[v3][f1i+1]==connPFaces[v4][f2i+1] && connPFaces[v3][f1i+1]!=currFace)
                sFace=connPFaces[v3][f1i+1];
        }
    }

    int wFace=-1;
    for(int f1i=0; f1i<nCF4;f1i++){
        for(int f2i=0; f2i<nCF1;f2i++){
            if(connPFaces[v4][f1i+1]==connPFaces[v1][f2i+1] && connPFaces[v4][f1i+1]!=currFace)
                wFace=connPFaces[v4][f1i+1];
        }
    }

    if(dir==0) return nFace;
    if(dir==1) return eFace;
    if(dir==2) return sFace;
    if(dir==3) return wFace;

    return -1;
}


void GLDisplayPanel::initializeGL() {
    glEnable(GL_TEXTURE_2D);
    glShadeModel(GL_FLAT);
    glDisable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_BLEND);
    glEnable(GL_POLYGON_SMOOTH);
   glHint(GL_POLYGON_SMOOTH_HINT, GL_NICEST);
    glClearColor(0, 0, 0, 0);

    loadFace();

}

void GLDisplayPanel::resizeGL(int w, int h) {
    glViewport(0, 0, (GLsizei) w, (GLsizei) h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, (GLfloat) w/(GLfloat) h, 10.0, 100.0);

    glGetIntegerv(GL_VIEWPORT,viewVec);
    glGetDoublev(GL_PROJECTION_MATRIX,projMat);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

}

void GLDisplayPanel::changeFaceInd(int v){
    facePointInd=v;
    updateGL();
}



void GLDisplayPanel::updateSTASMPoints(){
    //TODO: rotation as well as scaling... //Product of 3
    double thisX = sqrt((FacePoints[3]-FacePoints[0])*(FacePoints[3]-FacePoints[0])+(FacePoints[4]-FacePoints[1])*(FacePoints[4]-FacePoints[1]));
    double midEye[]={(FacePoints[3]+FacePoints[0])/2,(FacePoints[4]+FacePoints[1])/2};
    double nosePoint[]={FacePoints[3*69],FacePoints[3*69+1]};
    double thisY = sqrt((FacePoints[3*69]-midEye[0])*(FacePoints[3*69]-midEye[0])+(FacePoints[3*69+1]-midEye[1])*(FacePoints[3*69+1]-midEye[1]));

    double noseVec[] ={midEye[0]-nosePoint[0],midEye[1]-nosePoint[1]};
    double mag=sqrt(noseVec[0]*noseVec[0]+noseVec[1]*noseVec[1]);
    noseVec[0]/=mag; noseVec[1]/=mag;
    double angDiff = -acos(-noseVec[1]);

    numFacePoints=0;
    QFile f2(dataForProjectsPath+"NormalizedSTASMCoords.txt");
    f2.open(QIODevice::ReadOnly);

    QTextStream instream(&f2);

    QStringList parts=instream.readLine().split(" ");
    xRatio=parts[0].toDouble();
    yRatio=parts[1].toDouble();

    while(!instream.atEnd()){
        parts=instream.readLine().split(" ");
        double nx = parts[0].toDouble()*thisX*xRatio;
        double ny = parts[1].toDouble()*thisY*yRatio;
        FacePoints[3*numFacePoints] = cos(angDiff)*nx - sin(angDiff)*ny + nosePoint[0];
        FacePoints[3*numFacePoints+1] = sin(angDiff)*nx + cos(angDiff)*ny + nosePoint[1];

        int closestZInd = 0;
        double closestDist=100000;
        for(int i=0; i<pointCount; i++){
            double dist = sqrt((points[i][0]-FacePoints[3*numFacePoints])*(points[i][0]-FacePoints[3*numFacePoints])+(points[i][1]-FacePoints[3*numFacePoints+1])*(points[i][1]-FacePoints[3*numFacePoints+1]));
            if(dist<closestDist){
                closestZInd=i;
                closestDist=dist;
            }
        }

        fpDevDir[3*numFacePoints]=pNormals[closestZInd][0];
        fpDevDir[3*numFacePoints+1]=pNormals[closestZInd][1];
        fpDevDir[3*numFacePoints+2]=pNormals[closestZInd][2];
        FacePoints[3*numFacePoints+2]=points[closestZInd][2];
        numFacePoints++;
    }

    f2.close();

    numSurround=0;
    for(int i=75; i<81; i++)
        surroundInds[numSurround++]=i;
    for(int i=15; i>2; i--)
        surroundInds[numSurround++]=i;
    for(int i=70; i<75; i++)
        surroundInds[numSurround++]=i;

    int ind=0;
    emit(newXYZCoordsAt(ind,FacePoints[3*ind+0],FacePoints[3*ind+1],FacePoints[3*ind+2]));
    ind=1;
    emit(newXYZCoordsAt(ind,FacePoints[3*ind+0],FacePoints[3*ind+1],FacePoints[3*ind+2]));
    ind=69;
    emit(newXYZCoordsAt(ind,FacePoints[3*ind+0],FacePoints[3*ind+1],FacePoints[3*ind+2]));

    updateGL();

}








//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Generated Mesh Modifications
//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void GLDisplayPanel::updateShowNormals(bool b){
    ShowNormals=b;
    updateGL();
}

void GLDisplayPanel::updateFPDeviation(double v){
    currMesh->setDeviationAmount(v);
    updateGL();
}

void GLDisplayPanel::loadPoints(){
    QString fullPath = QFileDialog::getOpenFileName(this,"Load The Points",facePath);
    loadPoints(fullPath);
}

void GLDisplayPanel::loadPoints(QString fullPath){
    currMesh->loadMesh(fullPath);

    reCalcVertNorms();

    updateGL();
}

void GLDisplayPanel::reCalcVertNorms(){
    currMesh->reCalcVertNorms();
}

void GLDisplayPanel::savePoints(){

    QString savePath=facePath+"face"+QString::number(faceNumber)+"/GenCoords"+QString::number(numSmoothPasses)+".txt";
    if(faceNumber<10)savePath=facePath+"face0"+QString::number(faceNumber)+"/GenCoords"+QString::number(numSmoothPasses)+".txt";

    QString normDevSPath=facePath+"face"+QString::number(faceNumber)+"/GenDevs"+QString::number(numSmoothPasses)+".txt";
    if(faceNumber<10)normDevSPath=facePath+"face0"+QString::number(faceNumber)+"/GenDevs"+QString::number(numSmoothPasses)+".txt";

    currMesh->saveMesh(savePath,normDevSPath);

    emit(messageOut("Files Saved..."+QString::number(numSmoothPasses)));
}


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void GLDisplayPanel::updateShowScanned(bool b){
    showScanned=b;
    updateGL();
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Scan Modifications
//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void GLDisplayPanel::toggleAlignment(bool b){ //allows for picking features for alignment
    alignScan=b;
    updateGL();
}


//TODO: Update Scan rotation
void GLDisplayPanel::rotateScan(){



    //Use the rotationa angle to rotate about the nose (modifying only the x and y)

   // printf("\nAngles: %f %f\n",ang1,ang2);
    //update curvatures...
    //emit(newXYZAlignCoordsAt(0,alignPts[0],alignPts[1],alignPts[2]));
    //emit(newXYZAlignCoordsAt(1,alignPts[3],alignPts[4],alignPts[5]));
    //emit(newXYZAlignCoordsAll(alignPts[0],alignPts[1],alignPts[2],alignPts[3],alignPts[4],alignPts[5],alignPts[6],alignPts[7],alignPts[8]));

    updateGL();
}

//TODO: load a modified i.e. smoothed rotated
void GLDisplayPanel::loadMFace(){
    QString loadPath=facePath+"face"+QString::number(faceNumber)+"/modified_"+QString::number(faceNumber)+".txt";
    if(faceNumber<10)loadPath=facePath+"face0"+QString::number(faceNumber)+"/modified_"+QString::number(faceNumber)+".txt";
    QFile file(loadPath);
    file.open(QIODevice::ReadOnly);



    file.close();



}





void GLDisplayPanel::loadFace(){
    QString loadPath=facePath+"face"+QString::number(faceNumber)+"/cara"+QString::number(faceNumber)+"_frontal1.wrl";
    if(faceNumber<10)loadPath=facePath+"face0"+QString::number(faceNumber)+"/cara"+QString::number(faceNumber)+"_frontal1.wrl";

    currFace->loadFace(loadPath);
}

void GLDisplayPanel::tweakDepth(double v){
    this->currFace->tweakDepth(v);
    updateGL();
}

void GLDisplayPanel::changeCurvMagUse(bool b){
    this->currFace->toggleCurvMagDisp(b);
    updateGL();
}
void GLDisplayPanel::changeCurvXUse(bool b){
    this->currFace->toggleCurvXDisp(b);
    updateGL();
}
void GLDisplayPanel::changeCurvYUse(bool b){
    this->currFace->toggleCurvYDisp(b);
    updateGL();
}
void GLDisplayPanel::changeUseColor(bool b){
    this->currFace->toggleColored(b);
    this->currMesh->toggleColored(b);
    updateGL();
}

void GLDisplayPanel::changeEdgeEnhanced(bool b){
    this->currFace->toggleEdgeEnhanced(b);
    updateGL();
}

//Taubin's smoothing
void GLDisplayPanel::smoothScanned(){
    currFace->fullSmooth();

    updateGL();
}

void GLDisplayPanel::simplifyScanned(){
   currFace->simplify();

    updateGL();
}














//TODO: Adjust to do Taubin's smoothing
void GLDisplayPanel::smoothTriangles(){
    double newDepths[5000];
    for(int i=0; i<5000; i++) newDepths[i]=0;

    for(int i=0; i<numFacePoints; i++){
        int adjacentPoints[50];
        int numAdjacent=0;
        for(int j=0; j<numFaceTris; j++){
            if(FaceTris[3*j]==i){
                bool found1=false;
                bool found2=false;
                for(int k=0; k<numAdjacent; k++){
                    if(FaceTris[3*j+1]==adjacentPoints[k]) found1=true;
                    if(FaceTris[3*j+2]==adjacentPoints[k]) found2=true;
                }
                if(!found1)
                    adjacentPoints[numAdjacent++]=FaceTris[3*j+1];
                if(!found2)
                    adjacentPoints[numAdjacent++]=FaceTris[3*j+2];
            }
            if(FaceTris[3*j+1]==i){
                bool found0=false;
                bool found2=false;
                for(int k=0; k<numAdjacent; k++){
                    if(FaceTris[3*j]==adjacentPoints[k]) found0=true;
                    if(FaceTris[3*j+2]==adjacentPoints[k]) found2=true;
                }
                if(!found0)
                    adjacentPoints[numAdjacent++]=FaceTris[3*j];
                if(!found2)
                    adjacentPoints[numAdjacent++]=FaceTris[3*j+2];
            }
            if(FaceTris[3*j+2]==i){
                bool found0=false;
                bool found1=false;
                for(int k=0; k<numAdjacent; k++){
                    if(FaceTris[3*j]==adjacentPoints[k]) found0=true;
                    if(FaceTris[3*j+1]==adjacentPoints[k]) found1=true;
                }
                if(!found0)
                    adjacentPoints[numAdjacent++]=FaceTris[3*j];
                if(!found1)
                    adjacentPoints[numAdjacent++]=FaceTris[3*j+1];
            }
        }//End for loop found all points adjacent to said point

        //Calculate new depth for point and store it into array for replacement later

        newDepths[i]+=FacePoints[3*i+2];
        for(int j=0; j<numAdjacent; j++){
            newDepths[i]+=FacePoints[3*adjacentPoints[j]+2];
        }
        newDepths[i]/=numAdjacent+1;//MEAN
    }
    for(int i=0; i<numFacePoints; i++){
        FacePoints[3*i+2]=newDepths[i];
    }
    updateGL();
}














void GLDisplayPanel::paintGL() {
    if(disableRendering) return;
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);


   glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );

       if(smoothShaded){

           GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };
           GLfloat mat_shininess[] = { 50.0 };
           GLfloat light_position[] = {translateBy[0]+lightPosX, translateBy[1]+lightPosY, zoomAmt-40+lightPosZ, 0.0 };
           glClearColor (0.0, 0.0, 0.0, 0.0);

           GLfloat light_ambient[] = { 0.0, 0.0, 0.0, 1.0 };
           GLfloat light_diffuse[] = { 1.0, 1.0, 1.0, 1.0 };
           GLfloat light_specular[] = { 1.0, 1.0, 1.0, 1.0 };

           glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
           glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
           glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
           glLightfv(GL_LIGHT0, GL_POSITION, light_position);

           glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
           glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
    }

    glPushMatrix();
    glTranslatef(translateBy[0], translateBy[1], zoomAmt-50);
    glRotatef(rotateBy[0],1,0,0);
    glRotatef(rotateBy[1],0,1,0);

    glGetDoublev(GL_MODELVIEW_MATRIX, modelMat);

    if(showScanned){
        //show scanned
        currFace->drawFace();
    }


//    if(UpdateFacePoint){ //Do Before so it is reflected graphically, but face must be rendered for picking
//        UpdateFacePoint=false;
//        disableRendering=true;
//        double ox,oy,oz;
//        float z;
//        glReadPixels(dx,height()-dy,1,1,GL_DEPTH_COMPONENT,GL_FLOAT,&z);
//        gluUnProject(dx,height()-dy,z,modelMat,projMat,viewVec,&ox,&oy,&oz);


//        if(vertexSelection){
//            int i=0;
//            double minDist=sqrt((FacePoints[3*i]-ox)*(FacePoints[3*i]-ox)+(FacePoints[3*i+1]-oy)*(FacePoints[3*i+1]-oy)+(FacePoints[3*i+2]-oz)*(FacePoints[3*i+2]-oz));
//            int minIndex=0;
//            for(i=1; i<numFacePoints; i++){
//                double dist=sqrt((FacePoints[3*i]-ox)*(FacePoints[3*i]-ox)+(FacePoints[3*i+1]-oy)*(FacePoints[3*i+1]-oy)+(FacePoints[3*i+2]-oz)*(FacePoints[3*i+2]-oz));
//                if(dist<minDist){
//                    minDist=dist;
//                    minIndex=i;
//                }
//            }
//            emit updateFaceInd(minIndex);

//            glDisable(GL_DEPTH_TEST);

//            glPopMatrix();
//            disableRendering=false;
//            updateGL();
//            return;
//        } else if(alignScan){

//            emit(newXYZAlignCoords(ox,oy,oz));
//            glPopMatrix();
//            disableRendering=false;
//            updateGL();
//            return;
//        } else {
//            //printf("%d/%d - %f %f %f\n",facePointInd,numFacePoints,ox,oy,oz);
//            FacePoints[3*facePointInd]=ox;
//            FacePoints[3*facePointInd+1]=oy;
//            FacePoints[3*facePointInd+2]=oz;
//            disableRendering=false;
//            emit(newXYZCoordsAt(facePointInd,ox,oy,oz));
//        }
//    }



    if(smoothShaded && !alignScan){

        currMesh->drawSmoothMesh();

    }


//    if(alignScan){

//        glDisable(GL_DEPTH_TEST);

//        glPointSize(3);
//        glLineWidth(2);

//        glBegin(GL_LINES); //FACE TRIANGLES
//        glColor3f(1,1,1);
//        if(!useColored)
//            glColor3f(0,1,0.3);

//        glVertex3f(alignPts[0],alignPts[1],alignPts[2]);
//        glVertex3f(alignPts[3],alignPts[4],alignPts[5]);

//        glVertex3f((alignPts[0]+alignPts[3])/2,(alignPts[1]+alignPts[4])/2,(alignPts[2]+alignPts[5])/2);
//        glVertex3f(alignPts[6],alignPts[7],alignPts[8]);

//        glEnd();

//        glDisable(GL_DEPTH_TEST);

//     }

    if(ShowNormals && !alignScan){
        currMesh->drawNormals();
    }

    if(showMesh && !alignScan){

    //    glDisable(GL_DEPTH_TEST);


        currMesh->drawMesh();

    }

   // }
         glDisable(GL_DEPTH_TEST);

    glPopMatrix();
}





void GLDisplayPanel::modFPointX(double v){
    FacePoints[3*facePointInd]=v;
    if(!autoUpdate)
        updateGL();
}

void GLDisplayPanel::modFPointY(double v){
    FacePoints[3*facePointInd+1]=v;
    if(!autoUpdate)
        updateGL();
}

void GLDisplayPanel::modFPointZ(double v){
    FacePoints[3*facePointInd+2]=v;
    if(!autoUpdate)
        updateGL();
}

void GLDisplayPanel::mousePressEvent(QMouseEvent *event) {
    if(event->button()==Qt::LeftButton){
            leftButtonHeld=true;
    }
    if(event->button()==Qt::RightButton){
        lx = -1000;
        if(lightMoving){
            this->resetLightPos();
        } else {
            this->rotateBy[1]=0;
            this->rotateBy[0]=0;
            this->translateBy[1]=0;
            this->translateBy[0]=0;
            emit(yTransChange(translateBy[1]));
            emit(xTransChange(translateBy[0]));
            emit(yAngChange(rotateBy[1]));
            emit(xAngChange(rotateBy[0]));
        }
    }
    if(event->button()==Qt::MidButton){
        midButtonHeld=true;
    }

    updateGL();
}

void GLDisplayPanel::mouseReleaseEvent(QMouseEvent *event){
    lx=-1000;
    leftButtonHeld=false;
    midButtonHeld=false;
}

void GLDisplayPanel::mouseMoveEvent(QMouseEvent *event) {
    if(leftButtonHeld){
        if(lx==-1000){
            lx = event->x();
            ly = event->y();
        }

        if(lightMoving){
            lightPosX+=lx-event->x();
            lightPosY+=-ly+event->y();
        } else {
            this->rotateBy[1]+=(-lx+event->x())*0.5;
            this->rotateBy[0]+=(ly-event->y())*0.5;

            if(this->rotateBy[1]<0)this->rotateBy[1]=360+this->rotateBy[1];
            if(this->rotateBy[0]<0)this->rotateBy[0]=360+this->rotateBy[0];
            if(this->rotateBy[1]>=360)this->rotateBy[1]=this->rotateBy[1]-360;
            if(this->rotateBy[0]>=360)this->rotateBy[0]=this->rotateBy[0]-360;

            emit(yAngChange(rotateBy[1]));
            emit(xAngChange(rotateBy[0]));
        }

        lx = event->x();
        ly = event->y();

        //printf("%d, %d\n", event->x(), event->y());
        updateGL();
    }
    if(midButtonHeld){
        if(lx==-1000){
            lx = event->x();
            ly = event->y();
        }
        this->translateBy[0]+=(-lx+event->x())*0.15;
        this->translateBy[1]+=(ly-event->y())*0.15;

        emit(yTransChange(translateBy[1]));
        emit(xTransChange(translateBy[0]));

        lx = event->x();
        ly = event->y();

        //printf("%d, %d\n", event->x(), event->y());
        updateGL();
    }
}
void GLDisplayPanel::wheelEvent(QWheelEvent * event){

    if(holdingShift){
        depthShift+=event->delta()/100.0;
        if(depthShift<-(zExtrema[1]-zExtrema[0]))depthShift=-(zExtrema[1]-zExtrema[0]);
        if(depthShift>(zExtrema[1]-zExtrema[0]))depthShift=(zExtrema[1]-zExtrema[0]);
        emit(modDepthColor(100*depthShift/(zExtrema[1]-zExtrema[0])));
    } else if(lightMoving){
        lightPosZ+=event->delta()/50.0;
    } else {
        zoomAmt+=event->delta()/50.0;
        emit(zoomChange(zoomAmt));
    }
    updateGL();
}

void GLDisplayPanel::toggleShiftHold(bool b){
    holdingShift=b;
}

void GLDisplayPanel::modXAng(double v){
    rotateBy[0]=v;
    updateGL();
}

void GLDisplayPanel::modXTrans(double v){
    translateBy[0]=v;
    updateGL();
}

void GLDisplayPanel::modYTrans(double v){
    translateBy[1]=v;
    updateGL();
}

void GLDisplayPanel::modYAng(double v){
    rotateBy[1]=v;
    updateGL();
}
void GLDisplayPanel::modZoom(double v){
    zoomAmt=v;
    updateGL();
}
