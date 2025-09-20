/*******************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:		v2.2.1605.0
Date:			2016.05.13
Description: 
				This DLL is mainly used to check dimension with a caliper gauge  in the region of interest.It has 
				a dialog interface-ShowDialog.

History: 
				1.	Huihui Wu		2013/12/21		1.0.0			build this moudle. 
				2.	Xiangru Zhou	2016/05/13		v2.2.1605.0		change the interface
				3.  Ling  Cao       2016/06/21      v2.2.1605.0     change the interface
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
	class SCI_DLL_EXPORTS SciCaliperDlg
	{
	public:
		SciCaliperDlg();
		~SciCaliperDlg();

	public:
		/********************************************************************************************************************************
		Function:		 ShowDialog
		Description:	显示参数界面
		Input:
				image     输入图像
		Return:	成功返回0，其他返回参见错误码。
		********************************************************************************************************************************/
		long ShowDialog(SciImage &image);

		/****************************************************************************************************************************
		Function:	SetParam
		Description:	 设置界面参数
		Input:
				ROI											感兴趣区域
				region										屏蔽区域；黑色为有效区域，白色为无效区域
		第一条边参数：
				firstEdgeDirection					边缘方向；0：从上到下，1：从下到上，2：从左到右，3：从右到左，
				firstEdgePolarity					边缘极性；0：从黑到白，1：从白到黑，2：所有
				firstEdgeNum							边缘序号；取值范围[1,10]
				firstMinEdgeStrength				边缘强度；输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
				firstSearchLineCount				搜索线数量；[2,100000]
				firstRejectRatio						剔除比例；[1,99]
				firstRejectDistance					剔除距离；[1,20]
				firstEdgeWidth						边缘宽度；[1,50]	
				firstProjectionWidth				投影宽度；[1,49]

		第二条边参数：
				secondEdgeDirection				边缘方向；0：从上到下，1：从下到上，2：从左到右，3：从右到左，
				secondEdgePolarity				边缘极性；0：从黑到白，1：从白到黑，2：所有
				secondEdgeNum					边缘序号；取值范围[1,10]
				secondMinEdgeStrength		边缘强度；输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
				secondSearchLineCount		搜索线数量；[2,100000]
				secondRejectRatio					剔除比例；[1,99]
				secondRejectDistance			剔除距离；[1,20]
				secondEdgeWidth					边缘宽度；[1,50]
				secondProjectionWidth			投影宽度；[1,49]
				maxLimtAngle						两条边夹角最大限制；[0,90]
		Return:	成功返回0，其他返回参见错误码。
		*******************************************************************************************************************************/
		long SetParam(SciROI &ROI, SciRegion &region, int firstEdgeDirection, int firstEdgePolarity, int firstEdgeNum, int firstMinEdgeStrength,
			int firstSearchLineCount, int firstRejectRatio, int firstRejectDistance,int firstEdgeWidth, int firstProjectionWidth, 
			int secondEdgeDirection, int secondEdgePolarity, int secondEdgeNum, int secondMinEdgeStrength, int secondSearchLineCount,
			int secondRejectRatio, int secondRejectDistance, int secondEdgeWidth, int secondProjectionWidth, float maxLimtAngle);

		/****************************************************************************************************************************
		Function:    GetParam
		Description: 获取对话框界面参数。
		Input:
				ROI											感兴趣区域
				region										屏蔽区域；黑色为有效区域，白色为无效区域
		第一条边参数：
				firstEdgeDirection					边缘方向；0：从上到下，1：从下到上，2：从左到右，3：从右到左，
				firstEdgePolarity					边缘极性；0：从黑到白，1：从白到黑，2：所有
				firstEdgeNum							边缘序号；取值范围[1,10]
				firstMinEdgeStrength				边缘强度；输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
				firstSearchLineCount				搜索线数量；[2,100000]
				firstRejectRatio						剔除比例；[1,99]
				firstRejectDistance					剔除距离；[1,20]
				firstEdgeWidth						边缘宽度；[1,50]
				firstProjectionWidth				投影宽度；[1,49]
		第二条边参数：
				secondEdgeDirection				边缘方向；0：从上到下，1：从下到上，2：从左到右，3：从右到左，
				secondEdgePolarity				边缘极性；0：从黑到白，1：从白到黑，2：所有
				secondEdgeNum					边缘序号；取值范围[1,10]
				secondMinEdgeStrength		边缘强度；输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
				secondSearchLineCount		搜索线数量；[2,100000]
				secondRejectRatio					剔除比例；[1,99]
				secondRejectDistance			剔除距离；[1,20]
				secondEdgeWidth					边缘宽度；[1,50]
				secondProjectionWidth			投影宽度；[1,49]
				maxLimtAngle						两条边夹角最大限制；[0,90]
		Return:	成功返回0，其他返回参见错误码。
		*******************************************************************************************************************************/
		long GetParam(SciROI *ROI, SciRegion *region, int *firstEdgeDirection, int *firstEdgePolarity, int *firstEdgeNum, int *firstMinEdgeStrength,
			int *firstSearchLineCount, int *firstRejectRatio, int *firstRejectDistance,int *firstEdgeWidth, int *firstProjectionWidth, 
			int *secondEdgeDirection, int *secondEdgePolarity, int *secondEdgeNum, int *secondMinEdgeStrength, int *secondSearchLineCount,
			int *secondRejectRatio, int *secondRejectDistance, int *secondEdgeWidth, int *secondProjectionWidth, float *maxLimtAngle);

		/**********************************************************************************************
		Function:           Execute
		Description:        执行算法函数。
		Input:
				image				源图像；
		Output:
		卡尺结果：
				caliperWidth						卡尺宽度；
				realAngle							两条边实际夹角
				第一条边参数：
				firstEdgeLinePoints			直线的端点；firstEdgeLinePoints[0]，firstEdgeLinePoints[1]
				firstEdgePoints					边缘上的所有点
				firstEffectEdgePoints		边缘上的有效点
				firstRejectEdgePoints		边缘上的无效点
				第二条边参数：
				secondEdgeLinePoints		直线的端点；secondEdgeLinePoints[0]，secondEdgeLinePoints[1]
				secondEdgePoints				边缘上的所有点
				secondEffectEdgePoints	边缘上的有效点
				secondRejectEdgePoints	边缘上的无效点
				firstEdgeProfile					第一条边边缘强度剖面
				secondEdgeProfile				第二条边边缘强度剖面
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Execute(SciImage &image, float *caliperWidth, float *realAngle, SciPointArray *firstEdgeLinePoints, SciPointArray *firstEdgePoints, SciPointArray *firstEffectEdgePoints, 
			SciPointArray *firstRejectEdgePoints, SciPointArray *secondEdgeLinePoints, SciPointArray *secondEdgePoints,
			SciPointArray *secondEffectEdgePoints, SciPointArray *secondRejectEdgePoints, SciVarArray *firstEdgeProfile=NULL, SciVarArray *secondEdgeProfile=NULL);

	private:
		void *pVar;
	};
	class SCI_DLL_EXPORTS SciCaliper
	{

	public:
		SciCaliper();
		~SciCaliper();
	public:
		/**********************************************************************************************
		Function:		FindEdgeLine
		Description: 在输入的图像ROI中搜索符合要求的点，并将其拟合成一条直线
		Input:
		image						源图像
		ROI							输入的感兴趣区域
		region						屏蔽区域；黑色为有效区域，白色为无效区域
		edgeDirection			边缘方向；0：从上到下，1：从下到上，2：从左到右，3：从右到左，
		edgePolarity			边缘极性；0：从黑到白，1：从白到黑，2：所有
		edgeNum				边缘序号；取值范围[1,10]
		minEdgeStrength	边缘强度；输入8U图像时，取值范围[2，255]，输入16U图像时，取值范围[2，65535]
		searchLineCount	搜索线数量；[2,100000]
		rejectRatio				剔除比例；[1,99]
		rejectDistance			剔除距离；[1,20]
		edgeWidth				边缘宽度；[1,50]
		projectWidth			投影宽度；[1,49]
		Output:
		edgeLinePoints		直线的端点；edgeLinePoints[0]，edgeLinePoints[1]
		edgePoints				边缘上的所有点
		effectEdgePoints	边缘上的有效点
		rejectEdgePoints	边缘上的无效点
		edgeProfile				边缘强度剖面
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long FindEdgeLine(SciImage &image, SciROI &ROI, SciRegion &region, int edgeDirection, int edgePolarity, int edgeNum, int minEdgeStrength,
			int searchLineCount, int rejectRatio, int rejectDistance, int edgeWidth, int projectWidth, SciPointArray *edgeLinePoints, SciPointArray *edgePoints,
			SciPointArray *effectEdgePoints, SciPointArray *rejectEdgePoints, SciVarArray *edgeProfile=NULL);
		/**********************************************************************************************
		Function:    Caliper
		Description: 输入两条线段，形成卡尺
		Input:
		FirstEdgeLinePoints			第一条边的端点 FirstEdgeLinePoints[0]， FirstEdgeLinePoints[1]
		SecondEdgeLinePoints		第二条边的端点 SecondEdgeLinePoints[0]， SecondEdgeLinePoints[1]
		maxLimtAngle					两条边夹角最大限制[0,90]
		Output:
		caliperWidth						卡尺宽度；
		realAngle							两条边实际夹角
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Caliper(SciPointArray &FirstEdgeLinePoints, SciPointArray &SecondEdgeLinePoints, float maxLimtAngle, float *caliperWidth, float *realAngle);

	private:
		void *pVar;
	};

#undef SCI_DLL_EXPORTS // 为避免在其它地方产生宏重定义，这里将其undef掉
}