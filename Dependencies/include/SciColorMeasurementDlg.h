/*************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:	v3.1.1901.0
Date:		2018.11.27
Description:
导出彩色测量的对话框类，实现界面的导出以及纯算子功能函数的导出
History:
Shan Mao 2016/05/09 v2.2.1605.0 build this model .
Ye Yang 2017/12/06 v3.0.1801.0 revised this model.
: repair the bug of irregular ROI.
Quan Tang 2018.11.27 v3.1.1901.0 modified this model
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
	class SCI_DLL_EXPORTS SciColorMeasurementDlg
	{
	public:
		SciColorMeasurementDlg(void);
		~SciColorMeasurementDlg(void);
	public:
		/******************************************************************************************************************
		Function：ShowDialog
		Description：显示颜色测量对话框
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
		colorSpace                 输入彩色二值化颜色空间，0代表RGB，1代表HSL，2代表HSV，3代表HSI
		lowerThreshold1            输入彩色二值化第一通道的低阈值大小，输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		upperThreshold1            输入彩色二值化第一通道的高阈值大小，输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		lowerThreshold2            输入彩色二值化第二通道的低阈值大小，输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		upperThreshold2            输入彩色二值化第二通道的高阈值大小，输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		lowerThreshold3            输入彩色二值化第三通道的低阈值大小，输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		upperThreshold3            输入彩色二值化第三通道的高阈值大小，输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long SetParam(SciROI &ROI, int colorSpace, int lowerThreshold1, int upperThreshold1, int lowerThreshold2, int upperThreshold2, int lowerThreshold3, int upperThreshold3);


		/******************************************************************************************************************
		Function：GetParam
		Description：获取对话框参数
		Output：
		ROI                        获取感兴趣区域
		colorSpace                 获取颜色空间，0代表RGB，1代表HSL，2代表HSV，3代表HSI
		lowerThreshold1            获取第一通道低阈值
		upperThreshold1            获取第一通道高阈值
		lowerThreshold2            获取第二通道低阈值
		upperThreshold2            获取第二通道高阈值
		lowerThreshold3            获取第三通道低阈值
		upperThreshold3            获取第三通道高阈值
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long GetParam(SciROI *ROI, int *colorSpace, int *lowerThreshold1, int *upperThreshold1, int *lowerThreshold2, int *upperThreshold2, int *lowerThreshold3, int *upperThreshold3);


		/******************************************************************************************************************
		Function：Execute
		Description：执行函数
		Input：
		image		  输入待处理图像
		Output：
		histData      输出当前彩色图像三个通道每个灰度级的个数分布情况存储在变量数组里面,长度为3，
					  第一通道存储在histData[0]中，第二通道存储在histData[1]中，第三通道存储在histData[2]中，
					  histData[i]的长度当输入图像位深为8时的长度为256，输入图像位深为16时的长度为65536
		avgValue      输出图像三个通道的灰度平均值存储在变量数组里面
		stdValue      输出图像三个通道的灰度标准差值存储在变量数组里面
		minValue      输出图像三个通道的灰度最小灰度值存储在变量数组里面
		maxValue      输出图像三个通道的灰度最大灰度值存储在变量数组里面
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long Execute(SciImage &image, Sci2DVarArray *histData = NULL, SciVarArray *avgValue = NULL, SciVarArray *stdValue = NULL,
			SciVarArray *minValue = NULL, SciVarArray *maxValue = NULL);

	private:
		void *pVar;

	};

	class SCI_DLL_EXPORTS SciColorMeasurement
	{
	public:
		SciColorMeasurement(void);
		~SciColorMeasurement(void);
	public:
		/******************************************************************************************************************
		Function：MeasureColor
		Description：统计灰度图像每个灰度级的个数分布情况。
		Input：
		srcImage				   输入图像
		ROI                        输入感兴趣区域
		colorSpace                 输入彩色二值化颜色空间，0代表RGB，1代表HSL，2代表HSV，3代表HSI
		lowerThreshold1            输入彩色二值化第一通道的低阈值大小，输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		upperThreshold1            输入彩色二值化第一通道的高阈值大小，输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		lowerThreshold2            输入彩色二值化第二通道的低阈值大小，输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		upperThreshold2            输入彩色二值化第二通道的高阈值大小，输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		lowerThreshold3            输入彩色二值化第三通道的低阈值大小，输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		upperThreshold3            输入彩色二值化第三通道的高阈值大小，输入8U图像时，取值范围[0，255]，输入16U图像时，取值范围[0，65535]
		Output：
		histData				   输出当前彩色图像三个通道每个灰度级的个数分布情况存储在变量数组里面,长度为3，
								   第一通道存储在histData[0]中，第二通道存储在histData[1]中，第三通道存储在histData[2]中，
								   histData[i]的长度当输入图像位深为8时的长度为256，输入图像位深为16时的长度为65536
		avgValue				   输出图像三个通道的灰度平均值存储在变量数组里面
		stdValue				   输出图像三个通道的灰度标准差值存储在变量数组里面
		minValue				   输出图像三个通道的灰度最小灰度值存储在变量数组里面
		maxValue				   输出图像三个通道的灰度最大灰度值存储在变量数组里面
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long MeasureColor(SciImage &srcImage, SciROI &ROI, int colorSpace, int lowerThreshold1, int upperThreshold1, int lowerThreshold2,
			int upperThreshold2, int lowerThreshold3, int upperThreshold3, Sci2DVarArray *histData = NULL, SciVarArray *avgValue = NULL, SciVarArray *stdValue = NULL,
			SciVarArray *minValue = NULL, SciVarArray *maxValue = NULL);

	private:
		void *pVar;
	};
}
