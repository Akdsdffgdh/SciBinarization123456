#include "Alg.h"


Alg::Alg()
{
}

Alg::~Alg()
{
}

cv::Mat Alg::Binarize(const cv::Mat& input, int threshold, int Max, ThresholdMethod method)
{
    cv::Mat output;

    // 预处理：将图像转换为单通道灰度图
    if (input.channels() > 1)
        cv::cvtColor(input, output, cv::COLOR_BGR2GRAY);
    else
        input.copyTo(output);

    // 自动阈值计算（非手动模式）
    if (method != MANUAL)
    {
        // 调用内部算法计算最优阈值
        threshold = CalculateThreshold(output, method);
        // 自动阈值模式下，最大值固定为255（白色）
        Max = 255;
    }

    // 执行OpenCV内置的阈值处理
    cv::threshold(output, output, threshold, Max, cv::THRESH_BINARY);

    return output;
}

int Alg::CalculateThreshold(const cv::Mat& input, ThresholdMethod method)
{
    cv::Mat grayImage;

    // 预处理：确保输入为单通道灰度图像
    if (input.channels() > 1)
        cv::cvtColor(input, grayImage, cv::COLOR_BGR2GRAY);
    else
        grayImage = input.clone();

    // 设置阈值计算标志
    int flags = 0;
    if (method == OTSU)
        flags = cv::THRESH_OTSU;       // Otsu算法标志（基于类间方差最大化）
    else if (method == TRIANGLE)
        flags = cv::THRESH_TRIANGLE;   // 三角形算法标志（基于直方图几何特性）

    // 调用OpenCV的阈值函数计算最佳阈值
    double calculatedThreshold = cv::threshold(grayImage, grayImage, 0, 255, cv::THRESH_BINARY | flags);

    return static_cast<int>(calculatedThreshold);
}

void Alg::CalculateMinMax(const cv::Mat& input, double& minVal, double& maxVal)
{
    cv::Mat grayImage;
    // 预处理：确保输入为单通道灰度图像
    if (input.channels() > 1)
        cv::cvtColor(input, grayImage, cv::COLOR_BGR2GRAY);
    else
        grayImage = input.clone();
    //调用opencv计算灰度最大最小值
    cv::minMaxLoc(grayImage, &minVal, &maxVal);
}



