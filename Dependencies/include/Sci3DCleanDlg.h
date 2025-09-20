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

const int featureSearchRadius = -3;//分辨率距离系数,默认为-3即3倍分辨率距离，参数值小于1的情况为默认，大于1的情况为featureSearchRadius倍的分辨距离；

enum Sci3D_CleanFeatureType
{
	SCI_3D_CLEAN_Feature_POSITION_X = 0,// 真实位置的x坐标,推荐取值-10，-1，-0.1，-0.01，0，0.01，0.1，1，10， 推荐取值范围（-99999  -  +99999）；
	SCI_3D_CLEAN_Feature_POSITION_Y,//真实位置的y坐标，推荐取值-10，-1，-0.1，-0.01，0，0.01，0.1，1，10，推荐取值范围（-99999  -  +99999）；
	SCI_3D_CLEAN_Feature_POSITION_Z, //真实位置的z坐标，推荐取值-10，-1，-0.1，-0.01，0，0.01，0.1，1，10，推荐取值范围（-99999  -  +99999）；
	SCI_3D_CLEAN_Feature_NORMAL_X,//法向x坐标，推荐取值-1，-0.5，-0.1，0，0.1，0.5，1，推荐取值范围（-1  -  +1）；
	SCI_3D_CLEAN_Feature_NORMAL_Y,//法向y坐标，推荐取值-1，-0.5，-0.1，0，0.1，0.5，1，推荐取值范围（-1  -  +1）；
	SCI_3D_CLEAN_Feature_NORMAL_Z,//法向z坐标，推荐取值-1，-0.5，-0.1，0，0.1，0.5，1，推荐取值范围（-1  -  +1）；
	SCI_3D_CLEAN_Feature_CUVATURE,//曲率，推荐取值0，0.0001，0.001，0.01，0.1，1，10，推荐取值范围（-1 - 1）；
	SCI_3D_CLEAN_Feature_SCAN_ANGLE,//(和z轴夹角)//暂未支持
	SCI_3D_CLEAN_Feature_GRADIENT,//梯度，推荐取值0，0.001，0.01，0.1，1，10，100，推荐取值范围（0  -  999）；
	SCI_3D_CLEAN_Feature_COLOR_R,//颜色分量R，推荐取值范围（0  -  255）；
	SCI_3D_CLEAN_Feature_COLOR_G,//颜色分量G，推荐取值范围（0  -  255）；
	SCI_3D_CLEAN_Feature_COLOR_B,//颜色分量B，推荐取值范围（0  -  255）；
	SCI_3D_CLEAN_Feature_NUMBER_NEIGHBORS,//邻域数量，推荐取值范围（0 - kernelSize*kernelSize-1）；
	SCI_3D_CLEAN_Feature_HIST_PERCENT //直方图高度占比，取值[0,1]，直方图频数占总高度个数的比例
};

namespace SCIMV
{
	class SCI_DLL_EXPORTS Sci3DClean
	{
	public:
		Sci3DClean();
		~Sci3DClean();
		/**********************************************************************************************************
		Function: CleanPointsByFeatures
		Description:				根据清理特征清理点。数值[min,max]之外的点将被清除，支持同名
		Input:
		-srcRangeImage				需要处理的数据
		-ROI						ROI支持全图，正矩形，斜矩形，圆，圆环，椭圆，多边形和Mask;
		-type						清理特征数组(0代表不启用，1代表启用,其他返回错误码，有序，具体启用顺序按照枚举类型Sci3D_CleanFeatureType)；
		-minValue					最小值数组
		-maxValue 					最大值数组
		-kernelSize					最大可搜索邻域核，SCI_3D_CLEAN_Feature_NUMBER_NEIGHBORS使用的参数,取值范围(3,5,...,2n+1)，其他返回错误码
		Output:
		-dstRangeImage				输出32F图像
		-pixelInd					移除点的索引位置值（row=int(pixelInd/imagewidth),col=pixelInd%imagewidth）
		-numberClearedPoints		移除的点数量
		Return:						正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long CleanPointsByFeatures(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, SciVarArray &type,
			SciVarArray &minValue, SciVarArray &maxValue, int kernelSize, Sci3DIntArray *pixelInd = NULL, int *numberClearedPoints = NULL);

		/**********************************************************************************************************
		Function: CleanByObjectDistance
		Description:				通过计算深度图上的点到目标物体距离（如平面），最小距离和最大距离之外的点将被清除，支持同名
		Input:
		-srcRangeImage				需要处理的数据
		-ROI						ROI支持全图，正矩形，斜矩形，圆，圆环，椭圆，多边形和Mask;
		-object						目标物体，支持plane，box
		-minDistance				最小距离
		-maxDistance 				最大距离
		Output:
		-dstRangeImage				输出32F图像
		-pixelInd					移除点的索引位置值（row=int(pixelInd/imagewidth),col=pixelInd%imagewidth）
		-numberClearedPoints		移除的点数量
		Return:						正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long CleanByObjectDistance(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, Sci3DShape &object, double minDistance, double maxDistance,
			Sci3DIntArray *pixelInd = NULL, int *numberClearedPoints = NULL);
		/**********************************************************************************************************
		Function: CleanByRegion
		Description:				通过区域清理图像，支持同名
		Input:
		-srcRangeImage				需要处理的数据
		-region						清理的目标区域;

		Output:
		-dstRangeImage				输出类型和原图一致
		Return:						正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long CleanByRegion(SciRangeImage &srcRangeImage, SciRangeImage *dstRangeImage, SciRegion &region);
		/**********************************************************************************************************
		Function: CleanInvalidPoints
		Description:				清理点云内的所有无效点,支持同名
		Input:
		-srcPointCloud				需要处理的点云数据
		
		Output:
		-dstPointCloud				结果有效点云
		Return:						正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long CleanInvalidPoints(SciVector3dArray &srcPointCloud, SciVector3dArray *dstPointCloud);
	private:
		void *pVar;
	};

}

