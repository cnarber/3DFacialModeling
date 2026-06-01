#-------------------------------------------------
#
# Project created by QtCreator 2012-03-02T12:45:51
#
#-------------------------------------------------

QT       += core gui opengl

TARGET = 3DFaceRendering
TEMPLATE = app

STASMLOC = /home/<home_dir>/stasm3.1/

SOURCES += main.cpp\
        mainwindow.cpp \
    MatToQImage.cpp \
    imageWidget.cpp \
    gldisplaypanel.cpp \
$${STASMLOC}stasm/asmsearch.cpp\
$${STASMLOC}stasm/atface.cpp\
$${STASMLOC}stasm/err.cpp\
$${STASMLOC}stasm/imshape.cpp\
$${STASMLOC}stasm/initasm.cpp\
$${STASMLOC}stasm/landmarks.cpp\
$${STASMLOC}stasm/marki.cpp\
$${STASMLOC}stasm/prof.cpp\
$${STASMLOC}stasm/readasm.cpp\
$${STASMLOC}stasm/readconf.cpp\
$${STASMLOC}stasm/release.cpp\
$${STASMLOC}stasm/rowley.cpp\
$${STASMLOC}stasm/rowleyhand.cpp\
$${STASMLOC}stasm/safe_alloc.cpp\
$${STASMLOC}stasm/shapefile.cpp\
$${STASMLOC}stasm/shapemodel.cpp\
$${STASMLOC}stasm/sparsemat.cpp\
$${STASMLOC}stasm/startshape.cpp\
$${STASMLOC}stasm/stasm.cpp\
$${STASMLOC}stasm/tab.cpp\
$${STASMLOC}stasm/util.cpp\
$${STASMLOC}stasm/violajones.cpp\
$${STASMLOC}stasm/vjhand.cpp\
$${STASMLOC}tasm/detav.cpp\
$${STASMLOC}tasm/eyesynth.cpp\
$${STASMLOC}tasm/mrand.cpp\
$${STASMLOC}tasm/proftrain.cpp\
$${STASMLOC}tasm/tasmshapes.cpp\
$${STASMLOC}tasm/tasm.cpp\
$${STASMLOC}tasm/tcovar.cpp\
$${STASMLOC}mat/mat.cpp\
$${STASMLOC}mat/matvec.cpp\
$${STASMLOC}mat/mchol.cpp\
$${STASMLOC}image/imequalize.cpp\
$${STASMLOC}image/imfile.cpp\
$${STASMLOC}image/imgiven.cpp\
$${STASMLOC}image/imutil.cpp\
$${STASMLOC}image/imwrite.cpp\
$${STASMLOC}image/jpegutil.cpp\
$${STASMLOC}image/rgbimutil.cpp\
$${STASMLOC}rowley/find.cpp\
$${STASMLOC}rowley/follow.cpp\
$${STASMLOC}rowley/forward.cpp\
$${STASMLOC}rowley/initnet.cpp\
$${STASMLOC}rowley/list.cpp\
$${STASMLOC}rowley/search.cpp\
$${STASMLOC}rowley/tclHash.c \
    glm.cpp


HEADERS  += mainwindow.h \
    MatToQImage.h \
    imageWidget.h \
    gldisplaypanel.h \
    glm.h

INCLUDEPATH+=$${STASMLOC}gsl \
    $${STASMLOC}gsl/gsl \
    $${STASMLOC}image \
    $${STASMLOC}mat \
    $${STASMLOC}rowley \
    $${STASMLOC}stasm \
    $${STASMLOC}tasm\
    /usr/local/include/opencv

FORMS    += mainwindow.ui \
    colorimgwidget.ui

LIBS +=  -lGLEW -lGL -lGLU -lm -lopencv_core -lopencv_imgproc -lopencv_highgui -lopencv_ml -lopencv_video -lopencv_features2d -lopencv_calib3d -lopencv_objdetect -lopencv_contrib -lopencv_legacy -lopencv_flann -lgsl -lgslcblas -ljpeg
