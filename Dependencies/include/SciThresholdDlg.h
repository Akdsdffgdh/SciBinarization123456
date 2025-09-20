//#pragma once
//
//#include "scithreshold_global.h"
//
//class SCITHRESHOLD_EXPORT SciThreshold
//{
//public:
//	SciThreshold();
//};

#pragma once
#include "SciData.h"


enum SciThresholdType
{
	SCI_THRESHOLD_TYPE_WHITE = 0,
	SCI_THRESHOLD_TYPE_BLACK
};
enum SciThresholdMethod
{
	SCI_THRESHOLD_MANUAL = 0,
	SCI_THRESHOLD_OTSU,
	SCI_THRESHOLD_VALLEY_FLOOR,
	SCI_THRESHOLD_DOUBLE_PEAK_MEAN,
	SCI_THRESHOLD_ITERATIVE_BEST,
	SCI_THRESHOLD_FUZZY_SET,
	SCI_THRESHOLD_LOCAL_ADAPT,
	SCI_THRESHOLD_HYSTERESIS
};
namespace SCIMV //定义名空间
{

	// #define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

	class SCI_DLL_EXPORTS SciThresholdDlg
	{
	public:
		SciThresholdDlg(void);
		~SciThresholdDlg(void);
	public:
		//显示二值化对话框
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示二值化界面
		Input:
		image    输入要处理的图片
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long ShowDialog(SciImage &image);

		//设置和获取算子参数
		/**********************************************************************************************
		Function: SetParam
		Description: 设置二值化算子参数
		Input:
		ROI     输入感兴趣区域
		lightOrDark       二值化后图像的目标区域颜色，0表示白色区域，1表示黑色区域
		thresholdMethod  二值化的方法。"0"表示手动二值化，"1"表示大津法二值化，"2"表示谷底最小值二值化，
		"3"表示双峰均值二值化，"4"表示迭代最佳二值化，"5"表示模糊集理论二值化，
		"6"表示局部自适应自动二值化,"7"表示滞后阈值二值化
		KernelSize        局部自适应二值化输入参数，邻域块的大小，该参数为奇数，如3,5,7,9......最小为3。 KernelSize最大只能取到99，取值范围：【3，99】
		belta             局部自适应自动二值化中的阈值偏移量，输入16U图片范围是[-65535 65535]，8U图范围是[-255,255]
		lowerThreshold     手动二值化输入参数，低阈值取值的大小，16U范围是[0 65535]，8U图范围是[0,255]，自动二值化数值设置无效
		upperThreshold    手动二值化输入参数，高阈值取值的大小，16U范围是[0 65535]，8U图范围是[0,255]，自动二值化数值设置无效
		maxlenth          滞后阈值二值化中的最大距离参数，可取范围最小值为1，最大值为当前图片长宽像素较大值，最大不可大于50000
		checked           ROI外部区域是否置为0， 当选择0时，结果图：ROI内部是黑白结果图，外部是原图。
		选择1时，结果图：ROI内部是黑白结果图，外部是黑色，选择2时，结果图：ROI内部结果图，外部为白色，ROI为全图时，为0或者1结果一致
		Return: 成功返回0,其他返回值见错误码
		**********************************************************************************************/
		long SetParam(SciROI &ROI, int lightOrDark, int thresholdMethod, int kernelSize, int belta, int lowerThreshold, int upperThreshold,int maxLenth, int checked);

		/**********************************************************************************************
		Function: GetParam
		Description: 获取二值化算子参数
		Output:
		ROI                ROI的范围。
		lightOrDark        二值化后图像的目标区域颜色
		thresholdMethod    二值化的方法。
		KernelSize         局部自适应二值化输出参数，邻域块的大小 KernelSize最大只能取到99，取值范围：【3，99】
		belta              局部自适应自动二值化中的阈值偏移量
		maxlenth           滞后阈值二值化中的最大距离参数
		lowerThreshold     手动二值化输入参数，低阈值取值的大小
		upperThreshold     手动二值化输入参数，高阈值取值的大小
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciROI *ROI, int *lightOrDark, int *thresholdMethod, int *kernelSize, int *belta, int *lowerThreshold, int *upperThreshold, int *maxLenth, int *checked);

		/******************************************************************************************************************
		Function：Execute
		Description：执行函数
		Input：
		image     输入待处理图像
		Output：
		dstImage           输出二值化后图像
		Return：成功返回0，其他见错误码表
		*****************************************************************************************************************/
		long Execute(SciImage &image, SciImage *dstImage);

	private:
		void *pVar;

	};

	class SCI_DLL_EXPORTS SciThreshold
	{
	public:
		SciThreshold(void);
		~SciThreshold(void);
	public:
		//图像处理函数
		/**********************************************************************************************
		Function: ManualThreshold
		Description: 手动二值化
		Input:
		srcImage           输入待处理二值化图像
		ROI                ROI的范围。
		lowerThreshold     输入低阈值参数
		upperThreshold     输入高阈值参数
		lightOrDark         输入目标区域
		checked           ROI外部区域是否置为0， 当选择0时，结果图：ROI内部是黑白结果图，外部是原图。
		选择1时，结果图：ROI内部是黑白结果图，外部是黑色，ROI为全图时，为0或者1结果一致
		Output:
		dstImage           输出二值化后图像
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long ManualThreshold(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int lowerThreshold, int upperThreshold, int lightOrDark, int checked);


		/**********************************************************************************************
		Function: ManualThreshold
		Description: 手动二值化
		Input:
		srcImage           输入待处理二值化图像
		ROIArray               ROI数组。
		lowerThreshold     输入低阈值参数
		upperThreshold     输入高阈值参数
		lightOrDark         输入目标区域
		checked           ROI外部区域是否置为0， 当选择0时，结果图：ROI内部是黑白结果图，外部是原图。
		选择1时，结果图：ROI内部是黑白结果图，外部是黑色，ROI为全图时，为0或者1结果一致
		Output:
		dstImage           输出二值化后图像
		Return: 成功返回0，其他返回值见错误码
		**********************************************************************************************/
		long ManualThreshold(SciImage &srcImage, SciROIArray &ROIArray, SciImage *dstImage, int lowerThreshold, int upperThreshold, int lightOrDark, int checked);

		/**********************************************************************************************
		Function: AutoThreshold
		Description: 自动二值化
		Input:
		srcImage              输入待处理二值化图像
		ROI                   ROI的范围。
		lightOrDark            输入目标区域
		AutoThresholdType     自动二值化类型，"1"表示大津法二值化，"2"表示谷底最小值二值化，
		"3"表示双峰均值二值化，"4"表示迭代最佳二值化，"5"表示模糊集理论二值化，
		"6"表示局部自适应自动二值化
		KernelSize        局部自适应二值化输出参数，邻域块的大小，该参数为奇数，如3,5,7,9......最小为3。KernelSize最大只能取到99，取值范围：【3，99】
		checked           ROI外部区域是否置为0， 当选择0时，结果图：ROI内部是黑白结果图，外部是原图。
		选择1时，结果图：ROI内部是黑白结果图，外部是黑色，ROI为全图时，为0或者1结果一致
		belta             手动局部自适应阈值，取值范围：【-255,255】
		Output:
		dstImage        : 输出二值化后图像
		value           :输出阈值
		Return: 成功返回0,其他返回值见错误码
		**********************************************************************************************/
		long AutoThreshold(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int lightOrDark, int autoThresholdType, int kernelSize, int belta, int checked, int *value);


		/**********************************************************************************************
		Function: AutoThreshold
		Description: 自动二值化
		Input:
		srcImage              输入待处理二值化图像
		ROIArray               ROI数组。
		lightOrDark            输入目标区域
		AutoThresholdType     自动二值化类型，"1"表示大津法二值化，"2"表示谷底最小值二值化，
		"3"表示双峰均值二值化，"4"表示迭代最佳二值化，"5"表示模糊集理论二值化，
		"6"表示局部自适应自动二值化
		KernelSize        局部自适应二值化输出参数，邻域块的大小，该参数为奇数，如3,5,7,9......最小为3。KernelSize最大只能取到99，取值范围：【3，99】
		checked           ROI外部区域是否置为0， 当选择0时，结果图：ROI内部是黑白结果图，外部是原图。
		选择1时，结果图：ROI内部是黑白结果图，外部是黑色，ROI为全图时，为0或者1结果一致
		belta             手动局部自适应阈值，取值范围：【-255,255】
		Output:
		dstImage        : 输出二值化后图像
		value           :输出阈值
		Return: 成功返回0,其他返回值见错误码
		**********************************************************************************************/
		long AutoThreshold(SciImage &srcImage, SciROIArray &ROIArray, SciImage *dstImage, int lightOrDark, int autoThresholdType, int kernelSize, int belta, int checked, int *value);


		/**********************************************************************************************
		Function: CaculateHist
		Description: 统计当前图像的直方图数据
		Input:
		srcImage         输入源图像。
		ROI              ROI的范围。
		belta	         手动局部自适应阈值，取值范围：【-255,255】
		KernelSize       局部自适应二值化输出参数，邻域块的大小，该参数为奇数，如3,5,7,9......最小为3。KernelSize最大只能取到99，取值范围：【3，99】
		checked			 ROI外部区域是否置为0， 当选择0时，结果图：ROI内部是黑白结果图，外部是原图。
		选择1时，结果图：ROI内部是黑白结果图，外部是黑色，ROI为全图时，为0或者1结果一致
		Output:
		histogramData    输出直方图数据变量数组。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long CaculateHist(SciImage &srcImage, SciROI &ROI, SciVarArray *histogramData);

		/**********************************************************************************************
		Function: DynThreshold
		Description: 动态阈值二值化
		Input:
		srcImage              输入待处理原图像
		filterImage           输入原图像经过预处理之后的图像
		ROI                   ROI的范围。
		lightOrDark            输入目标区域
		checked           ROI外部区域是否置为0， 当选择0时，结果图：ROI内部是黑白结果图，外部是原图。
		选择1时，结果图：ROI内部是黑白结果图，外部是黑色，ROI为全图时，为0或者1结果一致
		belta             局部自适应阈值，取值范围：【-255,255】
		Output:
		dstImage        : 输出二值化后图像
		value           :输出阈值
		Return: 成功返回0,其他返回值见错误码
		**********************************************************************************************/
		long DynThreshold(SciImage &srcImage, SciImage &filterImage, SciROI &ROI, SciImage *dstImage, int lightOrDark, int belta, int checked);

		/**********************************************************************************************
		Function: HysteresisThreshold
		Description: 滞后阈值二值化
		Input:
		srcImage              输入待处理原图像（一般是输入经过了边缘处理得到的边缘图）
		ROI                   ROI的范围。
		lowvalue              输入最小阈值，低于该值的点设置为0,范围是[0-255]
		highvalue             输入最大阈值，高于该值的点设置为255,范围是[0-255]
		maxlenth              输入最大距离，介于高低阈值之间的点是安全点，根据安全点到亮点（255）的距离判断是否将安全点设置为亮点。取值最小为0,最大会图像最大的边。
		checked               ROI外部区域是否置为0， 当选择0时，结果图：ROI内部是黑白结果图，外部是原图。
		选择1时，结果图：ROI内部是黑白结果图，外部是黑色，选择2时，结果图：ROI内部是黑白结果图，外部是白色。
		Output:
		dstImage        : 输出二值化后图像
		Return: 成功返回0,其他返回值见错误码
		**********************************************************************************************/
		long HysteresisThreshold(SciImage &srcImage, SciROI &ROI, SciImage *dstImage, int lowValue, int highValue, int maxLenth, int checked);
	private:
		void *pVar;

	};
}