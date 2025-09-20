#ifndef SCIPHOTOMETRICSTEREO_H
#define SCIPHOTOMETRICSTEREO_H

#include "SciData.h"
#include "Sci3DData.h"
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
	class SCI_DLL_EXPORTS SciPhotometricStereoDlg
	{
	public:
		SciPhotometricStereoDlg();
		~SciPhotometricStereoDlg();


		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示光度立体算子界面
		Input:
		images					所有输入的图像数组
		imageNames				所有输入的图像名称数组
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciImageArray &images, SciVarArray &imageNames);

		/*******************************************************************************************************************************************************************
		Function: SetParam
		Description: 设置光度立体算子参数
		Input:
		selectedImageNames	  选择的参与光度立体计算的图像名称数组
		ROI                   感兴趣区域
		isCalibrateLights	  是否标定光源
		resultType			  重构特征类型，0表示反照率，1表示高度，2表示曲率。
		calibrationFilePath	  标定文件（*.ini文件）路径
		curvatureType		  曲率类型，0表示高斯曲率，1表示平均曲率
		convertType			  转换类型，0表示不作处理直接转换，1表示屏蔽正值后转换，2表示屏蔽负值后转换
		kernelSize			  滤波核大小，范围为[3,99]内的奇数
		isConvertResult		  是否将结果图像转换为[0,255]之间的数
		Return: 成功返回0，其他返回值见错误码
		*******************************************************************************************************************************************************************/
		long SetParam(SciROI &ROI, SciVarArray &selectedImageNames, bool isCalibrateLights, SciVar &calibrationFilePath, int resultType, int curvatureType, int convertType, int kernelSize, bool isConvertResult);

		/**********************************************************************************************************************************************************************
		Function：GetParam
		Description：获取光度立体算子对话框参数
		Output：
		selectedImageNames		   选择的参与光度立体计算的图像名称数组
		ROI                        感兴趣区域
		isCalibrateLights		   是否标定光源
		resultType				   重构特征类型，0表示反照率，1表示高度，2表示曲率。
		calibrationFilePath		   标定文件（*.ini文件）路径
		curvatureType			   曲率类型，0表示高斯曲率，1表示平均曲率
		convertType				   转换类型，0表示不作处理直接转换，1表示屏蔽正值后转换，2表示屏蔽负值后转换
		kernelSize				   滤波核大小，范围为[3,99]内的奇数
		isConvertResult			   是否将结果图像转换为[0,255]之间的数
		Return：成功返回0，其他见错误码表
		***********************************************************************************************************************************************************************/
		long GetParam(SciROI *ROI, SciVarArray *selectedImageNames, bool *isCalibrateLights, SciVar *calibrationFilePath, int *resultType, int *curvatureType, int *convertType, int *kernelSize, bool *isConvertResult);

		/**************************************************************************************************************************************************************************************
		Function: Execute
		Description: 执行函数，根据设置的参数值对输入的图像数组进行光度立体计算
		Input:
		images					所有输入的图像数组
		imageNames				所有输入的图像名称数组
		Output:
		dstImage				输出结果图像，SetParam函数中resultType为0时输出反照率图，1输出高度图，2输出曲率图。
		Return: 成功返回0，其他返回值见错误码。
		****************************************************************************************************************************************************************************************/
		long Execute(SciImageArray &images, SciRangeImage *dstRangeImage, SciVarArray &imageNames);

		/**************************************************************************************************************************************************************************************
		Function: ConvertRangeImageToImage8U
		Description: 将结果深度图像转换为8U类型的图像
		Input:
		dstRangeImage			结果深度图像,支持32F,64F
		Output:
		image8U					转换后的8U图像
		Return: 成功返回0，其他返回值见错误码。
		****************************************************************************************************************************************************************************************/
		long ConvertDstRangeImageToImage8U(SciRangeImage &dstRangeImage, SciImage *image8U);
	private:
		void* pVar;

	};

	class SCI_DLL_EXPORTS SciPhotometricStereo
	{
	public:
		SciPhotometricStereo();
		~SciPhotometricStereo();

		/***************************************************************************************************************************************************************************************************
		Function: GetMatrix
		Description: 加载光源标定文件转换成光源方向矩阵
		Input:
		calibrationFilePath		标定文件（*.ini文件）路径
		Output：
		lightMatrix				f*3大小的光源方向矩阵，f为光源个数
		Return: 成功返回0，其他返回值见错误码
		***************************************************************************************************************************************************************************************************/
		long GetMatrix(SciVar &calibrationFilePath, SciMatrix *lightMatrix);

		/***************************************************************************************************************************************************************************************************
		Function: PhotometricStereo
		Description: 将输入的所有图像按规律转换一个图像数据矩阵，根据输入的光源单位向量，根据朗伯定理求出物体表面梯度、反照率与高度
		Input:
		srcImages              源图像数组
		ROI                    感兴趣区域
		lightMatrix			   f*3大小的光源方向矩阵，f为光源个数
		Output：
		albedo			       反照率图
		depth				   高度图
		Return: 成功返回0，其他返回值见错误码
		***************************************************************************************************************************************************************************************************/
		long PhotometricStereo(SciImageArray &srcImages, SciROI &ROI, SciMatrix &lightMatrix, SciRangeImage *albedo = NULL, SciRangeImage *depth = NULL);

		/**************************************************************************************************************************************************************************************
		Function: UncalibratedPhotometricStereo
		Description: 将输入的所有图像按规律转换一个图像数据矩阵，通过计算图像数据矩阵的奇异值分解，获得物体表面梯度、反照率	与高度	
		Input:
		srcImages              源图像数组
		ROI                    感兴趣区域
		Output：
		albedo			       反照率图
		Return: 成功返回0，其他返回值见错误码
		***************************************************************************************************************************************************************************************/
		long UncalibratedPhotometricStereo(SciImageArray &srcImages, SciROI &ROI, SciRangeImage *albedo = NULL, SciRangeImage *depth = NULL);

		/*****************************************************************************************************************
		Function: CalculateCurvature
		Description: 根据PhotometricStereo函数或者UncalibratedPhotometricStereo计算的梯度矩阵,求出物体表面的高斯曲率矩阵或平均曲率矩阵
					 （需与PhotometricStereo或UncalibratedPhotometricStereo结合使用）
		Input:
		curvatureType          曲率类型，0表示高斯曲率，1表示平均曲率
		kernelSize			   滤波核大小，范围为[3,99]内的奇数		
		Output：
		curvature		       输出曲率图
		Return: 成功返回0，其他返回值见错误码
		******************************************************************************************************************/
		long CalculateCurvature(SciRangeImage *curvature, int curvatureType, int kernelSize);


		/**************************************************************************************************************************************************************************************
		Function: ConvertRangeImageToImage8U
		Description: 将浮点型图像转换为8U类型的图像
		Input:
		imageFloat				浮点型图像
		convertType				转换类型，0表示不作处理直接转换，1表示屏蔽正值后转换，2表示屏蔽负值后转换
		Output:
		image8U					转换后的8U图像
		Return: 成功返回0，其他返回值见错误码。
		****************************************************************************************************************************************************************************************/
		long ConvertRangeImageToImage8U(SciRangeImage &rangeImage, SciImage *image8U, int convertType);

	private:
		void* pVar;
	};
}
#endif // SCIPHOTOMETRICSTEREO_H
