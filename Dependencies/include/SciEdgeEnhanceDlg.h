
/*************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:	v3.1.1910.3 
Date:		2020/09/08
Description:
增强图像边缘；

cheng shang 2020/09/08 v3.1.1910.3   build this model .
*************************************************/


#pragma once
#include"SciData.h"


enum SciEdgeEnhanceType
{
	SCI_IMAGE_EdgeBrightness,
	SCI_IMAGE_EdgeContrast
};
namespace SCIMV
{
	// #define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif
	class SCI_DLL_EXPORTS  SciEdgeEnhanceDlg
	{
	public:
		SciEdgeEnhanceDlg();
		~SciEdgeEnhanceDlg();
	public:
		//显示对话框函数
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示边缘增强界面
		Input:
		image    输入要处理的图片。
		Return:  成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciImage &image);

		/**********************************************************************************************
		Function: SetParam
		Description: 设置边缘增强界面参数
		Input:
		ROI         感兴趣区域。
		sizex       滤波核宽度，范围是 [1-999] 且不为2的倍数，默认3
		sizey       滤波核高度，范围是 [1-999] 且不为2的倍数，默认3
		offset      偏移量，当图像为8U时，范围是 [-255-255]，图像为16U时，范围是 [-65535-65535]，默认5
		factor      边缘增强因子，范围是 [0-100]，默认10
		type        边缘增强类型，0是边缘亮度增强，1是边缘对比度增强图，范围是 [0-1]，默认0
		brightness  亮度值大小，当图像为8U时，范围是 [0-255] ，图像为16U时，范围是 [0-65535]，默认值是0。
		Return:     成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int sizex,int sizey,int offset,int factor,int type,int brightness);

		/**********************************************************************************************
		Function: GetParam
		Description: 获取边缘增强界面参数
		Input:
		ROI           感兴趣区域。
		sizex         滤波核宽度
		sizey         滤波核高度
		offset        偏移量
		factor        边缘增强因子
		type          边缘增强类型
		brightness    亮度值大小
		Return:       成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *sizex, int *sizey, int *offset, int *factor1,int *type,int *brightness);


		/**********************************************************************************************
		Function: Execute
		Description: 执行函数
		Input:
		image    输入要处理的图片。
		Output:
		dstImage  输出结果图像
		Return:   成功返回0，其他返回值见错误码。

		支持16U，可设置TBB核数，无内存复用
		**********************************************************************************************/
		long Execute(SciImage &image, SciImage *dstImage);

	private:
		void *pVar;
	};

	class  SCI_DLL_EXPORTS SciEdgeEnhance
	{
	public:
		SciEdgeEnhance();
		~SciEdgeEnhance();

		/**********************************************************************************************
		Function: SciEdgeEnhance
		Description: 源图像边缘对比度以及亮度调节
		Input:
		srcImage    输入源边缘。
		ROI         感兴趣区域。
		sizex       滤波核宽度，范围是 [1-999] 且不为2的倍数，默认3
		sizey       滤波核高度，范围是 [1-999] 且不为2的倍数，默认3
		offset      偏移量，当边缘为8U时，范围是 [-255-255]，边缘为16U时，范围是 [-65535-65535]，默认5
		factor      边缘增强因子1，范围是 [0-100]，默认10
		type        边缘增强类型，0是边缘亮度增强图，1是边缘对比度增强图，范围是 [0-1]，默认0
		brightness  亮度值大小，当边缘为8U时，范围是 [0-255] ，边缘为16U时，范围是 [0-65535]，默认值是0。
		Output:
		dstImage    输出边缘增强后的结果图。
		Return: 成功返回0，其他返回值见错误码。

		支持16U，可设置TBB核数，无内存复用
		**********************************************************************************************/

		long EdgeEnhance(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int sizex, int sizey, int offset, int factor, int type, int brightness);
	public:

	private:
		void *pVar;
	};

}