#pragma once
#include "Sci3DData.h"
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

	class SCI_DLL_EXPORTS Sci3DBasePlaneCorrection
	{
	public:
		Sci3DBasePlaneCorrection();
		~Sci3DBasePlaneCorrection();



		/**********************************************************************************************************
		Function: BasePlaneCorrection
		Description:        平面拟合校正，以某平面为基准进行高度校平, 结果深度图的数据类型为float
		Input:
		-srcRangeImage      待转换的图像
		-ROI                支持点、全图、正矩形、斜矩形、圆形、圆环形、椭圆形、多边形以及Mask类型ROI。
		-plane              拟合好的校正平面的点数组
		-offset             高度偏移参数
		Output:
		-dstRangeImage      深度图校正后结果
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long BasePlaneCorrection(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage,
			double offset, Sci3DPlane &plane);

		/**********************************************************************************************************
		Function: BasePlaneCorrection
		Description:        平面拟合校正，以某平面为基准进行高度校平, 结果深度图的数据类型为float
		Input:
		-srcRangeImage      待转换的图像
		-ROIArray           ROI数组。
		-plane              拟合好的校正平面的点数组
		-offset             高度偏移参数
		Output:
		-dstRangeImage      深度图校正后结果
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long BasePlaneCorrection(SciRangeImage &srcRangeImage, SciROIArray &ROIArray, SciRangeImage *dstRangeImage,
			double offset, Sci3DPlane &plane);

		////根据前面拟合的多项式曲面直接校平,避免重复拟合计算
		/**********************************************************************************************************
		Function: ImageBasePlaneCorrection
		Description:        多项式曲面拟合校正，以某多项式曲面为基准进行高度校平,结果深度图的数据类型为float
		Input:
		-srcRangeImage      待转换的图像
		-ROI                支持点、全图、正矩形、斜矩形、圆形、圆环形、椭圆形、多边形以及Mask类型ROI。
		-ROIArray           ROI数组。
		-coef               拟合好的校正多项式曲面的系数
		-xCoefficients		多项式X的幂数
		-yCoefficients		多项式y的幂数
		-offset             高度偏移参数
		Output:
		-dstRangeImage      深度图校正后结果
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		/////tbb accelerated
		long BasePlaneCorrection(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage,
			double offset, SciVarArray &coef, SciVarArray &xCoefficients, SciVarArray &yCoefficients);

		long BasePlaneCorrection(SciRangeImage &srcRangeImage, SciROIArray &ROIArray, SciRangeImage *dstRangeImage,
			double offset, SciVarArray &coef, SciVarArray &xCoefficients, SciVarArray &yCoefficients);

	};

}