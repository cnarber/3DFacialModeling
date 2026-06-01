#ifndef IMAGE_H
#define IMAGE_H

#include <fstream>

using namespace std;

#define ENCODE_LEN 10

typedef struct {
    int i;
    int j;
} point;

typedef struct {
   float tl;
   float tr;
   float bl;
   float br;
} curve;

class imgData {
    public:
    imgData(char *filename);
    point center;       // Center of the eye.
    point left;         // left corner of the eye
    point right;        // right corner of the eye
    point bottom;       // bottom of the eye.
    point top;          // top of the eye
};


class image {
private:
  int rows;
  int cols;
  int maxnum;
  char encoding[ENCODE_LEN];
  double *img;
  void getString(ifstream& file, char *str);
  int getInt(ifstream& file);
  void eatwhite(ifstream& file);
  void copy(const image& other);
public:
  image();
  image(const image& other);
  ~image();
  image(int rows, int cols, int maxnum=255);
  image(char *filename);
  bool open(char *filename);
  image& operator=(const image& other);
  image operator/(const image& other);
  inline double *operator[](int i) const { return &img[i*cols]; }
  void replace(image &other);
  void output(char *filename);
  int getPixel(int row, int col) const;
  double getPixelDouble(int row, int col) const;
  double getNoiseEstimate() const;
  void setPixel(int row, int col, double value);
  int getMax() const;
  int getRows() const;
  int getCols() const;
  int setMax(int val);
  void applyDiff(const image&);
  void divide(double den);
  void add(const image& other);
  void diff(const image&);
  void abs();
  void gaus(int box); 
  void gamma(double value);
  float euclideanDistance(const image&);
  float sumSquareDifference(const image&);
  float angularDifference(const image&);
  float cityBlockDist(const image&);
  void cross(int i, int j);
  void minMax();
  void zNorm(double newStd=30);
  void log();
  void modeNorm();
  void deformBrow(imgData data, curve c, int left_brow, int right_brow);
};

#endif
  
  
