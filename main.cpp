#include "EquipmentManager.h"
#include <QApplication>
#include <QStyleFactory>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Set application properties
    a.setApplicationName("Studio Digital Equipment Manager");
    a.setApplicationVersion("2.0.0");
    a.setOrganizationName("Studio Digital");
    a.setOrganizationDomain("studiodigital.com");

    // Set fusion style for modern look
    a.setStyle(QStyleFactory::create("Fusion"));

    EquipmentManager w;
    w.show();

    return a.exec();
}
