#pragma once
/*************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:	v2.2.1609.0
Date:		2016.09.23
Description:
可修改图像的亮度、对比度、伽玛值。
History:
v2.2.1605.0
1、添加错误码：假如第一个参数输入错误，例如超出范围则返回错误码 SCI_ERR_INPARA_1
2、添加标题图标。
3、拆分成界面类和算法类。

Shan Mao 2016/04/19 v2.2.1605.0   build this model .
*************************************************/


#include "SciData.h"

enum SciContrastMethod
{
	SCI_CONTRAST_ADJUST,
	SCI_CONTRAST_EMPHASIZE,
};

namespace SCIMV
{
#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

	class SCI_DLL_EXPORTS SciBrightnessDlg
	{
	public:
		SciBrightnessDlg(void);
		~SciBrightnessDlg(void);
	public:
		//显示对话框函数
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示亮度调节界面
		Input:
		image    输入要处理的图片。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciImage &image);


		/**********************************************************************************************
		Function: SetParam
		Description: 设置亮度调节界面参数
		Input:
		ROI           感兴趣区域。
		brightness    亮度值大小，8U范围是[-1-255]，16U范围是[-1-65535]，最小值是0，-1代表Execute函数不执行该函数。
		ContrastType  对比度调节方法。"0"表示对比度调节，"1"表示对比度增强
		contrast    输入调节的对比度值，模式0：8U范围是[-1-100],16U范围是[-1-25700]，最小值是0，-1代表Execute函数不执行该函数
									  模式1：8U范围是[0-20],16U范围是[0.0-5140.0]，最小值是0.0代表Execute函数不执行该函数
		KernelSizeX       对比度增强输入参数，邻域块X方向的大小，该参数为奇数，如3,5,7,9......最小为3
		KernelSizeY       对比度增强输入参数，邻域块Y方向的大小，该参数为奇数，如3,5,7,9......最小为3
		gamma         伽玛的大小，范围是[0-10]，最小值是0.1，0代表Execute函数不执行该函数。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int brightness, int ContrastType, float contrast, int KernelSizeX, int KernelSizeY, float gamma);

		/**********************************************************************************************
		Function: GetParam
		Description: 获取亮度调节界面参数
		Output:
		ROI           感兴趣区域。
		brightness    亮度值大小，8U范围是[-1-255]，16U范围是[-1-65535]，最小值是0，-1代表Execute函数不执行该函数。
		ContrastType  对比度调节方法。"0"表示对比度调节，"1"表示对比度增强
		contrast    输入调节的对比度值，模式0：8U范围是[-1-100],16U范围是[-1-25700]，最小值是0，-1代表Execute函数不执行该函数
									  模式1：8U范围是[0-20],16U范围是[0.0-5140.0]，最小值是0.0代表Execute函数不执行该函数
		KernelSizeX       对比度增强输入参数，邻域块X方向的大小，该参数为奇数，如3,5,7,9......最小为3
		KernelSizeY       对比度增强输入参数，邻域块Y方向的大小，该参数为奇数，如3,5,7,9......最小为3
		gamma         伽玛的大小，范围是[0-10]，最小值是0.1，0代表Execute函数不执行该函数。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *brightness, int *ContrastType, float *contrast, int *KernelSizeX, int *KernelSizeY, float *gamma);

		/**********************************************************************************************
		Function: Execute
		Description: 执行函数
		Input:
		image    输入要处理的图片。
		Output:
		dstImage  输出结果图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciImage &image, SciImage *dstImage);

	private:
		void *pVar;

	};

	class SCI_DLL_EXPORTS SciBrightness
	{
	public:
		SciBrightness(void);
		~SciBrightness(void);
	public:
		/**********************************************************************************************
		Function: AdjustBrightness
		Description: 源图像亮度调节
		Input:
		srcImage    输入源图像。
		ROI         感兴趣区域。
		brightness  输入调节的亮度值，范围:8U是[0-255], 16U是[0-65535]。
		Output:
		dstImage    输出亮度调节后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long AdjustBrightness(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int brightness);

		/**********************************************************************************************
		Function: AdjustContrast
		Description: 源图像对比度调节
		Input:
		srcImage    输入源图像。
		ROI         感兴趣区域。
		ContrastType  对比度调节方法。"0"表示对比度调节，"1"表示对比度增强
		contrast    输入调节的对比度值，模式0：8U范围是[0-100]，16U范围是[0-25700]，模式1：8U范围是[0-20]，16U范围是[0.0-5140.0]。
		KernelSizeX       对比度增强输入参数，邻域块X方向的大小，该参数为奇数，如3,5,7,9......最小为3
		KernelSizeY       对比度增强输入参数，邻域块Y方向的大小，该参数为奇数，如3,5,7,9......最小为3
		Output:
		dstImage    输出对比度调节后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long AdjustContrast(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int ContrastType, float contrast, int KernelSizeX = 7, int KernelSizeY = 7);

		/**********************************************************************************************
		Function: AdjustGamma
		Description: 源图像对比度调节
		Input:
		srcImage    输入源图像。
		ROI         感兴趣区域。
		gamma       输入调节的伽玛值，范围是[0.1-10]。
		Output:
		dstImage    输出对比度调节后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long AdjustGamma(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, float gamma);

	private:
		void *pVar;
	};
}
