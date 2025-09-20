/*******************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:		v2.2.1605.0
Date:			2016.05.13
Description: 
				This DLL is mainly used for finding a line in the region of interest.It has 
				a dialog interface-ShowDialog.
History: 
				1	Huihui Wu		2013/12/21		1.0.0 build		this moudle. 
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
	class SCI_DLL_EXPORTS SciFindLineDlg
	{
	public:
		SciFindLineDlg();
		~SciFindLineDlg();

	public:
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示对话框界面。
		Input:
		image		       源图像
		Return:成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long ShowDialog(SciImage &image);

		/**********************************************************************************************
		Function:    SetParam
		Description: 设置对话框界面参数。
		Input:      
		ROI                 感兴趣区域
		edgeDirection       边缘方向：0：从上到下，1：从下到上， 2：从左到右，3：从右到左
		edgePolarity        边缘极性：0：由黑到白，1：由白到黑， 2：所有
		edgeType            边缘类型：0：第一条边，1：最后一条边，2：最佳边缘
		minEdgeStrength     最小边缘强度，输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
		searchLineCount     搜索线数量，范围：[2，1000]
		rejectRatio         剔除异常点的比例，范围：[1，99]
		rejectDistance      剔除异常点的的距离，范围：[1，20]
		edgeWidth			边缘宽度，范围：[1,50]
		projectionWidth     投影宽度，范围：[1，49]
		findPointType		找点方式：0：二阶导数，1：一阶导数
		displayLineFlag     显示搜索线标志，0：不显示搜索线， 1：显示搜索线
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetParam( SciROI &ROI,int edgeDirection, int edgePolarity,int edgeType, int minEdgeStrength, 
			int searchLineCount, int rejectRatio, int rejectDistance, int edgeWidth, int projectionWidth, int findPointType, bool displayLineFlag);

		/**********************************************************************************************
		Function:    GetParam
		Description: 获取对话框界面参数。
		Output:      
		ROI                  感兴趣区域
		edgeDirection        边缘方向：0：从上到下，1：从下到上， 2：从左到右，3：从右到左
		edgePolarity         边缘极性：0：由黑到白，1：由白到黑， 2：所有
		edgeType             边缘类型：0：第一条边，1：最后一条边，2：最佳边缘
		minEdgeStrength      最小边缘强度，输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
		searchLineCount      搜索线数量，范围：[2，1000]
		rejectRatio          剔除异常点的比例，范围：[1，99]
		rejectDistance       剔除异常点的的距离，范围：[1，20]
		edgeWidth			 边缘宽度，范围：[1，50]
		projectionWidth      投影宽度，范围：[1，49]
		findPointType		 找点方式：0：二阶导数，1：一阶导数
		displayLineFlag      显示搜索线标志，0：不显示搜索线， 1：显示搜索线   
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetParam( SciROI *ROI,int *edgeDirection, int *edgePolarity,int *edgeType, int *minEdgeStrength, int *searchLineCount, 
			int *rejectRatio, int *rejectDistance, int *edgeWidth, int *projectionWidth, int *findPointType, bool *displayLineFlag);

		/**********************************************************************************************
		Function:    SetRegion
		Description: 设置屏蔽区域，黑色为有效区域，白色为无效区域
		Output:
		Region		 屏蔽区域
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetMask(SciRegion &Region);

		/**********************************************************************************************
		Function:           Execute
		Description:        执行算法函数。
		Input:				
		srcImage			源图像
		Output:				
		pointArray		    搜索到的点集
		effectivePoints     拟合直线的有效点
		rejectPoints		拟合直线的剔除点
	    startPoint          拟合的直线的起点
		endPoint            拟合的直线的终点
		midPoint			拟合的直线的中点
		theta               拟合的直线与X轴的夹角
		Return:             成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Execute(SciImage &srcImage, SciPointArray *pointArray, SciPointArray *effectivePoints, SciPointArray *rejectPoints, SciPoint *startPoint, SciPoint *endPoint, SciPoint *midPoint, float *theta);

	private:
		void *pVar;
	};

	/**************************************************************************************/

	class SCI_DLL_EXPORTS SciFindLine
	{
	public:
		SciFindLine();
		~SciFindLine();

	public:
		/**********************************************************************************************
		Function:    FindLine
		Description: 在输入的图像ROI中搜索符合要求的点，并将其拟合为线
		Input:      
		srcImage	         源图像
		ROI		             输入的感兴趣区域
		region				 屏蔽区域，黑色为有效区域，白色为无效区域
		edgeDirection        边缘方向：0：从上到下，1：从下到上， 2：从左到右，3：从右到左
		edgePolarity         边缘极性：0：由黑到白，1：由白到黑， 2：所有
		edgeType             边缘类型：0：第一条边，1：最后一条边，2：最佳边缘
		minEdgeStrength      边缘强度，输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
		searchLineCount      搜索线数量，范围：[2，200000]
		rejectRatio          剔除异常点比例，范围：[1，99]
		rejectDistance       剔除异常点距离，范围：[1，20]
		edgeWidth            边缘宽度，范围：[1,50]
		projectionWidth      投影宽度，范围：[1，49]
		findPointType		 找点方式：0：二阶导数，1：一阶导数
		Output:     
		pointArray		     搜索到的点集
	    effectivePoints      拟合直线的有效点
		rejectPoints		 拟合直线的剔除点
		startPoint           拟合的直线的起点
		endPoint             拟合的直线的终点
		midPoint			 拟合的直线的中点
		theta                拟合的直线与X轴的夹角
		Return:     成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long FindLine(SciImage &srcImage, SciROI &ROI, SciRegion &region, int edgeDirection, int edgePolarity, int edgeType, int minEdgeStrength,
			int searchLineCount, int rejectRatio, int rejectDistance, int edgeWidth, int projectionWidth, int findPointType, SciPointArray *pointArray, SciPointArray *effectivePoints, SciPointArray *rejectPoints,
			SciPoint *startPoint, SciPoint *endPoint, SciPoint *midPoint, float *theta);

		/**********************************************************************************************
		Function:    FindLinePoints
		Description: 在输入的图像ROI中搜索符合要求的点
		Input:
		srcImage	         源图像
		ROI		             输入的感兴趣区域
		region				 屏蔽区域，黑色为有效区域，白色为无效区域
		edgeDirection        边缘方向：0：从上到下，1：从下到上， 2：从左到右，3：从右到左
		edgePolarity         边缘极性：0：由黑到白，1：由白到黑， 2：所有
		edgeType             边缘类型：0：第一条边，1：最后一条边，2：最佳边缘
		minEdgeStrength      边缘强度，输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
		searchLineCount      搜索线数量，范围：[2，200000]
		projectionWidth      投影宽度，范围：[1，49]
		findPointType		 找点方式：0：二阶导数，1：一阶导数
		Output:
		pointArray		     搜索到的点集
		Return:     成功返回0，其他返回参见错误码。
		***********************************************************************************************/

		long FindLinePoints(SciImage &srcImage, SciROI &ROI, SciRegion &region, int edgeDirection, int edgePolarity, int edgeType, int minEdgeStrength,
			int searchLineCount, int edgeWidth, int projectionWidth, int findPointType, SciPointArray *pointArray);


		/**********************************************************************************************
		Function:      FitLine
		Description:   最小二乘法将点拟合，获得斜率
		Input:         
		pointArray	             输入的点集
		rejectRatio              剔除异常点比例，范围：[1，99]
		rejectDistance           异常点的剔除距离，范围：[1，20]
		Output:        
		lineK                    斜率
		lineB                    截距 
		Return:成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long FitLine(SciPointArray &pointArray, int rejectRatio,int rejectDistance,float *lineK,float *lineB);

		/**********************************************************************************************
		Function: FitLineByRANSAC
		Description:  利用RANSAC法将输入的点集拟合，获得斜率
		Input:        
		pointArray	                输入的点集
		rejectDistance              异常点的剔除距离，范围：[1，20]
		iterationTimes              迭代次数
		Output:        
		lineK	                    斜率
		lineB                       截距 
		Return:成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long FitLineByRANSAC(SciPointArray &pointArray, int rejectDistance , int iterationTimes, float *lineK , float *lineB);

	};

#undef SCI_DLL_EXPORTS // 为避免在其它地方产生宏重定义，这里将其undef掉
}
