#include "SciBinarizationDlgI.h"
#include"SciBinarizationAlg.h"
#include<QImageLabelWnd.h>
#include<SciData.h>
#include<Alg.h>
#include<QLayout>
#include<QDebug>



//强制使用utf-8进行编码
#if _MSC_VER>=1600 //MSVC2015=1899
#pragma execution_charater_set("utf-8")
#endif


SciBinarizationDlgI::SciBinarizationDlgI(QWidget *parent)
    : QDialog(parent)
{
    ui.setupUi(this);
}

SciBinarizationDlgI::~SciBinarizationDlgI()
{
    SciDestoryImageWnd(ui.labelDisplay->imgWndID);
    if (m_histChart)
    {
        delete m_histChart;
    }

}

long SciBinarizationDlgI::SetParam(ThresholdMethod method, bool invert, int thresholdMin, int thresholdMax)
{
    if (method==NULL)
    {
        return SCI_ERR_INPARA_1;
    }
    if (thresholdMin < 0 || thresholdMin > 255)
    {
        return SCI_ERR_INPARA_3;
    }
    if (thresholdMax < 0 || thresholdMax > 255)
    {
        return SCI_ERR_INPARA_4;
    }
    if (thresholdMin > thresholdMax)
    {
        return SCI_ERR_INPARA_4;
    }
    
    m_method = method;
    m_invert = invert;
    m_thresholdMin = thresholdMin;
    m_thresholdMax = thresholdMax;
    
    // 把参数同步到界面上
    if (m_method == 0 )
    {
        method = MANUAL;
        ui.comboBoxMethod->setCurrentIndex(0);
    }
    else if (m_method == 1 )
    {
        method = OTSU;
        ui.comboBoxMethod->setCurrentIndex(1);
    }
    else if (m_method == 2)
    {
        method = TRIANGLE;
        ui.comboBoxMethod->setCurrentIndex(2);
    }
    else {
       
        return SCI_ERR_INPARA_LENGTH;
    }

    if (invert==false)
    {
        ui.comboBoxTarget->setCurrentIndex(0);
    }
    else
    {
        ui.comboBoxTarget->setCurrentIndex(1);
    }

    ui.SliderMIN->setValue(m_thresholdMin);
    ui.SliderMAX->setValue(m_thresholdMax);
    ui.spinBoxMIN->setValue(m_thresholdMin);
    ui.spinBoxMAX->setValue(m_thresholdMax);

    return SCI_OK;
}

long SciBinarizationDlgI::GetParam(ThresholdMethod *method, bool *invert, int *thresholdMin, int *thresholdMax)
{
    *method = m_method;
    *invert = m_invert;
    *thresholdMin = m_thresholdMin;
    *thresholdMax = m_thresholdMax;

    return SCI_OK;
}

long SciBinarizationDlgI::ShowDlg(SciImage& image)
{
    ui.comboBoxTarget->clear();  // 先清空，避免重复添加
    ui.comboBoxTarget->addItem("Black", false); // 默认选项，不反转
    ui.comboBoxTarget->addItem("White", true);  // 选择White时反转
    ui.comboBoxTarget->setCurrentIndex(0); // 默认首选黑色区域

    ui.comboBoxMethod->clear();
    ui.comboBoxMethod->addItem("MANUAL");  // 必须添加选项，否则索引无效
    ui.comboBoxMethod->addItem("OTSU");
    ui.comboBoxMethod->addItem("TRIANGLE");
    ui.comboBoxMethod->setCurrentIndex(0);
   
    ui.SliderMIN->setValue(m_thresholdMin);
    ui.SliderMAX->setValue(m_thresholdMax);
    ui.spinBoxMIN->setValue(m_thresholdMin);
    ui.spinBoxMAX->setValue(m_thresholdMax);

    // 显示原始图像
    SciDisplayImage(ui.labelDisplay->imgWndID, image);
    SciRefresh(ui.labelDisplay->imgWndID);

    // 初始化直方图控件
    initHistogramChart();
    //界面自适应大小
    AdaptWidgetSize();
    //多语言设置
    setMultiLanguage();
    long lRet = this->exec();

    return lRet;
}

void SciBinarizationDlgI::AdaptWidgetSize()
{
    // 记录初始窗口大小（在构造函数完成后调用，确保UI已初始化）
    m_originalWidth = this->width();
    m_originalHeight = this->height();

    // 收集所有需要自适应的控件
    QList<QWidget*> widgets = 
    {
        ui.btnOK, ui.btnCancel,
        ui.comboBoxTarget, ui.comboBoxMethod,
        ui.SliderMIN, ui.SliderMAX,
        ui.spinBoxMIN, ui.spinBoxMAX, ui.spinBoxGmin, ui.spinBoxGmax, ui.spinBoxGmean,
        ui.labelDisplay, ui.label_2, ui.label_3, ui.label_4, ui.label_5,
        ui.label_6, ui.label_7, ui.label_8, ui.label_9,
        ui.Histwidget,ui.scrollArea
    };

    // 存储每个控件的初始几何信息和字体
    foreach(QWidget * widget, widgets) 
    {
        if (widget) 
        {  // 确保控件指针有效
            m_widgetGeometryMap[widget] = widget->geometry();  // 位置和大小
            m_widgetFontMap[widget] = widget->font();          // 字体信息
        }
    }
}


void SciBinarizationDlgI::resizeEvent(QResizeEvent* event)
{
    // 调用父类事件处理（必须保留）
    QWidget::resizeEvent(event);

    // 避免初始状态下的无效缩放（窗口未初始化完成时）
    if (m_originalWidth <= 0 || m_originalHeight <= 0) {
        return;
    }

    // 计算当前窗口与初始窗口的缩放比例
    double scaleX = static_cast<double>(this->width()) / m_originalWidth;
    double scaleY = static_cast<double>(this->height()) / m_originalHeight;

    // 遍历所有控件，按比例调整大小和位置
    QMapIterator<QWidget*, QRect> it(m_widgetGeometryMap);
    while (it.hasNext()) {
        it.next();
        QWidget* widget = it.key();
        QRect originalRect = it.value();  // 初始几何信息

        if (!widget) continue;  // 跳过无效控件

        // 计算新的位置和大小（四舍五入到整数）
        int newX = qRound(originalRect.x() * scaleX);
        int newY = qRound(originalRect.y() * scaleY);
        int newWidth = qRound(originalRect.width() * scaleX);
        int newHeight = qRound(originalRect.height() * scaleY);

        // 设置控件新几何信息（避免负数或零大小）
        widget->setGeometry(
            newX, newY,
            qMax(newWidth, 1),  // 最小宽度为1
            qMax(newHeight, 1)  // 最小高度为1
        );

        // 缩放字体（按最小比例缩放，避免字体过大）
        if (m_widgetFontMap.contains(widget)) {
            QFont font = m_widgetFontMap[widget];
            font.setPointSizeF(font.pointSizeF() * qMin(scaleX, scaleY));
            widget->setFont(font);
        }
    }
  
}

void SciBinarizationDlgI::initHistogramChart()
{
 
    // 创建并初始化图表
    m_histChart = new SciChartsView(ui.Histwidget);
   
    // 初始化图表
    m_histChart->InitChart(SciVar(""), AlignBottom, AlignLeft, Light);
    
    // 添加坐标轴
    m_histChart->AddAxis(SciVar(""), AlignBottom);//创建x轴
    m_histChart->AddAxis(SciVar(""), AlignLeft);//创建y轴
    m_histChart->SetAxisRange(0,256, AlignBottom);//x轴范围（灰度范围0-255)
    
    // 设置图表样式
    m_histChart->SetLegend(AlignBottom, false);  // 隐藏图例（单系列无需图例）
    m_histChart->SetAxisVisiable(true, AlignBottom);  // 显示辅助读数
    m_histChart->setAxisColor(255,255,255, AlignBottom); //将x轴设为白色
}

void SciBinarizationDlgI::SciDrawHistogram(SciImage &img)
{
    // ROI初始化
    if (!m_ROIEditState)
    {
        SciPoint topLeftPoint(1, 1);
        SciPoint bottomRightPoint(img.Width(), img.Height());
        ROI.GenRect1(topLeftPoint, bottomRightPoint);
    }

    //清除旧数据
    m_histChart->RemoveAllSeries();

    //计算直方图
    long hRet = m_alg.CaculateHistogram(img, ROI, &m_histogram);

    //SciVarArray转换SciPointArray
    SciPointArray histPointArray;
    for (int i = 0; i < 256; ++i) 
    {
        SciPoint point(i, m_histogram[i]);
        histPointArray.Append(point);// 折线图点：(灰度值, 像素数)
    }

    //根据计算得到的直方图绘制折线图
    SciVar dataName("Hist");
    hRet = m_histChart->AddSeries(dataName, histPointArray,Line);

    //设置线宽
    m_histChart->SetLineShape(1,dataName,false);

    //设置线颜色
    m_histChart->SetSeriesColor(0,0,255,dataName);

    //验证计算直方图是否成功
    if (hRet != 0) {
        qDebug() << "Failed to add series! Error code:" << hRet;
        return;
    }

    // 刷新图表
    ui.Histwidget->update();

    //图表控件重绘
    ui.Histwidget->repaint();
   
}

//多语言设置
void SciBinarizationDlgI::setMultiLanguage()
{
    QString name;
    
    m_str = L"Binarization";
    m_multiLang.DynamicLoadString("IDS_BINARIZATION", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    setWindowTitle(name);

    m_str = L"Target Area";
    m_multiLang.DynamicLoadString("IDS_TARGET_AREA", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    ui.label_2->setText(name);

    m_str = L"Method";
    m_multiLang.DynamicLoadString("IDS_METHOD", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    ui.label_3->setText(name);

    m_str = L"MANUAL";
    m_multiLang.DynamicLoadString("IDS_MANUAL", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    ui.comboBoxMethod->setItemText(0,name);

    m_str = L"OTSU";
    m_multiLang.DynamicLoadString("IDS_OTSU", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    ui.comboBoxMethod->setItemText(1, name);

    m_str = L"TRIANGLE";
    m_multiLang.DynamicLoadString("IDS_TRIANGLE", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    ui.comboBoxMethod->setItemText(2, name);

    m_str = L"Black";
    m_multiLang.DynamicLoadString("IDS_BLACK", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    ui.comboBoxTarget->setItemText(0, name);

    m_str = L"White";
    m_multiLang.DynamicLoadString("IDS_WHITE", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    ui.comboBoxTarget->setItemText(1, name);

    m_str = L"Min Value";
    m_multiLang.DynamicLoadString("IDS_MIN_VALUE", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    ui.label_4->setText(name);

    m_str = L"MAX Value";
    m_multiLang.DynamicLoadString("IDS_MAX_VALUE", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    ui.label_5->setText(name);

    m_str = L"Mean Value";
    m_multiLang.DynamicLoadString("IDS_MEAN_VALUE", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    ui.label_6->setText(name);

    m_str = L"Histogram";
    m_multiLang.DynamicLoadString("IDS_HSITORGRAM", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    ui.label_7->setText(name);

    m_str = L"High Threshold";
    m_multiLang.DynamicLoadString("IDS_HIGH_THRESHOLD", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    ui.label_8->setText(name);

    m_str = L"Low Threshold";
    m_multiLang.DynamicLoadString("IDS_LOW_THRESHOLD", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    ui.label_9->setText(name);

    m_str = L"OK";
    m_multiLang.DynamicLoadString("IDS_OK", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    ui.btnOK->setText(name);

    m_str = L"Cancel";
    m_multiLang.DynamicLoadString("IDS_CANCEL", "SciBinarizationDemo", &m_str);
    name = QString::fromUtf16((const ushort*)m_str.c_str());
    ui.btnCancel->setText(name);

}

// SliderMAX滑动时更新spinBoxMAX
void SciBinarizationDlgI::on_SliderMAX_valueChanged(int value)
{
    // 阻止spinBoxMAX的valueChanged信号触发，避免循环调用
    ui.spinBoxMAX->blockSignals(true);
    ui.spinBoxMAX->setValue(value);
    ui.spinBoxMAX->blockSignals(false);

    // 确保最小值不超过最大值
    if (ui.SliderMIN->value() > value) 
    {
        ui.SliderMIN->setValue(value);
    }
}

// spinBoxMAX值改变时更新SliderMAX
void SciBinarizationDlgI::on_spinBoxMAX_valueChanged(int value)
{
    // 阻止SliderMAX的valueChanged信号触发，避免循环调用
    ui.SliderMAX->blockSignals(true);
    ui.SliderMAX->setValue(value);
    ui.SliderMAX->blockSignals(false);

    // 确保最小值不超过最大值
    if (ui.spinBoxMIN->value() > value) 
    {
        ui.spinBoxMIN->setValue(value);
    }
}

// SliderMIN滑动时更新spinBoxMIN
void SciBinarizationDlgI::on_SliderMIN_valueChanged(int value)
{
    // 阻止spinBoxMIN的valueChanged信号触发，避免循环调用
    ui.spinBoxMIN->blockSignals(true);
    ui.spinBoxMIN->setValue(value);
    ui.spinBoxMIN->blockSignals(false);

    // 确保最大值不小于最小值
    if (ui.SliderMAX->value() < value) 
    {
        ui.SliderMAX->setValue(value);
    }
}

// spinBoxMIN值改变时更新SliderMIN
void SciBinarizationDlgI::on_spinBoxMIN_valueChanged(int value)
{
    // 阻止SliderMIN的valueChanged信号触发，避免循环调用
    ui.SliderMIN->blockSignals(true);
    ui.SliderMIN->setValue(value);
    ui.SliderMIN->blockSignals(false);

    // 确保最大值不小于最小值
    if (ui.spinBoxMAX->value() < value) 
    {
        ui.spinBoxMAX->setValue(value);
    }
}

void SciBinarizationDlgI::on_btnCancel_clicked()
{
    //判断是否已经保存原图
    if (!SaveOriginalImage || originalImage.pData==NULL)
    {
        QMessageBox::warning(this, "Warning", "No original image to restore!");
        return;
    }

    // 显示原始图像
    SciDisplayImage(ui.labelDisplay->imgWndID, originalImage);
    SciRefresh(ui.labelDisplay->imgWndID);

    SaveOriginalImage = false;
    
    //清除ChartView的所有数据
    m_histChart->RemoveAllSeries();
}

void SciBinarizationDlgI::on_btnOK_clicked()
{
    // 从控件获取当前显示的图片（核心步骤）
    SciImage sciimg,scigray,sciresult;
    ui.labelDisplay->GetImg(ui.labelDisplay->imgWndID,&sciimg);
    
    //验证是否获取控件图片
    if (sciimg.pData == nullptr)
    {
        QMessageBox::warning(this, "Error", "get SciImage failed!");
    }

    // SciImage转cv::Mat
    cv::Mat* imgPtr = static_cast<cv::Mat*>(sciimg.pData);

    //绘制原图直方图
    m_histChart->RemoveAllSeries(); //清除ChartView的所有数据

    // 堆上创建cv::Mat（手动分配，避免栈内存生命周期问题）
    cv::Mat* cvgray = new cv::Mat();
    cv::cvtColor(*imgPtr, *cvgray, cv::COLOR_RGB2GRAY);
    scigray.pData = cvgray;
    SciDrawHistogram(scigray);

    //手动释放堆内存，避免内存泄漏
    delete cvgray;
    scigray.pData = nullptr;  // 避免野指针

    //验证是否已经转换为cv::Mat
    if (!imgPtr || imgPtr->empty())
    {
        QMessageBox::warning(this, "Error", "Failed to change to cv::Mat from SciImage!");
        return;
    }

    //计算原始图像图像灰度最大值，最小值，均值
    double min, max, mean;
    m_alg.CalculateGRAYScale(*imgPtr, min, max, mean);
    ui.spinBoxGmin->setValue(static_cast<int>(min));
    ui.spinBoxGmax->setValue(static_cast<int>(max));
    ui.spinBoxGmean->setValue(static_cast<int>(mean));

    //复制一份原图以供恢复图像使用
    if (!SaveOriginalImage)
    {
        originalImage = sciimg.ShallowCopy();
        SaveOriginalImage = true;
    }

    //确保使用正确的方法进行二值化计算
    QString methodStr = ui.comboBoxMethod->currentText();
    ThresholdMethod method;
    if (methodStr == "MANUAL" || methodStr == "手动二值化") 
    {
        method = MANUAL;
    }
    else if (methodStr == "OTSU" || methodStr == "大津法二值化")
    {
        method = OTSU;
    }
    else if (methodStr == "TRIANGLE" || methodStr == "三角法二值化")
    {
        method = TRIANGLE;
    }
    else {
        QMessageBox::warning(this, "Error", "Unsupported method!");
        return;
    }

    // 获取阈值和反转参数
    int threshold = ui.spinBoxMIN->value();
    int maxVal = ui.spinBoxMAX->value();
    bool invert = ui.comboBoxTarget->currentData().toBool();
    
    // 执行二值化
    cv::Mat resultMat = m_alg.SciBinarization(*imgPtr, method, threshold, maxVal, invert);
    if (resultMat.empty())
    {
        QMessageBox::warning(this, tr("Error"), tr("Binarization failed!"));
        return;
    }

    //将cv::Mat结果转换为SciImage
    cv::Mat* resultMatPtr = new cv::Mat(resultMat);
    sciresult.pData = resultMatPtr;
    
    // 显示结果
    SciDisplayImage(ui.labelDisplay->imgWndID, sciresult);
    SciRefresh(ui.labelDisplay->imgWndID);

    //手动释放堆内存，避免内存泄漏
    delete resultMatPtr;
    sciresult.pData = nullptr;

    // 提示成功
    QMessageBox::information(this, tr("Success"), tr("Binarization completed!"));
    
}

