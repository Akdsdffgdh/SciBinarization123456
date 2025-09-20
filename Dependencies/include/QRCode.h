#pragma once
#include <opencv2/opencv.hpp>
#include <vector>
#include <iostream>
#include <stdint.h>

#include "SciBarCodeData.h"
#include "scidnncore.hpp"
using namespace std;

#ifdef __linux__
#define SCI_DLL_EXPORTS __attribute__((visibility("default")))
#elif _WIN32
#define SCI_DLL_EXPORTS __declspec(dllexport)
#elif _WIN64
#define SCI_DLL_EXPORTS __declspec(dllexport)
#endif

struct SCI_DLL_EXPORTS Quality29158_QR
{
	int overallQuality;
	int decode;
	int	cellContrast;
	int	cellModulation;	
	int reflectanceMargin;
	int fixedPatternDamage;
	int gridNonuniformity;
	int axialNonuniformity;
	int unuseErrCorrect;
	int formatInformation;
	int versionInformation;
	float meanLight;
	float contrastUniformity;
	float printGrowth;
	float aperture;
};

struct SCI_DLL_EXPORTS Quality15415_QR
{
	int overallQuality;
	int decode;
	int fixedPatternDamage;
	int symbolContrast;
	int modulation;
	int reflectanceMargin;
	int gridNonuniformity;
	int axialNonuniformity;
	int unuseErrCorrect;
	int formatInformation;
	int versionInformation;
	float contrastUniformity;
	float printGrowth;
	float aperture;
};

/*
Class Name:BQRCode			
Function:自定义的QR Code信息类
*/
class SCI_DLL_EXPORTS BQRCode
{
public:
	BQRCode(void);
	~BQRCode(void);
public:
	bool    state;
	int		nType_B;	
	int     nModeType;
	int		nWidth_B;					
	int		nHeight_B;				
	int		nVersion_B;				
	float	nSquareWidth_B;			
	float	nSquareHeight_B;
	float   orientation;
	int     nFixErrsLen_B;
	int     nRawByteLen_B; 
	int     contrast;
	int     sampleRate;
	std::string     mirrored;
	std::string		nErrorLevel_B;		
	std::string		nPolar_B;		
	std::string		strReadCode;
	cv::Mat grid;//解码成功的分割结果
	cv::Mat_<int> errorGrid;
	std::vector<cv::Point2f> vFixPoints_B;

	//质量评估
	Quality29158_QR quality_29158;
	Quality15415_QR quality_15415;

};

/*
Class Name:QRDecoderProp		
Function:自定义的QR Code解码器属性类。
*/
class SCI_DLL_EXPORTS QRDecoderProp
{
public:
	QRDecoderProp(void);
	~QRDecoderProp(void);

public:
	int modeType;			//Qr Mode 2;Not find Qr Mode 1
	double moduleSize;			//minModuleSize = maxModuleSize
	int minModuleSize;		//Ranges:1~100
	int maxModuleSize;		//Ranges:2~100
	int minMatrixSize;		//Ranges:0~1000
	int maxMatrixSize;		//Ranges:0~1000
	int version;			//Ranges:1~40
	int minVersion;
	int maxVersion;
	int minContrast;		//Ranges:30~100//canny value
	int sampleRate;         
	int codeNum;
	int timeOut;
	bool enable15415;     //是否输出15415打印质量   
	bool enable29158;     //是否输出29158打印质量   
	bool isOutCandidate; //是否输出候选区
	bool isOutGride;     //是否输出前景背景信息
	int mirrored;		//"Yes：2"/"No：1"/"Auto：0"
	int polarity;	//"BlackOnWhite：1"/"WhiteOnBlack：2"/"Auto：0"

	int tbbCore;
};

/*
Name:GBDecodeQRCode			Add Time:2013/06/13
Parameter:<Mat>mImage		OpenCV的Mat结构图像
		  <QRDecoderProp>mDecoder	自定义QR解码器属性
		  <BQRCode>mRetInfo		返回自定义的QR相关信息
Return:0:识别成功正确返回。其他返回解码失败，具体错误类型未知。
*/
//long DLL_EXPORTS_WIN32 GBDecodeQRCode(Mat mImage, QRDecoderProp mDecoder, std::vector<BQRCode> &mRetInfo, vector<vector<cv::Point2f>> &candidates);

class SCI_DLL_EXPORTS QRDeepCode
{
public:
	QRDeepCode();
	~QRDeepCode();

	long  GBDecodeQRCode(cv::Mat mImage, QRDecoderProp mDecoder, SciTimeOut& timeOut, std::vector<BQRCode> &mRetInfo, int* successNum, vector<vector<cv::Point2f> > &candidates);


	//深度学习之后，精定位+解码算法

	/*
	* searchImage搜索层图像
	* processImage处理层图像
	* srcRects精定位之后，ROI框
	*/

	long  GBDecodeDeepQRCode(cv::Mat& searchImage, vector<CodeRect>& srcRects, vector<QRDecoderProp>& mDecoder, SciTimeOut& timeOut, std::vector<BQRCode>& mRetInfo, int* successNum, vector<vector<cv::Point2f> >& candidates);


	long ModeDecodeQR(cv::Mat image, QRDecoderProp decoder, std::vector<BQRCode> &codes, std::vector<SciTimeOut>& timeouts, int* successNum, vector<vector<cv::Point2f>> &candidates);

	long ModeDecodeDeepQR(cv::Mat searchImage, cv::Mat& processImage, CodeRect& srcRects, QRDecoderProp decoder, std::vector<BQRCode>& codes, std::vector<SciTimeOut>& timeouts, int* successNum, vector<vector<cv::Point2f>>& candidates);


private:
	SCIDnnCore::Yolo *QR_detector_Tradition;
	int runnumner;
};


