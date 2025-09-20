/*************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:	v3.1.1901.0
Date:		2018.11.29
Description:
导出亮度测量的对话框类，实现界面的导出以及纯算子功能函数的导出
History:
v2.2.1605.0
1、拆分成界面类和算法类
2、更改类名
Shan Mao 2016/05/05 v2.2.1605.0   revise this model.
Quan Tang 2018.11.29 v3.1.1901.0 modified this model
*************************************************/

#pragma once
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

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciIntensityMeasurementDlg
	{
	public:
		SciIntensityMeasurementDlg(void);
		~SciIntensityMeasurementDlg(void);
	public:
		/******************************************************************************************************************
		Function：ShowDialog
		Description：显示亮度测量对话框
		Input：
		image     输入待处理图像
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long ShowDialog(SciImage &image);

		/******************************************************************************************************************
		Function：SetParam
		Description：设置对话框参数
		Input：
		ROI                        输入感兴趣区域
		lowerThreshold             输入二值化低阈值，输入8U图像时，取值范围0~255，输入16U图像时，取值范围0~65535
		upperThreshold             输入二值化高阈值，输入8U图像时，取值范围0~255，输入16U图像时，取值范围0~65535
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long SetParam(SciROI &ROI, int lowerThreshold, int upperThreshold);

		/******************************************************************************************************************
		Function：GetParam
		Description：获取对话框参数
		Output：
		ROI                        输出感兴趣区域
		lowerThreshold             输出二值化低阈值
		upperThreshold             输出二值化高阈值
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long GetParam(SciROI *ROI, int *lowerThreshold, int *upperThreshold);

		/******************************************************************************************************************
		Function：Execute
		Description：执行函数
		Input：
		image             输入图像
		Output：
		histogramData     输出图像每个灰度级的个数分布情况存储在变量数组里面
		avgPixelValue     ROI区域内的平均灰度值（ROI为空时，为整幅图像）
		stdPixelValue     ROI区域内的标准方差值（ROI为空时，为整幅图像）
		minPixelValue     ROI区域内的最小灰度值（ROI为空时，为整幅图像）
		maxPixelValue     ROI区域内的最大灰度值（ROI为空时，为整幅图像）
		pixelRatio		  测量区域像素所占百分比
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long Execute(SciImage &image, SciVarArray *histogramData = NULL, double *avgPixelValue = NULL, double *stdPixelValue = NULL, double *minPixelValue = NULL, double *maxPixelValue = NULL, double *piexlRatio = NULL);

	private:
		void *pVar;
	};

	class SCI_DLL_EXPORTS SciIntensityMeasurement
	{
	public:
		SciIntensityMeasurement(void);
		~SciIntensityMeasurement(void);
	public:
		/******************************************************************************************************************
		Function：MeasureIntensity
		Description：亮度测量
		Input：
		srcImage          输入图像
		ROI               输入感兴趣区域
		lowerThreshold    输入二值化低阈值，输入8U图像时，取值范围0~255，输入16U图像时，取值范围0~65535
		upperThreshold    输入二值化高阈值，输入8U图像时，取值范围0~255，输入16U图像时，取值范围0~65535
		Output：
		histogramData     输出图像每个灰度级的个数分布情况存储在变量数组里面
		avgPixelValue     ROI区域内的平均灰度值（ROI为空时，为整幅图像）
		stdPixelValue     ROI区域内的标准方差值（ROI为空时，为整幅图像）
		minPixelValue     ROI区域内的最小灰度值（ROI为空时，为整幅图像）
		maxPixelValue     ROI区域内的最大灰度值（ROI为空时，为整幅图像）
		pixelRatio		  测量区域像素所占百分比
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long MeasureIntensity(SciImage &srcImage, SciROI &ROI, int lowerThreshold, int upperThreshold, SciVarArray *histogramData = NULL,
			double *avgPixelValue = NULL, double *stdPixelValue = NULL, double *minPixelValue = NULL, double *maxPixelValue = NULL, double *piexlRatio = NULL);
	};

}
