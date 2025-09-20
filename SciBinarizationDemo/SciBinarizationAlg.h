#pragma once
#include<SciBinarizationDlg.h>
#include <QtWidgets/QWidget>
#include<opencv2/opencv.hpp>
#include<SciThresholdDlg.h>
#include<Alg.h>

//强制使用utf-8进行编码
#if _MSC_VER>=1600 //MSVC2015=1899
#pragma execution_charater_set("utf-8")
#endif

class SciBinarizationAlg
{
   
public:
    SciBinarizationAlg();
    ~SciBinarizationAlg();

    SCIMV::SciThreshold hist; //定义一个二值化的算法类，使用其中的直方图计算函数

    /**********************************************************************************************
        Function: SciBinarization
        Description: 调用SciBinarization.dll的Binarize()函数进行二值化处理
        Input:
            input         (cv::Mat):    输入源图像。
            method              (ThresholdMethod):阈值计算的办法（MANUAL/OSTU/TRIANGLE）。
            thresholdValue     (int)阈值，默认为100
            maxValue           （int）最大值，，默认为255
            invertBinary        （bool）是否进行图像颜色反转
        Output:
            output    (cv::Mat): 输出二值化结果。
        Return: 成功返回0，其他返回值见错误码。
        **********************************************************************************************/
    cv::Mat SciBinarization(const cv::Mat& input,
        ThresholdMethod method,
        int thresholdValue = 100,
        int maxValue = 255,
        bool invertBinary = false);

    //计算原图的灰度最大值，最小值，平均值
     /**********************************************************************************************
     Function: CaculateGRAYScale
     Description: 计算原图的灰度最大值，最小值，平均值
     Input:
            input         (cv::Mat):    输入源图像。
     Output:  
            minVal         (double):图像最小值
            maxVal         (double):图像最大值
            meanVal        (double):图像平均值
     Return: 成功返回0，其他返回值见错误码。
     **********************************************************************************************/
    void CalculateGRAYScale(const cv::Mat& input,double& minVal, double& maxVal, double& meanVal);

    /**********************************************************************************************
        Function: CaculateHist
        Description: 统计当前图像的直方图数据
        Input:
            srcImage         (SciImage):    输入源图像。
            ROI              (SciROI):      ROI的范围。
        Output:
            histogramData    (SciVarArray): 输出直方图数据变量数组。
        Return: 成功返回0，其他返回值见错误码。
        **********************************************************************************************/
    long CaculateHistogram(SciImage& srcImage, SciROI& ROI, SciVarArray* histogramData);

};
