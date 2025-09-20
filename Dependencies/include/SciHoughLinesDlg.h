//#pragma once
//
//#include "scihoughlines_global.h"
//
//class SCIHOUGHLINES_EXPORT SciHoughLines
//{
//public:
//	SciHoughLines();
//};
#ifndef __SCIHOUGHLINESDLG_H_
#define __SCIHOUGHLINESDLG_H_
#pragma once

/**********************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞赛视软件有限公司
Version:        v2.2.1605.0
Date:           2016.05.19
Description:    导出霍夫直线函数接口
History:
v2.2.1605.0

Ling  Cao       2016/05/19  v2.2.1605.0   build this model.
***********************************************************************/


#include "SciData.h"

namespace SCIMV
{
#ifdef  DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

	class SCI_DLL_EXPORTS SciHoughLinesDlg
	{
	public:
		SciHoughLinesDlg(void);
		~SciHoughLinesDlg(void);

	public:
		/*******************************************************************************
		Function: ShowDialog
		Description: 显示霍夫找圆界面
		Input：
		image   输入要处理的图片
		Return: 成功返回SCI_OK，其他返回值见错误码。
		********************************************************************************/
		long ShowDialog(SciImage &image);

		/*******************************************************************************
		Function: SetParam
		Description: 设置霍夫直线参数界面
		Input：
		ROI            设置待搜索区域,支持无定义ROI、正矩形、旋转矩形、mask类型
		cannyLow       canny运算的低阈值[0,255]
		cannyHigh      canny运算的高阈值[0,255]
		accumThreshold 霍夫变换的累加器阈值 [1,1000]
		minAngle	   直线的旋转角度的最小值，逆时针为正，顺时针为负[-90,90]
		maxAngle	   直线的旋转角度的最大值 [-90,90]
		AngleGap       任意两条直线最小角度绝对值差 [0,90]  默认值：5
		DistGap        任意两条直线最小距离 [0,1000] 默认值：10
		maxNum         检测出直线数目的最小值 [1,1000]
		AngleCheck     检测是在角度范围内还是角度范围外的直线[0,1]
	 Return: 成功返回SCI_OK，其他返回值见错误码。
	********************************************************************************/
		long SetParam(SciROI &ROI, int cannyLow, int cannyHigh, int accumThreshold, int minAngle, int maxAngle, int AngleGap, int DistGap, int maxNum, bool AngleCheck);
		/*******************************************************************************
		Function: GetParam
		Description: 获取霍夫直线参数界面
		Output：
		ROI            设置待搜索区域,支持无定义ROI、正矩形、旋转矩形、mask类型
		cannyLow       canny运算的低阈值[0,255]
		cannyHigh      canny运算的高阈值[0,255]
		accumThreshold 霍夫变换的累加器阈值 [1,1000]
		minAngle	   直线的旋转角度的最小值，逆时针为正，顺时针为负[-90,90]
		maxAngle	   直线的旋转角度的最大值 [-90,90]
		AngleGap       任意两条直线最小角度绝对值差 [0,90]  默认值：5
		DistGap        任意两条直线最小距离 [0,1000] 默认值：10
		maxNum         检测出直线数目的最小值 [1,1000]
	    AngleCheck     检测是在角度范围内还是角度范围外的直线[0,1]
	 Return: 成功返回SCI_OK，其他返回值见错误码。
	********************************************************************************/
		long GetParam(SciROI *ROI, int *cannyLow, int *cannyHigh, int *accumThreshold, int *minAngle, int *maxAngle, int *AngleGap, int *DistGap, int *maxNum, bool *AngleCheck);


		/*******************************************************************************
		Function:     Execute
		Description:  执行函数获得最终结果
		Iutput:       srcImage  待检测的图片
		Output:
		terminalPoint  检测出的直线的端点
		angle          检测出的直线角度
		lineLenth      检测出的直线的长度
		Return: 成功返回SCI_OK，其他返回值见错误码。
		*********************************************************************************/
		long Execute(SciImage &srcImage, SciPointArray *terminalPoint, SciVarArray *angle, SciVarArray *lineLenth);

		
	private:
		void *pVar;
	};


	class SCI_DLL_EXPORTS SciHoughLines
	{
	public:
		SciHoughLines(void);
		~SciHoughLines(void);
		/*******************************************************************
		Function: FindHoughLines
		Description:利用霍夫变换检测出符合要求的直线
		Input：
		Image          待检测的图片
		ROI            支持无定义ROI、正矩形、旋转矩形、mask类型
		cannyLow       canny运算的低阈值[0,255]
		cannyHigh      canny运算的高阈值[0,255]
		accumThreshold 霍夫变换的累加器阈值 [1,1000] 默认值：65
		minAngle	   直线的旋转角度的最小值，逆时针为正，顺时针为负[-90,90] 默认值[-30,30]
		maxAngle	   直线的旋转角度的最大值 [-90,90]
		AngleGap       任意两条直线最小角度绝对值差 [0,90]  默认值：5
		DistGap        任意两条直线最小距离 [0,1000] 默认值：10
		maxNum         检测出直线数目的最小值 [1,1000] 默认值：1
		AngleCheck     检测是在角度范围内还是角度范围外的直线[0,1]
		Output:
		terminalPoint  检测出的直线的端点
		angle          检测出的直线的角度
		lineLenth      检测出的直线的长度
		********************************************************************/
		long FindHoughLines(const SciImage &Image, const SciROI &ROI, int cannyLow, int cannyHigh, int accumThreshold, int minAngle, int maxAngle, int AngleGap,
			int DistGap, int maxNum, bool AngleCheck, SciPointArray *terminalPoint, SciVarArray *angle, SciVarArray *lineLenth);
		/*******************************************************************
		Function: GetPoints
		Description:根据FindHoughLines得到的结果，输入其中某条直线的两个端点，得到图像上这条直线点
		            执行此函数需要执行FindHoughLines函数
		Input：
		terminalPoint          直线两端点
		Output:
		outpoints   得到图像上实际的点
		********************************************************************/

		long GetPoints(SciPointArray &terminalPoint,  SciPointArray *outpoints);
	private:
		void *pVar;
	};

}

#endif