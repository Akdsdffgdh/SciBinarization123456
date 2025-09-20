/*******************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞赛视软件有限公司
Version:        v2.2.1606.0
Date:           2016.05.26
Description:    导出变量模型函数接口
History:
v2.2.1605.0

History:
1.Ling Cao     2016/5/26  1.0.0         build this model.
********************************************************************************/
#pragma once
#include "SciData.h"

#define SCI_DLL_EXPORTS __declspec(dllexport)

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciVariationModelDlg
	{
	public:
		SciVariationModelDlg(void);
		~SciVariationModelDlg(void);

	private:
		void *pVar;

	public:
		/**********************************************************************************************
		Function:    ShowDialog
		Description: 显示对话框界面。
		Input:image	 源图像
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long ShowDialog(SciImage &image);

		/**********************************************************************************************
		Function:    SetParam
		Description: 设置界面参数
		Input:
		ROI           用于检测的区域（确保该ROI和获取训练的图片使用的是同一个ROI，或者确保ROI和用于训练图片的大小一致）
					  支持正矩形、斜矩形、环形、椭圆、圆、mask类型ROI
		mask          用于屏蔽模型中的相关区域，支持正矩形、斜矩形、环形、椭圆、圆、mask类型ROI		
		DirPath	      用于学习的图片所在文件夹的路径
		filePath      模型XML文件的路径                //一般两个路径有一个即可，如果两个存在，则是需要再学习的情况
		absThreshold  绝对阈值 [0.1,50]
		varThreshold  变化阈值 [0.1,5]
		minLength	  缺陷区域轮廓的最小长度，正数，不大于maxLength  (0,100000]
		maxLength	  缺陷区域轮廓的最大长度，正数，不小于minLength  (0,100000]
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetParam(SciROI &ROI, SciROI &mask, SciVarArray &dirPath, SciVar &filePath, float absThreshold, float varThreshold, int minLength, int maxLength);

		/**********************************************************************************************
		Function:    GetParam
		Description: 获取界面参数
		Output:
		roi           用于检测的区域（确保该ROI和获取训练的图片使用的是同一个ROI，或者确保ROI和用于训练图片的大小一致）
					  支持正矩形、斜矩形、环形、椭圆、圆、mask类型ROI
		mask          用于屏蔽模型中的相关区域，支持正矩形、斜矩形、环形、椭圆、圆、mask类型ROI		
		DirPath	      用于学习的图片所在文件夹的路径
		filePath      模型XML文件的路径
		absThreshold  绝对阈值[0.1,50]
		varThreshold  变化阈值[0.1,5]
		minLength	  缺陷区域轮廓的最小长度，正数，不大于maxLength  (0,100000]
		maxLength	  缺陷区域轮廓的最大长度，正数，不小于minLength  (0,100000]
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetParam(SciROI *ROI, SciROI *mask, SciVarArray *dirPath, SciVar *filePath, float *absThreshold, float *varThreshold, int *minLength, int *maxLength);
		/******************************************************************************************************************
		Function: GetROIRectInfo
		Description: 获取ROI的最小外接斜矩形
		srcImage			输入源图像
		ROI					输入ROI，支持正矩形、斜矩形、环形、椭圆、圆、mask类型ROI
		Output:
		ROIRectCenter          ROI最小外接斜矩形中心点
		ROIRectWidth           ROI最小外接矩形的宽度。
		ROIRectHeight		   ROI最小外接矩形的高度。
		ROIRectAngle		   ROI最小外接矩形的角度
		******************************************************************************************************************/
		//		long GetROIRectInfo(SciImage &srcImage, SciROI ROI, SciPoint *ROIRectTopLeft, SciPoint *ROIRectRightBottom);
		long GetROIRectInfo(SciImage &srcImage, SciROI &ROI, SciPoint *ROIRectCenter, double *ROIRectWidth, double *ROIRectHeight, double *ROIRectAngle);
		/**********************************************************************************************
		Function:    Execute
		Description: 执行函数
		Input:
			testImage    用于检测的图像
		Output:
			resultImage  检测的缺陷图像
			ContourArray 缺陷轮廓
			LengthArray	 各缺陷子区域对应的轮廓长度
			centerArray	 各缺陷子区域对应的中心点位置
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Execute(SciImage &testImage, SciImage *resultImage, SciContourArray *contourArray, SciVarArray *lengthArray, SciPointArray *centerArray);
	};

	class SCI_DLL_EXPORTS SciVariationModel
	{
	public:
		SciVariationModel(void);
		~SciVariationModel(void);

	private:
		void *pVar;

	public:

		/**********************************************************************************************
		Function:    Train
		Description: 训练模型
		Input:
		images		用于学习的样本图像数组
		maskArr		  用于屏蔽样本图像的Mask数组，长度与样本图像数量一致
		mask		  用于屏蔽由样本图训练得到的模型图
		absThreshold  绝对阈值[0.1,50]
		varThreshold  变量阈值[0.1,5]
		Output:
		model   创建的模型
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Train(SciImageArray &images, SciImageArray *model, SciROIArray &maskArr, SciROI &mask, float absThreshold, float varThreshold);

		/**********************************************************************************************
		Function:    Compare
		Description: 比较
		Input:
		testImage  测试图像
		model      训练好的模型
		ROI           用于检测的区域（确保该ROI和获取训练的图片使用的是同一个ROI，或者确保ROI和用于训练图片的大小一致）
					  支持正矩形、斜矩形、环形、椭圆、圆、mask类型ROI	
		minLength	  缺陷区域轮廓的最小长度，正数，不大于maxLength  (0,100000]
		maxLength	  缺陷区域轮廓的最大长度，正数，不小于minLength  (0,100000]
		Output:
		resultImage   最终的结果图像
		ContourArray	  缺陷轮廓
		LengthArray	  各缺陷子区域对应的轮廓长度
		centerArray	  各缺陷子区域对应的中心点位置
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Compare(SciImage &testImage, SciImageArray &model, SciROI &ROI, SciImage *resultImage, int minLength, int maxLength, SciContourArray *contourArray,
			SciVarArray *lengthArray, SciPointArray *centerArray);
		/******************************************************************************************************************
		Function: GetROIRectInfo
		Description: 获取ROI的最小外接斜矩形
		srcImage			输入源图像
		ROI					输入ROI，支持正矩形、斜矩形、环形、椭圆、圆、mask类型ROI		
		Output:
		ROIRectCenter          ROI最小外接斜矩形中心点
		ROIRectWidth           ROI最小外接矩形的宽度。
		ROIRectHeight		   ROI最小外接矩形的高度。
		ROIRectAngle		   ROI最小外接矩形的角度
		******************************************************************************************************************/
//		long GetROIRectInfo(SciImage &srcImage, SciROI ROI, SciPoint *ROIRectTopLeft, SciPoint *ROIRectRightBottom);
		long GetROIRectInfo(SciImage &srcImage, SciROI &ROI, SciPoint *ROIRectCenter, double *ROIRectWidth, double *ROIRectHeight, double *ROIRectAngle);

	};
}