#-------------------------------------------------
#
# Project created by QtCreator 2012-11-08T14:58:38
#
#-------------------------------------------------

QT       += core gui opengl

TARGET = 3DFaceView
TEMPLATE = app


SOURCES += main.cpp\
        mainwindow.cpp \
    gldisplaypanel.cpp \
    delaunaygroup.cpp \
    facepoint.cpp \
    face.cpp \
    meshpoint.cpp \
    meshtri.cpp \
    mesh.cpp

HEADERS  += mainwindow.h \
    gldisplaypanel.h \
    delaunaygroup.h \
    facepoint.h \
    face.h \
    meshpoint.h \
    meshtri.h \
    mesh.h

FORMS    += mainwindow.ui

LIBS += -lGL -lGLU
