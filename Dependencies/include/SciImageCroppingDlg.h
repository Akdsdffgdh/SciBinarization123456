/*************************************************
Copyright (C), 2016 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:	v2.2.1605.0
Date:		2016.04.21
Description:
裁剪图像中感兴趣区域为一幅新的图像。
History:
v2.2.1605.0
1、添加错误码：假如第一个参数输入错误，例如超出范围则返回错误码 SCI_ERR_INPARA_1
2、添加标题图标。
3、改类名
4.封装成两个类：算法类和界面类

Shan Mao 2016/05/05 v2.2.1605.0   build this model .
*************************************************/

#pragma once
#ifndef NULL
#ifdef __cplusplus
#define NULL    0
#else
#define NULL    ((void *)0)
#endif
#endif
//#include "sciimagecropping_global.h"
#include "SciData.h"

//添加输出要素


namespace SCIMV //定义名空间
{
#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

	class SCI_DLL_EXPORTS SciImageCroppingDlg
	{
	public:
		SciImageCroppingDlg(void);
		~SciImageCroppingDlg(void);

	public:
		//显示裁剪对话框
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示裁剪界面
		Input:
		image    输入要处理的图片
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long ShowDialog(SciImage &image);

		//设置和获取算子参数
		/**********************************************************************************************
		Function: SetParam
		Description: 设置裁剪算子参数
		Input:
		ROI				   裁剪区域
		croptype		   裁剪的模式，取值范围：【0,2】
		                   croptype=0，则结果图像大小是ROI外接矩形大小，结果图像是ROI外接矩形里的图；
						   croptype=1，则结果图像大小是ROI的大小，图像是ROI里的图；
						   croptype=2，则结果图像大小是ROI外接矩形大小，图像是ROI外接矩形里的图，ROI区域内是源图，非ROI区域用grayValue表示；

		grayValue          用于填充的灰度值，croptype=2时，输入灰度值，结果图像中非ROI区域用此灰度值表示。8u范围【0，255】,16u范围【0，65535】
		Return: 成功返回0,其他返回值见错误码
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int croptype, int grayValue);

		/**********************************************************************************************
		Function: GetParam
		Description: 获取裁剪算子参数
		Output:
		ROI                裁剪区域。
		croptype		   裁剪的模式，取值范围：【0,2】
		                   croptype=0，则结果图像大小是ROI外接矩形大小，结果图像是ROI外接矩形里的图；
						   croptype=1，则结果图像大小是ROI的大小，图像是ROI里的图；
						   croptype=2，则结果图像大小是ROI外接矩形大小，图像是ROI外接矩形里的图，ROI区域内是源图，非ROI区域用grayValue表示；

		grayValue          用于填充的灰度值，croptype=2时，输入灰度值，结果图像中非ROI区域用此灰度值表示。8u范围【0，255】,16u范围【0，65535】
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *croptype, int *grayValue);

		/**********************************************************************************************
		Function: Execute
		Description: 执行函数
		Input:
		srcImage           输入待处理二值化图像
		Output:
		dstImage           裁剪区域内的图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciImage &image, SciImage *dstImage);


	private:
		void *pVar;
	};

	class SCI_DLL_EXPORTS SciImageCropping
	{
	public:
		SciImageCropping(void);
		~SciImageCropping(void);
		//图像裁剪函数
		/**********************************************************************************************
		Function: Crop
		Description: 裁剪
		Input:
		srcImage           输入待处理二值化图像
		ROI                裁剪区域。
		croptype		   裁剪的模式，取值范围：【0,2】
		                   croptype=0，则结果图像大小是ROI外接矩形大小，结果图像是ROI外接矩形里的图；
						   croptype=1，则结果图像大小是ROI的大小，图像是ROI里的图；
						   croptype=2，则结果图像大小是ROI外接矩形大小，图像是ROI外接矩形里的图，ROI区域内是源图，非ROI区域用grayValue表示；
		
		grayValue          用于填充的灰度值，croptype=2时，输入灰度值，结果图像中非ROI区域用此灰度值表示。8u范围【0，255】,16u范围【0，65535】
		Output:
		dstImage           裁剪区域内的图像
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long Crop(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int croptype, int grayValue);

	};
}

