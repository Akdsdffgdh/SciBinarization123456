//#pragma once
//
//#include "scihoughcircles_global.h"
//
//class SCIHOUGHCIRCLES_EXPORT SciHoughCircles
//{
//public:
//	SciHoughCircles();
//};
#ifndef __SCIHOUGHCIRCLESDLG_H__
#define __SCIHOUGHCIRCLESDLG_H__
#pragma once

/**********************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞赛视软件有限公司
Version:        v2.2.1605.0
Date:           2016.04.25
Description:    导出霍夫圆函数接口
History:
v2.2.1605.0
Ling  Cao       2016/05/18  v2.2.1605.0   build this model.
***********************************************************************/
#include "SciData.h"

namespace SCIMV
{

#ifdef  DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

	class SCI_DLL_EXPORTS SciHoughCirclesDlg
	{
	public:
		SciHoughCirclesDlg(void);
		~SciHoughCirclesDlg(void);

	public:
		/*******************************************************************************
		Function: ShowDialog
		Description: 显示霍夫找圆参数设置界面
		Input：
		image   输入要处理的图片
		Return: 成功返回SCI_OK，其他返回值见错误码。
		********************************************************************************/
		long ShowDialog(SciImage &image);

		/*******************************************************************************
		Function: SetParam
		Description: 设置霍夫圆参数界面
		Input：
		ROI            设置待搜索区域,支持无定义ROI、正矩形、旋转矩形、mask类型
		minDist        两圆之间的最小距离   [1,1000]  默认值50
		edgeThreshold  霍夫变换的边缘阈值   [1,255]   默认值80
		accumThreshold 霍夫变换的累加器阈值 [1,1000]  默认值65
		minRadius     最小半径       [1,1000]   默认值40
		maxRadius     最大半径       [1,1000]   默认值80
		maxNum        最大匹配个数   [1,1000]   默认值10
		Return: 成功返回SCI_OK，其他返回值见错误码。
		********************************************************************************/
		long SetParam(SciROI &ROI, int minDist, int edgeThreshold, int accumThreshold, int minRadius, int maxRadius, int maxNum);

		/*******************************************************************************
		Function:     GetParam
		Description:  获取霍夫圆界面参数
		Output:
		ROI            设置待搜索区域,支持无定义ROI、正矩形、旋转矩形、mask类型
		minDist        两圆之间的最小距离   [1,1000]  默认值50
		edgeThreshold  霍夫变换的边缘阈值   [1,255]   默认值80
		accumThreshold 霍夫变换的累加器阈值 [1,1000]  默认值65
		minRadius      最小半径            [1,1000]  默认值40
		maxRadius      最大半径            [1,1000]  默认值80
		maxNum         最大匹配个数        [1,1000]  默认值10
		Return: 成功返回SCI_OK，其他返回值见错误码。
		*********************************************************************************/
		long GetParam(SciROI *ROI, int *minDist, int *edgeThreshold, int *accumThreshold, int *minRadius, int *maxRadius, int *maxNum);

		/*******************************************************************************
		Function:     Execute
		Description:  执行函数获得最终结果
		Input:
		srcImage  待检测的图像,只支持单通道
		Output:
		centerPoint 检测出的圆心的坐标
		outRadius   检测出的圆的半径
		Return: 成功返回SCI_OK，其他返回值见错误码。
		*********************************************************************************/
		long Execute(SciImage &srcImage, SciPointArray *centerPoint, SciVarArray * outRadius);

	private:
		void *pVar;
	};

	class SCI_DLL_EXPORTS SciHoughCircles
	{
	public:
		SciHoughCircles(void);
		~SciHoughCircles(void);
		/************************************************************************************
		Function:  FindHoughCircles
		Description: 检测出符合要求的圆
		Input:
		Image         输入待检测图片,只支持单通道
		ROI            支持无定义ROI、正矩形、旋转矩形、mask类型
		minDist        两圆之间的最小距离   [1,1000]  默认值50
		edgeThreshold  霍夫变换的边缘阈值   [1~255]   默认值20
		accumThreshold 霍夫变换的累加器阈值 [1,1000]  默认值20
		minRadius      最小半径       [1,1000]  默认值1
		maxRadius      最大半径       [1,1000]  默认值10
		maxNum         最大匹配个数   [1,1000]  默认值5

		Output:
		centerPoint  检测出的圆的圆心坐标
		outRadius    检测出的圆的半径
		*************************************************************************************/
		long FindHoughCircles(const SciImage &Image, const SciROI &ROI, int minDist, int edgeThreshold, int accumThreshold, int minRadius, int maxRadius, int maxNum,
			SciPointArray *centerPoint, SciVarArray * outRadius);

	private:
		void *pVar;
	};

}
#endif

