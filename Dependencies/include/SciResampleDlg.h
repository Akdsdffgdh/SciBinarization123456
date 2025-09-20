#pragma once
#include "SciData.h"

#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

// #define SCI_ERR_OPER_RESAMPLE_TYPE		1204026			//Wrong value of control ResampleType in the Function of Mirror.

enum SciResampleType
{
	SCI_RESAMPLE_LINEAR = 0,
	SCI_RESAMPLE_NEAREST,
	SCI_RESAMPLE_AREA, 
	SCI_RESAMPLE_CUBIC,
	SCI_RESAMPLE_LANCZOS4,
	SCI_RESAMPLE_WEIGHT
};

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciResampleDlg
	{
	public:
		SciResampleDlg(void);
		~SciResampleDlg(void);
	public:
		/****************************************************************************************************
		Function:ShowDialog
		Description:设置重采样图像的界面
		Input:
		image	源图
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long ShowDialog(SciImage &image);

		/****************************************************************************************************
		Function:SetParam
		Description:设置界面参数
		Input:
		width	采样宽度
		height  采样高度
		resampleType 采样模式    0 代表SCI_RESAMPLE_LINEAR，1 代表SCI_RESAMPLE_NEAREST，2 代表SCI_RESAMPLE_AREA,
		3 代表SCI_RESAMPLE_CUBIC,4 代表SCI_RESAMPLE_LANCZOS4,5 代表SCI_RESAMPLE_WEIGHT
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long SetParam(int width, int height, int resampleType);

		/****************************************************************************************************
		Function:GetParam
		Description:获取界面参数。
		Output:
		width	采样宽度
		height	采样高度
		resampleType 采样模式    0 代表SCI_RESAMPLE_LINEAR，1 代表SCI_RESAMPLE_NEAREST，2 代表SCI_RESAMPLE_AREA,
		3 代表SCI_RESAMPLE_CUBIC,4 代表SCI_RESAMPLE_LANCZOS4，5 代表SCI_RESAMPLE_WEIGHT
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long GetParam(int *width, int *height, int *resampleType);

		/****************************************************************************************************
		Function:Execute
		Description:执行函数。
		Input:
		srcImage	源图像
		Output:
		dstImage	采样图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long Execute(SciImage &srcImage, SciImage *dstImage);

	private:
		void *pVar;

	};

	class SCI_DLL_EXPORTS SciResample
	{
	public:
		SciResample(void);
		~SciResample(void);
	public:

		/****************************************************************************************************
		Function:Resample
		Description:任意尺寸的图像重采样。
		Input:
		srcImage	源图像
		width		采样宽度，默认为源图像宽度
		height		采样高度，默认为源图像高度
		resampleType 采样模式    0 代表SCI_RESAMPLE_LINEAR，1 代表SCI_RESAMPLE_NEAREST，2 代表SCI_RESAMPLE_AREA,
		3 代表SCI_RESAMPLE_CUBIC,4 代表SCI_RESAMPLE_LANCZOS4，5 代表SCI_RESAMPLE_WEIGHT
		Output:
		dstImage	采样图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long Resample(SciImage &srcImage, SciImage *dstImage, int width, int height, int resampleType);
	};
}

