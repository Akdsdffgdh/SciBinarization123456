#ifndef SCICOLORMATCHDLG_H
#define SCICOLORMATCHDLG_H
#include "SciData.h"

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

enum SciColorSensitivilyType
{
	SCI_COLORSENSITIVILY_LOW = 0,
	SCI_COLORSENSITIVILY_MEDIUM,
	SCI_COLORSENSITIVILY_HIGH
};

namespace SCIMV
{

	class SCI_DLL_EXPORTS SciColorMatchDlg
	{
	public:
		SciColorMatchDlg();
		~SciColorMatchDlg();

		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示算子界面
		Input:
		image					输入图像
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciImage &image);

		/******************************************************************************************************************
		Function: SetParam
		Description: 设置对话框界面参数。
		Input:
		templateImage       用作比较的模板图像
		mask                用于屏蔽模板图像的mask
		ROI                 感兴趣的匹配区域
		minScore            匹配的得分,范围：[40，100]
		matchCount          设定匹配的对象的个数:范围：[1，100]
		overlapRatio        多个匹配目标之间不重叠的距离比值,范围:[1,100]
		startAngle          搜索起始角度,范围：[-180, 180]°，必须小于等于endAngle
		endAngle            搜索终止角度,范围：[-180, 180]°，必须大于等于startAngle
		angleStep           角度步长，范围：[1, 10]
		pyramidLevel        分解级数；[-1,7] -1表示自动分层
		colorSensitivily	颜色灵敏度，范围：[0,2]
		Return: 成功返回0，其他返回参见错误码。
		******************************************************************************************************************/
		long SetParam(SciImage &templateImage, SciROI &mask, SciROI &ROI, int minScore, int matchCount,
			int overLapRatio, int startAngle, int endAngle, int angleStep, int pyramidLevel, int colorSensitivily);

		/******************************************************************************************************************
		Function: GetParam
		Description: 获取对话框界面参数。
		Output:
		templateImage        用作比较的模板图像
		mask                 用于屏蔽模板图像的mask,mask是选中最终用作模板计算的区域
		ROI                  感兴趣的匹配区域
		minMatchScore        匹配的得分
		matchCount           匹配的对象的个数
		overlapRatio         多个目标之间不重叠的距离比值
		startAngle           搜索起始角度
		endAngle             搜索终止角度
		angleStep            角度步长
		pyramidLevel         分解级数
		colorSensitivily	 颜色灵敏度
		Return: 成功返回0，其他返回参见错误码。
		******************************************************************************************************************/
		long GetParam(SciImage *templateImage, SciROI *mask, SciROI *ROI, int *minMatchScore, int *matchCount,
			int *overlapRatio, int *startAngle, int *endAngle, int *angleStep, int *pyramidLevel, int *colorSensitivily);

		/******************************************************************************************************************
		Function: Execute
		Description: 在输入的图像中利用颜色匹配原理，匹配目标，并输出符合要求的得分、位置和角度
		Input:
		image			   输入的图像
		Output:
		matchedCenter      匹配的对象的坐标点
		matchedAngle       匹配的对象的相对旋转角度
		matchedScore       匹配的对象的得分
		Return: 成功返回0，其他返回参见错误码。
		******************************************************************************************************************/
		long Execute(SciImage &image, SciPointArray *matchedCenter, SciVarArray *matchedAngle, SciVarArray *matchedScore);

	private:
		void* pVar;
	};

	class SCI_DLL_EXPORTS SciColorMatch
	{
	public:
		SciColorMatch();
		~SciColorMatch();

		/******************************************************************************************************************
		Function: CreateTemplate
		Description: 对输入的模版图像进行处理，为匹配打下基础
		Input:
		srcImage				输入图像
		mask					模板mask
		pyramidLevel			分解级数，[-1,7] -1表示自动分层
		colorSensitivily		颜色灵敏度，范围：[0,2]
		Output:
		templateImage			各层模板信息
		Return: 成功返回0，其他返回参见错误码。
		******************************************************************************************************************/
		long CreateTemplate(SciImage &srcImage, SciROI &mask, int pyramidLevel, int colorSensitivily, SciImageArray *templateImage);

		/******************************************************************************************************************
		Function: Match
		Description: 在输入的图像中利用彩色匹配原理，匹配目标，并输出符合要求的得分、位置和角度
		Input:
		srcImage				输入的图像
		templateImage			输入各层模板图像
		ROI						待匹配区域
		minScore				匹配的得分阈值，范围：[40, 100］。建议值60
		matchCount				设定匹配的对象的个数，范围：[1, 100]，建议值1
		overlapRatio            多个匹配目标之间不重叠的距离比值,范围:[1,100]
		startAngle              搜索起始角度,范围：[-180, 180]°，必须小于等于endAngle
		endAngle                搜索终止角度,范围：[-180, 180]°，必须大于等于startAngle
		angleStep               角度步长，范围：[1, 10]
		Output:
		matchedCenter			匹配的对象的坐标点
		matchedAngle			匹配的对象的相对旋转角度
		matchedScore			匹配的对象的得分
		Return:成功返回0，其他返回参见错误码。
		******************************************************************************************************************/
		long Match(SciImage &srcImage, SciImageArray &templateImage, SciROI &ROI, int minScore, int matchCount,
			int overLapRatio, int startAngle, int endAngle, int angleStep,  SciPointArray *matchedCenter,
			SciVarArray *matchedAngle, SciVarArray *matchedScore);

		/**********************************************************************************************
		Function:    SaveFile
		Description: 将图片和mask存入文件中
		Input:
		templateImage         模板图像
		mask                  模板mask
		Output:
		filePath       文件路径
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SaveFile(SciImage &templateImage, SciROI &mask, SciVar *filePath);

		/**********************************************************************************************
		Function:    LoadFile
		Description: 加载文件读取模板图像和mask
		Input:
		filePath       文件路径
		Output:
		templateImage         模板图像
		mask                  模板mask
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long LoadFile(SciImage *templateImage, SciROI *mask, SciVar &filePath);

	private:
		void *pVar;
	};
}
#endif // SCICOLORMATCHDLG_H
