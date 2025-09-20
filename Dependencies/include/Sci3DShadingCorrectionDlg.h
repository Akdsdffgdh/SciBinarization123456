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
	class SCI_DLL_EXPORTS Sci3DShadingCorrectionDlg
	{
	public:
		Sci3DShadingCorrectionDlg();
		~Sci3DShadingCorrectionDlg();
	public:

		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示界面
		Input:
		-SciRangeImage     输入深度图（8U,16U,32S,32F,64F）
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long ShowDialog(SciRangeImage &srcImage);
		/**********************************************************************************************
		Function: SetParam
		Description: 设置算子参数
		Input:
		ROI ：             输入感兴趣区域，支持正矩形、旋转矩形、圆形、椭圆形、圆环形、多边形、Mask 和无定义八种类型ROI，无定义类型ROI处理整幅图像
		lightOrDark ：     明暗抽取，范围[0,2]，默认值：0   0: 抽取明  1：抽取暗  2：明暗
		gain：			   增益（倍)，[1,6528]，默认值：1 
		extractSize：      阴影补正时生效，抽取大小[3,400)，默认值：3
		correctionMethod： 补正方法，默认值：0     0 中间值补正    1 平均值补正    2   阴影补正
		filterValue：      排除干扰，[0,65280],默认值：0
		direction：		   阴影补正时生效 阴影补正方向，[0,2]，默认值：0：0:XY方向  1: X方向 2:Y方向
		Return:            成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int lightOrDark, double gain, int extractSize, int correctionMethod, double filterValue, int direction);

		/**********************************************************************************************
		Function: GetParam
		Description: 设置算子参数
		Input:
		ROI ：             输入感兴趣区域，支持正矩形、旋转矩形、圆形、椭圆形、圆环形、多边形、Mask 和无定义八种类型ROI，无定义类型ROI处理整幅图像
		lightOrDark ：     明暗抽取，范围[0,2]，默认值：0   0: 抽取明  1：抽取暗  2：明暗
		gain：			   增益（倍），[1,6528]，默认值：1 
		extractSize：      阴影补正时生效，抽取大小[3,400) ，默认值：3
		correctionMethod： 补正方法，默认值：0    0 中间值补正    1 平均值补正    2   阴影补正
		filterValue：      排除干扰， [0,65280]，默认值：0
		direction：		   阴影补正时生效 阴影补正方向，[0,2]，默认值：0：0:XY方向  1: X方向 2:Y方向
		Return:            成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *lightOrDark, double *gain, int *extractSize, int *correctionMethod, double *filterValue, int *direction);

		/**********************************************************************************************
		Function: Execute
		Description: 执行函数
		Input:
		srcRangeImage      输入深度图（8U,16U,32S,32F,64F）
		Output:
		dstRangeImage	   输出深度图（8U,16U,32S,32F,64F），输入与输出类型相同
		Return:            成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciRangeImage &srcRangeImage, SciRangeImage *dstRangeImage);


	private:
		void *pVar;//存中间变量
	};


	//算法类
	class SCI_DLL_EXPORTS Sci3DShadingCorrection
	{
	public:
		Sci3DShadingCorrection(void);
		~Sci3DShadingCorrection(void);

		/**********************************************************************************************************
		Function: ShadingCorrection
		Description:        实时浓淡补正：突出明暗部分，弱化背景。
		Input:
		-srcRangeImage      输入深度图（8U,16U,32S,32F,64F）
		ROI ：              输入感兴趣区域，支持正矩形、旋转矩形、圆形、椭圆形、圆环形、多边形、Mask 和无定义八种类型ROI，无定义类型ROI处理整幅图像
		lightOrDark ：      明暗抽取，范围[0,2]，默认值：0   0: 抽取明  1：抽取暗  2：明暗
		gain：			    增益（倍），[1,6528]，默认值：1 
		extractSize：       阴影补正时生效，抽取大小 [3,400) ，默认值：3
		correctionMethod：  补正方法，默认值：0     0 中间值补正    1 平均值补正    2   阴影补正
		filterValue：       排除干扰， [0,65280]，默认值：0
		direction：			阴影补正时生效 阴影补正方向，[0,2]，默认值：0：0:XY方向  1: X方向 2:Y方向
		Output:
		-dstRangeImage      输出深度图（8U,16U,32S,32F,64F），输入与输出类型相同
		Return:             正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long ShadingCorrection(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int  lightOrDark, double gain, int extractSize,
			int correctionMethod, double filterValue, int direction);

	};

}
