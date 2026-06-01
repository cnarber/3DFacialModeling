#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    dataForProjectsPath="/home/<home_dir>/Desktop/DataForProjects/";
    tempPGMFile="/home/<home_dir>/stasm3.1/data/tester.pgm";

    //Tweak Parameters
    smoothingPasses=1;
    FaceBufferAmt=4;
    extrusionAmount=100;
    displayBackground=true;
    displayMesh=false;
    displayBuffer=false;
    imgDirPath="";

    //Totals in Arrays
    numSurround=0;
    numCoords=0;
    edgesAllocated=0;
    pointToDisplay=0;
    numEdges=0;
    numTris=0;

    //Non-allocated Arrays
    coords=0;
    FaceTri=0;
    surroundInds=0;
    FaceEdges=0;
    deviation=0;


    imgDirectory = "/home/<home_dir>/Desktop/facerec/data/2007demo2/subject_101/";
    startingBackgroundIndex=-1;
    mainImage=0;

    QDir dir(imgDirectory);
    dir.setFilter(QDir::Dirs | QDir::NoDotAndDotDot);
    QStringList filters;
    QFileInfoList fis = dir.entryInfoList(filters);

    for(int i=0; i<fis.length(); i++){
        ui->listWidget->addItem(fis.at(i).fileName());
        //printf("%s\n",fis.at(i).fileName().toAscii().constData());

    }
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::messageIn(QString msg){
    ui->statusBar->showMessage(msg,2000);
}

void MainWindow::changeBackgroundDisplay(bool isOn){
    displayBackground=isOn;
    ui->hyperspecWidget->toggleBackGround(displayBackground,startingBackgroundIndex);
        ui->hyperspecWidget->refreshRender();
}

void MainWindow::changeDisplayBuffer(bool isOn){
    displayBuffer=isOn;
    constructAndDisplay3DFace();
}

void MainWindow::changeDisplayMesh(bool isOn){
    displayMesh=isOn;
    constructAndDisplay3DFace();
}

void MainWindow::setExtrusion(double val){
    extrusionAmount=val;
    constructAndDisplay3DFace();
}

void MainWindow::setFaceBuffer(int val){
    FaceBufferAmt=val;
    constructAndDisplay3DFace();
}

void MainWindow::setSmoothingPasses(int val){
    smoothingPasses=val;
    constructAndDisplay3DFace();
}

void MainWindow::resizeEvent(QResizeEvent * event){
    QMainWindow::resizeEvent(event);
    if(mainImage!=0){
        int hyperWidth=ui->imageGBox->width()/2-1;
        if(hyperWidth>385) hyperWidth=385;
        ui->hyperspecWidget->setFixedWidth(hyperWidth);
        ui->hyperspecWidget->setFixedHeight((hyperWidth*mainImg.rows)/mainImg.cols);
    }
}

void MainWindow::loadSpecificImage(){
    fullImagePath = QFileDialog::getOpenFileName(this,"Load a Single Image",imgDirectory);
    QFileInfo imgInfo(fullImagePath);

    imgDirPath=imgInfo.absolutePath();

    if(mainImage!=0){
        cvReleaseImage(&mainImage);
        mainImg.release();
    }
    mainImage = cvLoadImage(fullImagePath.toAscii().begin(),CV_LOAD_IMAGE_GRAYSCALE);
    cvSaveImage(tempPGMFile.toAscii().begin(),mainImage);
    mainImg=Mat(mainImage);

    ui->hyperspecWidget->setTexture(mainImg);

    int hyperWidth=ui->imageGBox->width()/2-1;
    if(hyperWidth>385) hyperWidth=385;
    ui->hyperspecWidget->setFixedWidth(hyperWidth);
    ui->hyperspecWidget->setFixedHeight((hyperWidth*mainImg.rows)/mainImg.cols);

    // Generate STASM ... resize and redo...
    int maxXD=0;
    int maxYD=0;
    QFile file(imgDirPath+"/stasm_gen");
    file.open(QIODevice::WriteOnly);
    QTextStream writer(&file);

    RgbImage Img(tempPGMFile.toAscii().begin());       // read the image

    SHAPE StartShape;           // dummy arg for AsmSearch
    DET_PARAMS DetParams;       // dummy arg for AsmSearch
    double MeanTime;            // dummy arg for AsmSearch
    SHAPE Shape = AsmSearch(StartShape, DetParams, MeanTime, Img, tempPGMFile.toAscii().begin(),false,"/home/<home_dir>/stasm3.1/data/mu-68-1d.conf", "/home/<home_dir>/stasm3.1/data/mu-76-2d.conf","/home/<home_dir>/stasm3.1/data");
    if (Shape.nrows() == 0){
        printf("\nError: Cannot locate landmarks in %s\n", fullImagePath.toAscii().begin());
        return;
    }

    double x,y;
    GetPointCoords(x, y, 31, Shape);
    writer << (int)(x+Img.width/2) << " " << (int)(Img.height-y-Img.height/2);
    int centerX = (int)(x+Img.width/2);
    int centerY = (int)(Img.height-y-Img.height/2);

    GetPointCoords(x, y, 36, Shape);
    writer << " " <<(int)(x+Img.width/2)<< " " <<(int)(Img.height-y-Img.height/2);
    centerX += (int)(x+Img.width/2);
    centerY += (int)(Img.height-y-Img.height/2);

    GetPointCoords(x, y, 67, Shape);
    centerX += (int)(x+Img.width/2);
    centerY += (int)(Img.height-y-Img.height/2);
    centerX/=3;
    centerY/=3;

    for (int i=0; i<Shape.nrows()-8; i++){
        GetPointCoords(x, y, i, Shape);
        if(i%2==0) writer << "\n";
        else writer << " ";
        int nX = (int)(x+Img.width/2);
        int nY = (int)(Img.height-y-Img.height/2);
        writer << (int)(x+Img.width/2)<< " " << (int)(Img.height-y-Img.height/2);
        if(maxXD<abs(nX-centerX)) maxXD=abs(nX-centerX);
        if(maxYD<abs(nY-centerY)) maxYD=abs(nY-centerY);
    }

    maxYD=(int)(maxYD*1.5);
    int upper=centerY-maxYD;
    if(upper<0) upper=0;
    int lower = centerY+maxYD;
    if(lower>=mainImg.rows) lower = mainImg.rows-1;
    int distY=lower-upper;
    int distX = (256*distY)/388;
    int iX = centerX-distX/2;

    printf("%d,%d,%d,%d\n",iX,upper,distX,distY);


    if(iX<0){
        int diff = 388*iX/256;
        distX+=iX;
        upper-=diff;
        distY+=diff;
        iX=0;
    }

    if(distX+iX>=mainImg.cols){
        int dX = mainImg.cols-(distX+iX);
        int diff = 388*dX/256;
        distX+=dX;
        upper-=diff;
        distY+=diff;
    }

        printf("%d,%d,%d,%d\n",iX,upper,distX,distY);

       // return;


    file.close();

    cv::Rect myROI(iX,upper,distX,distY);

    cv::Mat cropped;
    cv::Mat(mainImg,myROI).copyTo(cropped);

    cv::Mat resized(388,256,CV_8UC1);
    cv::resize(cropped,resized,resized.size());

    QString cropname = imgDirPath+"/face.pgm";
    imwrite(cropname.toAscii().begin(),resized);

    QFile file3(imgDirPath+"/stasm_gen");
    file3.open(QIODevice::ReadOnly);
    QTextStream genReader(&file3);

    QFile file2(imgDirPath+"/stasm_coords");
    file2.open(QIODevice::WriteOnly);
    QTextStream writer2(&file2);


    while(!genReader.atEnd()){
        QStringList parts=genReader.readLine().split(" ");
        int x1 = parts[0].toInt();
        int y1 = parts[1].toInt();
        int x2 = parts[0].toInt();
        int y2 = parts[1].toInt();

        writer2 << (int)(x1-iX)*256/distX << " " << (int)(y1-upper)*388/distY;
        writer2 << " " <<(int)(x2-iX)*256/distX<< " " <<(int)(y2-upper)*388/distY <<"\n";
    }

    return;

//    GetPointCoords(x, y, 31, Shape);
//    writer2 << (int)(x-iX)*256/distX << " " << (int)(y-upper)*388/distY;

//    GetPointCoords(x, y, 36, Shape);
//    writer2 << " " <<(int)(x-iX)*256/distX<< " " <<(int)(y-upper)*388/distY;

//    for (int i=0; i<Shape.nrows()-8; i++){
//        GetPointCoords(x, y, i, Shape);
//        if(i%2==0) writer2 << "\n";
//        else writer2 << " ";
//        writer2 << (int)(x-iX)*256/distX<< " " << (int)(y-upper)*388/distY;
//    }

    file2.close();
    file3.close();

    constructAndDisplay3DFace();
}


void MainWindow::changeNoseThresh(int v){
    noseThresh=v;

    constructAndDisplay3DFace();
}

void MainWindow::constructAndDisplay3DFace(){
    QString val=imgDirPath;
    //CLEANING UP From Previous Passes
    ui->hyperspecWidget->removeFaceInfo();
    if(deviation!=0){
        delete[]deviation;
        deviation=0;
    }
    if(surroundInds!=0){
        delete[]surroundInds;
        surroundInds=0;
        numSurround=0;
    }
    if(coords!=0){
        delete[]coords;
        coords=0;
        numCoords=0;
    }
    if(FaceTri!=0){
        for(int i=0; i<numTris; i++)
            delete[] FaceTri[i];
        delete[]FaceTri;
        FaceTri=0;
        numTris=0;
    }
    if(FaceEdges!=0){
        for(int i=0; i<edgesAllocated; i++)
            delete[] FaceEdges[i];
        delete[]FaceEdges;
        FaceEdges=0;
        numEdges=edgesAllocated=0;
    }
    coords=new int[2500];
    surroundInds=new int[250];
    deviation=new double[2500];
    for(int i=0; i<2500; i++) deviation[i]=0;
    FaceTri=new int*[2500];
    FaceEdges=new int*[2500];
    //Done Clearing up Memory


    //////////////////////////////////////////////////////
    //
    // Read Generated STASM coordinates from file
    //
    //////////////////////////////////////////////////////

    //QFile file(val+"/stasm_coords");
    QFile file(val+"/stasm_gen");
    file.open(QIODevice::ReadOnly);

    QTextStream reader(&file);
    QString rline="";
    int count=0;
    while((rline=reader.readLine())!=NULL){
        QStringList parts = rline.split(" ");
        coords[2*count]=parts[0].toInt();
        coords[2*count+1]=parts[1].toInt();
        count++;
        coords[2*count]=parts[2].toInt();
        coords[2*count+1]=parts[3].toInt();
        count++;
    }
    numCoords=count;

 //  printf("\n%d\n",numCoords);

    file.close();

    //////////////////////////////////////////////////////
    //
    // Construct approximate for top of the head points, using lower jawline points
    // And Compute Mid Points for where top and bottom join up
    //
    //////////////////////////////////////////////////////

    //average first two cheek coords
    coords[2*3]=(coords[2*2]+coords[2*3])/2;
    coords[2*3+1]=(coords[2*2+1]+coords[2*3+1])/2;

    //average last two cheek coords
    coords[2*15]=(coords[2*15]+coords[2*16])/2;
    coords[2*15+1]=(coords[2*15+1]+coords[2*16+1])/2;

    double vnx=coords[2*15]-coords[2*3];
    double vny=coords[2*15+1]-coords[2*3+1];

    double mag=sqrt(vnx*vnx+vny*vny);
    vnx/=mag;
    vny/=mag;

    for(int i=4; i<16; i++){
        double v1x=coords[2*i]-coords[2*3];
        double v1y=coords[2*i+1]-coords[2*3+1];

        double dprod = v1x*vnx+v1y*vny;
        double vn2x=dprod*vnx;
        double vn2y=dprod*vny;

        //mirrored X,Y
        coords[2*numCoords]=(int)(2*vn2x-v1x+coords[2*3]);
        coords[2*numCoords+1]=(int)(2*vn2y-v1y+coords[2*3+1]);

        numCoords++;
    }


    //////////////////////////////////////////////////////
    //
    // Construct approximate for nose bridge/mid points
    //
    //////////////////////////////////////////////////////

    coords[2*numCoords]=(coords[2*40]+coords[2*46])/2;
    coords[2*numCoords+1]=(coords[2*40+1]+coords[2*46+1])/2;
    numCoords++;
    coords[2*numCoords]=(coords[2*39]+coords[2*47])/2;
    coords[2*numCoords+1]=(coords[2*39+1]+coords[2*47+1])/2;
    numCoords++;

    vnx = coords[166]-coords[164];
    vny = coords[167]-coords[165];
    mag=sqrt(vnx*vnx+vny*vny);
    vnx/=mag;
    vny/=mag;

    double dx = coords[166]-coords[78];
    double dy = coords[167]-coords[79];
    mag=sqrt(dx*dx+dy*dy);

    vnx*=mag;
    vny*=mag;

    coords[2*numCoords]=coords[2*(numCoords-1)]+vnx;
    coords[2*numCoords+1]=coords[2*(numCoords-1)+1]+vny;
    numCoords++;

    //////////////////////////////////////////////////////
    //
    // Construct approximate for mid eyebrow points
    //
    //////////////////////////////////////////////////////

    coords[2*numCoords]=(coords[2*24]+coords[2*28])/2;
    coords[2*numCoords+1]=(coords[2*24+1]+coords[2*28+1])/2;
    numCoords++;
    coords[2*numCoords]=(coords[2*25]+coords[2*27])/2;
    coords[2*numCoords+1]=(coords[2*25+1]+coords[2*27+1])/2;
    numCoords++;
    coords[2*numCoords]=(coords[2*21]+coords[2*19])/2;
    coords[2*numCoords+1]=(coords[2*21+1]+coords[2*19+1])/2;
    numCoords++;
    coords[2*numCoords]=(coords[2*22]+coords[2*18])/2;
    coords[2*numCoords+1]=(coords[2*22+1]+coords[2*18+1])/2;
    numCoords++;

    //////////////////////////////////////////////////////
    //
    // Full Face Point Model Constructed
    //
    //////////////////////////////////////////////////////

   // printf("\n%d\n",numCoords);

    //0 & 1 are pupil definitions
    //3-15 is cheek, 70-81 is top of the head
    //Define structure clockwise starting at 12 o'clock
    numSurround=0;
    for(int i=75; i<81; i++)
        surroundInds[numSurround++]=i;
    for(int i=15; i>2; i--)
        surroundInds[numSurround++]=i;
    for(int i=70; i<75; i++)
        surroundInds[numSurround++]=i;

    //17-22 is right eyebrow
    //23-28 is left eyebrow
    //29-32 is left eye (33 is center)
    //34-37 is right eye (38 is center)
    //39-47 is nose outline
    //50-61 is mouth outline
    //middle mouth. 62-64
    //nose arch/middle. 82-84
    //69 is nose tip
    //85,86 left eyebrow center
    //87,88 right eyebrow center

    double leye[]={0,0};
    double reye[]={0,0};
    for(int i=29; i<33;i++){
        leye[0]+=coords[2*i];
        leye[1]+=coords[2*i+1];
    }
    leye[0]/=4;
    leye[1]/=4;

    for(int i=34; i<38;i++){
        reye[0]+=coords[2*i];
        reye[1]+=coords[2*i+1];
    }
    reye[0]/=4;
    reye[1]/=4;

    double lmouth[]={0,0};
    double rmouth[]={0,0};

    for(int i=50; i<52;i++){
        lmouth[0]+=coords[2*i];
        lmouth[1]+=coords[2*i+1];
    }
    lmouth[0]+=coords[2*61];
    lmouth[1]+=coords[2*61+1];
    lmouth[0]/=3;
    lmouth[1]/=3;

    for(int i=55; i<58;i++){
        rmouth[0]+=coords[2*i];
        rmouth[1]+=coords[2*i+1];
    }
    rmouth[0]/=3;
    rmouth[1]/=3;

    //////////////////////////////////////////////////////
    //
    // Load Triangles from file to connect the above points
    //
    //////////////////////////////////////////////////////

    QFile file2(dataForProjectsPath+"stasmFaceTriangulationSmooth0.txt");
    file2.open(QIODevice::ReadOnly);

    for(int i=0; i<numTris; i++){
        delete [] FaceTri[i];
    }
    numTris=0;

    QTextStream reader2(&file2);
    QString rline2="";
    while((rline2=reader2.readLine())!=NULL){
        QStringList verts = rline2.split(",");
        FaceTri[numTris]=new int[3];
        FaceTri[numTris][0]=verts[0].toInt();
        FaceTri[numTris][1]=verts[1].toInt();
        FaceTri[numTris++][2]=verts[2].toInt();
    }


    QFile f2(dataForProjectsPath+"NormalizedSTASMCoords.txt");
    f2.open(QIODevice::WriteOnly);
    QTextStream outputStream(&f2);
    double ratioX=0;
    double ratioY=0;
    for(int i=0; i<numCoords; i++){
        double xD = abs(coords[2*i]-coords[2*69]);
        double yD = abs(coords[2*i+1]-coords[2*69+1]);
        if(xD>ratioX)ratioX=xD;
        if(yD>ratioY)ratioY=yD;
    }

    double midEye[] = {(coords[0]+coords[2])/2,(coords[1]+coords[3])/2};
    double rX=ratioX /sqrt((coords[0]-coords[2])*(coords[0]-coords[2])+(coords[1]-coords[3])*(coords[1]-coords[3]));
    double rY=ratioY / sqrt((midEye[0]-coords[2*69])*(midEye[0]-coords[2*69])+(midEye[1]-coords[2*69+1])*(midEye[1]-coords[2*69+1]));

    outputStream << rX << " " << rY << "\n";
    for(int i=0; i<numCoords; i++){
        outputStream << (coords[2*i]-coords[2*69])/ratioX << " " << (coords[2*i+1]-coords[2*69+1])/ratioY << "\n";
    }

    f2.close();

    /////////////////////////////////////////////////////////////////////////
    //
    // Do all smoothing here for additional triangulation, subdivide each triangle edge into 2 edges. creating a sierpinski style set of triangles within the one.
    //
    /////////////////////////////////////////////////////////////////////////

    for(int i=0; i<smoothingPasses; i++)
        subdivideTriangles();


   // printf("\n%d\n",numCoords);

    /////////////////////////////////////////////////////////////////////////
    //
    // Compute the ellipse surrounding the face
    //
    /////////////////////////////////////////////////////////////////////////

//    double meanX=0;
//    double meanY=0;

//    int centCoords[48];
//    count=0;

//    for(int i=3; i<16; i++){
//        cv::circle(mainImg,Point(coords[2*i],coords[2*i+1]),2,Scalar(0));
//        centCoords[count++]=coords[2*i];
//        centCoords[count++]=coords[2*i+1];
//        meanX+=coords[2*i];
//        meanY+=coords[2*i+1];
//    }
//    for(int i=70; i<81; i++){
//        cv::circle(mainImg,Point(coords[2*i],coords[2*i+1]),2,Scalar(0));
//        centCoords[count++]=coords[2*i];
//        centCoords[count++]=coords[2*i+1];
//        meanX+=coords[2*i];
//        meanY+=coords[2*i+1];
//    }
//    meanX/=24;
//    meanY/=24;

//    for(int i=0; i<24; i++){
//        centCoords[2*i]-=meanX;
//        centCoords[2*i+1]-=meanY;
//    }


//    double v11=0;
//    double v12=0;
//    double v22=0;

//    for(int i=0; i<24; i++){
//        v11+=(centCoords[2*i])*(centCoords[2*i]);
//        v12+=(centCoords[2*i])*(centCoords[2*i+1]);
//        v22+=(centCoords[2*i+1])*(centCoords[2*i+1]);
//    }

//    v11/=24;
//    v12/=24;
//    v22/=24;

//    double eigV1 = ((v11+v22)+sqrt(v11*v11-2*v11*v22+4*v12*v12+v22*v22))/2;
//    double eigV2 = ((v11+v22)-sqrt(v11*v11-2*v11*v22+4*v12*v12+v22*v22))/2;

//    double pc1[2]={-v12*(v22-eigV1)/(v11-eigV1)-v12,v11-eigV1};
//    double pc2[2]={v12*(v22-eigV2)/(v11-eigV2)-v12,-v11+eigV2};
//    mag=sqrt(pc1[0]*pc1[0]+pc1[1]*pc1[1]);
//    pc1[0]/=mag; pc1[1]/=mag;

//    mag=sqrt(pc2[0]*pc2[0]+pc2[1]*pc2[1]);
//    pc2[0]/=mag; pc2[1]/=mag;

//    double ang = acos(-pc1[1]);

//    double r1 = 0;
//    double r2 = 0;


//    for(int i=0; i<24; i++){
//        double nX=abs(cos(ang)*(centCoords[2*i]) - sin(ang)*(centCoords[2*i+1]));
//        double nY=abs(sin(ang)*(centCoords[2*i]) + cos(ang)*(centCoords[2*i+1]));

//        if(nX>r2)r2=nX;
//        if(nY>r1)r1=nY;
//    }

    //Render Ellipse

//    cv::RotatedRect rr(Point2f(meanX,meanY),Size2f(2*r2,2*r1),ang);
//    cv::ellipse(mainImg,rr,Scalar(0));


    /////////////////////////////////////////////////////////////////////////
    //
    // Output Coordinates for Face Deviation Computation
    //
    /////////////////////////////////////////////////////////////////////////

//        QFile f2("/home/<home_dir>/Desktop/STASMConfig.txt");
//        f2.open(QIODevice::WriteOnly);
//        QTextStream outputStream(&f2);

//        //OUTPUTTING BASE STASM POINTS XYAligned
//        //Subject_101-006 is perfectly rotated (-90 degrees)
//        double eyeMid[] = {(coords[0]+coords[2])/2,(coords[1]+coords[3])/2};
////        double v1[]={eyeMid[0]-coords[2*69],eyeMid[1]-coords[2*69+1]};
////        mag = sqrt(v1[0]*v1[0]+v1[1]*v1[1]);
////        v1[0]/=mag; v1[1]/=mag;
////        double a=atan2(v1[1],v1[0])/M_PI*180;
////        ui->statusBar->showMessage(QString::number(a));

//        double xSpan=0;
//        double ySpan=0;


//        for(int i=0; i<86; i++){
//            double xd=abs(coords[2*i]-coords[2*69]);
//            double yd=abs(coords[2*i+1]-coords[2*69+1]);
//            if(xd>xSpan)xSpan=xd;
//            if(yd>ySpan)ySpan=yd;
//        }

//        double yRatio = abs(eyeMid[1]-coords[2*69+1])/ySpan;
//        double xRatio = abs(coords[0]-coords[2])/xSpan;


//        outputStream <<xRatio <<","<<yRatio<<"\n";

//        for(int i=0; i<86; i++){
//            outputStream << (coords[2*i]-coords[2*69])/xSpan <<","<<(coords[2*i+1]-coords[2*69+1])/ySpan << "\n";
//        }


        //ui->statusBar->showMessage(QString::number(xRatio)+","+QString::number(yRatio));


//        double minIndX=10000;
//        double maxIndX=0;
//        double minIndY=10000;
//        double maxIndY=0;
//        for(int i=0; i<numCoords; i++){
//            if(coords[2*i]>maxIndX)maxIndX=coords[2*i];
//            if(coords[2*i+1]>maxIndY)maxIndY=coords[2*i+1];
//            if(coords[2*i]<minIndX)minIndX=coords[2*i];
//            if(coords[2*i+1]<minIndY)minIndY=coords[2*i+1];
//        }
//        outputStream << numCoords << "\n";
//        for(int i=0; i<numCoords; i++){
//            double x = (coords[2*i]-minIndX)/(maxIndX-minIndX);
//            double y = (coords[2*i+1]-minIndY)/(maxIndY-minIndY);
//            outputStream << x << "," << y << "\n";
//        }
//        outputStream << numTris << "\n";
//        for(int i=0; i<numTris; i++){
//            outputStream << FaceTri[i][0] << "," << FaceTri[i][1] << "," << FaceTri[i][2] << "\n";
//        }

      //  f2.close();


    /////////////////////////////////////////////////////////////////////////
    //
    // Load in Approximate Deviations for Face Points
    //
    /////////////////////////////////////////////////////////////////////////



    QFile devFile(dataForProjectsPath+"Deviations/GenDevs"+QString::number(smoothingPasses)+".txt");
    devFile.open(QIODevice::ReadOnly);

    QTextStream devStream(&devFile);

    count=0;
    while(!devStream.atEnd()) {
        deviation[count++]=extrusionAmount*devStream.readLine().toDouble();
    }


    devFile.close();


    /////////////////////////////////////////////////////////////////////////
    //
    // Create expanded border
    //
    /////////////////////////////////////////////////////////////////////////
    int startExpandedCoord=numCoords;
    int startExpandedTri=numTris;
    startingBackgroundIndex=startExpandedTri;

    coords[2*numCoords]=mainImg.cols/2;
    coords[2*numCoords+1]=0;
    numCoords++;
    coords[2*numCoords]=mainImg.cols-1; //top-right
    coords[2*numCoords+1]=0;
    numCoords++;
    coords[2*numCoords]=mainImg.cols-1;
    coords[2*numCoords+1]=mainImg.rows/2;
    numCoords++;
    coords[2*numCoords]=mainImg.cols-1; //bottom-right
    coords[2*numCoords+1]=mainImg.rows-1;
    numCoords++;
    coords[2*numCoords]=mainImg.cols/2;
    coords[2*numCoords+1]=mainImg.rows-1;
    numCoords++;
    coords[2*numCoords]=0;              //bottom-left
    coords[2*numCoords+1]=mainImg.rows-1;
    numCoords++;
    coords[2*numCoords]=0;
    coords[2*numCoords+1]=mainImg.rows/2;
    numCoords++;
    coords[2*numCoords]=0;              //top-left
    coords[2*numCoords+1]=0;
    numCoords++;


    double centroid[]={0,0};
    for(int i=0; i<numSurround; i++){
        centroid[0]+=coords[2*surroundInds[i]];
        centroid[1]+=coords[2*surroundInds[i]+1];
    }
    centroid[0]/=numSurround;    centroid[1]/=numSurround;
    int firstShift=0;
    int newCoord[]={0,0};
    int shift[]={0,0};
    for(int i=0; i<numSurround; i++){
        newCoord[0]=coords[2*surroundInds[i]];
        newCoord[1]=coords[2*surroundInds[i]+1];

        double mag=sqrt((newCoord[0]-centroid[0])*(newCoord[0]-centroid[0])+(newCoord[1]-centroid[1])*(newCoord[1]-centroid[1]));
        double ang=atan2((newCoord[1]-centroid[1])/mag,(newCoord[0]-centroid[0])/mag);
        if(ang<0)ang+=2*M_PI;
        shift[0]=shift[1]=0;
        if(ang<M_PI/8 || ang>15*M_PI/8){
            shift[0]=FaceBufferAmt;
            if(i!=0){
                FaceTri[numTris]=new int[3];
                FaceTri[numTris][0]=numCoords-1;
                FaceTri[numTris][1]=startExpandedCoord+2;
                FaceTri[numTris++][2]=numCoords;
            }else firstShift=2;
        } else if(ang<3*M_PI/8){
            shift[0]=FaceBufferAmt;
            shift[1]=FaceBufferAmt;
            if(i!=0){
                FaceTri[numTris]=new int[3];
                FaceTri[numTris][0]=numCoords-1;
                FaceTri[numTris][1]=startExpandedCoord+3;
                FaceTri[numTris++][2]=numCoords;
            }else firstShift=3;
        } else if(ang<5*M_PI/8){
            shift[1]=FaceBufferAmt;
            if(i!=0){
                FaceTri[numTris]=new int[3];
                FaceTri[numTris][0]=numCoords-1;
                FaceTri[numTris][1]=startExpandedCoord+4;
                FaceTri[numTris++][2]=numCoords;
            }else firstShift=4;
        } else if(ang<7*M_PI/8){
            shift[0]=-FaceBufferAmt;
            shift[1]=FaceBufferAmt;
            if(i!=0){
                FaceTri[numTris]=new int[3];
                FaceTri[numTris][0]=numCoords-1;
                FaceTri[numTris][1]=startExpandedCoord+5;
                FaceTri[numTris++][2]=numCoords;
            }else firstShift=5;
        }else if(ang<9*M_PI/8){
            shift[0]=-FaceBufferAmt;
            if(i!=0){
                FaceTri[numTris]=new int[3];
                FaceTri[numTris][0]=numCoords-1;
                FaceTri[numTris][1]=startExpandedCoord+6;
                FaceTri[numTris++][2]=numCoords;
            }else firstShift=6;
        }else if(ang<11*M_PI/8){
            shift[0]=-FaceBufferAmt;
            shift[1]=-FaceBufferAmt;
            if(i!=0){
                FaceTri[numTris]=new int[3];
                FaceTri[numTris][0]=numCoords-1;
                FaceTri[numTris][1]=startExpandedCoord+7;
                FaceTri[numTris++][2]=numCoords;
            }else firstShift=7;
        }else if(ang<13*M_PI/8){
            shift[1]=-FaceBufferAmt;
            if(i!=0){
                FaceTri[numTris]=new int[3];
                FaceTri[numTris][0]=numCoords-1;
                FaceTri[numTris][1]=startExpandedCoord;
                FaceTri[numTris++][2]=numCoords;
            }else firstShift=0;
        }else {
            shift[0]=FaceBufferAmt;
            shift[1]=-FaceBufferAmt;
            if(i!=0){
                FaceTri[numTris]=new int[3];
                FaceTri[numTris][0]=numCoords-1;
                FaceTri[numTris][1]=startExpandedCoord+1;
                FaceTri[numTris++][2]=numCoords;
            }else firstShift=1;
        }
        coords[2*numCoords]=newCoord[0]+shift[0];
        coords[2*numCoords+1]=newCoord[1]+shift[1];
        numCoords++;
    }
    FaceTri[numTris]=new int[3];
    FaceTri[numTris][0]=numCoords-1;
    FaceTri[numTris][1]=startExpandedCoord+firstShift;
    FaceTri[numTris++][2]=startExpandedCoord+8;

    //Add in corner triangles...
    int currNumTris=numTris;
    for(int i=startExpandedCoord+8; i<numCoords; i++){
        int triIn[]={-1,-1};
        int numTriIn = 0;
        for(int j=startExpandedTri; j<currNumTris; j++){//make sure not to check new ones
            if(FaceTri[j][0]==i || FaceTri[j][1]==i || FaceTri[j][2]==i){
                if(FaceTri[j][0]<startExpandedCoord+8) triIn[numTriIn++]=FaceTri[j][0];
                if(FaceTri[j][1]<startExpandedCoord+8) triIn[numTriIn++]=FaceTri[j][1];
                if(FaceTri[j][2]<startExpandedCoord+8) triIn[numTriIn++]=FaceTri[j][2];
            }
        }
        if(numTriIn==2 && (triIn[0]==0 || triIn[1]==0)){
            int minInd=triIn[0];
            int maxInd=triIn[1];
            if(triIn[1]<minInd){ minInd=triIn[1]; maxInd=triIn[0];}

            FaceTri[numTris]=new int[3];
            FaceTri[numTris][0]=maxInd;
            FaceTri[numTris][1]=minInd;
            FaceTri[numTris++][2]=i;
        } else if(numTriIn==2){
            int minInd=triIn[0];
            int maxInd=triIn[1];
            if(triIn[1]<minInd){ minInd=triIn[1]; maxInd=triIn[0];}

            FaceTri[numTris]=new int[3];
            FaceTri[numTris][0]=minInd;
            FaceTri[numTris][1]=maxInd;
            FaceTri[numTris++][2]=i;
        }
    }

    //Creating bridge from extruded face to background

    FaceTri[numTris]=new int[3];
    FaceTri[numTris][0]=startExpandedCoord+7+numSurround;
    FaceTri[numTris][1]=startExpandedCoord+8;
    FaceTri[numTris++][2]=surroundInds[numSurround-1];
    FaceTri[numTris]=new int[3];
    FaceTri[numTris][0]=startExpandedCoord+8;
    FaceTri[numTris][1]=surroundInds[0];
    FaceTri[numTris++][2]=surroundInds[numSurround-1];

    for(int i=1; i<numSurround; i++){
        int j=startExpandedCoord+8+i;

        FaceTri[numTris]=new int[3];
        FaceTri[numTris][0]=j-1;
        FaceTri[numTris][1]=j;
        FaceTri[numTris++][2]=surroundInds[i-1];

        FaceTri[numTris]=new int[3];
        FaceTri[numTris][0]=j;
        FaceTri[numTris][1]=surroundInds[i];
        FaceTri[numTris++][2]=surroundInds[i-1];
    }




    /////////////////////////////////////////////////////////////////////////
    //
    // Rendering Face Mesh, onto Flat Image, Reloading for new drawing
    //
    /////////////////////////////////////////////////////////////////////////

    if(mainImage!=0){
        cvReleaseImage(&mainImage);
        mainImg.release();
    }
    mainImage = cvLoadImage(fullImagePath.toAscii().begin(),CV_LOAD_IMAGE_GRAYSCALE);
    mainImg=Mat(mainImage);

//    QFile file3(val+"/stasm2");
//    file3.open(QIODevice::ReadOnly);

//    QTextStream reader3(&file3);
//    rline="";
//    count=0;
//    while((rline=reader3.readLine())!=NULL){
//        QStringList parts = rline.split(" ");
//        coords2[2*count]=parts[0].toInt();
//        coords2[2*count+1]=parts[1].toInt();
//        count++;
//        coords2[2*count]=parts[2].toInt();
//        coords2[2*count+1]=parts[3].toInt();
//        count++;
//    }
//    numCoords2=count;

//    file.close();

//    cv::circle(mainImg,Point(coords[2*pointToDisplay],coords[2*pointToDisplay+1]),3,Scalar(0),2);
//    cv::circle(mainImg,Point(coords2[2*pointToDisplay],coords2[2*pointToDisplay+1]),1,Scalar(255),2);




    if(displayBuffer){
        for(int i=startExpandedTri+numSurround*2; i<numTris; i++){
            int vinds[]={FaceTri[i][0],FaceTri[i][1],FaceTri[i][2]};
            cv::line(mainImg,Point(coords[2*vinds[0]],coords[2*vinds[0]+1]),Point(coords[2*vinds[1]],coords[2*vinds[1]+1]),Scalar(0));
            cv::line(mainImg,Point(coords[2*vinds[1]],coords[2*vinds[1]+1]),Point(coords[2*vinds[2]],coords[2*vinds[2]+1]),Scalar(0));
            cv::line(mainImg,Point(coords[2*vinds[2]],coords[2*vinds[2]+1]),Point(coords[2*vinds[0]],coords[2*vinds[0]+1]),Scalar(0));
        }
    }
    if(displayMesh){
        for(int i=0; i<startExpandedTri; i++){
            int vinds[]={FaceTri[i][0],FaceTri[i][1],FaceTri[i][2]};
            cv::line(mainImg,Point(coords[2*vinds[0]],coords[2*vinds[0]+1]),Point(coords[2*vinds[1]],coords[2*vinds[1]+1]),Scalar(0));
            cv::line(mainImg,Point(coords[2*vinds[1]],coords[2*vinds[1]+1]),Point(coords[2*vinds[2]],coords[2*vinds[2]+1]),Scalar(0));
            cv::line(mainImg,Point(coords[2*vinds[2]],coords[2*vinds[2]+1]),Point(coords[2*vinds[0]],coords[2*vinds[0]+1]),Scalar(0));
        }
    }

//    for(int i=0; i<numSurround; i++){
//        cv::circle(mainImg,Point(coords[2*surroundInds[i]],coords[2*surroundInds[i]+1]),2,Scalar(0));
//    }
//    for(int i=startExpandedCoord; i<numCoords; i++){
//        cv::circle(mainImg,Point(coords[2*i],coords[2*i+1]),2,Scalar(0));
//    }

//   printf("\n%d\n",numCoords);

    ui->hyperspecWidget->toggleBackGround(displayBackground,startingBackgroundIndex);
    ui->hyperspecWidget->setFaceInfo(coords,numCoords,FaceTri,numTris,deviation,surroundInds,numSurround);
    ui->hyperspecWidget->refreshRender();


    cv::Mat mainImg2;
    GaussianBlur(mainImg,mainImg2,cvSize(7,7),0);
    cv::Mat lapMat(3,5,CV_32F,cv::Scalar(0));
    lapMat.at<float>(0,0)=-1;
    lapMat.at<float>(1,0)=-2;
    lapMat.at<float>(2,0)=-1;

    lapMat.at<float>(0,1)=-2;
    lapMat.at<float>(1,1)=-4;
    lapMat.at<float>(2,1)=-2;

    lapMat.at<float>(0,3)=2;
    lapMat.at<float>(1,3)=4;
    lapMat.at<float>(2,3)=2;

    lapMat.at<float>(0,4)=1;
    lapMat.at<float>(1,4)=2;
    lapMat.at<float>(2,4)=1;

    cv::Mat lapOut;
    cv::filter2D(mainImg2,lapOut,CV_32F,lapMat);



    //Laplacian(mainImg2,lapMat,CV_32F,5);
    //convertScaleAbs(lapOut,lapOut);

    //mainImg=mainImg-(mainImg-mainImg3);
    cv::Mat gradX,gradY;
    cv::Scharr(mainImg,gradX,CV_32FC1,1,0);
   // GaussianBlur(gradX,gradX,cvSize(9,9),1.5);
    cv::Scharr(mainImg,gradY,CV_32FC1,0,1);
 //   GaussianBlur(gradY,gradY,cvSize(9,9),1.5);
    cv::Mat magMat = gradX.mul(gradX)+gradY.mul(gradY);
    cv::sqrt(magMat,magMat);




    cv::Mat res(mainImg.rows,mainImg.cols,CV_32FC1);
    for(int i=0; i<mainImg.cols; i++){
        for(int j=0; j<mainImg.rows; j++){
            res.at<float>(j,i)=0;
        }
    }

//    cv::circle(mainImg,Point(leye[0],leye[1]),3,Scalar(0));
//    cv::circle(mainImg,Point(reye[0],reye[1]),3,Scalar(0));
//    cv::circle(mainImg,Point(lmouth[0],lmouth[1]),3,Scalar(0));
//    cv::circle(mainImg,Point(rmouth[0],rmouth[1]),3,Scalar(0));

//    cv::circle(mainImg,Point(coords[2*69],coords[2*69+1]),3,Scalar(0));


    double nVec[] = {(reye[0]-leye[0]),(reye[1]-leye[1])};
    mag=sqrt(nVec[0]*nVec[0]+nVec[1]*nVec[1]);
    nVec[0]/=mag;
    nVec[1]/=mag;
    //printf("%f - %f",nVec[0],nVec[1]);
    double dAng=acos(nVec[0])/M_PI*180;
    ui->statusBar->showMessage(QString::number(dAng)+" "+QString::number(nVec[1]));
    cv::Mat rotImg;
    cv::Mat rotMat;
    if(nVec[1]<0)
        rotate(mainImg,-dAng,rotImg,rotMat);
    else
        rotate(mainImg,dAng,rotImg,rotMat);

    double nLEye[]={rotMat.at<double>(0,0)*leye[0]+rotMat.at<double>(0,1)*leye[1]+rotMat.at<double>(0,2),rotMat.at<double>(1,0)*leye[0]+rotMat.at<double>(1,1)*leye[1]+rotMat.at<double>(1,2)};
    double nREye[]={rotMat.at<double>(0,0)*reye[0]+rotMat.at<double>(0,1)*reye[1]+rotMat.at<double>(0,2),rotMat.at<double>(1,0)*reye[0]+rotMat.at<double>(1,1)*reye[1]+rotMat.at<double>(1,2)};


    double eyeDist = sqrt((nLEye[0]-nREye[0])*(nLEye[0]-nREye[0])+(nLEye[1]-nREye[1])*(nLEye[1]-nREye[1]));
    double nEyeVec[]={nLEye[0]-nREye[0],nLEye[1]-nREye[1]};
    nEyeVec[0]/=eyeDist;
    nEyeVec[1]/=eyeDist;

    double faceExtremes[4]={nLEye[0]-.75*eyeDist,nLEye[1]-1.618*eyeDist,nREye[0]+.75*eyeDist,nLEye[1]+1.618*eyeDist};
    if(faceExtremes[0]<0)faceExtremes[0]=0;
    if(faceExtremes[1]<0)faceExtremes[1]=0;
    if(faceExtremes[2]>=rotImg.cols)faceExtremes[2]=rotImg.cols-1;
    if(faceExtremes[3]>=rotImg.rows)faceExtremes[3]=rotImg.rows-1;

    cv::Mat faceImg = cvCreateMat(faceExtremes[3]-faceExtremes[1],faceExtremes[2]-faceExtremes[0],CV_32FC1);
   // cv::Mat faceEq = cvCreateMat(faceExtremes[3]-faceExtremes[1],faceExtremes[2]-faceExtremes[0],CV_32FC1);
    cv::Rect faceROI=cv::Rect(faceExtremes[0],faceExtremes[1],faceImg.cols,faceImg.rows);
    cv::Mat faceSmall=rotImg(faceROI);
    faceSmall.copyTo(faceImg);
    double mxVal,mnVal;
    minMaxLoc(faceImg,&mnVal,&mxVal); //Find Max value for scaling to display

//    printf("%f , %f\n",mxVal,mnVal);
    double histCount[256];
    for(int i=0; i<256; i++)histCount[i]=0;
    for(int i=0; i<faceImg.rows; i++)
        for(int j=0; j<faceImg.cols; j++){
            int c=(int)faceImg.at<uchar>(i,j);
            histCount[c]++;
        }

    for(int i=0; i<256; i++){
       histCount[i]/=faceImg.cols*faceImg.rows;
    }

    int amtClip = 5;

    double amtClippedF=0;
    double amtClippedS;
    for(int i=0; i<amtClip; i++) amtClippedF+=histCount[i];
    amtClippedS=amtClippedF;
    for(int i=256-amtClip; i<256; i++) amtClippedF+=histCount[i];

    for(int i=1; i<256; i++){
       histCount[i]+=histCount[i-1];
    }

    for(int i=0; i<faceImg.rows; i++)
        for(int j=0; j<faceImg.cols; j++){
            int c=(int)faceImg.at<uchar>(i,j);
            if(c<amtClip) faceImg.at<uchar>(i,j)=0;
            else if(c>=256-amtClip) faceImg.at<uchar>(i,j)=255;
            else{
                faceImg.at<uchar>(i,j)=255*(histCount[c]-amtClippedS)/(1-amtClippedF);
            }
        }

    //printf("%f\n",histCount[30]);

//    cv::line(rotImg,Point(nLEye[0],nLEye[1]+eyeDist*1.618),Point(nREye[0],nREye[1]+eyeDist*1.618),Scalar(0),1);
//    cv::line(rotImg,Point(nLEye[0],nLEye[1]+eyeDist*1.618-eyeDist/1.618),Point(nREye[0],nREye[1]+eyeDist*1.618-eyeDist/1.618),Scalar(0),1);
//    cv::line(rotImg,Point(nLEye[0],nLEye[1]+eyeDist*.618),Point(nREye[0],nREye[1]+eyeDist*.618),Scalar(0),1);
//    cv::line(rotImg,Point(nLEye[0],nLEye[1]+eyeDist*.618),Point(nREye[0],nREye[1]+eyeDist*.618),Scalar(0),1);
//    cv::line(rotImg,Point(nLEye[0],nLEye[1]),Point(nREye[0],nREye[1]),Scalar(0),1);

//    cv::line(rotImg,Point((nLEye[0]+nREye[0])/2,(nLEye[1]+nREye[1])/2),Point((nLEye[0]+nREye[0])/2,(nLEye[1]+nREye[1])/2+eyeDist*1.618),Scalar(0),1);



    cv::Mat gradHoriX;
    cv::Scharr(faceImg,gradHoriX,CV_32FC1,0,1);
 //   cv::convertScaleAbs(gradHoriX,gradHoriX,1);
  //  minMaxLoc(gradHoriX,&mnVal,&mxVal); //Find Max value for scaling to display
   // gradHoriX=(gradHoriX-mnVal);

    cv::Mat gradVertY;
    cv::Scharr(faceImg,gradVertY,CV_32FC1,1,0);
  //  cv::convertScaleAbs(gradVertY,gradVertY,1);
 //   minMaxLoc(gradVertY,&mnVal,&mxVal); //Find Max value for scaling to display
   // gradVertY=(gradVertY-mnVal);


    cv::Mat gradAngs=cvCreateMat(gradVertY.rows,gradVertY.cols,CV_32FC1);
    cv::Mat gradMags=cvCreateMat(gradVertY.rows,gradVertY.cols,CV_32FC1);
    for(int i=0; i<gradAngs.rows;i++){
        for(int j=0; j<gradAngs.cols;j++){
            gradAngs.at<float>(i,j)=atan2((int)gradVertY.at<uchar>(i,j),(int)gradHoriX.at<uchar>(i,j));
            gradMags.at<float>(i,j)=sqrt(gradVertY.at<float>(i,j)*gradVertY.at<float>(i,j)+gradHoriX.at<float>(i,j)*gradHoriX.at<float>(i,j));
        }
    }


    int centerEyes[]={(nLEye[0]+nREye[0])/2-faceExtremes[0],(nLEye[1]+nREye[1])/2-faceExtremes[1]};
    int y1 = (int)(nLEye[1]-faceExtremes[1]+.618*eyeDist);
    int minLoc=centerEyes[0]-eyeDist/2;
    if(minLoc<0)minLoc=0;

    int maxLoc=centerEyes[0]+eyeDist/2;
    if(maxLoc>=gradAngs.cols)maxLoc=gradAngs.cols-1;

    printf("\n\n");


    double angs[maxLoc-minLoc+1];
    double maxV=0;
    double minV=999999;

    for(int x1=minLoc; x1<=maxLoc; x1++){

        double angD=0;

        if(x1==centerEyes[0]){

        } else{
            int error=(y1-centerEyes[1])/2;
            int deltaX = abs(x1-centerEyes[0]);
            int deltaY = y1-centerEyes[1];

            int step = 1;
            if(x1<centerEyes[0]) step=-1;
            int x=centerEyes[0];
            for(int y=centerEyes[1]; y<y1; y++){
                //cv::circle(gradHoriX,Point(x,y),1,Scalar(512));
                angD+=gradHoriX.at<float>(y,x);
                error=error-deltaX;
                if(error<0){
                    x=x+step;
                    error=error+deltaY;
                }
            }

//            error=(y1-centerEyes[1])/2;
//            double avgAng=angD/(y1-centerEyes[1]);
//            angD=0;
//            x=centerEyes[0];
//            for(int y=centerEyes[1]; y<y1; y++){
//                //cv::circle(gradHoriX,Point(x,y),1,Scalar(512));
//                angD+=(gradHoriX.at<float>(y,x)-avgAng)*(gradHoriX.at<float>(y,x)-avgAng);
//                error=error-deltaX;
//                if(error<0){
//                    x=x+step;
//                    error=error+deltaY;
//                }
//            }
            angD=sqrt(angD);
            if(angD>maxV)maxV=angD;
            if(angD<minV)minV=angD;
            angs[x1-minLoc]=angD;
            //printf("%f,",/*atan2(x1-centerEyes[0],y1-centerEyes[1])/M_PI*180,*/sqrt(angD));


        }
    }

   // printf("%f %f\n",maxV,minV);
    int distanceV=maxLoc-minLoc+1;
    cv::Mat plotVar(distanceV,maxLoc-minLoc+1,CV_8UC1,Scalar(0));
    for(int i=1; i<maxLoc-minLoc+1;i++){
       // printf(":%f",(1-(angs[i-1]-minV)/(maxV-minV)));
        cv::line(plotVar,Point(i-1,(1-(angs[i-1]-minV)/(maxV-minV))*distanceV),Point(i,(1-(angs[i]-minV)/(maxV-minV))*distanceV),Scalar(255));
    }















    cv::circle(gradAngs,Point(centerEyes[0],centerEyes[1]),3,Scalar(6),2);

    int xLoc=centerEyes[0];
    int noseHalf=(int)(eyeDist/2);

    for(int i=centerEyes[1]; i<gradAngs.rows; i++){
        double scale1=0;
        double scale2=0;
        int minLoc=xLoc-noseHalf;
        if(minLoc<0)minLoc=0;

        int maxLoc=xLoc+noseHalf;
        if(maxLoc>=gradAngs.cols)maxLoc=gradAngs.cols-1;
        double w=noseHalf;
        double totalW=0;
        for(int j=xLoc; j>minLoc; j--){
            scale1+=w*gradHoriX.at<float>(i,j);
            totalW+=w;
            w--;
        }
        w=noseHalf;
        for(int j=xLoc; j<maxLoc; j++){
            scale2+=w*gradHoriX.at<float>(i,j);
            totalW+=w;
            w--;
        }
        float dir=(scale1+scale2)/totalW;
     //   printf("%f - %f : %f\n",scale1,scale2,dir);
        cv::line(faceImg,Point(xLoc,i-1),Point(xLoc,i),Scalar(255));
        if(dir<-noseThresh) xLoc--;
        if(dir>noseThresh) xLoc++;
    }





    cv::Mat gradAngsP=cvCreateMat(gradVertY.rows,gradVertY.cols,CV_32FC1);


    cv::line(gradHoriX,Point(nLEye[0],nLEye[1]+eyeDist*1.618),Point(nREye[0],nREye[1]+eyeDist*1.618),Scalar(mxVal),1);
    cv::line(gradHoriX,Point(nLEye[0],nLEye[1]+eyeDist*1.618-eyeDist/1.618),Point(nREye[0],nREye[1]+eyeDist*1.618-eyeDist/1.618),Scalar(mxVal),1);
    cv::line(gradHoriX,Point(nLEye[0],nLEye[1]+eyeDist*.618),Point(nREye[0],nREye[1]+eyeDist*.618),Scalar(mxVal),1);
    cv::line(gradHoriX,Point(nLEye[0],nLEye[1]+eyeDist*.618),Point(nREye[0],nREye[1]+eyeDist*.618),Scalar(mxVal),1);
    cv::line(gradHoriX,Point(nLEye[0],nLEye[1]),Point(nREye[0],nREye[1]),Scalar(mxVal),1);

    cv::line(gradHoriX,Point((nLEye[0]+nREye[0])/2,(nLEye[1]+nREye[1])/2),Point((nLEye[0]+nREye[0])/2,(nLEye[1]+nREye[1])/2+eyeDist*1.618),Scalar(mxVal),1);



  //  cv::Mat nCEmat(gradHoriX.rows,gradHoriX.cols,CV_32FC1);
  //  cv::convertScaleAbs(gradHoriX-mnVal,nCEmat,1.0/(mxVal-mnVal));//converting to 0-1




    cv::Rect centROI=cv::Rect(nLEye[0],0,nREye[0]-nLEye[0],rotImg.rows);
    cv::Mat centSmall=rotImg(centROI);
    cv::Mat canEdges;

    cv::Mat canMat(5,3,CV_32F,cv::Scalar(0));
    canMat.at<float>(0,0)=-1;
    canMat.at<float>(0,1)=-2;
    canMat.at<float>(0,2)=-1;

    canMat.at<float>(1,0)=-2;
    canMat.at<float>(1,1)=-4;
    canMat.at<float>(1,2)=-2;

    canMat.at<float>(3,0)=2;
    canMat.at<float>(3,1)=4;
    canMat.at<float>(3,2)=2;

    canMat.at<float>(4,0)=1;
    canMat.at<float>(4,1)=2;
    canMat.at<float>(4,2)=1;

    cv::Mat smoothedHori;
    cv::filter2D(centSmall,smoothedHori,CV_32F,canMat);

 //double mxVal,mnVal;

//    Canny(centSmall,canEdges,30,50);

//    double mxVal,mnVal;
//    minMaxLoc(canEdges,&mnVal,&mxVal); //Find Max value for scaling to display
//    cv::Mat nCEmat(canEdges.rows,canEdges.cols,CV_8UC1);
//    cv::convertScaleAbs(canEdges-mnVal,nCEmat,255/(mxVal-mnVal));//converting to 8UC1


//    vector<Vec4i> lines;
//    HoughLinesP(nCEmat,lines,100,2*M_PI/180,10,10,5);

//    cv::Mat cDst;
//    cvtColor(canEdges,cDst,CV_GRAY2BGR);
//    for(int i=0; i<lines.size(); i++){
//        Vec4i l=lines[i];
//        cv::line(cDst,Point(l[0],l[1]),Point(l[2],l[3]),Scalar(0,0,255),3,CV_AA);
//    }



    //PrintMat(rotMat);
    //printf("l:%f, %f - r:%f, %f",nLEye[0],nLEye[1],nREye[0],nREye[1]);


    double nCenter[] = {(lmouth[0]+rmouth[0]+leye[0]+reye[0])/4,(lmouth[1]+rmouth[1]+leye[1]+reye[1])/4};






    int w = (reye[0]-leye[0])/4;

    int d=(3*(-leye[1]-reye[1]+lmouth[1]+rmouth[1]))/16;

   // printf("%d\n",d);

    cv::Rect roi = cv::Rect(nCenter[0]-w,(leye[1]+reye[1])/2,2*w,(3*(-(leye[1]+reye[1])/2+(lmouth[1]+rmouth[1])/2))/4);

    cv::Mat Smaller=lapOut(roi);
    cv::circle(lapOut,Point(nCenter[0],nCenter[1]),3,Scalar(100));

    cv::Mat lapCum(Smaller.rows,Smaller.cols,CV_32F,cv::Scalar(0));
    for(int j=0; j<Smaller.cols; j++)
        for(int i=0; i<Smaller.rows; i++){
            if(j==0){
                lapCum.at<float>(i,j)=Smaller.at<float>(i,j);
            } else {
                lapCum.at<float>(i,j)=lapCum.at<float>(i,j-1)+Smaller.at<float>(i,j);
            }
        }

    minMaxLoc(lapCum,&mnVal,&mxVal); //Find Max value for scaling to display

    //cv::Mat nmat(lapCum.rows,lapCum.cols,CV_32FC1);
    lapCum=lapCum-mnVal;
    //cv::convertScaleAbs(lapCum-mnVal,nmat,1.0/(mxVal-mnVal));
//nmat.copyTo(lapCum);

    cv::Mat costMap(Smaller.rows,Smaller.cols,CV_32F,cv::Scalar(0));
    costMap.at<float>(0,Smaller.cols/2)=lapCum.at<float>(0,Smaller.cols/2);
    for(int j=Smaller.cols/2-1; j>=0; j--)
        costMap.at<float>(0,j)=costMap.at<float>(0,j+1)+lapCum.at<float>(0,j);
    for(int j=Smaller.cols/2+1; j<Smaller.cols; j++)
        costMap.at<float>(0,j)=costMap.at<float>(0,j-1)+lapCum.at<float>(0,j);

    for(int i=1;i<Smaller.rows; i++){
        costMap.at<float>(i,Smaller.cols/2)=costMap.at<float>(i-1,Smaller.cols/2)+lapCum.at<float>(i,Smaller.cols/2);
        for(int j=Smaller.cols/2-1; j>=0; j--){
            double v1 = costMap.at<float>(i,j+1)+lapCum.at<float>(i,j);
            double v2 = costMap.at<float>(i-1,j)+lapCum.at<float>(i,j);
            if(v1>v2)
                costMap.at<float>(i,j)=v1;
            else
                costMap.at<float>(i,j)=v2;
        }
        for(int j=Smaller.cols/2+1; j<Smaller.cols; j++){
            double v1 = costMap.at<float>(i,j-1)+lapCum.at<float>(i,j);
            double v2 = costMap.at<float>(i-1,j)+lapCum.at<float>(i,j);
            if(v1>v2)
                costMap.at<float>(i,j)=v1;
            else
                costMap.at<float>(i,j)=v2;
        }
    }

    int loc = (-(leye[1]+reye[1])/2+(lmouth[1]+rmouth[1])/2)/2;
    cv::Mat noseSideMap(Smaller.cols,Smaller.cols,CV_8U,cv::Scalar(125));
    maxV = costMap.at<float>(loc,0);
    minV = costMap.at<float>(loc,0);
    for(int i=0; i<Smaller.cols; i++){
        if(costMap.at<float>(loc,i)>maxV)maxV=costMap.at<float>(loc,i);
        if(costMap.at<float>(loc,i)<minV)minV=costMap.at<float>(loc,i);
    }
    for(int i=1; i<Smaller.cols; i++){
        cv::line(noseSideMap,Point(i-1,(Smaller.cols*(costMap.at<float>(loc,i-1)-minV))/(maxV-minV)),Point(i,(Smaller.cols*(costMap.at<float>(loc,i)-minV))/(maxV-minV)),Scalar(255));
    }
   // ui->statusBar->showMessage(QString::number((Smaller.cols*(costMap.at<float>(loc,0)-minV))/(maxV-minV)-(Smaller.cols*(costMap.at<float>(loc,Smaller.cols-1)-minV))/(maxV-minV)));

    QImage frame2 = MatToQImage(plotVar);
    ui->testerWidget->updateImage(frame2);




    //STOP: FINAL PROCESSING










    //cv::line(mainImg,Point((leye[0]+reye[0])/2,(leye[1]+reye[1])/2),Point((lmouth[0]+rmouth[0])/2,(lmouth[1]+rmouth[1])/2),Scalar(0));

    //cv::circle(magMat,Point(nCenter[0],nCenter[1]),3,Scalar(1000));

//GaussianBlur(magMat,magMat,cvSize(9,9),1.5);


    for(int j=0; j<mainImg.rows; j++){
        for(int i=0; i<mainImg.cols; i++){
           // printf("%d\n",(int)mainImg.at<uchar>(i,j));
        }
    }




    QImage frame = MatToQImage(mainImg);
    ui->colorWidget->updateImage(frame);
}


void MainWindow::SetImage(QString val){
    if(val=="") return;
    imgDirPath = imgDirectory+val;

    QString imgPath = imgDirPath+"/face.pgm";
    fullImagePath = imgPath;

    if(mainImage!=0){
        cvReleaseImage(&mainImage);
        mainImg.release();
    }
    mainImage = cvLoadImage(imgPath.toAscii().begin(),CV_LOAD_IMAGE_GRAYSCALE);
    cvSaveImage(tempPGMFile.toAscii().begin(),mainImage);
    mainImg=Mat(mainImage);

    ui->hyperspecWidget->setTexture(mainImg);

    int hyperWidth=ui->imageGBox->width()/2-1;
    if(hyperWidth>385) hyperWidth=385;
    ui->hyperspecWidget->setFixedWidth(hyperWidth);
    ui->hyperspecWidget->setFixedHeight((hyperWidth*mainImg.rows)/mainImg.cols);

    // Generate STASM
    QFile file(imgDirPath+"/stasm_gen");
    file.open(QIODevice::WriteOnly);
    QTextStream writer(&file);

    RgbImage Img(tempPGMFile.toAscii().begin());       // read the image

    SHAPE StartShape;           // dummy arg for AsmSearch
    DET_PARAMS DetParams;       // dummy arg for AsmSearch
    double MeanTime;            // dummy arg for AsmSearch
    SHAPE Shape = AsmSearch(StartShape, DetParams, MeanTime, Img, tempPGMFile.toAscii().begin(),false,"/home/<home_dir>/stasm3.1/data/mu-68-1d.conf", "/home/<home_dir>/stasm3.1/data/mu-76-2d.conf","/home/<home_dir>/stasm3.1/data");
    if (Shape.nrows() == 0){
        printf("\nError: Cannot locate landmarks in %s\n", imgPath.toAscii().begin());
        return;
    }

    double x,y;
    GetPointCoords(x, y, 31, Shape);
    writer << (int)(x+Img.width/2) << " " << (int)(Img.height-y-Img.height/2);

    GetPointCoords(x, y, 36, Shape);
    writer << " " <<(int)(x+Img.width/2)<< " " <<(int)(Img.height-y-Img.height/2);

    for (int i=0; i<Shape.nrows()-8; i++){
        GetPointCoords(x, y, i, Shape);
        if(i%2==0) writer << "\n";
        else writer << " ";
        writer << (int)(x+Img.width/2)<< " " << (int)(Img.height-y-Img.height/2);
    }

    file.close();


    constructAndDisplay3DFace();
}


void MainWindow::setPointToDisplay(int v){
    pointToDisplay=v;
    constructAndDisplay3DFace();
}

void MainWindow::subdivideTriangles(){

    //destroy and create edges
    for(int i=0; i<edgesAllocated; i++)
        delete[] FaceEdges[i];
    numEdges=0;
    edgesAllocated=0;

    int currNTri = numTris;
    for(int i=0; i<currNTri; i++){

        int p11 = std::min(FaceTri[i][0],FaceTri[i][1]);
        int p21 = std::max(FaceTri[i][0],FaceTri[i][1]);

        int p12 = std::min(FaceTri[i][1],FaceTri[i][2]);
        int p22 = std::max(FaceTri[i][1],FaceTri[i][2]);

        int p13 = std::min(FaceTri[i][2],FaceTri[i][0]);
        int p23 = std::max(FaceTri[i][2],FaceTri[i][0]);


        int tpt1[]={(coords[2*FaceTri[i][0]]+coords[2*FaceTri[i][1]])/2,(coords[2*FaceTri[i][0]+1]+coords[2*FaceTri[i][1]+1])/2};
        int tpt2[]={(coords[2*FaceTri[i][1]]+coords[2*FaceTri[i][2]])/2,(coords[2*FaceTri[i][1]+1]+coords[2*FaceTri[i][2]+1])/2};
        int tpt3[]={(coords[2*FaceTri[i][2]]+coords[2*FaceTri[i][0]])/2,(coords[2*FaceTri[i][2]+1]+coords[2*FaceTri[i][0]+1])/2};

        //P1
        int p1Ind=-1;
        for(int j=0; j<numEdges; j++){
            if(FaceEdges[j][0]==p11 && FaceEdges[j][1]==p21)
                p1Ind=j;
        }
        if(p1Ind!=-1){ //pop it
            int tempV=FaceEdges[p1Ind][2];
            numEdges--;
            FaceEdges[p1Ind][0]=FaceEdges[numEdges][0];
            FaceEdges[p1Ind][1]=FaceEdges[numEdges][1];
            FaceEdges[p1Ind][2]=FaceEdges[numEdges][2];
            p1Ind=tempV;
        } else { //add it
            if(edgesAllocated==numEdges){
                FaceEdges[numEdges]=new int[3];
                edgesAllocated++;
            }

            FaceEdges[numEdges][0]=p11; coords[2*numCoords]=tpt1[0];
            FaceEdges[numEdges][1]=p21; coords[2*numCoords+1]=tpt1[1];
            FaceEdges[numEdges][2]=p1Ind=numCoords;
            numEdges++;
            numCoords++;
        }

        //P2
        int p2Ind=-1;
        for(int j=0; j<numEdges; j++){
            if(FaceEdges[j][0]==p12 && FaceEdges[j][1]==p22)
                p2Ind=j;
        }
        if(p2Ind!=-1){ //pop it
            int tempV=FaceEdges[p2Ind][2];
            numEdges--;
            FaceEdges[p2Ind][0]=FaceEdges[numEdges][0];
            FaceEdges[p2Ind][1]=FaceEdges[numEdges][1];
            FaceEdges[p2Ind][2]=FaceEdges[numEdges][2];
            p2Ind=tempV;
        } else { //add it
            if(edgesAllocated==numEdges){
                FaceEdges[numEdges]=new int[3];
                edgesAllocated++;
            }
            FaceEdges[numEdges][0]=p12; coords[2*numCoords]=tpt2[0];
            FaceEdges[numEdges][1]=p22; coords[2*numCoords+1]=tpt2[1];
            FaceEdges[numEdges][2]=p2Ind=numCoords;
            numEdges++;
            numCoords++;
        }

        //P3
        int p3Ind=-1;
        for(int j=0; j<numEdges; j++){
            if(FaceEdges[j][0]==p13 && FaceEdges[j][1]==p23)
                p3Ind=j;
        }
        if(p3Ind!=-1){ //pop it
            int tempV=FaceEdges[p3Ind][2];
            numEdges--;
            FaceEdges[p3Ind][0]=FaceEdges[numEdges][0];
            FaceEdges[p3Ind][1]=FaceEdges[numEdges][1];
            FaceEdges[p3Ind][2]=FaceEdges[numEdges][2];
            p3Ind=tempV;
        } else { //add it
            if(edgesAllocated==numEdges){
                FaceEdges[numEdges]=new int[3];
                edgesAllocated++;
            }
            FaceEdges[numEdges][0]=p13; coords[2*numCoords]=tpt3[0];
            FaceEdges[numEdges][1]=p23; coords[2*numCoords+1]=tpt3[1];
            FaceEdges[numEdges][2]=p3Ind=numCoords;
            numEdges++;
            numCoords++;
        }

        int tempTri[] = {FaceTri[i][0],FaceTri[i][1],FaceTri[i][2]};
        FaceTri[i][0]=tempTri[0]; FaceTri[i][1]=p1Ind; FaceTri[i][2]=p3Ind;
        FaceTri[numTris]=new int[3]; FaceTri[numTris][0]=p1Ind; FaceTri[numTris][1]=tempTri[1]; FaceTri[numTris++][2]=p2Ind;
        FaceTri[numTris]=new int[3]; FaceTri[numTris][0]=p3Ind; FaceTri[numTris][1]=p2Ind; FaceTri[numTris++][2]=tempTri[2];
        FaceTri[numTris]=new int[3]; FaceTri[numTris][0]=p3Ind; FaceTri[numTris][1]=p1Ind; FaceTri[numTris++][2]=p2Ind;
    }

    //Outer Loop Will be doubled in numPoints
    //Shift each by 2 as in hotel problem
    for(int i=numSurround-1; i>0; i--){//0 doesn't need to move
        surroundInds[2*i]=surroundInds[i];
    }
    for(int i=1; i<numSurround; i++){
        int newPoint[2]={(coords[2*surroundInds[2*i]]+coords[2*surroundInds[2*(i-1)]])/2,(coords[2*surroundInds[2*i]+1]+coords[2*surroundInds[2*(i-1)]+1])/2};
        int coordInd=0;
        for(int j=0; j<numCoords; j++)
            if(newPoint[1]==coords[2*j+1] && newPoint[0]==coords[2*j]) {coordInd=j;j=numCoords;}
        //printf("%d,%d\n",newPoint[0],newPoint[1]);
        surroundInds[2*i-1]=coordInd;
    }
    int newPoint[2]={(coords[2*surroundInds[0]]+coords[2*surroundInds[2*(numSurround-1)]])/2,(coords[2*surroundInds[0]+1]+coords[2*surroundInds[2*(numSurround-1)]+1])/2};
    int coordInd=0;
    for(int j=0; j<numCoords; j++)
        if(newPoint[0]==coords[2*j] && newPoint[1]==coords[2*j+1]) {coordInd=j;j=numCoords;}
    surroundInds[2*numSurround-1]=coordInd;
    numSurround=2*numSurround;
}

void MainWindow::renderAllImages(){
    for(int i=0; i<ui->listWidget->count(); i++){
        ui->listWidget->setCurrentRow(i);
        this->SetImage(ui->listWidget->currentItem()->text());
        ui->hyperspecWidget->setImageSavePath(imgDirectory+ui->listWidget->currentItem()->text());
        ui->hyperspecWidget->saveImage();
    }

}

void MainWindow::changeWorkingDirectory(){
    this->imgDirectory=QFileDialog::getExistingDirectory(this,"Open Subject Directory",imgDirectory,QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
    if(imgDirectory=="/" || imgDirectory=="") return;
    imgDirectory+="/";
    QDir dir(imgDirectory);
    dir.setFilter(QDir::Dirs | QDir::NoDotAndDotDot);
    QStringList filters;
    QFileInfoList fis = dir.entryInfoList(filters);
    ui->listWidget->clear();
    for(int i=0; i<fis.length(); i++){
        ui->listWidget->addItem(fis.at(i).fileName());
        //printf("%s\n",fis.at(i).fileName().toAscii().constData());
    }
}


//cv::Mat MainWindow::rotateImage(const Mat input, double alpha, double beta, double gamma, double dx, double dy, double dz, double f)
//{

//    alpha = (alpha - 90.)*CV_PI/180.;
//    beta = (beta - 90.)*CV_PI/180.;
//    gamma = (gamma - 90.)*CV_PI/180.;
//    // get width and height for ease of use in matrices

//    double w = (double)input.cols;
//    double h = (double)input.rows;

//    cv::Mat output(w,h,input.type());


//    // Projection 2D -> 3D matrix

//    Mat A1 = (Mat_<double>(4,3) <<
//              1, 0, -w/2,
//              0, 1, -h/2,
//              0, 0,    0,
//              0, 0,    1);

//    // Rotation matrices around the X, Y, and Z axis

//    Mat RX = (Mat_<double>(4, 4) <<
//              1,          0,           0, 0,
//              0, cos(alpha), -sin(alpha), 0,
//              0, sin(alpha),  cos(alpha), 0,
//              0,          0,           0, 1);

//    Mat RY = (Mat_<double>(4, 4) <<
//              cos(beta), 0, -sin(beta), 0,
//              0, 1,          0, 0,
//              sin(beta), 0,  cos(beta), 0,
//              0, 0,          0, 1);

//    Mat RZ = (Mat_<double>(4, 4) <<
//              cos(gamma), -sin(gamma), 0, 0,
//              sin(gamma),  cos(gamma), 0, 0,
//              0,          0,           1, 0,
//              0,          0,           0, 1);

//    // Composed rotation matrix with (RX, RY, RZ)

//    Mat R = RX * RY * RZ;

//    // Translation matrix

//    Mat T = (Mat_<double>(4, 4) <<
//             1, 0, 0, dx,
//             0, 1, 0, dy,
//             0, 0, 1, dz,
//             0, 0, 0, 1);

//    // 3D -> 2D matrix

//    Mat A2 = (Mat_<double>(3,4) <<
//              f, 0, w/2, 0,
//              0, f, h/2, 0,
//              0, 0,   1, 0);

//    // Final transformation matrix

//    Mat trans =A1;//(T * (R * A1));

//    PrintMat(trans);

//    // Apply matrix transformation

//    warpPerspective(input, output, trans, input.size(),INTER_LINEAR, BORDER_CONSTANT);
//    return output;

//  }







