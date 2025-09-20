#include "SciBinarizationAlg.h"
#include<QDebug>


SciBinarizationAlg::SciBinarizationAlg()
{
}

SciBinarizationAlg::~SciBinarizationAlg()
{
}

cv::Mat SciBinarizationAlg::SciBinarization(const cv::Mat& input,
    ThresholdMethod method,
    int thresholdValue,
    int maxValue,
    bool invertBinary)
{
    // 确保输入图像有效
    if (input.empty())
    {
        return cv::Mat(); // 返回空矩阵表示处理失败
    }

    // 执行二值化处理
    cv::Mat binaryMat;

    // 创建二值化算法实例
    Alg alg;

    // 调用二值化算法
    binaryMat = alg.Binarize(input, thresholdValue, maxValue, method);

    cv::Mat resultMat;

    // 是否进行图像颜色反转
    if (invertBinary) 
    {
        cv::bitwise_not(binaryMat, resultMat);  // 反转黑白
    }
    else 
    {
        resultMat = binaryMat.clone();
    }

    return resultMat; // 返回处理后的图像
}

void SciBinarizationAlg::CalculateGRAYScale(const cv::Mat& input,double& minVal, double& maxVal, double& meanVal)
{
    //创建算法类实例，计算最大最小值
    Alg alg;
    alg.CalculateMinMax(input, minVal, maxVal);
    //计算图像灰度均值
    cv::Scalar meanVal1 = cv::mean(input);
    meanVal = (meanVal1[0]+meanVal1[1]+meanVal1[2])/3;

}


long SciBinarizationAlg::CaculateHistogram(SciImage& srcImage, SciROI& ROI, SciVarArray* histogramData) 
{
    //调用SciThresholdDlg.h的直方图计算函数
    long histdata = hist.CaculateHist(srcImage,ROI,histogramData);
    return histdata;
};


