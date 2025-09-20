/*******************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:		v2.2.1605.0
Date:			2016.05.13
Description: 
				This DLL is mainly used for finding edge point(s) on a giving line.
				There is a dialog interface-ShowDialog in it.

History: 
				1.	Xiangru Zhou	2014/07/29		0.1.0			build this moudle. 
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
	class SCI_DLL_EXPORTS SciFindPointDlg
	{
	public:
		SciFindPointDlg();
		~SciFindPointDlg();

	public:
		/**********************************************************************************************
		Function:	ShowDialog
		Description:	显示对话框界面。
		Input:
					image		源图像
		Return:	成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long ShowDialog(SciImage &image);

		/**********************************************************************************************
		Function:	SetParam
		Description:	设置对话框界面参数。
		Input:      
				ROI							感兴趣区域；
				edgePolarity			边缘极性，范围：[0,2]，0：从黑到白，1：从白到黑，2：所有
				edgeType					边缘类型，范围：[0,3]，0：第一个边缘点，1：第一个和最后一个边缘点，2：最佳边缘点，3：所有边缘点
				minEdgeStrength	最小边缘强度，输入8U图像时，范围：[2，255]，输入16U图像时，范围：[2，65535]
				edgeWidth				边缘宽度，范围：[1,50]
				projectWidth			投影宽度，范围：[1,50]
		Return:	成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetParam(SciROI &ROI, int edgePolarity,int edgeType, int minEdgeStrength,int edgeWidth, int projectWidth);

		/**********************************************************************************************
		Function:	SetRegion
		Description:	设置屏蔽区域，黑色区域为有效区域，白色为无效区域
		Output:
				Region		 屏蔽区域
		Return:	成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetMask(SciRegion &Region);

		/**********************************************************************************************
		Function:	GetParam
		Description:	获取对话框界面参数。
		Output:       
				ROI							感兴趣区域；
				edgePolarity			边缘极性，范围：[0,2]，0:从黑到白，1：从白到黑，2：所有
				edgeType					边缘类型，范围：[0,3]，0：第一个边缘点，1：第一条和最后一个边缘点，2：最佳边缘点，3：所有边缘点
				minEdgeStrength	最小边缘强度，输入8U图像时，范围：[2，255]，输入16U图像时，范围：[2，65535]
				edgeWidth				边缘宽度，范围：[1,50]
				projectWidth			投影宽度，范围：[1,50]
		Return:	成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetParam(SciROI *ROI, int *edgePolarity,int *edgeType, int *minEdgeStrength, int *edgeWidth,int *projectWidth);

		/**********************************************************************************************
		Function:	Execute
		Description:	执行算法函数。
		Input:			srcImage				源图像；
		Output:		edgePoints			搜索得到的边缘点
		Return:	成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Execute(SciImage &srcImage, SciPointArray *edgePoints); 

	private:
		void *pVar;
	};

	/**************************************************************************************/

	class SCI_DLL_EXPORTS SciFindPoint
	{
	public:
		SciFindPoint();
		~SciFindPoint();

	public:
		/**********************************************************************************************
		Function:		FindPoint
		Description:	在输入的图像沿ROI(搜索线)搜索符合要求的点
		Input:        
				srcImage					源图像
				ROI							指定的搜索线    
				region						屏蔽区域，黑色区域为有效区域，白色为无效区域
				edgePolarity			边缘极性，范围：[0,2]，0：从黑到白，1：从白到黑，2：所有
				edgeType					边缘类型，范围：[0,3]，0：第一个边缘点，1：第一个和最后一个边缘点，2：最佳边缘点，3：所有边缘点
				minEdgeStrength	最小边缘强度，输入8U图像时，范围：[2，255]，输入16U图像时，范围：[2，65535]
				edgeWidth				边缘宽度，范围：[1,50]
				projectWidth			投影宽度，范围：[1,50]
		Output:
				edgePoints				搜索得到的边缘点
		Return:	成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long FindPoint(SciImage &srcImage, SciROI &ROI, SciRegion &region, int edgePolarity, int edgeType, int minEdgeStrength, int edgeWidth,
			int projectWidth, SciPointArray *edgePoints); 

		/**********************************************************************************************
		Function:    GetGradient
		Description: 获取梯度幅值
			Output:		Gradient			梯度幅值数组
		Return:	成功返回0，失败返回1。
		***********************************************************************************************/
		long GetGradient(SciVarArray *Gradient);

	private:
		void *pVar;
	};
}
