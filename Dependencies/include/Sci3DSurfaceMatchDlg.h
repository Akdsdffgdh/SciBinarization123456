#pragma once

#include "SciData.h"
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


namespace SCIMV
{


	//////界面类
	class SCI_DLL_EXPORTS Sci3DSurfaceMatchDlg
	{
	public:
		Sci3DSurfaceMatchDlg();
		~Sci3DSurfaceMatchDlg();

	public:
		//显示3D匹配对话框
		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示3D曲率匹配处理界面
		Input:
		- image                输入待匹配的图片。
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciRangeImage &image);
		/**********************************************************************************************
		Function: SetParam
		Description:设置参数
		Input:
		- templateImg          模板图 
		- mask				   模板图屏蔽区域mask, 只支持roi类型
		- ROI                  对于待匹配图ROI，目前只支持正矩形，, 可框选ROI部分进行匹配 或者不设定undef 全图匹配
		- numFeaturePoints	   用于匹配计算的模板特征点个数，越大越慢，但是太小，可能错过最优解。图小，特征少，可以设置小一点。 取值范围【10， 500】默认值：40
		- sampleRate		   采样步长，取值范围【1， (templateImgCols*templateImgRows - 1)]】  默认值：2
		- icpIteration         ICP计算次数，越大越慢，但是太小，可能错过最优解，取值范围【1， 50】默认值 : 10
		- searchRadius         特征点搜索半径，计算公式 = 倍数 * AveragePixelDistance，取值范围 (0, (min[templateImgCols， templateImgRows] * AveragePixelDistance)】 默认为 15 * AveragePixelDistance
		- numResult            输出最大结果数 取值范围【1， 100】，默认为5
		- minScore             输出结果评估分数最小值，只输出大于此分数的结果，取值范围【0， 100】，默认值：50
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long SetParam(SciRangeImage &templateImg, SciROI &mask, SciROI &ROI, int numFeaturePoints, int sampleRate, int icpIteration, double searchRadius, int numResult, int minScore, int mode);
		/**********************************************************************************************
		Function: GetParam
		Description:获取参数值
		Output:
		- templateImg          模板图
		- mask				   模板图屏蔽区域mask， 只支持mask类型
		- ROI                  对于待匹配图ROI， 目前只支持正矩形，, 可框选ROI部分进行匹配 或者不设定undef 全图匹配
		- numFeaturePoints	   匹配计算的特征点个数 （通过特征点ICP匹配）越大越慢，但是太小，可能错过最优解。图小，特征少，可以设置小一点。 默认值：40
		- sampleRate		   采样步长 默认为2
		- icpIteration         ICP计算次数，越大越慢，但是太小，可能错过最优解，默认值 : 10
		- searchRadius         特征点搜索半径，计算公式 = 倍数 * AveragePixelDistance， 推荐值 15 * AveragePixelDistance
		- numResult            输出最大结果数， 默认为 5
		- minScore             匹配结果评价系数最小值，只输出大于此分数的结果，默认为50
		- mode                 匹配模式，0：模板图为全局图， 待匹配为局部图， 1：模板图为单个目标，待匹配为多个目标
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long GetParam(SciRangeImage *templateImg, SciROI *mask, SciROI *ROI, int *numFeaturePoints, int *sampleRate, int *icpIteration, double *searchRadius, int *numResult, int *minScore, int *mode);
		/**********************************************************************************************
		Function: Execute
		Description: 配合 SetParam 函数使用, 执行函数
		Input:
		- srcImage             输入待匹配图像
		Output:
		- angelValue           输出沿x，y， z轴的旋转角，范围[0,360]
		- shiftValue           输出沿x，y，z轴上的平移量
		- confidence           匹配结果评价分数
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long Execute(SciRangeImage &srcImage, SciVector3dArray *angelValue, SciVector3dArray *shiftValue, Sci3DDoubleArray *confidence);

	private:
		void *pVar;


	};

	//算法类
	class SCI_DLL_EXPORTS Sci3DSurfaceMatch
	{

	public:
		Sci3DSurfaceMatch(void);
		~Sci3DSurfaceMatch(void);


	public:
		/******************************************************************************************************************
		Function：CreateTemplate
		Description：创建匹配模板
		Input：
		-templateImage         采样后图片
		-mask				   模板图屏蔽区域mask， 支持正矩形、斜矩形、mask类型、多边形、圆、椭圆，undef
		-sampleStep		       采样步长，取值范围（0， min(templateImgCols, templateImgRows))  默认值：2
		-searchRadius          特征点搜索像素半径，以图像上某一点为基准点，像素半径内确认此基准点是否为特征点，取值范围大于 0，推荐值：15	
		-numFeaturePoints	   匹配计算的特征点个数 （通过特征点ICP匹配）越大越慢，但是太小，可能错过最优解。图小，特征少，可以设置小一点。取值范围大于0，推荐值：40
		
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long CreateTemplate(SciRangeImage &templateImage, SciROI &mask, int sampleStep, double searchRadius, int numFeaturePoints);
		/******************************************************************************************************************
		Function：Match
		Description：深度图匹配, 原理为深度图曲率特征提取，通过提取的特征点调用ICP算法进行匹配。	需在CreateTemplate后调用
		Input：
		-srcRangeImage		  待匹配深度图数据
		-roi                  输入匹配ROI，支持正矩形，斜距形，多边形，圆形，椭圆形，undef
		-numMatch             粗匹配结果个数，应为matchCount的倍数，取值范围大于0，推荐值 20*matchCount
		-pairDistance         粗匹配使用特征点对的像素距离阈值，取值范围大于0，默认 2
		-pairAngle            粗匹配使用特征点对的角度阈值，取值范围【0， 360】 默认20
		-sampleType           精匹配前采样类型，0为均匀采样，1为几何采样，推荐值 1
		-numSampledPoints     采样后总点数用于精匹配，取值范围【1000， 图像总点数】。推荐值 2000
		-icpIteration         精匹配ICP计算次数，越大越慢，但是太小，可能错过最优解，取值范围【1， 50】默认值 : 10, 快速匹配模式推荐次数为 5， 标准匹配模式推荐次数为 10， 精确匹配推荐次数为20
		-matchCount           最大匹配个数 取值范围大于0，默认为1
		-minMatchScore        筛选最低得分[1, 100]
		-overlapRatio         多个目标之间不重叠的距离比值[1,100]， 推荐 50
		Output:
		-matchedAngleArray           输出沿x，y， z轴的旋转角，范围[0,360]
		-matchedShiftArray           输出沿x，y，z轴上的平移量
		-matchedCenterArray          输出对应目标的深度图坐标
		-matchedScoreArray			 匹配得分数组
		-errorArray                  匹配结果误差rmse，开根号（距离平方/点数）

		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long Match(SciRangeImage &srcRangeImage, SciROI &roi, int numMatch, double pairDistance, double pairAngle, int sampleType, int numSampledPoints, int icpIteration, int matchCount, int minMatchScore, int overlapRatio, SciVector3dArray *matchedAngleArray, SciVector3dArray *matchedShiftArray,
			SciPointArray *matchedCenterArray, Sci3DDoubleArray *matchedScoreArray, Sci3DDoubleArray *errorArray = NULL);

		/**********************************************************************************************
		Function: GetTemplateFeaturePoints
		Description: 获取当前模板的特征点,需在创建模板之后才有结果
		Output:
		-featurePoints        模板的有效特征点

		Return: 成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetTemplateFeaturePoints(SciVector3dArray *featurePoints);	


		/**********************************************************************************************
		Function: GetSrcImgFeaturePoints
		Description: 获取当前匹配图像的特征点，需要在创建模板后调用，两者通用参数，但获取特征点数是根据两者图像大小关系而定
		Input:
		srcRangeImage	      输入匹配深度图像
		ROI                   输入匹配ROI，支持正矩形，斜距形，多边形，圆形，椭圆形，undef
		Output:
		-featurePoints        匹配图像的有效特征点

		Return: 成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetSrcImgFeaturePoints(SciRangeImage &srcRangeImage, SciROI &ROI, SciVector3dArray *srcFeaturePoints);

		/**********************************************************************************************
		Function:     SetOriginPosition
		Description:  设置目标点的位置（相对于模板），如果不调用该函数，则默认目标点是模板的中心点
		Input:
		x              目标点的x坐标
		y              目标点的y坐标
		z              目标点的z坐标
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SetOriginPosition(float x, float y, float z);

		/**********************************************************************************************
		Function:     GetMatchedOriginPosition
		Description:  获取指定点的匹配结果
		Output:
		matchedOrigin           匹配结果
		Return:       成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long GetMatchedOriginPosition(SciVector3dArray *matchedOrigin);

		/**********************************************************************************************
		Function:    SaveFile
		Description: 将图片和mask存入文件中
		Input:
		templateImage         模板图像
		mask                  模板mask
		filePath              储存文件路径, 文件类型为xml
		Output:	
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long SaveFile(SciRangeImage &templateImage, SciROI &mask, SciVar &filePath);

		/**********************************************************************************************
		Function:    LoadFile
		Description: 加载文件读取模板图像和mask
		Input:
		filePath       文件路径，文件格式为xml
		Output:
		templateImage         模板图像
		mask                  模板mask
		Return:      成功返回0，其他返回参见错误码。
		***********************************************************************************************/
		long LoadFile(SciRangeImage *templateImage, SciROI *mask, SciVar &filePath);

	private:
		void *pVar;




	};


}