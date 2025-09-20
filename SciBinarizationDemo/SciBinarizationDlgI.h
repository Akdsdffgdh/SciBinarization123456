#pragma once

#include <QtWidgets/QWidget>
#include <ui_SciBinarizationDlgI.h>
#include<SciBinarizationAlg.h>
#include<SciBinarizationDlg.h>
#include<Alg.h>
#include<QtWidgets/QMessageBox>
#include<QtWidgets/QFileDialog>
#include <QtGui/QGuiApplication>  
#include <QtGui/QScreen>          
#include "SciErrorCode.h"
#include<SciMultiLanguage.h>
#include <SciChartsView.h>


//强制使用utf-8进行编码
#if _MSC_VER>=1600 //MSVC2015=1899
#pragma execution_charater_set("utf-8")
#endif

#define SCI_OK 0 //多语言设置成功

class SciBinarizationDlgI : public QDialog
{
    Q_OBJECT
   
public:
    SciBinarizationDlgI(QWidget *parent = nullptr);
    ~SciBinarizationDlgI();

    SciBinarizationAlg m_alg;//创建调用算法类
    SciVarArray               m_histogram;   // 直方图数据
    SciChartsView* m_histChart;  // 直方图绘制工具

    bool   m_ROIEditState = false;  // 检查是否框选ROI区域，false默认对整张图像进行处理

    //初始化二值化参数
    ThresholdMethod m_method=MANUAL;       // 二值化方法："MANUAL", "OTSU", "TRIANGLE"
    bool m_invert=false;          // 是否反转（目标为White时为true）
    int m_thresholdMin=100;     // 最小阈值（手动模式）
    int m_thresholdMax=255;     // 最大阈值（手动模式）

    long SetParam(ThresholdMethod method,bool invert,int thresholdMin,int thresholdMax);
    long GetParam(ThresholdMethod*method, bool *invert, int *thresholdMin, int *thresholdMax);
    long ShowDlg(SciImage& image);

private slots:

    //手动二值化参数设置控件
    void on_SliderMAX_valueChanged(int value);
    void on_SliderMIN_valueChanged(int value);
    void on_spinBoxMAX_valueChanged(int value);
    void on_spinBoxMIN_valueChanged(int value);

    //点击btnOK进行图像二值化并显示在labeldisplay
    void on_btnOK_clicked();

    //点击btnCancel图像恢复到二值化前
    void on_btnCancel_clicked();

private:
   
    Ui::SciBinarizationClass ui;

    SCIMV::SciMultiLanguage m_multiLang;  // 多语言设置的类：语言管理

    std::wstring m_str;  // 用于存储16位动态加载字符串

    bool invertBinary = false;  //颜色反转默认为不反转

    SciImage originalImage;//储存原始图片

    bool SaveOriginalImage = false;//标记是否已经保存图片

    SciROI ROI;// 二值化区域

    SciROIType ROIType;//ROI类型

    // 存储初始窗口大小（用于计算缩放比例）
    int m_originalWidth;
    int m_originalHeight;

    // 存储控件初始几何信息（位置和大小）
    QMap<QWidget*, QRect> m_widgetGeometryMap;
    // 存储控件初始字体信息（用于缩放字体）
    QMap<QWidget*, QFont> m_widgetFontMap;

    //多语言设置
    void setMultiLanguage();

    //绘制直方图
    void SciDrawHistogram(SciImage& img);

    // 初始化直方图控件
    void initHistogramChart();

    //自适应界面缩放
    void AdaptWidgetSize();

    //重写窗口大小改变事件函数
    void resizeEvent(QResizeEvent* event);

};
