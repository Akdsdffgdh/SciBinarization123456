


#pragma once


#include "SciData.h"
#include "Sci3DData.h"
#define  DLL_EXPORTS

#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

namespace SCIMV
{
	class SCI_DLL_EXPORTS Sci3DStitch
	{
	public:
		Sci3DStitch();
		~Sci3DStitch();

		/****************************************************************************************************
		Function:Paste
		Description:将图2粘贴至图1，粘贴点(xOffset，yOffset),这个点的坐标是以源图像1的第一个起始像素点为基准的.只支持相同类型，分辨率和偏移量的两张深度图拼接，否则返回错误码
		旋转方向：逆时针方向。
		Input:
		srcImage1	源图像1
		srcImage2	源图像2
		PastePoint  指定粘贴点,范围[[-30000,-30000],[30000,30000]);
		angle		旋转角度[0~360]
		Output:
		dstImage	拼接组合的目标图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//////////////与TBB无关，无内存复用，
		long Paste(SciRangeImage &srcImage1, SciRangeImage &srcImage2, SciRangeImage *dstImage, SciPoint pastePoint, double angle);


		/****************************************************************************************************
		Function:Paste
		Description:将图2粘贴至图1，粘贴点(xOffset，yOffset),这个点的坐标是以源图像1的第一个起始像素点为基准的.只支持相同类型，分辨率和偏移量的两张深度图拼接，否则返回错误码
		旋转方向：逆时针方向。
		Input:
		srcImage1	源图像1
		srcImage2	源图像2
		PastePoint  指定x,y平面粘贴点,范围[[-30000,-30000],[30000,30000]);
		angle		旋转角度[0~360]
		z           z方向真实高度偏移
		Output:
		dstImage	拼接组合的目标图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//////////////与TBB无关，无内存复用，
		long Paste(SciRangeImage &srcImage1, SciRangeImage &srcImage2, SciRangeImage *dstImage, SciPoint pastePoint, double angle, double z);



		/****************************************************************************************************
		Function:Paste
		Description:将多个点云拼接，输出结果点云
		*****************************************************************************************************/
		long Paste(SciPointCloudArray &srcPointCloudArray, SciPointCloud *dstPointCloud);

	private:
		void *pVar;
	};
}

