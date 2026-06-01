/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created: Fri Mar 13 14:38:34 2015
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
#include <QtGui/QFrame>
#include <QtGui/QGridLayout>
#include <QtGui/QGroupBox>
#include <QtGui/QHeaderView>
#include <QtGui/QLabel>
#include <QtGui/QListWidget>
#include <QtGui/QMainWindow>
#include <QtGui/QMenuBar>
#include <QtGui/QPushButton>
#include <QtGui/QRadioButton>
#include <QtGui/QSpacerItem>
#include <QtGui/QSpinBox>
#include <QtGui/QStatusBar>
#include <QtGui/QTabWidget>
#include <QtGui/QToolBar>
#include <QtGui/QWidget>
#include <gldisplaypanel.h>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralWidget;
    QGridLayout *gridLayout;
    GLDisplayPanel *glWidget;
    QTabWidget *tabWidget;
    QWidget *tab;
    QGridLayout *gridLayout_7;
    QListWidget *listWidget;
    QWidget *tab_2;
    QGridLayout *gridLayout_8;
    QListWidget *mlistWidget;
    QTabWidget *tabWidget_2;
    QWidget *tab_3;
    QGridLayout *gridLayout_10;
    QGroupBox *groupBox_4;
    QGridLayout *gridLayout_11;
    QCheckBox *checkBox_12;
    QRadioButton *aLEyeRBtn;
    QRadioButton *aNRBtn;
    QPushButton *pushButton_8;
    QLabel *label_13;
    QLabel *label_14;
    QLabel *label_15;
    QDoubleSpinBox *aLEyeXBox;
    QDoubleSpinBox *aLEyeYBox;
    QDoubleSpinBox *aLEyeZBox;
    QDoubleSpinBox *aNoseXBox;
    QDoubleSpinBox *aNoseYBox;
    QDoubleSpinBox *aNoseZBox;
    QDoubleSpinBox *aREyeYBox;
    QDoubleSpinBox *aREyeXBox;
    QRadioButton *aREyeRBtn;
    QDoubleSpinBox *aREyeZBox;
    QGroupBox *groupBox_8;
    QGridLayout *gridLayout_15;
    QPushButton *pushButton_6;
    QPushButton *pushButton_7;
    QSpacerItem *verticalSpacer;
    QPushButton *pushButton_9;
    QSpacerItem *verticalSpacer_3;
    QWidget *tab_4;
    QGridLayout *gridLayout_9;
    QPushButton *pushButton_3;
    QPushButton *pushButton_4;
    QSpacerItem *verticalSpacer_2;
    QSpacerItem *verticalSpacer_4;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout_6;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_9;
    QRadioButton *lEyeRBtn;
    QDoubleSpinBox *dsb0x;
    QDoubleSpinBox *dsb0y;
    QDoubleSpinBox *dsb0z;
    QCheckBox *checkBox_8;
    QDoubleSpinBox *miscDSBX;
    QRadioButton *rEyeRBtn;
    QRadioButton *noseRBtn;
    QDoubleSpinBox *dsb1z;
    QDoubleSpinBox *dsb1y;
    QDoubleSpinBox *dsb69y;
    QDoubleSpinBox *miscDSBZ;
    QSpinBox *pIndSBox;
    QDoubleSpinBox *dsb69x;
    QDoubleSpinBox *dsb69z;
    QDoubleSpinBox *dsb1x;
    QDoubleSpinBox *miscDSBY;
    QRadioButton *miscRBtn;
    QPushButton *pushButton;
    QGroupBox *groupBox_6;
    QGridLayout *gridLayout_13;
    QLabel *label_11;
    QDoubleSpinBox *doubleSpinBox_7;
    QCheckBox *checkBox_4;
    QSpinBox *subSampSpin;
    QLabel *label_12;
    QPushButton *pushButton_2;
    QWidget *widget;
    QGridLayout *gridLayout_2;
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
    QGroupBox *groupBox_5;
    QGridLayout *gridLayout_12;
    QRadioButton *radioButton_4;
    QLabel *label;
    QDoubleSpinBox *doubleSpinBox;
    QRadioButton *radioButton_7;
    QRadioButton *radioButton_5;
    QCheckBox *checkBox_5;
    QRadioButton *radioButton_6;
    QRadioButton *radioButton_8;
    QFrame *line;
    QGroupBox *groupBox_7;
    QGridLayout *gridLayout_14;
    QCheckBox *checkBox;
    QSpacerItem *verticalSpacer_5;
    QCheckBox *checkBox_2;
    QCheckBox *checkBox_3;
    QCheckBox *checkBox_6;
    QGroupBox *groupBox_3;
    QGridLayout *gridLayout_3;
    QCheckBox *checkBox_7;
    QPushButton *pushButton_5;
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1321, 812);
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        gridLayout = new QGridLayout(centralWidget);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        glWidget = new GLDisplayPanel(centralWidget);
        glWidget->setObjectName(QString::fromUtf8("glWidget"));

        gridLayout->addWidget(glWidget, 0, 0, 1, 1);

        tabWidget = new QTabWidget(centralWidget);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        gridLayout_7 = new QGridLayout(tab);
        gridLayout_7->setSpacing(6);
        gridLayout_7->setContentsMargins(11, 11, 11, 11);
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        listWidget = new QListWidget(tab);
        listWidget->setObjectName(QString::fromUtf8("listWidget"));

        gridLayout_7->addWidget(listWidget, 0, 0, 1, 1);

        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        gridLayout_8 = new QGridLayout(tab_2);
        gridLayout_8->setSpacing(6);
        gridLayout_8->setContentsMargins(11, 11, 11, 11);
        gridLayout_8->setObjectName(QString::fromUtf8("gridLayout_8"));
        mlistWidget = new QListWidget(tab_2);
        mlistWidget->setObjectName(QString::fromUtf8("mlistWidget"));

        gridLayout_8->addWidget(mlistWidget, 0, 0, 1, 1);

        tabWidget->addTab(tab_2, QString());

        gridLayout->addWidget(tabWidget, 0, 1, 1, 1);

        tabWidget_2 = new QTabWidget(centralWidget);
        tabWidget_2->setObjectName(QString::fromUtf8("tabWidget_2"));
        tab_3 = new QWidget();
        tab_3->setObjectName(QString::fromUtf8("tab_3"));
        gridLayout_10 = new QGridLayout(tab_3);
        gridLayout_10->setSpacing(6);
        gridLayout_10->setContentsMargins(11, 11, 11, 11);
        gridLayout_10->setObjectName(QString::fromUtf8("gridLayout_10"));
        groupBox_4 = new QGroupBox(tab_3);
        groupBox_4->setObjectName(QString::fromUtf8("groupBox_4"));
        gridLayout_11 = new QGridLayout(groupBox_4);
        gridLayout_11->setSpacing(6);
        gridLayout_11->setContentsMargins(11, 11, 11, 11);
        gridLayout_11->setObjectName(QString::fromUtf8("gridLayout_11"));
        checkBox_12 = new QCheckBox(groupBox_4);
        checkBox_12->setObjectName(QString::fromUtf8("checkBox_12"));

        gridLayout_11->addWidget(checkBox_12, 0, 0, 1, 1);

        aLEyeRBtn = new QRadioButton(groupBox_4);
        aLEyeRBtn->setObjectName(QString::fromUtf8("aLEyeRBtn"));
        aLEyeRBtn->setChecked(true);

        gridLayout_11->addWidget(aLEyeRBtn, 2, 0, 1, 1);

        aNRBtn = new QRadioButton(groupBox_4);
        aNRBtn->setObjectName(QString::fromUtf8("aNRBtn"));

        gridLayout_11->addWidget(aNRBtn, 7, 0, 1, 1);

        pushButton_8 = new QPushButton(groupBox_4);
        pushButton_8->setObjectName(QString::fromUtf8("pushButton_8"));

        gridLayout_11->addWidget(pushButton_8, 8, 0, 1, 4);

        label_13 = new QLabel(groupBox_4);
        label_13->setObjectName(QString::fromUtf8("label_13"));
        label_13->setAlignment(Qt::AlignCenter);

        gridLayout_11->addWidget(label_13, 0, 1, 1, 1);

        label_14 = new QLabel(groupBox_4);
        label_14->setObjectName(QString::fromUtf8("label_14"));
        label_14->setAlignment(Qt::AlignCenter);

        gridLayout_11->addWidget(label_14, 0, 2, 1, 1);

        label_15 = new QLabel(groupBox_4);
        label_15->setObjectName(QString::fromUtf8("label_15"));
        label_15->setAlignment(Qt::AlignCenter);

        gridLayout_11->addWidget(label_15, 0, 3, 1, 1);

        aLEyeXBox = new QDoubleSpinBox(groupBox_4);
        aLEyeXBox->setObjectName(QString::fromUtf8("aLEyeXBox"));
        aLEyeXBox->setMinimum(-1000);
        aLEyeXBox->setMaximum(1000);

        gridLayout_11->addWidget(aLEyeXBox, 2, 1, 1, 1);

        aLEyeYBox = new QDoubleSpinBox(groupBox_4);
        aLEyeYBox->setObjectName(QString::fromUtf8("aLEyeYBox"));
        aLEyeYBox->setMinimum(-1000);
        aLEyeYBox->setMaximum(1000);

        gridLayout_11->addWidget(aLEyeYBox, 2, 2, 1, 1);

        aLEyeZBox = new QDoubleSpinBox(groupBox_4);
        aLEyeZBox->setObjectName(QString::fromUtf8("aLEyeZBox"));
        aLEyeZBox->setMinimum(-1000);
        aLEyeZBox->setMaximum(1000);

        gridLayout_11->addWidget(aLEyeZBox, 2, 3, 1, 1);

        aNoseXBox = new QDoubleSpinBox(groupBox_4);
        aNoseXBox->setObjectName(QString::fromUtf8("aNoseXBox"));
        aNoseXBox->setMinimum(-1000);
        aNoseXBox->setMaximum(1000);

        gridLayout_11->addWidget(aNoseXBox, 7, 1, 1, 1);

        aNoseYBox = new QDoubleSpinBox(groupBox_4);
        aNoseYBox->setObjectName(QString::fromUtf8("aNoseYBox"));
        aNoseYBox->setMinimum(-1000);
        aNoseYBox->setMaximum(1000);

        gridLayout_11->addWidget(aNoseYBox, 7, 2, 1, 1);

        aNoseZBox = new QDoubleSpinBox(groupBox_4);
        aNoseZBox->setObjectName(QString::fromUtf8("aNoseZBox"));
        aNoseZBox->setMinimum(-1000);
        aNoseZBox->setMaximum(1000);

        gridLayout_11->addWidget(aNoseZBox, 7, 3, 1, 1);

        aREyeYBox = new QDoubleSpinBox(groupBox_4);
        aREyeYBox->setObjectName(QString::fromUtf8("aREyeYBox"));
        aREyeYBox->setMinimum(-1000);
        aREyeYBox->setMaximum(1000);

        gridLayout_11->addWidget(aREyeYBox, 4, 2, 1, 1);

        aREyeXBox = new QDoubleSpinBox(groupBox_4);
        aREyeXBox->setObjectName(QString::fromUtf8("aREyeXBox"));
        aREyeXBox->setMinimum(-1000);
        aREyeXBox->setMaximum(1000);

        gridLayout_11->addWidget(aREyeXBox, 4, 1, 1, 1);

        aREyeRBtn = new QRadioButton(groupBox_4);
        aREyeRBtn->setObjectName(QString::fromUtf8("aREyeRBtn"));
        aREyeRBtn->setChecked(false);

        gridLayout_11->addWidget(aREyeRBtn, 4, 0, 1, 1);

        aREyeZBox = new QDoubleSpinBox(groupBox_4);
        aREyeZBox->setObjectName(QString::fromUtf8("aREyeZBox"));
        aREyeZBox->setMinimum(-1000);
        aREyeZBox->setMaximum(1000);

        gridLayout_11->addWidget(aREyeZBox, 4, 3, 1, 1);


        gridLayout_10->addWidget(groupBox_4, 0, 0, 1, 1);

        groupBox_8 = new QGroupBox(tab_3);
        groupBox_8->setObjectName(QString::fromUtf8("groupBox_8"));
        gridLayout_15 = new QGridLayout(groupBox_8);
        gridLayout_15->setSpacing(6);
        gridLayout_15->setContentsMargins(11, 11, 11, 11);
        gridLayout_15->setObjectName(QString::fromUtf8("gridLayout_15"));
        pushButton_6 = new QPushButton(groupBox_8);
        pushButton_6->setObjectName(QString::fromUtf8("pushButton_6"));

        gridLayout_15->addWidget(pushButton_6, 0, 0, 1, 1);

        pushButton_7 = new QPushButton(groupBox_8);
        pushButton_7->setObjectName(QString::fromUtf8("pushButton_7"));

        gridLayout_15->addWidget(pushButton_7, 1, 0, 1, 1);

        verticalSpacer = new QSpacerItem(20, 20, QSizePolicy::Minimum, QSizePolicy::Fixed);

        gridLayout_15->addItem(verticalSpacer, 2, 0, 1, 1);

        pushButton_9 = new QPushButton(groupBox_8);
        pushButton_9->setObjectName(QString::fromUtf8("pushButton_9"));

        gridLayout_15->addWidget(pushButton_9, 3, 0, 1, 1);


        gridLayout_10->addWidget(groupBox_8, 2, 0, 1, 1);

        verticalSpacer_3 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridLayout_10->addItem(verticalSpacer_3, 3, 0, 1, 1);

        tabWidget_2->addTab(tab_3, QString());
        tab_4 = new QWidget();
        tab_4->setObjectName(QString::fromUtf8("tab_4"));
        gridLayout_9 = new QGridLayout(tab_4);
        gridLayout_9->setSpacing(6);
        gridLayout_9->setContentsMargins(11, 11, 11, 11);
        gridLayout_9->setObjectName(QString::fromUtf8("gridLayout_9"));
        pushButton_3 = new QPushButton(tab_4);
        pushButton_3->setObjectName(QString::fromUtf8("pushButton_3"));

        gridLayout_9->addWidget(pushButton_3, 11, 0, 1, 2);

        pushButton_4 = new QPushButton(tab_4);
        pushButton_4->setObjectName(QString::fromUtf8("pushButton_4"));

        gridLayout_9->addWidget(pushButton_4, 11, 2, 1, 2);

        verticalSpacer_2 = new QSpacerItem(20, 20, QSizePolicy::Minimum, QSizePolicy::Fixed);

        gridLayout_9->addItem(verticalSpacer_2, 9, 0, 1, 4);

        verticalSpacer_4 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        gridLayout_9->addItem(verticalSpacer_4, 13, 0, 1, 4);

        groupBox_2 = new QGroupBox(tab_4);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        gridLayout_6 = new QGridLayout(groupBox_2);
        gridLayout_6->setSpacing(6);
        gridLayout_6->setContentsMargins(11, 11, 11, 11);
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        label_2 = new QLabel(groupBox_2);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setScaledContents(false);
        label_2->setAlignment(Qt::AlignCenter);

        gridLayout_6->addWidget(label_2, 0, 2, 1, 1);

        label_3 = new QLabel(groupBox_2);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setAlignment(Qt::AlignCenter);

        gridLayout_6->addWidget(label_3, 0, 3, 1, 1);

        label_9 = new QLabel(groupBox_2);
        label_9->setObjectName(QString::fromUtf8("label_9"));
        label_9->setAlignment(Qt::AlignCenter);

        gridLayout_6->addWidget(label_9, 0, 4, 1, 1);

        lEyeRBtn = new QRadioButton(groupBox_2);
        lEyeRBtn->setObjectName(QString::fromUtf8("lEyeRBtn"));
        lEyeRBtn->setChecked(true);

        gridLayout_6->addWidget(lEyeRBtn, 1, 0, 1, 2);

        dsb0x = new QDoubleSpinBox(groupBox_2);
        dsb0x->setObjectName(QString::fromUtf8("dsb0x"));
        dsb0x->setMinimum(-1000);
        dsb0x->setMaximum(1000);

        gridLayout_6->addWidget(dsb0x, 1, 2, 1, 1);

        dsb0y = new QDoubleSpinBox(groupBox_2);
        dsb0y->setObjectName(QString::fromUtf8("dsb0y"));
        dsb0y->setMinimum(-1000);
        dsb0y->setMaximum(1000);

        gridLayout_6->addWidget(dsb0y, 1, 3, 1, 1);

        dsb0z = new QDoubleSpinBox(groupBox_2);
        dsb0z->setObjectName(QString::fromUtf8("dsb0z"));
        dsb0z->setMinimum(-1000);
        dsb0z->setMaximum(1000);

        gridLayout_6->addWidget(dsb0z, 1, 4, 1, 1);

        checkBox_8 = new QCheckBox(groupBox_2);
        checkBox_8->setObjectName(QString::fromUtf8("checkBox_8"));

        gridLayout_6->addWidget(checkBox_8, 18, 0, 1, 5);

        miscDSBX = new QDoubleSpinBox(groupBox_2);
        miscDSBX->setObjectName(QString::fromUtf8("miscDSBX"));
        miscDSBX->setMinimum(-99);
        miscDSBX->setSingleStep(0.1);

        gridLayout_6->addWidget(miscDSBX, 8, 2, 1, 1);

        rEyeRBtn = new QRadioButton(groupBox_2);
        rEyeRBtn->setObjectName(QString::fromUtf8("rEyeRBtn"));

        gridLayout_6->addWidget(rEyeRBtn, 3, 0, 1, 2);

        noseRBtn = new QRadioButton(groupBox_2);
        noseRBtn->setObjectName(QString::fromUtf8("noseRBtn"));

        gridLayout_6->addWidget(noseRBtn, 4, 0, 1, 2);

        dsb1z = new QDoubleSpinBox(groupBox_2);
        dsb1z->setObjectName(QString::fromUtf8("dsb1z"));
        dsb1z->setMinimum(-1000);
        dsb1z->setMaximum(1000);

        gridLayout_6->addWidget(dsb1z, 3, 4, 1, 1);

        dsb1y = new QDoubleSpinBox(groupBox_2);
        dsb1y->setObjectName(QString::fromUtf8("dsb1y"));
        dsb1y->setMinimum(-1000);
        dsb1y->setMaximum(1000);

        gridLayout_6->addWidget(dsb1y, 3, 3, 1, 1);

        dsb69y = new QDoubleSpinBox(groupBox_2);
        dsb69y->setObjectName(QString::fromUtf8("dsb69y"));
        dsb69y->setMinimum(-1000);
        dsb69y->setMaximum(1000);

        gridLayout_6->addWidget(dsb69y, 4, 3, 1, 1);

        miscDSBZ = new QDoubleSpinBox(groupBox_2);
        miscDSBZ->setObjectName(QString::fromUtf8("miscDSBZ"));
        miscDSBZ->setMinimum(-99);
        miscDSBZ->setSingleStep(0.1);

        gridLayout_6->addWidget(miscDSBZ, 8, 4, 1, 1);

        pIndSBox = new QSpinBox(groupBox_2);
        pIndSBox->setObjectName(QString::fromUtf8("pIndSBox"));
        pIndSBox->setMaximum(1000);

        gridLayout_6->addWidget(pIndSBox, 8, 1, 1, 1);

        dsb69x = new QDoubleSpinBox(groupBox_2);
        dsb69x->setObjectName(QString::fromUtf8("dsb69x"));
        dsb69x->setMinimum(-1000);
        dsb69x->setMaximum(1000);

        gridLayout_6->addWidget(dsb69x, 4, 2, 1, 1);

        dsb69z = new QDoubleSpinBox(groupBox_2);
        dsb69z->setObjectName(QString::fromUtf8("dsb69z"));
        dsb69z->setMinimum(-1000);
        dsb69z->setMaximum(1000);

        gridLayout_6->addWidget(dsb69z, 4, 4, 1, 1);

        dsb1x = new QDoubleSpinBox(groupBox_2);
        dsb1x->setObjectName(QString::fromUtf8("dsb1x"));
        dsb1x->setMinimum(-1000);
        dsb1x->setMaximum(1000);

        gridLayout_6->addWidget(dsb1x, 3, 2, 1, 1);

        miscDSBY = new QDoubleSpinBox(groupBox_2);
        miscDSBY->setObjectName(QString::fromUtf8("miscDSBY"));
        miscDSBY->setMinimum(-99);
        miscDSBY->setSingleStep(0.1);

        gridLayout_6->addWidget(miscDSBY, 8, 3, 1, 1);

        miscRBtn = new QRadioButton(groupBox_2);
        miscRBtn->setObjectName(QString::fromUtf8("miscRBtn"));

        gridLayout_6->addWidget(miscRBtn, 8, 0, 1, 1);

        pushButton = new QPushButton(groupBox_2);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));

        gridLayout_6->addWidget(pushButton, 7, 0, 1, 5);


        gridLayout_9->addWidget(groupBox_2, 1, 0, 1, 4);

        groupBox_6 = new QGroupBox(tab_4);
        groupBox_6->setObjectName(QString::fromUtf8("groupBox_6"));
        gridLayout_13 = new QGridLayout(groupBox_6);
        gridLayout_13->setSpacing(6);
        gridLayout_13->setContentsMargins(11, 11, 11, 11);
        gridLayout_13->setObjectName(QString::fromUtf8("gridLayout_13"));
        label_11 = new QLabel(groupBox_6);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        gridLayout_13->addWidget(label_11, 0, 0, 1, 2);

        doubleSpinBox_7 = new QDoubleSpinBox(groupBox_6);
        doubleSpinBox_7->setObjectName(QString::fromUtf8("doubleSpinBox_7"));
        doubleSpinBox_7->setMinimum(-99.9);
        doubleSpinBox_7->setSingleStep(0.02);
        doubleSpinBox_7->setValue(0.1);

        gridLayout_13->addWidget(doubleSpinBox_7, 0, 2, 1, 1);

        checkBox_4 = new QCheckBox(groupBox_6);
        checkBox_4->setObjectName(QString::fromUtf8("checkBox_4"));

        gridLayout_13->addWidget(checkBox_4, 0, 3, 1, 1);

        subSampSpin = new QSpinBox(groupBox_6);
        subSampSpin->setObjectName(QString::fromUtf8("subSampSpin"));
        subSampSpin->setMinimum(1);
        subSampSpin->setMaximum(100);
        subSampSpin->setValue(12);

        gridLayout_13->addWidget(subSampSpin, 1, 0, 1, 1);

        label_12 = new QLabel(groupBox_6);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        gridLayout_13->addWidget(label_12, 1, 1, 1, 2);

        pushButton_2 = new QPushButton(groupBox_6);
        pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));

        gridLayout_13->addWidget(pushButton_2, 1, 3, 1, 1);


        gridLayout_9->addWidget(groupBox_6, 8, 0, 1, 4);

        tabWidget_2->addTab(tab_4, QString());

        gridLayout->addWidget(tabWidget_2, 0, 2, 1, 1);

        widget = new QWidget(centralWidget);
        widget->setObjectName(QString::fromUtf8("widget"));
        gridLayout_2 = new QGridLayout(widget);
        gridLayout_2->setSpacing(6);
        gridLayout_2->setContentsMargins(11, 11, 11, 11);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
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


        gridLayout_2->addWidget(groupBox, 0, 4, 1, 1);

        groupBox_5 = new QGroupBox(widget);
        groupBox_5->setObjectName(QString::fromUtf8("groupBox_5"));
        gridLayout_12 = new QGridLayout(groupBox_5);
        gridLayout_12->setSpacing(6);
        gridLayout_12->setContentsMargins(11, 11, 11, 11);
        gridLayout_12->setObjectName(QString::fromUtf8("gridLayout_12"));
        radioButton_4 = new QRadioButton(groupBox_5);
        radioButton_4->setObjectName(QString::fromUtf8("radioButton_4"));
        radioButton_4->setChecked(true);

        gridLayout_12->addWidget(radioButton_4, 0, 0, 1, 1);

        label = new QLabel(groupBox_5);
        label->setObjectName(QString::fromUtf8("label"));

        gridLayout_12->addWidget(label, 8, 0, 1, 1);

        doubleSpinBox = new QDoubleSpinBox(groupBox_5);
        doubleSpinBox->setObjectName(QString::fromUtf8("doubleSpinBox"));
        doubleSpinBox->setMinimum(-100);
        doubleSpinBox->setMaximum(100);
        doubleSpinBox->setSingleStep(2);
        doubleSpinBox->setValue(0);

        gridLayout_12->addWidget(doubleSpinBox, 8, 1, 1, 1);

        radioButton_7 = new QRadioButton(groupBox_5);
        radioButton_7->setObjectName(QString::fromUtf8("radioButton_7"));

        gridLayout_12->addWidget(radioButton_7, 6, 0, 1, 1);

        radioButton_5 = new QRadioButton(groupBox_5);
        radioButton_5->setObjectName(QString::fromUtf8("radioButton_5"));

        gridLayout_12->addWidget(radioButton_5, 1, 0, 1, 1);

        checkBox_5 = new QCheckBox(groupBox_5);
        checkBox_5->setObjectName(QString::fromUtf8("checkBox_5"));
        checkBox_5->setChecked(true);

        gridLayout_12->addWidget(checkBox_5, 0, 1, 1, 1);

        radioButton_6 = new QRadioButton(groupBox_5);
        radioButton_6->setObjectName(QString::fromUtf8("radioButton_6"));

        gridLayout_12->addWidget(radioButton_6, 1, 1, 1, 1);

        radioButton_8 = new QRadioButton(groupBox_5);
        radioButton_8->setObjectName(QString::fromUtf8("radioButton_8"));

        gridLayout_12->addWidget(radioButton_8, 6, 1, 1, 1);

        line = new QFrame(groupBox_5);
        line->setObjectName(QString::fromUtf8("line"));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);

        gridLayout_12->addWidget(line, 7, 0, 1, 2);


        gridLayout_2->addWidget(groupBox_5, 0, 1, 1, 1);

        groupBox_7 = new QGroupBox(widget);
        groupBox_7->setObjectName(QString::fromUtf8("groupBox_7"));
        gridLayout_14 = new QGridLayout(groupBox_7);
        gridLayout_14->setSpacing(6);
        gridLayout_14->setContentsMargins(11, 11, 11, 11);
        gridLayout_14->setObjectName(QString::fromUtf8("gridLayout_14"));
        checkBox = new QCheckBox(groupBox_7);
        checkBox->setObjectName(QString::fromUtf8("checkBox"));

        gridLayout_14->addWidget(checkBox, 1, 0, 1, 1);

        verticalSpacer_5 = new QSpacerItem(20, 60, QSizePolicy::Minimum, QSizePolicy::Fixed);

        gridLayout_14->addItem(verticalSpacer_5, 3, 0, 1, 2);

        checkBox_2 = new QCheckBox(groupBox_7);
        checkBox_2->setObjectName(QString::fromUtf8("checkBox_2"));
        checkBox_2->setChecked(true);

        gridLayout_14->addWidget(checkBox_2, 0, 0, 1, 1);

        checkBox_3 = new QCheckBox(groupBox_7);
        checkBox_3->setObjectName(QString::fromUtf8("checkBox_3"));
        checkBox_3->setChecked(true);

        gridLayout_14->addWidget(checkBox_3, 0, 1, 1, 1);

        checkBox_6 = new QCheckBox(groupBox_7);
        checkBox_6->setObjectName(QString::fromUtf8("checkBox_6"));

        gridLayout_14->addWidget(checkBox_6, 1, 1, 1, 1);


        gridLayout_2->addWidget(groupBox_7, 0, 2, 1, 1);

        groupBox_3 = new QGroupBox(widget);
        groupBox_3->setObjectName(QString::fromUtf8("groupBox_3"));
        gridLayout_3 = new QGridLayout(groupBox_3);
        gridLayout_3->setSpacing(6);
        gridLayout_3->setContentsMargins(11, 11, 11, 11);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        checkBox_7 = new QCheckBox(groupBox_3);
        checkBox_7->setObjectName(QString::fromUtf8("checkBox_7"));

        gridLayout_3->addWidget(checkBox_7, 0, 0, 1, 1);

        pushButton_5 = new QPushButton(groupBox_3);
        pushButton_5->setObjectName(QString::fromUtf8("pushButton_5"));

        gridLayout_3->addWidget(pushButton_5, 1, 0, 1, 1);


        gridLayout_2->addWidget(groupBox_3, 0, 3, 1, 1);


        gridLayout->addWidget(widget, 1, 0, 1, 3);

        gridLayout->setColumnStretch(0, 3);
        gridLayout->setColumnStretch(1, 1);
        gridLayout->setColumnStretch(2, 1);
        MainWindow->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 1321, 25));
        MainWindow->setMenuBar(menuBar);
        mainToolBar = new QToolBar(MainWindow);
        mainToolBar->setObjectName(QString::fromUtf8("mainToolBar"));
        MainWindow->addToolBar(Qt::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(MainWindow);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        MainWindow->setStatusBar(statusBar);

        retranslateUi(MainWindow);
        QObject::connect(listWidget, SIGNAL(currentTextChanged(QString)), MainWindow, SLOT(setNewFace(QString)));
        QObject::connect(doubleSpinBox, SIGNAL(valueChanged(double)), glWidget, SLOT(tweakDepth(double)));
        QObject::connect(glWidget, SIGNAL(modDepthColor(double)), doubleSpinBox, SLOT(setValue(double)));
        QObject::connect(glWidget, SIGNAL(xAngChange(double)), doubleSpinBox_2, SLOT(setValue(double)));
        QObject::connect(glWidget, SIGNAL(yAngChange(double)), doubleSpinBox_3, SLOT(setValue(double)));
        QObject::connect(glWidget, SIGNAL(zoomChange(double)), doubleSpinBox_4, SLOT(setValue(double)));
        QObject::connect(glWidget, SIGNAL(xTransChange(double)), doubleSpinBox_6, SLOT(setValue(double)));
        QObject::connect(glWidget, SIGNAL(xTransChange(double)), doubleSpinBox_5, SLOT(setValue(double)));
        QObject::connect(doubleSpinBox_2, SIGNAL(valueChanged(double)), glWidget, SLOT(modXAng(double)));
        QObject::connect(doubleSpinBox_3, SIGNAL(valueChanged(double)), glWidget, SLOT(modYAng(double)));
        QObject::connect(doubleSpinBox_4, SIGNAL(valueChanged(double)), glWidget, SLOT(modZoom(double)));
        QObject::connect(doubleSpinBox_5, SIGNAL(valueChanged(double)), glWidget, SLOT(modXTrans(double)));
        QObject::connect(doubleSpinBox_6, SIGNAL(valueChanged(double)), glWidget, SLOT(modYTrans(double)));
        QObject::connect(pushButton, SIGNAL(clicked()), glWidget, SLOT(updateSTASMPoints()));
        QObject::connect(glWidget, SIGNAL(newXYZCoordsAt(int,double,double,double)), MainWindow, SLOT(setNewXYZFaceCoords(int,double,double,double)));
        QObject::connect(lEyeRBtn, SIGNAL(clicked()), MainWindow, SLOT(changeFaceInd()));
        QObject::connect(rEyeRBtn, SIGNAL(clicked()), MainWindow, SLOT(changeFaceInd()));
        QObject::connect(noseRBtn, SIGNAL(clicked()), MainWindow, SLOT(changeFaceInd()));
        QObject::connect(miscRBtn, SIGNAL(clicked()), MainWindow, SLOT(changeFaceInd()));
        QObject::connect(pIndSBox, SIGNAL(valueChanged(int)), MainWindow, SLOT(changeFaceInd()));
        QObject::connect(miscDSBX, SIGNAL(valueChanged(double)), glWidget, SLOT(modFPointX(double)));
        QObject::connect(miscDSBY, SIGNAL(valueChanged(double)), glWidget, SLOT(modFPointY(double)));
        QObject::connect(miscDSBZ, SIGNAL(valueChanged(double)), glWidget, SLOT(modFPointZ(double)));
        QObject::connect(checkBox, SIGNAL(toggled(bool)), glWidget, SLOT(updateShowNormals(bool)));
        QObject::connect(doubleSpinBox_7, SIGNAL(valueChanged(double)), glWidget, SLOT(updateFPDeviation(double)));
        QObject::connect(pushButton_2, SIGNAL(clicked()), glWidget, SLOT(smooth()));
        QObject::connect(checkBox_2, SIGNAL(toggled(bool)), glWidget, SLOT(updateShowScanned(bool)));
        QObject::connect(pushButton_3, SIGNAL(clicked()), MainWindow, SLOT(saveFacePoints()));
        QObject::connect(pushButton_3, SIGNAL(clicked()), glWidget, SLOT(savePoints()));
        QObject::connect(pushButton_4, SIGNAL(clicked()), glWidget, SLOT(loadPoints()));
        QObject::connect(glWidget, SIGNAL(messageOut(QString)), MainWindow, SLOT(updateStatusMsg(QString)));
        QObject::connect(checkBox_5, SIGNAL(clicked(bool)), glWidget, SLOT(changeEdgeEnhanced(bool)));
        QObject::connect(checkBox_3, SIGNAL(clicked(bool)), glWidget, SLOT(updateShowMesh(bool)));
        QObject::connect(checkBox_6, SIGNAL(toggled(bool)), glWidget, SLOT(updateSmoothShading(bool)));
        QObject::connect(subSampSpin, SIGNAL(valueChanged(int)), glWidget, SLOT(changeDepthSmoothFactor(int)));
        QObject::connect(pushButton_5, SIGNAL(clicked()), glWidget, SLOT(resetLightPos()));
        QObject::connect(checkBox_7, SIGNAL(toggled(bool)), glWidget, SLOT(toggleLightMove(bool)));
        QObject::connect(checkBox_8, SIGNAL(toggled(bool)), MainWindow, SLOT(toggleVertexSelection(bool)));
        QObject::connect(pIndSBox, SIGNAL(valueChanged(int)), MainWindow, SLOT(changeFaceInd()));
        QObject::connect(glWidget, SIGNAL(updateFaceInd(int)), MainWindow, SLOT(setFaceInd(int)));
        QObject::connect(pushButton_6, SIGNAL(clicked()), glWidget, SLOT(smoothScanned()));
        QObject::connect(pushButton_7, SIGNAL(clicked()), glWidget, SLOT(simplifyScanned()));
        QObject::connect(mlistWidget, SIGNAL(currentTextChanged(QString)), MainWindow, SLOT(setNewMFace(QString)));
        QObject::connect(radioButton_5, SIGNAL(toggled(bool)), glWidget, SLOT(changeUseColor(bool)));
        QObject::connect(radioButton_6, SIGNAL(toggled(bool)), glWidget, SLOT(changeCurvXUse(bool)));
        QObject::connect(radioButton_7, SIGNAL(toggled(bool)), glWidget, SLOT(changeCurvYUse(bool)));
        QObject::connect(radioButton_8, SIGNAL(toggled(bool)), glWidget, SLOT(changeCurvMagUse(bool)));
        QObject::connect(checkBox_12, SIGNAL(toggled(bool)), glWidget, SLOT(toggleAlignment(bool)));
        QObject::connect(glWidget, SIGNAL(newXYZAlignCoords(double,double,double)), MainWindow, SLOT(setNewAlignCoords(double,double,double)));
        QObject::connect(aREyeXBox, SIGNAL(valueChanged(double)), MainWindow, SLOT(updateAlignValues()));
        QObject::connect(aREyeYBox, SIGNAL(valueChanged(double)), MainWindow, SLOT(updateAlignValues()));
        QObject::connect(aREyeZBox, SIGNAL(valueChanged(double)), MainWindow, SLOT(updateAlignValues()));
        QObject::connect(aLEyeXBox, SIGNAL(valueChanged(double)), MainWindow, SLOT(updateAlignValues()));
        QObject::connect(aLEyeYBox, SIGNAL(valueChanged(double)), MainWindow, SLOT(updateAlignValues()));
        QObject::connect(aLEyeZBox, SIGNAL(valueChanged(double)), MainWindow, SLOT(updateAlignValues()));
        QObject::connect(aNoseXBox, SIGNAL(valueChanged(double)), MainWindow, SLOT(updateAlignValues()));
        QObject::connect(aNoseYBox, SIGNAL(valueChanged(double)), MainWindow, SLOT(updateAlignValues()));
        QObject::connect(aNoseZBox, SIGNAL(valueChanged(double)), MainWindow, SLOT(updateAlignValues()));
        QObject::connect(aREyeRBtn, SIGNAL(clicked()), MainWindow, SLOT(updateAlignValues()));
        QObject::connect(aLEyeRBtn, SIGNAL(clicked()), MainWindow, SLOT(updateAlignValues()));
        QObject::connect(aNRBtn, SIGNAL(clicked()), MainWindow, SLOT(updateAlignValues()));
        QObject::connect(pushButton_8, SIGNAL(clicked()), glWidget, SLOT(rotateScan()));
        QObject::connect(glWidget, SIGNAL(newXYZAlignCoordsAll(double,double,double,double,double,double,double,double,double)), MainWindow, SLOT(setNewAlignCoordsAll(double,double,double,double,double,double,double,double,double)));

        tabWidget->setCurrentIndex(0);
        tabWidget_2->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "MainWindow", 0, QApplication::UnicodeUTF8));
        tabWidget->setTabText(tabWidget->indexOf(tab), QApplication::translate("MainWindow", "Original Files", 0, QApplication::UnicodeUTF8));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QApplication::translate("MainWindow", "Modified Files", 0, QApplication::UnicodeUTF8));
        groupBox_4->setTitle(QApplication::translate("MainWindow", "Alignment", 0, QApplication::UnicodeUTF8));
        checkBox_12->setText(QApplication::translate("MainWindow", "Modify Alignment", 0, QApplication::UnicodeUTF8));
        aLEyeRBtn->setText(QApplication::translate("MainWindow", "L Eye", 0, QApplication::UnicodeUTF8));
        aNRBtn->setText(QApplication::translate("MainWindow", "Nose", 0, QApplication::UnicodeUTF8));
        pushButton_8->setText(QApplication::translate("MainWindow", "Apply Rotation", 0, QApplication::UnicodeUTF8));
        label_13->setText(QApplication::translate("MainWindow", "X", 0, QApplication::UnicodeUTF8));
        label_14->setText(QApplication::translate("MainWindow", "Y", 0, QApplication::UnicodeUTF8));
        label_15->setText(QApplication::translate("MainWindow", "Z", 0, QApplication::UnicodeUTF8));
        aREyeRBtn->setText(QApplication::translate("MainWindow", "R Eye", 0, QApplication::UnicodeUTF8));
        groupBox_8->setTitle(QApplication::translate("MainWindow", "Adjust Scan", 0, QApplication::UnicodeUTF8));
        pushButton_6->setText(QApplication::translate("MainWindow", "Smooth Scanned Face", 0, QApplication::UnicodeUTF8));
        pushButton_7->setText(QApplication::translate("MainWindow", "Simplify Scanned Face", 0, QApplication::UnicodeUTF8));
        pushButton_9->setText(QApplication::translate("MainWindow", "Save Modified Face", 0, QApplication::UnicodeUTF8));
        tabWidget_2->setTabText(tabWidget_2->indexOf(tab_3), QApplication::translate("MainWindow", "Scanned Mesh", 0, QApplication::UnicodeUTF8));
        pushButton_3->setText(QApplication::translate("MainWindow", "Save Points...", 0, QApplication::UnicodeUTF8));
        pushButton_4->setText(QApplication::translate("MainWindow", "Load Points...", 0, QApplication::UnicodeUTF8));
        groupBox_2->setTitle(QApplication::translate("MainWindow", "Point Initialization", 0, QApplication::UnicodeUTF8));
        label_2->setText(QApplication::translate("MainWindow", "X", 0, QApplication::UnicodeUTF8));
        label_3->setText(QApplication::translate("MainWindow", "Y", 0, QApplication::UnicodeUTF8));
        label_9->setText(QApplication::translate("MainWindow", "Z", 0, QApplication::UnicodeUTF8));
        lEyeRBtn->setText(QApplication::translate("MainWindow", "L eye", 0, QApplication::UnicodeUTF8));
        checkBox_8->setText(QApplication::translate("MainWindow", "Vertex Selection", 0, QApplication::UnicodeUTF8));
        rEyeRBtn->setText(QApplication::translate("MainWindow", "R eye", 0, QApplication::UnicodeUTF8));
        noseRBtn->setText(QApplication::translate("MainWindow", "Nose Tip", 0, QApplication::UnicodeUTF8));
        miscRBtn->setText(QString());
        pushButton->setText(QApplication::translate("MainWindow", "Update All Points", 0, QApplication::UnicodeUTF8));
        groupBox_6->setTitle(QApplication::translate("MainWindow", "Point Adjustments", 0, QApplication::UnicodeUTF8));
        label_11->setText(QApplication::translate("MainWindow", "Point Deviation Amount:", 0, QApplication::UnicodeUTF8));
        checkBox_4->setText(QApplication::translate("MainWindow", "Enabled", 0, QApplication::UnicodeUTF8));
        label_12->setText(QApplication::translate("MainWindow", "Smooth-Subsampling", 0, QApplication::UnicodeUTF8));
        pushButton_2->setText(QApplication::translate("MainWindow", "Triangulate - Smooth", 0, QApplication::UnicodeUTF8));
        tabWidget_2->setTabText(tabWidget_2->indexOf(tab_4), QApplication::translate("MainWindow", "Point Mapping", 0, QApplication::UnicodeUTF8));
        groupBox->setTitle(QApplication::translate("MainWindow", "3D Render View", 0, QApplication::UnicodeUTF8));
        label_4->setText(QApplication::translate("MainWindow", "Y-axis Rot", 0, QApplication::UnicodeUTF8));
        label_5->setText(QApplication::translate("MainWindow", "X-Axis Rot", 0, QApplication::UnicodeUTF8));
        label_6->setText(QApplication::translate("MainWindow", "Zoom", 0, QApplication::UnicodeUTF8));
        label_7->setText(QApplication::translate("MainWindow", "X Trans", 0, QApplication::UnicodeUTF8));
        label_8->setText(QApplication::translate("MainWindow", "Y Trans", 0, QApplication::UnicodeUTF8));
        groupBox_5->setTitle(QApplication::translate("MainWindow", "Scanned View Type", 0, QApplication::UnicodeUTF8));
        radioButton_4->setText(QApplication::translate("MainWindow", "Gray Scale", 0, QApplication::UnicodeUTF8));
        label->setText(QApplication::translate("MainWindow", "Coloring Tweak:", 0, QApplication::UnicodeUTF8));
        radioButton_7->setText(QApplication::translate("MainWindow", "Y Curvature", 0, QApplication::UnicodeUTF8));
        radioButton_5->setText(QApplication::translate("MainWindow", "Colored", 0, QApplication::UnicodeUTF8));
        checkBox_5->setText(QApplication::translate("MainWindow", "Gradients", 0, QApplication::UnicodeUTF8));
        radioButton_6->setText(QApplication::translate("MainWindow", "X Curvature", 0, QApplication::UnicodeUTF8));
        radioButton_8->setText(QApplication::translate("MainWindow", "Curvature Magnitude", 0, QApplication::UnicodeUTF8));
        groupBox_7->setTitle(QApplication::translate("MainWindow", "Rendered Appearance", 0, QApplication::UnicodeUTF8));
        checkBox->setText(QApplication::translate("MainWindow", "Show Normals", 0, QApplication::UnicodeUTF8));
        checkBox_2->setText(QApplication::translate("MainWindow", "Show Scanned Face", 0, QApplication::UnicodeUTF8));
        checkBox_3->setText(QApplication::translate("MainWindow", "Show Mesh", 0, QApplication::UnicodeUTF8));
        checkBox_6->setText(QApplication::translate("MainWindow", "Smooth Shading", 0, QApplication::UnicodeUTF8));
        groupBox_3->setTitle(QApplication::translate("MainWindow", "Light Settings", 0, QApplication::UnicodeUTF8));
        checkBox_7->setText(QApplication::translate("MainWindow", "Mouse Light Shift", 0, QApplication::UnicodeUTF8));
        pushButton_5->setText(QApplication::translate("MainWindow", "Reset Light", 0, QApplication::UnicodeUTF8));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
