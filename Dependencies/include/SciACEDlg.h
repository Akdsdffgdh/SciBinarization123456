#pragma once
#ifndef NULL
#ifdef __cplusplus
#define NULL    0
#else
#define NULL    ((void *)0)
#endif
#endif

#include "SciData.h" 

#ifdef SCI_DLL_EXPORTS
#undef SCI_DLL_EXPORTS
#endif

#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllimport)
#else
#define SCI_DLL_EXPORTS __declspec(dllexport)
#endif

#ifdef __linux__
#undef SCI_DLL_EXPORTS
#define SCI_DLL_EXPORTS __attribute__((visibility("default")))
#endif


enum SciACEMethod
{
	SCI_ACE_POLY,
	SCI_ACE_INTER

};

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciACEDlg
	{
	public:
		SciACEDlg(void);
		~SciACEDlg(void);
	public:
		//显示对话框函数
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示自动色彩增强界面
		Input:
		image    输入要处理的图片。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciImage &image);


		/**********************************************************************************************
		Function: SetParam
		Description: 设置自动色彩增强界面参数
		Input:
		ROI           感兴趣区域。
		enhanceMethod    增强方法，，0表示多项式逼近，1表示插值逼近
		weightedValue    加权值  [0-50]
		coefficient		 逼近系数  3, 5, 7, 9, 11
		slope			 斜率，范围是[1-8],越大增强效果越强
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int enhanceMethod, int weightedValue, int coefficient, float slope);

		/**********************************************************************************************
		Function: GetParam
		Description: 获取自动色彩增强界面参数
		Output:
		ROI           感兴趣区域。
		enhanceMethod    增强方法，0表示多项式逼近，1表示插值逼近
		weightedValue    加权值  [0-50]
		coefficient		 逼近系数  3, 5, 7, 9, 11
		slope			 斜率，范围是[1-8],越大增强效果越强
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *enhanceMethod, int *weightedValue, int *coefficient, float *slope);

		/**********************************************************************************************
		Function: Execute
		Description: 执行函数
		Input:
		image    输入要处理的图片。
		Output:
		dstImage  输出结果图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciImage &srcImage, SciImage *dstImage);

	private:
		void *pVar;

	};

	class SCI_DLL_EXPORTS SciACE
	{
	public:
		SciACE(void);
		~SciACE(void);
	public:
		/**********************************************************************************************
		Function: InterpACE
		Description: 插值函数自动色彩增强
		Input:
		srcImage     输入源图像。
		ROI          感兴趣区域。
		weightedValue    加权值  [0-50]
		coefficient		 逼近系数  3, 5, 7, 9, 11
		slope			 斜率，范围是[1-8],越大增强效果越强
		Output:
		dstImage    输出增强后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long InterpACE(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int weightedValue, int coefficient, float slope);
		/**********************************************************************************************
		Function: PolyACE
		Description: 多项式斜率函数自动色彩增强
		Input:
		srcImage     输入源图像。
		ROI          感兴趣区域。
		weightedValue    加权值  [0-50]
		coefficient      逼近系数  3, 5, 7, 9, 11
		slope			 斜率，范围是[1-8],越大增强效果越强
		Output:
		dstImage    输出增强后的图像。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long PolyACE(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int weightedValue, int coefficient, float slope);

	private:
		void *pVar;
	};
}


