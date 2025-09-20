#pragma once
#include "SciData.h"

#define SCI_DLL_EXPORTS __declspec(dllexport)
namespace SCIMV
{
	class SCI_DLL_EXPORTS SciContourMatchDlg
	{
	public:
		SciContourMatchDlg();

		~SciContourMatchDlg(void);

	private:
		void *pVar;

	public:
		/**********************************************************************************************
		Function:    ShowDialog
		Description: 显示对话框界面。
		Input image: 源图像
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long ShowDialog(SciImage &image);

		/**********************************************************************************************
		Function:    SetParam
		Description: 设置对话框界面参数。
		Input:       templateImage     匹配模板图像；
		mask              输入模版屏蔽的mask
		ROI               需匹配的ROI区域
		polarity          极性，0：需要极性一致，1：表示忽略极性，2：表示忽略局部极性
		pyramidLevel      金字塔分级层数,范围：[-1,10]；-1：自动分层
		filtercoef        滤波系数[0.1,50]
		contrast          用来提取模板轮廓的对比度
		minContrast       用来剔除匹配图像噪声的最小对比度，此值小于等于contrast
		minContourLenth   轮廓的最小长度， 范围：[1,100000],默认值：30；
		maxContourLenth   轮廓的最大长度， 范围：[1,100000],默认值：100000；
		startAngle        搜索起始角度， 范围：[-180,180]°；
		angleExtent       搜索角度范围,范围：[0,360]；
		angleStep         角度步长，范围：[1-10]；
		matchCount        所需返回匹配的对象的个数，范围：[1-~）；
		greediness        匹配贪婪系数，范围：[0,1],值越小越安全，但速度越慢，值越大速度越快，但是可能漏掉目标
		overlapRatio      多个匹配目标之间不重叠的距离比值，范围：[0-100]；
		minScore          最小匹配得分，范围：[1-100]；
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetParam(SciImage &templateImage, SciROI &mask, SciROI &ROI,int polarity, int pyramidLevel, float filtercoef,int contrast, int minContrast, int minContourLenth, int maxContourLenth,
			int startAngle, int angleExtent, int angleStep, int matchCount, float greediness, int overlapRatio, int minScore);

		/**********************************************************************************************
		Function:    GetParam
		Description: 获取对话框界面参数。
		Output:      templateImage     匹配模板图像；
		mask              模版屏蔽的mask
		ROI               需匹配的ROI区域
		polarity          极性，0：需要极性一致，1：表示忽略极性，2：表示忽略局部极性
		pyramidLevel      金字塔分级层数；
		filtercoef        滤波系数
		contrast          用来提取模板轮廓的对比度
		minContrast       用来剔除匹配图像噪声的最小对比度，此值小于等于contrast
		minContourLenth   轮廓的最小长度
		maxContourLenth   轮廓的最大长度
		startAngle        搜索起始角度
		angleExtent       搜索角度范围,范围：[0,360]；
		angleStep         角度步长
		matchCount        所需返回匹配的对象的个数
		greediness        匹配贪婪系数，范围：[0,1],值越小越安全，但速度越慢，值越大速度越快，但是可能漏掉目标
		overlapRatio      多个匹配目标之间不重叠的距离比值
		minScore          最小匹配得分
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetParam(SciImage *templateImage, SciROI *mask, SciROI *ROI, int *polarity, int *pyramidLevel, float *filtercoef, int *contrast, int *minContrast, int *minContourLenth, int *maxContourLenth,
			int *startAngle, int *angleExtent, int *angleStep, int *matchCount, float *greediness, int *overlapRatio, int *minScore);

		/**********************************************************************************************
		Function:     SetOriginPosition
		Description:  设置目标点的位置（相对于模板），如果不调用该函数，则默认目标点是模板的中心点
		Input:
		x             目标点的横坐标
		y             目标点的纵坐标
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetOriginPosition(float x, float y);

		/**********************************************************************************************
		Function:     GetOriginPosition
		Description:  获取目标点的位置（相对于模板），如果不调用SetOriginPosition函数，则默认目标点是模板的中心点
		Output:
		x              目标点的横坐标
		y               目标点的纵坐标
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetOriginPosition(float *x, float *y);

		/**********************************************************************************************
		Function:     Execute
		Description:  在输入的图像中利用形状匹配原理，匹配目标，并输出符合要求的角度，得分和位置
		调用次函数前必须先调用CreatTemplate训练模版。
		Input:
		srcImage          输入的图像
		Output:
		matchedCenter       匹配的对象的坐标点
		matchedAngle        匹配的对象的相对旋转角度
		matchedScore        匹配的对象的得分
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Execute(SciImage &srcImage, SciPointArray *matchedCenter, SciVarArray *matchedAngle, SciVarArray *matchedScore);

		/**********************************************************************************************
		Function:     GetTemplateContours
		Description:  获取当前模板显示的轮廓

		Output:
		contours  模板的有效轮廓
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetTemplateContours(SciContourArray *contours);

		/**********************************************************************************************
		Function:     GetMatchedOriginPosition
		Description:  获取指定点的匹配结果
		调用次函数前必须先调用Execute,并且需要调用SetOriginPosition才有结果。
		Output:
		matchedOrigin       匹配的对象的坐标点
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetMatchedOriginPosition(SciPointArray *matchedOrigin);
		/**********************************************************************************************
		Function:     GetContoursMatchingResult
		Description:  获取轮廓匹配后的结果

		Input:
		contours          模板轮廓
		matchedCenter     匹配中心点
		matchedAngle      匹配角度
		Output:
		resultContours    匹配的轮廓结果

		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetContoursMatchingResult(SciContourArray &contours, SciPoint matchedCenter, double matchedAngle, SciContourArray *resultContours);
	};

	class SCI_DLL_EXPORTS SciContourMatch
	{

	private:
		void *pVar;

	public:
		SciContourMatch(void);
		~SciContourMatch(void);

		/***********************************************************************************************
		Function:    CreateTemplate
		Description: 创建（训练）模版, 获得各层模版轮廓以及顶层用于匹配的轮廓
		Input:       templateImage     输入的模版
		mask              屏蔽模版区域
		polarity          极性，0：需要极性一致，1：表示忽略极性，2：表示忽略局部极性
		pyramidLevel      金字塔分级层数,范围：[-1,10]；-1：自动分层
		filtercoef        滤波系数[0.1,50]
		contrast          用来提取模板轮廓的对比度
		minContrast       用来剔除匹配图像噪声的最小对比度，此值小于等于contrast
		minContourLenth   轮廓的最小长度， 范围：[1,100000],默认值：30；
		maxContourLenth   轮廓的最大长度， 范围：[1,100000],默认值：100000；
		startAngle         搜索起始角度， 范围：[-180,180]°
		angleExtent       搜索角度范围,范围：[0,360]；
		angleStep         角度步长，范围：[1-10]
		Return:      成功返回0，其他返回参见错误码。
		***************************************************************************************************/
		long CreateTemplate(SciImage &templateImage, SciROI &mask, int polarity, int pyramidLevel, float filtercoef, int contrast, int minContrast, int minContourLenth, int maxContourLenth,
			int startAngle, int angleExtent, int angleStep);

		/***********************************************************************************************
		Function:    CreateTemplate
		Description: 根据编辑后的轮廓，进行训练后，得到各层的轮廓以及顶层匹配的轮廓
		Input:       EditedContours    输入的模版轮廓
		templateRows      提取轮廓的模板的高度
		templateCols       提取轮廓的模板的宽度
		pyramidLevel      金字塔分级层数,范围：[-1,10]；-1：自动分层
		startAngle        搜索起始角度， 范围：[-180,180]°
		angleExtent       搜索角度范围,范围：[0,360]；
		angleStep         角度步长，范围：[1-10]
		Return:      成功返回0，其他返回参见错误码。
		***************************************************************************************************/
		long CreateTemplate(SciContourArray EditedContours, int templateRows, int templateCols, int pyramidLevel,
			int startAngle, int angleExtent, int angleStep);


		/**********************************************************************************************
		Function:     Match
		Description:  在输入的图像中利用形状匹配原理，匹配目标，并输出符合要求的目标的个数，得分和位置
		调用次函数前必须先调用CreatTemplate训练模版。
		Input:        srcImage          输入的图像
		ROI               待匹配区域
		matchCount        所需返回匹配的对象的个数，范围：[1-)
		overlapRatio      多个匹配目标之间不重叠的距离比值，范围：[0-100]
		minScore          最小匹配得分，范围：[1-100]
		Output:       matchedCenter       匹配的对象的坐标点
		matchedAngle        匹配的对象的相对旋转角度
		matchedScore        匹配的对象的得分
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Match(SciImage &srcImage, SciROI &ROI, int matchCount, float greediness, int overLapRatio, int minScore, SciPointArray *matchedCenter, SciVarArray *matchedAngle, SciVarArray *matchedScore);

		/**********************************************************************************************
		Function:     Match
		Description:  在输入的轮廓中利用形状匹配原理，匹配目标，并输出符合要求的目标的个数，得分和位置
		调用次函数前必须先调用CreatTemplate训练模版。
		Input:        srcContours       用于匹配的轮廓
		templateContours  用于匹配的模板轮廓信息
		srcRows           输入的用于匹配的轮廓所在在的图像的高度
		srcCols           输入的用于匹配的轮廓所在在的图像的宽度
		matchCount        所需返回匹配的对象的个数，范围：[1-)
		overlapRatio      多个匹配目标之间不重叠的距离比值，范围：[0-100]
		minScore          最小匹配得分，范围：[1-100]
		Output:           matchedCenter       匹配的对象的坐标点
		matchedAngle      匹配的对象的相对旋转角度
		matchedScore      匹配的对象的得分
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long Match(SciContourArray &srcContours, int srcRows, int srcCols, int matchCount, int overLapRatio, int minScore,
			SciPointArray *matchedCenter, SciVarArray *matchedAngle, SciVarArray *matchedScore);

		/**********************************************************************************************
		Function:     GetMatchedOriginPosition
		Description:  获取指定点的匹配结果
		Output:
		matchedOrigin           匹配结果
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetMatchedOriginPosition(SciPointArray *matchedOrigin);
		/**********************************************************************************************
		Function:     SetOriginPosition
		Description:  设置目标点的位置（相对于模板），如果不调用该函数，则默认目标点是模板的中心点
		Input:
		x              目标点的横坐标
		y               目标点的纵坐标
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetOriginPosition(float x, float y);


		/**********************************************************************************************
		Function:     GetTemplateContours
		Description:  获取当前模板显示的轮廓

		Output:
		contours  模板的有效轮廓
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetTemplateContours(SciContourArray *contours);

		/**********************************************************************************************
		Function:     GetTemplateContours
		Description:  获取当前模板显示的轮廓
		Input:
		templateImage  用于提取轮廓的图片
		mask           屏蔽区域，白色为屏蔽区域
		pyramidLevel      金字塔分级层数,范围：[-1,10]；-1：自动分层
		filtercoef        滤波系数[0.1,50]
		contrast          用来提取模板轮廓的对比度
		minContrast       用来剔除匹配图像噪声的最小对比度，此值小于等于contrast
		minContourLenth   轮廓的最小长度， 范围：[1,100000],默认值：30；
		maxContourLenth   轮廓的最大长度， 范围：[1,100000],默认值：100000；
		
		Output:
		contours  模板的有效轮廓
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetTemplateContours(SciImage &templateImage, SciROI &mask, int pyramidLevel,float filterCoef, int contrast, int minContrast, int minContourLenth, int maxContourLenth, SciContourArray *contours);
		/**********************************************************************************************
		Function:     GetContoursMatchingResult
		Description:  获取轮廓匹配后的结果

		Input:
		contours          模板轮廓
		matchedCenter     匹配中心点
		matchedAngle      匹配角度
		Output:
		resultContours    匹配的轮廓结果

		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetContoursMatchingResult(SciContourArray &contours, SciPoint matchedCenter, double matchedAngle, SciContourArray *resultContours);


		/**********************************************************************************************
		Function:     GetAutoPyramidLevel
		Description:  获取自动金字塔层数

		Input:
	    templateImage     输入的模版图像
		mask              屏蔽模版区域
		contrast          用来提取模板轮廓的对比度
		minContrast       用来剔除匹配图像噪声的最小对比度，此值小于等于contrast
		minContourLenth   轮廓的最小长度， 范围：[1,100000],默认值：30；
		maxContourLenth   轮廓的最大长度， 范围：[1,100000],默认值：100000；
		
		Output:
		PyramidLevel    金字塔级数

		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetAutoPyramidLevel(SciImage& tempImage, SciROI &mask,float filterCoef, int contrast, int minContrast, int minContourLenth, int maxContourLenth, int*PyramidLevel);
		long SaveFile(SciImage &templateImage, SciROI &mask, SciVar *filePath);
		long LoadFile(SciImage *templateImage, SciROI *mask, SciVar &filePath);
	};
}

