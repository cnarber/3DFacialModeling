#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QtGui>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
    
public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

public slots:
    void setNewFace(QString val);
    void setNewMFace(QString val);
    void setNewXYZFaceCoords(int ind,double x,double y, double z);
    void setNewAlignCoordsAll(double x1,double y1,double z1,double x2,double y2,double z2,double x3,double y3,double z3);
    void setNewAlignCoordsAt(int ind,double x,double y, double z);
    void setNewAlignCoords(double x,double y,double z);
    void changeFaceInd();
    void setFaceInd(int ind);
    void saveFacePoints();
    void updateStatusMsg(QString msg);
    void toggleVertexSelection(bool b);
    void updateAlignValues();

protected:
    void keyPressEvent(QKeyEvent *event);
    void keyReleaseEvent(QKeyEvent *event);
    
private:
    Ui::MainWindow *ui;

    QDoubleSpinBox * pBoxes[1000];

    QString facePath;
    bool alignSettingElsewhere;
    bool autoUpdate;
    bool holdingShift;
};

#endif // MAINWINDOW_H
