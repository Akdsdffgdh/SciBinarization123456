#pragma once

#include "SciData.h"

#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciFFTDlg
	{
	public:
		SciFFTDlg(void);
		~SciFFTDlg(void);

	public:
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示对话框界面。
		Input:
			image		源图像
		Return:成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long ShowDialog(SciImage &image);

		/**********************************************************************************************
		Function: SetParam
		Description: 设置对话框界面参数。
		Input:
			passType	滤波模式，取值：0:低通滤波 1:高通滤波
			frequency	截止频率:[0,100]
		Return:成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetParam(int passType, int frequency);

		/**********************************************************************************************
		Function: GetParam
		Description: 获取对话框界面参数。
		Output:
			passType	滤波模式，取值：0:低通滤波 1:高通滤波
			frequency	截止频率:[0,100]
		Return:成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetParam(int *passType, int *frequency);

		/******************************************************************************************************************
		Function：Execute
		Description：执行函数
		Input：
			image					输入待处理图像
		Output：
			dstImage				输出处理后图像
			dstImageSpectrum		经过处理后图像的频谱图，若不想输出可设置为NULL
			dstOriginalImage		输出处理后原始灰度图像，32位浮点型
			dstRImageSpectrum		经过处理后的原始频谱图，32位浮点型，缺省值为空指针
		Return：成功返回0，其他见错误码表
		*****************************************************************************************************************/
		long Execute(SciImage &image, SciImage *dstImage, SciImage *dstImageSpectrum = NULL, SciImage* dstOriginalImage = NULL, SciImage* dstRImageSpectrum = NULL);

	private:
		void *pVar;
	};


	class SCI_DLL_EXPORTS SciFFT
	{
	public:
		SciFFT(void);
		~SciFFT(void);

	public:
		/**********************************************************************************************
		Function: FFTImageFilter
		Description: 对图像进行傅里叶变换并滤波。
		Input:
			srcImage				单通道灰度图像
			passType				滤波模式，取值：0:低通滤波 1:高通滤波
			frequency				截止频率:[0,100]
		Output:
			dstImage				单通道灰度滤波结果图像
			dstOriginalSpectrum		经过处理后图像的频谱图，若不想输出可设置为NULL
			dstOriginalImage		单通道灰度滤波后的原始图像，32位浮点型
			dstRImageSpectrum		经过处理后原始图像频谱图，32位浮点型，缺省值为空指针
		Return:成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long FFTImageFilter(SciImage &srcImage, SciImage *dstImage, SciImage * dstOriginalSpectrum,
			int passType, int frequency, SciImage* dstOriginalImage = NULL, SciImage* dstRImageSpectrum = NULL);

		/**********************************************************************************************
		Function: FFTImage
		Description:对图像进行傅里叶变换，将空间域图像转换到频谱，获得频谱数组。
		Input:
			srcImage				单通道灰度图像
		Output:
			originalSpectrum		傅里叶变换所得频谱矩阵实部、虚部数组
		Return:成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long FFTImage(SciImage &srcImage, SciImageArray* originalSpectrum);

		/**********************************************************************************************
		Function: CreateConvolImage
		Description: 创建傅里叶频谱的显示图像，用于显示傅里叶频谱。
		Input:
			originalSpectrum			傅里叶频谱，由实部和虚部组成的32位浮点型图像数组，数组长度为2；
		Output:
			dstSpectrum		            单通道8位可显示频谱灰度图像
			dstImageSpectrum		    单通道32位可显示频谱灰度图像
		Return:成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long CreateConvolImage(SciImageArray &originalSpectrum, SciImage * dstSpectrum, SciImage* dstImageSpectrum);

		/**********************************************************************************************
		Function: ConvolFilter
		Description: 对傅里叶频谱进行理想低通或者高通滤波。
		Input:
			originalSpectrum		傅里叶频谱，由实部和虚部组成的32位浮点型图像数组，数组长度为2；
			frequency				频率，取值：0-100
			passType				滤波类型，当取0时为低通滤波，取1时为高通滤波；
		Output:
			dstSpectrum	            滤波后的傅里叶频谱矩阵实部、虚部数组；
		Return:成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long ConvolFilter(SciImageArray &originalSpectrum, SciImageArray* dstSpectrum, int frequency, int passType);

		/**********************************************************************************************
		Function: IFFTImage
		Description: 对傅里叶频谱进行傅里叶逆变换，将频谱数组转换到空间域图像，图像重构。
		Input:
			originalSpectrum		傅里叶频谱，由实部和虚部组成的32位浮点型图像数组，数组长度为2；
		Output:
			dstImage				重构之后的单通道灰度图像
			dstSpectrum  			归一化后的频谱图
		Return:成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long IFFTImage(SciImageArray & originalSpectrum, SciImage *dstImage, SciImage * dstSpectrum);

		/**********************************************************************************************
		Function: FFTArrayFilter
		Description: 对一维数组进行傅里叶变换并滤波。
		Input:
			srcArray				待滤波的一维数组
			passType				滤波模式，取值：2:带通滤波 3:带阻滤波 4:不滤波
			hFrequency				高频截止:（0,100]
			lFrequency              低频截至: [0,100)
		Output:
			dstArray				滤波后的结果
			dstSpectrum		        经过变换后的频谱数组			
			dstRSpectrum		    经过滤波后频谱数组
		Return:成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long FFTArrayFilter(SciVarArray& srcArray, int passType, int lFrequency, int hFrequency, SciVarArray* dstArray,
			SciVarArray* dstSpectrum = NULL, SciVarArray* dstRSpectrum = NULL);
	};
};
