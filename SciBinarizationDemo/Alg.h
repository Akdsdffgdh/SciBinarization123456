#pragma once
#include<SciBinarizationDlg.h>
#include<iostream>
#include<opencv2/opencv.hpp>
#include<QDebug>

// 图像二值化阈值计算方法枚举
//enum  ThresholdMethod
//{
//    MANUAL,     // 手动阈值：使用用户指定的固定阈值
//    OTSU,       //Otsu算法：基于类间方差最大化的自动阈值方法
//    TRIANGLE    //三角形算法：基于直方图形状的自动阈值方法
//};

/**
 * 图像二值化算法类
 * 提供多种阈值计算和二值化方法，支持手动阈值和多种自动阈值算法
 */
class Alg
{
public:
    Alg();
    ~Alg();

    /**
      * 执行图像二值化处理
      *
      * @param input       输入图像(支持单通道灰度图或多通道彩色图)
      *                    - 若为多通道图像，会自动转换为灰度图处理
      * @param Minthreshold 阈值(仅在MANUAL模式下有效)
      *                    - 取值范围: 0-255
      * @param Maxthreshold 二值化后的最大值(仅在MANUAL模式下有效)
      *                    - 通常为255(白色)
      * @param method     阈值计算方法(默认为手动阈值)
      *
      * @return 二值化后的单通道图像(8位无符号)
      *
      * @note 对于自动阈值方法(如OTSU、TRIANGLE)，Minthreshold参数会被忽略
      * @note 内部会自动处理输入图像的通道转换和灰度化
      */
    cv::Mat Binarize(const cv::Mat& input, int Minthreshold, int Maxthreshold, ThresholdMethod method);

    /**
     * 计算图像的最佳阈值
     *
     * @param input 输入图像(应为单通道灰度图)
     * @param method 阈值计算方法
     *
     * @return 计算得到的阈值(0-255)
     *
     * @throws std::invalid_argument 如果输入图像不是单通道
     *
     * @note 该方法仅计算阈值，不执行二值化操作
     * @note 不同算法计算阈值的原理不同:
     *       - MANUAL: 返回传入的固定阈值
     *       - OTSU: 基于类间方差最大化计算
     *       - TRIANGLE: 基于直方图形状分析计算
     */
    int CalculateThreshold(const cv::Mat& input, ThresholdMethod method);

    /**
     * 计算图像的灰度最大值和最小值
     *
     * @param input 输入图像(应为单通道灰度图)
     * @param minVal 输出参数，存储图像的最小灰度值
     * @param maxVal 输出参数，存储图像的最大灰度值
     *
     * @throws std::invalid_argument 如果输入图像不是单通道
     */
    void CalculateMinMax(const cv::Mat& input, double& minVal, double& maxVal);

};




