/*******************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:		v0.0.0.1
Date:			2022.1.25
Description:    
				This module is used to automatically extract the edges around the drawing region. 
				此模块用于自动提取绘制区域附近的边界
History:
1.Yingli Gao	2022/01/25		0.0.1			build this module.
********************************************************************************/
#pragma once
#include"SciData.h"

namespace SCIMV
{
// #define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif
	class SCI_DLL_EXPORTS  SciAutoEdgeExtractionDlg
	{
	public:
		SciAutoEdgeExtractionDlg();
		~SciAutoEdgeExtractionDlg();
	public:
		//显示对话框函数
		/**********************************************************************************************
		Function:       ShowDialog
		Description:    显示对话框界面，若没有事先调用SetParam()函数设置参数，则采用默认参数值。
		Input:          
		image           源图像，仅支持单通道图像;

		Return:         成功返回0，其他返回参见错误码。
		**********************************************************************************************/
		long ShowDialog(SciImage &image);

		/**********************************************************************************************
		Function:       SetParam
		Description:    设置传输参数。
		Input:
		ROI             获取基准点的区域,支持正矩形、斜距形、圆 、椭圆 、多边形类型;
	    tolerance	    容忍度,范围:[0,255],(ROI的亮度均值为ave,容忍度为x，则阈值范围是[ave-x,ave+x]);
		morphSize       形态学尺寸,范围:[1,99];

		Return:         成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int tolerance, int morphSize);

		/**********************************************************************************************
		Function:       GetParam
		Description:    获取参数。
		Output:
		ROI             获取基准点的区域,支持正矩形、斜距形、圆 、椭圆 、多边形类型;
		tolerance	    容忍度,范围:[0,255],(ROI的亮度均值为ave,容忍度为x，则阈值范围是[ave-x,ave+x]);
		morphSize       形态学尺寸,范围:[1,99];

		Return:         成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *tolerance, int *morphSize);

		/**********************************************************************************************
		Function:         Execute
		Description：     执行算法函数。
		Input：
		image             源图像，仅支持单通道图像;
		Output：
		edgeArray         提取到的边界的边界点;

		Return:           成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciImage &image, SciContourArray *edgeArray);
		
	private:
		void *pVar;
	};

	class  SCI_DLL_EXPORTS SciAutoEdgeExtraction
	{
	public:
		SciAutoEdgeExtraction();
		~SciAutoEdgeExtraction();
		/**********************************************************************************************
		Function:       AutoEdgeExtraction
		Description:    检测源图像中选定区域ROI附近的边界点。
		Input:
		srcImage        源图像，仅支持单通道图像;
		ROI             获取基准点的区域,支持正矩形、斜距形、圆 、椭圆 、多边形类型;
	    tolerance	    容忍度,范围:[0,255],(ROI的亮度均值为ave,容忍度为x，则阈值范围是[ave-x,ave+x]);
		morphSize       形态学尺寸,范围:[1,99];
		Output：
		edgeArray       提取到的边界的边界点;

		Return:         成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long AutoEdgeExtraction(SciImage &srcImage, SciROI &ROI, int tolerance, int morphSize, SciContourArray *edgeArray);

	private:
		void *pVar;
	};
}