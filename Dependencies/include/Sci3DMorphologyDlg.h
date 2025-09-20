#pragma once

#include "SciData.h"
#include "Sci3DData.h"
//Sci3DMorphology
#define SCI_ERR_Morphology_ROIImageExtraction_FAIL 30212001 //ROIImageExtraction fail
#define SCI_ERR_Morphology_ROIImageRestore_FAIL 30212002 //ROIImageRestore fail
#define SCI_ERR_Morphology_erode_FAIL 30212003 //erode fail
#define SCI_ERR_Morphology_Dilate_FAIL 30212004 //Dilate fail
#define SCI_ERR_Morphology_Open_FAIL 30212005 //Open fail
#define SCI_ERR_Morphology_Close_FAIL 30212006 //Close fail
#define SCI_ERR_Morphology_Gradient_FAIL 30212007 //Gradient fail
#define SCI_ERR_Morphology_TopHat_FAIL 30212008 //TopHat fail
#define SCI_ERR_Morphology_BlackHat_FAIL 30212009 //BlackHat fail
#define SCI_ERR_Morphology_ROIImageInfo_FAIL 30212010 //ROIImageExtraction fail


namespace SCIMV //定义名空间
{
#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif


	//界面类
	class SCI_DLL_EXPORTS Sci3DMorphologyDlg
	{
	public:
		Sci3DMorphologyDlg();
		~Sci3DMorphologyDlg();
	public:

		/**********************************************************************************************
		Function: ShowDialog
		Description:			显示界面
		Input:
		-SciRangeImage			输入深度图（8U,16U,32S,32F,64F）
		Return:					成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long ShowDialog(SciRangeImage &srcImage);
		/**********************************************************************************************
		Function: SetParam
		Description:			设置算子参数
		Input:
		ROI						支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、无定义ROI、Mask。
		rows					核的行数，取值范围：[1,99]。建议值：3
		cols					核的列数，取值范围：[1,99]。建议值：3
		iterationNum			迭代次数，取值范围：[1,9]。建议值：1
		morphMethod				形态学方法：0 膨胀 1腐蚀 2开运算 3闭运算 4梯度运算 5顶帽运算 6黑帽运算
		anchorX					锚点的x坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的列数
		anchorY					锚点的y坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的行数
		Return:					成功返回0,其他返回值见错误码
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int rows, int cols, int iterationNum, int morphMethod, int anchorX, int anchorY);

		/**********************************************************************************************
		Function: GetParam
		Description:			设置算子参数
		Input:
		ROI						支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、无定义ROI、Mask。
		rows					核的行数，取值范围：[1,99]。建议值：3
		cols					核的列数，取值范围：[1,99]。建议值：3
		iterationNum			迭代次数，取值范围：[1,9]。建议值：1
		morphMethod				形态学方法：0 膨胀 1腐蚀 2开运算 3闭运算 4梯度运算 5顶帽运算 6黑帽运算
		anchorX					锚点的x坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的列数
		anchorY					锚点的y坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的行数
		Return:					成功返回0,其他返回值见错误码
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *rows, int *cols, int *iterationNum, int *morphMethod, int *anchorX, int *anchorY);

		/**********************************************************************************************
		Function: Execute
		Description:			执行函数，支持输入输出同对象
		Input:
		srcRangeImage           输入深度图(8U,16U,32S,32F,64F)
		Output:
		dstRangeImage	        输出深度图(8U,16U,32S,32F,64F), 输入与输出类型相同
		Return:					成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciRangeImage &srcRangeImage, SciRangeImage *dstRangeImage);


	private:
		void *pVar;//存中间变量
	};


	//算法类
	class SCI_DLL_EXPORTS Sci3DMorphology
	{
	public:
		Sci3DMorphology(void);
		~Sci3DMorphology(void);

		/**********************************************************************************************************
		Function: Erode
		Description:			腐蚀是对图像内部做滤波处理，具有收缩图像的作用。一个简单的用途就是从图像中消除不相关的细节。
		Input:
		-srcRangeImage			输入深度图(8U,16U,32S,32F,64F)
		ROI						支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、无定义ROI、Mask。
		rows					核的行数，取值范围：[1,99]。建议值：3
		cols					核的列数，取值范围：[1,99]。建议值：3
		iterationNum			迭代次数，取值范围：[1,9]。建议值：1
		anchorX					锚点的x坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的列数
		anchorY					锚点的y坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的行数
		Output:
		-dstRangeImage			输出深度图(8U,16U,32S,32F,64F)，输入与输出类型相同
		Return:					正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long Erode(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int rows, int cols, int iterationNum, int anchorX, int anchorY);
		/**********************************************************************************************************
		Function: Dilate
		Description:			膨胀是利用形态核对图像补集进行填充，因而它是对图像外部做滤波处理。膨胀具有扩大图像的作用，膨胀一般用于将裂缝桥接起来。
		Input:
		-srcRangeImage			输入深度图(8U,16U,32S,32F,64F）
		ROI						支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、无定义ROI、Mask。
		rows					核的行数，取值范围：[1,99]。建议值：3
		cols					核的列数，取值范围：[1,99]。建议值：3
		iterationNum			迭代次数，取值范围：[1,9]。建议值：1
		anchorX					锚点的x坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的列数
		anchorY					锚点的y坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的行数
		Output:
		-dstRangeImage			输出深度图(8U,16U,32S,32F,64F)，输入与输出类型相同
		Return:					正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long Dilate(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int rows, int cols, int iterationNum, int anchorX, int anchorY);
		/**********************************************************************************************************
		Function: Open
		Description:			开运算一般使对象的轮廓变得光滑，断开狭窄的间断和消除细的突出物。
		Input:
		-srcRangeImage			输入深度图(8U,16U,32S,32F,64F）
		ROI						支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形、无定义ROI、Mask。
		rows					核的行数，取值范围：[1,99]。建议值：3
		cols					核的列数，取值范围：[1,99]。建议值：3
		iterationNum			迭代次数，取值范围：[1,9]。建议值：1
		anchorX					锚点的x坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的列数
		anchorY					锚点的y坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的行数
		Output:
		-dstRangeImage			输出深度图(8U,16U,32S,32F,64F)，输入与输出类型相同
		Return:					正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long Open(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int rows, int cols, int iterationNum, int anchorX, int anchorY);
		/**********************************************************************************************************
		Function: Close
		Description:			闭运算同样可以使轮廓线更为光滑，但与开运算操作相反的是，它通常消除狭窄的间断和细长的鸿沟，消除小的空洞，并填补轮廓线的断裂。
		Input:
		-srcRangeImage			输入深度图(8U,16U,32S,32F,64F）
		ROI						支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形, 无定义ROI, Mask。
		rows					核的行数，取值范围：[1,99]。建议值：3
		cols					核的列数，取值范围：[1,99]。建议值：3
		iterationNum			迭代次数，取值范围：[1,9]。建议值：1
		anchorX					锚点的x坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的列数
		anchorY					锚点的y坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的行数
		Output:
		-dstRangeImage			输出深度图(8U,16U,32S,32F,64F)，输入与输出类型相同
		Return:					正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long Close(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int rows, int cols, int iterationNum, int anchorX, int anchorY);
		/**********************************************************************************************************
		Function: Gradient
		Description:			梯度运算使输入图像中灰度级的跃变更加急剧，使用对称的形态核得到形态学的梯度对边缘方向性的依赖更小。
		Input:
		-srcRangeImage			输入深度图(8U,16U,32S,32F,64F）
		ROI						支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形, 无定义ROI, Mask。
		rows					核的行数，取值范围：[1,99]。建议值：3
		cols					核的列数，取值范围：[1,99]。建议值：3
		iterationNum			迭代次数，取值范围：[1,9]。建议值：1
		anchorX					锚点的x坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的列数
		anchorY					锚点的y坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的行数
		Output:
		-dstRangeImage			输出深度图(8U,16U,32S,32F,64F)，输入与输出类型相同
		Return:					正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long Gradient(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int rows, int cols, int iterationNum, int anchorX, int anchorY);
		/**********************************************************************************************************
		Function: TopHat
		Description:			顶帽运算，开运算的结果图与源图像之差，对于增强阴影的细节很有用处。
		Input:
		-srcRangeImage			输入深度图(8U,16U,32S,32F,64F）
		ROI						支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形, 无定义ROI, Mask。
		rows					核的行数，取值范围：[1,99]。建议值：3
		cols					核的列数，取值范围：[1,99]。建议值：3
		iterationNum			迭代次数，取值范围：[1,9]。建议值：1
		anchorX					锚点的x坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的列数
		anchorY					锚点的y坐标，取值范围：[-1,98]，-1默认为中心。建议值：-1 小于核的行数
		Output:
		-dstRangeImage			输出深度图(8U,16U,32S,32F,64F)，输入与输出类型相同
		Return:					正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long TopHat(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int rows, int cols, int iterationNum, int anchorX, int anchorY);
		/**********************************************************************************************************
		Function: BlackHat
		Description:			黑帽运算，闭运算的结果图与原图像之差，突出了比源图轮廓周围的区域更暗的
		Input:
		-srcRangeImage			输入深度图（8U,16U,32S,32F,64F）
		ROI						支持正矩形、斜矩形、圆形、椭圆形、圆环形、多边形, 无定义ROI, Mask。
		rows					核的行数，取值范围：[1,99]。建议值：3
		cols					核的列数，取值范围：[1,99]。建议值：3
		iterationNum			迭代次数，取值范围：[1,9]。建议值：1
		anchorX					锚点的x坐标，取值范围：[-1,98]，-1默认为中心。建议值：1 小于核的列数
		anchorY					锚点的y坐标，取值范围：[-1,98]，-1默认为中心。建议值：1 小于核的行数
		Output:
		-dstRangeImage			输出深度图（8U,16U,32S,32F,64F)，输入与输出类型相同
		Return:					正确返回0，其他返回参见错误码
		**********************************************************************************************************/
		long BlackHat(SciRangeImage &srcRangeImage, SciROI &ROI, SciRangeImage *dstRangeImage, int rows, int cols, int iterationNum, int anchorX, int anchorY);

	};

}
