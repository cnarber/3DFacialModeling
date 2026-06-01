#include <QtGui/QMouseEvent>
#include "gldisplaypanel.h"

GLDisplayPanel::GLDisplayPanel(QWidget *parent) : QGLWidget(parent) {
    setMouseTracking(true);
    rotateBy[1]=rotateBy[0]=0;
    this->translateBy[1]=0;
    this->translateBy[0]=0;
    nCoords=0;
    imgWidth=imgHeight=nTris=0;
    FramebufferName=0;
    saveFlag=0;
    displayBackgroundTris=true;
    BackTriStart=0;
    midButtonHeld=leftButtonHeld=false;
    lx=-1000;
    zoomAmt=0;
    compDepth=10;
    scale=1;
    texCoords=0;
    savePath=".";
    glassesModel = glmReadOBJ("/home/<home_dir>/Desktop/DataForProjects/glasses.obj");
    glmUnitize(glassesModel);
    glmScale(glassesModel,-100);
    modelDList = glmList(glassesModel, GLM_SMOOTH);
}

void GLDisplayPanel::initializeTextureCoords(){
    if(nCoords==0) return;
    if(texCoords!=0) delete [] texCoords;
    texCoords=new double[2*nCoords];
    for(int i=0; i<nCoords; i++){
//        double x,y,z;
//        gluProject(coords[2*i]/(double)imgWidth*this->width(),coords[2*i+1]/(double)imgHeight*this->height(),deviation[i]*this->width()/350.0,modelMat,projMat,viewVec,&x,&y,&z);
//        texCoords[2*i]=x/width();
//        texCoords[2*i+1]=y/height();
//        for(int j=0; j<numSurround; j++){
//            if(i==surroundInds[j]){
                texCoords[2*i]=coords[2*i]/(double)imgWidth;
                texCoords[2*i+1]=coords[2*i+1]/(double)imgHeight;
         //   }
    //    }
    }
}

void GLDisplayPanel::initializeGL() {
    glEnable(GL_TEXTURE_2D);
    glShadeModel(GL_FLAT);
    glDisable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);


      // glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//       glHint (GL_LINE_SMOOTH_HINT, GL_DONT_CARE);

    //glDisable(GL_COLOR_MATERIAL);
    glEnable(GL_BLEND);
    glEnable(GL_POLYGON_SMOOTH);
   // glPolygonMode( GL_FRONT_AND_BACK, GL_LINE );
   // glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glHint(GL_POLYGON_SMOOTH_HINT, GL_NICEST);
    glClearColor(0.5, 0.5, 0.5, 0);



    // The framebuffer, which regroups 0, 1, or more textures, and 0 or 1 depth buffer.
  //  glGenFramebuffersEXT(1, &FramebufferName);
   // glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, FramebufferName);


//    // The texture we're going to render to
//    glGenTextures(1, &renderedTexture);

//    // "Bind" the newly created texture : all future texture functions will modify this texture
//    glBindTexture(GL_TEXTURE_2D, renderedTexture);

//    // Give an empty image to OpenGL ( the last "0" )
//    glTexImage2D(GL_TEXTURE_2D, 0,GL_RGB, this->width(), this->height(), 0,GL_RGB, GL_UNSIGNED_BYTE, 0);

//    // Poor filtering. Needed !
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

//    // The depth buffer
//    glGenRenderbuffers(1, &depthrenderbuffer);
//    glBindRenderbuffer(GL_RENDERBUFFER, depthrenderbuffer);
//    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, this->width(), this->height());
//    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depthrenderbuffer);

//    // Set "renderedTexture" as our colour attachement #0
//    glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, renderedTexture, 0);

//    // Set the list of draw buffers.
//    GLenum DrawBuffers[2] = {GL_COLOR_ATTACHMENT0};
//    glDrawBuffers(1, DrawBuffers); // "1" is the size of DrawBuffers

    // Always check that our framebuffer is ok
    //if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)

   // file.close();
}

void GLDisplayPanel::resizeGL(int w, int h) {
    glViewport(0, 0, (GLsizei) w, (GLsizei) h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, (GLfloat) w/(GLfloat) h, 1.0, 1000000.0);

    glGetIntegerv(GL_VIEWPORT,viewVec);
    glGetDoublev(GL_PROJECTION_MATRIX,projMat);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();


    glPushMatrix();
    glTranslatef(0.0, 0.0, zoomAmt-(h/2.0)/0.57735026919);
    //glRotatef(180,1,0,0);
    glTranslated(-this->width()/2,-height()/2,0);
    glGetDoublev(GL_MODELVIEW_MATRIX,modelMat);
    glPopMatrix();
    initializeTextureCoords();
}

void GLDisplayPanel::refreshRender(){
    initializeTextureCoords();
    updateGL();
}

void GLDisplayPanel::setFaceInfo(int* Coords,int nC, int** FaceTri, int nT, double*devs,int*surrInds,int nSurround){
    this->coords=Coords;
    nCoords=nC;
    nTris=nT;
    tris=FaceTri;
    deviation=devs;
    surroundInds=surrInds;
    numSurround=nSurround;
    initializeTextureCoords();
}

void GLDisplayPanel::toggleBackGround(bool isOn,int bts){
    BackTriStart=bts;
    displayBackgroundTris=isOn;
}

void GLDisplayPanel::removeFaceInfo(){
    coords=0; //Just Dereference...as data is dealt with in MainWindow
    nCoords=0;
    nTris=0;
    tris=0;
    deviation=0;
}

void GLDisplayPanel::setTexture(cv::Mat texture_cv){
    if(texture[0]!=0) glDeleteTextures( 1, &texture[0] );
    glGenTextures(1, &texture[0]);                  // Create The Texture


    imgWidth=texture_cv.cols;
    imgHeight=texture_cv.rows;

    glBindTexture(GL_TEXTURE_2D, texture[0]);
    glTexParameterf(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glTexParameterf( GL_TEXTURE_2D, GL_TEXTURE_WRAP_S , GL_REPEAT );
    glTexParameterf( GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT );
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_DECAL);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, texture_cv.cols, texture_cv.rows, 0,GL_LUMINANCE, GL_UNSIGNED_BYTE, texture_cv.data);
}

void GLDisplayPanel::paintGL() {

    glViewport(0,0,this->width(),this->height()); // Render on the whole framebuffer, complete from the lower left corner to the upper right

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

glEnable(GL_TEXTURE_2D);
    glPushMatrix();
    glTranslatef(translateBy[0], translateBy[1], zoomAmt-(height()/2.0)/0.57735026919);
    glRotatef(rotateBy[0],1,0,0);
    glRotatef(180,1,0,0);
    glRotatef(rotateBy[1],0,1,0);
    //glRotatef(5,1,0,0);
    glTranslated(-this->width()/2,-height()/2,0);



    if(nCoords==0){
        glBegin(GL_QUADS);
        glTexCoord2d(1.0,1.0); glVertex3f(0, 0,0);
        glTexCoord2d(1.0,0.0); glVertex3f(0, this->height(),0);
        glTexCoord2d(0.0,0.0); glVertex3f(this->width(), this->height(),0);
        glTexCoord2d(0.0,1.0); glVertex3f(this->width(), 0,0);
        glEnd();
    } else {
        glBegin(GL_TRIANGLES);
        for(int i=0; i<BackTriStart; i++){
            for(int j=0; j<3; j++){
                double x = coords[2*tris[i][j]]/(double)imgWidth;
                double y = coords[2*tris[i][j]+1]/(double)imgHeight;
                glTexCoord2d(texCoords[2*tris[i][j]],texCoords[2*tris[i][j]+1]); glVertex3f(x*this->width(),y*this->height(),-deviation[tris[i][j]]*this->width()/350.0);
               // if(i==69) printf("%f, %f, %f\n",x*this->width(),y*this->height(),-deviation[tris[i][j]]*this->width()/350.0);
            }
        }
        if(displayBackgroundTris){
            for(int i=BackTriStart; i<nTris; i++){
                for(int j=0; j<3; j++){
                    double x = coords[2*tris[i][j]]/(double)imgWidth;
                    double y = coords[2*tris[i][j]+1]/(double)imgHeight;
                   // printf("%f\n",deviation[tris[i][j]]);
                    glTexCoord2d(texCoords[2*tris[i][j]],texCoords[2*tris[i][j]+1]); glVertex3f(x*this->width(),y*this->height(),-deviation[tris[i][j]]*this->width()/350.0);
                   // printf("%f, %f, %f\n",x*this->width(),y*this->height(),-deviation[tris[i][j]]*this->width()/350.0);
                }
            }
        }
        glEnd();
    }


    glPushMatrix();
    glDisable(GL_TEXTURE_2D);
        glColor3d(0.1,0.1,0.1);
//        glBegin(GL_QUADS);
//        glTexCoord2d(1.0,1.0); glVertex3f(0, 0,0);
//        glTexCoord2d(1.0,0.0); glVertex3f(0, this->height(),0);
//        glTexCoord2d(0.0,0.0); glVertex3f(this->width(), this->height(),0);
//        glTexCoord2d(0.0,1.0); glVertex3f(this->width(), 0,0);
//        glEnd();
        //glmDraw(glassesModel,GLM_FLAT);
        glTranslated(this->width()/2,height()/2,0);
glRotatef(180,0,1,0);
glRotatef(2.5,0,0,1);
glRotatef(5,1,0,0);
glTranslated(-this->width()/2,-height()/2,0);
if(nCoords!=0)//82-84 is nose arch
//glmDraw(glassesModel, GLM_SMOOTH,(coords[2*82]/(double)imgWidth*width()+coords[2*83]/(double)imgWidth*width())/2+5,(coords[2*82+1]/(double)imgHeight*height()+coords[2*83+1]/(double)imgHeight*height())/2,(deviation[82]*this->width()/350.0+deviation[83]*this->width()/350.0)/2-85);
        //glmDraw(glassesModel, GLM_SMOOTH, 116.812500, 209.765464, -50.462797);
   glPopMatrix();


    if(saveFlag==1){
        saveFlag=0;
        cv::Mat output(this->height(),this->width(),CV_8UC1);
        glPixelStorei(GL_PACK_ALIGNMENT, (output.step & 3) ? 1 : 4);
        glPixelStorei(GL_PACK_ROW_LENGTH, output.step/output.elemSize());
        glReadPixels(0,0, this->width(), this->height(), GL_RED, GL_UNSIGNED_BYTE,  output.data);
        cv::Mat flipped;
        cv::flip(output,flipped,0);
        imwrite((savePath+"renderedImg.bmp").toAscii().begin(),flipped);
        emit(messageOut("Image Saved"));
    }
    glPopMatrix();
}

void GLDisplayPanel::saveImage(){
    saveFlag=1;
    updateGL();
}

void GLDisplayPanel::setImageSavePath(QString path){
    savePath=path;
}

void GLDisplayPanel::mousePressEvent(QMouseEvent *event) {
    if(event->button()==Qt::LeftButton){
            leftButtonHeld=true;
    }
    if(event->button()==Qt::RightButton){
        lx = -1000;
        this->rotateBy[1]=0;
        this->rotateBy[0]=0;
        this->translateBy[1]=0;
        this->translateBy[0]=0;
        emit(yTransChange(translateBy[1]));
        emit(xTransChange(translateBy[0]));
        emit(yAngChange(rotateBy[1]));
        emit(xAngChange(rotateBy[0]));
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
        this->rotateBy[1]+=(-lx+event->x())*0.5;
        this->rotateBy[0]+=(ly-event->y())*0.5;

        if(this->rotateBy[1]<0)this->rotateBy[1]=360+this->rotateBy[1];
        if(this->rotateBy[0]<0)this->rotateBy[0]=360+this->rotateBy[0];
        if(this->rotateBy[1]>=360)this->rotateBy[1]=this->rotateBy[1]-360;
        if(this->rotateBy[0]>=360)this->rotateBy[0]=this->rotateBy[0]-360;

        emit(yAngChange(rotateBy[1]));
        emit(xAngChange(rotateBy[0]));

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
        this->translateBy[0]+=(-lx+event->x())*0.5;
        this->translateBy[1]+=(ly-event->y())*0.5;

        emit(yTransChange(translateBy[1]));
        emit(xTransChange(translateBy[0]));

        lx = event->x();
        ly = event->y();

        //printf("%d, %d\n", event->x(), event->y());
        updateGL();
    }
}
void GLDisplayPanel::wheelEvent(QWheelEvent * event){
    zoomAmt+=event->delta()/25.0;
    emit(zoomChange(zoomAmt));
    updateGL();
}

void GLDisplayPanel::keyPressEvent(QKeyEvent* event) {
    switch(event->key()) {
    case Qt::Key_Escape:
        close();
        break;
    default:
        event->ignore();
        break;
    }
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
