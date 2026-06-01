/************************************************************************/
/* qt-opencv-multithreaded:                                             */
/* A multithreaded OpenCV application using the Qt framework.           */
/*                                                                      */
/* MatToQImage.h                                                        */
/*                                                                      */
/* Nick D'Ademo <nickdademo@gmail.com>                                  */
/*                                                                      */
/* Copyright (c) 2012 Nick D'Ademo                                      */
/*                                                                      */
/* Permission is hereby granted, free of charge, to any person          */
/* obtaining a copy of this software and associated documentation       */
/* files (the "Software"), to deal in the Software without restriction, */
/* including without limitation the rights to use, copy, modify, merge, */
/* publish, distribute, sublicense, and/or sell copies of the Software, */
/* and to permit persons to whom the Software is furnished to do so,    */
/* subject to the following conditions:                                 */
/*                                                                      */
/* The above copyright notice and this permission notice shall be       */
/* included in all copies or substantial portions of the Software.      */
/*                                                                      */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,      */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF   */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND                */
/* NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS  */
/* BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN   */
/* ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN    */
/* CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE     */
/* SOFTWARE.                                                            */
/*                                                                      */
/************************************************************************/

#ifndef MATTOQIMAGE_H
#define MATTOQIMAGE_H

// Qt header files
#include <QtGui>
#include <QDebug>
// OpenCV header files
#include <cv.h>
#include <ml.h>
#include <highgui.h>

using namespace cv;

QImage MatToQImage(const Mat&,bool both=false);
void PrintMat(cv::Mat mat);

void rotate(cv::Mat &src,double ang,cv::Mat &dst,cv::Mat &rot);

void imshowN(const string &winname,const Mat& arr);

#endif // MATTOQIMAGE_H




/*





//combGammaAdjust is the enhancement of differences.



//    cv::Mat sobResX,sobResY;
//    Sobel(comb,sobResX,CV_32F, 1, 0, CV_SCHARR);
//    Sobel(comb,sobResY,CV_32F, 0, 1, CV_SCHARR);


////    double xChange = sum(abs(sobResX))[0];
////    double yChange = sum(abs(sobResY))[0];

////    printf("%f %f\n",xChange,yChange);




//    cv::Mat vertMat(boxSize,7,CV_32FC1,Scalar(0));
//    vertMat.col(3) = 1;
//    vertMat.col(4) = 0.75;
//    vertMat.col(2) = 0.75;
//    vertMat.col(5) = 0.5;
//    vertMat.col(1) = 0.5;
//    vertMat.col(0) = 0.25;
//    vertMat.col(6) = 0.25;



//    cv::Mat sobRes=abs(sobResX)+abs(sobResY);
//    cv::Mat sobResGamma;
//    cv::pow(sobRes,1/1.5,sobResGamma);
//    cv::Mat combGamma;
//    cv::pow(comb,8,combGamma);

//    cv::Mat confEdges = combGamma.mul(sobResGamma)*255;

//    cv::Mat confEdges8U;
//    confEdges.convertTo(confEdges8U,CV_8UC1);

//    vector<Vec4i> lines;
//    HoughLinesP(confEdges8U,lines,1, CV_PI/180, 80, 60, 10 );

//    //printf("%d %d %d %d",lines[0][0],lines[0][1],lines[0][2],lines[0][3]);
//    for( size_t i = 0; i < lines.size(); i++ )
//    {
//        line( A, Point(lines[i][0], lines[i][1]),
//            Point(lines[i][2], lines[i][3]), Scalar(0,0,255), 3, 8 );
//    }


//    Size wholeSize; //setting the initial ROI
//    Point ofs;
//    int boxSize=100;
//    A32.locateROI(wholeSize,ofs);
//    A32.adjustROI(boxSize/2-y,boxSize+y-wholeSize.height,boxSize/2-x,boxSize+x-wholeSize.width);

//    //future checking use only adjust


//    cv::Mat AHSV(A.rows,A.cols,CV_32FC3);
//    cv::cvtColor(A32,AHSV,CV_BGR2HSV);


//    std::vector<cv::Mat> HSVChans;
//    cv::split(AHSV,HSVChans);

//    cv::Scalar means;
//    cv::Scalar sdevs;
//    cv::meanStdDev(AHSV,means,sdevs);

//    printf("%f %f\n",sdevs[0],sdevs[1]);











//    cv::Mat dMat = computeHVDiffMat(A32,25,x,y);

//    double mxVal;
//    minMaxLoc(dMat,NULL,&mxVal); //Find Max value for scaling to display

//    cv::Mat comb = 1-dMat/mxVal;

//    cv::Mat cR = comb.row(y)/mxVal;
//    cv::Mat thresh;
//    cv::threshold(1-cR,thresh,0.6,1,THRESH_TOZERO_INV);

//    cv::Mat cRR(0,A.cols,CV_32FC1);
//    for(int i=0; i<A.rows; i++){
//        cRR.push_back(cR);
//    }

//    cv::Mat sobResX,sobResY;
//    Sobel(comb,sobResX,CV_32F, 1, 0, CV_SCHARR);
//    Sobel(comb,sobResY,CV_32F, 0, 1, CV_SCHARR);

//    cv::Mat sobRes=abs(sobResX)+abs(sobResY);
//    cv::Mat sobResGamma;
//    cv::pow(sobRes,1/1.5,sobResGamma);
//    cv::Mat combGamma;
//    cv::pow(comb,8,combGamma);






//QImage frame = MatToQImage(combGamma.mul(sobResGamma));//light



//    cv::Mat res=vertMat.mul(combGamma.colRange(boxSize/2-3,boxSize/2+4));

//    int maxAng=0;
//    double maxVal=0;
//    for(int i=0; i<180; i+=10){
//        cv::Mat rot_mat = getRotationMatrix2D( Point2f(boxSize/2,boxSize/2), i, 1 );
//        cv::Mat rotatedMat(combGamma.rows,combGamma.cols,CV_32FC1);
//        warpAffine( combGamma, rotatedMat, rot_mat, combGamma.size() );
//        cv::Mat res=vertMat.mul(rotatedMat.colRange(boxSize/2-3,boxSize/2+4));

//        double val = cv::sum(res)[0];
//        if(val>maxVal){
//            maxAng=i;
//            maxVal=val;
//        }

//        rotatedMat.release();
//        res.release();
//    }
// //   printf("%i\n",maxAng);

//    int yPix=(int)(cos(maxAng/M_PI*180)*boxSize/3);
//    int xPix=-(int)(sin(maxAng/M_PI*180)*boxSize/3);

//   // printf("N Center Shift %i %i\n",xPix,yPix);



cv::Mat hDiff2 = hDifft/180;
cv::Mat vDiff2 = abs(HSVChans[2]-PickedV)/255;

cv::Mat combFullMat = (hSTD/denom)*hDiff2 + (vSTD/denom)*vDiff2;
minMaxLoc(combFullMat,NULL,&mxVal); //Find Max value for scaling to display

cv::Mat combFull = 1-combFullMat/mxVal;

cv::Mat combFullGamma;
cv::pow(combFull,8,combFullGamma);


combFullGamma.locateROI(wholeSize,ofs);
combFullGamma.adjustROI(150-y,y+151-wholeSize.height,150-x,x+151-wholeSize.width);

cv::Mat thresh;
cv::threshold(combFullGamma,thresh,0.3,1,THRESH_BINARY_INV);







//






//300x300
//    cv::line(combFullGamma,Point(0,100),Point(300,100),Scalar(0.5),2);
//    cv::line(combFullGamma,Point(0,200),Point(300,200),Scalar(0.5),2);
//    cv::line(combFullGamma,Point(100,0),Point(100,300),Scalar(0.5),2);
//    cv::line(combFullGamma,Point(200,0),Point(200,300),Scalar(0.5),2);


//    cv::Mat confEdges = combFullGamma;

//    cv::Mat confEdges8U;
//    confEdges.convertTo(confEdges8U,CV_8UC1);

//    vector<Vec4i> lines;
//    HoughLinesP(confEdges8U,lines,1, CV_PI/180, 80, 60, 10 );

//    //printf("%d %d %d %d",lines[0][0],lines[0][1],lines[0][2],lines[0][3]);
//    for( size_t i = 0; i < lines.size(); i++ )
//    {
//        line( A, Point(lines[i][0], lines[i][1]),
//            Point(lines[i][2], lines[i][3]), Scalar(0,0,255), 3, 8 );
//    }





cv::Mat dComb;
cv::dilate(combFullGamma,dComb,Mat());
for(int i=0; i<dComb.rows; i++)
    for(int j=0; j<dComb.cols; j++){
        if(dComb.at<float>(i,j)==combFullGamma.at<float>(i,j))dComb.at<float>(i,j)=1;
        else dComb.at<float>(i,j)=0;
    }











cv::Mat combFullGamma2;
cv::pow(combFull,8,combFullGamma2);
cv::Mat combFullGamma3 = combFullGamma2*255;


*/
