#ifndef CONTROL_POINTS_HPP
#define CONTROL_POINTS_HPP

#include <opencv/cv.h>
#include <opencv/ml.h>
#include <opencv/highgui.h>
#include <iostream>
#include <algorithm>

#include "image.h"

#define MAX_TRI 1000
#define MAX_LANDMARK 200
#define FACE 1
#define EYES 2
#define EYESMOUTH 3

#define MARGIN 10

class ControlPoints
{
  // borders the area of interest
  char *subject;
  CvPoint2D32f left_eye, right_eye;       // Middle of the iris of the eyes

  bool crossdissolve[640][480];
  bool active[MAX_TRI];
  CvPoint2D32f landmarks[MAX_LANDMARK];
  CvPoint2D32f newlandmarks[MAX_LANDMARK];
  CvPoint2D32f mesh[MAX_TRI][3];
  int points[MAX_TRI];
  float mean[MAX_TRI];
  float std[MAX_TRI];

  int num_triangles;
  int num_landmarks;
  bool inMesh(CvPoint2D32f p1, CvPoint2D32f p2, CvPoint2D32f p3);
  void addTriangle(CvPoint2D32f *mesh, CvPoint2D32f s1, CvPoint2D32f s2, 
      CvPoint2D32f s3);

  void rotTransScale();
  void computeTriangleStats();
  void FixLandmarkPoints();
  void MeshNorm(ControlPoints& other);

  // Rotation stuff.
  float a, b, c, d, e, f;

  // [x] = [a b] [x1] + [e]
  // [y]   [c d] [y1]   [f]

  IplImage *CrossDissolve(IplImage *img1, IplImage *img2, float dpct);
  IplImage *CrossDissolve3(IplImage *img1, IplImage *img2, IplImage *img3);
  bool isValidPoint(CvPoint2D32f p);
  bool isPointEqual(CvPoint2D32f p1, CvPoint2D32f p2);
  bool validTriangle(CvPoint2D32f p1, CvPoint2D32f p2, CvPoint2D32f p3);
  bool addValidTriangles(CvPoint2D32f p1, CvPoint2D32f p2, CvPoint2D32f p3);
  void setSameMesh(ControlPoints& other, float pct);
  CvPoint2D32f map(CvPoint2D32f point);
  void SwapEyebrows();
  void DeactiveEye();
  void MoveIris(int iris_dx, int iris_dy);

public:
  int ul_x, ul_y, lr_x, lr_y;
  void setFaceRegion();
  void setEyesRegion();
  void setEyesMouthRegion();
  void poseNorm(int);

  IplImage *Warp(ControlPoints& other, float pct);
  IplImage *Warp2(ControlPoints& other, float pct);
  IplImage *src;
  void SetControlPoint(int x, int y);
  void flop();
  void lswap(int l1, int l2);
  ControlPoints(char *subject, bool flopsrc = false, int move_left_x = 0, 
      int move_left_y = 0, int move_right_x = 0, int move_right_y = 0, 
      int type = EYES);
  ControlPoints(int left_eye_x, int left_eye_y, int right_eye_x, int right_eye_y, 
      image &im);
  ~ControlPoints();
  void DrawMesh(char *output_fname);
  IplImage *MoveLandmarks(ControlPoints& img,  ControlPoints &p1, 
      ControlPoints &p2, ControlPoints &texture);
  IplImage *MoveLandmarks2(ControlPoints& img,  ControlPoints &p1, 
      ControlPoints &p2, ControlPoints &texture);
  IplImage *CrossDissolve(ControlPoints& other, float wpct, float dpct, bool normalize=true, bool warp=true, bool nwarp=false);
  IplImage *CrossDissolve2(ControlPoints& other, float wpct, float dpct);
  IplImage *CrossDissolve3(ControlPoints& other1, ControlPoints& other2, 
      float wpct12, float dpct12, float wpct23, float dpct23, 
      bool normalize=true, bool warp=true);
 
  // Various normalization routines
  void zNorm(IplImage *img, double newStd);
  void beqGamma(IplImage *im);
  void SQI(IplImage *im);
};

#endif
