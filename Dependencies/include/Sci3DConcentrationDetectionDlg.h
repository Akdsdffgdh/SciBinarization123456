#pragma once

#include "SciData.h"
#include "Sci3DData.h"



#define SCI_ERR_CONCENTRATION_INVALIDVALUE_HANDLING 30404001 //InvalidValue Handling fail  
#define SCI_ERR_CONCENTRATION_BORDER_FILL_HANDLING 30404002 // BORDER  FILL fail
#define SCI_ERR_CONCENTRATION_FILTING_FILL_FAIL 30404003 // IMAGE FILTING fail
#define SCI_ERR_CONCENTRATION_DETECT_BOX_FAIL 30404004 //DETECT BOX fail ROIToPixelArray
#define SCI_ERR_CONCENTRATION_ROITOPIXEL_ARRAY_FAIL 30404005 // ROIToPixelArray FAIL
#define SCI_ERR_CONCENTRATION_DETECT_UNBOX_FAIL 30404006 //DETECT UNBOX fail ROIToPixelArray


namespace SCIMV //定义名空间
{
#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif


	//界面类
	class SCI_DLL_EXPORTS Sci3DConcentrationDetectionDlg
	{
	public:
		Sci3DConcentrationDetectionDlg();
		~Sci3DConcentrationDetectionDlg();
	public:
		//显示
		/**********************************************************************************************
		Function: ShowDialog
		Description: 
		Input:
		image    输入要处理的图片
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long ShowDialog(SciRangeImage &image);
		//设置和获取算子参数
		/**********************************************************************************************
		Function: SetParam
		Description: 设置算子参数
		Input:
		-ROI					支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask。其中圆环形的计算方式不同于其他类型，圆环是X方向是沿着半径方向，Y方向是验证圆环半径方向，
								且NeighborhoodY、NeighborhoodX同时为0时不做处理。
		-Threshold			    阈值 [0,无穷]，默认值0
		-FilterKernel			滤波核 [3,1000或图片宽的一半]的奇数，默认值3
		-filteringMethod		滤波方法：[0,1]值为0：均值滤波   1 高斯滤波,默认值0
		-NeighborhoodY          Y方向邻域，[0,FilterKernel] ,默认值0
		-NeighborhoodX          X方向邻域，[0,FilterKernel] ,默认值0
		Return: 成功返回0,其他返回值见错误码
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int FilterKernel, double Threshold, int filteringMethod, int NeighborhoodY, int NeighborhoodX);
		/**********************************************************************************************
		Function: GetParam
		Description: 获取算子参数
		Output:
		-ROI					支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask。其中圆环形的计算方式不同于其他类型，圆环是X方向是沿着半径方向，Y方向是验证圆环半径方向，
								且NeighborhoodY、NeighborhoodX同时为0时不做处理。
		-Threshold			    阈值 [0,无穷]，默认值0
		-FilterKernel			滤波核 [3,1000或图片宽的一半]的奇数，默认值3
		-filteringMethod		滤波方法：[0,1]值为0：均值滤波   1 高斯滤波,默认值0
		-NeighborhoodY          Y方向邻域，[0,FilterKernel] ,默认值0
		-NeighborhoodX          X方向邻域，[0,FilterKernel] ,默认值0
		Output:
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *FilterKernel, double *Threshold, int *filteringMethod, int *NeighborhoodY, int *NeighborhoodX);
		/**********************************************************************************************
		Function: Execute
		Description: 执行函数
		Input:
		image				输入深度图(8U,16U,32S,36F,64F)
		Output:
		dstImage			图像(8U)
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciRangeImage &image, SciImage *dstImage);

	private:
		void *pVar;//存中间变量
	};


	//算法类
	class SCI_DLL_EXPORTS Sci3DConcentrationDetection
	{
	public:
		Sci3DConcentrationDetection(void);
		~Sci3DConcentrationDetection(void);

		/**********************************************************************************************************
		Function: ConcentrationDetection
		Description:        浓度缺陷检测
		Input:
		-srcRangeImage      输入深度图(8U,16U,32S,36F,64F)
		-ROI				支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、Mask。其中圆环形的计算方式不同于其他类型，圆环是X方向是沿着半径方向，Y方向是验证圆环半径方向，
							且NeighborhoodY、NeighborhoodX同时为0时不做处理。
		-Threshold			阈值 [0,无穷]，默认值0
		-FilterKernel		滤波核 [3,1000或图片宽的一半]的奇数，默认值3
		-filteringMethod	滤波方法：[0,1]值为0：均值滤波   1 高斯滤波,默认值0
		-NeighborhoodY      Y方向邻域，[0,FilterKernel] ,默认值0
		-NeighborhoodX      X方向邻域，[0,FilterKernel] ,默认值0
		Output:
		-dstImage			结果(8U)
		Return:             正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long ConcentrationDetection(SciRangeImage &srcRangeImage, SciROI &ROI, SciImage *dstImage, double Threshold = 0.0, int FilterKernel = 3,
			int filteringMethod = 0, int NeighborhoodY = 0, int NeighborhoodX = 0);
	};

}


