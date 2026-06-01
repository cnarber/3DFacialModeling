/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created: Tue Jul 30 11:10:58 2013
**      by: Qt User Interface Compiler version 4.8.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QApplication>
#include <QtGui/QButtonGroup>
#include <QtGui/QCheckBox>
#include <QtGui/QDoubleSpinBox>
#include <QtGui/QGridLayout>
#include <QtGui/QGroupBox>
#include <QtGui/QHeaderView>
#include <QtGui/QLabel>
#include <QtGui/QListWidget>
#include <QtGui/QMainWindow>
#include <QtGui/QMenu>
#include <QtGui/QMenuBar>
#include <QtGui/QPushButton>
#include <QtGui/QSlider>
#include <QtGui/QSpinBox>
#include <QtGui/QStatusBar>
#include <QtGui/QToolBar>
#include <QtGui/QVBoxLayout>
#include <QtGui/QWidget>
#include <gldisplaypanel.h>
#include <imageWidget.h>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionChange_Working_Directory;
    QAction *actionLoad_Specific_Image;
    QWidget *centralWidget;
    QGridLayout *gridLayout;
    QGroupBox *imageGBox;
    QGridLayout *gridLayout_2;
    imageWidget *colorWidget;
    GLDisplayPanel *hyperspecWidget;
    QGroupBox *optionsGBox;
    QVBoxLayout *verticalLayout;
    QListWidget *listWidget;
    QWidget *widget;
    QGridLayout *gridLayout_3;
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QCheckBox *checkBox;
    QCheckBox *checkBox_2;
    QSpinBox *spinBox_2;
    QDoubleSpinBox *doubleSpinBox;
    QSpinBox *spinBox;
    QPushButton *pushButton;
    QCheckBox *checkBox_3;
    QGroupBox *groupBox;
    QGridLayout *gridLayout_4;
    QLabel *label_4;
    QDoubleSpinBox *doubleSpinBox_2;
    QLabel *label_5;
    QDoubleSpinBox *doubleSpinBox_3;
    QLabel *label_6;
    QDoubleSpinBox *doubleSpinBox_4;
    QLabel *label_7;
    QLabel *label_8;
    QDoubleSpinBox *doubleSpinBox_5;
    QDoubleSpinBox *doubleSpinBox_6;
    QPushButton *pushButton_2;
    imageWidget *testerWidget;
    QSlider *horizontalSlider;
    QMenuBar *menuBar;
    QMenu *menuFile;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1025, 691);
        actionChange_Working_Directory = new QAction(MainWindow);
        actionChange_Working_Directory->setObjectName(QString::fromUtf8("actionChange_Working_Directory"));
        actionLoad_Specific_Image = new QAction(MainWindow);
        actionLoad_Specific_Image->setObjectName(QString::fromUtf8("actionLoad_Specific_Image"));
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        centralWidget->setStyleSheet(QString::fromUtf8("QGroupBox { \n"
"     border: 2px solid gray; \n"
"     border-radius: 3px; \n"
"	padding-top:10px\n"
" } \n"
"QGroupBox::title { \n"
"    background-color: transparent;\n"
"     subcontrol-position: top left; /* position at the top left*/ \n"
"     padding:2 8px;\n"
" } "));
        gridLayout = new QGridLayout(centralWidget);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        imageGBox = new QGroupBox(centralWidget);
        imageGBox->setObjectName(QString::fromUtf8("imageGBox"));
        gridLayout_2 = new QGridLayout(imageGBox);
        gridLayout_2->setSpacing(6);
        gridLayout_2->setContentsMargins(11, 11, 11, 11);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        colorWidget = new imageWidget(imageGBox);
        colorWidget->setObjectName(QString::fromUtf8("colorWidget"));

        gridLayout_2->addWidget(colorWidget, 0, 0, 2, 1);

        hyperspecWidget = new GLDisplayPanel(imageGBox);
        hyperspecWidget->setObjectName(QString::fromUtf8("hyperspecWidget"));

        gridLayout_2->addWidget(hyperspecWidget, 0, 1, 2, 2);

        gridLayout_2->setColumnStretch(0, 6);
        gridLayout_2->setColumnStretch(2, 5);

        gridLayout->addWidget(imageGBox, 0, 0, 2, 1);

        optionsGBox = new QGroupBox(centralWidget);
        optionsGBox->setObjectName(QString::fromUtf8("optionsGBox"));
        optionsGBox->setAutoFillBackground(false);
        optionsGBox->setStyleSheet(QString::fromUtf8(""));
        optionsGBox->setFlat(false);
        optionsGBox->setCheckable(false);
        verticalLayout = new QVBoxLayout(optionsGBox);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        listWidget = new QListWidget(optionsGBox);
        listWidget->setObjectName(QString::fromUtf8("listWidget"));

        verticalLayout->addWidget(listWidget);


        gridLayout->addWidget(optionsGBox, 0, 1, 2, 1);

        widget = new QWidget(centralWidget);
        widget->setObjectName(QString::fromUtf8("widget"));
        gridLayout_3 = new QGridLayout(widget);
        gridLayout_3->setSpacing(6);
        gridLayout_3->setContentsMargins(11, 11, 11, 11);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        label = new QLabel(widget);
        label->setObjectName(QString::fromUtf8("label"));

        gridLayout_3->addWidget(label, 1, 1, 1, 1);

        label_2 = new QLabel(widget);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        gridLayout_3->addWidget(label_2, 2, 1, 1, 1);

        label_3 = new QLabel(widget);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        gridLayout_3->addWidget(label_3, 3, 1, 1, 1);

        checkBox = new QCheckBox(widget);
        checkBox->setObjectName(QString::fromUtf8("checkBox"));

        gridLayout_3->addWidget(checkBox, 4, 1, 1, 1);

        checkBox_2 = new QCheckBox(widget);
        checkBox_2->setObjectName(QString::fromUtf8("checkBox_2"));

        gridLayout_3->addWidget(checkBox_2, 4, 2, 1, 1);

        spinBox_2 = new QSpinBox(widget);
        spinBox_2->setObjectName(QString::fromUtf8("spinBox_2"));
        spinBox_2->setMaximum(2);
        spinBox_2->setValue(1);

        gridLayout_3->addWidget(spinBox_2, 3, 2, 1, 1);

        doubleSpinBox = new QDoubleSpinBox(widget);
        doubleSpinBox->setObjectName(QString::fromUtf8("doubleSpinBox"));
        doubleSpinBox->setDecimals(1);
        doubleSpinBox->setMaximum(1000);
        doubleSpinBox->setSingleStep(5);
        doubleSpinBox->setValue(100);

        gridLayout_3->addWidget(doubleSpinBox, 2, 2, 1, 1);

        spinBox = new QSpinBox(widget);
        spinBox->setObjectName(QString::fromUtf8("spinBox"));
        spinBox->setMaximum(50);
        spinBox->setValue(4);

        gridLayout_3->addWidget(spinBox, 1, 2, 1, 1);

        pushButton = new QPushButton(widget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));

        gridLayout_3->addWidget(pushButton, 5, 2, 1, 1);

        checkBox_3 = new QCheckBox(widget);
        checkBox_3->setObjectName(QString::fromUtf8("checkBox_3"));
        checkBox_3->setChecked(true);

        gridLayout_3->addWidget(checkBox_3, 5, 1, 1, 1);

        groupBox = new QGroupBox(widget);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout_4 = new QGridLayout(groupBox);
        gridLayout_4->setSpacing(6);
        gridLayout_4->setContentsMargins(11, 11, 11, 11);
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        label_4 = new QLabel(groupBox);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        gridLayout_4->addWidget(label_4, 0, 0, 1, 1);

        doubleSpinBox_2 = new QDoubleSpinBox(groupBox);
        doubleSpinBox_2->setObjectName(QString::fromUtf8("doubleSpinBox_2"));
        doubleSpinBox_2->setMaximum(360);

        gridLayout_4->addWidget(doubleSpinBox_2, 0, 1, 1, 1);

        label_5 = new QLabel(groupBox);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        gridLayout_4->addWidget(label_5, 1, 0, 1, 1);

        doubleSpinBox_3 = new QDoubleSpinBox(groupBox);
        doubleSpinBox_3->setObjectName(QString::fromUtf8("doubleSpinBox_3"));
        doubleSpinBox_3->setMaximum(360);

        gridLayout_4->addWidget(doubleSpinBox_3, 1, 1, 1, 1);

        label_6 = new QLabel(groupBox);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        gridLayout_4->addWidget(label_6, 2, 0, 1, 1);

        doubleSpinBox_4 = new QDoubleSpinBox(groupBox);
        doubleSpinBox_4->setObjectName(QString::fromUtf8("doubleSpinBox_4"));
        doubleSpinBox_4->setMinimum(-10000);
        doubleSpinBox_4->setMaximum(10000);
        doubleSpinBox_4->setSingleStep(10);

        gridLayout_4->addWidget(doubleSpinBox_4, 2, 1, 1, 1);

        label_7 = new QLabel(groupBox);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        gridLayout_4->addWidget(label_7, 0, 2, 1, 1);

        label_8 = new QLabel(groupBox);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        gridLayout_4->addWidget(label_8, 1, 2, 1, 1);

        doubleSpinBox_5 = new QDoubleSpinBox(groupBox);
        doubleSpinBox_5->setObjectName(QString::fromUtf8("doubleSpinBox_5"));
        doubleSpinBox_5->setMinimum(-1000);
        doubleSpinBox_5->setMaximum(1000);

        gridLayout_4->addWidget(doubleSpinBox_5, 0, 3, 1, 1);

        doubleSpinBox_6 = new QDoubleSpinBox(groupBox);
        doubleSpinBox_6->setObjectName(QString::fromUtf8("doubleSpinBox_6"));
        doubleSpinBox_6->setMinimum(-1000);
        doubleSpinBox_6->setMaximum(1000);

        gridLayout_4->addWidget(doubleSpinBox_6, 1, 3, 1, 1);


        gridLayout_3->addWidget(groupBox, 1, 3, 4, 1);

        pushButton_2 = new QPushButton(widget);
        pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));

        gridLayout_3->addWidget(pushButton_2, 5, 3, 1, 1);

        testerWidget = new imageWidget(widget);
        testerWidget->setObjectName(QString::fromUtf8("testerWidget"));

        gridLayout_3->addWidget(testerWidget, 1, 0, 5, 1);

        horizontalSlider = new QSlider(widget);
        horizontalSlider->setObjectName(QString::fromUtf8("horizontalSlider"));
        horizontalSlider->setMaximum(255);
        horizontalSlider->setOrientation(Qt::Horizontal);

        gridLayout_3->addWidget(horizontalSlider, 0, 0, 1, 4);


        gridLayout->addWidget(widget, 2, 0, 1, 2);

        gridLayout->setRowStretch(0, 2);
        gridLayout->setColumnStretch(0, 5);
        MainWindow->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 1025, 25));
        menuFile = new QMenu(menuBar);
        menuFile->setObjectName(QString::fromUtf8("menuFile"));
        MainWindow->setMenuBar(menuBar);
        mainToolBar = new QToolBar(MainWindow);
        mainToolBar->setObjectName(QString::fromUtf8("mainToolBar"));
        MainWindow->addToolBar(Qt::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(MainWindow);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        MainWindow->setStatusBar(statusBar);

        menuBar->addAction(menuFile->menuAction());
        menuFile->addAction(actionChange_Working_Directory);
        menuFile->addAction(actionLoad_Specific_Image);

        retranslateUi(MainWindow);
        QObject::connect(listWidget, SIGNAL(currentTextChanged(QString)), MainWindow, SLOT(SetImage(QString)));
        QObject::connect(spinBox, SIGNAL(valueChanged(int)), MainWindow, SLOT(setFaceBuffer(int)));
        QObject::connect(doubleSpinBox, SIGNAL(valueChanged(double)), MainWindow, SLOT(setExtrusion(double)));
        QObject::connect(spinBox_2, SIGNAL(valueChanged(int)), MainWindow, SLOT(setSmoothingPasses(int)));
        QObject::connect(checkBox_3, SIGNAL(toggled(bool)), MainWindow, SLOT(changeBackgroundDisplay(bool)));
        QObject::connect(checkBox_2, SIGNAL(toggled(bool)), MainWindow, SLOT(changeDisplayBuffer(bool)));
        QObject::connect(checkBox, SIGNAL(toggled(bool)), MainWindow, SLOT(changeDisplayMesh(bool)));
        QObject::connect(hyperspecWidget, SIGNAL(yAngChange(double)), doubleSpinBox_2, SLOT(setValue(double)));
        QObject::connect(hyperspecWidget, SIGNAL(xAngChange(double)), doubleSpinBox_3, SLOT(setValue(double)));
        QObject::connect(hyperspecWidget, SIGNAL(zoomChange(double)), doubleSpinBox_4, SLOT(setValue(double)));
        QObject::connect(doubleSpinBox_2, SIGNAL(valueChanged(double)), hyperspecWidget, SLOT(modYAng(double)));
        QObject::connect(doubleSpinBox_3, SIGNAL(valueChanged(double)), hyperspecWidget, SLOT(modXAng(double)));
        QObject::connect(doubleSpinBox_4, SIGNAL(valueChanged(double)), hyperspecWidget, SLOT(modZoom(double)));
        QObject::connect(pushButton, SIGNAL(clicked()), hyperspecWidget, SLOT(saveImage()));
        QObject::connect(hyperspecWidget, SIGNAL(messageOut(QString)), MainWindow, SLOT(messageIn(QString)));
        QObject::connect(doubleSpinBox_5, SIGNAL(valueChanged(double)), hyperspecWidget, SLOT(modXTrans(double)));
        QObject::connect(doubleSpinBox_6, SIGNAL(valueChanged(double)), hyperspecWidget, SLOT(modYTrans(double)));
        QObject::connect(hyperspecWidget, SIGNAL(xTransChange(double)), doubleSpinBox_5, SLOT(setValue(double)));
        QObject::connect(hyperspecWidget, SIGNAL(yTransChange(double)), doubleSpinBox_6, SLOT(setValue(double)));
        QObject::connect(pushButton_2, SIGNAL(clicked()), MainWindow, SLOT(renderAllImages()));
        QObject::connect(actionChange_Working_Directory, SIGNAL(triggered()), MainWindow, SLOT(changeWorkingDirectory()));
        QObject::connect(actionLoad_Specific_Image, SIGNAL(triggered()), MainWindow, SLOT(loadSpecificImage()));
        QObject::connect(horizontalSlider, SIGNAL(sliderMoved(int)), MainWindow, SLOT(changeNoseThresh(int)));

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "MainWindow", 0, QApplication::UnicodeUTF8));
        actionChange_Working_Directory->setText(QApplication::translate("MainWindow", "Change Working Directory...", 0, QApplication::UnicodeUTF8));
        actionLoad_Specific_Image->setText(QApplication::translate("MainWindow", "Load Specific Image...", 0, QApplication::UnicodeUTF8));
        imageGBox->setTitle(QApplication::translate("MainWindow", "Loaded Images:", 0, QApplication::UnicodeUTF8));
        optionsGBox->setTitle(QApplication::translate("MainWindow", "Images In Directory", 0, QApplication::UnicodeUTF8));
        label->setText(QApplication::translate("MainWindow", "Surround Face Buffer:", 0, QApplication::UnicodeUTF8));
        label_2->setText(QApplication::translate("MainWindow", "Face Extrusion:", 0, QApplication::UnicodeUTF8));
        label_3->setText(QApplication::translate("MainWindow", "Number Of Smoothing Passes:", 0, QApplication::UnicodeUTF8));
        checkBox->setText(QApplication::translate("MainWindow", "Display Face Mesh", 0, QApplication::UnicodeUTF8));
        checkBox_2->setText(QApplication::translate("MainWindow", "Display Face Buffer", 0, QApplication::UnicodeUTF8));
        pushButton->setText(QApplication::translate("MainWindow", "Save Rendered Image", 0, QApplication::UnicodeUTF8));
        checkBox_3->setText(QApplication::translate("MainWindow", "Display Non-Face Background", 0, QApplication::UnicodeUTF8));
        groupBox->setTitle(QApplication::translate("MainWindow", "3D Render View", 0, QApplication::UnicodeUTF8));
        label_4->setText(QApplication::translate("MainWindow", "Y-axis Rot", 0, QApplication::UnicodeUTF8));
        label_5->setText(QApplication::translate("MainWindow", "X-Axis Rot", 0, QApplication::UnicodeUTF8));
        label_6->setText(QApplication::translate("MainWindow", "Zoom", 0, QApplication::UnicodeUTF8));
        label_7->setText(QApplication::translate("MainWindow", "X Trans", 0, QApplication::UnicodeUTF8));
        label_8->setText(QApplication::translate("MainWindow", "Y Trans", 0, QApplication::UnicodeUTF8));
        pushButton_2->setText(QApplication::translate("MainWindow", "Render All Loaded Images to Files", 0, QApplication::UnicodeUTF8));
        menuFile->setTitle(QApplication::translate("MainWindow", "File", 0, QApplication::UnicodeUTF8));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
