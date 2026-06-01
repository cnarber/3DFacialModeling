#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

holdingShift=false;
    facePath="/home/<home_dir>/Desktop/DataForProjects/3D Faces/AllFaces/";

    QDir dir(facePath);
    dir.setFilter(QDir::Dirs | QDir::NoDotAndDotDot);
    QStringList filters;
    QFileInfoList fis = dir.entryInfoList(filters);

    for(int i=0; i<fis.length(); i++){
        ui->listWidget->addItem(fis.at(i).fileName());
        ui->mlistWidget->addItem(fis.at(i).fileName());
    }
    pBoxes[0]=ui->dsb0x; pBoxes[1]=ui->dsb0y; pBoxes[2]=ui->dsb0z;
    pBoxes[3+0]=ui->dsb1x; pBoxes[3+1]=ui->dsb1y; pBoxes[3+2]=ui->dsb1z;
    autoUpdate=false;

    pBoxes[3*69+0]=ui->dsb69x; pBoxes[3*69+1]=ui->dsb69y; pBoxes[3*69+2]=ui->dsb69z; //nose
    alignSettingElsewhere=false;

}

void MainWindow::setFaceInd(int ind){
    ui->pIndSBox->setValue(ind);
    ui->glWidget->changeFaceInd(ui->pIndSBox->value());
    ui->miscDSBX->setValue(ui->glWidget->getFPointX());
    ui->miscDSBY->setValue(ui->glWidget->getFPointY());
    ui->miscDSBZ->setValue(ui->glWidget->getFPointZ());
}


void MainWindow::changeFaceInd(){
    if(ui->lEyeRBtn->isChecked()){
        ui->glWidget->changeFaceInd(0);
    }
    if(ui->rEyeRBtn->isChecked()){
        ui->glWidget->changeFaceInd(1);
    }
    if(ui->noseRBtn->isChecked()){
        ui->glWidget->changeFaceInd(69);
    }
    if(ui->miscRBtn->isChecked()){
        ui->glWidget->changeFaceInd(ui->pIndSBox->value());
        ui->miscDSBX->setValue(ui->glWidget->getFPointX());
        ui->miscDSBY->setValue(ui->glWidget->getFPointY());
        ui->miscDSBZ->setValue(ui->glWidget->getFPointZ());
    }
}

void MainWindow::toggleVertexSelection(bool b){
    if(b){
        ui->miscRBtn->setChecked(true);
        ui->lEyeRBtn->setEnabled(false);
        ui->rEyeRBtn->setEnabled(false);
        ui->noseRBtn->setEnabled(false);
        ui->miscRBtn->setEnabled(false);
    }else{
        ui->miscRBtn->setChecked(true);
        ui->lEyeRBtn->setEnabled(true);
        ui->rEyeRBtn->setEnabled(true);
        ui->noseRBtn->setEnabled(true);
        ui->miscRBtn->setEnabled(true);
    }
    ui->glWidget->setVertexSelection(b);
    update();
}


void MainWindow::updateAlignValues(){
    if(!alignSettingElsewhere){
    ui->glWidget->setAlignValueAt(1,ui->aREyeXBox->value(),ui->aREyeYBox->value(),ui->aREyeZBox->value());
    ui->glWidget->setAlignValueAt(0,ui->aLEyeXBox->value(),ui->aLEyeYBox->value(),ui->aLEyeZBox->value());
    ui->glWidget->setAlignValueAt(2,ui->aNoseXBox->value(),ui->aNoseYBox->value(),ui->aNoseZBox->value());
    }
    if(ui->aREyeRBtn->isChecked())
        ui->glWidget->setSelAlign(1);
    if(ui->aLEyeRBtn->isChecked())
        ui->glWidget->setSelAlign(0);
    if(ui->aNRBtn->isChecked())
        ui->glWidget->setSelAlign(2);
}


void MainWindow::updateStatusMsg(QString msg){
    ui->statusBar->showMessage(msg,1000);
}

void MainWindow::saveFacePoints(){

}
void MainWindow::setNewAlignCoordsAll(double x1,double y1,double z1,double x2,double y2,double z2,double x3,double y3,double z3){
    alignSettingElsewhere=true;
        ui->aNoseXBox->setValue(x3);
        ui->aNoseYBox->setValue(y3);
        ui->aNoseZBox->setValue(z3);
        ui->aREyeXBox->setValue(x2);
        ui->aREyeYBox->setValue(y2);
        ui->aREyeZBox->setValue(z2);
        ui->aLEyeXBox->setValue(x1);
        ui->aLEyeYBox->setValue(y1);
        ui->aLEyeZBox->setValue(z1);
        alignSettingElsewhere=false;
}

void MainWindow::setNewAlignCoordsAt(int ind,double x,double y,double z){
    //alignSettingElsewhere=true;
    if(ind==2){
        ui->aNoseXBox->setValue(x);
        ui->aNoseYBox->setValue(y);
        ui->aNoseZBox->setValue(z);
    }
    if(ind==1){
        ui->aREyeXBox->setValue(x);
        ui->aREyeYBox->setValue(y);
        ui->aREyeZBox->setValue(z);
    }
    if(ind==0){
        ui->aLEyeXBox->setValue(x);
        ui->aLEyeYBox->setValue(y);
        ui->aLEyeZBox->setValue(z);
    }
    //alignSettingElsewhere=false;
}

void MainWindow::setNewAlignCoords(double x,double y,double z){
   // alignSettingElsewhere=true;
    if(ui->aNRBtn->isChecked()){
        ui->aNoseXBox->setValue(x);
        ui->aNoseYBox->setValue(y);
        ui->aNoseZBox->setValue(z);
    }
    if(ui->aREyeRBtn->isChecked()){
        ui->aREyeXBox->setValue(x);
        ui->aREyeYBox->setValue(y);
        ui->aREyeZBox->setValue(z);
    }
    if(ui->aLEyeRBtn->isChecked()){
        ui->aLEyeXBox->setValue(x);
        ui->aLEyeYBox->setValue(y);
        ui->aLEyeZBox->setValue(z);
    }
    //alignSettingElsewhere=false;
}

void MainWindow::setNewXYZFaceCoords(int ind,double x,double y, double z){
 //   printf("%d %f %f %f\n",ind,x,y,z);
    if(ui->miscRBtn->isChecked()){
        ui->glWidget->setAutoUpdate(true);
        ui->miscDSBX->setValue(x);
        ui->miscDSBY->setValue(y);
        ui->miscDSBZ->setValue(z);
        ui->glWidget->setAutoUpdate(false);
    } else {
        pBoxes[3*ind]->setValue(x);
        pBoxes[3*ind+1]->setValue(y);
        pBoxes[3*ind+2]->setValue(z);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::keyReleaseEvent(QKeyEvent* event) {
    switch(event->key()) {
    case Qt::Key_Shift:
        ui->glWidget->toggleShiftHold(false);
        break;
    default:
        event->ignore();
        break;
    }
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
    switch(event->key()) {
    case Qt::LeftArrow:
        ui->miscRBtn->setChecked(true);
        ui->lEyeRBtn->setChecked(false);
        ui->rEyeRBtn->setChecked(false);
        ui->noseRBtn->setChecked(false);
        if(ui->pIndSBox->value()>0)
            ui->pIndSBox->setValue(ui->pIndSBox->value()-1);
        changeFaceInd();
    case Qt::RightArrow:
        ui->miscRBtn->setChecked(true);
        ui->lEyeRBtn->setChecked(false);
        ui->rEyeRBtn->setChecked(false);
        ui->noseRBtn->setChecked(false);
        if(ui->pIndSBox->value()<100)
            ui->pIndSBox->setValue(ui->pIndSBox->value()+1);
        changeFaceInd();
    case Qt::Key_Shift:
        ui->glWidget->toggleShiftHold(true);
        break;
    default:
        event->ignore();
        break;
    }
}

void MainWindow::setNewFace(QString val){
    ui->glWidget->changeFaceNumber(val.split("e")[1].toInt());
}

void MainWindow::setNewMFace(QString val){
    ui->glWidget->changeMFaceNumber(val.split("e")[1].toInt());
}
