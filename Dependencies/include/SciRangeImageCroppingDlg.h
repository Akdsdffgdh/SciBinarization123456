#pragma once
#include "SciData.h"
#include "Sci3DData.h"
#define SCI_3D_INFINITY 3.402823466e+38F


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
	//界面类
	class SCI_DLL_EXPORTS SciRangeImageCroppingDlg
	{
	public:
		SciRangeImageCroppingDlg();
		~SciRangeImageCroppingDlg();
		//显示裁剪窗口
		long ShowDialog(SciRangeImage &srcRangeImage);
		//设置与获取裁剪参数
		long SetParam(SciROI &ROI, int &cropType, double &value);
		long GetParam(SciROI *ROI, int *cropType, double *value);
		//对图像裁剪获得结果
		long Execute(SciRangeImage &srcRangeImage, SciRangeImage *dstRangeImage);

	private:
		void *pVar;

	};


	//算法类
	class SCI_DLL_EXPORTS SciRangeImageCropping   //Sci3DCropping
	{
	public:
		SciRangeImageCropping(void);
		~SciRangeImageCropping(void);
		/************************************************************************************************************************
		Input:
		srcRangeImage				输入深度图像；
		ROI							输入ROI（目前只支持正矩形、斜矩形、圆环形、Mask）;
									Mask:裁剪图像大小为源图像大小，非ROI区域填充value；
		cropType					裁剪类型：	0：裁剪结果为ROI外接矩形的图,支持正矩形、斜矩形、圆环形；
												1：裁剪结果为ROI内的图, 越界部分填充0,支持正矩形、斜矩形、圆环形；
												2：裁剪结果为ROI外接矩形的图，非ROI区域填充为value,支持正矩形、斜矩形、圆环形。
												
		value						真实高度的填充值，只在cropType=2时有意义，填充非ROI区域的图像值；

		Output:
		dstRangeImage				输出裁剪图像；
		dstPointArray				输出裁剪图像的有效点；
		*************************************************************************************************************************/
		long Crop(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int cropType, double value, SciVector3dArray *dstPointArray = NULL);
		/************************************************************************************************************************
		Input:
		srcRangeImage				输入深度图像；
		ROI							输入ROI(支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、点和mask)
		isDeleteINF					是否保留无效值，0保留，1删除；
		Output:
		dstPointArray				输出结果数组
		*************************************************************************************************************************/
		//裁剪真实空间的3D点，格式 {（真实位置y,真实位置x,真实位置z），(,,)......}
		long CropTo3DPointArray(SciRangeImage &srcRangeImage, SciROI &ROI, bool isDeleteINF, SciVector3dArray *dstPointArray);
		//裁剪图像空间的像素位置+真实高度，格式 {（像素位置y,像素位置x,真实位置z）,(,,).......}
		long CropToPixelPointArray(SciRangeImage &srcRangeImage, SciROI &ROI, bool isDeleteINF, SciVector3dArray *dstPointArray);
	private:
		void *pData;
	};

}
