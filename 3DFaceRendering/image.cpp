/* image -- Image processing functions
 *
 * Change History:
 */
#include <iostream>
#include <sys/types.h>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>

#include "image.h"

void getString(ifstream& file, char *str);
int getInt(ifstream& file);

// default constructor
image::image() {
  img = NULL;
  rows = 0;
  cols = 0;
}

image::image(const image& other)
{
  img = NULL;
  copy(other);
}

image::image(int r, int c, int max) {
    rows = r;
    cols = c;
    maxnum = max;
    strcpy(encoding, "P2");

    img = (double*)malloc(sizeof(double)*rows*cols);
    for(int r=0; r<rows; r++)
      for(int c=0; c<cols; c++)
        (*this)[r][c] = 0;
}

image::~image()
{
  if(img)
    free(img);
}

// reads in an image from the file.
image::image(char *filename)
{
  img = NULL;
  open(filename);
}

image& image::operator=(const image& other)
{
  copy(other);
  return *this;
}

void image::copy(const image& other)
{
  if(img)
    free(img);

  rows = other.rows;
  cols = other.cols;
  maxnum = other.maxnum;
  strcpy(encoding, other.encoding);
  img = (double*)malloc(sizeof(double)*other.rows*other.cols);
  for(int r=0; r<rows; r++)
    for(int c=0; c<cols; c++)
      (*this)[r][c] = other[r][c];
}

void image::replace(image& other)
{
  if(img)
    free(img);

  rows = other.rows;
  cols = other.cols;
  maxnum = other.maxnum;
  strcpy(encoding, other.encoding);
  img = other.img;

  other.rows = 0;
  other.cols = 0;
  other.img = NULL;
}

bool image::open(char *filename)
{
  if(img)
    free(img);
  
  ifstream file;
  char p;
  
  file.open(filename, ios::in);
  
  getString(file, encoding);
  cols = getInt(file);
  rows = getInt(file);
  maxnum = getInt(file);
  
  img = (double*)malloc(sizeof(double)*rows*cols);

  if (!strcmp(encoding,"P5")) {
    file.get(); // separator.
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
        (*this)[i][j] = (int)file.get();
      }
    }
  }
  else if (!strcmp(encoding,"P2")) {
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
        (*this)[i][j] = getInt(file);
      }
    }
  }
  else {
    cerr << "Undefined encoding " << encoding << endl;
    file.close();
    return false;
  }

  if (file.is_open()) {
    file.close();
  }

  return true;
}

// outputs the file.
void image::output(char *filename) {
    ofstream file;
   
    file.open(filename, ios::out | ios::trunc);

    file << "P2" << "\n";
    file << cols << " " << rows << "\n";
    file << maxnum << "\n";

    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
        //file << setw(4) << floor(out[i][j]); (this is for double)
        file << getPixel(i,j) << " ";
      }
      file << "\n";
    }
    file.close();
}
/*
void image::toSVMFormat(int label, int subsample) {
  float mean = 0, sqrsum = 0, invlength = 1;
  int pixels = 0;
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      mean+= getPixel(i,j);
      pixels++;
    }
  }
  mean /= pixels;

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      setPixel(i,j,getPixel(i,j) - mean);
      sqrsum += (getPixel(i,j) * getPixel(i,j));
    }
  }

  if (sqrsum != 0) {
    invlength = 1/sqrt(sqrsum);
  }

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      float val = getPixel(i,j);
      val *= invlength;
      setPixel(i,j,val);
    }
  }

  for (int i=0; i < rows;i = i + subsample) {
    for (int j=0; j < cols;j = j + subsample) {
      float val = 0;
      for (int rs = 0; rs < subsample; rs++) {
        for (int cs = 0; cs < subsample; cs++) {
          val += getPixel(i + rs,j + cs);
        }
      }
      val /= (subsample * subsample);
      cout << (*this)[i][j] << " ";
    }
  }
  cout << endl <<  label << endl;
}
*/

int image::setMax(int val) {
    maxnum = val;
}

int image::getMax() const{
  return maxnum;
}

// gets the number of rows in the image.
int image::getRows() const{
    return rows;
}

// gets the number of columns in the image.
int image::getCols() const{
    return cols;
}

// gets the pixel.
int image::getPixel(int row, int col) const{
    double val = -1;
    if ((row >= 0) && ( row < rows) && (col >= 0) && (col < cols)) {
        val = (*this)[row][col];
    }
    if(val>255)
      val = 255;
    else if(val<0)
      val = 0;
    return int(val+0.5);
}

double image::getPixelDouble(int row, int col) const
{
  double val = -1;
  if ((row >= 0) && ( row < rows) && (col >= 0) && (col < cols)) {
    val = (*this)[row][col];
  }
  return val;
}

// sets the pixel to the given value.
void image::setPixel(int row, int col, double value) {
    if ((row >= 0) && ( row < rows) && (col >= 0) && (col < cols)) {
        (*this)[row][col] = value;
    }
}

// draws a cross at the given point.
void image::cross(int row, int col) {
    (*this)[row][col] = 255;
    (*this)[row][col+1] = 255;
    (*this)[row][col-1] = 255;
    (*this)[row+1][col] = 255;
    (*this)[row-1][col] = 255;
}

// applies a difference 'mask' to the image.
void image::applyDiff(const image& other) {
    for (int i=0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            (*this)[i][j] = (*this)[i][j] - other[i][j];
        }
    }
}

// divides each of the pixels by a denominator
void image::divide(double den) {
  for (int i=0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      (*this)[i][j] = (*this)[i][j] / den;
    }
  }
}

image image::operator/(const image& other)
{
  image newIm(rows,cols);
  for(int r=0; r<rows; r++)
    for(int c=0; c<cols; c++)
      if(other[r][c]!=0)
        newIm[r][c] = (*this)[r][c]/other[r][c];
      else
        newIm[r][c] = (*this)[r][c]/0.00000001;
  return newIm;
}

// adds the two images.
void image::add(const image& other) {
  for (int i=0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
        (*this)[i][j] = (*this)[i][j] + other[i][j];
      }
  }
}

// computes the differences between the two image.
void image::diff(const image& other) {
  for (int i=0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      (*this)[i][j] = (*this)[i][j] - other[i][j];
    }
  }
}

void image::abs() {
    double val;

    for (int i=0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
        val = (*this)[i][j];
        if (val < 0) {
          (*this)[i][j] = -1 * val;
        }
      }
    }
}

float image::sumSquareDifference(const image& other) {
    float result = 0;
   
    for (int i=0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            float diff = (*this)[i][j] - other[i][j];
            result += (diff * diff);
        }
    }
    return result;
}

float image::euclideanDistance(const image& other) {
    return sqrt(sumSquareDifference(other));
}
/*
double image::getNoiseEstimate()
{
  double noise = 0;
  int ncount = 0;
  for (int r = 1; r < (getRows() - 1); r++)
  {
    for (int c = 1; c < (getCols() - 1); c++)
    {
       double val = ((*this)[r][c] * 8 
           - (*this)[r-1][c-1] - (*this)[r-1][c] - (*this)[r-1][c+1] 
           - (*this)[r+1][c-1] - (*this)[r+1][c] - (*this)[r+1][c+1] 
           - (*this)[r][c-1] - (*this)[r][c+1]);
       noise += val*val;
       ncount++;
    }
  }

  return noise/ncount;
}
*/


float image::angularDifference(const image& other) {
  // angular separation measures the angles between the unit vectors of the two
  // images.  This assumes that these images are both vectors in a very highly
  // dimensional space (R^(32*48))
  float sumprod, sumi1sq, sumi2sq;
  double pix1, pix2;

  sumprod = 0;
  sumi1sq = 0;
  sumi2sq = 0;

  for (int i=0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
           pix1 = (*this)[i][j] + 1;
           pix2 = other[i][j] + 1;
           sumprod += (pix1 * pix2);
           sumi1sq += (pix1 * pix1);
           sumi2sq += (pix2 * pix2);
      }
  }

  // answer is a value from -1 to +1 (like cosine).  Take acos to return
  // an angle (in radians), which gives angular difference.
  return acos(sumprod / sqrt(sumi1sq * sumi2sq));  
}

float image::cityBlockDist(const image& other) {
    float result = 0;
   
    for (int i=0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            float diff = (*this)[i][j] - other[i][j];
            result += fabs(diff);
        }
    }

    return result;
}

// searches for comments and discards them.
void image::eatwhite(ifstream& file) {
    char p;
    char comment[256];

    p = file.peek();

    while (isspace(p) != 0) {
        file.ignore(1);
        p = file.peek();
    }

    while (p == '#') {
        file.getline(comment, 256);
        p = file.peek();
    }
}

void image::gamma(double value) {
    float pixel;
    for (int i = 0; i < rows; i++) {
       for (int j = 0; j < cols; j++) {
           pixel = pow((*this)[i][j], value);
           (*this)[i][j] = (int)(pixel > 255?255:pixel);
       }
    }
}

void image::gaus(int box) {
    double val = 0;
    double scale = 0;
    double **copy = (double**)malloc(sizeof(double*)*rows);
    for(int r=0; r<rows; r++)
      copy[r] = (double*)malloc(sizeof(double)*cols);

    for (int i = 0; i < rows; i++) {
       for (int j = 0; j < cols; j++) {
           copy[i][j] = (*this)[i][j];
       }
    }

    for (int outer=-box; outer < box; outer++) {
        for (int inner=-box; inner < box; inner++) {
            int d = ((outer * outer) + (inner * inner));
            scale += ((1 / sqrt(2 * M_PI)) * exp((float)d / 2));
        }
    }
    
    for (int di = box; di < (rows - box); di++) {
        for (int dj = box; dj < (cols - box); dj++) {
            val = 0;
            for (int outer=-box; outer < box; outer++) {
                for (int inner=-box; inner < box; inner++) {
                    float d = ((outer * outer) + (inner * inner));
                    val += ((1 / sqrt (2 * M_PI)) * exp (d / 2))
                        * copy[di + outer][dj + inner];
                }
            }

            (*this)[di][dj] = (int)(val / scale);
        }
    }
}

// gets an integer token from the input stream.
int image::getInt(ifstream& file) {
   int num;

   eatwhite(file);
   file >> num;

   return num;
}

// Gets a string token from the input stream
void image::getString(ifstream& file, char *str) {
   eatwhite(file);
   file >> str;
}

void image::minMax()
{
  double min = DBL_MAX;
  double max = DBL_MIN;

  for(int r=0; r<rows; r++)
    for(int c=0; c<cols; c++)
    {
      if((*this)[r][c]<min)
        min = (*this)[r][c];
      if((*this)[r][c]>max)
        max = (*this)[r][c];
    }
  
  for(int r=0; r<rows; r++)
    for(int c=0; c<cols; c++)
      (*this)[r][c] = ((*this)[r][c]-min)/(max-min)*maxnum;
}

void image::log()
{
  double norm = maxnum/sqrt(log10(maxnum+1));
  for(int r=0; r<rows; r++)
    for(int c=0; c<cols; c++)
      (*this)[r][c] = sqrt(log10((*this)[r][c]+1))*norm;
}

void image::zNorm(double newStd)
{
  double avg=0;
  double std=0;
  
  //normalize mean and standard deviation
  for(int r=0; r<rows; r++)
    for(int c=0; c<cols; c++)
      avg += (*this)[r][c];
  
  avg /= (rows*cols);
  for(int r=0; r<rows; r++)
    for(int c=0; c<cols; c++)
      std += (((*this)[r][c]-avg)*((*this)[r][c]-avg));
  std = sqrt(std/(rows*cols-1));

  for(int r=0; r<rows; r++)
    for(int c=0; c<cols; c++)
      (*this)[r][c] = ((*this)[r][c]-avg)/(std/newStd)+maxnum/2.0;
}

void image::modeNorm()
{
  int bins[256];
  for(int i=0; i<256; i++)
    bins[i]=0;

  double min = DBL_MAX;
  double max = DBL_MIN;

  for(int r=0; r<rows; r++)
    for(int c=0; c<cols; c++)
    {
      if((*this)[r][c]<min)
        min = (*this)[r][c];
      if((*this)[r][c]>max)
        max = (*this)[r][c];
    }

  int maxCnt = 0;
  int maxIdx = 0;
  for(int r=0; r<rows; r++)
    for(int c=0; c<cols; c++)
    {
      int val = int(((*this)[r][c]-min)/(max-min)*255+0.5);
      bins[val]++;
      if(bins[val]>maxCnt)
      {
        maxCnt = bins[val];
        maxIdx = val;
      }
    }

  for(int r=0; r<rows; r++)
    for(int c=0; c<cols; c++)
      (*this)[r][c] = ((*this)[r][c]-min)/(max-min)*255.0 - maxIdx+128;
}
