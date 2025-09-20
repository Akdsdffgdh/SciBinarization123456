#ifndef __SCIMLPCLASSIFIER_H__
#define __SCIMLPCLASSIFIER_H__

/************************************************************************************************************
Copyright (C), 2006 OPT Machine Vision Co., Ltd. All rights reserved.
广东奥普特科技股份有限公司
Version: 3.1.1910.7
Date: 2021.7.29
Description: MLP分类算法（分类器）

History:
He Hao 2021-7-29 build
************************************************************************************************************/
#include "SciData.h"


#define  DLL_EXPORTS

#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif


namespace SCIMV
{
	/*
	训练模型并分类:
		必须要至少依次使用LoadModel()、InitializeModel()、AddSample/AddImageSample/AddImageSamples()、
		Train()，最后再Save()保存模型，使用Classify/ImageClassify()进行分类。
	加载模型并分类：
		如果已经有训练好的模型，可以用LoadModel()加载模型，使用Classify/ImageClassify()进行分类。
	*/
	class SCI_DLL_EXPORTS SciMLPClassifier
	{
	public:
		SciMLPClassifier(void);
		~SciMLPClassifier(void);
	public:
		/**********************************************************************************************
		Function: LoadModel
		Description : 从样本文件filePath载入分类模型或者新建分类模型。
		Input:
		filePath		   需要载入的模型文件路径，若模型文件不存在则新建一个空的模型并返回错误码1603008
						   需要有后缀名(.mlp)
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long LoadModel(SciVar &filePath);

		/**********************************************************************************************
		Function: Save
		Description : 保存模型到模型文件。
		Input:
		filePath 模型文件路径,需要有后缀名(.mlp)
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long Save(SciVar &saveFilePath);

		/**********************************************************************************************
		Function: InitializeModel
		Description : 初始化模型参数。特征名和类别名为：feature1,feature2...和class1,class2...
		Input:
		model: 分类模式；当为0时，表示特征分类模式，当为1，表示图片分类模式；图片分类模式时，输入层神经元数应为3，对应通道数。
		NumInput 输入层神经元个数（等于样本特征数）[1,+∞)；
		NumHidden	隐藏层神经元个数 [2,+∞)；
		NumOutput 输出层神经元个数（等于样本的类别数）[2,+∞)；
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long InitializeModel(int model, int NumInput, int NumHidden, int NumOutput);

		/**********************************************************************************************
		Function: setNames
		Description : 设置特征名和类别名,如果不设置默认为：feature1,feature2...和class1,class2...
		Input:
		featureNames  特征名序列,长度和输入层神经元数目必须一致，并且特征名不能重复，如重复，设置无效，
		如果为空，则用feature1,feature2...来表示特征名，
		classNames	  类别名序列,长度和输出层神经元数目必须一致，并且类别名不能重复，如重复，设置无效，
		如果为空，则用class1,class2...来表示类别名，
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long SetNames(SciVarArray &featureNames, SciVarArray &classNames);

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
		Function: AddImageSample
		Description:  添加一个图像训练样本，必须为三通道的图像
		Input:
		imageSample  一个图像训练样本
		className    样本所属类别
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long AddImageSample(SciImage &imageSample, SciVar &className);

		/**********************************************************************************************
		Function: AddImageSamples
		Description:  添加某一类别的多个图像训练样本
		Input:
		imageSamples  多个图像训练样本
		className：样本对应的类别
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long AddImageSamples(SciImageArray &imageSamples, SciVar &className);

		/**********************************************************************************************
		Function: ClearAllSample
		Description : 	删除所有样本
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long ClearAllSample();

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
		Function: GetFeatureNames
		Description : 获取特征名字，特征名：feature1,feature2...
		Output:
		featureNames 获取到的特征名序列
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long GetFeatureNames(SciVarArray *featureNames);

		/**********************************************************************************************
		Function: GetClassNames
		Description : 获取所有类名，类别名为：class1,class2...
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
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long GetSample(SciVar &className, int sampleIndex, SciVarArray *featureValue);

		/**********************************************************************************************
		Function: Train
		Description :	对已有的样本进行训练
		Input:
		maxIterations	优化算法的最大迭代次数[1,Inf)
		errorTolerance	两次迭代之间的误差差异的阈值[0,Inf)
		regularPenalty  正则化惩罚系数[0,Inf)
		Preprocessing   数据预处理：当值为1时，对输入特征进行标准差归一化处理；当值为0时不处理；
		regularMethod 正则化方法:  当值为0时，不用正则化；当值为1时，L1正则化，当值为2时L2正则化；
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long Train( int maxIterations = 1000, float errorTolerance = 1e-6, float regularPenalty = 0.f, 
			             int Preprocessing = 1, int regularMethod = 0);

		/**********************************************************************************************
		Function: Classify
		Description：对目标样本进行分类，一次只对一个目标特征进行分类
		Input:
		feaValues			待识别物体的特征值序列，注意特征顺序要和样本特征一致
		Output:
		className		预测出的类别，类别分别为 class1,class2...
		score				预测类别的分数
		classNames		按分数排序的类别名
		scores				按从小到大排序所有类别的分数
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long Classify(SciVarArray &feaValues, SciVar *className, SciVar *score=NULL, SciVarArray *classNames=NULL, SciVarArray *scores=NULL);

		/**********************************************************************************************
		Function: ImageClassify
		Description：对目标图像样本进行分类，一次只对一张图像进行分类
		Input:
		image			待分类的图像（三通道） 
		Output:
		classRegions	各个类别对应的Region[class1Region，class2Region，...,otherRegion]
							若没有符合的某个类的点，则对应的region为空，无法转化为SciImage
		classNames  各个Region对应的类别名
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long ImageClassify(SciImage &image, SciRegionArray *classRegions, SciVarArray *classNames=NULL);

		private:
			void *pVar;
	};
}//SCIMV

#endif

