/* ControlPoints -- Implements the ControlPoints class
 *
 */
#include "ControlPoints.hpp"

using namespace std;

#define xlEye 110
#define ylEye 152
#define xrEye 174

#include <math.h>
#include <sys/timeb.h>
#include <stdint.h>

using namespace std;

const int kernels[] = {1,3,5};
const int numKernels = 3;

#include <stdio.h>
#include <stdlib.h>

#define eps .0001
#define BRIGHTNESS  165
// was 144


void ControlPoints::zNorm(IplImage *img, double newStd)
{
  double avg=0;
  double std=0;

  //normalize mean and standard deviation
  float val = 0;
  int num = 0;
  for (int r=ul_y; r<min(lr_y,img->height); r++)
  {
    for (int c=ul_x; c<min(lr_x, img->width); c++)
    {
      val = cvGetReal2D(img,r,c);
      if (!isnan(val))
      {
        avg += val;
        num++;
      }
    }
  }

  avg /= num;

  for (int r=ul_y; r<min(lr_y,img->height); r++)
  {
    for (int c=ul_x; c<min(lr_x, img->width); c++)
    {
      val = cvGetReal2D(img,r,c);
      if (!isnan(val))
      {
        std += ((val-avg)*(val-avg));
      }
    }
  }
  std = sqrt(std/num);

  for (int r=ul_y; r<min(lr_y,img->height); r++)
  {
    for (int c=ul_x; c<min(lr_x, img->width); c++)
    {
      val = (cvGetReal2D(img,r,c)-avg);
      val *= (newStd / std);
      val += avg;
      cvSetReal2D(img,r,c,val);
    }
  }

  for (int r=ul_y; r<min(lr_y,img->height); r++)
  {
    for (int c=ul_x; c<min(lr_x, img->width); c++)
    {
      val = cvGetReal2D(img,r,c);
      if (val<0)
        cvSetReal2D(img,r,c,0);
      if (val>255)
        cvSetReal2D(img,r,c,255);
    }
  }
}

void ControlPoints::beqGamma(IplImage *im)
{
  int i,j,k,k1,g,n[3];
  int mi,mj,Nrow,Ncol;
  double sf,sum0,sum1,s,s1,s2,sb,constant,y,y1,y2,y3,max,a,temp,smin,ymin;
  char c1,c2;
  sum1 = 0;
  int rows = lr_y - ul_y;
  int cols = lr_x - ul_x;

  sum0=rows*cols*BRIGHTNESS;
  max=255;

  IplImage *x1 = cvCloneImage(im);
  float val = 0;
  int num = 0;
  for (i=ul_y; i<min(lr_y,im->height); i++)
    for (j=ul_x; j<min(lr_x, im->width); j++)
    {
      val = cvGetReal2D(x1,i,j);
      if (val < 250)
      {
        sum1 += val;
        num++;
      }
    }

  sum0=num*BRIGHTNESS;
  sf=sum0/sum1;

  /* a gamma correction is done */
  y=1/(1/*.5*/*sf);
  y1 = y;
  ymin = y;
  y2 = 0;
  if (sum1<4000.) goto out;

  s= sum1-sum0; s1=s2=0; smin=10000000;
  for (k=0; ((fabs(s)>300&&fabs(y2-y1)>eps)||(k<1&&fabs(s)>300)); k++) {
    char buffer[80];
    if (k==0) {if (s<0) y=.8*y1; else y=1.25*y1;}

    if (k>0) {
      if (s1>0&&s<0) {
    if (s2>0&&s2<s1) {y2=y3; s1=s2;} y=(fabs(s)*y2+s1*y1)/(fabs(s)+s1); }
      else if (s1<0&&s>0) {
    if (s2<0&&s2>s1) {y2=y3; s1=s2;} y=(s*y2+fabs(s1)*y1)/(s+fabs(s1)); }

      else if (s1>0&&s>0) {
    if (s2<0&&fabs(s2)<s1&&fabs(s2)<s) {
      y2=y3; s1=s2; y=(s*y2+fabs(s1)*y1)/(s+fabs(s1));
    }
    else {
      if (s1>s) y=y1+s*(y1-y2)/(s1-s);
      else if (s>s1) {y=y2+s1*(y1-y2)/(s1-s); }
    }}

      else if (s1<0&&s<0) {
      if (s2>0&&s2<fabs(s1)&&s2<fabs(s)) {
        y2=y3; s1=s2; y=(s1*y1+fabs(s)*y2)/(s1+fabs(s));
      }
      else {
        if (s1>s) y=y2+s1*(y2-y1)/(s-s1);
    else if (s>s1) {y=y1+s*(y1-y2)/(s1-s); }}
      }
      else printf(" problem ");

    }

    y3=y2; y2=y1; y1=y;
    s2=s1; s1=s; s= -sum0;
    /*constant=(double)255/pow(255,1/y);*/
    constant=(double)max/pow(max,y);
    for (i=ul_y; i<min(lr_y,im->height); i++)
      for (j=ul_x; j<min(lr_x, im->width); j++)
      {
        val = cvGetReal2D(x1,i,j);
        if (val < 250)
        {
          s+=constant*pow(val,y);
        }
      }

    if (fabs(s)<smin) {smin=fabs(s); ymin=y;}
  }

  y=ymin;

 out: if (sum1<4000) y=1;

  s=0;
  constant=(double)max/pow(max,y);
    for (i=ul_y; i<min(lr_y,im->height); i++)
      for (j=ul_x; j<min(lr_x, im->width); j++)
    {
      float val = constant*pow(cvGetReal2D(x1,i,j),y);
      cvSetReal2D(im,i,j,val);
      s+=val;
    }
  cvReleaseImage(&x1);

}

void ControlPoints::SQI(IplImage *im)
{
  CvRect roi = cvGetImageROI(im);

  IplImage *I[numKernels]; //im smoothed by gauss filter i

  int rows = roi.width;
  int cols = roi.height;

  for(int i=0; i<numKernels; i++)
  {
    I[i] = cvCloneImage(im);
    cvSmooth(im, I[i], CV_GAUSSIAN, 5*kernels[i], 5*kernels[i], kernels[i]);
  }

  //sum the results together for the result (could be weighted)
  CvMat *im_pre = cvCreateMat(roi.height, roi.width, CV_32FC1);
  cvZero(im_pre);
  for(int i=0; i<numKernels; i++)
  {
    for (int r = 0; r < roi.height; r++)
    {
      for (int c = 0; c < roi.width; c++)
      {
        float val = cvGetReal2D(I[i], r, c) / numKernels;
        float val2 = cvGetReal2D(im,r,c) / val;
        float val3 = sqrt(log10(val2+1));
        cvSetReal2D(im_pre, r, c, cvGetReal2D(im_pre, r, c)
            + val3);
      }
    }
  }

  double min = DBL_MAX;
  double max = DBL_MIN;

  for(int r=0; r<roi.height; r++)
    for(int c=0; c<roi.width; c++)
    {
      float val = cvGetReal2D(im_pre,r,c);
      if(val < min)
        min = val;
      if(val > max)
        max = val;
    }

  for(int r=0; r<roi.height; r++)
    for(int c=0; c<roi.width; c++)
      cvSetReal2D(im, r, c, (cvGetReal2D(im_pre,r,c) - min)/(max-min)*255);

  cvResetImageROI(im);
  beqGamma(im);

    IplImage *finalimg = cvCreateImage(cvGetSize(im), IPL_DEPTH_8U, 1);
    cvConvert(im, finalimg);

  zNorm(im, 30);

  cvReleaseMat(&im_pre);
  for(int i=0; i<numKernels; i++)
  {
    cvReleaseImage(&I[i]);
  }
}

void ControlPoints::rotTransScale()
{
  double scale, thetaOrig, thetaDest;

  thetaOrig = atan2(right_eye.y - left_eye.y, right_eye.x - left_eye.x);
  thetaDest = atan2(ylEye - ylEye, xrEye - xlEye);

  scale = 1;//
   // sqrt((ylEye - ylEye)*(ylEye - ylEye)+(xrEye-xlEye)*(xrEye-xlEye)) /
  //  sqrt((right_eye.y - left_eye.y)*(right_eye.y - left_eye.y)
  //      + (right_eye.x-left_eye.x)*(right_eye.x-left_eye.x));
  cout << "Scale is " << scale << endl;
  if (scale > 2)
  {
    cout << "Scale is too large, the eye coordinates are probably wrong.  Exiting" << endl;
    exit(0);
  }

  CvMat *rot_mat = cvCreateMat(2,3,CV_32F);
  cvZero(rot_mat);
/*
  cv2DRotationMatrix(cvPoint2D32f((left_eye.x + right_eye.x) / 2,
      (left_eye.y + right_eye.y) / 2),
      (thetaOrig - thetaDest) * 180/M_PI,
      scale, rot_mat);
*/
//  cv2DRotationMatrix(left_eye, (thetaOrig - thetaDest) * 180/M_PI,
//      scale, rot_mat);

  // translate the left eye.
  a = 1;//cvGetReal2D(rot_mat, 0, 0);
  b = 0;//cvGetReal2D(rot_mat, 0, 1);
  e = 0;//cvGetReal2D(rot_mat, 0, 2);
  c = 0;//cvGetReal2D(rot_mat, 1, 0);
  d = 1;//cvGetReal2D(rot_mat, 1, 1);
  f = 0;//cvGetReal2D(rot_mat, 1, 2);

  float lex = a * left_eye.x + b * left_eye.y + e;
  float ley = c * left_eye.x + d * left_eye.y + f;

  // One more translation...
  e = e + (xlEye - lex);
  f = f + (ylEye - ley);

  cvSetReal2D(rot_mat,0,0,1);
  cvSetReal2D(rot_mat,1,1,1);

  cvSetReal2D(rot_mat,0,2,e);
  cvSetReal2D(rot_mat,1,2,f);

  IplImage *src_copy = cvCloneImage(src);
  // Release original source memory and reallocate to account for scaling.
  if (scale > 1)
  {
    float new_width = ceil(src->width * scale);
    float new_height = ceil(src->height*scale);

    cvReleaseImage(&src);
    src = cvCreateImage(cvSize(new_width, new_height), IPL_DEPTH_32F, 1);
  }
  cvWarpAffine(src_copy, src, rot_mat);

  cvReleaseMat(&rot_mat);
  cvReleaseImage(&src_copy);
}

void ControlPoints::FixLandmarkPoints()
{
  for (int idx = 0; idx < num_landmarks; idx++)
  {
    float x = a*landmarks[idx].x + b*landmarks[idx].y + e;
    float y = c*landmarks[idx].x + d*landmarks[idx].y + f;
    landmarks[idx].x = x;
    landmarks[idx].y = y;
  }
}

void save(char *fname, IplImage *img)
{
    IplImage *finalimg = cvCreateImage(cvGetSize(img), IPL_DEPTH_8U, 1);
    cvConvert(img, finalimg);
    cvSaveImage(fname, finalimg);

    cvReleaseImage(&finalimg);
}

// ControlPoints constructor, built as an interface to the morphLib library.
// SHOULD NOT be used if you want to morph.  This will produce an error message.
ControlPoints::ControlPoints(int left_eye_x, int left_eye_y, 
    int right_eye_x, int right_eye_y, image &im)
{
  setEyesRegion();
  src = cvCreateImage(cvSize(im.getCols(), im.getRows()), IPL_DEPTH_32F, 1);

  for (int i = 0; i < im.getRows(); i++) 
  {
    for (int j = 0; j < im.getCols(); j++) 
    {
      cvSetReal2D(src,i,j,im[i][j]);
    }
  }
}

// Constructor, reads control points for a subject
ControlPoints::ControlPoints(char *subject, bool flopsrc, int move_left_x, 
    int move_left_y, int move_right_x, int move_right_y, int type)
{
  char buffer[250];
  float left_eye_x, left_eye_y, right_eye_x, right_eye_y;
  FILE *f;

  if (type == EYES) 
  { 
    setEyesRegion();
  }
  else if (type == FACE)
  {
    setFaceRegion();
  }
  else
  {
    setEyesMouthRegion();
  }
  this->subject = subject;

  // Read control points from a17 
  // Was a17 -- now stasm_coords, to try to preserve some of the old a17s.
  sprintf(buffer,"%s/stasm_coords",subject);
  f = fopen(buffer,"r");

  if (f == NULL) 
  {
    cerr << "FATAL: stasm_coords file is not present for " << subject << endl;
    exit(0);
  }

  if (fscanf(f,"%f %f %f %f", &left_eye_x, &left_eye_y, &right_eye_x, &right_eye_y) 
      == EOF)
  {
    cout << "FATAL: Left eye and right eye location must be specified." << endl;
    exit(0);
  }

  // move the eye, rotate, translate, scale image to normalize 
  left_eye_x += move_left_x;
  left_eye_y += move_left_y;
  right_eye_x += move_right_x;
  right_eye_y += move_right_y;
  left_eye = cvPoint2D32f(round(left_eye_x), round(left_eye_y));
  right_eye = cvPoint2D32f(round(right_eye_x), round(right_eye_y));
 
  float p1_x, p1_y, p2_x, p2_y;

  // Set landmark points from the a17 file
  num_landmarks = 0;
  while (fscanf(f,"%f %f %f %f", &p1_x, &p1_y, &p2_x, &p2_y) != EOF)
  {
    landmarks[num_landmarks++] = cvPoint2D32f(round(p1_x), round(p1_y));
    landmarks[num_landmarks++] = cvPoint2D32f(round(p2_x), round(p2_y));
  }
  fclose(f);

  sprintf(buffer,"%s/face.pgm", subject);
  IplImage *src_orig = cvLoadImage(buffer, 0);
  if (src_orig == NULL) 
  {
    cerr << "FATAL: Cannot read image " << buffer << endl;
    exit(0);
  }

  CvSize size = cvGetSize(src_orig);
  src = cvCreateImage(size, IPL_DEPTH_32F, 1);
  cvConvert(src_orig, src);

  // Read Image, rotate and fix control points.
  if (flopsrc)
  {
    flop();
  }
  rotTransScale();
  FixLandmarkPoints();

  landmarks[num_landmarks++] = cvPoint2D32f(1,1);
  landmarks[num_landmarks++] = cvPoint2D32f(src->width-1,1);
  landmarks[num_landmarks++] = cvPoint2D32f(src->width-1,src->height-1);
  landmarks[num_landmarks++] = cvPoint2D32f(1,src->height-1);

  for (int idx = 0; idx < MAX_TRI; idx++) 
  {
    active[idx] = true;
  }
}

ControlPoints::~ControlPoints()
{
}

void ControlPoints::setFaceRegion()
{
  // Sets the default interest region
  ul_x = 70; //21;
  ul_y = 60; //20;
  lr_x = 223; //261;
  lr_y = 261; //340;
/*
  ul_x = 60;
  ul_y = 50;
  lr_x = 223;
  lr_y = 281;
*/
}

void ControlPoints::setEyesMouthRegion()
{
  // Sets the default interest region.... the well defined eyes area.
  ul_x = 80;
  ul_y = 120;
  lr_x = 205;
  lr_y = 230;
}

void ControlPoints::setEyesRegion()
{
  // Sets the default interest region.... the well defined eyes area.
  ul_x = 90;
  ul_y = 130;
  lr_x = 193;
  lr_y = 201;
}

void ControlPoints::lswap(int l1, int l2)
{
  float tempx = landmarks[l1].x;
  float tempy = landmarks[l1].y;

  landmarks[l1].x = landmarks[l2].x;
  landmarks[l1].y = landmarks[l2].y;
  landmarks[l2].x = tempx;
  landmarks[l2].y = tempy;
}

void ControlPoints::poseNorm(int type)
{
  ControlPoints cp2=ControlPoints(subject,true,0,0,0,0);
  if (type == FACE)
  {
    setFaceRegion();
    cp2.setFaceRegion();
  }
  else
  {
    setEyesRegion();
    cp2.setEyesRegion();
  }
  IplImage *img = CrossDissolve(cp2,0.5,0.5,false,true,false);
  cvResetImageROI(img);
  src = img;
}

// Flops the image, modifying the coordinates as necessary.
void ControlPoints::flop()
{
  IplImage *imgorig = cvCloneImage(src);

  for (int outer = 0; outer < src->height; outer++)
  {
    for (int inner = 0; inner < src->width; inner++)
    {
      cvSetReal2D(src, outer, inner, cvGetReal2D(imgorig, outer, 
          src->width-inner-1));
    }
  }

  // Adjust landmarks
  for (int idx = 0; idx < num_landmarks; idx++)
  {
    landmarks[idx].x = src->width-landmarks[idx].x-1;
  }

  if (num_landmarks < 7)
  {
    lswap(4,5);
  }
  else
  {
    // Contour
    for (int idx = 0; idx < 7; idx++)
    {
      lswap(idx,14-idx);
    }

    // Eyebrows
    lswap(15, 21); 
    lswap(16, 22); 
    lswap(17, 23); 
    lswap(18, 24); 
    lswap(19, 25); 
    lswap(20, 26); 

    // Eyes
    lswap(27, 32);
    lswap(28, 33);
    lswap(29, 34);
    lswap(30, 35);
    lswap(31, 36);

    // Nose
    lswap(37, 45);
    lswap(38, 44);
    lswap(39, 43);
    lswap(40, 42);
    lswap(46, 47);

    // Mouth
    lswap(48, 54); 
    lswap(49, 53); 
    lswap(50, 52); 
    lswap(55, 59); 
    lswap(56, 58); 
    lswap(60, 62); 
    lswap(63, 65); 
  }

  float tempx = left_eye.x;
  float tempy = left_eye.y;

  left_eye.x = right_eye.x;
  left_eye.y = right_eye.y;
  right_eye.x = tempx;
  right_eye.y = tempy;

  left_eye.x = src->width - left_eye.x - 1;
  right_eye.x = src->width - right_eye.x - 1;

  cvReleaseImage(&imgorig);
}


/* DrawMesh() -- Annotate face with the mesh, output to given filename.
 *
 * Mostly intended for debugging purposes.  Filename should include path
 * and extension.  A warning message will be printed if this method is called
 * on an image where all the points have not been defined.
 *
 * NOTE that due to the way the triangulation is done, this cannot be done before
 * cross-dissolving with another image.
 * 
 * output_fname -- Filename to write the marked-up face to.
 */
void ControlPoints::DrawMesh(char *output_fname)
{
  IplImage *img = cvCloneImage(src);

  // Draw the mesh.
//  for (int tidx = 0; tidx < num_triangles; tidx++)
//  {
//    cvLine(img, cvPoint((int)roundf(mesh[tidx][0].x),
//        (int)roundf(mesh[tidx][0].y)), cvPoint((int)roundf(mesh[tidx][1].x),
//        (int)roundf(mesh[tidx][1].y)), CV_RGB(255,255,255));

//    cvLine(img, cvPoint((int)roundf(mesh[tidx][0].x),
//        (int)roundf(mesh[tidx][0].y)), cvPoint((int)roundf(mesh[tidx][2].x),
//        (int)roundf(mesh[tidx][2].y)), CV_RGB(255,255,255));

//    cvLine(img, cvPoint((int)roundf(mesh[tidx][1].x),
//        (int)roundf(mesh[tidx][1].y)), cvPoint((int)roundf(mesh[tidx][2].x),
//        (int)roundf(mesh[tidx][2].y)), CV_RGB(255,255,255));
//  }


  //
  for (int idx = 0; idx <63; idx++)
  {
    cvCircle(img, cvPoint((int)roundf(landmarks[idx].x),
        (int)roundf(landmarks[idx].y)), 1, CV_RGB(0,0,0), 1);
  }

  cvCircle(img, cvPoint((int)roundf(landmarks[67].x),
      (int)roundf(landmarks[67].y)), 1, CV_RGB(0,0,0), 1);

  printf("\n%d\n",num_landmarks);

  float x = a*left_eye.x + b*left_eye.y + e;
  float y = c*left_eye.x + d*left_eye.y + f;

  //cvCircle(img, cvPoint((int)x,(int)y), 1, CV_RGB(255,0,0), 2);

  IplImage *finalimg = cvCreateImage(cvGetSize(img), IPL_DEPTH_8U, 1);
  cvConvert(img, finalimg);
  cvSaveImage(output_fname, finalimg);

  // Write out the file   
  cvReleaseImage(&finalimg);
  cvReleaseImage(&img);
}

/* Project() -- Project a point into a triangle.
 * 
 * Where would points x,y, be given the triangle defined by points A, B, C 
 * and variables u, v?  This is used to move points around in the image.
 *
 * A, B, C - Points of the triangle.
 * u, v, - line segments (A,B) and (A,C), (u,v) describes position
 * x, y - Outputs the point.
 */
void Project(CvPoint2D32f A,CvPoint2D32f B, CvPoint2D32f C, 
    float u, float v,  float *x, float *y) 
{
  // P = A + u * (C - A) + v * (B - A)
  *x = A.x + u * (C.x - A.x) + v * (B.x - A.x);
  *y = A.y + u * (C.y - A.y) + v * (B.y - A.y);
}

/* PointInTriangle() -- tests to see if a point is in a triangle.
 *
 * Given triangle A,B,C and points on the line segments u, v, this tests
 * to see if this point is in the triangle.  This is used to move points 
 * around in the image.
 * 
 * A, B, C - Points of the triangle.
 * u, v, - line segments (A,B) and (A,C), (u,v) describes position
 *
 * returns TRUE if the point is in the triangle.
 */
bool PointInTriangle(CvPoint2D32f P, CvPoint2D32f A,CvPoint2D32f B,
    CvPoint2D32f C, float *u, float *v) 
{
  CvPoint2D32f v0, v1, v2;

  // Compute vectors        
  v0.x = C.x - A.x;
  v1.x = B.x - A.x;
  v2.x = P.x - A.x;

  v0.y = C.y - A.y;
  v1.y = B.y - A.y;
  v2.y = P.y - A.y;

  // Compute dot products
  float dot00 = v0.x * v0.x + v0.y * v0.y; 
  float dot01 = v0.x * v1.x + v0.y * v1.y;
  float dot02 = v0.x * v2.x + v0.y * v2.y; 
  float dot11 = v1.x * v1.x + v1.y * v1.y; 
  float dot12 = v1.x * v2.x + v1.y * v2.y; 

  // Compute barycentric coordinates
  float invDenom = 1 / (dot00 * dot11 - dot01 * dot01);
  *u = (dot11 * dot02 - dot01 * dot12) * invDenom;
  *v = (dot00 * dot12 - dot01 * dot02) * invDenom;

  // Check if point is in triangle
  return (*u >= 0) && (*v >= 0) && (*u + *v <= 1);
  // 0 was -0.05
}

bool ControlPoints::isValidPoint(CvPoint2D32f p)
{
  return p.x > 0 && p.y > 0 && p.x < 1000 && p.y < 1000; 
}

bool ControlPoints::validTriangle(CvPoint2D32f p1, CvPoint2D32f p2, CvPoint2D32f p3)
{
/*
  bool valid = true;

  if ((cvRound(p1.x) == cvRound(p2.x) && cvRound(p1.y) == cvRound(p2.y)) 
      || (cvRound(p1.x) == cvRound(p3.x) && cvRound(p1.y) == cvRound(p3.y)) 
      || (cvRound(p2.x) == cvRound(p3.x) && cvRound(p2.y) == cvRound(p3.y)))
  {
    valid = false;
  }

  return valid;
  */
  return true;
}

bool ControlPoints::inMesh(CvPoint2D32f p1, CvPoint2D32f p2, CvPoint2D32f p3)
{
  for (int idx = 0; idx < num_triangles; idx++)
  {
    bool match1 = false, match2 = false, match3 = false;
    for (int inner = 0; inner < 3; inner++) 
    {
      match1 |= ((p1.x == mesh[idx][inner].x) && (p1.y == mesh[idx][inner].y)); 
      match2 |= ((p2.x == mesh[idx][inner].x) && (p2.y == mesh[idx][inner].y));
      match3 |= ((p3.x == mesh[idx][inner].x) && (p3.y == mesh[idx][inner].y));
    }
    if (match1 && match2 && match3)
    {
      return true;
    }
  }
  return false;
}

/* addTriangle() -- Adds a new triangle to the mesh
 *
 * A shortcut to the mesh functions, for setting up the triangle.
 *
 * mesh - The mesh to control.
 * s1, s2, s3 - Points of the triangle.
 */
void ControlPoints::addTriangle(CvPoint2D32f *mesh, CvPoint2D32f s1, 
    CvPoint2D32f s2, CvPoint2D32f s3)
{
  mesh[0] = s1;
  mesh[1] = s2;
  mesh[2] = s3;
}

IplImage *ControlPoints::Warp(ControlPoints& other, float pct)
{
  CvSize size1 = cvGetSize(src);
  CvSize size2 = cvGetSize(other.src);
  CvSize size = cvSize(max(size1.width,size2.width),
      max(size1.height,size2.height));

  IplImage *dst1 = cvCreateImage(size, IPL_DEPTH_32F, 1);
  IplImage *mapx = cvCreateImage(size, IPL_DEPTH_32F, 1);
  IplImage *mapy = cvCreateImage(size, IPL_DEPTH_32F, 1);

  // Initialize maps.
  double wmeshx[num_triangles][3];
  double wmeshy[num_triangles][3];
  int minx = (int)1e10, miny = (int)1e10, maxx = 0, maxy = 0;
  for (int tidx = 0; tidx < num_triangles; tidx++) 
  {
    for (int inner = 0; inner < 3; inner++)
    {
      // Move mesh points according to morph amount.
      wmeshx[tidx][inner] = pct * (other.mesh[tidx][inner].x 
          - mesh[tidx][inner].x) + mesh[tidx][inner].x;
      wmeshy[tidx][inner] = pct * (other.mesh[tidx][inner].y 
          - mesh[tidx][inner].y) + mesh[tidx][inner].y;
      if (wmeshx[tidx][inner] < minx)
      {
        minx = (int)wmeshx[tidx][inner];
      }
      if (wmeshx[tidx][inner] > maxx)
      {
        maxx = (int)wmeshx[tidx][inner];
      }

      if (wmeshy[tidx][inner] < miny)
      {
        miny = (int)wmeshy[tidx][inner];
      }
      if (wmeshy[tidx][inner] > maxy)
      {
        maxy = (int)wmeshy[tidx][inner];
      }
    }
  }
  if (maxx > size.width)
  {
    maxx = size.width;
  }
  if (maxy > size.height)
  {
    maxy = size.height;
  }

  for (int x = 1; x < size.height; x++)
  {
    for (int y = 1; y < size.width; y++)
    {
      // default is the current pixel, for aesthetic reasons.
      cvSetReal2D(mapx, x, y, y);
      cvSetReal2D(mapy, x, y, x);
    }
  }
/*
  int last_tri = 0;
  for (int x = miny; x < maxy; x++) 
  {
    for (int y = minx; y < maxy; y++)
    {
      for (int tidx = 0; tidx < num_triangles; tidx++) 
      {
        float u1, u2, v1, v2;
        // Move mesh points according to morph amount.

        bool test = PointInTriangle(cvPoint2D32f(y,x), 
            cvPoint2D32f(wmeshx[tidx][0],wmeshy[tidx][0]), 
            cvPoint2D32f(wmeshx[tidx][1],wmeshy[tidx][1]), 
            cvPoint2D32f(wmeshx[tidx][2],wmeshy[tidx][2]), &u2, &v2);

        if (test) 
        { 
          if (active[tidx])
          {
            float x2, y2;
            Project(mesh[tidx][0], mesh[tidx][1], mesh[tidx][2], 
                u2, v2, &x2, &y2);
            if (x < mapx->height && y < mapx->width
                && x2 < mapx->height&& y2 < mapy->width)
            {
              cvSetReal2D(mapx, x, y, x2); 
              cvSetReal2D(mapy, x, y, y2);
            }
            crossdissolve[x][y] = true;
            other.crossdissolve[x][y] = true;
          }
          else
          {
            float x2, y2;
            Project(mesh[tidx][0], mesh[tidx][1], mesh[tidx][2], 
                u2, v2, &x2, &y2);
            cvSetReal2D(mapx, x, y, x2);
            cvSetReal2D(mapy, x, y, y2);
            crossdissolve[x][y] = false;
            other.crossdissolve[x][y] = false;
          }
          break;
        }
      }
    }
  }
*/

  for (int tidx = 0; tidx < num_triangles; tidx++) 
  {
    double starty = min(wmeshy[tidx][0], wmeshy[tidx][1]);
    starty = min(starty, wmeshy[tidx][2]);

    double stopy = max(wmeshy[tidx][0], wmeshy[tidx][1]);
    stopy = max(stopy, wmeshy[tidx][2]);

    double startx = min(wmeshx[tidx][0], wmeshx[tidx][1]);
    startx = min(startx, wmeshx[tidx][2]);
    double stopx = max(wmeshx[tidx][0], wmeshx[tidx][1]);
    stopx = max(stopx, wmeshx[tidx][2]);
  
    for (int x = starty; x < stopy; x++) 
    {
      for (int y = startx; y < stopx; y++)
      {
        float u1, u2, v1, v2;
        // Move mesh points according to morph amount.

        bool test = PointInTriangle(cvPoint2D32f(y,x), 
            cvPoint2D32f(wmeshx[tidx][0],wmeshy[tidx][0]), 
            cvPoint2D32f(wmeshx[tidx][1],wmeshy[tidx][1]), 
            cvPoint2D32f(wmeshx[tidx][2],wmeshy[tidx][2]), &u2, &v2);

        if (test) 
        { 
            float x2, y2;
            Project(mesh[tidx][0], mesh[tidx][1], mesh[tidx][2], 
                u2, v2, &x2, &y2);
            if (x < mapx->height && y < mapx->width
                && x2 < mapx->height&& y2 < mapy->width)
            {
              cvSetReal2D(mapx, x, y, x2); 
              cvSetReal2D(mapy, x, y, y2);
            }
            crossdissolve[x][y] = true;
            other.crossdissolve[x][y] = true;
        }
      }
    }
  }

  cvRemap(src, dst1, mapx, mapy, CV_INTER_LINEAR);
  cvReleaseImage(&mapx); 
  cvReleaseImage(&mapy); 

  // Update landmarks -- to newlandmark location
  for (int idx = 0; idx < num_landmarks; idx++)
  {
    landmarks[idx].x = newlandmarks[idx].x;
    landmarks[idx].y = newlandmarks[idx].y;
  }


  return dst1;
}

IplImage *ControlPoints::CrossDissolve3(IplImage *img1, IplImage *img2, IplImage *img3)
{ // Cross Dissolve results

  float min_val = 255;
  srand48(time(0)); // For noise term!

  int noise = 0;
  char *nterm = getenv("NOISE");
  if (nterm != NULL)
  {
    noise = atoi(nterm);
    cout << "Noise is set to " << noise << endl;
  }

  IplImage *img = cvCreateImage(cvGetSize(img1), IPL_DEPTH_32F, 1);
  for (int r = ul_y - 20; r < lr_y + 20; r++) 
  {
    if ((r >= img1->height) || (r >= img2->height) || (r >= img3->height) || (r <= 0))
    {
      continue;
    }
    for (int c = ul_x - 20; c < lr_x + 20; c++) 
    {  
      if ((c >= img1->width) || (c >= img2->width) || (c >= img3->width) || (c <= 0))  
      {
        continue;
      }
      float val3 = cvGetReal2D(img3,r,c);
      float val2 = cvGetReal2D(img2,r,c);
      float val1 = cvGetReal2D(img1,r,c);
      cout << (fabs(val3 - val2)) << endl;
      if (fabs(val3 - val2) > 20) {
        cvSetReal2D(img,r,c,val3);
      }
      else
      {
        cvSetReal2D(img,r,c,val1);
      }
    }
  }

  return img;
}

IplImage *ControlPoints::CrossDissolve(IplImage *img1, IplImage *img2, 
    float dpct) 
{ // Cross Dissolve results

  float min_val = 255;
  srand48(time(0)); // For noise term!

  int noise = 0;
  char *nterm = getenv("NOISE");
  if (nterm != NULL)
  {
    noise = atoi(nterm);
    cout << "Noise is set to " << noise << endl;
  }

  IplImage *img = cvCreateImage(cvGetSize(img1), IPL_DEPTH_32F, 1);
  for (int r = ul_y - 20; r < lr_y + 20; r++) 
  {
    if ((r >= img1->height) || (r >= img2->height))
    {
      continue;
    }
    for (int c = ul_x - 20; c < lr_x + 20; c++) 
    {  
      if ((c >= img1->width) || (c >= img2->width))  
      {
        continue;
      }
/*
      float val = cvGetReal2D(img2,r,c);
      if (drand48() > dpct)
      {
        val = cvGetReal2D(img1, r, c);
      }
*/
      float val = dpct * cvGetReal2D(img2,r,c) 
          + (1 - dpct) * cvGetReal2D(img1,r,c)
          + round(drand48()*noise); //noise;
      if ( val < min_val) {
        min_val = val;
      }
      if (crossdissolve[r][c])
      {
        cvSetReal2D(img,r,c,(int)val);
      }
      else
      {
        cvSetReal2D(img,r,c,cvGetReal2D(img1,r,c));
      }
    }
  }
/*
  // Check min val, scale so that the minimum value is at least 0
  if (min_val < 0)
  {
    for (int r = ul_y - 10; r < lr_y + 10; r++) 
    {
      for (int c = ul_x - 10; c < lr_x + 10; c++) 
      {  
        float val = cvGetReal2D(img,r,c) - min_val;
        cvSetReal2D(img,r,c,(int)val);
      }
    }
  }
*/
  return img;
}

CvPoint2D32f ControlPoints::map(CvPoint2D32f point)
{
  float min_dist = 0;
  int dist_idx = -1;
  float dist;

  for (int idx = 0; idx < num_landmarks; idx++)
  {
    dist = sqrt( ((newlandmarks[idx].x - point.x) * 
        (newlandmarks[idx].x - point.x)) + ((newlandmarks[idx].y - point.y) *
        (newlandmarks[idx].y - point.y)));

    if ((dist_idx == -1) || (dist < min_dist))
    {
      dist_idx = idx;
      min_dist = dist; 
    }
  }

  return landmarks[dist_idx];
}

bool ControlPoints::addValidTriangles(CvPoint2D32f p1, CvPoint2D32f p2, 
    CvPoint2D32f p3)
{
  bool added = false;

  if (isValidPoint(p1) && isValidPoint(p2) && isValidPoint(p3))
  {
    CvPoint2D32f p1_source =  map(p1);
    CvPoint2D32f p2_source =  map(p2);
    CvPoint2D32f p3_source =  map(p3);

    if (!inMesh(p1_source,p2_source,p3_source) 
        && validTriangle(p1_source,p2_source,p3_source))
    {
      addTriangle(mesh[num_triangles++], p1_source, p2_source, p3_source);
      added = true;
    }
  }

  return added;
}

// return true if the two points are equal
bool equal(CvPoint2D32f p1, CvPoint2D32f p2)
{
//  float dst = sqrt((p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y));
//  printf("(%g,%g) - (%g,%g) = %g\n", p1.x, p1.y, p2.x, p2.y, dst);

  return ((p1.x == p2.x) && (p1.y == p2.y));
/*
  if (dst == 0)
  {
    return true;
  }
*/
}

// returns true if there is an edge p1->p2 or p2->p1 in edges
bool isEdge(CvSet *edges, CvPoint2D32f p1, CvPoint2D32f p2)
{
//  for (int idx = 0; idx < edges->total; idx++)
//  {
//    CvQuadEdge2D *edge = (CvQuadEdge2D *)cvGetSetElem(edges, idx);
//    if (edge)
//    {
//      //CvSubdiv2DPoint *org = cvSubdiv2DEdgeOrg((CvSubdiv2DEdge)edge);
//    //  CvSubdiv2DPoint *dst = cvSubdiv2DEdgeDst((CvSubdiv2DEdge)edge);

//      if (equal(org->pt,p1) && equal(dst->pt,p2))
//        return true;
//      if (equal(org->pt,p2) && equal(dst->pt,p1))
//        return true;
//    }
//  }

  return false;
}

/* setSameMesh() -- Sets the meshes to be the same.
 *
 */
void ControlPoints::setSameMesh(ControlPoints& other, float pct)
{
  for (int idx = 0; idx < num_landmarks; idx++)
  {
    newlandmarks[idx].x = pct * (other.landmarks[idx].x - landmarks[idx].x) 
        + landmarks[idx].x;
    newlandmarks[idx].y = pct * (other.landmarks[idx].y - landmarks[idx].y) 
        + landmarks[idx].y;

    other.newlandmarks[idx].x = newlandmarks[idx].x;
    other.newlandmarks[idx].y = newlandmarks[idx].y;
  }

  // Set up triangles!
  CvMemStorage* storage;
  storage = cvCreateMemStorage(0);
  CvSubdiv2D* delaunay;

  delaunay = cvCreateSubdiv2D( CV_SEQ_KIND_SUBDIV2D, sizeof(*delaunay),
      sizeof(CvSubdiv2DPoint), sizeof(CvQuadEdge2D), storage );
  int maxx = max(src->width, other.src->width);
  int maxy = max(src->height, other.src->height);
  cvInitSubdivDelaunay2D( delaunay, cvRect( 0, 0, maxx, maxy));
  CvSubdiv2DEdge edge;

  IplImage *img = cvCloneImage(src);
  for (int idx = 0; idx < num_landmarks; idx++)
  {
    float xval = newlandmarks[idx].x, yval = newlandmarks[idx].y;

    if (xval > 0 && yval > 0 && xval < maxx && yval < maxy) 
    {
      cvSubdivDelaunay2DInsert( delaunay, cvPoint2D32f(xval, yval));
    }
  }

  num_triangles = 0; 
  other.num_triangles = 0; 
  for (int outer = 0; outer < delaunay->edges->total; outer++)
  {
    CvQuadEdge2D *edge = (CvQuadEdge2D *)cvGetSetElem(delaunay->edges, outer);

    if (!edge)
    {
      continue;
    }

    CvSubdiv2DPoint *org = cvSubdiv2DEdgeOrg((CvSubdiv2DEdge)edge);
    CvSubdiv2DPoint *dst = cvSubdiv2DEdgeDst((CvSubdiv2DEdge)edge);
    if (!org || !dst) 
    {
      continue;
    }

    CvPoint2D32f p1 = org->pt;
    CvPoint2D32f p2 = dst->pt;
    cvLine(img, cvPoint(cvRound(org->pt.x), cvRound(org->pt.y)), 
        cvPoint(cvRound(dst->pt.x), cvRound(dst->pt.y)), CV_RGB(255,255,255));

    for (int inner= 0; inner < delaunay->edges->total; inner++)
    {
      if (outer == inner)
      {
        continue;
      }
      CvQuadEdge2D *edge2 = (CvQuadEdge2D *)cvGetSetElem(delaunay->edges, 
          inner);
      if (!edge2)
      {
        continue;
      }
      CvSubdiv2DPoint *org2 = cvSubdiv2DEdgeOrg((CvSubdiv2DEdge)edge2);
      CvSubdiv2DPoint *dst2 = cvSubdiv2DEdgeDst((CvSubdiv2DEdge)edge2);
      if (!org2 || !dst2)
      {
        continue;
      }
      CvPoint2D32f p3 = org2->pt;
      CvPoint2D32f p4 = dst2->pt;

      if (equal(p1, p3))
      { // p1, p2, p4
        // must confirm there is an edge p2->p4
        if (isEdge(delaunay->edges, p2, p4))
        {
          bool a1 = addValidTriangles(p1, p2, p4);
          bool a2 = other.addValidTriangles(p1, p2, p4);
          if (a1 && !a2)
          {
            // Force add
            other.addTriangle(other.mesh[other.num_triangles++], 
                other.map(p1), other.map(p2), other.map(p4));
          }
          if (!a1 && a2)
          {
            // Force add 
            addTriangle(mesh[num_triangles++], 
                map(p1), map(p2), map(p4));
          }
        }
      }

      if (equal(p2, p3))
      { // p1, p2, p4
        // must confirm there is an edge p1->p4
        if (isEdge(delaunay->edges, p1, p4))
        {
          bool a1 = addValidTriangles(p1, p2, p4);
          bool a2 = other.addValidTriangles(p1, p2, p4);
          if (a1 && !a2)
          {
            // Force add
            other.addTriangle(other.mesh[other.num_triangles++], 
                other.map(p1), other.map(p2), other.map(p4));
          }
          if (!a1 && a2)
          {
            // Force add 
            addTriangle(mesh[num_triangles++], 
                map(p1), map(p2), map(p4));
          }
        }
      }

      if (equal(p1, p4))
      { // p1, p2, p3
        // must confirm there is an edge p2->p3
        if (isEdge(delaunay->edges, p2, p3))
        {
          bool a1 = addValidTriangles(p1, p2, p3);
          bool a2 = other.addValidTriangles(p1, p2, p3);
          if (a1 && !a2)
          {
            // Force add
            other.addTriangle(other.mesh[other.num_triangles++], 
                other.map(p1), other.map(p2), other.map(p3));
          }
          if (!a1 && a2)
          {
            // Force add
            addTriangle(mesh[num_triangles++], 
                map(p1), map(p2), map(p3));
          }
        }
      }

      if (equal(p2, p4))
      { // p1, p2, p3
        // must confirm there is an edge p1->p3
        if (isEdge(delaunay->edges, p1, p3))
        {
          bool a1 = addValidTriangles(p1, p2, p3);
          bool a2 = other.addValidTriangles(p1, p2, p3);
          if (a1 && !a2)
          {
            // Force add
            other.addTriangle(other.mesh[other.num_triangles++], 
                other.map(p1), other.map(p2), other.map(p3));
          }
          if (!a1 && a2)
          {
            // Force add
            addTriangle(mesh[num_triangles++], 
                map(p1), map(p2), map(p3));
          }
        }
      }
    }
  }
 // Align triangles -- should not be totally necessary, but for some reason 
 // they are sometimes misaligned.
  for (int tidx = 0; tidx < num_triangles; tidx++)
  {
    for (int mp = 0; mp < 3; mp++)
    {
      int closest_idx = -1;
      float closest = -1;
      
      for (int lmidx = 0; lmidx < num_landmarks; lmidx++)
      {
        float distance= sqrt(((other.mesh[tidx][mp].x - other.landmarks[lmidx].x) * 
            (other.mesh[tidx][mp].x - other.landmarks[lmidx].x))
            + ((other.mesh[tidx][mp].y - other.landmarks[lmidx].y)
               *(other.mesh[tidx][mp].y - other.landmarks[lmidx].y)));
        if ((closest_idx == -1) || (closest > distance))
        {
          closest = distance;
          closest_idx = lmidx;
        }
      } // lmidx
 
      mesh[tidx][mp] = landmarks[closest_idx];
    } // mp
  } // tidx 
}

void ControlPoints::DeactiveEye()
{
  for (int outer = 0; outer < num_triangles; outer++) 
  {
    int num_matches = 0;
    for (int inner = 0; inner < 3; inner++) 
    {
      if (equal(mesh[outer][inner], landmarks[29]))
      {
        active[outer] = false;
      }
    }
  }
}

void ControlPoints::SwapEyebrows()
{
  // right eyebrow landmarks: 17, 18, 19, 20, 21, 22
  // left eyebrow landmarks:  23, 24, 25, 26, 27, 28
  for (int outer = 0; outer < num_triangles; outer++) 
  {
    int num_matches = 0;
    for (int inner = 0; inner < 3; inner++) 
    {
      for (int righteb = 0; righteb <= 15; righteb++)  // eyebrow 15 - 26
      {
        if (equal(mesh[outer][inner], landmarks[righteb]))
        {
          num_matches++;
        }
      }
      if (num_matches >= 1)
      {
        active[outer] = false;
      }
    }
  }
}

/*
 * Doesn't really work very well -- but the same approach could be used to
 * pretty much move any landmark on the face that has a number of landmarks.
 * A notable example is probably the eyebrow or mouth.
 */
void ControlPoints::MoveIris(int iris_dx, int iris_dy)
{
  // Pupil is control points 28, 30, 32, 33, 35, 37
  ControlPoints cp2(subject);

  cp2.landmarks[68].x += iris_dx; cp2.landmarks[68].y += iris_dy;
  cp2.landmarks[69].x += iris_dx; cp2.landmarks[69].y += iris_dy;
  cp2.landmarks[70].x += iris_dx; cp2.landmarks[70].y += iris_dy;
  cp2.landmarks[71].x += iris_dx; cp2.landmarks[71].y += iris_dy;
 
  setSameMesh(cp2, 1);
  IplImage *new_img = Warp(cp2, 1);
  //save("test.jpg",new_img); 
}



IplImage *ControlPoints::CrossDissolve(ControlPoints& other, float wpct, 
    float dpct, bool normalize, bool warp, bool nwarp)
{
  IplImage *img;
  IplImage *img1;
  IplImage *img2;

/*
  int max_width = max(src->width, other.src->width);
  int max_height = max(src->height, other.src->height);
  landmarks[num_landmarks++] = cvPoint2D32f(1,1);
  landmarks[num_landmarks++] = cvPoint2D32f(max_width-1,1);
  landmarks[num_landmarks++] = cvPoint2D32f(max_width-1,max_height-1);
  landmarks[num_landmarks++] = cvPoint2D32f(1,max_height-1);
*/

  if (nwarp)
  {
    // Modify landmarks -- keep only a few.
    int nlidx = 0;
    for (int lmidx=3; lmidx < 17; lmidx++)
    {
      newlandmarks[nlidx] = landmarks[lmidx];
      other.newlandmarks[nlidx++] = other.landmarks[lmidx];
    }
    for (int lmidx=40; lmidx < 50; lmidx++)
    {
      newlandmarks[nlidx] = landmarks[lmidx];
      other.newlandmarks[nlidx++] = other.landmarks[lmidx];
    }

    for (int lmidx=num_landmarks-4; lmidx < num_landmarks; lmidx++)
    {
      newlandmarks[nlidx] = landmarks[lmidx];
      other.newlandmarks[nlidx++] = other.landmarks[lmidx];
    }
  
    for (int lmidx = 0; lmidx < nlidx; lmidx++)
    {
      landmarks[lmidx] = newlandmarks[lmidx];
      other.landmarks[lmidx] = other.newlandmarks[lmidx];
    } 
    num_landmarks = nlidx;
    other.num_landmarks = nlidx;
  }


  if (warp) 
  {
    setSameMesh(other, wpct);
  }

  bool release = true;

  if ((num_landmarks < 2) && (wpct == 0 || (wpct == 1)))
  {
    release = false;
    img1 = src;
    img2 = other.src;
  }
  else if ((num_landmarks < 2) && wpct != 0)
  { 
    cerr << "FATAL: Insufficient control points to warp." << endl;
    exit(0);
  }
  else
  {
    if (warp)
    {
      // Warp both
      img1 = Warp(other,wpct);
      img2 = other.Warp(*this,(1-wpct));
    }
    else
    {
      cout << "WARNING: Will not warp, even though warp percentage was set.";
      cout << endl;
      img1 = src;
      img2 = other.src;
      release = false;
    }
  }
/*
 * if (normalize) 
 * {
 *   SQI(img1);
 *   SQI(img2);
 * }
 */


 //save("img1.jpg",img1);
 //save("img2.jpg",img2);

 
  img = CrossDissolve(img1, img2, dpct);

  if (release) 
  {
    cvReleaseImage(&img1);
    cvReleaseImage(&img2);
  }

  cvReleaseImage(&src);
  src = cvCloneImage(img);
/*
  cvCopy(img,src);
*/
  cvSetImageROI(img, cvRect(ul_x - MARGIN, ul_y - MARGIN, 
      lr_x - ul_x + MARGIN*2, lr_y - ul_y + MARGIN*2));

  if (normalize) 
  {
    SQI(img);
  }

  return img;
}

IplImage *ControlPoints::MoveLandmarks2(ControlPoints& img,  
  ControlPoints &p1, ControlPoints &p2, ControlPoints &texture)
{
  // Move Landmarks --
  for (int idx = 0; idx < num_landmarks - 4; idx++) 
  {
    int newlx = landmarks[idx].x + (p2.landmarks[idx].x - p1.landmarks[idx].x);
    int newly = landmarks[idx].y + (p2.landmarks[idx].y - p1.landmarks[idx].y);
    p1.landmarks[idx].x = newlx;
    p1.landmarks[idx].y = newly;
  }

  setSameMesh(p1, 100);

  CvSize size = cvGetSize(img.src);
  IplImage *dst1 = cvCreateImage(size, IPL_DEPTH_32F, 1);
  IplImage *dst2 = cvCreateImage(size, IPL_DEPTH_32F, 1);
  IplImage *mapx = cvCreateImage(size, IPL_DEPTH_32F, 1);
  IplImage *mapy = cvCreateImage(size, IPL_DEPTH_32F, 1);

  // Initialize maps.
  double wmeshx[num_triangles][3];
  double wmeshy[num_triangles][3];
  int minx = (int)1e10, miny = (int)1e10, maxx = 0, maxy = 0;
  float movement[num_triangles], meanmove = 0;
  for (int tidx = 0; tidx < num_triangles; tidx++) 
  {
    movement[tidx] = 0;
    for (int inner = 0; inner < 3; inner++)
    {
      // Move mesh points according to morph amount.
      wmeshx[tidx][inner] = (p1.mesh[tidx][inner].x 
          - mesh[tidx][inner].x) + mesh[tidx][inner].x;
      wmeshy[tidx][inner] = (p1.mesh[tidx][inner].y 
          - mesh[tidx][inner].y) + mesh[tidx][inner].y;
      if (wmeshx[tidx][inner] < minx)
      {
        minx = (int)wmeshx[tidx][inner];
      }
      if (wmeshx[tidx][inner] > maxx)
      {
        maxx = (int)wmeshx[tidx][inner];
      }

      if (wmeshy[tidx][inner] < miny)
      {
        miny = (int)wmeshy[tidx][inner];
      }
      if (wmeshy[tidx][inner] > maxy)
      {
        maxy = (int)wmeshy[tidx][inner];
      }
      movement[tidx] = movement[tidx] + sqrt((wmeshx[tidx][inner] - mesh[tidx][inner].x)
          * (wmeshx[tidx][inner] - mesh[tidx][inner].x)
          + (wmeshy[tidx][inner] - mesh[tidx][inner].y)
          * (wmeshy[tidx][inner] - mesh[tidx][inner].y));
    }
    meanmove = meanmove + movement[tidx];
  }
  meanmove = meanmove / num_triangles;

  if (maxx > size.width)
  {
    maxx = size.width;
  }
  if (maxy > size.height)
  {
    maxy = size.height;
  }

  for (int x = 1; x < size.height; x++)
  {
    for (int y = 1; y < size.width; y++)
    {
      // default is the current pixel, for aesthetic reasons.
      cvSetReal2D(mapx, x, y, y);
      cvSetReal2D(mapy, x, y, x);
    }
  }

  for (int x = miny; x < maxy; x++) 
  {
    for (int y = minx; y < maxy; y++)
    {
      for (int tidx = 0; tidx < num_triangles; tidx++) 
      {
        float u1, u2, v1, v2;
        // Move mesh points according to morph amount.

        bool test = PointInTriangle(cvPoint2D32f(y,x), 
            cvPoint2D32f(wmeshx[tidx][0],wmeshy[tidx][0]), 
            cvPoint2D32f(wmeshx[tidx][1],wmeshy[tidx][1]), 
            cvPoint2D32f(wmeshx[tidx][2],wmeshy[tidx][2]), &u2, &v2);

        if (test) 
        { 
          if (active[tidx])
          {
            float x2, y2;
            Project(mesh[tidx][0], mesh[tidx][1], mesh[tidx][2], 
                u2, v2, &x2, &y2);
            if (x < mapx->height && y < mapx->width
                && x2 < mapx->height&& y2 < mapy->width)
            {
              cvSetReal2D(mapx, x, y, x2); 
              cvSetReal2D(mapy, x, y, y2);
            }
            crossdissolve[x][y] = true;
          }
          else
          {
            float x2, y2;
            Project(mesh[tidx][0], mesh[tidx][1], mesh[tidx][2], 
                u2, v2, &x2, &y2);
            cvSetReal2D(mapx, x, y, x2);
            cvSetReal2D(mapy, x, y, y2);
            crossdissolve[x][y] = false;
          }
          break;
        }
      }
    }
  }

  cvRemap(src, dst1, mapx, mapy, CV_INTER_LINEAR);
  cvRemap(texture.src, dst2, mapx, mapy, CV_INTER_LINEAR);
  cvReleaseImage(&mapx); 
  cvReleaseImage(&mapy); 

  //dst1 = 0.7*dst1 + 0.3*(p2.src - p1img)
  SQI(dst1); 
  SQI(dst2);
/*
  IplImage *dimg = CrossDissolve(dst1, dst2, 0.40);//CrossDissolve3(dst1, dst2, p2.src);
  return dimg;
*/
  return dst1;
/*
  SQI(dst1);
  return dst1;
*/
}

IplImage *ControlPoints::MoveLandmarks(ControlPoints& img,  
  ControlPoints &p1, ControlPoints &p2, ControlPoints &texture)
{
  setSameMesh(p1, 0); 
  setSameMesh(p2, 0); 

  CvSize size = cvGetSize(img.src);
  IplImage *dst1 = cvCreateImage(size, IPL_DEPTH_32F, 1);
  IplImage *dst2 = cvCreateImage(size, IPL_DEPTH_32F, 1);
  IplImage *mapx = cvCreateImage(size, IPL_DEPTH_32F, 1);
  IplImage *mapy = cvCreateImage(size, IPL_DEPTH_32F, 1);

  // Initialize maps.
  double wmeshx[num_triangles][3];
  double wmeshy[num_triangles][3];
  int minx = (int)1e10, miny = (int)1e10, maxx = 0, maxy = 0;
  float movement[num_triangles], meanmove = 0;
  for (int tidx = 0; tidx < num_triangles; tidx++) 
  {
    movement[tidx] = 0;
    for (int inner = 0; inner < 3; inner++)
    {
      // Move mesh points according to morph amount.
      wmeshx[tidx][inner] = (p2.mesh[tidx][inner].x 
          - p1.mesh[tidx][inner].x) + mesh[tidx][inner].x;
      wmeshy[tidx][inner] = (p2.mesh[tidx][inner].y 
          - p1.mesh[tidx][inner].y) + mesh[tidx][inner].y;
      if (wmeshx[tidx][inner] < minx)
      {
        minx = (int)wmeshx[tidx][inner];
      }
      if (wmeshx[tidx][inner] > maxx)
      {
        maxx = (int)wmeshx[tidx][inner];
      }

      if (wmeshy[tidx][inner] < miny)
      {
        miny = (int)wmeshy[tidx][inner];
      }
      if (wmeshy[tidx][inner] > maxy)
      {
        maxy = (int)wmeshy[tidx][inner];
      }
    }
  }

  if (maxx > size.width)
  {
    maxx = size.width;
  }
  if (maxy > size.height)
  {
    maxy = size.height;
  }

  for (int x = 1; x < size.height; x++)
  {
    for (int y = 1; y < size.width; y++)
    {
      // default is the current pixel, for aesthetic reasons.
      cvSetReal2D(mapx, x, y, y);
      cvSetReal2D(mapy, x, y, x);
    }
  }

  for (int x = miny; x < maxy; x++) 
  {
    for (int y = minx; y < maxy; y++)
    {
      for (int tidx = 0; tidx < num_triangles; tidx++) 
      {
        float u1, u2, v1, v2;
        // Move mesh points according to morph amount.

        bool test = PointInTriangle(cvPoint2D32f(y,x), 
            cvPoint2D32f(wmeshx[tidx][0],wmeshy[tidx][0]), 
            cvPoint2D32f(wmeshx[tidx][1],wmeshy[tidx][1]), 
            cvPoint2D32f(wmeshx[tidx][2],wmeshy[tidx][2]), &u2, &v2);

        if (test) 
        { 
          if (active[tidx])
          {
            float x2, y2;
            Project(mesh[tidx][0], mesh[tidx][1], mesh[tidx][2], 
                u2, v2, &x2, &y2);
            if (x < mapx->height && y < mapx->width
                && x2 < mapx->height&& y2 < mapy->width)
            {
              cvSetReal2D(mapx, x, y, x2); 
              cvSetReal2D(mapy, x, y, y2);
            }
            crossdissolve[x][y] = true;
          }
          else
          {
            float x2, y2;
            Project(mesh[tidx][0], mesh[tidx][1], mesh[tidx][2], 
                u2, v2, &x2, &y2);
            cvSetReal2D(mapx, x, y, x2);
            cvSetReal2D(mapy, x, y, y2);
            crossdissolve[x][y] = false;
          }
          break;
        }
      }
    }
  }

  cvRemap(src, dst1, mapx, mapy, CV_INTER_LINEAR);
  //cvRemap(texture.src, dst2, mapx, mapy, CV_INTER_LINEAR);
  cvReleaseImage(&mapx); 
  cvReleaseImage(&mapy); 

  //dst1 = 0.7*dst1 + 0.3*(p2.src - p1img)
  SQI(dst1); 
  //SQI(dst2);
/*
  IplImage *dimg = CrossDissolve(dst1, dst2, 0.40);//CrossDissolve3(dst1, dst2, p2.src);
  return dimg;
*/
  return dst1;
/*
  SQI(dst1);
  return dst1;
*/
}

IplImage *ControlPoints::CrossDissolve3(ControlPoints& other1, 
    ControlPoints& other2, float wpct12, float dpct12, float wpct23, 
    float dpct23, bool normalize, bool warp)
{
  IplImage *img;
  IplImage *img1;
  IplImage *img2;

  if (num_landmarks < 2 || other1.num_landmarks < 2 || other2.num_landmarks < 2)
  { 
    cerr << "FATAL: Insufficient control points to warp." << endl;
    exit(0);
  }
  else
  {
    // Warp both
    if (warp)
    {
      setSameMesh(other1, wpct12);
    }
    img1 = Warp(other1,wpct12);
    img2 = other1.Warp(*this,(1-wpct12));
/*
    if (normalize)
    {
      SQI(img1);
      SQI(img2);
    }
*/
    src = CrossDissolve(img1, img2, dpct12);
    cvReleaseImage(&img1);
    cvReleaseImage(&img2);

    if (warp)
    {
      setSameMesh(other2, wpct23);
    }
    img1 = Warp(other2,wpct23);
    img2 = other2.Warp(*this,(1-wpct23));
/*
    if (normalize)
    {
      SQI(img1);
      SQI(img2);
    }
*/
    img = CrossDissolve(img1, img2, dpct23);
    cvReleaseImage(&img1);
    cvReleaseImage(&img2);

    if (normalize)
    {
      SQI(img);
    }
    cvSetImageROI(img, cvRect(ul_x, ul_y, lr_x - ul_x, lr_y - ul_y));
  }

  return img;
}
