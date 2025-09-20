#pragma once

#include "SciData.h"
#include "Sci3DData.h"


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
	class SCI_DLL_EXPORTS SciCalInflectionPointsAndPeakValues
	{
	public:
		SciCalInflectionPointsAndPeakValues();
		~SciCalInflectionPointsAndPeakValues();


		/**********************************************************************************************************
		Function: GetSearchLineforContour
		Description:       根据轮廓生成ROI
		Input:
		-contourArray				输入轮廓数组
		-width						输入线宽
		-step						采样步数
		Output:
		-ROIArray					输出ROI数组
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long GetSearchLineforContour(SciContourArray &contourArray, int width, SciROIArray *ROIArray);
		/**********************************************************************************************************
		Function: CalInflectionPointsAndPeakValues
		Description:       获取线roi上胶宽和胶高
		Input:
		-srcRangeImage				输入深度图
		-contourArray				输入轮廓数组
		-ROIs						线ROI数组
		-width						输入线宽
		-iterations					迭代次数；最少为1
		-residualThreshold			残差阈值；最少为0
		-grooveDepth				凹槽深度
		Output:
		-glueWidth					胶宽数组
		-glueHeight					胶高数组
		-glueWidthStartPoints		胶宽起始点坐标数组
		-glueWidthStartPoints		胶宽结尾点坐标数组
		-glueHeightPoints			胶高点坐标数组
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long CalInflectionPointsAndPeakValues(SciRangeImage &srcRangeImage, SciROIArray &ROIArray, int iterations, double residualThreshold, double grooveDepth, Sci3DDoubleArray *glueWidth, Sci3DDoubleArray *glueHeight, SciPointArray *glueWidthStartPoints = NULL, SciPointArray *glueWidthEndPoints = NULL, SciPointArray *glueHeightPoints = NULL);
		long CalInflectionPointsAndPeakValues(SciRangeImage &srcRangeImage, SciContourArray &contourArray, int width, int iterations, double residualThreshold, double grooveDepth, Sci3DDoubleArray *glueWidth, Sci3DDoubleArray *glueHeight, SciPointArray *glueWidthStartPoints = NULL, SciPointArray *glueWidthEndPoints = NULL, SciPointArray *glueHeightPoints = NULL);

	private:
		void *pVar;

	};
}
