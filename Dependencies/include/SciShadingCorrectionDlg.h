#pragma once

#include "SciData.h"
#include "Sci3DData.h"

namespace SCIMV //定义名空间
{
#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif


	//界面类
	class SCI_DLL_EXPORTS SciShadingCorrectionDlg
	{
	public:
		SciShadingCorrectionDlg();
		~SciShadingCorrectionDlg();
	public:

		/**********************************************************************************************
		Function: ShowDialog
		Description:		显示界面
		Input:
		-SciRangeImage		输入图像(8U,16U)
		Return:				成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long ShowDialog(SciImage &srcImage);
		/**********************************************************************************************
		Function: SetParam
		Description: 设置算子参数
		Input:
		ROI					支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、无定义、Mask。
		lightOrDark			明暗抽取	，0：抽取明 1：抽取暗 2：明暗						默认值：0
		gain;				增益(倍)，范围：[1,6528]									默认值：1
		extractSize         阴影补正时生效，抽取大小(2,400)							默认值：3
		correctionMethod    补正方法，0：中间值补正 1：平均值补正 2：阴影补正			默认值：0
		filterValue         排除干扰，范围：[0,65280]									默认值：0
		direction			阴影补正时生效，阴影补正方向，0:XY方向  1: X方向 2:Y方向	默认值：0
		Return:             成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int lightOrDark, double gain, int extractSize, int correctionMethod, double filterValue, int direction);

		/**********************************************************************************************
		Function: GetParam
		Description: 设置算子参数
		Input:
		ROI					支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、无定义、Mask。
		lightOrDark			明暗抽取，0：抽取明 1：抽取暗 2：明暗						默认值：0
		gain;				增益(倍)，范围：[1,6528]									默认值：1
		extractSize			阴影补正时生效，抽取大小(2,400)							默认值：3
		correctionMethod	补正方法，0：中间值补正 1：平均值补正 2：阴影补正			默认值：0
		filterValue			排除干扰，范围：[0,65280]									默认值：0
		direction			阴影补正时生效，阴影补正方向，0:XY方向 1: X方向 2:Y方向	默认值：0
		Return:				成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *lightOrDark, double *gain, int *extractSize, int *correctionMethod, double *filterValue, int *direction);

		/**********************************************************************************************
		Function: Execute
		Description: 执行函数
		Input:
		srcImage			输入图像(8U,16U)
		Output:
		dstImage			输出图像(8U,16U)，输入与输出类型相同
		Return:				成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciImage &srcImage, SciImage *dstImage);


	private:
		void *pVar;//存中间变量
	};


	//算法类
	class SCI_DLL_EXPORTS SciShadingCorrection
	{
	public:
		SciShadingCorrection(void);
		~SciShadingCorrection(void);

		/**********************************************************************************************************
		Function: ShadingCorrection
		Description:        实时浓淡补正：突出明暗部分，弱化背景。
		Input:
		srcImage			输入图像(8U,16U)
		-ROI				支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、无定义、Mask。
		-lightOrDark ;		明暗抽取，0：抽取明 1：抽取暗 2：明暗							默认值：0
		-gain;				增益(倍)，范围：[1,6528]										默认值：1
		-extractSize		阴影补正时生效，抽取大小(2,400)								默认值：3
		-correctionMethod	补正方法，0：中间值补正 1：平均值补正 2：阴影补正				默认值：0
		-filterValue		排除干扰，范围：[0,65280]										默认值：0
		-direction			阴影补正时生效，阴影补正方向，0：XY方向 1：X方向 2：Y方向		默认值：0
		Return:             正确返回0，其他返回参见错误码
		Output:
		dstImage			输出图像(8U,16U)
		
		**********************************************************************************************************/
		long ShadingCorrection(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int  lightOrDark, double gain, int extractSize,
			int correctionMethod, double filterValue, int direction);

	};

}
