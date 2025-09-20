#pragma once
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

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciOCRDlg
	{
	public:
		SciOCRDlg();
		~SciOCRDlg();
		/****************************************************************************************************************************
		*Function: 设置界面参数
		*Input:
		ROI               感兴趣区域
		greyType         检测目标与手动阈值范围关系；0：阈值范围内，1：阈值范围外
		threshMethod     二值化方式；0：手动二值化，1：自动二值化
		resizeSize       采样的尺寸，[1-50]，1表示原图， 其他数字表示缩小比例,针对大图，小图建议设置为1
		filterMethod     滤波方法 0：高斯, 1：中值,2:均值 
		filterSize       滤波核尺寸 [1, 127]的奇数，滤波核为1时不启用滤波
		threshOffset     手动二值化偏移量 8U图：[0, 127]， 16U图：[0, 65535/2]，保留滤波图片与原图差值在偏移量内的点
		threshLow        手动二值化的低阈值 8U图：[0，255], 16U图：[0, 65535]
		threshHigh       手动二值化的高阈值 8U图：[0，255], 16U图：[0, 65535]
		morphMethod      对目标进行形态学的方法；0：膨胀，1：腐蚀
		morphSize        形态学核尺寸，范围[3，50]
		iterations       形态学操作执行的次数 范围[0，50]
		minArea          目标区域面积的最小值 范围[1，1000000]
		maxArea          目标区域面积的最大值 范围[1，1000000]
		minWidth         目标区域的最小宽度   范围[1，1000000]
		maxWidth         目标区域的最大宽度   范围[1，1000000]
		colElemDist      列间元素之间的最小距离，大于该距离则认为是两个独立的元素，否则就进行合并 范围[1，1000000]
		rowElemDist      行间元素之间的最小距离，大于该距离则认为是两个独立的元素，否则就进行合并 范围[1，1000000]
		charMinWidth     字符的最小宽度 范围[1，1000000]
		charMaxWidth     字符的最大宽度 范围[1，1000000]
		charMinHeight    字符的最小高度 范围[1，1000000]
		charMaxHeight    字符的最大高度 范围[1，1000000]
		modelPath        模型的路径
		replaceChar      替换字符
		minScore         识别得分 范围[0，100]
		isPreTrained     是否使用预训练模型， true：使用，false：不使用，优先级大于modelPath
		languageType     识别的语言类型， 0：中文(包括中、英语、数字)，1：英语（包括英文、数字）
		charType         字符识别的方式， 0：单个字符，1：单行字符
		注： isPreTrained、languageType、charType是预训练模型的参数，且仅支持正、斜矩形ROI;
		     这里的手动二值化适合那种复杂背景
		*******************************************************************************************************************************/
		long SetParam(SciROI &ROI, int greyType, int threshMethod, int resizeSize, int filterMethod, int filterSize, int threshOffset, int threshLow,
			int threshHigh, int morphMethod, int morphSize, int iterations, int minArea, int maxArea, int minWidth, int maxWidth, int colElemDist,
			int rowElemDist, int charMinWidth, int charMaxWidth, int charMinHeight, int charMaxHeight, SciVar &modelPath, SciVar &replaceChar,
			int minScore, bool isPreTrained = false, int languageType = 1, int charType = 0);


		/********************************************************************************************************************************
		*Function: 显示参数界面
		*Input:
		image     输入图像
		********************************************************************************************************************************/
		long ShowDialog(SciImage &image);


		/****************************************************************************************************************************
		*Function: 获取界面参数
		*outPut:
		ROI               感兴趣区域
		greyType         检测目标与手动阈值范围关系；0：阈值范围内，1：阈值范围外
		threshMethod     二值化方式；0：手动二值化，1：自动二值化
		resizeSize       采样的尺寸，[1-50]，1表示原图， 其他数字表示缩小比例,针对大图，小图建议设置为1
		filterMethod     滤波方法 0：高斯, 1：中值,2:均值 
		filterSize       滤波核尺寸 [1,127]的奇数，滤波核为1时不启用滤波
		threshOffset     手动二值化偏移量 8U图：[0, 127]， 16U图：[0, 65535/2]，保留滤波图片与原图差值在偏移量内的点
		threshLow        手动二值化的低阈值 8U图：[0，255], 16U图：[0, 65535]
		threshHigh       手动二值化的高阈值 8U图：[0，255], 16U图：[0, 65535]
		morphMethod      对目标进行形态学的方法；0：膨胀，1：腐蚀
		morphSize        形态学核尺寸，范围[3，50]
		iterations       形态学操作执行的次数 范围[0，50]
		minArea          目标区域面积的最小值 范围[1，1000000]
		maxArea          目标区域面积的最大值 范围[1，1000000]
		minWidth         目标区域的最小宽度   范围[1，1000000]
		maxWidth         目标区域的最大宽度   范围[1，1000000]
		colElemDist      列间元素之间的最小距离，大于该距离则认为是两个独立的元素，否则就进行合并 范围[1，1000000]
		rowElemDist      行间元素之间的最小距离，大于该距离则认为是两个独立的元素，否则就进行合并 范围[1，1000000]
		charMinWidth     字符的最小宽度 范围[1，1000000]
		charMaxWidth     字符的最大宽度 范围[1，1000000]
		charMinHeight    字符的最小高度 范围[1，1000000]
		charMaxHeight    字符的最大高度 范围[1，1000000]
		modelPath        模型的路径
		replaceChar      替换字符
		minScore         识别得分 范围[0，100]
		isPreTrained     是否使用预训练模型
		languageType     识别的语言类型， 0：中文，1：英语
		charType         字符识别的方式， 0：单个字符，1：单行字符
		*******************************************************************************************************************************/
		long GetParam(SciROI *ROI, int *greyType, int *threshMethod, int *resizeSize, int *filterMethod, int *filterSize, int *threshOffset,
			int *threshLow, int *threshHigh, int *morphMethod, int *morphSize, 			int *iterations, int *minArea, int *maxArea, int *minWidth, 
			int *maxWidth, int *colElemDist, int *rowElemDist, int *charMinWidth, int *charMaxWidth, int *charMinHeight, int *charMaxHeight,
			SciVar *modelPath, SciVar *replaceChar, int *minScore, bool *isPreTrained, int *languageType, int *charType);
		

		/**********************************************************************************************************************************
		*Function: 执行函数
		*InputPut:
		image             待检测图像

		*OutPut:
		resultString  识别字符串结果
		classificationScores 识别字符串的分类得分
		注：当isPreTrained = true, 且 charType = 1时，classificationScores无输出；
		*************************************************************************************************************************************/
		long Execute(SciImage &image, SciVar *resultString, SciVarArray *classificationScores);

	

	private:
	    void *pVar;	
	};



	class SCI_DLL_EXPORTS SciOCR
	{
	public:
		SciOCR();
		~SciOCR();
		/****************************************************************************************************************************
		*Function: 字符分割
		*Input:
		image            带分割的图片
		ROI              感兴趣区域
		greyType          检测目标与手动阈值范围关系；0：阈值范围内，1：阈值范围外
		threshMethod     二值化方式；0：手动二值化，1：自动二值化
		resizeSize       采样的尺寸，[1-50]，1表示原图， 其他数字表示缩小比例,针对大图，小图建议设置为1
		filterMethod     滤波方法 0：高斯, 1：中值,2:均值 
		filterSize       滤波核尺寸 [1, 127]的奇数，滤波核为1时不启用滤波
		threshOffset     手动二值化偏移量 8U图：[0, 127]， 16U图：[0, 65535/2]，保留滤波图片与原图差值在偏移量内的点
		threshLow        手动二值化的低阈值 8U图：[0，255], 16U图：[0, 65535]
		threshHigh       手动二值化的高阈值 8U图：[0，255], 16U图：[0, 65535]
		morphMethod      对目标进行形态学的方法；0：膨胀，1：腐蚀
		morphSize        形态学核尺寸，范围[3，50]
		iterations       形态学操作执行的次数 范围[0，50]
		minArea          目标区域面积的最小值 范围[1，1000000]
		maxArea          目标区域面积的最大值 范围[1，1000000]
		minWidth         目标区域的最小宽度   范围[1，1000000]
		maxWidth         目标区域的最大宽度   范围[1，1000000]
		colElemDist      列间元素之间的最小距离，大于该距离则认为是两个独立的元素，否则就进行合并 范围[1，1000000]
		rowElemDist      行间元素之间的最小距离，大于该距离则认为是两个独立的元素，否则就进行合并 范围[1，1000000]
		charMinWidth     字符的最小宽度 范围[1，1000000]
		charMaxWidth     字符的最大宽度 范围[1，1000000]
		charMinHeight    字符的最小高度 范围[1，1000000]
		charMaxHeight    字符的最大高度 范围[1，1000000]
		*Output
		imageArray       分割的字符图片数组
		region           分割region，可以为NULL则不计算
		rect2Array       字符位置的外接矩形，用ROI中的rect2表示，可以为Null则不输出
		*******************************************************************************************************************************/
		long SegCharacters(SciImage &image, SciROI &ROI, SciImageArray *imageArray, int greyType, int threshMethod, int resizeSize, int filterMethod,
			int filterSize, int threshOffset, int threshLow, int threshHigh, int morphMethod, int morphSize, int iterations, int minArea, 
			int maxArea, int minWidth, int maxWidth, int colElemDist, int rowElemDist, int charMinWidth, int charMaxWidth, int charMinHeight,
			int charMaxHeight, SciRegion *region = NULL, SciROIArray *rect2Array = NULL);


		/****************************************************************************************************************************
		*Function:		获取预处理后的二值图
		*Output:
		    image           预处理后的二值图		
		*******************************************************************************************************************************/
		long GetBinImage(SciImage *image);
		

		/****************************************************************************************************************************
		*Function: 增加多个样本
		*Input:
		images  待增加的样本图片数组
		labels  待增加的样本图片对应的标签数组
		*******************************************************************************************************************************/
		long AddSamples(SciImageArray &images, SciVarArray &labels);


		/****************************************************************************************************************************
		*Function: 增加单个样本
		*Input:
		image  待增加的样本图片
		label  待增加的样本图片对应的标签
		*******************************************************************************************************************************/
		long AddSample(SciImage &image, SciVar &label);


		/****************************************************************************************************************************
		*Function: 根据标准字体生成字符样本
		*Input:
			text           生成的字符对应的标签名
			faceName       选中的标准字体名称
			textSize       生成字符的像素大小 范围为【5，5000】，默认值100
			strikTimes     生成字符加粗迭代次数 【0，50】0表示不加粗
			isItalic       是否为斜体
		*Output
			images         生成的字符样本数组
		*******************************************************************************************************************************/
		long GenSample(SciImageArray *images, SciVarArray &text, SciVar &faceName, int textSize, int strikTimes, bool isItalic);


		/****************************************************************************************************************************
		*Function: 字符训练	
		*******************************************************************************************************************************/
		long Train();


		/****************************************************************************************************************************
		*Function: 字符识别
		*Input:
			imageArray					待识别的字符图片			
			minScore				 	最小识别分数
			replaceChar				    替换字符
		*Output
			resultString			    识别字符结果
			classificationScores        每张字符的识别分数
		*******************************************************************************************************************************/
		long Recognize(SciImageArray &imageArray, int minScore, SciVar &replaceChar, SciVarArray *resultString, SciVarArray *classificationScores);

		
		/****************************************************************************************************************************
		*Function: 加载模型文件
		*Input:
			modelPath					模型路径
		*******************************************************************************************************************************/
		long LoadFile(SciVar &modelPath);
		
		/****************************************************************************************************************************
		*Function: 删除指定类别的指定索引的样本
		*Input:
			name   每一类样本有一个名称，
			index  （索引为指定类别样本的索引） 每一类可能有多个样本，此处的index是指在这一类样本中对应的索引位置
		*******************************************************************************************************************************/
		long DeleteSample(SciVar &name, int index);
		
		/****************************************************************************************************************************
		*Function: 删除指定类别的所有样本
		*Input:
			name   每一类样本有一个名称，
		*******************************************************************************************************************************/
		long DeleteSamples(SciVar &name);
		
		/****************************************************************************************************************************
		*Function: 删除所有样本
		*******************************************************************************************************************************/
		long DeleteAllSamples();
		
		/****************************************************************************************************************************
		*Function: 	对某一类别重命名
		*Input:
			orgName  重命名前的名称
			replaceName  新名称
		*******************************************************************************************************************************/
		long ReName(SciVar &orgName, SciVar &replaceName);
		
		/****************************************************************************************************************************
		*Function: 		获取样本总数
		*Output:    sampleNum 输出样本总数
		*******************************************************************************************************************************/
		long GetSampleCount(int *sampleNum);
		
		/****************************************************************************************************************************
		*Function: 		获取类别总数
		*Output:    classNum 输出类别总数
		*******************************************************************************************************************************/
		long GetClassesCount(int *classNum);
		
		/****************************************************************************************************************************
		*Function: 		获取所有类名称
		*Output:    classArray 输出所有类名
		*******************************************************************************************************************************/
		long GetClassesName(SciVarArray *classArray);
		
		/****************************************************************************************************************************
		*Function: 		获取指定类别的样本数目
		*Input:     name      输入指定类别
		*Output:    sampleNum 输出样本数量
		*******************************************************************************************************************************/
		long GetCount(SciVar &name,int *sampleNum);
		
		/****************************************************************************************************************************
		*Function: 		//获取所有样本以及样本名称
		*OutPut:
		*images      所有样本图片对应的图片数组
		*labels     所有样本图片对应的标签数组
		*******************************************************************************************************************************/
		long GetAllSamples(SciImageArray *images, SciVarArray *labels);
		
		/****************************************************************************************************************************
		*Function: 		//获取指定名称的样本
		*InPut
		name      指定的类别名称
		*OutPut:
		*images     指定类别名称对应的图片数组（可能是一张图片，也可能是多张图片）
		*******************************************************************************************************************************/
		long GetSamples(SciImageArray *images, SciVar &name);
		
		/****************************************************************************************************************************
		*Function: 		保存样本
		*InPut
		fileName   文件路径，包含文件名
		*******************************************************************************************************************************/
		long SaveFile(SciVar &fileName);
				
		/****************************************************************************************************************************
		*Function: 		载入字符库
		*InPut
		modelPath   字符库的路径
		language    语言类型，0：英语， 1：中文
		*******************************************************************************************************************************/
		long LoadCharsData(SciVar &modelPath, int language = 0);
				
		/****************************************************************************************************************************
		*Function: 	  识别单个字符
		*InPut
		imageArray    输入图像，一个图像对应一个字符，要求单通道图像，建议使用二值图。
		polarity      0 白色字符， 1黑色字符
		
		Output
		resultArray   输出识别结果
		*******************************************************************************************************************************/
		long CharRecognize(SciImageArray& imageArray, int polarity, SciVarArray* resultArray);
		
		/****************************************************************************************************************************
		*Function: 	  识别字符串
		*InPut
		    image     输入图像，一个图像对应一个字符串，二值图或灰度图
			ROI       斜矩形或正矩形
			polarity  0 白色字符， 1黑色字符

		Output
		   resultArray  输出识别结果
		*******************************************************************************************************************************/
		long StringRecognize(SciImage& image, SciROI& ROI, int polarity, SciVar* resultString);


	private:
		void *pVar;
	};
}

	