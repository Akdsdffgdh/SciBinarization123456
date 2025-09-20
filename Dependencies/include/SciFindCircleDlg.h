/*******************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:		v2.2.1605.0
Date:			2016.05.13
Description: 
				This DLL is mainly used for finding a circle  in the region of interest.It has 
				a dialog interface-ShowDialog.

History: 
				1.	Huihui Wu		2013/12/21		1.0.0			build this moudle. 
				2.	Xiangru Zhou	2016/05/13		v2.2.1605.0		change the interface
********************************************************************************/

#pragma once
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

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciFindCircleDlg
	{
	public:
		SciFindCircleDlg();
		~SciFindCircleDlg();

	public:
		/**********************************************************************************************
		Function: ShowDialog
		Description:    显示对话框界面。
		Input:image		源图像
		Return: 成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long ShowDialog(SciImage &image);

		/**********************************************************************************************
		Function:    SetParam
		Description: 获取对话框界面参数。
		Input:       ROI               感兴趣区域；
		edgeDirection     边缘方向，范围：[0,1]，0表示由里到外，1表示由外到里；
		edgePolarity      边缘极性，范围：[0,2]，0表示从黑到白，1表示从白到黑，2表示所有；
		edgeType          边缘类型，范围：[0,2]，0表示第一条边缘，1表示最后一条边缘，2表示最佳边缘；
		minEdgeStrength   边缘强度，输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
		searchLineCount   搜索线数量，范围：[2,1000]；
		rejectRatio       剔除异常点比例,范围：[1,99]；
		edgeWidth         边缘宽度，范围：[1,50]；
		projectionWidth   投影宽度，范围：[1,49]；
		displayLineFlag    是否显示搜索线标志    
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetParam(SciROI &ROI,int edgeDirection, int edgePolarity,int edgeType, int minEdgeStrength, 
			int searchLineCount, int rejectRatio, int edgeWidth, int projectionWidth, bool displayLineFlag);

		/**********************************************************************************************
		Function:    GetParam
		Description: 获取对话框界面参数。
		Output:       
		ROI               感兴趣区域；
		edgeDirection     边缘方向，范围：[0,1]，0表示由里到外，1表示由外到里；
		edgePolarity      边缘极性，范围：[0,2]，0表示从黑到白，1表示从白到黑，2表示所有；
		edgeType          边缘类型，范围：[0,2]，0表示第一条边缘，1表示最后一条边缘，2表示最佳边缘；
		minEdgeStrength   边缘强度，输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
		searchLineCount   搜索线数量，范围：[2,1000]；
		rejectRatio       剔除异常点比例,范围：[1,99]；
		edgeWidth         边缘宽度，范围：[1,50]；
		projectionWidth   投影宽度，范围：[1,49]；
		displayLineFlag    是否显示搜索线标志    
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetParam(SciROI *ROI,int *edgeDirection, int *edgePolarity,int *edgeType,int *minEdgeStrength, 
			int *searchLineCount, int *rejectRatio, int *edgeWidth, int *projectionWidth,bool *displayLineFlag);

		/**********************************************************************************************
		Function:    SetRegion
		Description: 设置屏蔽区域，黑色为有效区域，白色为无效区域。
		Output:
		Region		 屏蔽区域
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetMask(SciRegion &Region);

		/**********************************************************************************************
		Function:           Execute
		Description:        执行算法函数。
		Input:				
		srcImage				源图像；
		Output:				
		pointArray			搜索到的点集；
		effectivePoints     拟合圆的有效点
		rejectPoints	    拟合圆剔除点
		circleCenter		拟合的圆心 
		circleRadius		拟合的圆的半径
		Return:             成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Execute(SciImage &srcImage, SciPointArray *pointArray, SciPointArray *effectivePoints, SciPointArray *rejectPoints, SciPoint *circleCenter, float *circleRadius);

	private:
		void *pVar;
	};

	/**************************************************************************************/

	class SCI_DLL_EXPORTS SciFindCircle
	{
	public:
		SciFindCircle();
		~SciFindCircle();
	public:
		/**********************************************************************************************
		Function: FindCircle
		Description:在输入的图像ROI中搜索符合要求的点，并将其拟合为圆
		Input: 
		srcImage		  源图像
		ROI		          输入的感兴趣区域，仅支持圆形ROI
		region            屏蔽区域，黑色为有效区域，白色为无效区域。
		edgeDirection     边缘方向，范围：[0,1]，0表示由里到外，1表示由外到里；
		edgePolarity      边缘极性，范围：[0,2]，0表示从黑到白，1表示从白到黑，2表示所有；
		edgeType          边缘类型，范围：[0,2]，0表示第一条边缘，1表示最后一条边缘，2表示最佳边缘；
		minEdgeStrength   边缘强度，输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
		searchLineCount   搜索线数量，范围：[2,200000]；
		rejectRatio       剔除异常点比例,范围：[1,99]；
		edgeWidth         边缘宽度，范围：[1,50]；
		projectionWidth   投影宽度，范围：[1,49]；
		Output: 
		pointArray		  搜索到的点集；
		effectivePoints   拟合圆有效点
		rejectPoints	  拟合圆剔除点
		circleCenter      拟合的圆心 
		circleRadius      拟合的圆的半径
		Return:			  成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long FindCircle(SciImage &srcImage, SciROI &ROI, SciRegion &region, int edgeDirection, int edgePolarity, int edgeType, int minEdgeStrength,
			int searchLineCount, int rejectRatio,int edgeWidth, int projectionWidth, SciPointArray *pointArray,SciPointArray *effectivePoints,
			SciPointArray *rejectPoints, SciPoint *circleCenter, float *circleRadius);

		/**********************************************************************************************
		Function: FindCirclePoints
		Description:在输入的图像ROI中搜索符合要求的点
		Input:
		srcImage		  源图像
		ROI		          输入的感兴趣区域，仅支持圆形ROI
		region            屏蔽区域，黑色为有效区域，白色为无效区域。
		edgeDirection     边缘方向，范围：[0,1]，0表示由里到外，1表示由外到里；
		edgePolarity      边缘极性，范围：[0,2]，0表示从黑到白，1表示从白到黑，2表示所有；
		edgeType          边缘类型，范围：[0,2]，0表示第一条边缘，1表示最后一条边缘，2表示最佳边缘；
		minEdgeStrength   边缘强度，输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
		searchLineCount   搜索线数量，范围：[2,200000]；
		edgeWidth         边缘宽度，范围：[1,50]；
		projectionWidth   投影宽度，范围：[1,49]；
		Output:
		pointArray		  搜索到的点集；
		Return:			  成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long FindCirclePoints(SciImage &srcImage, SciROI &ROI, SciRegion &region, int edgeDirection, int edgePolarity, int edgeType, int minEdgeStrength,
			int searchLineCount,  int edgeWidth ,int projectionWidth, SciPointArray *pointArray);

		/**********************************************************************************************
		Function:     FitCircle
		Description:    将输入的点集，拟合为圆
		Input:        
		pointArray      输入的点集
		rejectRatio     剔除异常点比例,范围：[1,99]；
		Output:      
		centerPoint     拟合的圆心 
		radius          拟合的圆的半径
		diameter		拟合的圆的直径
		Return:         成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long FitCircle(SciPointArray &pointArray, int rejectRatio, SciPoint *centerPoint, float *radius);
	};

#undef SCI_DLL_EXPORTS // 为避免在其它地方产生宏重定义，这里将其undef掉
}
