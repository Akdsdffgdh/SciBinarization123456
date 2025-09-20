#pragma once
#include "Sci3DData.h"

#ifdef SCI_DLL_EXPORTS
#undef SCI_DLL_EXPORTS
#endif

#ifdef DLL_EXPORTS
#undef DLL_EXPORTS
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
//enum SciFilterMethod
//{
//	SCI_FILTER_GAUSSIAN = 0,
//	SCI_FILTER_MEDIAN,
//	SCI_FILTER_MEAN,
//	SCI_FILTER_SOBELX,
//	SCI_FILTER_SOBELY,
//	SCI_FILTER_LAPLACE,
//	SCI_FILTER_CANNY,
//	SCI_FILTER_ROBERTS,
//	SCI_FILTER_PREWITT,
//	SCI_FILTER_CUSTOM,
//	SCI_FILTER_BILATERAL       //双边滤波
//}; 
namespace SCIMV
{
	class SCI_DLL_EXPORTS Sci3DFilterDlg
	{
	public:
		Sci3DFilterDlg();
		~Sci3DFilterDlg();

		/****************************************************************************************************
		Function:ShowDialog
		Description:显示3D滤波对话框界面
		Input:
		srcPointCloud		  		输入点云；
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long ShowDialog(SciPointCloud &srcPointCloud);

		/****************************************************************************************************
		Function:ShowDialog
		Description:显示3D滤波对话框界面
		Input:
		srcRangeImage		  		输入深度图；
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long ShowDialog(SciRangeImage &srcRangeImage);

		/****************************************************************************************************
		Function:SetPointCloudParam
		Description:设置参数
		Input:
		ROI						 ROI区域
		method                   滤波方法，0代表高斯，10代表双边滤波
		searchRadius             搜索半径, 取值范围为大于0的实数
		strength                 滤波强度
		Return:					 正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long SetPointCloudParam(Sci3DROI &ROI, int method, double searchRadius, double strength);

		/****************************************************************************************************
		Function:SetRangeImageParam
		Description:设置参数
		Input:
		ROI                      ROI Sci2DRoi格式, 支持正矩形、斜矩形、圆形、圆环形、椭圆形、多边形、Mask类型ROI。
		method                   滤波方法，0代表高斯，1代表中值，2代表均值，10代表双边滤波
		kernelWidth              滤波核宽度，取值范围为（0，ImageWidth)之间的奇数，建议值 3
		kernelHeight             滤波核高度，取值范围为（0，ImageHeight)之间的奇数，建议值 3
		Return:					 正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long SetRangeImageParam(SciROI &ROI, int method, int kernelWidth, int kernelHeight);

		/****************************************************************************************************
		Function:GetParam
		Description:获取参数
		ROI						 ROI区域
		method                   滤波方法，0代表高斯，10代表双边滤波
		searchRadius             搜索半径
		strength                 滤波强度
		Return:					 正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long GetPointCloudParam(Sci3DROI *ROI, int *method, double *searchRadius, double *strength);

		/****************************************************************************************************
		Function:GetParam
		Description:获取参数
		Input:
		ROI                      ROI Sci2DRoi格式, 支持正矩形、斜矩形、圆形、圆环形、椭圆形、多边形、Mask类型ROI。
		method                   滤波方法，0代表高斯，1代表中值，2代表均值，10代表双边滤波
		kernelWidth              滤波核宽度，取值范围为（0，ImageWidth)之间的奇数，建议值 3
		kernelHeight             滤波核高度，取值范围为（0，ImageHeight)之间的奇数，建议值 3
		Return:					 正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long GetRangeImageParam(SciROI *ROI, int *method, int *kernelWidth, int *kernelHeight);

		/****************************************************************************************************
		Function:Execute
		Description:执行函数
		Input：
		srcPointCloud            输入点云
		Output:
		dstPointCloud			输出点云
		Return:				正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long Execute(SciPointCloud &srcPointCloud, SciPointCloud *dstPointCloud);
		/****************************************************************************************************
		Function:Execute
		Description:执行函数
		Input：
		srcRangeImage       输入深度图
		Output:
		dstRangeImage		输出深度图
		Return:				正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long Execute(SciRangeImage &srcRangeImage, SciRangeImage *dstRangeImage);
	private:
		void *pVar;
	};

	class SCI_DLL_EXPORTS Sci3DFilter
	{
	public:
		Sci3DFilter();
		~Sci3DFilter();
		/**********************************************************************************************************
		Function: Mean
		Description:         深度图平均值滤波: Kernel中心等于kernel平均值
		忽略无效点，滤波核在行列两个方向上可以不一样大，但必须是奇数
		Input:
		-srcRangeImage       需要滤波的深度图数据
		-ROI                 ROI Sci2DRoi格式, 支持正矩形、斜矩形、圆形、圆环形、椭圆形、多边形、Mask
		-kernelWidth         水平方向的滤波核大小，取值范围为（0，ImageWidth)之间的奇数，建议值 3
		-kernelHeight        竖直方向的滤波核大小，取值范围为（0，ImageHeight)之间的奇数，建议值 3
		Output:
		-dstRangeImage       输出图像
		Return:              正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long Mean(SciRangeImage& srcRangeImage, SciROI& ROI, SciRangeImage *dstRangeImage, int kernelWidth, int kernelHeight);

		/**********************************************************************************************************
		Function: Median
		Description:         深度图中位数滤波: Kernel中心等于kernel中位数
		忽略无效点，滤波核在行列两个方向上可以不一样大，但必须是奇数
		Input:
		-srcRangeImage       需要滤波的深度图数据
		-ROI                 ROI Sci2DRoi格式, 支持正矩形、斜矩形、圆形、圆环形、椭圆形、多边形、Mask
		-kernelWidth         水平方向的滤波核大小，取值范围为（0，ImageWidth)之间的奇数，建议值 3
		-kernelHeight        竖直方向的滤波核大小，取值范围为（0，ImageHeight)之间的奇数，建议值 3
		Output:
		-dstRangeImage       输出图像
		Return:              正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long Median(SciRangeImage& srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int kernelWidth, int kernelHeight);


		/**********************************************************************************************************
		Function: Bilateral
		Description:         深度图双边滤波: 根据邻点xy和z距离分别加权平均操作。
		Input:
		-srcRangeImage       需要滤波的深度图数据(支持8U、8S、16U、16S、32F、32S、64F)
		-ROI                 ROI Sci2DRoi格式, 支持正矩形、斜矩形、圆形、圆环形、椭圆形、多边形以及Mask类型ROI。
		-kernelWidth         水平方向的滤波核大小，取值范围为（0，ImageWidth)之间的奇数，建议值 3
		-kernelHeight        竖直方向的滤波核大小，取值范围为（0，ImageHeight)之间的奇数，建议值 3
		Output:
		-dstRangeImage       输出图像
		Return:              正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long Bilateral(SciRangeImage& srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int kernelWidth, int kernelHeight);

		/**********************************************************************************************************
		Function: Gaussian
		Description:         深度图高斯滤波: 根据邻点3D距离加权平均操作。
		Input:
		-srcRangeImage       需要滤波的深度图数据(支持8U、8S、16U、16S、32F、32S、64F)
		-ROI                 ROI Sci2DRoi格式, 支持正矩形、斜矩形、圆形、圆环形、椭圆形、多边形以及Mask类型ROI。
		-kernelWidth         水平方向的滤波核大小，取值范围为（0，ImageWidth)之间的奇数，建议值 3
		-kernelHeight        竖直方向的滤波核大小，取值范围为（0，ImageHeight)之间的奇数，建议值 3
		Output:
		-dstRangeImage       输出图像
		Return:              正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long Gaussian(SciRangeImage& srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int kernelWidth, int kernelHeight);


		/**********************************************************************************************************
		Function: Bilateral
		Description:         点云双边滤波: 对某一点p的滤波：根据邻点到p的距离和到p点拟合平面的距离，按权值将每一个点沿着法向移动
		Input:
		-srcPointCloud       需要滤波的点云数据
		-ROI                 ROI Sci3DRoi格式, ROI未赋值时，则处理所有点云数据，ROI只支持Box类型
		-searchRadius        搜索半径,取值范围为不为0的实数，正数为绝对值，负数表示所输入的负数*点平均距离的负值
		推荐值 -3.0，表示搜索半径是点平均距离的3倍
		-strength            强度，可理解为移动步长，取[0，1]之间的实数，其中0代表无滤波，1代表完全滤波，建议值 1.0
		Output:
		-dstPointCloud       输出点云
		Return:              正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long Bilateral(SciPointCloud &srcPointCloud, Sci3DROI &ROI, SciPointCloud *dstPointCloud, double searchRadius, double strength);

		/**********************************************************************************************************
		Function: Gaussian
		Description:         点云高斯滤波: 对每一个点找出搜索半径内的所有邻点，移动到加权平均后的位置，
		权值用高斯函数定义为exp(- (d*d) / (sigma * sigma))，d是距离，sigma为搜索半径的一半
		Input:
		-srcPointCloud       需要滤波的点云数据
		-ROI                 ROI Sci3DRoi格式, ROI未赋值时，则处理所有点云数据，ROI只支持Box类型
		-searchRadius        搜索半径,取值范围为不为0的实数，正数为绝对值，负数表示所输入的负数*点平均距离的负值，
		推荐值 -3.0，表示搜索半径是点平均距离的3倍
		-strength            强度，可理解为移动步长，取[0，1]之间的实数，其中0代表无滤波，1代表完全滤波，建议值 1.0
		Output:
		-dstPointCloud       输出点云
		Return:              正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long Gaussian(SciPointCloud &srcPointCloud, Sci3DROI &ROI, SciPointCloud *dstPointCloud, double searchRadius, double strength);

	private:
		void *pVar;
	};

}