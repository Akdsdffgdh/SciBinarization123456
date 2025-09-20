#pragma once

#include <Sci3DData.h>
#include <Sci3DCurveBasedDetectionDlg.h>
#include <iostream>
#include <SciErrorCode.h>

using namespace std;

#ifdef SCI_DLL_EXPORTS
#undef SCI_DLL_EXPORTS
#endif

#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllimport)
#else
#define SCI_DLL_EXPORTS __declspec(dllexport)
#endif

class SCI_DLL_EXPORTS SciBiasedWeldTest
{
public:
	SciBiasedWeldTest(void);
	~SciBiasedWeldTest(void);
public:

	/**********************************************************************************************
	Function: Test Biased Welding
	Description: 偏焊检测

	input：
	SrcRangeImage         输入的深度图。
	ROI                   界面绘制的ROI。(支持正矩形和斜矩形）
	searchLineCount       搜索线数目
	partitionNumber       ROI的分割数目
	threshold             阈值
	pointsNumber          对比点个数
	differenceValue       差异值
	binNumber             直方图的bin数目

	output:
	symmetricValueArray   对称值数组
	roiArray              存放分割后的小roi数组
	isBiasedWelding       判断结果：true为偏焊，false为正常焊接

	Return: 成功返回0,     其他返回参见错误码
	**********************************************************************************************/

	long  BiasedWeldTest(SciRangeImage &srcRangeImage, SciROI &ROI, int searchLineCount, int partitionNumber, double threshold, int pointsNumber, double differenceValue,
		Sci3DDoubleArray * symmetricValueArray, SciROIArray *roiArray = NULL);
	long  BiasedWeldTest(SciRangeImage &srcRangeImage, SciROI &ROI, int searchLineCount, int partitionNumber, double threshold, int pointsNumber, double differenceValue, int binNumber, 
		bool * isBiasedWelding, Sci3DDoubleArray * symmetricValueArray = NULL, SciROIArray *roiArray = NULL);


	/**********************************************************************************************
	Function: Calculated curvature
	Description: 计算曲率

	input：
	SrcRangeImage         输入的深度图。
	ROI                   界面绘制的ROI。(支持正矩形）
	searchLineCount       搜索线数目
	partitionNumber       ROI的分割数目
	threshold             阈值
	pointsNumber          拟合点个数（单侧直线所用个数）
	differenceValue       差异值
	
	output:
	angleArray            曲率数组


	Return: 成功返回0,     其他返回参见错误码
	**********************************************************************************************/
	long  CalCurvature(SciRangeImage &srcRangeImage, SciROI &ROI, int searchLineCount, int partitionNumber, double threshold, int pointsNumber, double differenceValue,
		Sci3DDoubleArray * angleArray);
};
