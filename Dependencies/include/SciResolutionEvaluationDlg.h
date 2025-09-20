/*******************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:		v0.0.0.1
Date:			2021.10.30
Description:
The module is mainly used to obtain the SFR value of the corresponding frequency of the region.

History:
1.	yingli Gao	    2021/10/30		0.0.1			build this module.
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
	class SCI_DLL_EXPORTS  SciResolutionEvaluationDlg
	{
	public:
		SciResolutionEvaluationDlg();
		~SciResolutionEvaluationDlg();
	public:
		//显示对话框函数
		/**********************************************************************************************
		Function:       ShowDialog
		Description:    显示对话框界面，若没有事先调用SetParam()函数设置参数，则采用默认参数值。
		Input:          源图像(image)
		Return:         成功返回0，其他返回参见错误码
		**********************************************************************************************/
		long ShowDialog(SciImage &image);

		/**********************************************************************************************
		Function:       SetParam
		Description:    设置传输参数
		Input:
		ROI             感兴趣区域（黑白斜边ROI），支持正矩形、斜矩形。
		pixelSize	    像元尺寸。范围:(0,0.01]。
		frequency       频率，范围:[0,1]。
		gamma           伽马值，范围:[0,10]。
		
		Return:         成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long SetParam(SciROI &ROI, double pixelSize, double frequency, double gamma);

		/**********************************************************************************************
		Function:       GetParam
		Description:    获取参数
		Output:
		ROI             感兴趣区域（黑白斜边ROI），支持正矩形、斜距形。
		pixelSize		像元尺寸。范围:(0,0.01]。
		frequency       频率，范围:[0,1]。
		gamma           伽马值,范围:[0,10]。

		Return:         成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciROI *ROI, double *pixelSize, double *frequency, double *gamma);

		/**********************************************************************************************
		Function:         Execute
		Description：     执行算法函数
		Input：
		image             输入待处理图像
		Output：
		Score             频率对应的SFR结果

		Return:           成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciImage &image, double *Score);
		/**********************************************************************************************
		Function:         EvaluateResolution
		Description：     输出与频率对应的镜头分辨率评分值(此接口需在执行完Execute接口后，再执行EvaluateResolution接口，才能获取所需的评分值)
		Input：
		frequency         频率，范围:[0,1]。
		Output：
		Score             频率对应的镜头分辨率评分值

		Return:           成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long EvaluateResolution(double frequency, double *Score);
	private:
		void *pVar;
	};

	class  SCI_DLL_EXPORTS SciResolutionEvaluation
	{
	public:
		SciResolutionEvaluation();
		~SciResolutionEvaluation();

		/**********************************************************************************************
		Function:                  EvaluateResolution
		Description:               输入ROI黑白斜边，输出镜头分辨率评分值
		Input：
		srcImage                   检测图像
		ROI                        感兴趣区域（黑白斜边ROI）,支持正矩形、斜矩形。
		pixelSize		           像元尺寸。范围:(0,0.01]。
		frequency                  频率，范围:[0,1]。
		gamma                      伽马值,范围:[0,10]。

		Output：                   镜头分辨率评分
		Score                      与频率frequency对应的镜头分辨率评分值
	
		Return:                    成功返回0，失败见错误码
		**********************************************************************************************/
		long EvaluateResolution(SciImage &srcImage, SciROI &ROI, double pixelSize, double frequency, double gamma, double *Score);
		/**********************************************************************************************
		Function:                  EvaluateResolution
		Description：              输出与频率对应的镜头分辨率评分值(此接口需在执行完EvaluateResolution接口后，再执行EvaluateResolution接口，才能获取所需的评分值)
		Input：
		frequency                  频率，范围:[0,1]。
		Output：
		Score                      频率对应的镜头分辨率评分值

		Return:                    成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long EvaluateResolution(double frequency, double *Score);
	private:
		void *pVar;
	};

}