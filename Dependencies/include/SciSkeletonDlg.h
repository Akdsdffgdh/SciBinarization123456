#pragma once

#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif
#include "SciData.h"

namespace SCIMV //定义名空间
{

	class SCI_DLL_EXPORTS SciSkeletonDlg
	{
	public:
		SciSkeletonDlg(void);
		~SciSkeletonDlg(void);
	public:

		//显示参数设置对话框
		/**********************************************************************************************
		Function: ShowDialog
		Description:        骨架提取
		Input:
		srcImage            输入要处理二值图像的图片。
		Return:             成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciImage &srcImage);

		//设置和获取算子参数
		/**********************************************************************************************
		Function: SetParam
		Description:        设置找边缘参数
		Input:
		ROI					感兴趣区域，支持正矩阵、斜矩形、多边形、Mask、无定义五种类型ROI，无定义类型ROI处理整幅图像
		minContourLength    最短轮廓长度，范围是[0-10000000]
		maxContourLength    最长轮廓长度，范围是[0-10000000]
		LightOrDark			骨架提取的目标区域的颜色：0表示白色，1表示黑色
		Return:             成功返回0，其他返回值见错误码。
		**********************************************************************************************/

		long SetParam(SciROI &ROI, int minContourLength, int maxContourLength, int LightOrDark);

		/**********************************************************************************************
		Function: GetParam
		Description:        设置找边缘参数
		Output:
		ROI					感兴趣区域，支持正矩阵、斜矩形、多边形、Mask、无定义五种类型ROI，无定义类型ROI处理整幅图像
		minContourLength    最短轮廓长度，范围是[0-10000000]
		maxContourLength    最长轮廓长度，范围是[0-10000000]
		LightOrDark			骨架提取的目标区域的颜色：0表示白色，1表示黑色
		Return:             成功返回0，其他返回值见错误码。
		**********************************************************************************************/

		long GetParam(SciROI *ROI, int *minContourLength, int *maxContourLength, int *LightOrDark);

		/**********************************************************************************************
		Function: Execute
		Description:        获取找轮廓参数
		Input:
		srcImage		    输入需要处理的图片
		Output:
		dstImage			骨架提取之后的图像
		contours            骨架提取之后的得到的轮廓

		Return:			    成功返回0，其他返回值见错误码。
		*******/
		long Execute(SciImage &srcImage, SciImage *dstImage, SciContourArray  *contours);

		/**********************************************************************************************
		Function: GetSplitContour
		Description:       骨架轮廓拆分
		Input:
		contour			   输入轮廓
		Output:
		dstcontours        拆分轮廓
		Return:            成功返回0，其他返回见错误码。
		**********************************************************************************************/

		long GetSplitContour(SciContour &contour, SciContourArray *dstcontours);

	private:

		void *pVar;

	};

	class SCI_DLL_EXPORTS SciSkeleton
	{
	public:
		SciSkeleton(void);
		~SciSkeleton(void);

		/**********************************************************************************************
		Function: skeleton
		Description:       细化或骨架提取
		Input:
		srcImage		    输入二值图像
		ROI					感兴趣区域，支持正矩阵、斜矩形、多边形、Mask、无定义五种类型ROI，无定义类型ROI处理整幅图像
		minContourLength    最短轮廓长度，范围是[0-10000000]
		maxContourLength    最长轮廓长度，范围是[0-10000000]
		LightOrDark			骨架提取的目标区域的颜色：0表示白色，1表示黑色
		Output: 
		dstImage            骨架提取之后的图像
		contours			骨架轮廓
		Return:             成功返回0，其他返回见错误码。
		**********************************************************************************************/


		long Skeleton(SciImage &srcImage, SciROI &ROI, int minContourLength, int maxContourLength, int LightOrDark, SciImage *dstImage = NULL, SciContourArray *contours = NULL);

		/**********************************************************************************************
		Function: SplitContour
		Description:       骨架轮廓拆分
		Input:
		contour			   输入轮廓
		Output:
		dstcontours        拆分轮廓
		Return:            成功返回0，其他返回见错误码。
		**********************************************************************************************/
		long SplitContour(SciContour &contour, SciContourArray *dstcontours);
	};
}