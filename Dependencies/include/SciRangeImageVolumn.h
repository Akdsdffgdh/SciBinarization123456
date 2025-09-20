#pragma once

//#include "scirangeimagevolumn_global.h"
#include "Sci3DData.h"
#include "SciData.h"
#include <vector>

#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

namespace SCIMV
{

	class SCI_DLL_EXPORTS SciRangeImageVolumn
	{
	public:
		SciRangeImageVolumn();
		~SciRangeImageVolumn();
		/**********************************************************************************************************
		Function: GetRangeImageVolumn
		Description:计算深度图体积
		Input:
		srcImage  输入深度图
		ROI            ROI Sci2DRoi格式, 支持正矩形、斜矩形、圆形、圆环形、椭圆形、多边形以及Mask类型ROI。
		base_plane     基准面，若为invalid平面，则选择默认平面，即x-y平面
		type           计算体积插值类型，0：未插值， 1：四领域插值， 2:8邻域插值
		borderType     ROI边界的计算模式， 0：ROI外设置为无效值，不参与计算
		minValue       最小阈值
		maxValue       最大阈值，最大阈值和最小阈值同时为0，则为不设阈值
		initVolumn     初始体积
		Output:
		volumn         计算得到的体积，凹凸体积相加
		convexVolume   凸体积（高于基准面的部分），符号为+
		concaveVolume  凹体积（低于基准面的部分），符号为-
		convexArea     凸出部分的底面积
		concaveArea    凹陷部分的底面积
		numValidPoints 有效像素个数
		Return:正确返回值为0，其他返回值详见错误码

		可支持TBB核数设置，内存复用
		**********************************************************************************************************/

		long GetRangeImageVolumn(SciRangeImage &srcImage, SciROI &ROI, Sci3DPlane &base_plane, int type, double minValue, double maxValue, int borderType, double initVolumn, double *volumn, double *convexVolume, double *concaveVolume, double *convexArea = NULL, double *concaveArea = NULL, int *numValidPoints = NULL);

		/**********************************************************************************************************

		Function: GetRangeImage
		Description:获取平面校准后的深度图，想要获得图像，必须先调用GetRangeImageVolumn函数
		Output:
		dstImage         平面校准后的深度图
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		bool GetRangeImage(SciRangeImage *dstImage);

		void* pData;

	};

}

