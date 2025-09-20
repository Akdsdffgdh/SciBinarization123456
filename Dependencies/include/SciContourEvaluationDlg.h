#pragma once

/***************************************************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version: 2.2.1605.0
Date: 2016/5/6
Description: 导出自身轮廓度计算的对话框类，实现界面的导出以及纯算子功能函数的导出
History:

v2.2.1605.0
1、构建算法、界面
2、添加错误码：假如第一个参数输入错误，例如超出范围则返回错误码 SCI_ERR_INPARA_1
3、添加标题图标。
4、拆分成界面类和算法类。

Li Le 2016/05/10 v2.2.1605.0   build this model .
************************************************************************************************************/

#include "SciData.h"
namespace SCIMV //定义名空间
{

	class __declspec(dllexport) SciContourEvaluationDlg
	{
	public:
		SciContourEvaluationDlg(void);
		~SciContourEvaluationDlg(void);

		/***********************************************************************
		Function:					ShowDialog
		Description:				显示不带基准的对话框界面。
		Input:
		srcImage					源图像
		Return:						成功返回0，其他返回参见错误码。
		***********************************************************************/
		long ShowDialog(SciImage &srcImage);
		
		/***********************************************************************
		Function:					ShowDialog
		Description:				显示带基准的对话框界面。
		Input：
		srcImage					源图像
		referPoint				    图像基准点
		referAngle				    图像基准角度
		Return:						成功返回0，其他返回参见错误码。
		***********************************************************************/
		long ShowDialog(SciImage &srcImage, SciPoint &referPoint, double referAngle);

		/***********************************************************************
		Function:					SetParam
		Description:				设置对话框界面参数。
		Input:
		ROI							边缘检测感兴趣区域，支持正矩阵、斜矩形、任意形状、无定义、Mask五种类型ROI，无定义类型ROI处理整幅图像
		Precision					轮廓提取精度，0表示亚像素精度，1表示像素精度
		extractionContourMethod		边缘检测方法，0表示sobel找边，1表示canny找边，2表示deriche1找边，3表示deriche2找边，
		4表示lanser1，5表示lanser2，6表示shen
		filterCoeff					边检检测滤波系数，范围：[0.1,50]
		lowThreshold				边缘检测低阈值，范围是[0-255]，不大于highThreshold
		highThreshold				边缘检测高阈值，范围是[0-255]
		minContourLength			边缘检测最短轮廓长度，范围是[1-100000],不大于maxContourLength
		maxContourLength			边缘检测最长轮廓长度，范围是[1-100000]
		contourRecovery				轮廓修复输入的轮廓字符串参数
		modelContours				标准轮廓数组
		pyramidLevel				轮廓匹配金字塔层数，范围[0,10]
		startAngle					搜索起始角度， 范围：[-180,180]°
		angleExtent					搜索角度范围,范围：[0,360]；
		angleStep					搜索角度步长，范围：[1, 10]。
		overLapRatio				多个匹配目标之间不重叠的距离比值，范围：[1, 100]。
		minScore					最低匹配得分，范围：[40, 100]。
		maxDis						轮廓度计算的阈值，范围是[1-1000]
		Return:						成功返回0，其他返回参见错误码
		***********************************************************************/

		long SetParam(SciROI &ROI,  int Precision, int extractionContourMethod,double filterCoeff, int lowThreshold, int highThreshold, int minContourLength, int maxContourLength,
			SciVar &contourRecovery, SciContourArray &modelContours, int pyramidLevel, int startAngle, int angleExtent, int angleStep, int overLapRatio, int minScore, double maxDis);

		/***********************************************************************
		Function:					GetParam
		Description:				得到对话框界面参数。
		Output:
		ROI							边缘检测感兴趣区域，支持正矩阵、斜矩形、任意形状、无定义四种类型ROI，无定义类型ROI处理整幅图像
		Precision					轮廓提取精度，0表示亚像素精度，1表示像素精度
		extractionContourMethod		边缘检测方法，0表示sobel找边，1表示canny找边，2表示deriche1找边，3表示deriche2找边，
		4表示lanser1，5表示lanser2，6表示shen
		filterCoeff					边检检测滤波系数，范围：[0.1,50]
		lowThreshold				边缘检测低阈值，范围是[0-255]，不大于highThreshold
		highThreshold				边缘检测高阈值，范围是[0-255]
		minContourLength			边缘检测最短轮廓长度，范围是[1-100000] 不大于maxContourLength
		maxContourLength			边缘检测最长轮廓长度，范围是[1-100000]
		contourRecovery				轮廓修复输入的轮廓字符串参数
		modelContours				标准轮廓数组
		pyramidLevel				轮廓匹配金字塔层数，范围[0-10]
		startAngle					搜索起始角度， 范围：[-180,180]°
		angleExtent					搜索角度范围,范围：[0,360]；
		angleStep					搜索角度步长，范围：[1, 10]。
		overLapRatio				多个匹配目标之间不重叠的距离比值，范围：[1, 100]。
		minScore					最低匹配得分，范围：[40, 100]。
		maxDis						轮廓度计算的阈值，范围是[1-1000]
		Return:						成功返回0，其他返回参见错误码。
		***********************************************************************/
		long GetParam(SciROI *ROI,int *Precision, int *extractionContourMethod,  double *filterCoeff, int *lowThreshold, int *highThreshold, int *minContourLength, int *maxContourLength,
			SciVar *contourRecovery, SciContourArray *modelContours,int *pyramidLevel,int *startAngle, int *angleExtent, int *angleStep, int *overLapRatio, int *minScore, double *maxDis);

		/***********************************************************************
		Function:					GetImageContour
		Description:				得到图像轮廓和标准轮廓
		Output:
		imageContours				图像轮廓
		stdContours					标准轮廓
		Return:						成功返回0，其他返回参见错误码。
		***********************************************************************/
		long GetImageContour(SciContourArray *imageContours, SciContourArray *stdContours);
		/***********************************************************************
		Function:					Execute
		Description:				不带基准的执行函数
		InPut:
		srcImage					源图像
		Output:
		OverThresholdContours		所有超出轮廓阈值的每一段轮廓
		maxPoints					每条轮廓的轮廓偏差最大值对应点
		maxPointsOffset				每条轮廓的最大偏差
		results						每条轮廓的检测结果，0表示不合格，1表示合格
		Return:						成功返回0，其他返回参见错误码。
		***********************************************************************/

		long Execute(SciImage &srcImage, SciContourArray *OverThresholdContours, SciPointArray *maxPoints, SciVarArray *maxPointsOffset, SciVarArray *results);

		/************************************************************************
		Function:					Execute
		Description:				带基准轮廓度计算的执行函数
		InPut:
		srcImage					源图像
		referPoint					图像基准点
		referAngle					图像基准角度,范围[-180,180]
		Output:
		OverThresholdContours		所有超出轮廓阈值的每一段轮廓
		maxPoints					每条轮廓的轮廓偏差最大值对应点
		maxPointsOffset				每条轮廓的最大偏差
		results						每条轮廓的检测结果，0表示不合格，1表示合格
		Return:						成功返回0，其他返回参见错误码。
		************************************************************************/

		long Execute(SciImage &srcImage, SciPoint &referPoint, double referAngle,
			SciContourArray *OverThresholdContours, SciPointArray *maxPoints, SciVarArray *maxPointsOffset, SciVarArray *results);

	private:
		void *pVar;
	};

	class __declspec(dllexport) SciContourEvaluation
	{
	public:

		SciContourEvaluation(void);
		~SciContourEvaluation(void);
		/************************************************************************
		Function:					ContoursMatch
		Description:				匹配图像轮廓与标准轮廓
		InPut:
		imageContours				图像轮廓
		stdContours					标准轮廓
		Output:
		offSetX						图像轮廓与标准轮廓之间的X方向的偏移量
		offSetY						图像轮廓与标准轮廓之间的Y方向的偏移量
		offSetAngle					图像轮廓与标准轮廓之间的角度偏差
		Scale						图像轮廓与标准轮廓之间的缩放大小
		Score						匹配得分 
		Return:						成功返回0，其他返回参见错误码。
		************************************************************************/
		long ContoursMatch(SciContourArray &imageContours, SciContourArray &stdContours, double *offSetX, double *offSetY, double *offSetAngle, double *Scale, double *Score);
		/************************************************************************
		Function:					PerspectiveTransforContours
		Description:				变换轮廓:根据偏移量和角度偏差变换输入的标准轮廓
		InPut:
		stdContours					输入的轮廓
		offSetX						图像轮廓与标准轮廓之间的X方向的偏移量
		offSetY						图像轮廓与标准轮廓之间的Y方向的偏移量
		offSetAngle					图像轮廓与标准轮廓之间的角度偏差 [-180,180]
		Scale						图像轮廓与标准轮廓之间的缩放大小 [0.1,10]
		Output:
		TransformContours			变换后的轮廓
		Return:						成功返回0，其他返回参见错误码。
		************************************************************************/
		long PerspectiveTransforContours(SciContourArray &stdContours, double offSetX, double offSetY, double offSetAngle, double Scale, SciContourArray *TransformContours);

		/************************************************************************
		Function:					EvaluateContours
		Description:				计算不带基准轮廓度
		InPut:
		imageContours				图像轮廓
		TransformContours			标准轮廓：根据偏移量变换后得到的轮廓
		maxDis						轮廓度阈值 [1-1000]
		Output:
		OverThresholdContours		所有超出轮廓阈值的每一段轮廓
		maxPoints					每条轮廓的轮廓偏差最大值对应点
		maxPointsOffset				每条轮廓的最大偏差
		results						每条轮廓的检测结果，0表示不合格，1表示合格
		Return:						成功返回0，其他返回参见错误码。
		************************************************************************/
		long EvaluateContours(SciContourArray &imageContours, SciContourArray &TransformContours, double maxDis, SciContourArray *OverThresholdContours,
			SciPointArray *maxPoints, SciVarArray *maxPointsOffset, SciVarArray *results);

		/************************************************************************
		Function:					EvaluateContours
		Description:				计算带基准轮廓度
		InPut:
		imageContours				图像轮廓
		stdContours					标准轮廓
		offSetX						图像轮廓与标准轮廓之间的X方向的偏移量
		offSetY						图像轮廓与标准轮廓之间的Y方向的偏移量
		offSetAngle					图像轮廓与标准轮廓之间的角度偏差:[-180,180]
		referPoint					图像基准点
		referAngle					图像基准角度,范围:[-180,180]
		maxDis						轮廓度阈值 [1-1000]
		Output:
		OverThresholdContours		所有超出轮廓阈值的每一段轮廓
		maxPoints					每条轮廓的轮廓偏差最大值对应点
		maxPointsOffset				每条轮廓的最大偏差
		results						每条轮廓的检测结果，0表示不合格，1表示合格
		Return:						成功返回0，其他返回参见错误码。
		************************************************************************/
		long EvaluateContours(SciContourArray &imageContours, SciContourArray &stdContours, double offSetX, double offSetY, double offSetAngle,
			SciPoint &referPoint, double referAngle, double maxDis,
			SciContourArray *OverThresholdContours, SciPointArray *maxPoints, SciVarArray *maxPointsOffset, SciVarArray *results);

		/************************************************************************
		Function:					ReadDXFFile
		Description:				通过路径读取DXF文件，得到标准轮廓
		InPut:
		filePath					DXF文件路径
		zoomRatio					标准轮廓放大倍数，范围是[0.1,1000]
		connectionLength			轮廓最近连接的最大欧式距离，范围：[0,1000],建议值: 10
		minTempLength				标准轮廓最小长度，范围是[1,1000000]
		maxTempLength				标准轮廓最大长度，范围是[1,1000000]
		Output:
		stdContours					标准轮廓
		Return:						成功返回0，其他返回参见错误码。
		************************************************************************/
		long ReadDXFFile(SciVar &filePath, double zoomRatio, int connectionLength,
			int minTempLength, int maxTempLength, SciContourArray *stdContours);

		/************************************************************************
		Function:					TransformContour
		Description:				对标准轮廓进行变换，使得变换之后的轮廓，能够进行创建模板
		InPut:
		contours					变换之前的轮廓
		Output:
		editedContours				变换之后的轮廓
		templateRows				轮廓的高度
		templateCols				轮廓的宽度
		Return:						成功返回0，其他返回参见错误码。
		************************************************************************/
		long TransformContour(SciContourArray &contours, SciContourArray *editedContours, int *templateRows, int *templateCols);

	private:
		void *pVar;
	};

}
