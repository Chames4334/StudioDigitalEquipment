/********************************************************************************
** Form generated from reading UI file 'equipmentmanager.ui'
**
** Created by: Qt User Interface Compiler version 6.7.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_EQUIPMENTMANAGER_H
#define UI_EQUIPMENTMANAGER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_EquipmentManager
{
public:
    QWidget *centralwidget;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *EquipmentManager)
    {
        if (EquipmentManager->objectName().isEmpty())
            EquipmentManager->setObjectName("EquipmentManager");
        EquipmentManager->resize(800, 600);
        centralwidget = new QWidget(EquipmentManager);
        centralwidget->setObjectName("centralwidget");
        EquipmentManager->setCentralWidget(centralwidget);
        menubar = new QMenuBar(EquipmentManager);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 26));
        EquipmentManager->setMenuBar(menubar);
        statusbar = new QStatusBar(EquipmentManager);
        statusbar->setObjectName("statusbar");
        EquipmentManager->setStatusBar(statusbar);

        retranslateUi(EquipmentManager);

        QMetaObject::connectSlotsByName(EquipmentManager);
    } // setupUi

    void retranslateUi(QMainWindow *EquipmentManager)
    {
        EquipmentManager->setWindowTitle(QCoreApplication::translate("EquipmentManager", "EquipmentManager", nullptr));
    } // retranslateUi

};

namespace Ui {
    class EquipmentManager: public Ui_EquipmentManager {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_EQUIPMENTMANAGER_H
