#include "mesh.h"

Mesh::Mesh()
{
    useColored=false;
    devAmount=0.1;
    showLPoints=true;
    showFaceNormals=false;
    selMPInd=-1;
    dataForProjectsPath="/home/<home_dir>/Desktop/DataForProjects/";
}


void Mesh::loadMesh(QString fullPath){
    QFile file(fullPath);
    file.open(QIODevice::ReadOnly);
    QTextStream instream(&file);

    //clear current arrays:
    for(int i=0; i<points.count();i++){
        MeshPoint* mp = points.at(i);
        delete mp;
    }
    points.clear();
    for(int i=0; i<tris.count();i++){
        MeshTri* mt = tris.at(i);
        delete mt;
    }
    tris.clear();

    numSmoothPasses = instream.readLine().toInt();

    while(!instream.atEnd()){
        QStringList parts=instream.readLine().split(",");

        points.push_back(new MeshPoint(points.length()));
        MeshPoint* mp = points.at(points.length()-1);

        mp->setPosition(parts[0].toDouble(), parts[1].toDouble(), parts[2].toDouble());
    }

    file.close();

    QFile fileEE(dataForProjectsPath+"enforced_edges-"+QString::number(numSmoothPasses)+".txt");
    fileEE.open(QIODevice::ReadOnly);

    QTextStream enfStream(&fileEE);

    QString line =enfStream.readLine();  //reading header

    while(!enfStream.atEnd()){
        QStringList parts=enfStream.readLine().split(",");
        if(parts[2].toInt()==0) //0 is surrounding face
            surroundPts.push_back(points.at(parts[0].toInt()));
    }

    fileEE.close();

    QFile fileTri(dataForProjectsPath+"stasmFaceTriangulationSmooth"+QString::number(numSmoothPasses)+".txt");
    fileTri.open(QIODevice::ReadOnly);

    QTextStream triStream(&fileTri);
    line="";
    while((line=triStream.readLine())!=NULL){
        QStringList verts = line.split(",");

        tris.push_back(new MeshTri());
        tris.at(tris.length()-1)->setP1(points.at(verts[0].toInt()));
        tris.at(tris.length()-1)->setP2(points.at(verts[1].toInt()));
        tris.at(tris.length()-1)->setP3(points.at(verts[2].toInt()));
    }

    fileTri.close();

    reCalcVertNorms();
}

void Mesh::reCalcVertNorms(){
    for(int i=0; i<points.length(); i++){
        points.at(i)->setNormal(0,0,0);
        points.at(i)->setNumTris(0);
    }

    for(int i=0; i<tris.length(); i++){
        tris.at(i)->recalcNorm();
        MeshPoint* p1=tris.at(i)->getP1();
        MeshPoint* p2=tris.at(i)->getP2();
        MeshPoint* p3=tris.at(i)->getP3();

        double u=tris.at(i)->getU();
        double v=tris.at(i)->getV();
        double w=tris.at(i)->getW();
        p1->setNormal(u+p1->getU(),v+p1->getV(),w+p1->getW());
        p2->setNormal(u+p2->getU(),v+p2->getV(),w+p2->getW());
        p3->setNormal(u+p3->getU(),v+p3->getV(),w+p3->getW());

        p1->setNumTris(p1->getNumTris()+1);
        p2->setNumTris(p2->getNumTris()+1);
        p3->setNumTris(p3->getNumTris()+1);
    }

    for(int i=0; i<points.length(); i++){
        double u = points.at(i)->getU()/points.at(i)->getNumTris();
        double v = points.at(i)->getV()/points.at(i)->getNumTris();
        double w = points.at(i)->getW()/points.at(i)->getNumTris();
        double mag = sqrt(u*u+v*v+w*w);
        u/=mag;v/=mag;w/=mag;

        points.at(i)->setNormal(u,v,w);
    }
}

void Mesh::saveMesh(QString meshSPath,QString normDevSPath){
    double min=10000;
    double max=-10000;

    QFile file(meshSPath);
    file.open(QIODevice::WriteOnly);

    QTextStream out(&file);
    out << numSmoothPasses << "\n";

    //modify alternative points 0,1,2,16,33,38,48,49,65,66,67,68,81
    double eyeCentroidx=(points.at(32)->getX()+points.at(31)->getX()+points.at(30)->getX()+points.at(29)->getX())/4;
    double eyeCentroidy=(points.at(32)->getY()+points.at(31)->getY()+points.at(30)->getY()+points.at(29)->getY())/4;
    double eyeCentroidz=(points.at(32)->getZ()+points.at(31)->getZ()+points.at(30)->getZ()+points.at(29)->getZ())/4;
    points.at(0)->setPosition(eyeCentroidx,eyeCentroidy,eyeCentroidz);
    points.at(33)->setPosition(eyeCentroidx,eyeCentroidy,eyeCentroidz);

    eyeCentroidx=(points.at(34)->getX()+points.at(35)->getX()+points.at(36)->getX()+points.at(37)->getX())/4;
    eyeCentroidy=(points.at(34)->getY()+points.at(35)->getY()+points.at(36)->getY()+points.at(37)->getY())/4;
    eyeCentroidz=(points.at(34)->getZ()+points.at(35)->getZ()+points.at(36)->getZ()+points.at(37)->getZ())/4;
    points.at(38)->setPosition(eyeCentroidx,eyeCentroidy,eyeCentroidz);
    points.at(1)->setPosition(eyeCentroidx,eyeCentroidy,eyeCentroidz);

    //face edge
    points.at(3)->copyTo(points.at(2));

    points.at(15)->copyTo(points.at(16));

    //nose
    double noseCentroidx=(points.at(43)->getX()+points.at(42)->getX()+points.at(69)->getX())/3;
    double noseCentroidy=(points.at(43)->getY()+points.at(42)->getY()+points.at(69)->getY())/3;
    double noseCentroidz=(points.at(43)->getZ()+points.at(42)->getZ()+points.at(69)->getZ())/3;

    points.at(48)->setPosition(noseCentroidx,noseCentroidy,noseCentroidz);

    noseCentroidx=(points.at(43)->getX()+points.at(44)->getX()+points.at(69)->getX())/3;
    noseCentroidy=(points.at(43)->getY()+points.at(44)->getY()+points.at(69)->getY())/3;
    noseCentroidz=(points.at(43)->getZ()+points.at(44)->getZ()+points.at(69)->getZ())/3;

    points.at(49)->setPosition(noseCentroidx,noseCentroidy,noseCentroidz);

    //mouth
    points.at(63)->copyTo(points.at(66));
    points.at(63)->copyTo(points.at(68));

    points.at(64)->copyTo(points.at(65));

    points.at(62)->copyTo(points.at(67));

    //random pt
    points.at(69)->copyTo(points.at(81));

    //Points cleaned outputing all points
    for(int i=0; i<points.count(); i++){
        out << points.at(i)->getX() << "," << points.at(i)->getY() << "," << points.at(i)->getZ() << "\n";
        if(points.at(i)->getZ()<min)min=points.at(i)->getZ();
        if(points.at(i)->getZ()>max)max=points.at(i)->getZ();
    }

    file.close();

    QFile file2(normDevSPath);
    file2.open(QIODevice::WriteOnly);

    QTextStream out2(&file2);
    for(int i=0; i<points.count(); i++){
        out2 << (points.at(i)->getZ()-min)/(max-min) << "\n";
    }

    file2.close();
}

void Mesh::drawNormals(){
    glBegin(GL_LINES); //FACE TRIANGLES
        glLineWidth(2);
        glColor3f(1,1,1);
        if(!useColored)
            glColor3f(0,0.3,1);

        if(showFaceNormals){
            for(int i=0; i<tris.count(); i++){
                MeshPoint * mp1=tris.at(i)->getP1();
                MeshPoint * mp2=tris.at(i)->getP2();
                MeshPoint * mp3=tris.at(i)->getP3();
                if(mp1!=0 && mp2!=0 && mp3!=0){
                    double x = (mp1->getX()+mp2->getX()+mp3->getX())/3;
                    double y = (mp1->getY()+mp2->getY()+mp3->getY())/3;
                    double z = (mp1->getZ()+mp2->getZ()+mp3->getZ())/3;

                    glVertex3f(x,y,z);
                    glVertex3f(x-tris.at(i)->getU(),y-tris.at(i)->getV(),z-tris.at(i)->getW());
                }
            }
        } else {
            for(int i=0; i<points.count(); i++){
                glVertex3f(points.at(i)->getX(),points.at(i)->getY(),points.at(i)->getZ());
                glVertex3f(points.at(i)->getX()-points.at(i)->getU(),points.at(i)->getY()-points.at(i)->getV(),points.at(i)->getZ()-points.at(i)->getW());
            }
        }
        glLineWidth(1);
    glEnd();
}

void Mesh::drawMesh(){
    if(showLPoints){
        glPointSize(3);
        glLineWidth(2);
        glBegin(GL_POINTS);
        glColor3f(1,1,1);
        if(!useColored)
            glColor3f(0,0.3,1);
        for(int i=0; i<points.count(); i++)
            glVertex3f(points.at(i)->getX()+devAmount*points.at(i)->getU(),points.at(i)->getY()+devAmount*points.at(i)->getV(),points.at(i)->getZ()+devAmount*points.at(i)->getW());
        glEnd();
        glPointSize(1);
        glLineWidth(1);
    }

    glBegin(GL_LINES); //FACE TRIANGLES
        glColor3f(1,1,1);
        if(!useColored)
            glColor3f(0,0.3,1);

        for(int i=0; i<tris.count(); i++){
            MeshPoint * mp1=tris.at(i)->getP1();
            MeshPoint * mp2=tris.at(i)->getP2();
            MeshPoint * mp3=tris.at(i)->getP3();

            if(mp1!=0 && mp2!=0 && mp3!=0){
                glVertex3f(mp1->getX()+devAmount*mp1->getU(),mp1->getY()+devAmount*mp1->getV(),mp1->getZ()+devAmount*mp1->getW());
                glVertex3f(mp2->getX()+devAmount*mp2->getU(),mp2->getY()+devAmount*mp2->getV(),mp2->getZ()+devAmount*mp2->getW());

                glVertex3f(mp2->getX()+devAmount*mp2->getU(),mp2->getY()+devAmount*mp2->getV(),mp2->getZ()+devAmount*mp2->getW());
                glVertex3f(mp3->getX()+devAmount*mp3->getU(),mp3->getY()+devAmount*mp3->getV(),mp3->getZ()+devAmount*mp3->getW());

                glVertex3f(mp3->getX()+devAmount*mp3->getU(),mp3->getY()+devAmount*mp3->getV(),mp3->getZ()+devAmount*mp3->getW());
                glVertex3f(mp1->getX()+devAmount*mp1->getU(),mp1->getY()+devAmount*mp1->getV(),mp1->getZ()+devAmount*mp1->getW());
            }
        }
        glEnd();

        glDisable(GL_DEPTH_TEST);

        if(selMPInd!=-1 && selMPInd<points.length()){
            MeshPoint* mp1 = points.at(selMPInd);
            glPointSize(6);
            glBegin(GL_POINTS);
                glVertex3f(mp1->getX()+devAmount*mp1->getU(),mp1->getY()+devAmount*mp1->getV(),mp1->getZ()+devAmount*mp1->getW());
            glEnd();

            glPointSize(3);
            glColor3f(1,0,0);
            glBegin(GL_POINTS);
                glVertex3f(mp1->getX()+(devAmount+0.01)*mp1->getU(),mp1->getY()+(devAmount+0.01)*mp1->getV(),mp1->getZ()+(devAmount+0.01)*mp1->getW());
            glEnd();
        }
}


void Mesh::drawSmoothMesh(){

        glDisable(GL_TEXTURE_2D);
        glShadeModel(GL_SMOOTH);

        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
        glEnable(GL_DEPTH_TEST);


    //    glDisable(GL_DEPTH_TEST);

        glBegin(GL_TRIANGLES); //FACE TRIANGLES
        glColor3f(1,1,1);

        for(int i=0; i<tris.count(); i++){
            MeshPoint * mp1=tris.at(i)->getP1();
            MeshPoint * mp2=tris.at(i)->getP2();
            MeshPoint * mp3=tris.at(i)->getP3();

            if(mp1!=0 && mp2!=0 && mp3!=0){
                glNormal3f(mp1->getU(),mp1->getV(),mp1->getW());
                glVertex3f(mp1->getX()+devAmount*mp1->getU(),mp1->getY()+devAmount*mp1->getV(),mp1->getZ()+devAmount*mp1->getW());

                glNormal3f(mp2->getU(),mp2->getV(),mp2->getW());
                glVertex3f(mp2->getX()+devAmount*mp2->getU(),mp2->getY()+devAmount*mp2->getV(),mp2->getZ()+devAmount*mp2->getW());

                glNormal3f(mp3->getU(),mp3->getV(),mp3->getW());
                glVertex3f(mp3->getX()+devAmount*mp3->getU(),mp3->getY()+devAmount*mp3->getV(),mp3->getZ()+devAmount*mp3->getW());
            }
        }
        glEnd();

        glDisable(GL_LIGHTING);
        glDisable(GL_LIGHT0);
      //  glDisable(GL_DEPTH_TEST);

        glEnable(GL_TEXTURE_2D);
        glShadeModel(GL_FLAT);

}
