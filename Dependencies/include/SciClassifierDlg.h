#ifndef __SCICLASSIFIERDLG_H__
#define __SCICLASSIFIERDLG_H__
#pragma once
/************************************************************************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version: 2.2.1703.0          
Date: 2017.11.27       
Description: 物品分类算法（分类器）

History: 
Huang Wei 2018-02-28 modify algorithm interface, add sample editor and sample Evaluation
JY Zhu  2018-09-18 correct  bugs of Chinese in English system
JY Zhu 2017-03-15 add export class SciClassifier and modify multi-language parts.
JY Zhu 2016-10-18 add sample-extraction mode.
JieYing Zhu 2016-06-01 revise most content including kernel algorithm.
Jtmai 2014-01-03 15-02-21 revise
Jtmai 2013-10-17 08-32-58 build

************************************************************************************************************/
#include "SciData.h"

namespace SCIMV
{
#ifdef SCI_DLL_EXPORTS
#undef SCI_DLL_EXPORTS
#endif
#define SCI_DLL_EXPORTS __declspec(dllexport)
	enum  SCI_CLF_MODE
	{
		SCI_CLF_MODE_ADD_SAMPLE = 0,		
		SCI_CLF_MODE_CLASSIFY		
	};
	enum  SCI_featureScale_METHOD
	{
		SCI_CLF_featureScale_MEDIAN = 0,
		SCI_CLF_featureScale_RANGE,
		SCI_CLF_featureScale_TRAIN
	};

	class SCI_DLL_EXPORTS SciClassifierDlg
	{
	public:
		SciClassifierDlg(void);
		~SciClassifierDlg(void);
	public:
		/**********************************************************************************************
		Function: SetParam
		Description : 设置分类器界面参数。
		Input:			
			selFeaNames     选择的特征名序列			
			selFeaWeights   选择特征的权值系列，缺省值全部为1，数目和selFeaNames一致
			modelPath       模型文件路径
			selClsVar       用于抽取类名的字符串变量名
			useSeparator    是否从字符串变量名中分割出类别名，当为false时，去除路径（如果有的话）和扩展名，剩下的整个作为类别名；
						    当为true时，要进行分割，如果分割字符为空，则去路径（如果有的话）和扩展名，在出掉后面的数字，剩下的就是类别名.缺省值为false
			sepChar         分割字符，不可以是'/','\\',':','?','*','>','<','|',空格和中文			
			isFromFile      是否按照从文件选取的特征，还是手动选择。从文件选取时为真，否则为假，缺省值为false
			scoreThresh     分数阈值，分数小于这个值当前物品就要被剔除，缺省值为80
			feaScaleMethod  特征尺度计算方式，0为中值方式，1为范围方式，2为训练方式
						
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long SetParam(SciVarArray &selFeaNames,SciVarArray &selFeaWeights, SciVar &modelPath, SciVar &selClsVar,
			SciVar &sepChar, bool useSeparator,  bool isFromFile, double scoreThresh, int feaScaleMethod);

		/**********************************************************************************************
		Function: GetParam
		Description : 获得分类器界面参数
		Output:
				参考GetParam参数说明
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long GetParam(SciVarArray *selFeaNames, SciVarArray *selFeaWeights, SciVar *modelPath, SciVar *selClsVar, 
			SciVar *sepChar, bool *useSeparator, bool *isFromFile, double *scoreThresh, int *feaScaleMethod);
		
	/**********************************************************************************************
		Function: InputAvailableFeatures
		Description : 导入可供选择的特征序列和字符串序列
		Input:
			featureNames    可供选择的特征名序列，载入后显示于对话框界面，供选择
		    featureValues   featureNames对应的特征值序列， 第一维为样本，第二维为特征（长度与featureNames一致）
			clsVarNames     供提取类别名的字符串变量序列
			clsVarValues    clsVarNames对应的值，这个的数目应该和clsVarNames的一样。
		Return: 成功返回SCI_OK，其他返回值见错误码
		Other:这个函数是放在ShowDialog函数之前调用的
		**********************************************************************************************/
		long InputAvailableFeatures(SciVarArray &featureNames, Sci2DVarArray  &featureValues, SciVarArray &clsVarNames, SciVarArray &clsVarValues);

		/**********************************************************************************************
		Function: ShowDialog
		Description : 显示分类器参数设置界面		 
		Input:
		    image		     用于界面显示的图片，可以为空，对计算没有任何作用
			sampleRegions    样本的区域，可以为空
		Return: 成功返回SCI_OK，其他返回值见错误码
		Other: 调用该函数之前必须调用函数InputAvailableFeatures
		**********************************************************************************************/
		long ShowDialog(SciImage &image, SciRegionArray &sampleRegions);

	/**********************************************************************************************
		Function: Execute
		Description : 执行函数
		Input:
			mode	     运行时的模式，0为添加样本，1为分类
			sampleName   输入的样本名字，或者待解析的字符串路径，分类模式时可以为空
			feaNames     选取的特征名序列
			feaValues    选取的特征值序列，第一维为样本，第二维为特征（长度与feaNames一致）
		Output:
			className    类别名，分类模式下的输出结果					  
			scoreArray   分数，分类模式下输出结果对应的分数
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long Execute(int mode, SciVar &sampleName, SciVarArray &feaNames, Sci2DVarArray &feaValues,
			SciVarArray *className = NULL, SciVarArray *scoreArray = NULL);
		
	private:
		void* pVar;
	};

	class SCI_DLL_EXPORTS SciClassifier
	{

	public:
		SciClassifier(void);
		~SciClassifier(void);
	public:
		/**********************************************************************************************
		Function: LoadModel
		Description : 从样本文件filePath载入分类模型。
		Input:
			filePath		   需要载入的模型文件路径，若模型文件不存在则新建一个空的模型文件
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long LoadModel(SciVar &filePath);

		/**********************************************************************************************
		Function: Save
		Description : 保存模型到模型文件。
		Input:
			saveFilePath 模型文件保存路径
			filePath 模型文件路径
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long Save(SciVar &saveFilePath);

		/**********************************************************************************************
		Function: SetFeatures
		Description : 设置特征参数
		Input:
			featureNum  所选择的特征总数，非零整数
			feaNames	选择的特征名序列,并且特征名不能重复，如果为空，则用feature0,feature1...来表示特征名，长度为featureNum;
			featureScaleMethod 特征尺度下界的计算方式,0为中值方式，1为范围方式，2为训练方式;			
			feaWeights  选择特征的权值序列，如果为空，则全部为1，且长度和feaNames一致；

		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long SetFeatures(int featureNum, int featureScaleMethod, SciVarArray &feaNames, SciVarArray &feaWeights);

		/**********************************************************************************************
		Function: ClassNameParse
		Description:  从一个字符串中解析出类名
		Input:
			string		待提取类名的字符串，首先掐头（路径名）去尾（扩展名），没有头尾则忽略，剩下的提取方式依赖sepChar的值;
			sepChar     分割字符，不可以是'/','\\',':','?','*','>','<','|',空格和中文;	
		OutPut：
			className   解析出的类名
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long ClassNameParse(SciVar &string, SciVar &sepChar, SciVar *className);

		/**********************************************************************************************
		Function: AddClass
		Description:  添加一个类
		Input:		
			className  类名
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long AddClass(SciVar &className);

		/**********************************************************************************************
		Function: AddSample
		Description:  添加一个样本
		Input:
			feaValues  一个样本的特征值序列
			className  样本的类名
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long AddSample(SciVarArray &feaValues, SciVar &className);

		/**********************************************************************************************
		Function: DeleteSample
		Description : 	删除一个样本
		Input:
			className    要删除的样本的所属类
			sampleIndex  要删除的样本在类中的索引
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long DeleteSample(SciVar &className, int sampleIndex);

		/**********************************************************************************************
		Function: DeleteClass
		Description : 删除一个类
		Input:
			className  被删除的实际类名
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long DeleteClass(SciVar &className);

		/**********************************************************************************************
		Function: RenameClass
		Description : 重命名类名
		Input:
		className   需要重命名的类
		newName     新的类名
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long RenameClass(SciVar &className, SciVar &newName);

		/**********************************************************************************************
		Function: DeleteAllClass
		Description : 删除所有类，同时清空样本数据
		Input:		
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long DeleteAllClass();

		/**********************************************************************************************
		Function: GetFeatureNames
		Description : 获取特征名字
		Output:
			featureNames 获取到的特征名序列
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long GetFeatureNames(SciVarArray *featureNames);

		/**********************************************************************************************
		Function: GetClassNames
		Description : 获取所有类名
		Output:
			classNames 获取到的类名
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long GetClassNames(SciVarArray *classNames);

		/**********************************************************************************************
		Function: GetSampleNum
		Description : 获取指定类中所包含的样本数
		Input:
			className 指定的类名
		Output:
			num       样本数
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long GetSampleNum(SciVar &className, int *num);

		/**********************************************************************************************
		Function: GetSample
		Description : 获取样本数据
		Input:
			className	 样本所属类
			sampleIndex	 样本在类中的索引
		Output:
			featureValue  样本的特征序列
			interiorScore 样本与所属类的分数
			exteriorScore 样本与其他类的最小分数
			sampleState   样本状态，-1未知，0合格，1不合格
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long GetSample(SciVar &className, int sampleIndex, SciVarArray *featureValue, double *interiorScore, double *exteriorScore, int *sampleState);
		
		/**********************************************************************************************
		 Function: Train
		 Description :	对已有的样本进行训练
		 Input:			
		 Return: 成功返回SCI_OK，其他返回值见错误码
		 **********************************************************************************************/
		long Train();

		/**********************************************************************************************
		Function: Classify
		Description：对目标样本进行分类，一次只对一个目标特征进行分类
		Input:
			feaValues			待识别物体的特征值序列，注意特征顺序要和样本特征一致
			scoreThresh			分数阈值[0,100]
		Output:
			className			计算出的类别			
			score			    与归属类样本中心的分数
			allClass            所有类，与allScore分数一一对应
			allScore		    与所有类的分数序列			
			resultClassCenter	归属类的中心，分类失败时该值为空
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long Classify(SciVarArray &feaValues, double scoreThresh, SciVar *className, double *score,
			SciVarArray *allClass = NULL, SciVarArray *allScore = NULL, SciVarArray *resultClassCenter = NULL);

		/**********************************************************************************************
		Function: GetAllSamplesEvaluation
		Description :获取所有样本的评价结果
		Input:
			scoreThresh		分数阈值[0~100]
		Output:
			className       样本所属类
			sampleIndex     样本所属类的索引
			interiorScore   样本在与所属类的分数
			exteriorScore   样本与其他类的最小分数
			sampleState     样本评估结果，-1未知，0合格，1不合格

		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long GetAllSamplesEvaluation(double scoreThresh, SciVarArray *className, SciVarArray *sampleIndex, 
			SciVarArray *interiorScore, SciVarArray *exteriorScore, SciVarArray *sampleState);

		/**********************************************************************************************
		Function: GetSampleEvaluation
		Description :获取单个样本的评价结果
		Input:
			className       样本所属类
			sampleIndex     样本在所属类中的索引
			scoreThresh		分数阈值
		Output:
			interiorScore   样本在与所属类的分数
			exteriorScore   样本与其他类的最小分数
			sampleState     样本评估结果，-1未知，0合格，1不合格

		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long GetSampleEvaluation(SciVar &className, int sampleIndex, double scoreThresh, double *interiorScore,
			double *exteriorScore, int *sampleState);

		/**********************************************************************************************
		Function: EvaluateSample
		Description: 评价一个类中的所有样本对目标特征分类的影响因子
		Input:
			className		需要评估的类
			sampleFeaValues 需要评估的目标特征
		Output:
			factors         影响因子，范围0~1，从大到小排序，因子越大说明该样本对目标特征的分类影响越大
			sampleIndex     样本的索引

		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long EvaluateSample(SciVar &className, SciVarArray &sampleFeaValues, SciVarArray *factors, SciVarArray *sampleIndex);

	private:
		void *pData;
	};
}//SCIMV

#endif
