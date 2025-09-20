#pragma once
#include "SciData.h"
#include "Sci3DData.h"
#include <vector>
using namespace std;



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
	class SCI_DLL_EXPORTS SciGlueBreakDetection
	{
	public:
		SciGlueBreakDetection();
		~SciGlueBreakDetection();

		/**********************************************************************************************
		Function: GlueBreakDetection
		Description: 检测是否断胶
		Input:
		srcImage				输入源图像
		contours				输入轮廓数组
		LinkedContour           输入连接后的轮廓
		width					线长度，轮廓法线方向
		step					取线步长，步长越小，越精确
		heightThresh		    断胶高度阈值，胶高小于阈值则判为断胶
		gluebreakThresh         断胶长度阈值，断胶长度大于阈值判为断胶
		Output：
		dstBreakGlueContour    断胶轮廓
		isBreak                输出是否断裂,断裂为true。连续为false
		samplingPoints         断胶轮廓采样点（缺省）
		samplingPointWidths    采样点处断胶宽（缺省）
		samplingPointHeights   采样点处断胶高（缺省）
		demarcationIndex       采样点分界线索引，下组断胶处第一个采样点索引（缺省）
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GlueBreakDetection(SciRangeImage& SrcImage, SciContourArray& Contours, SciContour& LinkedContour,
			int width, int step, float heightThresh, float gluebreakThresh, SciContourArray* dstBreakGlueContour,
			vector<bool>* isBreak, SciPointArray* samplingPoints=0, Sci3DDoubleArray* samplingPointWidths = 0, 
			Sci3DDoubleArray* samplingPointHeights = 0, Sci3DIntArray* demarcationIndex = 0);


		/**********************************************************************************************
		Function: GlueBreakDetectionFited
		Description: 检测是否断胶
		Input:
		srcImage				输入源图像
		contours				输入断胶处轮廓数组
		width					线长度，轮廓法线方向
		step					取线步长，步长越小，越精确
		heightThresh		    断胶高度阈值，胶高小于阈值则判为断胶
		gluebreakThresh         断胶长度阈值，断胶长度大于阈值判为断胶
		Output：
		isBreak                输出是否断裂,断裂为true。连续为false
		samplingPoints         断胶轮廓采样点（缺省）
		samplingPointWidths    采样点处断胶宽（缺省）
		samplingPointHeights   采样点处断胶高（缺省）
		demarcationIndex       采样点分界线索引，下组断胶处第一个采样点索引（缺省）
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GlueBreakDetectionFited(SciRangeImage& SrcImage, SciContourArray& Contours,int width, int step, 
			float heightThresh, float gluebreakThresh, vector<bool>* isBreak, SciPointArray* samplingPoints = 0,
			Sci3DDoubleArray* samplingPointWidths = 0, Sci3DDoubleArray* samplingPointHeights = 0, Sci3DIntArray* demarcationIndex = 0);


		/**********************************************************************************************
		Function: GetSearchLineforContour
		Description: 轮廓采样搜索线
		Input:
		contourArray			输入轮廓数组
		width                   搜索线宽
		step                    搜索步长

		Output：
		dstPointArray           采样点数组
		ROIArray                采样点处搜索线数组
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long GetSearchLineforContour(SciContourArray &contourArray, int width, int step, vector<SciPointArray>* dstPointArray, vector<SciROIArray> *ROIArray);


		/**********************************************************************************************
		Function: CountourConnection
		Description: 得到断胶轮廓 插值方法
		Input:
		contourArray		   输入轮廓数组
		isClose                是否闭合 0是断开，1是闭合
		num                    插值点个数  
		method                 插值方法   0，1，2
		Output：
		dst                    输出断胶轮廓数组
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long CountourConnection(SciContourArray& contourArray, bool isClose, int num, int method, SciContourArray *dst);

	};

}
