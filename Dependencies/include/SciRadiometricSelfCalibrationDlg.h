#ifndef SCIRADIOMETRICSELFCALIBRATIONDLG_H
#define SCIRADIOMETRICSELFCALIBRATIONDLG_H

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
	class SCI_DLL_EXPORTS SciRadiometricSelfCalibrationDlg
	{
	public:
		SciRadiometricSelfCalibrationDlg();
		~SciRadiometricSelfCalibrationDlg();


		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示算子界面
		Input:
		name		标定工程(*.rcal文件)路径，如果name为空，则不加载文件
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciVar &name);

		/*********************************************************************************************
		Function：GetParam
		Description：获取标定文件路径
		Input：
		name		标定工程(*.rcal文件)路径
		Return：成功为0，错误参照错误码
		**********************************************************************************************/
		long GetParam(SciVar *name);

		/*********************************************************************************************
		Function：Execute
		Description：执行标定工程，获取标定ini文件
		Input：
		name		标定工程(*.rcal文件)路径
		Return：成功为0，错误参照错误码
		**********************************************************************************************/
		long Execute(SciVar &name);


	private:
		void* pVar;
	};


	class SCI_DLL_EXPORTS SciRadiometricSelfCalibration
	{
	public:
		SciRadiometricSelfCalibration();
		~SciRadiometricSelfCalibration();

		/***************************************************************************************************************************************************************************************************
		Function: RadiometricSelfCalibration
		Description: 利用输入的所有图像进行相机辐射自标定
		Input:
		srcImages              源图像数组
		ROI                    感兴趣区域
		exposureRatios		   曝光比率
		kernelSize			   滤波系数，范围为[1,7]
		polynomialDegree	   多项式次数
		Output：
		curves			       多项式系数
		adjustExposureRatios   标定曝光比率
		Return: 成功返回0，其他返回值见错误码
		***************************************************************************************************************************************************************************************************/
		long RadiometricSelfCalibration(SciImageArray &srcImages, SciROI &ROI, SciVarArray &exposureRatios, int kernelSize, int polynomialDegree, Sci2DVarArray *curves, Sci2DVarArray *adjustExposureRatios);

		/***************************************************************************************************************************************************************************************************
		Function: AdjustImage
		Description: 利用辐射自标定的结果对输入图像进行灰度校正
		Input:
		srcImage               输入图像
		curves			       多项式系数，数组长度与输入图像通道数一致
		Output：
		dstImage			   输出图像
		Return: 成功返回0，其他返回值见错误码
		***************************************************************************************************************************************************************************************************/
		long AdjustImage(SciImage &srcImage, SciImage *dstImage, Sci2DVarArray &curves);

		/***************************************************************************************************************************************************************************************************
		Function: CombineImages
		Description: 利用辐射自标定的结果对输入图像数组进行融合，合成一幅最优图像
		Input:
		srcImages              源图像数组
		adjustExposureRatios   标定曝光比率，数组长度与输入图像通道数一致
		curves			       多项式系数，数组长度与输入图像通道数一致
		Output：		
		dstImage			   输出图像
		Return: 成功返回0，其他返回值见错误码
		***************************************************************************************************************************************************************************************************/
		long CombineImages(SciImageArray &srcImages, SciImage *dstImage, Sci2DVarArray &adjustExposureRatios, Sci2DVarArray &curves);
	private:

	};
}
#endif // SCIRADIOMETRICSELFCALIBRATIONDLG_H
