/********************************************************************************
** Form generated from reading UI file 'colorimgwidget.ui'
**
** Created: Wed Jul 24 12:40:04 2013
**      by: Qt User Interface Compiler version 4.8.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_COLORIMGWIDGET_H
#define UI_COLORIMGWIDGET_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QApplication>
#include <QtGui/QButtonGroup>
#include <QtGui/QHeaderView>
#include <QtGui/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ColorImgWidget
{
public:

    void setupUi(QWidget *ColorImgWidget)
    {
        if (ColorImgWidget->objectName().isEmpty())
            ColorImgWidget->setObjectName(QString::fromUtf8("ColorImgWidget"));
        ColorImgWidget->resize(400, 300);

        retranslateUi(ColorImgWidget);

        QMetaObject::connectSlotsByName(ColorImgWidget);
    } // setupUi

    void retranslateUi(QWidget *ColorImgWidget)
    {
        ColorImgWidget->setWindowTitle(QApplication::translate("ColorImgWidget", "Form", 0, QApplication::UnicodeUTF8));
    } // retranslateUi

};

namespace Ui {
    class ColorImgWidget: public Ui_ColorImgWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_COLORIMGWIDGET_H
