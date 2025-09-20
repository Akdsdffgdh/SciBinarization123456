/*******************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version:		v2.2.1605.0
Date:			2016.05.13
Description: 
				This module is mainly used for finding barcodes in the region of 
				interest(it also could be the whole image if you want). Just specify 
				the parameters in the giving region, the barcodes would be detected and 
				decoded automatically.

History: 
				1.	Xiangru Zhou	2015/03/27		0.1.0			build this module.
				2.	Xiangru Zhou	2015/09/17		0.5.0			update the resolution auto adaption solution
				3.	Xiangru Zhou	2016/04/10		1.0.0			display the candidate region
				4.	Xiangru Zhou	2016/05/13		v2.2.1605.0		change the interface
				5.  Le Li			2017/12/8						change Alg
********************************************************************************/
#include <vector>
using namespace std;
#pragma once
#include "SciData.h"



namespace SCIMV
{

// 为预防之前对其进行有宏定义，这里进行判断，如果发现有该宏定义，则先将其undef掉
#ifdef SCI_DLL_EXPORTS
#undef SCI_DLL_EXPORTS
#endif
#define SCI_DLL_EXPORTS __declspec(dllexport)

	class SCI_DLL_EXPORTS SciBarcodeDlg
	{
	public:
		SciBarcodeDlg();
		~SciBarcodeDlg();

	public:
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示对话框界面，若没有事先调用SetParam()函数设置参数，则采用默认参数值。
		Input: 源图像(image)
		Return: 成功返回0，其他返回参见错误码
		***********************************************************************************************/
		long ShowDialog(SciImage &image);

		/**********************************************************************************************
		Function:           SetParam
		Description:        设置对话框界面参数。
		Input:
		ROI                 感兴趣区域，支持正矩形、斜矩形、mask、无定义类型ROI；
		barcodeType			条码类型:SCI_CODETYPE_CODE39表示CODE39，SCI_CODETYPE_CODE128表示CODE128，SCI_CODETYPE_EAN8表示EAN8，SCI_CODETYPE_EAN13表示EAN13，SCI_CODETYPE_UPC_A表示UPC-A，SCI_CODETYPE_UPC_E表示UPC-E,SCI_CODETYPE_CODE93表示Code39，SCI_CODETYPE_ITF表示ITF；
		contrast			定位最低对比度——粗定位时，条码黑色部分与白色部分的最低对比度，[1,255]；
		step				搜索步长——步长越小，搜索越精细，但消耗时间也会增加，[1,199]；
		elemWidth			最大条宽——指定条码间的最大条宽，[1,199]；
		decodeThresh		解码阈值——解码时，黑色部分与白色部分的边缘阈值，[1,30]；
		checkQuality        计算一维码15416标准：true计算，false不计算
		Return:             成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetParam(SciROI &ROI, int barcodeType, int contrast, int step, int elemWidth, int decodeThresh, bool checkQuality);

		/**********************************************************************************************
		Function:           GetParam
		Description:        获取对话框界面参数。

		Output:
		ROI                 感兴趣区域，支持正矩形、斜矩形、mask、无定义类型ROI；
		barcodeType			条码类型:SCI_CODETYPE_CODE39表示CODE39，SCI_CODETYPE_CODE128表示CODE128，SCI_CODETYPE_EAN8表示EAN8，SCI_CODETYPE_EAN13表示EAN13，SCI_CODETYPE_UPC_A表示UPC-A，SCI_CODETYPE_UPC_E表示UPC-E,SCI_CODETYPE_CODE93表示Code39，SCI_CODETYPE_ITF表示ITF；
		contrast			定位最低对比度——粗定位时，条码黑色部分与白色部分的最低对比度，[1,255]；
		step				搜索步长——步长越小，搜索越精细，但消耗时间也会增加，[1,199]；
		elemWidth			最大条宽——指定条码间的最大条宽，[1,199]；
		decodeThresh		解码阈值——解码时，黑色部分与白色部分的边缘阈值，[1,30]；
		checkQuality        计算一维码15416标准：true计算，false不计算
		Return:             成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetParam(SciROI *ROI, int *barcodeType, int *contrast, int *step, int *elemWidth, int *decodeThresh, bool *checkQuality);

		/**********************************************************************************************
		Function:           Execute
		Description:        执行算法函数。

		Input:
		image				源图像；

		Output:
		pDecodeResults		解码结果；
		pBarcodeRect2Array		条码区域；

		Return:             成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Execute(SciImage &image, Sci1DCodeArray *pDecodeResults, SciROIArray *pBarcodeRect2Array);

	private:
		void *pVar;
	};

	/**************************************************************************************/

	class SCI_DLL_EXPORTS SciBarcode
	{
	public:

		SciBarcode();
		~SciBarcode();

		/**********************************************************************************************
		Function:           FindBarcode
		Description:        在输入的图像ROI中搜索指定类型的条形码，并将解码结果返回。

		Input:
		image				源图像
		ROI                 感兴趣区域，支持正矩形、斜矩形、mask、无定义类型ROI；
		barcodeType			条码类型:SCI_CODETYPE_CODE39表示CODE39，SCI_CODETYPE_CODE128表示CODE128，SCI_CODETYPE_EAN8表示EAN8，SCI_CODETYPE_EAN13表示EAN13，SCI_CODETYPE_UPC_A表示UPC-A，SCI_CODETYPE_UPC_E表示UPC-E,SCI_CODETYPE_CODE93表示Code39，SCI_CODETYPE_ITF表示ITF；
		contrast			定位最低对比度——粗定位时，条码黑色部分与白色部分的最低对比度，[1,255]；
		step				搜索步长——步长越小，搜索越精细，但消耗时间也会增加，[1,199]；
		elemWidth			最大条宽——指定条码间的最大条宽，[1,199]；
		decodeThresh		解码阈值——解码时，黑色部分与白色部分的边缘阈值，[1,30]；
		checkQuality        计算一维码15416标准：true计算，false不计算
		Output:
		pDecodeResults		解码结果；
		pBarcodeRect2Array		条码区域；

		Return:             成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long FindBarcode(SciImage &image, SciROI &ROI, int barcodeType, int contrast, int step, int elemWidth, int decodeThresh, bool checkQuality,
			Sci1DCodeArray *pDecodeResults, SciROIArray *pBarcodeRect2Array);

		/**********************************************************************************************
		Function:           GetBadRect
		Description:        获取定位到，但是没有识别的区域
		Output:
		pBadBarcodeRect2Array		条码区域；

		Return:             成功返回0，其他返回参见错误码。
		***********************************************************************************************/

		long GetBadRect(SciROIArray *pBadBarcodeRect2Array);

		/**********************************************************************************************
		Function:           TrainBarcode
		Description:        在指定参数下，获取条码类型及结果。

		Input:
		image				源图像
		ROI                 感兴趣区域，支持正矩形、斜矩形、mask、无定义类型ROI；
		contrast			定位最低对比度——粗定位时，条码黑色部分与白色部分的最低对比度，[1,255]；
		step				搜索步长——步长越小，搜索越精细，但消耗时间也会增加，[1,199]；
		elemWidth			最大条宽——指定条码间的最大条宽，[1,199]；
		decodeThresh		解码阈值——解码时，黑色部分与白色部分的边缘阈值，[1,30]；
		checkQuality        计算一维码15416标准：true计算，false不计算
		Output:
		barcodeType			条码类型
		pDecodeResults		解码结果；
		pBarcodeRect2Array		条码区域；
		Return:             成功返回0，其他返回参见错误码。
		***********************************************************************************************/

		long TrainBarcode(SciImage &image, SciROI &ROI, int contrast, int step, int elemWidth, int decodeThresh, bool checkQuality, int *barcodeType,
			Sci1DCodeArray *pDecodeResults, SciROIArray *pBarcodeRect2Array);
	private:
		void *pVar;
	};

#undef SCI_DLL_EXPORTS // 为避免在其它地方产生宏重定义，这里将其undef掉
}