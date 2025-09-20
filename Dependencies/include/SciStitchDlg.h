/*******************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:		v2.2.1605.0
Date:			2016.05.13
Description:
This DLL is mainly used for stitching images.
There is a dialog interface-ShowDialog in it.

History:
1.	Xiaopeng Chen	2015/05/08		0.1.0			build this module.
2.	Xiangru Zhou	2016/05/13		v2.2.1605.0		change the interface
********************************************************************************/

#pragma once
#include "SciData.h"

enum SciStitchDirection
{
	SCI_STITCH_DIRECTION_HORIZONTAL = 0,
	SCI_STITCH_DIRECTION_VERTICAL
};
enum SciStitchDetectorMethod
{
	SCI_STITCH_DETECTOR_STABLE = 0,
	SCI_STITCH_DETECTOR_FAST
};
enum SciStitchDescriptorMethod
{
	SCI_STITCH_DESCRIPTOR_STABLE = 0,
	SCI_STITCH_DESCRIPTOR_FAST
};
enum SciStitchMatcherMethod
{
	SCI_STITCH_MATCHER_STABLE = 0,
};

namespace SCIMV //定义名空间
{

#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

	class SCI_DLL_EXPORTS SciStitchDlg
	{

	public:
		SciStitchDlg(void);
		~SciStitchDlg(void);
	private:
		void *pVar;
	public:
		/*************************************************************
		Function:      ShowDialog
		Description:   显示对话框界面。
		Input:image    源图像
		Return:        成功返回0，其他返回参见错误码。
		***************************************************************/
		long ShowDialog(SciImage &image);
		/**********************************************************************************************
		Function:    SetParam
		Description: 设置对话框界面参数。
		Input:
		imagePath				拼接图像路径
		calibratePath           二维码棋盘格标定图像路径
		stitchDirection		    拼接方向；0,1
		detectorMethod			提取方法；0,1
		descriptorMethod		描述方法；0,1
		matcherMethod			匹配方法；0
		sampleStep		        采样间隔；1，2，4
		scaleRange             尺度范围；	可设置值：0， 1， 2， 3 
		detectorThreshold      提取器阈值；[1,255]
		matcherThreshold       匹配器阈值；[1,100]
		overlap				   图像的重叠比率[1,100]
		offset					是否设定匹配结果为常量，false为变量，ture为常量
		gridImageSize           棋盘格的角点间距，[0,1000]
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetParam(SciVarArray &imagePath, SciVarArray &calibratePath, int stitchDirection, int detectorMethod, int descriptorMethod,
			int matcherMethod, int sampleStep, int scaleRange, int detectorThreshold,
			int matcherThreshold, int overlap, bool offset, int gridImageSize);
		/**********************************************************************************************
		Function:    GetParam
		Description: 获取对话框界面参数。
		Output:
		imagePath				拼接图像路径
		calibratePath           二维码棋盘格标定图像路径
		stitchDirection		    拼接方向；0,1
		detectorMethod			提取方法；0,1
		descriptorMethod		描述方法；0,1
		matcherMethod			匹配方法；0
		sampleStep		        采样间隔；1，2，4
		scaleRange             尺度范围；	可设置值：0， 1， 2， 3
		detectorThreshold      提取器阈值；[1,255]
		matcherThreshold       匹配器阈值；[1,100]
		overlap				   图像的重叠比率[1,100]
		offset					是否设定匹配结果为常量，false为变量，ture为常量
		gridImageSize           棋盘格的角点间距，[0,1000],即棋盘格中黑白格子的宽度，尽量设置比较接近的值。
		Return:      成功返回0，其他返回参见错误码。
		****************************************************************************************/
		long GetParam(SciVarArray *imagePath, SciVarArray *calibratePath, int *stitchDirection, int *detectorMethod, int *descriptorMethod, int *matcherMethod, int *sampleStep, int *scaleRange,
			int *detectorThreshold, int *matcherThreshold, int *overlap, bool *offset,int *gridImageSize);

		/**********************************************************************************************
		Function:    Execute
		Description: 执行函数
		Input:
		srcImages     输入的需要拼接的图像组
		Output:
		dstImage      拼接好的图像

		Return:      成功返回0，其他返回参见错误码。
		****************************************************************************************/
		long Execute(SciImageArray &srcImages, SciImage *dstImage);

	};

	/**************************************************************************************/

	class SCI_DLL_EXPORTS SciStitch
	{
	public:
		SciStitch(void);
		~SciStitch(void);
	public:
		/**********************************************************************************************
		Function:    CalProjectionMatrix
		Description: 计算仿射矩阵
		Input:
		srcImages              输入的需要拼接的图像组
		stitchDirection		拼接方向；0,1
		detectorMethod			提取方法；0,1
		descriptorMethod		描述方法；0,1
		matcherMethod			匹配方法；0
		sampleStep		        采样间隔；1，2，4
		scaleRange             尺度范围；	可设置值：0， 1， 2， 3
		detectorThreshold      提取器阈值；[1,255]
		matcherThreshold       匹配器阈值；[1,100]
		overlap                重叠区域
		Output:
		mappingRelations       图像间的对应关系
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long CalProjectionMatrix(SciImageArray &srcImages,
			int stitchDirection,
			int detectorMethod,
			int descriptorMethod,
			int matcherMethod,
			int sampleStep,
			int scaleRange,
			int detectorThreshold,
			int matcherThreshold,
			int overlap,
			SciMatrix *mappingRelations);
		/**********************************************************************************************
		Function:    CalProjectionMatrix
		Description: 计算仿射矩阵
		Input:
		calibrationImages      输入的二维码棋盘格标定图像；
		gridgridImageSize	   棋盘格的角点间距（像素距离），[0,1000],即棋盘格中黑白格子的宽度，尽量设置比较接近的值。
		Output:
		mappingRelations       图像间的对应关系
		Return:      		   成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long CalProjectionMatrix(SciImageArray &calibrationImages, int gridImageSize, SciMatrix *mappingRelations);
		/**********************************************************************************************
		Function:    Stitch
		Description: 拼接函数
		Input:
		srcImages             输入的需要拼接的图像组
		mappingRelations      图像间的对应关系
		Output:
		dstImage               拼接好的图像
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Stitch(SciImageArray &srcImages,
			SciImage *dstImage,
			SciMatrix &mappingRelations);
	private:
		void *pVar;
	};

}//SCIMV
