#include "imageWidget.h"

imageWidget::imageWidget(QWidget *parent) :
    QWidget(parent)
{
    type=0;
    p.setColor(QColor(255,0,0,125));
    p.setWidth(2);

    sp.setColor(QColor(0,0,255));
    sp.setWidth(1);
    hLnPts[0] = 30.6306;
    hLnPts[1] = 1296.6057;
    hLnPts[2] = 998.8687;
    hLnPts[3] = 1301.8309;
    zoomedIn=false;

}

int imageWidget::getImageWidth(){
    if(pixmap.isNull()) return this->width();
    QPixmap scaledPixmap = pixmap.scaled(widgetSize, Qt::KeepAspectRatio);
    return scaledPixmap.width();
}

int imageWidget::getImageHeight(){
    if(pixmap.isNull()) return this->height();
    QPixmap scaledPixmap = pixmap.scaled(widgetSize, Qt::KeepAspectRatio);
    return scaledPixmap.height();
}

void imageWidget::resizeEvent (QResizeEvent* event) {
    widgetSize = event->size();
    // Call base class impl
    QWidget::resizeEvent(event);
}

void imageWidget::updateImage(QImage frame) {
    pixmap = QPixmap::fromImage(frame);
    update();
}

void imageWidget::mousePressEvent(QMouseEvent * me){
    if(pixmap.isNull()) return;
    QPixmap scaledPixmap = pixmap.scaled(widgetSize, Qt::KeepAspectRatio);
    double cX = (widgetSize.width()-scaledPixmap.width())/2;
    x1 = (me->x()-cX)/(double)scaledPixmap.width();
    x2 = x1;
    emit clipWindowSet(std::min(x1,x2),std::max(x1,x2));
    sp.setColor(QColor(0,0,255));
    update();
}

void imageWidget::mouseReleaseEvent(QMouseEvent * me){
    if(pixmap.isNull()) return;
    QPixmap scaledPixmap = pixmap.scaled(widgetSize, Qt::KeepAspectRatio);
    double cX = (widgetSize.width()-scaledPixmap.width())/2;
    double cY = (widgetSize.height()-scaledPixmap.height())/2;
    x2 = (me->x()-cX)/(double)scaledPixmap.width();
    double y1 = (me->y()-cY)/(double)scaledPixmap.height() *pixmap.height();
    sp.setColor(QColor(255,0,0));
    emit clipWindowSet(std::min(x1,x2),std::max(x1,x2));
    if(type==1 && x1==x2) emit roadSampled((int)(x1*pixmap.width()), (int)y1);
    update();
}

void imageWidget::mouseMoveEvent(QMouseEvent * me){
    if(pixmap.isNull()) return;
    QPixmap scaledPixmap = pixmap.scaled(widgetSize, Qt::KeepAspectRatio);
    double cX = (widgetSize.width()-scaledPixmap.width())/2;
    x2 = (me->x()-cX)/(double)scaledPixmap.width();
    sp.setColor(QColor(0,0,255));
    emit clipWindowSet(std::min(x1,x2),std::max(x1,x2));
    update();
}

void imageWidget::setWindowClipArea(double s, double e){
    printf("%f\n",e-s);
    x1 = s;
    x2 = e;
    sp.setColor(QColor(0,255,255));
    update();
}

void imageWidget::zoomIn(){
    if (pixmap.isNull())  return;
    double mnX= std::min(x1,x2);
    double mxX= std::max(x1,x2);

    if(type==1){
        double xScale = (double)pixmap.width()/1038.0;
        double yScale = (double)pixmap.height()/1388.0;

        int yMean = ((int)(hLnPts[3]*yScale)+(int)(hLnPts[1]*yScale))/2;
        int xd1 = (int)(hLnPts[0]*xScale); //points in x
        int xd2 = (int)(hLnPts[2]*xScale);

        QPixmap zoomed = pixmap.copy((int)(x1*(xd2-xd1) + xd1),yMean-10,(int)((x2-x1)*(xd2-xd1)),21);
        backupPixmap = pixmap;
        pixmap = zoomed;
        zoomedIn=true;
        update();

    } else {
        QPixmap zoomed = pixmap.copy(mnX*pixmap.width(),0,(mxX-mnX)*pixmap.width(),pixmap.height());
        backupPixmap = pixmap;
        pixmap = zoomed;
        zoomedIn=true;
        update();
    }
}

void imageWidget::zoomOut(){
    if (backupPixmap.isNull())  return;
    pixmap = backupPixmap;
    zoomedIn=false;
    update();
}

void imageWidget::paintEvent(QPaintEvent *) {
    QPainter painter(this);

    if (!pixmap.isNull()) {
        QPoint centerPoint(0,0);
        // Scale new image which size is widgetSize
        QPixmap scaledPixmap = pixmap.scaled(widgetSize, Qt::KeepAspectRatio);
        // Calculate image center position into screen
        centerPoint.setX((widgetSize.width()-scaledPixmap.width())/2);
        centerPoint.setY((widgetSize.height()-scaledPixmap.height())/2);
        // Draw image
        painter.drawPixmap(centerPoint,scaledPixmap);
        if(type==1){
            painter.setPen(p);
            double xScale = (double)scaledPixmap.width()/1038.0;
            double yScale = (double)scaledPixmap.height()/1388.0;

            painter.drawLine(centerPoint.x()+(int)(hLnPts[0]*xScale),centerPoint.y()+(int)(hLnPts[1]*yScale),centerPoint.x()+(int)(hLnPts[2]*xScale),centerPoint.y()+(int)(hLnPts[3]*yScale));

            if((x1-x2)!=0 && !zoomedIn){
                painter.setPen(sp);

                int yMean = centerPoint.y()+((int)(hLnPts[3]*yScale)+(int)(hLnPts[1]*yScale))/2;
                int xd1 = centerPoint.x()+(int)(hLnPts[0]*xScale);
                int xd2 = centerPoint.x()+(int)(hLnPts[2]*xScale);
                painter.drawRect((int)(x1*(xd2-xd1) + xd1),yMean-10,(int)((x2-x1)*(xd2-xd1)),21);
            }
        }

        if((x1-x2)!=0 && type!=1 && !zoomedIn){
            painter.setPen(sp);
            painter.drawRect((int)(x1*scaledPixmap.width())+centerPoint.x(),1,(int)((x2-x1)*scaledPixmap.width()),height()-2);
        }
    }
}
