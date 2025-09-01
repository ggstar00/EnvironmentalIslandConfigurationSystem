#include "modules/designer/HMIDesigner.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // 创建HMI设计器窗口
    HMIDesigner designer;
    designer.show();

    return app.exec();
}
