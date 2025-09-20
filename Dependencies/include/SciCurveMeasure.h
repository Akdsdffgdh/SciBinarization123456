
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
	class SCI_DLL_EXPORTS SciCurveMeasure
	{
	public:
		SciCurveMeasure();
		~SciCurveMeasure();

		/**********************************************************************************************************
		Function: ExtractData
		Description:       获取深度图截面轮廓点数组信息
		Input:
		-srcRangeImage			输入深度图
		-ROI                   只支持 SCI_ROI_LINE
		Output:
		-dstContourXY                输出轮廓点数组 x,y坐标
		-dstContourIndex                输出轮廓点序号数组
		-dstContourZ				输出轮廓点数组 高度值信息
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ExtractData(SciRangeImage &srcRangeImage, SciROI &ROI, SciPointArray *dstContourXY, Sci3DIntArray *dstContourIndex = NULL, Sci3DDoubleArray *dstContourZ = NULL);
		/**********************************************************************************************************
		Function: ExtractData
		Description:       获取深度图截面轮廓点数组信息
		Input:
		-srcImage			输入灰度图
		-ROI                   只支持 SCI_ROI_LINE
		Output:
		-dstContourXY                输出轮廓点数组 x,y坐标
		-dstContourIndex                输出轮廓点序号数组
		-dstContourGray				输出轮廓点数组 灰度值信息
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ExtractData(SciImage &srcImage, SciROI &ROI, SciPointArray *dstContourXY, Sci3DIntArray *dstContourIndex = NULL, Sci3DDoubleArray *dstContourGray = NULL);

		/**********************************************************************************************************
		Function: FitPolyCurve
		Description:	    拟合轮廓曲线  f(x) = A[0]*x^N +  A[1]*x^(N-1) + ... (N = coef.Length()-1)
		Input:
		-points				轮廓点数组
		-order				拟合阶数
		Output:
		-coefficient        拟合系数

		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long FitPolyCurve(SciPointArray &points, int order, SciVarArray *coefficient);

		/**********************************************************************************************************
		Function: FitLine
		Description:	    拟合轮廓直线
		Input:
		-points				轮廓点数组
		Output:
		-dstLine			拟合直线

		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long FitLine(SciPointArray &points, SciLine *dstLine);


		/**********************************************************************************************************
		Function: ContourCorrection
		Description:	    轮廓校平(曲线校平)
		Input:
		-srcPoints			轮廓点数组
		-coef               拟合系数
		Output:
		-dstPoints          校平后轮廓点数组

		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ContourCorrection(SciPointArray &srcPoints, SciVarArray &coef, SciPointArray *dstPoints);
		/**********************************************************************************************************
		Function: ContourCorrection
		Description:	    轮廓校平(直线校平)
		Input:
		-srcPoints			轮廓点数组
		-baseLine           拟合直线
		Output:
		-dstPoints          校平后轮廓点数组

		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ContourCorrection(SciPointArray &srcPoints, SciLine &baseLine, SciPointArray *dstPoints);

		/**********************************************************************************************************
		Function: ContourCorrection
		Description:	    轮廓校平(投影校正)
		Input:
		-srcPointsXY		轮廓点数组XY坐标
		-srcPointsXY		轮廓点数组序号+Z坐标
		-plane				拟合平面

		Output:
		-dstPoints          校平后轮廓点数组
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ContourCorrection(SciPointArray &srcPointsXY, SciPointArray &srcPointsIndexZ, Sci3DPlane &plane, SciPointArray *dstPoints);

		/**********************************************************************************************************
		Function: ContourLeveling
		Description:	    轮廓校平(姿态校正)
		Input:
		-srcPointsXY		轮廓点数组XY坐标
		-srcPoints			轮廓点数组序号+Z坐标
		-plane				拟合平面
		Output:
		-dstPointsXY        校平后轮廓点数组XY坐标
		-dstPoints          校平后轮廓点数组序号+Z坐标
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ContourPoseCorrection(SciPointArray &srcPointsXY, SciPointArray &srcPoints, Sci3DPlane &plane, SciPointArray *dstPointsXY, SciPointArray *dstPoints);


		/**********************************************************************************************************
		Function: ContourThreshold
		Description:	    轮廓二值化清理过滤区间外的点
		Input:
		-srcPoints			轮廓点数组
		-inRegion			1:保留在阈值区间内的数据,区间外去除，0:保留阈值区间外的数据,区间内的去除
		-highThreshold      高阈值
		-lowThreshold		低阈值
		Output:
		-dstPoints          校平后轮廓点数组
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ContourThreshold(SciPointArray &srcPoints, int inRegion, double highThreshold, double lowThreshold, SciPointArray *dstPoints);


		/**********************************************************************************************************
		Function: CleanContourSpikes
		Description:	    轮廓清理去除尖锐凸起
		Input:
		-srcPoints			轮廓点数组
		-Threshold			阈值
		Output:
		-dstPoints          清理后轮廓点数组
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long CleanContourSpikes(SciPointArray &srcPoints, double threshold, SciPointArray *dstPoints);



		/**********************************************************************************************************
		Function: ContourSmoothing
		Description:	    轮廓平滑
		Input:
		-srcPoints			轮廓点数组
		-kernel             平滑窗口大小(method ==0 邻域均值时才使用）
		-order				拟合阶数 (method ==1 多项式拟合时才使用）
		-method             平滑方法 (0 邻域均值  1 多项式曲线拟合 2 样条曲线拟合 )
		Output:
		-dstPoints          平滑后轮廓点数组

		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ContourSmoothing(SciPointArray &srcPoints, int kernel, int order, int method, SciPointArray *dstPoints);

		/**********************************************************************************************************
		Function: ContourInterpolation
		Description:	    轮廓插值
		Input:
		-srcPoints			轮廓点数组
		-kernel             邻域窗口大小(method ==0 邻域均值时才使用）
		-order				拟合阶数(method ==1 多项式拟合时才使用）
		-method             插值方法 (0 邻域均值  1 多项式曲线拟合 2 样条曲线拟合 )
		Output:
		-dstPoints          插值后轮廓点数组

		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ContourInterpolation(SciPointArray &srcPoints, int kernel, int order, int method, SciPointArray *dstPoints);

		/**********************************************************************************************************
		Function: ContourZeroCrossings
		Description:	    轮廓线与XY平面的交点。
		Input:
		-srcPoints			轮廓点数组

		Output:
		-dstCrossPoints     交点数组

		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ContourZeroCrossings(SciPointArray &srcPoints, SciPointArray *dstCrossPoints);

		/**********************************************************************************************************
		Function: ContourGradient
		Description:	    轮廓梯度。
		Input:
		-srcPoints			轮廓点数组
		-kernel             邻域窗口大小
		Output:
		-gradient			轮廓梯度

		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ContourGradient(SciPointArray &srcPoints, int kernel, Sci3DDoubleArray *gradient);

		/**********************************************************************************************************
		Function: ContourNormal
		Description:	    轮廓法向。
		Input:
		-srcPoints			轮廓点数组
		-kernel             邻域窗口大小
		Output:
		-slope              切向斜率
		-normal				轮廓法向

		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ContourNormal(SciPointArray &srcPoints, int kernel, Sci3DDoubleArray *slope,SciPointArray *normal);

		/**********************************************************************************************************
		Function: ContourCurvature
		Description:	    轮廓曲率。
		Input:
		-srcPoints			轮廓点数组
		-kernel             邻域窗口大小
		Output:
		-curvature			轮廓曲率

		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ContourCurvature(SciPointArray &srcPoints, int kernel, Sci3DDoubleArray *curvature);


		/**********************************************************************************************************
		Function: ContourSymmetry
		Description:	    轮廓对称性。
		Input:
		-srcPoints			轮廓点数组
		-threshold			高度差阈值
		-kernel             邻域窗口大小
		Output:
		-symmetry			轮廓对称性

		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long ContourSymmetry(SciPointArray &srcPoints, double threshold, int kernel, double *symmetry);
		

		/**********************************************************************************************************
		Function: CalPeakValues
		Description:       获取轮廓点数组峰值点
		Input:
		-srcContourZ				输入轮廓点数组 高度信息

		Output:
		-dstPeakIndex           输出峰值对应的轮廓点序号数组下标

		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long CalPeakValues(Sci3DDoubleArray &srcContourZ, Sci3DIntArray *dstPeakIndex);

		/**********************************************************************************************************
		Function: CalValleyValues
		Description:       获取轮廓点数组谷值点
		Input:
		-srcContourZ				输入轮廓点数组 高度信息
		Output:
		-dstValleyIndex           输出谷值对应的轮廓点序号数组下标

		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long CalValleyValues(Sci3DDoubleArray &srcContourZ, Sci3DIntArray *dstValleyIndex);

		/**********************************************************************************************************
		Function: CalMean
		Description:       获取轮廓点数组均值
		Input:
		-srcContourZ      输入轮廓点数组

		Output:
		-mean                输出轮廓点数组均值
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long CalMean(Sci3DDoubleArray &srcContourZ, float *mean);

		/**********************************************************************************************************
		Function: CalInflectionPoints
		Description:       获取轮廓点数组拐点
		Input:
		-srcContourIndex            输入轮廓点序号数组
		-srcContourZ				输入轮廓点数组 高度信息
		-SlopeThreshold				斜率阈值
		-method						检测方法：0 峰（斜率递减） 1 谷（斜率递增） 2 峰&谷
		-direction					检测方向：0 从左向右 1 从右向左
		Output:

		-dstInflectionIndex           输出拐点对应的轮廓点序号数组下标

		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long CalInflectionPoints(Sci3DIntArray &srcContourIndex, Sci3DDoubleArray &srcContourZ, float SlopeThreshold, int method, int direction, Sci3DIntArray *dstInflectionIndex);

		/**********************************************************************************************************
		Function: CalBoundaryPoints
		Description:       获取轮廓点数组边缘点
		Input:
		-srcContourZ				输入轮廓点数组 高度信息
		-method						检测方法：0 双方向 1 上升沿 2 下降沿
		-direction					检测方向：0 从左向右 1 从右向左

		Output:

		-dstHeadEdgePointsIndex           输出边缘首对应的轮廓点序号数组下标
		-dstEndEdgePointsIndex           输出边缘尾对应的轮廓点序号数组下标
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long CalBoundaryPoints(Sci3DDoubleArray &srcContourZ, int method, int direction, Sci3DIntArray *dstHeadEdgePointsIndex, Sci3DIntArray *dstEndEdgePointsIndex);


		/**********************************************************************************************************
		Function: CalSectionArea
		Description:       获取截面积
		Input:
		-srcContourIndex            输入轮廓点序号数组
		-srcContourZ				输入轮廓点数组 高度信息
		-line              线ROI在基准面上的投影线
		-resolutionX       深度图X方向分辨率
		-resolutionY       深度图Y方向分辨率

		Output:
		-sectionArea                输出截面积
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long CalSectionArea(Sci3DIntArray &srcContourIndex, Sci3DDoubleArray &srcContourZ, Sci3DLine &line, float resolutionX, float resolutionY, float *sectionArea);

		/**********************************************************************************************************
		Function: CalSectionArea
		Description:       获取截面积
		Input:
		-srcContourZ		输入轮廓点数组 灰度信息
		-base				2D基准线
		Output:
		-sectionArea                输出截面积
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long CalSectionArea(Sci3DDoubleArray &srcContourZ, float base, float *sectionArea);
		/**********************************************************************************************************
		Function: CalLine
		Description:       获取线ROI在基准面上的投影线
		Input:
		-srcContourXY       输出轮廓点数组 x,y坐标
		-srcContourZ		输入轮廓点数组 高度信息
		-base              ROI上的点对应在基准面上的投影点
		Output:
		-line                输出线ROI在基准面上的投影线
		Return:             正确返回0，其他返回参见错误码。
		**********************************************************************************************************/
		long CalLine(SciPointArray &srcContourXY, Sci3DDoubleArray &srcContourZ, Sci3DPlane &base, Sci3DLine *line);
	private:
		void *pVar;

	};
}




