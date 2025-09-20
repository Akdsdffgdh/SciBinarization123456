#pragma once

#include "SciData.h"
#include "Sci3DData.h"



namespace SCIMV //定义名空间
{
#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif


	//界面类
	class SCI_DLL_EXPORTS Sci3DThresholdDlg
	{
	public:
		Sci3DThresholdDlg();
		~Sci3DThresholdDlg();
	public:

		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示界面
		Input:
		-srcImage         输入要处理的图片（8U,16U,32S,32F,64F）
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long ShowDialog(SciRangeImage &srcImage);
		/**********************************************************************************************
		Function: SetParam
		Description: 设置算子参数
		Input:
		ROI              支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask。
		thresholdMethod  二值化方法 0手动二值化（二值图） 1 手动二值化（真值图）  2 自适应局部二值化（二值图） 3 自适应局部二值化（真值图） 4 自动二值化（二值图）
		lightOrDark      0或1, 0则是二值化后图像的目标区域为255，1则是二值化后图像的目标区域为0
		inRegion         0：区域内  1：区域外
		lowerThreshold   最小阈值
		upperThreshold   最大阈值 最大阈值需大于最小阈值
		delta：			 阈值偏移量
		blockSize：      [3,1000或图片宽的一半]的奇数
		filteringMethod  滤波方法选择 2(SCI_FILTER_MEAN): 均值滤波 0(SCI_FILTER_GAUSSIAN): 高斯滤波
		fillType  		 插值方法  0；无效值插值  1：近邻插值
		Return: 成功返回0,其他返回值见错误码
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int thresholdMethod, int lightOrDark, int inRegion, double lowerThreshold, double upperThreshold,
			double delta, int blockSize, int filteringMethod, int fillType);

		/**********************************************************************************************
		Function: GetParam
		Description: 获取算子参数
		output:
		ROI              支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask。
		thresholdMethod  二值化方法 0手动二值化（二值图） 1 手动二值化（真值图）  2 自适应局部二值化（二值图） 3 自适应局部二值化（真值图） 4 自动二值化（二值图）
		lightOrDark      0或1, 0则是二值化后图像的目标区域为255，1则是二值化后图像的目标区域为0
		inRegion         0：区域内  1：区域外
		lowerThreshold   最小阈值
		upperThreshold   最大阈值 最大阈值需大于最小阈值
		delta：			 阈值偏移量
		blockSize：      [3,1000或图片宽的一半]的奇数
		filteringMethod  滤波方法选择 2(SCI_FILTER_MEAN): 均值滤波 0(SCI_FILTER_GAUSSIAN): 高斯滤波
		fillType  		 插值方法  0；无效值插值  1：近邻插值
		Return: 成功返回0,其他返回值见错误码
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *thresholdMethod, int *lightOrDark, int *inRegion, double *lowerThreshold, double *upperThreshold,
			double *delta, int *blockSize, int *filteringMethod, int *fillType);

		/**********************************************************************************************
		Function: Execute
		Description: 执行函数
		Input:
		srcImage           输入待处理二值化图像（8U,16U,32S,32F,64F）
		Output:
		dstImage	       二值化后的2D图像
		dstRangeImage	   处理后的真值图
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciRangeImage &srcImage, SciImage *dstImage, SciRangeImage *dstRangeImage);


	private:
		void *pVar;//存中间变量
	};


	//算法类
	class SCI_DLL_EXPORTS Sci3DThreshold
	{
	public:
		Sci3DThreshold(void);
		~Sci3DThreshold(void);

		/**********************************************************************************************************
		Function: Threshold
		Description:        手动二值化:根据设定的阈值范围，将阈值范围内的图像的深度值置为255，其他的置为0。
		Input:
		-srcRangeImage      输入深度图（8U,16U,32S,32F,64F）
		-ROI                支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask。
		-LightOrDark		0或1, 0则是二值化后图像的目标区域为255，1则是二值化后图像的目标区域为0
		-lowerThreshold	  		低阈值，不得大于高阈值。
		-upperThreshold			高阈值
		Output:
		-dstImage				 结果（8u）
		Return:              正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long Threshold(SciRangeImage &srcRangeImage, SciROI &ROI, SciImage *dstImage, int  LightOrDark, double lowerThreshold, double upperThreshold);

		/**********************************************************************************************************
		Function: Threshold,输出深度图和二值图
		Description:      inRegion为0，保留在阈值（lowerThreshold, upperThreshold）区间内的数据,区间外的按填充方式填充，填充方式：0：默认填充无效值    1：近邻值填充
		inRegion为1，保留在阈值区间外的数据,区间内的按填充方式填充，填充方式：0：默认填充无效值    1：近邻值填充
		Input:
		-srcRangeImage      输入深度图（8U,16U,32S,32F,64F）
		-ROI                支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask。
		-inRegion			0:保留在阈值区间内的数据,区间外的填充，1:保留阈值区间外的数据,区间内的填充
		-lowerThreshold	  		低阈值，不得大于高阈值。
		-upperThreshold			高阈值
		-fillType           填充方式：0：默认填充无效值    1：近邻值填充
		Output:
		-dstImage				 结果（8u）
		-dstRangeImage			 输出深度图（8U,16U,32F,64F）
		Return:              正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long Threshold(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int  inRegion, double lowerThreshold, double upperThreshold, int fillType, SciImage *dstImage = NULL);

		/**********************************************************************************************************
		Function: AutoThreshold
		Description:        自动二值化:自动计算全局阈值，将大于阈值范围的图像的深度值置为255，其他的置为0。
		Input:
		-srcRangeImage     输入深度图（8U,16U,32S,32F,64F）
		-ROI               支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask。
		-LightOrDark	   0或1, 0则是二值化后图像的目标区域为255，1则是二值化后图像的目标区域为0
		Output:
		-dstImage          结果（8u）
		Return:            正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long AutoThreshold(SciRangeImage &srcRangeImage, SciROI &ROI, SciImage *dstImage, int  LightOrDark);

		/**********************************************************************************************************
		Function: AdaptiveThreshold
		Description:        自适应局部二值化：自动计算局部阈值，将大于阈值范围的图像的深度值置为255，其他的置为0。
		Input:
		-srcRangeImage      输入深度图（8U,16U,32S,32F,64F）
		-ROI                支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask。
		-delta：            delta >=0
		-LightOrDark		0或1, 0则是二值化后图像的目标区域为255，1则是二值化后图像的目标区域为0
		-blockSize         [3,1000或图片宽的一半]的奇数
		filteringMethod     滤波方法选择 2 均值滤波 0 高斯滤波
		Output:
		-dstImage       结果（8u）
		Return:              正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long AdaptiveThreshold(SciRangeImage &srcRangeImage, SciROI &ROI, SciImage *dstImage, int  lightOrDark, double delta, int blockSize, int filteringMethod);

		/**********************************************************************************************************
		Function: AdaptiveThreshold
		Description:        自适应局部二值化：
		Input:
		-srcRangeImage      输入深度图（8U,16U,32S,32F,64F）
		-ROI                支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask。
		-delta：            delta >=0
		-inRegion			inRegion为0，保留大于自适应阈值的数据,小于自适应阈值的按填充方式填充，填充方式：0：默认填充无效值    1：近邻值填充
		inRegion为1，保留小于自适应阈值的数据,大于自适应阈值的按填充方式填充，填充方式：0：默认填充无效值    1：近邻值填充
		-blockSize          [3,1000或图片宽的一半]的奇数
		filteringMethod		滤波方法选择 2 均值滤波 0 高斯滤波
		Output:
		-dstRangeImage		输出深度图（8U,16U,32F,64F），输入和输出相同
		-dstImage			结果（8u）
		Return:              正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long AdaptiveThreshold(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int  inRegion, double delta, int blockSize, int filteringMethod, int fillType, SciImage *dstImage = NULL);
		/**********************************************************************************************************
		Function: Dyn3DThreshold
		Description:        动态阈值二值化：预处理图像（srcFilterRangeImage）减去源图图像（srcRangeImage）所得差值小于delta就认为是目标区域，
		再根据所输入的参数LightOrDark（目标区域颜色）将其置白或置黑。
		Input:
		-srcRangeImage      输入深度图（8U,16U,32S,32F,64F）
		-srcFilterRangeImage 预处理图像；srcRangeImage和srcFilterRangeImage的大小和类型必须相同
		-ROI                 支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask。
		-LightOrDark		0或1, 0则是二值化后图像的目标区域为255，1则是二值化后图像的目标区域为0
		-delta：            阈值 ,如果 lightOrDark =0， if (mdelta > 0)  预处理 -原图 > delta ，则为 目标区域 ;  if (mdelta < 0)  预处理 -原图 < delta ，则为 目标区域;
		lightOrDark =1 ，则背景与目标区区域互换

		Output:
		-dstImage       深度图结果（8u）
		Return:              正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long DynThreshold(SciRangeImage &srcRangeImage, SciRangeImage &srcFilterRangeImage, SciROI &ROI, SciImage *dstImage, int  lightOrDark, double delta);

	};

}


