#ifndef FACEQUAD_H
#define FACEQUAD_H

#include "facepoint.h"

class FaceQuad
{
public:
    FaceQuad();

private:
    FacePoint * topleft;
    FacePoint * topright;
    FacePoint * bottomright;
    FacePoint * bottomleft;
};

#endif // FACEQUAD_H
