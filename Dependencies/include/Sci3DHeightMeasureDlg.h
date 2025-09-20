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
	class __declspec(dllexport) Sci3DHeightMeasure
	{
	private:
		Sci3DPlane basePlane;
	public:
		Sci3DHeightMeasure();
		~Sci3DHeightMeasure();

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
		Function：HeightIntensity 
		Description：高度测量
		Input：
		-srcRangeImage	    输入深度图像
		-ROI				输入感兴趣区域, 支持点、正矩形、斜矩形、圆形、圆环形、椭圆形、多边形以及Mask类型ROI。
		-inRegion           1：表示测量高低阈值区间内的数据，0：表示测量高低阈值区间外的数据
		-lowerThreshold	    阈值下界, 为真实高度，高低阈值同时为0时则不设阈值范围
		-upperThreshold     阈值上界, 为真实高度
		-nMin			    n个最小值的n,最小为1
		-nMax				n个最大值的n.最小为1
		Output：
		-NminValue			前n个最小值的平均值
		-NmaxValue			前n个最大值的平均值
		-numValidPoints     有效像素个数
		-avgValue			ROI区域内的平均值
		-stdValue			ROI区域内的标准方差值
		-minValue			ROI区域内的最小值
		-maxValue			ROI区域内的最大值
		-medianValue		ROI区域内的中值值
		-minPosition		ROI区域内的最小值对应的点位置
		-maxPosition		ROI区域内的最大值对应的点位置
		Return：成功返回0，其他见错误码表

		可设置TBB核数，无内存复用
		******************************************************************************************************************/
		long HeightIntensity(SciRangeImage &srcRangeImage, SciROI &ROI, int inRegion, double lowerThreshold, double upperThreshold,
			int nMin, int nMax, double *NminValue, double *NmaxValue, int *numValidPoints = NULL,
			double *avgValue = NULL, double *stdValue = NULL, double *minValue = NULL, double *maxValue = NULL, double *medianValue = NULL,
			SciVector3d *minPosition = NULL, SciVector3d *maxPosition = NULL);


		private:
			void *pVar;



	};

}
