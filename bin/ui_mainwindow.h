/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.12.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralWidget;
    QVBoxLayout *verticalLayout_1;
    QTabWidget *tabWidget;
    QWidget *tabFault;
    QVBoxLayout *verticalLayout_2;
    QGroupBox *groupFilter;
    QGridLayout *gridLayout;
    QLabel *labelModel;
    QComboBox *comboModel;
    QLabel *labelStatus;
    QComboBox *comboStatus;
    QLabel *labelType;
    QComboBox *comboType;
    QPushButton *btnQueryFault;
    QTableWidget *tableFault;
    QHBoxLayout *horizontalLayout;
    QPushButton *btnAddFault;
    QPushButton *btnDeleteFault;
    QSpacerItem *horizontalSpacer;
    QWidget *tabVehicle;
    QWidget *tabStat;
    QMenuBar *menuBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1200, 800);
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        verticalLayout_1 = new QVBoxLayout(centralWidget);
        verticalLayout_1->setObjectName(QString::fromUtf8("verticalLayout_1"));
        tabWidget = new QTabWidget(centralWidget);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabFault = new QWidget();
        tabFault->setObjectName(QString::fromUtf8("tabFault"));
        verticalLayout_2 = new QVBoxLayout(tabFault);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        groupFilter = new QGroupBox(tabFault);
        groupFilter->setObjectName(QString::fromUtf8("groupFilter"));
        gridLayout = new QGridLayout(groupFilter);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        labelModel = new QLabel(groupFilter);
        labelModel->setObjectName(QString::fromUtf8("labelModel"));

        gridLayout->addWidget(labelModel, 0, 0, 1, 1);

        comboModel = new QComboBox(groupFilter);
        comboModel->addItem(QString());
        comboModel->setObjectName(QString::fromUtf8("comboModel"));
        comboModel->setMinimumSize(QSize(200, 0));

        gridLayout->addWidget(comboModel, 0, 1, 1, 1);

        labelStatus = new QLabel(groupFilter);
        labelStatus->setObjectName(QString::fromUtf8("labelStatus"));

        gridLayout->addWidget(labelStatus, 0, 2, 1, 1);

        comboStatus = new QComboBox(groupFilter);
        comboStatus->addItem(QString());
        comboStatus->setObjectName(QString::fromUtf8("comboStatus"));
        comboStatus->setMinimumSize(QSize(150, 0));

        gridLayout->addWidget(comboStatus, 0, 3, 1, 1);

        labelType = new QLabel(groupFilter);
        labelType->setObjectName(QString::fromUtf8("labelType"));

        gridLayout->addWidget(labelType, 0, 4, 1, 1);

        comboType = new QComboBox(groupFilter);
        comboType->addItem(QString());
        comboType->setObjectName(QString::fromUtf8("comboType"));
        comboType->setMinimumSize(QSize(150, 0));

        gridLayout->addWidget(comboType, 0, 5, 1, 1);

        btnQueryFault = new QPushButton(groupFilter);
        btnQueryFault->setObjectName(QString::fromUtf8("btnQueryFault"));
        btnQueryFault->setMinimumSize(QSize(80, 30));

        gridLayout->addWidget(btnQueryFault, 0, 6, 1, 1);


        verticalLayout_2->addWidget(groupFilter);

        tableFault = new QTableWidget(tabFault);
        tableFault->setObjectName(QString::fromUtf8("tableFault"));
        tableFault->setMinimumSize(QSize(0, 400));
        tableFault->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tableFault->setSelectionBehavior(QAbstractItemView::SelectRows);

        verticalLayout_2->addWidget(tableFault);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        btnAddFault = new QPushButton(tabFault);
        btnAddFault->setObjectName(QString::fromUtf8("btnAddFault"));
        btnAddFault->setMinimumSize(QSize(100, 35));

        horizontalLayout->addWidget(btnAddFault);

        btnDeleteFault = new QPushButton(tabFault);
        btnDeleteFault->setObjectName(QString::fromUtf8("btnDeleteFault"));
        btnDeleteFault->setMinimumSize(QSize(100, 35));

        horizontalLayout->addWidget(btnDeleteFault);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);


        verticalLayout_2->addLayout(horizontalLayout);

        tabWidget->addTab(tabFault, QString());
        tabVehicle = new QWidget();
        tabVehicle->setObjectName(QString::fromUtf8("tabVehicle"));
        tabWidget->addTab(tabVehicle, QString());
        tabStat = new QWidget();
        tabStat->setObjectName(QString::fromUtf8("tabStat"));
        tabWidget->addTab(tabStat, QString());

        verticalLayout_1->addWidget(tabWidget);

        MainWindow->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 1200, 26));
        MainWindow->setMenuBar(menuBar);
        statusBar = new QStatusBar(MainWindow);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        MainWindow->setStatusBar(statusBar);

        retranslateUi(MainWindow);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "\346\225\205\351\232\234\345\272\223\347\256\241\347\220\206\347\263\273\347\273\237", nullptr));
        groupFilter->setTitle(QApplication::translate("MainWindow", "\346\225\205\351\232\234\347\255\233\351\200\211", nullptr));
        labelModel->setText(QApplication::translate("MainWindow", "\350\275\246\345\236\213\357\274\232", nullptr));
        comboModel->setItemText(0, QApplication::translate("MainWindow", "1", nullptr));

        labelStatus->setText(QApplication::translate("MainWindow", "\346\225\205\351\232\234\347\212\266\346\200\201\357\274\232", nullptr));
        comboStatus->setItemText(0, QApplication::translate("MainWindow", "1", nullptr));

        labelType->setText(QApplication::translate("MainWindow", "\346\225\205\351\232\234\347\261\273\345\236\213\357\274\232", nullptr));
        comboType->setItemText(0, QApplication::translate("MainWindow", "1", nullptr));

        btnQueryFault->setText(QApplication::translate("MainWindow", "\346\237\245\350\257\242", nullptr));
        btnAddFault->setText(QApplication::translate("MainWindow", "\346\226\260\345\242\236\346\225\205\351\232\234", nullptr));
        btnDeleteFault->setText(QApplication::translate("MainWindow", "\345\210\240\351\231\244\346\225\205\351\232\234", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabFault), QApplication::translate("MainWindow", "\346\225\205\351\232\234\347\256\241\347\220\206", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabVehicle), QApplication::translate("MainWindow", "\350\275\246\345\236\213\347\256\241\347\220\206", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tabStat), QApplication::translate("MainWindow", "\347\273\237\350\256\241\345\210\206\346\236\220", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
