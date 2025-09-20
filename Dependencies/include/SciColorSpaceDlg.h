/**********************************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞赛视科技有限公司
Version: v3.1.1901.0
Date: 2018.11.27
Description:
The DLL is mainly used for image color space conversion.It contains a collection of
functions,e.g.GetChannelImage,CvtColor.This DLL has dialog interface-ShowConversionDlg and
more basic functions.
History:
1.Junwei Yang 2013/1/15 1.0.0 build this moudle.
2.Jieying Zhu 2016/8/06 Revised this moudle.
Separate one export class into two.
3.Quan Tang 2018.11.27 v3.1.1901.0 modified this moudle
**********************************************************************************************/
#pragma once
#include "SciData.h"

#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif
#ifdef __linux__
#undef SCI_DLL_EXPORTS
#define SCI_DLL_EXPORTS __attribute__((visibility("default")))
#endif

enum SciCvtColor
{
	SCI_BGR_TO_BGRA = 0,
	SCI_RGB_TO_RGBA = SCI_BGR_TO_BGRA,
	SCI_BGRA_TO_BGR = 1,
	SCI_RGBA_TO_RGB = SCI_BGRA_TO_BGR,
	SCI_BGR_TO_RGBA = 2,
	SCI_RGB_TO_BGRA = SCI_BGR_TO_RGBA,
	SCI_RGBA_TO_BGR = 3,
	SCI_BGRA_TO_RGB = SCI_RGBA_TO_BGR,
	SCI_BGR_TO_RGB = 4,
	SCI_RGB_TO_BGR = SCI_BGR_TO_RGB,
	SCI_BGRA_TO_RGBA = 5,
	SCI_RGBA_TO_BGRA = SCI_BGRA_TO_RGBA,
	SCI_BGR_TO_GREY = 6,
	SCI_RGB_TO_GREY = 7,
	SCI_GREY_TO_BGR = 8,
	SCI_GREY_TO_RGB = SCI_GREY_TO_BGR,
	SCI_GREY_TO_BGRA = 9,
	SCI_GREY_TO_RGBA = SCI_GREY_TO_BGRA,
	SCI_BGRA_TO_GREY = 10,
	SCI_RGBA_TO_GREY = 11,
	SCI_BGR_TO_BGR565 = 12,
	SCI_RGB_TO_BGR565 = 13,
	SCI_BGR565_TO_BGR = 14,
	SCI_BGR565_TO_RGB = 15,
	SCI_BGRA_TO_BGR565 = 16,
	SCI_RGBA_TO_BGR565 = 17,
	SCI_BGR565_TO_BGRA = 18,
	SCI_BGR565_TO_RGBA = 19,
	SCI_GREY_TO_BGR565 = 20,
	SCI_BGR565_TO_GREY = 21,
	SCI_BGR_TO_BGR555 = 22,
	SCI_RGB_TO_BGR555 = 23,
	SCI_BGR555_TO_BGR = 24,
	SCI_BGR555_TO_RGB = 25,
	SCI_BGRA_TO_BGR555 = 26,
	SCI_RGBA_TO_BGR555 = 27,
	SCI_BGR555_TO_BGRA = 28,
	SCI_BGR555_TO_RGBA = 29,
	SCI_GREY_TO_BGR555 = 30,
	SCI_BGR555_TO_GREY = 31,
	SCI_BGR_TO_XYZ = 32,
	SCI_RGB_TO_XYZ = 33,
	SCI_XYZ_TO_BGR = 34,
	SCI_XYZ_TO_RGB = 35,
	SCI_BGR_TO_YCrCb = 36,
	SCI_RGB_TO_YCrCb = 37,
	SCI_YCrCb_TO_BGR = 38,
	SCI_YCrCb_TO_RGB = 39,
	SCI_BGR_TO_HSV = 40,
	SCI_RGB_TO_HSV = 41,
	SCI_BGR_TO_Lab = 44,
	SCI_RGB_TO_Lab = 45,
	SCI_BayerBG_TO_BGR = 46,
	SCI_BayerGB_TO_BGR = 47,
	SCI_BayerRG_TO_BGR = 48,
	SCI_BayerGR_TO_BGR = 49,
	SCI_BayerBG_TO_RGB = SCI_BayerRG_TO_BGR,
	SCI_BayerGB_TO_RGB = SCI_BayerGR_TO_BGR,
	SCI_BayerRG_TO_RGB = SCI_BayerBG_TO_BGR,
	SCI_BayerGR_TO_RGB = SCI_BayerGB_TO_BGR,
	SCI_BGR_TO_Luv = 50,
	SCI_RGB_TO_Luv = 51,
	SCI_BGR_TO_HLS = 52,
	SCI_RGB_TO_HLS = 53,
	SCI_HSV_TO_BGR = 54,
	SCI_HSV_TO_RGB = 55,
	SCI_Lab_TO_BGR = 56,
	SCI_Lab_TO_RGB = 57,
	SCI_Luv_TO_BGR = 58,
	SCI_Luv_TO_RGB = 59,
	SCI_HLS_TO_BGR = 60,
	SCI_HLS_TO_RGB = 61,
	SCI_BayerBG_TO_BGR_VNG = 62,
	SCI_BayerGB_TO_BGR_VNG = 63,
	SCI_BayerRG_TO_BGR_VNG = 64,
	SCI_BayerGR_TO_BGR_VNG = 65,
	SCI_BayerBG_TO_RGB_VNG = SCI_BayerRG_TO_BGR_VNG,
	SCI_BayerGB_TO_RGB_VNG = SCI_BayerGR_TO_BGR_VNG,
	SCI_BayerRG_TO_RGB_VNG = SCI_BayerBG_TO_BGR_VNG,
	SCI_BayerGR_TO_RGB_VNG = SCI_BayerGB_TO_BGR_VNG,
	SCI_BGR_TO_HSV_FULL = 66,
	SCI_RGB_TO_HSV_FULL = 67,
	SCI_BGR_TO_HLS_FULL = 68,
	SCI_RGB_TO_HLS_FULL = 69,
	SCI_HSV_TO_BGR_FULL = 70,
	SCI_HSV_TO_RGB_FULL = 71,
	SCI_HLS_TO_BGR_FULL = 72,
	SCI_HLS_TO_RGB_FULL = 73,
	SCI_LBGR_TO_Lab = 74,
	SCI_LRGB_TO_Lab = 75,
	SCI_LBGR_TO_Luv = 76,
	SCI_LRGB_TO_Luv = 77,
	SCI_Lab_TO_LBGR = 78,
	SCI_Lab_TO_LRGB = 79,
	SCI_Luv_TO_LBGR = 80,
	SCI_Luv_TO_LRGB = 81,
	SCI_BGR_TO_YUV = 82,
	SCI_RGB_TO_YUV = 83,
	SCI_YUV_TO_BGR = 84,
	SCI_YUV_TO_RGB = 85,
	SCI_BayerBG_TO_GREY = 86,
	SCI_BayerGB_TO_GREY = 87,
	SCI_BayerRG_TO_GREY = 88,
	SCI_BayerGR_TO_GREY = 89,
	SCI_YUV420i_TO_RGB = 90,
	SCI_YUV420i_TO_BGR = 91,
	SCI_YUV420sp_TO_RGB = 92,
	SCI_YUV420sp_TO_BGR = 93,
	SCI_BGR_TO_HSI = 94,
	SCI_HSI_TO_BGR = 95,

	SCI_COLORSCIT_MAX = 100
};

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciColorSpaceDlg
	{
	public:
		SciColorSpaceDlg();
		virtual ~SciColorSpaceDlg();

	public:
		/****************************************************************************************************
		Function:ShowDialog
		Description:显示提取颜色模型平面的对话框界面。
		Input:
		image	彩色源图
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long ShowDialog(SciImage &image);

		/****************************************************************************************************
		Function:SetParam
		Description:设置界面参数。
		Input:
		cvtPlane	颜色模型平面,cvtPlane取值：0:"Red Plane"; 1:"Green Plane"; 2:"Blue Plane"; 3:"FromRGB"
					4:"HSL Hue Plane"; 5:"HSL Saturation Plane"; 6:"HSL Luminance Plane";
					7:"HSV Hue Plane"; 8:"HSV Saturation Plane"; 9:"HSV Value Plane"; 
					10:"HSI Hue Plane"; 11:"HSI Saturation Plane";12:"HSI Intensity Plane"
					13:"HLS Plane"; 14:"HSV Plane"; 15:"HSI Plane"
		cr			红色通道比例，取值范围[-1000,1000]，cvtPlane取值为3时有效
		cg			绿色通道比例，取值范围[-1000,1000]，cvtPlane取值为3时有效
		cb			蓝色通道比例，取值范围[-1000,1000]，cvtPlane取值为3时有效
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long SetParam(int cvtPlane, float cr = 0.114, float cg = 0.587, float cb = 0.299);

		/****************************************************************************************************
		Function:GetParam
		Description:获取界面参数。
		Output:
		cvtPlane	颜色模型平面,cvtPlane取值：0:"Red Plane"; 1:"Green Plane"; 2:"Blue Plane"; 3:"FromRGB"
					4:"HSL Hue Plane"; 5:"HSL Saturation Plane"; 6:"HSL Luminance Plane";
					7:"HSV Hue Plane"; 8:"HSV Saturation Plane"; 9:"HSV Value Plane"; 
					10:"HSI Hue Plane"; 11:"HSI Saturation Plane";12:"HSI Intensity Plane"
					13:"HLS Plane"; 14:"HSV Plane"; 15:"HSI Plane"
		cr			红色通道比例，cvtPlane取值为3时有效
		cg			绿色通道比例，cvtPlane取值为3时有效
		cb			蓝色通道比例，cvtPlane取值为3时有效
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long GetParam(int *cvtPlane, float *cr = NULL, float *cg = NULL, float *cb = NULL);

		/****************************************************************************************************
		Function:Execute
		Description:提取彩色通道图像
		Input:
		srcImage	3通道彩色图像
		Output:
		dstImage	指定彩色平面图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long Execute(SciImage &srcImage, SciImage *dstImage);

	private:
		void *pVar;
	};



	class SCI_DLL_EXPORTS SciColorSpace
	{

	public:
		SciColorSpace();
		~SciColorSpace();

		/****************************************************************************************************
		Function:ExtractColorPlane
		Description:提取指定的色彩空间平面图像。
		Input:
		srcImage	RGB色彩空间的源图
		cvtPlane	颜色模型平面,cvtPlane取值：0:"Red Plane"; 1:"Green Plane"; 2:"Blue Plane"; 3:"FromRGB"
					4:"HSL Hue Plane"; 5:"HSL Saturation Plane"; 6:"HSL Luminance Plane";
					7:"HSV Hue Plane"; 8:"HSV Saturation Plane"; 9:"HSV Value Plane"; 
					10:"HSI Hue Plane"; 11:"HSI Saturation Plane";12:"HSI Intensity Plane"
					13:"HLS Plane"; 14:"HSV Plane"; 15:"HSI Plane"
		cr			红色通道比例，取值范围[-1000,1000]，cvtPlane取值为3时有效
		cg			绿色通道比例，取值范围[-1000,1000]，cvtPlane取值为3时有效
		cb			蓝色通道比例，取值范围[-1000,1000]，cvtPlane取值为3时有效
		Output:
		dstImage	指定色彩空间平面图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long ExtractColorPlane(SciImage &srcImage, SciImage *dstImage, int cvtPlane, float cr = 0.299, float cg = 0.587, float cb = 0.114);

		/****************************************************************************************************
		Function:GetChannelImage
		Description:从多通道图像中获取单个通道的灰度图像。
		Input:
		srcImage	源图像
		channel		指定通道
		Output:
		dstImage	指定通道的灰度图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long GetChannelImage(SciImage &srcImage, SciImage *dstImage, int channel);

		/****************************************************************************************************
		Function:Compose3
		Description: 将3幅单通道灰度图像组合成1幅3通道彩色图像。
		Input:
		srcImage1	单通道灰度图像
		srcImage2	单通道灰度图像
		srcImage3	单通道灰度图像
		Output:
		dstImage	3通道彩色图像，第一通道值为srcImage1的灰度值，第二通道值值为srcImage2的灰度值，
		第三通道值值为srcImage3的灰度值
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long Compose3(SciImage &srcImage1, SciImage &srcImage2, SciImage &srcImage3, SciImage *dstImage);

		/****************************************************************************************************
		Function:Decompose3
		Description: 将1幅3通道彩色图像分解成3幅单通道灰度图像。
		Input:
		srcImage	3通道彩色源图
		Output:
		dstImage1	单通道灰度图像，灰度值为srcImage第一通道的值
		dstImage2	单通道灰度图像，灰度值为srcImage第二通道的值
		dstImage3	单通道灰度图像，灰度值为srcImage第三通道的值
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long Decompose3(SciImage &srcImage, SciImage *dstImage1, SciImage *dstImage2, SciImage *dstImage3);

		/****************************************************************************************************
		Function:Compose4
		Description:将4幅单通道灰度图像组合成1幅4通道图像。
		Input:
		srcImage1	单通道灰度图像
		srcImage2	单通道灰度图像
		srcImage3	单通道灰度图像
		srcImage4	单通道灰度图像
		Output:
		dstImage	4通道图像，第一通道值为srcImage1的灰度值，第二通道值值为srcImage2的灰度值，
		第三通道值值为srcImage3的灰度值，第四通道值值为srcImage4的灰度值
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long Compose4(SciImage &srcImage1, SciImage &srcImage2, SciImage &srcImage3, SciImage &srcImage4, SciImage *dstImage);

		/****************************************************************************************************
		Function:Decompose4
		Description:将1幅4通道图像分解成4幅单通道灰度图像。
		Input:
		srcImage	4通道图像
		Output:
		dstImage1	单通道灰度图像，灰度值为srcImage第一通道的值
		dstImage2	单通道灰度图像，灰度值为srcImage第二通道的值
		dstImage3	单通道灰度图像，灰度值为srcImage第三通道的值
		dstImage4	单通道灰度图像，灰度值为srcImage第四通道的值
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long Decompose4(SciImage &srcImage, SciImage *dstImage1, SciImage *dstImage2, SciImage *dstImage3, SciImage *dstImage4);

		/****************************************************************************************************
		Function:CvtColorSpace
		Description:将图像从一个色彩空间到另一个色彩空间。
		Input:
		srcImage	3通道源图
		colorCode	转换模式,取枚举SciCvtColor值。
		Output:
		dstImage	3通道图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long CvtColorSpace(SciImage &srcImage, SciImage *dstImage, int colorCode);

		private:
			void* pVar;
	};
}