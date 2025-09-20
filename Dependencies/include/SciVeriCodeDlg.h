/*******************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:		v3.1.1901.0
Date:			2019.01.15
Description:
                This DLL is mainly used for VeriCode recognition.

History:
                1.	Huang Wei		2019/01/15		1.0.0			build this moudle.

********************************************************************************/

#ifndef SCIVERICODEDLG_H
#define SCIVERICODEDLG_H

#include "SciData.h"

namespace SCIMV
{
#ifdef SCI_DLL_EXPORTS
#undef SCI_DLL_EXPORTS
#endif
#define SCI_DLL_EXPORTS __declspec(dllexport)

	class SCI_DLL_EXPORTS SciVeriCodeDlg
    {
    public:
        SciVeriCodeDlg();
        ~SciVeriCodeDlg();
    public:
        /****************************************************************************************************
		Function: ShowDialog
		Description: 显示VeriCode的对话框界面。
		Input:
			image	源图
		Return: 成功返回SCI_OK，其他返回参见错误码。
        *****************************************************************************************************/
        long ShowDialog(SciImage &image);

		/****************************************************************************************************
		Function: SetParam
		Description: 设置界面参数。
		Input:
			ROI			     正矩形、斜距型、mask和无定义类型ROI
			Polarity	     VeriCode极性，0表示常规码,1表示白底黑码码，2表示黑底白码
			sampleRate       降采样倍率[0-7]
			numSymbols	     需要解码的个数
			minContrast      最小对比度，范围：[1-255]
			matrixSize       码大小，0表示自动，正方形VeriCode:[10-48]（偶数），长方形VeriCode：13(Size 26x8), 17(Size 34x10),21(Size 42x12)
			bitsPerCell	     CELL位，范围[2,4,8,16]
			sampleWidth      采样宽度，范围[1-8]
			EDACLevel	     纠错等级： 0:自动, 1:12.5%容错率, 2: 25%容错率
			compression	     码信息压缩模型， 0:No Compression(8-bit), -1:Numeric(4-bit)Compression, -2:Alpha-Numeric(6-bit)Compression
			indexContrast    对比度等级，范围[0,100]，级别越高，需要的边缘越强， 0 表示自适应
			preFiltering     是否开启中值滤波
			timeOut          超时退出
			
		Return: 成功返回SCI_OK，其他返回参见错误码。
		*****************************************************************************************************/
        long SetParam(SciROI &ROI, int Polarity,int sampleRate, int numSymbols,int minContrast, int matrixSize, 
			int bitsPerCell, int sampleWidth,int EDACLevel, int compression,int indexContrast,bool preFiltering, int timeOut);

        /****************************************************************************************************
		Function: GetParam
		Description: 获取界面参数。
		Output:
			ROI			     正矩形、斜距型、mask和无定义类型ROI
			Polarity	     VeriCode类型，0表示常规码,1表示白底黑码，2表示黑底白码
			sampleRate       降采样倍率[0-7]
			numSymbols	     需要解码的个数
			minContrast      最小对比度，范围：[1-255]
			matrixSize       码大小，0表示自动，正方形VeriCode:[10-48]（偶数），长方形VeriCode：13(Size 26x8), 17(Size 34x10),21(Size 42x12)
			bitsPerCell	     CELL位，范围[2,4,8,16]
			sampleWidth      采样宽度，范围[1-8]
			EDACLevel	     纠错等级：0:自动,1:12.5%容错率,2: 25%容错率
			compression	     码信息压缩模型，0:No Compression(8-bit),-1:Numeric(4-bit)Compression,-2:Alpha-Numeric(6-bit)Compression
			indexContrast    对比度等级，范围[0,100]，级别越高，需要的边缘越强， 0 表示自适应
			preFiltering     是否开启中值滤波
			timeOut          超时退出

		Return: 成功返回SCI_OK，其他返回参见错误码。
        ***************************************************************************************************/
        long GetParam(SciROI *ROI, int *Polarity,int *sampleRate, int *numSymbols,int *minContrast,int *matrixSize, 
			int *bitsPerCell, int *sampleWidth, int *EDACLevel, int *compression, int *indexContrast, bool *preFiltering, int *timeOut);

        /**********************************************************************************************
		Function:           Execute
		Description:        执行算法函数。
		Input:				
			image				源图像；
		Output:				
			retCode				VeriCode相关信息；
			codeString          解码结果。
		Return: 成功返回SCI_OK，其他返回参见错误码。
        ***********************************************************************************************/
        long Execute(SciImage &srcImage,  SciVCodeArray *retCode, SciVarArray *codeString);

    private:
        void *pVar;
    };

	class SCI_DLL_EXPORTS SciVeriCode
    {
    public:
		/****************************************************************************************************
		Function: ReadVeriCode
		Description: 读取VeriCode码。
		Input:
			srcImage	     图像
			ROI			     正矩形、斜距型、mask和无定义类型ROI
			Polarity	     VeriCode极性，0表示常规码,1表示白底黑码，2表示黑底白码
			sampleRate       降采样倍率
			numSymbols	     需要解码的个数
			minContrast      最小对比度，范围：[1-255]
			matrixSize       码大小，0表示自动，正方形VeriCode:[10-48]（偶数），长方形VeriCode：13(Size 26x8), 17(Size 34x10),21(Size 42x12)
			bitsPerCell	     CELL位，范围[2,4,8,16]
			sampleWidth      采样宽度，范围[1-8]
			EDACLevel	     纠错等级： 0:自动, 1:12.5%容错率, 2: 25%容错率
			compression	     码信息压缩模型， 0:No Compression(8-bit), -1:Numeric(4-bit)Compression, -2:Alpha-Numeric(6-bit)Compression
			indexContrast    对比度等级，范围[0,100]，级别越高，需要的边缘越强， 0 表示自适应
			preFiltering     是否开启中值滤波
			timeOut          超时退出

		Output:
			retCode		     VeriCode的相关信息
			codeString       解码结果。
		Return: 正确返回SCI_OK，其他返回参见错误码。
		*****************************************************************************************************/
        long ReadVeriCode(SciImage &srcImage, SciROI &ROI, int Polarity, int sampleRate, int numSymbols,int minContrast,
			int matrixSize, int bitsPerCell, int sampleWidth, int EDACLevel, int compression, int indexContrast, bool preFiltering,
			int timeOut, SciVCodeArray *retCode, SciVarArray *codeString);
    };
}
#endif // SCIVERICODEDLG_H
