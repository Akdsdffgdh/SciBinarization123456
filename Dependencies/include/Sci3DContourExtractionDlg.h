#ifndef SCI3DCONTOUREXTRACTION_H
#define SCI3DCONTOUREXTRACTION_H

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


enum SciContourExtractionMethod
{
	SCI_FEATURE_EigenValues1 = 0,
	SCI_FEATURE_EigenValues2 = 1,
	SCI_FEATURE_Curvature = 2,
};

namespace SCIMV
{
	class SCI_DLL_EXPORTS Sci3DContourExtractionDlg
	{
	public:
		Sci3DContourExtractionDlg();
		~Sci3DContourExtractionDlg();
	public:

		/**********************************************************************************************
		Function: ShowDialog
		Description:			显示界面
		Input:
		-SciRangeImage			输入图（8U,16U,32S,32F,64F）
		Return:					成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long ShowDialog(SciRangeImage &srcImage);
		/**********************************************************************************************
		Function: SetParam
		Description:			设置算子参数
		Input:
		ROI						感兴趣区域。支持正矩阵、斜矩形、任意形状、mask、无定义五种类型ROI，无定义类型ROI处理整幅图像 
		edgeExtractionMethod	边缘提取方法。0：Canny找边  1：Sobel找边 2：Scharr找边
		contourType				轮廓类型。0:全部轮廓  1：有效轮廓  2：无效轮廓
		lowThreshold			低阈值。取值范围：【0,254】，低阈值<高阈值，默认值：3
		highThreshold			高阈值。取值范围：【1,255】，低阈值<高阈值，默认值：10
		minContourLength		最短轮廓。取值范围：【3,100000】，最短轮廓<最长轮廓，默认值：10
		maxContourLength		最长轮廓。取值范围：【11,100000】，最短轮廓<最长轮廓，默认值：4000
		Return:					成功返回0,其他返回值见错误码
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int edgeExtractionMethod, int contourType, double lowThreshold, double highThreshold, int minContourLength, int maxContourLength);

		/**********************************************************************************************
		Function: GetParam
		Description:			设置算子参数
		Input:
		ROI						感兴趣区域。支持正矩阵、斜矩形、任意形状、mask、无定义五种类型ROI，无定义类型ROI处理整幅图像 
		edgeExtractionMethod	边缘提取方法。0：Canny找边  1：Sobel找边 2：Scharr找边
		contourType				轮廓类型。0:全部轮廓  1：有效轮廓  2：无效轮廓
		lowThreshold			低阈值。取值范围：【0,254】，低阈值<高阈值，默认值：3
		highThreshold			高阈值。取值范围：【1,255】，低阈值<高阈值，默认值：10
		minContourLength		最短轮廓。取值范围：【3,100000】，最短轮廓<最长轮廓，默认值：10
		maxContourLength		最长轮廓。取值范围：【11,100000】，最短轮廓<最长轮廓，默认值：4000
		Return: 成功返回0,其他返回值见错误码
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *edgeExtractionMethod, int *contourType, double *lowThreshold, double *highThreshold, int *minContourLength, int *maxContourLength);

		/**********************************************************************************************
		Function: Execute
		Description:			执行函数
		Input:
		srcImage				输入图（8U,16U,32S,32F,64F）
		Output:
		dstImage				输出图（8U,16U,32S,32F,64F）
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciRangeImage &srcImage, SciContourArray *contours, Sci3DContourArray *contours3D = NULL);


	private:
		void *pVar;//存中间变量
	};


	class SCI_DLL_EXPORTS Sci3DContourExtraction
	{
	public:
		Sci3DContourExtraction();
		~Sci3DContourExtraction();

		/**********************************************************************************************************
		Function: ContourExtraction
		Description:			轮廓提取。
		Input:
		-srcImage				输入图（8U,16U,32S,32F,64F）
		ROI						感兴趣区域。支持正矩阵、斜矩形、任意形状、mask、无定义五种类型ROI，无定义类型ROI处理整幅图像  
		edgeExtractionMethod	边缘提取方法。0：Canny找边  1：Sobel找边 2：Scharr找边
		contourType				轮廓类型。0:全部轮廓  1：有效轮廓  2：无效轮廓
		lowThreshold			低阈值。取值范围：【0,254】，低阈值<高阈值，默认值：3 
		highThreshold			高阈值。取值范围：【1,255】，低阈值<高阈值，默认值：10
		minContourLength		最短轮廓。取值范围：【3,100000】，最短轮廓<最长轮廓，默认值：10
		maxContourLength		最长轮廓。取值范围：【11,100000】，最短轮廓<最长轮廓，默认值：4000
		Output:
		-contours				2D轮廓数组
		-contours3D				3D轮廓数组
		Return:					正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long ContourExtraction(SciRangeImage &srcImage, SciROI &ROI, int edgeExtractionMethod, int contourType, double lowThreshold, double highThreshold,
			int minContourLength, int maxContourLength, SciContourArray *contours, Sci3DContourArray *contours3D = NULL);

	private:
		void *pVar;
	};

}
#endif