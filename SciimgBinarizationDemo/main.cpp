#include <QtWidgets/QApplication>
#include"SciBinarizationDlg.h"

//强制使用utf-8进行编码
#if _MSC_VER>=1600 //MSVC2015=1899
#pragma execution_charater_set("utf-8")
#endif


int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    SciBinarizationDlg w;
    SciImage img;
    img.ReadImage("D:\\Desktop\\DavidQiu\\SciBinarizationDemo\\SciBinarizationDemo\\111.jpg");

    w.SetDlgParam(MANUAL,false,100,255);
    long result= w.ShowDialog(img);
   
    return app.exec();
}
