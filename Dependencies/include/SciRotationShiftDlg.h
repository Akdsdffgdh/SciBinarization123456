/*************************************************
Copyright (C), 2016 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:	v2.2.1605.0
Date:		2016.04.26
Description:
对图像进行旋转和平移
History:
v2.2.1605.0
1、添加错误码：假如第一个参数输入错误，例如超出范围则返回错误码 SCI_ERR_INPARA_1
2、添加标题图标。
3、拆分成算法类和界面类。

Shan Mao 2016/04/26 v2.2.1605.0   build this model .
*************************************************/

#pragma once
#ifndef NULL
#ifdef __cplusplus
#define NULL    0
#else
#define NULL    ((void *)0)
#endif
#endif

#include "SciData.h"

namespace SCIMV
{
#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

	class SCI_DLL_EXPORTS SciRotationShiftDlg
	{
	public:
		SciRotationShiftDlg(void);
		virtual ~SciRotationShiftDlg(void);

	public:
		/****************************************************************************************************
		Function:ShowDialog
		Description:显示旋转图像的对话框界面。
		Input:
			image
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long ShowDialog(SciImage &image);

		/****************************************************************************************************
		Function:SetParam
		Description:设置界面参数。
		Input:
			angle	       角度
			isChangeSize   是否改变结果图像的尺寸
			xOffset		   X轴偏移量
			yOffset		   Y轴偏移量
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long SetParam(double angle, bool isChangeSize, int xOffset, int yOffset);

		/****************************************************************************************************
		Function:GetParam
		Description:获取界面参数。
		Output:
			angle	        角度
			isChangeSize   是否改变结果图像的尺寸
			xOffset		   X轴偏移量
			yOffset		   Y轴偏移量
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long GetParam(double *angle, bool *isChangeSize, int *xOffset, int *yOffset);

		/****************************************************************************************************
		Function:Execute
		Description:执行函数。
		Input:
			srcImage     待处理图像
		Output:
			dstImage	目标图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long Execute(SciImage &srcImage, SciImage *dstImage);

	private:
		void *pVar;
	};

	class SCI_DLL_EXPORTS SciRotationShift
	{
	public:
		SciRotationShift(void);
		~SciRotationShift(void);

		/****************************************************************************************************
		Function:RotateShift
		功能:对整个图像进行任意角度的旋转，旋转中心：源图像的中心；旋转单位：度；
		旋转方向：逆时针方向。旋转时超出边界部分可通过平移找回，以屏幕显示坐标系为基准，xOffset为正数，图像右移；
		xOffset为负数，图像左移。yOffset为正数，图像下移；yOffset为负数，图像上移。
		Input:
			srcImage	    源图像
			angle		    旋转角度
			isChangeSize   是否改变结果图像的尺寸
			xOffset		   X轴偏移量
			yOffset		   Y轴偏移量
		Output:
			dstImage	   目标图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long RotateShift(SciImage &srcImage, SciImage *dstImage, double angle, bool isChangeSize, int xOffset, int yOffset);

	};


}

