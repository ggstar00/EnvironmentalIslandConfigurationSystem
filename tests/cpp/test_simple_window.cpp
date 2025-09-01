#include <QApplication>
#include <QMainWindow>
#include <QLabel>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    qDebug() << "Creating simple test window...";
    
    QMainWindow window;
    window.setWindowTitle("Simple Test Window");
    window.setCentralWidget(new QLabel("Test Window - If you see this, Qt is working!"));
    window.resize(800, 600);
    
    qDebug() << "Showing window...";
    window.show();
    
    qDebug() << "Starting event loop...";
    return app.exec();
}
