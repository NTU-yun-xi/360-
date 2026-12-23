#include "Window/widget.h"
#include "Window/loginwin.h"
#include "Thread/writethread.h"
#include "Thread/camerathread.h"
#include <QApplication>
#include <opencv2/opencv.hpp>
#include "Window/systemmainwin.h"
#include "Thread/filesplitthread.h"
using namespace std;
using namespace cv;

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    SystemMainWin w;
    w.show();
    return a.exec();
}
