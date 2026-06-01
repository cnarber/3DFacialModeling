#ifndef IMAGEWIDGET_H
#define IMAGEWIDGET_H

#include <QtGui>

class imageWidget : public QWidget
{
    Q_OBJECT
public:
    explicit imageWidget(QWidget *parent = 0);

    void updateImage(QImage frame);
    void paintEvent(QPaintEvent*);
    void resizeEvent (QResizeEvent*);
    void setType(int v){type=v;}
    double getStartSel(){return std::min(x1,x2);}
    double getEndSel(){return std::max(x1,x2);}
    void zoomIn();
    void zoomOut();

    int getImageWidth();
    int getImageHeight();

public slots:
    void setWindowClipArea(double s, double e);

signals:
    void clipWindowSet(double,double);
    void roadSampled(int,int);

protected:
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void mouseMoveEvent(QMouseEvent *);

private: //Data
    QPixmap          pixmap;
    QPixmap          backupPixmap;
    QSize            widgetSize;
    int type;
    bool zoomedIn;
    QPen p,sp;
    double x1,x2;
    double hLnPts[4]; //Points for rendering the hyperspectral line on the color image (x1,y1), (x2, y2)
    
};

#endif // IMAGEWIDGET_H
