/*******************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:		v2.2.1605.0
Date:			2016.05.13
Description:
This DLL is mainly used for two-dimensional code recognition.Two-dimensional
code types are identifiable QR code,Data Matrix and PDF417.

History:
1.	Junwei Yang		2013/05/28		1.0.0			build this moudle.
2.	Xiangru Zhou	2016/05/13		v2.2.1605.0		change the interface.
3.  Huang Wei       2018/05/07      v2.2.1703.0     optimize DM Location and decoding
4.  Huang Wei       2018/11/27		V3.1.1901.0     add 15415 print quality test
5.  Huang Wei       2020/02/22		V3.1.2010.0     add 29158 print quality test
********************************************************************************/

#pragma once
#include "SciData.h"

namespace SCIMV
{
#ifdef SCI_DLL_EXPORTS
#undef SCI_DLL_EXPORTS
#endif
#define SCI_DLL_EXPORTS __declspec(dllexport)

	class SCI_DLL_EXPORTS SciMatrixCodeDlg
	{
	public:
		SciMatrixCodeDlg();
		~SciMatrixCodeDlg();
	public:
		/****************************************************************************************************
		Function: ShowDialog
		Description: 显示二维码的对话框界面。
		Input:
		image	源图
		Return: 正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long ShowDialog(SciImage &image);

		/****************************************************************************************************
		Function: SetParam
		Description: 设置界面参数。
		Input:
			ROI			    正矩形或斜矩形ROI、Mask
			codeType	    二维码类型，1表示Data Matrix,2表示QR Code码，3表示PDF417码
			polarity	    极性(QR,DM,PDF417)，0表示自动，1表示深色符号浅色背景，2表示浅色符号深色背景			
			dmStyle		    样式(DM)，范围：[-3,29],-3为长方形自动，-2为正方形自动，-1为形状自动
			dmMinSize		最小模块像素宽度(DM)，范围：[1-100]
			dmMaxSize		最大模块像素宽度(DM)，范围：[2-100]
			dmMinContrast   最小对比度，范围：[1-255]
			qrModeType      模式（QR），0表示自动, 1表示model 1，2表示model 2			
			qrVersion		版本（QR）,QR Code码的版本，范围是：[0,40]
			qrSampleRate    降采样（QR），范围：[0-6]
			qrEdgeThreshod	边缘阈值(QR)，范围：[1,255]
			pdfRows		    行数(PDF417)，范围：0，[3,90],其中0表示自动
			pdfCols		    列数(PDF417)，范围：[0,30],其中0表示自动
			mirror          镜像(QR,DM)，0表示自动，1表示常规，2表示镜像，PDF417暂不支持
			codeNum         码个数(QR,DM)，大于等于1，PDF417暂不支持
			timeOut         超时（DM,QR,PDF417），0为不设超时
			enable15415     是否启用15415质量评估（DM，QR），PDF417暂不支持
			enable29158     是否启用29158(AIM-DPM-1-2006)质量评估（DM，QR）,PDF417暂不支持
			outCandidate    是否输出候选区（QR,DM），PDF417暂不支持
			outModuleArray  是否输出前景和背景分类结果（QR,DM），解码成功才有输出，PDF417暂不支持

		Return: 正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long SetParam(SciROI &ROI, int codeType, int polarity, int dmStyle, int dmMinSize, int dmMaxSize, int dmMinContrast, int qrModeType,
			int qrVersion, int qrSampleRate, int qrEdgeThreshod, int pdfRows, int pdfCols, int mirror, int codeNum, int timeOut, bool enable15415, bool enable29158,
			bool outCandidate, bool outModuleArray);

		/****************************************************************************************************
		Function: GetParam
		Description: 获取界面参数。
		Output:
			ROI			    正矩形或斜矩形ROI、Mask
			codeType	    二维码类型，1表示Data Matrix,2表示QR Code码，3表示PDF417码
			polarity	    极性(QR,DM,PDF417)，0表示自动，1表示深色符号浅色背景，2表示浅色符号深色背景			
			dmStyle		    样式(DM)，范围：[-3,29],-3为长方形自动，-2为正方形自动，-1为形状自动
			dmMinSize		最小模块像素宽度(DM)，范围：[1-100]
			dmMaxSize		最大模块像素宽度(DM)，范围：[2-100]
			dmMinContrast   最小对比度，范围：[1-255]
			qrModeType      模式（QR），0表示自动, 1表示model 1，2表示model 2	
			qrVersion		版本（QR）,QR Code码的版本，范围是：[0,40]
			qrSampleRate    降采样（QR），范围：[0-6]
			qrEdgeThreshod	边缘阈值(QR)，范围：[1,255]
			pdfRows		    行数(PDF417)，范围：0，[3,90],其中0表示自动
			pdfCols		    列数(PDF417)，范围：[0,30],其中0表示自动
			mirror          镜像(QR,DM)，0表示自动，1表示常规，2表示镜像，PDF417暂不支持
			codeNum         码个数(QR,DM)，大于等于1，PDF417暂不支持
			timeOut         超时（DM,QR,PDF417），0为不设超时
			enable15415     是否启用15415质量评估（QR,DM），PDF417暂不支持
			enable29158     是否启用29158(AIM-DPM-1-2006)质量评估（DM，QR）,PDF417暂不支持
			outCandidate    是否输出候选区（DM,QR），PDF417暂不支持
			outModuleArray  是否输出前景和背景分类结果（QR,DM），解码成功才有输出，PDF417暂不支持

		Return: 正确返回0，其他返回参见错误码。
		***************************************************************************************************/
		long GetParam(SciROI *ROI, int *codeType, int *polarity, int *dmStyle, int *dmMinSize, int *dmMaxSize, int *dmMinContrast, int *qrModeType,
			int *qrVersion, int *qrSampleRate, int *qrEdgeThreshod, int *pdfRows, int *pdfCols, int *mirror, int *codeNum, int *timeOut, bool *enable15415,
			bool *enable29158, bool *outCandidate, bool *outModuleArray);

		/**********************************************************************************************
		Function:           Execute
		Description:        执行算法函数。
		Input:				
			image			源图像；
		Output:				
			retCode		    二维码的相关信息；
			codeString      解码结果。
			candidateROIs   二维码码定位到的候选区，PDF417暂无候选区输出
		Return:             成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Execute(SciImage &srcImage, SciMatrixCodeResult *retCode, SciVarArray *codeString, SciROIArray *candidateROIs = NULL);

	private:
		void *pVar;
	};

	class SCI_DLL_EXPORTS SciMatrixCode
	{
	public:
		/****************************************************************************************************
		Function: ReadQR
		Description: 读取QR Code码。
		Input:
			srcImage	    图像
			ROI			    正矩形或斜矩形ROI、Mask
			modeTye         QR的模式，0表示自动, 1表示model 1，2表示model 2	
			polarity	    极性(QR)，0表示自动，1表示深色符号浅色背景，2表示浅色符号深色背景
			version		    版本(QR),QR Code码的版本，范围是：[0,40], 0表示自动
			qrSampleRate    降采样（QR），范围：[0-6]
			edgeThreshod	边缘阈值(QR)，范围：[1,255]
			mirror          镜像,0表示自动，1表示常规，2表示镜像
			codeNum         码个数，大于等于1
			timeOut         超时，0为不设超时
			enable15415     是否启用15415质量评估	
			enable29158     是否启用29158(AIM-DPM-1-2006)质量评估
			outCandidate    是否输出候选区
			outModuleArray  是否输出前景背景分类结果
		Output:
			retCode		    QR的相关信息
			codeString      解码结果。
			candidateROIs   二维码码定位到的候选区
		Return: 正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long ReadQR(SciImage &srcImage, SciROI &ROI, int modeType, int polarity, int version, int qrSampleRate, int edgeThreshod,
			int mirror, int codeNum, int timeOut, bool enable15415, bool enable29158, bool outCandidate, bool outModuleArray, 
			SciQRCodeArray *retCode, SciVarArray *codeString, SciROIArray *candidateROIs = NULL);

		/****************************************************************************************************
		Function: ReadDM
		Description: 读取DataMatrix码。
		Input:
			srcImage	    图像
			ROI			    正矩形或斜矩形ROI、Mask
			polarity	    极性(DM)，默认0，0表示自动，1表示深色符号浅色背景，2表示浅色符号深色背景			
			dmStyle		    样式(DM)，范围：[-3,29],-3为长方形自动，-2为正方形自动，-1为形状自动
			minSize		    最小模块像素宽度(DM)，默认6，范围：[1-100]
			maxSize		    最大模块像素宽度(DM)，默认20，范围：[2-100]
			minContrast     最小对比度，默认30，范围：[1-255]
			mirror          镜像,0表示自动，1表示常规，2表示镜像
			codeNum         码个数，大于等于1
			timeOut         超时，0为不设超时			
			enable15415     是否启用15415质量评估	
			enable29158     是否启用29158(AIM-DPM-1-2006)质量评估
			outCandidate    是否输出候选区
			outModuleArray  是否输出前景背景分类结果
		Output:
			retCode		    DM的相关信息
			codeString      解码结果。
			candidateROIs   二维码码定位到的候选区
		Return: 正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long ReadDM(SciImage &srcImage, SciROI &ROI, int polarity, int style, int minSize, int maxSize, int minContrast, 
			int mirror, int codeNum, int timeOut, bool enable15415, bool enable29158, bool outCandidate, bool outModuleArray, 
			SciDMCodeArray *retCode, SciVarArray *codeString, SciROIArray *candidateROIs = NULL);

		/******************************************************************************
		Function: DecodePDF417
		Description: 识别PDF417码。
		Input:
			srcImage	    图像
			ROI		        正矩形或斜矩形ROI、Mask
			polarity	    极性(PDF417)，0表示自动，1表示深色符号浅色背景，2表示浅色符号深色背景
			rows		    行数(PDF417)，范围：0、[3,90],其中0表示自动
			cols		    列数(PDF417)，范围：[0,30],其中0表示自动
			mirror          镜像,暂不支持,
			codeNum         码个数，默认为1，暂不可调
			timeOut         超时，0为不设超时
			enable15415     是否启用质量评估，暂不支持
		Output:
			retCode	        PDF417码相关信息
			codeString      解码结果。
		Return: 成功返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long ReadPDF417(SciImage &srcImage, SciROI &ROI, int polarity, int rows, int cols, int mirror, int codeNum,
			int timeOut, bool enable15415, SciPDF417CodeArray *retCode, SciVarArray *codeString);

		/****************************************************************************************************
		Function: RecommendedParam
		Description: 为DM、QR码推荐解码参数。
		Input:
			srcImage	    图像
			ROI		        正矩形或斜矩形ROI、Mask
			codeType	    二维码类型，1表示Data Matrix,2表示QR Code码
			codeNum         二维码个数			
		Output:				
			polarity	    极性(DM、QR)，0表示自动，1表示深色符号浅色背景，2表示浅色符号深色背景			
			dmStyle		    样式(DM)，范围：[-3,29],-3为长方形自动，-2为正方形自动，-1为形状自动
			dmMinSize		最小模块像素宽度(DM)，范围：[1-100]
			dmMaxSize		最大模块像素宽度(DM)，范围：[2-100]
			dmMinContrast   最小对比度(DM)，范围：[1-255]
			qrModeType      模式（QR），0表示自动, 1表示model 1，2表示model 2
			qrVersion		版本（QR）,QR Code码的版本，范围是：[0,40]，0表示自动
			qrSampleRate    降采样（QR），范围：[0-6]
			qrEdgeThreshod	边缘阈值(QR)，范围：[1,255]			
			mirror          镜像(QR,DM)，0表示自动，1表示常规，2表示镜像	
			timeOut         超时退出（DM,QR）			
		Return: 成功返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long  RecommendedParam(SciImage &srcImage, SciROI &ROI, int codeType, int codeNum, int *polarity, 
			int *dmStyle, int *dmMinSize, int *dmMaxSize, int *dmMinContrast, int *qrModeType,
			int *qrVersion, int *qrSampleRate, int *qrEdgeThreshod, int *mirror, int *timeOut);
	};
}
