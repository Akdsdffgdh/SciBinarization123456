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
	class SCI_DLL_EXPORTS Sci3DPlanarity
	{
	private:
		Sci3DPlane basePlane;
	public:
	

		Sci3DPlanarity();
		~Sci3DPlanarity();



		/******************************************************************************************************************
		Function：SetBasePlane
		Description：设置基准平面
		Input：
		basePlane  基准面，若为invalid平面，则选择默认平面，即x-y平面
		******************************************************************************************************************/
		long SetBasePlane(Sci3DPlane &basePlane);

		/******************************************************************************************************************
		Function：RemoveBasePlane
		Description：移除基准平面，选择默认平面，即x-y平面
		******************************************************************************************************************/
		long RemoveBasePlane();

		/******************************************************************************************************************
		Function：Planarity
		Description：切比雪夫法测量平面度
		Input：
		-srcImage				输入深度图像
		-ROI                    ROI Sci2DRoi格式, 支持正矩形、斜矩形、圆形、圆环形、椭圆形、多边形以及Mask类型ROI。
		-outlinerPercentage	剔除点的比例，[0,1)，推荐值0.05 (ISO 10360-8:2013 标准）
		Output：
		-planarity				输出平面度
		-fitPlane				拟合平面
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long Planarity(SciRangeImage &srcRangeImage, SciROI &ROI, double outlinerPercentage, double *planarity, Sci3DPlane *fitPlane = nullptr);
		long Planarity(SciRangeImage &srcRangeImage, SciROIArray &ROIArray, double outlinerPercentage, double *planarity, Sci3DPlane *fitPlane = nullptr);


		/******************************************************************************************************************
		Function：Planarity
		Description：切比雪夫法测量平面度
		Input：
		-pointArray				输入点数组
		-outlinerPercentage	剔除点的比例，[0,1)，推荐值0.05 (ISO 10360-8:2013 标准）
		Output：
		-planarity				输出平面度
		-fitPlane				拟合平面                                                                                                  

		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long Planarity(SciVector3dArray &pointArray, double outlinerPercentage, double *planarity, Sci3DPlane *fitPlane = nullptr);

		/**********************************************************************************************************
		Function: ExtremeFlatness
		Description:                 根据测量得到的点数组坐标,使用极值偏移法偏离评价法计算平面度
		Input:
		points                       输入一组高度测量值
		upperThreshold               1、输入在[0,1)内时，剔除在拟合平面上方偏离最远的占比为upperThreshold的点集
									 2、输入大于等于1时，剔除在拟合平面上方偏离最远的upperThreshold个点
		lowerThreshold               1、输入在[0,1)内时，剔除在拟合平面下方偏离最远的占比为lowerThreshold的点集
							         2、输入大于等于1时，剔除在拟合平面下方偏离最远的lowerThreshold个点
		upperNum                     剔除后选取拟合平面上方最远的upperNum个点
		lowerNum                     剔除后选取拟合平面下方最远的lowerNum个点
		Output:
		flatness                     平面度
		averageDis                   剔除后所有点到平面的距离求平均
		removedPoints                剔除的点数组
		upperPoints                  平面上方的前upperNum个点（有序点数组）
		lowerpoints                  平面下方的前lowerNum个点（有序点数组）
		Return: 正确返回值为0，其他返回值详见错误码
		***********************************************************************************************************/
		long ExtremeFlatness(SciVector3dArray& points, double upperThreshold, double lowerThreshold, int upperNum, int lowerNum,
			double *flatness, double *averageDis = NULL, SciVector3dArray *removedPoints = NULL, SciVector3dArray *upperPoints = NULL, SciVector3dArray *lowerpoints = NULL);

		/******************************************************************************************************************
		Function：Sphericity
		Description：切比雪夫法测量球面度
		Input：
		-srcImage				输入深度图像
		-ROI                    ROI Sci2DRoi格式, 支持正矩形、斜矩形、圆形、圆环形、椭圆形、多边形以及Mask类型ROI。
		-outlinerPerncentage	剔除点的比例，[0,1)，推荐值0.05 (ISO 10360-8:2013 标准）
		Output：
		-sphericity				输出球度
		-fitSphere				拟合球面
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long Sphericity(SciRangeImage &srcRangeImage, SciROI &ROI, double outlinerPercentage, double *sphericity, Sci3DSphere *fitSphere = nullptr);

		/******************************************************************************************************************
		Function：Sphericity
		Description：切比雪夫逼近法测量球面度
		Input：
		-pointArray				输入点数组
		-outlinerPercentage	    剔除点的比例，[0,1)，推荐值0.05 (ISO 10360-8:2013 标准）
		Output：
		-sphericity				输出球度
		-fitSphere				拟合球面
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long Sphericity(SciVector3dArray &pointArray, double outlinerPercentage, double *sphericity, Sci3DSphere *fitSphere = nullptr);

	};
}