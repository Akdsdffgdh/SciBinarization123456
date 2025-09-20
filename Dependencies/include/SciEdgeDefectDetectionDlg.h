#pragma once
//#include "sciedgedefectdetection_global.h"
#include "SciData.h"

//#define SCI_ERR_EDGEDEFECTDECTION_NOTENOUGHEDGEPOINTS        			20508104         	 	 //Not enough edge points边缘点不足
//#define SCI_ERR_EDGEDEFECTDECTION_FIT_FAILED        			20508105         	 	 //fit failed拟合失败
//#define SCI_ERR_EDGEDEFECTDECTION_GET_VALUE_FAILED	20508106         	 	 //get value failes获取数据失败

enum SciEdgePointExtractionMethod
{
	SCI_EDGE_DEFECT_DETECTION = 0,
	SCI_CONTOUR_DEFECT_DETECTION
};
enum SciEdgeDefectDetectionFitObject
{
	SCI_FIT_CIRCLE = 0,
	SCI_FIT_ELLIPSE,
	SCI_FIT_POLYNOMIAL
};
enum SciEdgeDefectDetectionMethod
{
	SCI_FIT_METHOD_L2 = 0,
	SCI_FLT_METHOD_L1,
};

namespace SCIMV
{

#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

	class SCI_DLL_EXPORTS SciEdgeDefectDetectionDlg
	{
	public:
		SciEdgeDefectDetectionDlg();
		~SciEdgeDefectDetectionDlg();

	public:
		/****************************************************************************************************************************
		Function:	SetParam
		Description:	 设置界面参数
		Input:
				ROI												感兴趣区域
				EdgePointExtractionMethod		边缘点提取方法，0表示边缘检测，1表示轮廓采样
				searchDirection							边缘搜索方向/轮廓点采样方向，正矩形&斜矩形：0：从上到下，1：从下到上 ，2：从左到右，3：从右到左，环形：0：由里到外 ，1：由外到里
				edgePolarity								边缘极性， 0:从黑到白  1：从白到黑
				edgeType										边缘选项，0：第一条边缘，1：最后一条边缘，2：最佳边缘
				minEdgeStrength							边缘强度，输入8U图像时，范围：[2，255]，输入16U图像时，范围：[2，65535]
				searchLineCount							搜索线个数，范围：[2-200000]
				edgeWidth									边缘宽度，范围：[1,50]
				projectionWidth							投影宽度，范围：[1，49]
				sampleNum									采样数目，范围：[2-1000]
				FitObject										拟合目标，0：圆，1：椭圆，2：多项式
				Method										拟合方法，0：最小二乘(包含迭代最小二乘)，1：最小一乘(包含迭代最小一乘)
				Order											多项式阶次，范围：[1,99], 为1时表示直线
				Iterations										迭代次数，范围：[1,99]
				DiscrimThreshold						判别阈值，大于该阈值的点就是缺陷，范围：[1,1000]
		Return:	成功返回0，其他返回参见错误码。
		*******************************************************************************************************************************/
		long SetParam(SciROI &ROI, int EdgePointExtractionMethod, int searchDirection, int edgePolarity, int edgeType, int minEdgeStrength,
			int searchLineCount, int edgeWidth, int projectionWidth, int sampleNum, int FitObject, int Method, int Order, int Iterations, int DiscrimThreshold);

		/********************************************************************************************************************************
		Function:		 ShowDialog
		Description:	显示参数界面
		Input:
				image     输入图像
				contour  输入轮廓
		Return:	成功返回0，其他返回参见错误码。
		********************************************************************************************************************************/
		long ShowDialog(SciImage &image, SciContour &contour);

		/******************************************************************************************************************************
		Function:	GetParam
		Description:	获取界面参数
		OutPut:
				ROI												感兴趣区域
				EdgePointExtractionMethod		边缘点提取方法，0表示边缘检测，1表示轮廓采样
				searchDirection							边缘搜索方向/轮廓点采样方向，正矩形&斜矩形：0：从上到下，1：从下到上 ，2：从左到右，3：从右到左，环形：0：由里到外 ，1：由外到里
				edgePolarity								边缘极性， 0:从黑到白  1：从白到黑
				edgeType										边缘选项，0：第一条边缘，1：最后一条边缘，2：最佳边缘
				minEdgeStrength							边缘强度，输入8U图像时，范围：[2，255]，输入16U图像时，范围：[2，65535]
				searchLineCount							搜索线个数，范围：[2-200000]
				edgeWidth									边缘宽度，范围：[1,50]
				projectionWidth							投影宽度，范围：[1,49]
				sampleNum									采样数目，范围：[2-1000]
				FitObject										拟合目标，0：圆，1：椭圆，2：多项式
				Method										拟合方法，0：最小二乘(包含迭代最小二乘)，1：最小一乘(包含迭代最小一乘)
				Order											多项式阶次，范围：[1,99], 为1时表示直线
				Iterations										迭代次数，范围：[1,99]
				DiscrimThreshold						判别阈值，大于该阈值的点就是缺陷，范围：[1,1000]
		Return:	成功返回0，其他返回参见错误码。
		*******************************************************************************************************************************/
		long GetParam(SciROI *ROI, int *EdgePointExtractionMethod, int *searchDirection, int *edgePolarity, int *edgeType, int *minEdgeStrength, 
			int *searchLineCount, int *edgeWidth, int *projectionWidth, int *sampleNum, int *FitObject, int *Method, int *Order, int *Iterations, int *DiscrimThreshold);

		/**********************************************************************************************************************************
		Function:	Execute
		Description:	执行函数
		InputPut:
				image						待检测图像
				contour					待检测轮廓
		OutPut:
				edgePoints				所有的边缘点/轮廓点
				standardPoints		拟合标准点
				defectValues			残差
		Return:	成功返回0，其他返回参见错误码。
		*************************************************************************************************************************************/
		long Execute(SciImage &image, SciContour &contour, SciPointArray *edgePoints = NULL, SciPointArray *standardPoints = NULL, SciVarArray *defectValues = NULL);

	private:
		void *pVar;
	};

	class SCI_DLL_EXPORTS  SciEdgeDefectDetection
	{
	public:
		SciEdgeDefectDetection();
		~SciEdgeDefectDetection();
		/***************************************************************************************************************************************
		Function:	EdgeDefectDetection
		Description:	边缘缺陷检测
		Input:
				image						待检测图像
				ROI							感兴趣区域
				searchDirection		边缘搜索方向，正矩形&斜矩形：0：从上到下，1：从下到上 ，2：从左到右，3：从右到左，环形：0：由里到外 ，1：由外到里
				edgePolarity			边缘极性， 0:从黑到白  1：从白到黑
				edgeType					边缘选项，0：第一条边缘，1：最后一条边缘，2：最佳边缘
				minEdgeStrength		边缘强度，输入8U图像时，范围：[2，255]，输入16U图像时，范围：[2，65535]
				searchLineCount		搜索线个数，范围：[2-200000]
				edgeWidth				边缘宽度，范围：[1,50]
				projectionWidth		投影宽度，范围：[1，49]
				FitObject					拟合目标，0：圆，1：椭圆，2：多项式
				Method					拟合方法，0：最小二乘(包含迭代最小二乘)，1：最小一乘(包含迭代最小一乘)
				Order						多项式阶次，范围：[1,99], 为1时表示直线
				Iterations					迭代次数，范围：[1,99]
				DiscrimThreshold  判别阈值，大于该阈值的点就是缺陷，范围：[1,1000]
		OutPut:
				edgePoints				所有的边缘点
				standardPoints		拟合标准点
				defectValues			残差
		Return:	成功返回0，其他返回参见错误码。
		******************************************************************************************************************************************/
		long EdgeDefectDetection(SciImage &image, SciROI &ROI, int searchDirection, int edgePolarity, int edgeType, int minEdgeStrength, int searchLineCount, 
			int edgeWidth, int projectionWidth, int FitObject, int Method, int Order, int Iterations, int DiscrimThreshold, SciPointArray *edgePoints = NULL,
			SciPointArray *standardPoints = NULL,SciVarArray *defectValues = NULL);

		/***************************************************************************************************************************************
		Function:	ContourDefectDetection
		Description:	轮廓缺陷检测
		Input:
				image						源图像
				contour					待检测轮廓
				ROI							感兴趣区域
				searchDirection		轮廓点采样方向，正矩形&斜矩形：0：从上到下，1：从下到上 ，2：从左到右，3：从右到左，环形：0：由里到外 ，1：由外到里
				sampleNum				采样数目，范围：[2-1000]
				FitObject					拟合目标，0：圆，1：椭圆，2：多项式
				Method					拟合方法，0：最小二乘(包含迭代最小二乘)，1：最小一乘(包含迭代最小一乘)
				Order						多项式阶次，范围：[1,99], 为1时表示直线
				Iterations					迭代次数，范围：[1,99]
				DiscrimThreshold	判别阈值，大于该阈值的点就是缺陷，范围：[1,1000]
		OutPut:
				edgePoints				所有的轮廓点
				standardPoints			拟合标准轮廓点
				defectValues			残差
		Return:	成功返回0，其他返回参见错误码。
		******************************************************************************************************************************************/
		long ContourDefectDetection(SciImage &image, SciContour &contour, SciROI &ROI, int searchDirection, int sampleNum, int FitObject, int Method, int Order,
			int Iterations, int DiscrimThreshold, SciPointArray *edgePoints = NULL, SciPointArray *standardPoints = NULL,  SciVarArray *defectValues = NULL);

		/***************************************************************************************************************************************
		Function:	GetDefectInfo
		Description:	获取缺陷信息
		OutPut:
				effectivePoints		有效点
				defectPoints			缺陷点
				correctPoints			缺陷点对应修正点
				defectLengths			每组缺陷长度
		备注：	成功返回0，其他返回参见错误码。
		******************************************************************************************************************************************/
		long GetDefectInfo(SciPointArray *effectivePoints, SciPointArray *defectPoints, SciPointArray *correctPoints, SciVarArray *defectLengths);
		
		/***************************************************************************************************************************************
		Function:	GetCircleParam
		Description:	获取拟合的标准圆参数
		OutPut:
				CircleCenter   圆心
				radius				半径
		备注：	成功返回0，其他返回参见错误码。
		******************************************************************************************************************************************/
		long GetCircleParam(SciPoint *CircleCenter, double *radius);

		/***************************************************************************************************************************************
		Function:	GetEllipseParam
		Description:	获取拟合的标准椭圆参数
		OutPut:
				EllipseCenter		椭圆中心
				width					宽（长轴）
				height					高（短轴）
				angle					旋转角度
		备注：	成功返回0，其他返回参见错误码。
		******************************************************************************************************************************************/
		long GetEllipseParam(SciPoint *EllipseCenter, double *width, double *height, double *angle);

		/***************************************************************************************************************************************
		Function:	GetPolynomialParam
		Description:	获取拟合的标准多项式系数。	y=PolynomialCoff[0]+PolynomialCoff[1]*x+PolynomialCoff[2]*x*x+...
		OutPut:
				PolynomialCoff   多项式系数
		备注：	成功返回0，其他返回参见错误码。
		******************************************************************************************************************************************/
		long GetPolynomialParam(SciVarArray *PolynomialCoff );

	private:
		void *pVar;
	};
}


