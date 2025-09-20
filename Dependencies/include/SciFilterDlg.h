/*************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:	v3.1.1901.0
Date:		2018.12.10
Description:
导出滤波对类，实现界面的导出以及纯算子功能函数的导出
History:
Li Zhou 2014/02/28 0.0.0 build this moudle
Li Zhou 2013/03/02 0.0.0 add ROI parameter in each function
Li Zhou 2013/03/08 0.0.0 add sobel、Laplace、canny、roberts、prewitt to SciFilterDlg
Li Zhou 2013/05/27 0.0.0 add enumeration SciFilterMethod to SciFilterDlg
Li Zhou 2013/06/04 0.0.0 alter SciData andSciImageWnd
Li Zhou 2013/06/04 1.0.0 finish first version

v2.2.1605.0
1、拆分成算法类和界面类。
2、通过Edit+Spin控件调节滤波核大小。
3、添加标题图标。

Shan Mao 2016/05/04 v2.2.1605.0   revise this model.
*************************************************/

#pragma once
#ifndef NULL
#ifdef __cplusplus
#define NULL    0
#else
#define NULL    ((void *)0)
#endif
#endif
//#include "sciedgedefectdetection_global.h"
#include "SciData.h"

enum SciFilterMethod
{
	SCI_FILTER_GAUSSIAN,
	SCI_FILTER_MEDIAN,
	SCI_FILTER_MEAN,
	SCI_FILTER_SOBELX,
	SCI_FILTER_SOBELY,
	SCI_FILTER_LAPLACE,
	SCI_FILTER_CANNY,
	SCI_FILTER_ROBERTS,
	SCI_FILTER_PREWITT,
	SCI_FILTER_CUSTOM
};


namespace SCIMV //定义名空间
{
#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

	enum SciSobelType{
		SUM_SQRT = 1, //sqrt(x*x+y*y)/4
		SUM_ABS = 2,  //(|x|+|y|)/4
		THIN_MAX_ABS = 3,//(thin(|x|) + thin(|y|))/4
		THIN_SUM_ABS = 4,//max(thin(|x|),thin(|y|)/4
		SOBEL_X_ABS = 5,//|x|/4 
		SOBEL_Y_ABS = 6,//|y|/4 输出结果图类型与原图一致
		SOBEL_X = 7,// x/4, 输出结果图为16SC1
		SOBEL_Y = 8 // y/4,输出结果图为16SC1
	};

	class SCI_DLL_EXPORTS SciFilterDlg
	{
	public:
		SciFilterDlg();
		~SciFilterDlg();
	public:
		//显示参数设置对话框
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示滤波界面
		Input:
		image    输入要处理的图片。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciImage &image);

		//设置和获取算子参数
		/**********************************************************************************************
		Function: SetParam
		Description: 设置滤波界面参数
		Input:
		ROI                ROI的范围。
		filterMethod       滤波的方法，0表示高斯滤波，1表示中值滤波，2表示均值滤波，3表示sobelx边缘检测，
		4表示sobely 边缘检测，5表示laplace边缘检测, 6表示canny边缘检测，
		7表示Roberts边缘检测,8表示Prewitt边缘检测，9表示自定义滤波。
		kernelSizeX         滤波核的大小，该参数为奇数，如1,3,5,7,9......范围[1,999]
		kernelSizeY         滤波核的大小，该参数为奇数，如1,3,5,7,9......范围[1,999]
		customKernelData   自定义滤波器的滤波核和数据，变量数组长度只允许0，3*3，5*5，7*7
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int filterMethod, int kernelSizeX, int kernelSizeY, SciMatrix &customKernelData);

		/**********************************************************************************************
		Function: GetParam
		Description: 设置滤波界面参数
		Output:
		ROI                ROI的范围。
		filterMethod        滤波的方法，0表示高斯滤波，1表示中值滤波，2表示均值滤波，3表示sobelx边缘检测，
		4表示sobely 边缘检测，5表示laplace边缘检测, 6表示canny边缘检测，
		7表示Roberts边缘检测,8表示Prewitt边缘检测，9表示自定义滤波。
		kernelSizeX         滤波核的大小，该参数为奇数，如1,3,5,7,9......范围[1,999]
		kernelSizeY         滤波核的大小，该参数为奇数，如1,3,5,7,9......范围[1,999]
		customKernelData   自定义滤波器的滤波核和数据，变量数组长度只允许0，3*3，5*5，7*7
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *filterMethod, int *KernelSizeX, int *KernelSizeY, SciMatrix *customKernelData);

		/**********************************************************************************************
		Function: Excute
		Description: 执行函数
		Input:
		srcImage    输入图像。
		Output:
		dstImage    输出图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciImage &srcImage, SciImage *dstImage);

	private:
		void *pVar;

	};

	class SCI_DLL_EXPORTS SciFilter
	{
	public:
		SciFilter();
		~SciFilter();

		//图像处理函数
		/**********************************************************************************************
		Function:  MatrixFilter
		Description:    矩阵滤波
		Input:
		srcMatrix       输入矩阵。
		ROI             输入ROI区域。
		filterMethod    滤波的方法，0表示高斯滤波，1表示中值滤波，2表示均值滤波
		kernelSizeX         滤波核的大小，该参数为奇数，如1,3,5,7,9......范围[1,999]
		kernelSizeY         滤波核的大小，该参数为奇数，如1,3,5,7,9......范围[1,999]
		Output:
		dstMatrix        输出矩阵。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long MatrixFilter(SciMatrix &srcMatrix, SciROI &ROI, int filterMethod, int kernelSizeX, int kernelSizeY, SciMatrix *dstMatrix);
		/**********************************************************************************************
		Function: Gaussian
		Description: 高斯滤波
		Input:
		srcImage    输入图像。
		ROI         输入ROI区域。
		kernelSizeX         滤波核的大小，该参数为奇数，如1,3,5,7,9......范围[1,999]
		kernelSizeY         滤波核的大小，该参数为奇数，如1,3,5,7,9......范围[1,999]
		Output:
		dstImage    输出图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Gaussian(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int kernelSizeX, int kernelSizeY);

		/**********************************************************************************************
		Function: Median
		Description: 中值滤波
		Input:
		srcImage    输入图像。
		ROI         输入ROI区域。
		kernelSizeX         滤波核的大小，该参数为奇数，如1,3,5,7,9......范围[1,999]
		kernelSizeY         滤波核的大小，该参数为奇数，如1,3,5,7,9......范围[1,999]
		Output:
		dstImage   输出图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Median(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int kernelSizeX, int kernelSizeY);

		/**********************************************************************************************
		Function: Mean
		Description: 均值滤波
		Input:
		srcImage    输入图像。
		ROI         输入ROI区域。
		kernelSizeX         滤波核的大小，该参数为奇数，如1,3,5,7,9......范围[1,999]
		kernelSizeY         滤波核的大小，该参数为奇数，如1,3,5,7,9......范围[1,999]
		Output:
		dstImage 输出图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Mean(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int kernelSizeX, int kernelSizeY);


		/**********************************************************************************************
		Function: SobelX
		Description: sobel的X方向边缘检测
		Input:
		srcImage    输入图像。
		ROI         输入ROI区域。
		kernelSize         滤波核的大小，该参数为奇数，如1,3,5,7范围[1,7]
		Output:
		dstImage    输出图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long SobelX(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int kernelSize);

		/**********************************************************************************************
		Function: SobelY
		Description: sobel的Y方向边缘检测
		Input:
		srcImage    输入图像。
		ROI         输入ROI区域。
		kernelSize         滤波核的大小，该参数为奇数，如1,3,5,7范围[1,7]
		Output:
		dstImage   输出图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long SobelY(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int kernelSize);

		/******************************************************************************
		Function: SobelAmplitude
		Description: 计算图像的soble幅度
		Input:
		srcImage	输入图像，只支持灰度图
		roi			输入ROI区域
		sobelType   计算幅度的类型，见枚举类型SciSobelType
		kernelSize	滤波核大小，范围[3~13]，奇数。

		Output:
		dstImage	结果图
		Return: 成功返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long SobelAmplitude(SciImage &srcImage, SciROI &roi, SciImage *dstImage, int sobelType, int kernelSize);

		/**********************************************************************************************
		Function: Laplace
		Description: Laplace边缘检测
		Input:
		srcImage    输入图像。
		ROI         输入ROI区域。
		Output:
		dstImage    输出图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Laplace(SciImage &srcImage, SciROI &ROI, SciImage *dstImage);

		/**********************************************************************************************
		Function: Canny
		Description: Canny边缘检测
		Input:
		srcImage    输入图像。
		ROI         输入ROI区域。
		Output:
		dstImage    输出图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Canny(SciImage &srcImage, SciROI &ROI, SciImage *dstImage);

		/**********************************************************************************************
		Function: Roberts
		Description: Roberts边缘检测
		Input:
		srcImage    输入图像。
		ROI         输入ROI区域。
		Output:
		dstImage    输出图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Roberts(SciImage &srcImage, SciROI &ROI, SciImage *dstImage);

		/**********************************************************************************************
		Function: Prewitt
		Description: Prewitt边缘检测
		Input:
		srcImage    输入图像。
		ROI         输入ROI区域。
		Output:
		dstImage   输出图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Prewitt(SciImage &srcImage, SciROI &ROI, SciImage *dstImage);
		//自定义滤波器
		/**********************************************************************************************
		Function: CustomFilter
		Description: 自定义滤波器
		Input:
		srcImage             输入图像。
		ROI                  输入ROI区域。
		customKernelData     输入自定义滤波数据存储在变量数组里面。变量数组，行、列为奇数,且大于0
		Output:
		dstImage             输出图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long CustomFilter(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, SciMatrix &customKernelData);

	};

}
