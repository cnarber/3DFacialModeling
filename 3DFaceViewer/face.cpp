#include "face.h"

Face::Face()
{
    zExtrema[0]=zExtrema[1]=0;
    depthShift=0;
    useColored=false;
    edgeEnhanced=true;
    curvXDisp=false;
    curvYDisp=false;
    curvMagDisp=false;
    maxCurvatureX=maxCurvatureY=0;
}


void Face::loadFace(QString loadPath){
    //QString loadPath=facePath+"face"+QString::number(faceNumber)+"/cara"+QString::number(faceNumber)+"_frontal1.wrl";
    //if(faceNumber<10)loadPath=facePath+"face0"+QString::number(faceNumber)+"/cara"+QString::number(faceNumber)+"_frontal1.wrl";

    //clear current array:
    for(int i=0; i<points.count();i++){
        FacePoint* fp = points.at(i);
        delete fp;
    }
    points.clear();

    QFile file(loadPath);
    file.open(QIODevice::ReadOnly);

    QTextStream in(&file);
    QString line = in.readLine().trimmed();
    int storing=0;
    double min[3];
    double max[3];
    max[0]=-9999;
    int count=0;
    while(!in.atEnd()) {
        if(line=="point [") storing=1;
        else if(storing==1 && line!="]"){
            line=line.replace(",","");
            QStringList  fields = line.split(" ");
            double x = fields[0].toDouble();
            double y = fields[1].toDouble();
            double z = fields[2].toDouble();
            if(max[0]==-9999){
                min[0]=x; min[1]=y; min[2]=z;
                max[0]=x; max[1]=y; max[2]=z;
            }
            if(max[0]<x)max[0]=x;
            if(max[1]<y)max[1]=y;
            if(max[2]<z)max[2]=z;
            if(min[0]>x)min[0]=x;
            if(min[1]>y)min[1]=y;
            if(min[2]>z)min[2]=z;
            count++;
        } else if(line=="coordIndex [")  storing=2;
        else if(storing==2 && line!="]"){
            //no-op
        } else
            storing=0;

        line = in.readLine().trimmed();
    }
    double ratio=max[0]-min[0];
    if(max[1]-min[1]>ratio)ratio=max[1]-min[1];
    if(max[2]-min[2]>ratio)ratio=max[2]-min[2];

    ratio/=30;

    double mins[3];
    double maxes[3];
    mins[0]=mins[1]=mins[2]=10000;
    maxes[0]=maxes[1]=maxes[2]=-10000;
    int indMaxZ=0;

    in.seek(0);
    line = in.readLine().trimmed();
    while(!in.atEnd()) {
        if(line=="point [") storing=1;
        else if(storing==1 && line!="]"){
            line=line.replace(",","");
            QStringList  fields = line.split(" ");

            double x = (fields[0].toDouble()-(max[0]+min[0])/2)/ratio;
            double y = (fields[1].toDouble()-(max[1]+min[1])/2)/ratio;
            double z = (fields[2].toDouble()-(max[2]+min[2])/2)/ratio;

            points.append(new FacePoint(points.count()));
            points.at(points.count()-1)->setPosition(x,y,z);

            if(maxes[2]<z){
                indMaxZ=points.count();
                maxes[2]=z;
            }
            for(int i=0; i<3; i++){
                if(mins[i]>points.at(points.count()-1)->getPos(i))  mins[i]=points.at(points.count()-1)->getPos(i);
                if(maxes[i]<points.at(points.count()-1)->getPos(i)) maxes[i]=points.at(points.count()-1)->getPos(i);
            }

        } else if(line=="coordIndex [")  storing=2;
        else if(storing==2 && line!="]"){
            line=line.replace(",","");
            QStringList  fields = line.split(" ");
            if(fields[0]!="-1" && fields[1]!="-1" && fields[2]!="-1" && fields[3]!="-1"){
                int ind1=fields[0].toInt();
                int ind2=fields[1].toInt();
                int ind3=fields[2].toInt();
                int ind4=fields[3].toInt();

                points.at(ind1)->setNorth(points.at(ind2));
                points.at(ind2)->setEast(points.at(ind3));
                points.at(ind3)->setSouth(points.at(ind4));
                points.at(ind4)->setWest(points.at(ind1));

                points.at(ind2)->setSouth(points.at(ind1));
                points.at(ind3)->setWest(points.at(ind2));
                points.at(ind4)->setNorth(points.at(ind3));
                points.at(ind1)->setEast(points.at(ind4));
            }
        } else
            storing=0;

        line = in.readLine().trimmed();
    }

    calcCurvature();

    zExtrema[0]=mins[2];
    zExtrema[1]=maxes[2];

    file.close();
}

void Face::setAlignValueAt(int ind, double x, double y, double z){
    alignPts[3*ind]=x;
    alignPts[3*ind+1]=y;
    alignPts[3*ind+2]=z;
}

void Face::align(){
    double eMidP[]={(alignPts[3]+alignPts[0])/2,(alignPts[4]+alignPts[1])/2,(alignPts[5]+alignPts[2])/2};

    double v3[]={alignPts[1]-alignPts[4],alignPts[3]-alignPts[0]};
    double v4[]={alignPts[3]-eMidP[0],alignPts[5]-eMidP[2]};
    double mag=sqrt(v4[0]*v4[0]+v4[1]*v4[1]);
    v4[0]=v4[0]/mag; v4[1]=v4[1]/mag;

    double ang3=acos(v4[0]);
    if(v4[1]<0)ang3=-ang3;

    mag=sqrt(v3[0]*v3[0]+v3[1]*v3[1]);
    v3[0]=v3[0]/mag;    v3[1]=v3[1]/mag;

    for(int i=0; i<points.count(); i++){
        double nx=points.at(i)->getX()-eMidP[0];
        double ny=points.at(i)->getY()-eMidP[1];
        double nz=points.at(i)->getZ()-eMidP[2];
        double c=cos(ang3);
        double C=1-c;
        double s=sin(ang3);
        double x = (v3[0]*v3[0]*C+c)*nx + v3[0]*v3[1]*C*ny     + v3[1]*s*nz    + eMidP[0];
        double y = (v3[0]*v3[1]*C)*nx   + (v3[1]*v3[1]*C+c)*ny + (-v3[0]*s)*nz + eMidP[1];
        double z = (-v3[1]*s)*nx        + v3[0]*s*ny           + c*nz          + eMidP[2];
        points.at(i)->setPosition(x,y,z);
    }

    for(int i=0; i<3; i++){
        double nx=alignPts[3*i]-eMidP[0];
        double ny=alignPts[3*i+1]-eMidP[1];
        double nz=alignPts[3*i+2]-eMidP[2];
        double c=cos(ang3);
        double C=1-c;
        double s=sin(ang3);
        alignPts[3*i]=(v3[0]*v3[0]*C+c)*nx + v3[0]*v3[1]*C*ny     + v3[1]*s*nz    + eMidP[0];
        alignPts[3*i+1]=(v3[0]*v3[1]*C)*nx   + (v3[1]*v3[1]*C+c)*ny + (-v3[0]*s)*nz + eMidP[1];
        alignPts[3*i+2]=(-v3[1]*s)*nx        + v3[0]*s*ny           + c*nz          + eMidP[2];
    }

    double v1[]={alignPts[3]-alignPts[0],alignPts[4]-alignPts[1]};
    mag=sqrt(v1[0]*v1[0]+v1[1]*v1[1]);
    double dot=v1[0]/mag;
    double ang1=acos(dot);
    if(v1[1]>0)ang1=-ang1;

    eMidP[0]=(alignPts[3]+alignPts[0])/2;
    eMidP[1]=(alignPts[4]+alignPts[1])/2;
    eMidP[2]=(alignPts[5]+alignPts[2])/2;

    double v2[]={eMidP[0]-alignPts[6],eMidP[1]-alignPts[7]};
    mag=sqrt(v2[0]*v2[0]+v2[1]*v2[1]);
    dot=v2[1]/mag;
    double ang2=acos(dot);
    if(v2[0]<0)ang2=-ang2;

    double avgAng = (ang1+ang2)/2;

    for(int i=0; i<points.count(); i++){
        double nx=points.at(i)->getX()-alignPts[6];
        double ny=points.at(i)->getY()-alignPts[7];
        points.at(i)->setPosition(nx*cos(avgAng)-ny*sin(avgAng)+alignPts[6],nx*sin(avgAng)+ny*cos(avgAng)+alignPts[7],points.at(i)->getZ());
    }

    for(int i=0; i<2; i++){
        double nx=alignPts[3*i]-alignPts[6];
        double ny=alignPts[3*i+1]-alignPts[7];
        alignPts[3*i]=nx*cos(avgAng)-ny*sin(avgAng)+alignPts[6];
        alignPts[3*i+1]=nx*sin(avgAng)+ny*cos(avgAng)+alignPts[7];
    }

    calcCurvature();
}


void Face::drawFace(){
    //3D Face from File
    glBegin(GL_QUADS);

    for(int i=0; i<points.count(); i++){
        if(points.at(i)->getEast()!=0 && points.at(i)->getSouth()!=0 && points.at(i)->getEast()->getSouth()!=0){
            FacePoint* fp4 = points.at(i);
            FacePoint* fp3 = points.at(i)->getEast();
            FacePoint* fp2 = points.at(i)->getEast()->getSouth();
            FacePoint* fp1 = points.at(i)->getSouth();

            double avgDepth = (fp1->getZ()+fp2->getZ()+fp3->getZ()+fp4->getZ())/4;
            double per=(avgDepth-zExtrema[0]-depthShift)/(zExtrema[1]-zExtrema[0]-depthShift);
            double color[3];
            if(useColored){
                if(depthShift<0)
                    per=(avgDepth-zExtrema[0]-depthShift)/(zExtrema[1]-zExtrema[0]);

                if(per>0.5){ //red-green
                    per=(per-0.5)/0.5;
                    color[0]=per;
                    color[1]=1-per;
                    color[2]=0;
                } else { //green-blue
                    per=per/0.5;
                    color[1]=per;
                    color[2]=1-per;
                    color[0]=0;
                }
            }
            if(!useColored)
                color[0]=color[1]=color[2]=per;

            double faceAngDiff=0;

            faceAngDiff += fp1->getU()*fp2->getU()+fp1->getV()*fp2->getV()+fp1->getW()*fp2->getW();
            faceAngDiff += fp1->getU()*fp3->getU()+fp1->getV()*fp3->getV()+fp1->getW()*fp3->getW();
            faceAngDiff += fp1->getU()*fp4->getU()+fp1->getV()*fp4->getV()+fp1->getW()*fp4->getW();

            faceAngDiff += fp2->getU()*fp3->getU()+fp2->getV()*fp3->getV()+fp2->getW()*fp3->getW();
            faceAngDiff += fp2->getU()*fp4->getU()+fp2->getV()*fp4->getV()+fp2->getW()*fp4->getW();

            faceAngDiff += fp3->getU()*fp4->getU()+fp3->getV()*fp4->getV()+fp3->getW()*fp4->getW();
            faceAngDiff/=6;

            if(depthShift<0)
                faceAngDiff=pow(faceAngDiff,5*depthShift/(zExtrema[1]-zExtrema[0])+1);
            else
                faceAngDiff=pow(faceAngDiff,(1+depthShift/(zExtrema[1]-zExtrema[0])));

            if(edgeEnhanced){
    //            color[0]=color[1]=color[2]=faceAngDiff;
                color[0]*=faceAngDiff;
                color[1]*=faceAngDiff;
                color[2]*=faceAngDiff;
            }

            /////////////////////////point 1
            glColor3f(color[0],color[1],color[2]);
            if(curvXDisp) {
                double curvatureVal=fp1->getCurvatureX()/maxCurvatureX;
                glColor3f(curvatureVal,curvatureVal,curvatureVal);
            }
            if(curvYDisp) {
                double curvatureVal=fp1->getCurvatureY()/maxCurvatureY;
                glColor3f(curvatureVal,curvatureVal,curvatureVal);
            }
            if(curvMagDisp) {
                double curvatureVal=(fp1->getCurvatureX()+fp1->getCurvatureY())/(maxCurvatureY+maxCurvatureX);
                glColor3f(curvatureVal,curvatureVal,curvatureVal);
            }
            //glColor3f(1,1,1);
            glVertex3f(fp1->getX(),fp1->getY(),fp1->getZ());


            /////////////////////////point 2
            glColor3f(color[0],color[1],color[2]);
            if(curvXDisp) {
                double curvatureVal=fp2->getCurvatureX()/maxCurvatureX;
                glColor3f(curvatureVal,curvatureVal,curvatureVal);
            }
            if(curvYDisp) {
                double curvatureVal=fp2->getCurvatureY()/maxCurvatureY;
                glColor3f(curvatureVal,curvatureVal,curvatureVal);
            }
            if(curvMagDisp) {
                double curvatureVal=(fp2->getCurvatureX()+fp2->getCurvatureY())/(maxCurvatureY+maxCurvatureX);
                glColor3f(curvatureVal,curvatureVal,curvatureVal);
            }
            //glColor3f(1,1,1);
            glVertex3f(fp2->getX(),fp2->getY(),fp2->getZ());


            ////////////////////////point 3
            glColor3f(color[0],color[1],color[2]);
            if(curvXDisp) {
                double curvatureVal=fp3->getCurvatureX()/maxCurvatureX;
                glColor3f(curvatureVal,curvatureVal,curvatureVal);
            }
            if(curvYDisp) {
                double curvatureVal=fp3->getCurvatureY()/maxCurvatureY;
                glColor3f(curvatureVal,curvatureVal,curvatureVal);
            }
            if(curvMagDisp) {
                double curvatureVal=(fp3->getCurvatureX()+fp3->getCurvatureY())/(maxCurvatureY+maxCurvatureX);
                glColor3f(curvatureVal,curvatureVal,curvatureVal);
            }
            //glColor3f(1,1,1);
            glVertex3f(fp3->getX(),fp3->getY(),fp3->getZ());


            ////////////////////////point 4
            glColor3f(color[0],color[1],color[2]);
            if(curvXDisp) {
                double curvatureVal=fp4->getCurvatureX()/maxCurvatureX;
                glColor3f(curvatureVal,curvatureVal,curvatureVal);
            }
            if(curvYDisp) {
                double curvatureVal=fp4->getCurvatureY()/maxCurvatureY;
                glColor3f(curvatureVal,curvatureVal,curvatureVal);
            }
            if(curvMagDisp) {
                double curvatureVal=(fp4->getCurvatureX()+fp4->getCurvatureY())/(maxCurvatureY+maxCurvatureX);
                glColor3f(curvatureVal,curvatureVal,curvatureVal);
            }
            //glColor3f(1,1,1);
            glVertex3f(fp4->getX(),fp4->getY(),fp4->getZ());
        }//end quad exists...
    }

    glEnd();
}


void Face::simplify(){
    QList<FacePoint*> npoints;

    QList<FacePoint*> toProcess;
    for(int i=0; i<points.length(); i++){
        points.at(i)->setSeen(false);
        points.at(i)->setTempID(-1);
    }
    if(points.length()>0) toProcess.push_back(points.at(points.length()/2));
    for(int i=1; i<points.length()/2; i++){
        int cIndex1 = points.length()/2 - i;
        int cIndex2 = points.length()/2 + i;
        if(cIndex1>=0) toProcess.push_back(points.at(cIndex1));
        if(cIndex2<points.length()) toProcess.push_back(points.at(cIndex2));
    }

    //toProcess running
    while(toProcess.count()!=0){
        if(!toProcess.at(0)->getSeen()){
            toProcess.at(0)->setSeen(true);
            FacePoint* fp = toProcess.at(0);
            toProcess.pop_front();
            FacePoint* fpTL = 0;
            FacePoint* fpTR = 0;
            FacePoint* fpBR = 0;
            FacePoint* fpBL = 0;

            //TODO process fp...
            if(fp->getNorth()!=0){
                fp->getNorth()->setSeen(true);
                if(fp->getNorth()->getWest()){
                    fpTL=fp->getNorth()->getWest();
                    fpTL->setSeen(true);
                }
                if(fp->getNorth()->getNorth()!=0 && !fp->getNorth()->getNorth()->getSeen())
                    toProcess.push_front(fp->getNorth()->getNorth());
            }
            if(fp->getEast()!=0){
                fp->getEast()->setSeen(true);
                if(fp->getEast()->getNorth()){
                    fpTR=fp->getEast()->getNorth();
                    fpTR->setSeen(true);
                }
                if(fp->getEast()->getEast()!=0 && !fp->getEast()->getEast()->getSeen())
                    toProcess.push_front(fp->getEast()->getEast());
            }
            if(fp->getSouth()!=0){
                fp->getSouth()->setSeen(true);
                if(fp->getSouth()->getEast()){
                    fpBR=fp->getSouth()->getEast();
                    fpBR->setSeen(true);
                }
                if(fp->getSouth()->getSouth()!=0 && !fp->getSouth()->getSouth()->getSeen())
                    toProcess.push_front(fp->getSouth()->getSouth());
            }
            if(fp->getWest()!=0){
                fp->getWest()->setSeen(true);
                if(fp->getWest()->getSouth()){
                    fpBL=fp->getWest()->getSouth();
                    fpBL->setSeen(true);
                }
                if(fp->getWest()->getWest()!=0 && !fp->getWest()->getWest()->getSeen())
                    toProcess.push_front(fp->getWest()->getWest());
            }

            if(fpTL!=0 && fpTR!=0 && fpBL!=0 && fpBR!=0){
                //add in links and points if need be.
                int fpTLIndex=fpTL->getTempID();
                int fpTRIndex=fpTR->getTempID();
                int fpBRIndex=fpBR->getTempID();
                int fpBLIndex=fpBL->getTempID();

                if(fpTLIndex==-1){
                    npoints.push_back(new FacePoint(fpTL->getID()));
                    fpTLIndex = npoints.length()-1;
                    npoints.at(fpTLIndex)->setPosition(fpTL->getX(),fpTL->getY(),fpTL->getZ());
                    fpTL->setTempID(fpTLIndex);
                }
                if(fpTRIndex==-1){
                    npoints.push_back(new FacePoint(fpTR->getID()));
                    fpTRIndex = npoints.length()-1;
                    npoints.at(fpTRIndex)->setPosition(fpTR->getX(),fpTR->getY(),fpTR->getZ());
                    fpTR->setTempID(fpTRIndex);
                }
                if(fpBRIndex==-1){
                    npoints.push_back(new FacePoint(fpBR->getID()));
                    fpBRIndex = npoints.length()-1;
                    npoints.at(fpBRIndex)->setPosition(fpBR->getX(),fpBR->getY(),fpBR->getZ());
                    fpBR->setTempID(fpBRIndex);
                }
                if(fpBLIndex==-1){
                    npoints.push_back(new FacePoint(fpBL->getID()));
                    fpBLIndex = npoints.length()-1;
                    npoints.at(fpBLIndex)->setPosition(fpBL->getX(),fpBL->getY(),fpBL->getZ());
                    fpBL->setTempID(fpBLIndex);
                }

                npoints.at(fpTLIndex)->setEast(npoints.at(fpTRIndex));
                npoints.at(fpTLIndex)->setSouth(npoints.at(fpBLIndex));

                npoints.at(fpTRIndex)->setWest(npoints.at(fpTLIndex));
                npoints.at(fpTRIndex)->setSouth(npoints.at(fpBRIndex));

                npoints.at(fpBRIndex)->setNorth(npoints.at(fpTRIndex));
                npoints.at(fpBRIndex)->setWest(npoints.at(fpBLIndex));

                npoints.at(fpBLIndex)->setNorth(npoints.at(fpTLIndex));
                npoints.at(fpBLIndex)->setEast(npoints.at(fpBRIndex));
            }
        } else {//end if seen, to avoid repeating
             toProcess.pop_front();
        }
    }//end processing loop

    for(int i=0; i<npoints.length(); i++){ //reset ids for new list
        npoints.at(i)->setID(i);
    }

    //ALL links set copy time!
    for(int i=0; i<points.length(); i++){
        FacePoint * fp = points.at(i);
        delete fp;
    }
    points.clear();
    points.append(npoints);
    npoints.clear();

    calcCurvature();
}




int Face::fpListContains(FacePoint*fp){
    return fpListContains(points,fp);
}

int Face::fpListContains(QList<FacePoint*> list, FacePoint*fp){
    for(int i=0; i<list.count(); i++){
        if(list.at(i)->getID()==fp->getID()) return i;
    }
    return -1;
}


//Taubin's smoothing
void Face::fullSmooth(double lambda, double mu, int steps){
    //60 steps, lambda .33, mu -.34
    for(int i=0; i<steps; i++){
        smoothAllPoints(lambda);
        smoothAllPoints(mu);
    }

    calcCurvature();
}

void Face::smoothAllPoints(double lambda){
    QList<FacePoint*> npoints;
    double vals[3];
    for(int i=0; i<points.count(); i++){
        points.at(i)->compSmoothed(lambda,&vals[0]);
        npoints.push_back(new FacePoint(i));
        npoints.at(npoints.count()-1)->setPosition(vals[0],vals[1],vals[2]);
    }
    //establish links
    for(int i=0; i<points.count(); i++){
        if(points.at(i)->getNorth()!=0){
            int nInd = points.at(i)->getNorth()->getID();
            npoints.at(i)->setNorth(npoints.at(nInd));
        }
        if(points.at(i)->getEast()!=0){
            int nInd = points.at(i)->getEast()->getID();
            npoints.at(i)->setEast(npoints.at(nInd));
        }
        if(points.at(i)->getSouth()!=0){
            int nInd = points.at(i)->getSouth()->getID();
            npoints.at(i)->setSouth(npoints.at(nInd));
        }
        if(points.at(i)->getWest()!=0){
            int nInd = points.at(i)->getWest()->getID();
            npoints.at(i)->setWest(npoints.at(nInd));
        }
    }
    for(int i=0; i<points.length(); i++){
        FacePoint * fp = points.at(i);
        delete fp;
    }
    points.clear();
    points.append(npoints);
    npoints.clear();
}

double Face::getApproxDepth(double x, double y, double z, int numSamps){
    int closestZInd[numSamps];
    double closestDist[numSamps];
    for(int i=0; i<numSamps; i++){
        closestZInd[i]=0;
        closestDist[i]=100000;
    }
    for(int j=0; j<points.count(); j++){
        double dist = sqrt((points.at(j)->getX()-x)*(points.at(j)->getX()-x)+(points.at(j)->getY()-y)*(points.at(j)->getY()-y));
        for(int i=0; i<numSamps; i++){
            if(dist<closestDist[i]){
                for(int k=numSamps-2; k>=i; k--){//shift distances to right
                    closestZInd[k+1]=closestZInd[k];
                    closestDist[k+1]=closestDist[k];
                }
                closestZInd[i]=j;
                closestDist[i]=dist;
                i=numSamps; //added to sorted distances...no need to continue checking distances
            }
        }
    }

    //All points in face scan checked, closest points and distances stored. Can do any kind of weighting for now just mean
    double dist = 0;
    int counter=0;
    for(int i=0; i<numSamps; i++){
        if(closestDist[i]<0.3){
            counter++;
            dist+=points.at(closestZInd[i])->getZ();
        }
    }
    if(counter==0){
        return z;
    }
    dist/=counter;
    return dist;
}

void Face::calcCurvature(){
    for(int i=0; i<points.count(); i++){
        points.at(i)->recalcVertNorms();
    }
    for(int i=0; i<points.count(); i++){
        points.at(i)->recalcCurvature();
        double cx = points.at(i)->getCurvatureX();
        double cy = points.at(i)->getCurvatureY();
        if(cx>maxCurvatureX || i==0)
            maxCurvatureX=cx;
        if(cy>maxCurvatureY || i==0)
            maxCurvatureY=cy;
    }
}
