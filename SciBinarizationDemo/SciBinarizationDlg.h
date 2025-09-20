#pragma once

#include <QtCore/qglobal.h>
#include<SciData.h>

#ifndef BUILD_STATIC
# if defined(SCIBINARIZATION_LIB)
#  define SCIBINARIZATION_EXPORT Q_DECL_EXPORT
# else
#  define SCIBINARIZATION_EXPORT Q_DECL_IMPORT
# endif
#else
# define SCIBINARIZATION_EXPORT
#endif

// 错误码
#define  SCI_OK                                  0                //Handle Success.
#define  SCI_ERR_DIALOG_CANCEL                   2                //Cancel Dialog ,The Parameters cannot Save.
#define  SCI_ERR_BINARIZATION                    3                //Fail to Binarization. 
#define  SCI_ERR_EMPTY_IMG                       1100001          //Image is empty.
#define  SCI_ERR_ROI_TYPE                        1100002          //Wrong type of ROI.            
#define  SCI_ERR_ROI_BOUNDS                      1100003          //ROI out of bounds.
#define  SCI_ERR_NOT_SUPPORT_GRAYIMG             1100004          //Does not support single channel gray image.
#define  SCI_ERR_NOT_SUPPORT_COLORIMG            1100005          //Does not support multi channels color image.
#define  SCI_ERR_NOT_SUPPORT_CURIMAGE_CHANNELS   1100006          //Does not support the current channel of the image
#define  SCI_ERR_INPARA_LENGTH					 1100007          //Incorrect length of input paras.
#define  SCI_ERR_INPARA_1            	         1100008          //Incorrect value of input para 1.
#define  SCI_ERR_INPARA_2            	         1100009          //Incorrect value of input para 2.
#define  SCI_ERR_INPARA_3            	         1100010          //Incorrect value of input para 3.
#define  SCI_ERR_INPARA_4            	         1100011          //Incorrect value of input para 4.
#define  SCI_ERR_INPARA_5            	         1100012          //Incorrect value of input para 5.
#define  SCI_ERR_INPARA_6           	         1100013          //Incorrect value of input para 6.
#define  SCI_ERR_INPARA_7            	         1100014          //Incorrect value of input para 7.
#define  SCI_ERR_INPARA_8            	         1100015          //Incorrect value of input para 8.
#define  SCI_ERR_INPARA_9            	         1100016          //Incorrect value of input para 9.
#define  SCI_ERR_INPARA_10            	         1100017          //Incorrect value of input para 10.

// 图像二值化阈值计算方法枚举
enum  ThresholdMethod
{
    MANUAL,     // 手动阈值：使用用户指定的固定阈值
    OTSU,       //Otsu算法：基于类间方差最大化的自动阈值方法
    TRIANGLE    //三角形算法：基于直方图形状的自动阈值方法
};

//对外接口层
//界面类
class SCIBINARIZATION_EXPORT SciBinarizationDlg 
{
public:
	 SciBinarizationDlg();
	~SciBinarizationDlg(); 

	//显示二值化对话框
	/**********************************************************************************************
	Function: ShowDialog
	Description: 显示二值化界面
	Input:
		image (SciImage): 输入要处理的图片。
	Return: 成功返回0，其他返回值见错误码
	**********************************************************************************************/
	long ShowDialog(SciImage& image);
	
	//设置和获取算子参数
	/**********************************************************************************************
	Function: SetParam
	Description: 设置二值化算子参数
	Input:
		targetType       (int):  二值化后图像的目标区域颜色，0表示白色区域，1表示黑色区域。
		thresholdMethod  (int):  二值化的方法。"0"表示手动二值化，"1"表示大津法二值化，"2"表示谷底最小值二值化。
		lowerThreshold   (int):  手动二值化输入参数，低阈值取值的大小，16U范围是[0 65535]，8U图范围是[0,255]，自动二值化数值设置无效。
		highThreshold    (int):  手动二值化输入参数，高阈值取值的大小，16U范围是[0 65535]，8U图范围是[0,255]，自动二值化数值设置无效。
		Return: 成功返回0,其他返回值见错误码
		**********************************************************************************************/
	long SetDlgParam(ThresholdMethod method, bool invert, int thresholdMin, int thresholdMax);

	// 设置参数到界面控件
	/**********************************************************************************************
	Function: SetParam
	Description: 设置二值化算子参数
	Input:
			params              (SciBinarizationParams):    二值化参数结构。
	Return: 成功返回0,失败返回-1
	**********************************************************************************************/
	long GetDlgParam(ThresholdMethod* method, bool* invert, int* thresholdMin, int* thresholdMax);

	/**********************************************************************************************
	Function：Execute
	Description：执行函数
	Input：
		image    (SciImage): 输入待处理图像。
	Output：
		dstImage (SciImage): 输出二值化后图像。
	Return：成功返回0，其他见错误码表
	***********************************************************************************************/
	long Execute(SciImage& image, SciImage* dstImage);

private:

	void* pVar;

};

//算法类
class SCIBINARIZATION_EXPORT SciBinarization
{
public:
	SciBinarization();
	~SciBinarization();  

	long SciBinarizate(SciImage& srcImage, SciImage* dstImage, ThresholdMethod method, bool invert, int thresholdMin, int thresholdMax);

	/**********************************************************************************************
		Function: CaculateHist
		Description: 统计当前图像的直方图数据
		Input:
			srcImage         (SciImage):    输入源图像。
			ROI              (SciROI):      ROI的范围。
		Output:
			histogramData    (SciVarArray): 输出直方图数据变量数组。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
	long SciCaculateHist(SciImage& srcImage, SciROI& ROI, SciVarArray* histogramData);

private:

};
