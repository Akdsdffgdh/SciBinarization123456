#pragma once
#include "Sci3DData.h"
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
/*
3D图像旋转的需要注意的问题：
旋转后的深度图像分辨率X,Y：
1）XY分辨率相同，旋转后分辨率保持不变
2）XY分辨率不同，输入特殊角度（90°的倍数，如90°、180°、270°）直接进行旋转，XY分辨率对调或者不变
3) XY分辨率不同，输入一般角度，先进行插值获得分辨率相等的新图，后对此插值图进行旋转。不保持图像大小输出插值图的旋转结果；保持图像大小时，从插值图旋转结果图的中心截取与原图等宽高的大小作为输出。
2.旋转后的深度图像存在插值情况，一般不能再直接转回点云数据；
3.旋转后的深度图像进行相关测量会不可避免的存在误差；
*/
namespace SCIMV
{

	class SCI_DLL_EXPORTS SciRangeImageRotateDlg
	{
    public:
		SciRangeImageRotateDlg();
		~SciRangeImageRotateDlg();
		/****************************************************************************
		Function:ShowDialog
		Description:显示对话框。
		Input:
		-srcRangeImage					输入深度图,支持全部类型
		Return:正确返回0，其他返回参见错误码。
		****************************************************************************/
		long ShowDialog(SciRangeImage& srcRangeImage);
		/****************************************************************************
		Function:SetParam
		Description:设置参数。
		Input:
		-offSetX						X偏移
		-offSetY						y偏移
		-nAngle							旋转角度
		-method							插值方法：0，最近邻；1，双线性
		-RetainImage					true:图像尺寸为旋转后原图/插值图的外接矩形宽高  false:图像尺寸为原图宽高
		Return:正确返回0，其他返回参见错误码。
		****************************************************************************/
		long SetParam(double offSetX, double offSetY, double nAngle, int method, bool RetainImage);
		/****************************************************************************
		Function:GetParam
		Description:获取参数。
		Output:
		-offSetX						X偏移，默认为0
		-offSetY						y偏移，默认为0
		-nAngle							角度，默认为0
		-method							插值方法：0，最近邻，1，双线性；默认为0
		-RetainImage					true:图像尺寸为旋转后原图/插值图的外接矩形宽高  false:图像尺寸为原图宽高
		Return:正确返回0，其他返回参见错误码。
		****************************************************************************/
		long GetParam(double *offSetX, double *offSetY, double *nAngle, int *method, bool *RetainImage);
		/****************************************************************************
		Function:Execute
		Description:执行函数。
		Input:
		srcRangeImage:				输入深度图，类型与输入深度图相同
		Output:
		dstRangeImage				输出深度图，类型与输入深度图相同
		Return:正确返回0，其他返回参见错误码。
		****************************************************************************/
		long Execute(SciRangeImage& srcRangeImage, SciRangeImage *dstRangeImage);
	private:
		void* pVar;
		
	};

	class SCI_DLL_EXPORTS SciRangeImageRotate
	{
	public:
		SciRangeImageRotate();
		~SciRangeImageRotate();
		/****************************************************************************
		Function: RangeImageRotate
		Description:图像旋转。
		Input:
		-srcRangeImage					输入深度图，支持所有类型，输入输出允许同名
		-offSetX						X方向移动距离
		-offSetY						Y方向移动距离
		-nAngle							逆时针旋转角度
		-method							0: 最近邻插值 1: 线性插值; 其它插值方法暂时不支持
		-RetainImage					true:图像尺寸为旋转后原图/插值图的外接矩形宽高  false:图像尺寸为原图宽高
		Output:
		dstRangeImage					旋转后的深度图，类型与输入深度图相同
		Return:正确返回0，其他返回参见错误码。
		****************************************************************************/
		long RangeImageRotate(SciRangeImage& srcRangeImage, SciRangeImage *dstRangeImage, double offSetX, double offSetY, double nAngle, int method, bool RetainImage = true);
	private:
		void* pData;
	};


}

