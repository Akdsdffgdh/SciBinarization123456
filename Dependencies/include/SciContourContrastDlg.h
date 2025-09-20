
#pragma once
#include "SciData.h"
////#include "scicontourcontrastdlg_global.h"
//#include <QtCore/qglobal.h>
////#include <QtCore>
//# if defined(SCICONTOURCONTRASTDLG_LIB)
//#  define SCICONTOURCONTRASTDLG_EXPORT Q_DECL_EXPORT
//# else
//#  define SCICONTOURCONTRASTDLG_EXPORT Q_DECL_IMPORT
//# endif

#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

namespace SCIMV //定义名空间
{

	class SCI_DLL_EXPORTS SciContourContrastDlg
	{
	public:
		SciContourContrastDlg(void);
		~SciContourContrastDlg(void);
	public:

		/***********************************************************************
		Function:					ShowDialog
		Description:				显示轮廓对比的界面
		Input:
		srcImage					源图像
		actualContours				实际轮廓
		actualReferPoint			实际轮廓的基准点
		actualReferAngle			实际轮廓的角度[-180,180]
		Return:						成功返回0，其他返回参见错误码。
		***********************************************************************/
		long ShowDialog(SciImage &srcImage, SciContourArray &actualContours, SciPoint &actualReferPoint, double actualReferAngle);
		/***********************************************************************
		Function:					SetParam
		Description:				设置轮廓对比的参数。
		Input:
		normContours                标准轮廓
		normReferPoint				标准轮廓的基准点
		normReferAngle				标准轮廓的角度[-180,180]
		filePath					读取DXF文件路径
		zoomRatio					读取DXF时，标准轮廓放大倍数，范围是[0.1-1000]
		connectionMaxDist			读取DXF时，标准轮廓最近连接的距离，范围是[1-1000]
		minLength					读取DXF时，标准轮廓最小长度，范围是[1-100000]
		maxLength					读取DXF时，标准轮廓最大长度，范围是[1-100000]
		outputMode                  输出模式，0:绝对值，1:正负值,2:仅正值,3:仅负值
		chooseContourSource			选择是否外部输入轮廓，还是读取DXF文件
		maxDis						轮廓对比的计算阈值，范围是[1-1000）
		Return:						成功返回0，其他返回参见错误码。
		***********************************************************************/
		long SetParam(SciContourArray &normContours, SciPoint &normReferPoint, double normReferAngle, SciVar &filePath, double zoomRatio,
			double connectionMaxDist, double minLength, double maxLength, int outputMode, bool chooseContourSource, double maxDis);
		/***********************************************************************
		Function:					GetParam
		Description:				获得轮廓对比界面的参数。
		Output:
		normContours                标准轮廓
		normReferPoint				标准轮廓的基准点
		normReferAngle				标准轮廓的角度[-180,180]
		filePath					读取DXF文件路径
		zoomRatio					读取DXF时，标准轮廓放大倍数，范围是[0.1-1000]
		connectionMaxDist			读取DXF时，标准轮廓最近连接的距离，范围是[1-1000]
		minLength					读取DXF时，标准轮廓最小长度，范围是[1-100000]
		maxLength					读取DXF时，标准轮廓最大长度，范围是[1-100000]
		outputMode                  输出模式，0:绝对值，1:正负值,2:仅正值,3:仅负值
		chooseContourSource			选择是否外部输入轮廓，还是读取DXF文件
		maxDis						轮廓对比的计算阈值，范围是[1-1000]
		Return:						成功返回0，其他返回参见错误码。
		***********************************************************************/
		long GetParam(SciContourArray *normContours, SciPoint *normReferPoint, double *normReferAngle, SciVar *filePath, double *zoomRatio,
			double *connectionMaxDist, double *minLength, double *maxLength, int *outputMode, bool *chooseContourSource, double *maxDis);
		/***********************************************************************
		Function:					GetTransformationContour
		Description:				获得变换后的标准轮廓。
		Output:
		changeContour               变换后的标准轮廓
		***********************************************************************/
		long GetTransformationContour(SciContourArray *changeContour);
		/***********************************************************************
		Function:					GetOverThresholdContours
		Description:				获得超出轮廓阈值的每一段轮廓。
		Output:
		overThresholdContours       超出轮廓阈值的每一段轮廓
		***********************************************************************/
		long GetOverThresholdContours(SciContourArray *overThresholdContours);
		/***********************************************************************
		Function:					Execute
		Description:				轮廓对比的执行函数
		Input:
		actualContours				实际轮廓
		actualReferPoint			实际轮廓的基准
		actualReferAngle			实际轮廓的角度[-180,180]
		Output:
		maxPointPair				每条轮廓最大值位置的实际轮廓点与对应的标准轮廓点组成的点对
		maxPointsOffset				每条轮廓的最大偏差
		results						每条轮廓的检测结果，0表示不合格，1表示合格
		minPointPair				每条轮廓最小值位置的实际轮廓点与对应的标准轮廓点组成的点对
		minPointsOffset				每条轮廓的最小偏差
		avgPointsOffset				每条轮廓的平均偏差
		Return:						成功返回0，其他返回参见错误码。
		***********************************************************************/
		long Execute(SciContourArray &actualContours, SciPoint &actualReferPoint, double actualReferAngle,
			SciPointArray *maxPointPair, SciVarArray *maxPointsOffset, SciVarArray *results,
			SciPointArray *minPointPair = NULL, SciVarArray *minPointsOffset = NULL, SciVarArray *avgPointsOffset = NULL);    //1910版本修改
	private:
		void *pVar;
        };
	class SCI_DLL_EXPORTS SciContourContrast
	{
	public:
		SciContourContrast(void);
		~SciContourContrast(void);
		/************************************************************************
		Function:					ContourContrast
		Description:				轮廓对比
		InPut:
		imageContours				图像轮廓
		normContours				标准轮廓
		normReferPoint				标准轮廓的基准
		actualReferPoint			实际轮廓的基准
		normReferAngle				标准轮廓的角度[-180,180]
		actualReferAngle			实际轮廓的角度[-180,180]
		maxDis						轮廓度阈值
		outputMode                  输出模式，0:绝对值，1:正负值,2:仅正值,3:仅负值
		Output:
		maxPointPair				每条轮廓最大值位置的实际轮廓点与对应的标准轮廓点组成的点对
		maxPointsOffset				每条轮廓的最大偏差
		results						每条轮廓的检测结果，0表示不合格，1表示合格
		minPointPair				每条轮廓最大值位置的实际轮廓点与对应的标准轮廓点组成的点对
		minPointsOffset				每条轮廓的最小偏差
		avgPointsOffset				每条轮廓的平均偏差
		Return:						成功返回0，其他返回参见错误码。
		************************************************************************/
		long ContourContrast(SciContourArray &imageContours, SciContourArray &normContours, SciPoint &normReferPoint,
			SciPoint &actualReferPoint, double normReferAngle, double actualReferAngle, double maxDis, int outputMode,
			 SciPointArray *maxPointPair, SciVarArray *maxPointsOffset, SciVarArray *results,
			SciPointArray *minPointPair = NULL, SciVarArray *minPointsOffset = NULL, SciVarArray *avgPointsOffset = NULL);
		/***********************************************************************
		Function:					GetTransformationContour
		Description:				获得变换后的标准轮廓。
		Output:
		changeContour               变换后的标准轮廓
		***********************************************************************/
		long GetTransformationContour(SciContourArray *changeContour);
		/***********************************************************************
		Function:					GetOverThresholdContours
		Description:				获得超出轮廓阈值的每一段轮廓。
		Output:
		overThresholdContours       超出轮廓阈值的每一段轮廓
		***********************************************************************/
		long GetOverThresholdContours(SciContourArray *overThresholdContours);
	private:
		void *pVar;
	};
}
