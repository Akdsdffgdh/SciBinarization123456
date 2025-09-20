#pragma once
#include "SciData.h"

namespace SCIMV
{
#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif


	class SCI_DLL_EXPORTS SciEqualizeHistDlg
	{
	public:
		SciEqualizeHistDlg();
		~SciEqualizeHistDlg();

		/****************************************************************************************************************************
		*Function: 设置界面参数
		*Input:
			ROI               感兴趣区域
			rangeValue        把直方图拉伸至0-rangeValue,大于255(8U), 65535(16U)，就相当于把直方图整体向255(65535)靠近
			minStrengthValue  梯度<=minStrengthValue,则该点的灰度值维持原样，不进行处理
			maxStrengthValue  梯度>=maxStrengthValue,则该点的灰度值维持原样，不进行处理
		*******************************************************************************************************************************/
		long SetParam(SciROI &ROI, int rangeValue, int minStrengthValue, int maxStrengthValue);

		/****************************************************************************************************************************
		*Function: 获取界面参数
		*Output:
			ROI               感兴趣区域
			rangeValue        把直方图拉伸至0-rangeValue,大于255(8U), 65535(16U)，就相当于把直方图整体向255(65535)靠近
			minStrengthValue  梯度<=minStrengthValue,则该点的灰度值维持原样，不进行处理
			maxStrengthValue  梯度>=maxStrengthValue,则该点的灰度值维持原样，不进行处理
		*******************************************************************************************************************************/
		long GetParam(SciROI *ROI, int *rangeValue, int *minStrengthValue, int *maxStrengthValue);
		/********************************************************************************************************************************
		*Function: 显示参数界面
		*Input:
		image     输入图像(8U或者16U)
		********************************************************************************************************************************/
		long ShowDialog(SciImage &image);

		/**********************************************************************************************************************************
		*Function: 执行函数
		*InputPut:
			image             待处理

		*OutPut:
			DSTImage          处理后的结果图像
		*************************************************************************************************************************************/
		long Execute(SciImage &image,SciImage *dstImage);

		/**********************************************************************************************************************************
		*Function: 获取处理前后的灰度直方图
		*OutPut:
			srcHistogram          处理前图像的直方图，srcHistogram的长度是256(8U)，65536(16U)，记录了0-255(65535)的每个灰度阶的像素个数
			dstHistogram		  处理后图像的直方图，srcHistogram的长度是256(8U)，65536(16U)，记录了0-255(65535)的每个灰度阶的像素个数
		*************************************************************************************************************************************/
		long GetHistogram(SciVarArray *srcHistogram,SciVarArray *dstHistogram);

	private:
		void *pVar;
	};

	class SCI_DLL_EXPORTS SciEqualizeHist
	{
	public:
		SciEqualizeHist();
		~SciEqualizeHist();

		/****************************************************************************************************************************
		*Function: 功能函数实现图像增强
		*Input:
		    Image             待处理图像
			ROI               感兴趣区域
			rangeValue        把直方图拉伸至0-rangeValue,大于255(8U), 65535(16U)，就相当于把直方图整体向255(65535)靠近
			minStrengthValue  梯度<=minStrengthValue,则该点的灰度值维持原样，不进行处理
			maxStrengthValue  梯度>=maxStrengthValue,则该点的灰度值维持原样，不进行处理
        *Output
		    dstImage          处理后的结果图像
		*******************************************************************************************************************************/
		long EqualizeHist(SciImage &image, SciImage *dstImage, SciROI &ROI, int rangeValue, int minStrengthValue, int maxStrengthValue);

		/**********************************************************************************************************************************
		*Function: 获取处理前后的灰度直方图
		*OutPut:
		srcHistogram          处理前图像的直方图，srcHistogram的长度是256(8U)，65536(16U)，记录了0-255(65535)的每个灰度阶的像素个数
		dstHistogram		  处理后图像的直方图，srcHistogram的长度是256(8U)，65536(16U)，记录了0-255(65535)的每个灰度阶的像素个数
		*************************************************************************************************************************************/
		long GetHistogram(SciVarArray *srcHistogram, SciVarArray *dstHistogram);

		void *pVar;
	};
}


