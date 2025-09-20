#ifndef __SCISVMCLASSIFIER_H__
#define __SCISVMCLASSIFIER_H__

/************************************************************************************************************
Copyright (C), 2006 OPT Machine Vision Co., Ltd. All rights reserved.
广东奥普特科技股份有限公司
Version: 3.1.1910.7
Date: 2021.8.21
Description: SVM分类算法（分类器）

History:
He Hao 2021-8-21 build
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
	训练模型:必须要至少依次使用LoadModel()、InitializeModel()、AddSample()、Train()/TrainAuto()；
	最后再Save()保存模型，使用Classify进行分类。
	如果已经有训练好的模型，可以用LoadModel()加载模型，使用Classify/进行分类。
	Train和TrainAuto的区别：Train将以InitializeModel()中的参数训练模型；
	TrainAuto使用k折交叉验证和网格搜索算法，通过遍历参数组合来寻找训练集准确率最高的参数来训练模型。（测试集中不一定准表现确率最高）
	*/
	class SCI_DLL_EXPORTS SciSVMClassifier
	{
	public:
		SciSVMClassifier(void);
		~SciSVMClassifier(void);
	public:

		/**********************************************************************************************
		Function: LoadModel
		Description : 从样本文件filePath载入分类模型或者新建分类模型。
		Input:
		filePath 需要载入的模型文件路径，若模型文件不存在则新建一个空的模型并返回错误码1603040
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long LoadModel(SciVar &filePath);

		/**********************************************************************************************
		Function: Save
		Description : 保存模型到模型文件。
		Input:
		saveFilePath 模型文件保存路径，后缀名为（.svm）
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long Save(SciVar &saveFilePath);

		/**********************************************************************************************
		Function: InitializeModel
		Description : 初始化模型参数。
		Input:
		numFeatures		样本的特征维度
		featureNames		特征名称(ValType支持StringVal和WStringVal)
		svmType				支持向量机类型，当为0时，表示NU_SVC；当为1时，表示ONE_CLASS;
		nu						似然不完全分类参数，nu为忽视样本分类错误的样本数量百分比，增加泛化能力；（0，1）
		kernelType			核函数类型，当为0时，表示LINEAR；当为1时，表示POLY；当为2时，表示RBF；
		核函数表达式： LINEAR：d(x,y) = x•y
		POLY: d(x,y)= (gamma*(x•y)+coef0)^degree
		RBF: d(x,y)= exp(-gamma*|x-y|2)
		gamma				在核函数为LINEAR时，该参数无效；（0，+∞）不宜过大
		degree					在核函数为LINEAR和RBF时，该参数无效；（0，+∞）不宜过大
		coef0					在核函数为LINEAR和RBF时，该参数无效；不宜过大
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long InitializeModel(int numFeatures, SciVarArray &featureNames, int svmType = 0, double nu = 0.01,
			int kernelType = 2, double gamma = 1, double degree = 1, double coef0 = 0);

		/**********************************************************************************************
		Function: AddSample
		Description:  添加一个样本
		Input:
		feaValues    一个样本的特征值序列
		className  样本的所属类名；当svmType为ONE_CLASS时，类名参数无效，类名默认为positive；
		(ValType支持StringVal和WStringVal)
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long AddSample(SciVarArray &feaValues, SciVar &className);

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
		className     要删除的样本的所属类,当svmType为ONE_CLASS时，该参数无效，默认删除正样本；
		sampleIndex  要删除的样本在类中的索引
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long DeleteSample(SciVar &className, int sampleIndex);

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
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long GetSample(SciVar &className, int sampleIndex, SciVarArray *featureValue);

		/**********************************************************************************************
		Function: GetParams
		Description : 获取模型参数
		Output:
		nu				似然不完全分类参数，nu为忽视样本分类错误的样本数量百分比；
		gamma		在核函数为LINEAR时，该参数为0；详细说明见InitializeModel
		degree			在核函数为LINEAR和RBF时，该参数为0；详细说明见InitializeModel
		coef0			在核函数为LINEAR和RBF时，该参数为0；详细说明见InitializeModel
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long GetParams(double *nu, double *gamma, double *degree, double *coef0);

		/**********************************************************************************************
		Function: TrainAuto
		Description :	将添加的样本分为kFold份，使用k折交叉验证和网格搜索算法，通过遍历参数组合来寻找训练集准确率最高的参数来训练模型；
		选择的参数可以使用GetParams获得，ONE_CLASS只能使用Train训练。
		Input:
		kFold           交叉验证时样本被分成的份数，每个类的样本数量要大于kfold，小样本时kFold应选择较大值；
		kFold越大，训练时间越大，建议值[2,20],允许值[2,50]
		maxIterations	优化算法的最大迭代次数[1,+∞)
		errorTolerance	两次迭代之间的误差差异的阈值[0,+∞)
		normalization   样本数据标准化；0，不进行标准化；1，min-max标准化
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long TrainAuto(int kFol, int maxIterations = 1000, float errorTolerance = 1e-6, int normalization = 0);

		/**********************************************************************************************
		Function: Train
		Description :	对添加的样本按照InitializeModel处设置的参数进行训练。ONE_CLASS只能使用Train训练。
		Input:
		maxIterations	优化算法的最大迭代次数[1,+∞)
		errorTolerance	两次迭代之间的误差差异的阈值[0,+∞)
		normalization   样本数据标准化；0，不进行标准化；1，min-max标准化
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long Train(int maxIterations = 1000, float errorTolerance = 1e-6, int normalization = 0);

		/**********************************************************************************************
		Function: Classify
		Description：对目标样本进行分类，一次只对一个目标特征进行分类
		Input:
		feaValues			待识别物体的特征值序列
		Output:
		className		预测出的类别,当svmType为ONE_CLASS时，正样本类名为positive，负样本类名为negetive；
		classNames		所有类名数组
		Return: 成功返回SCI_OK，其他返回值见错误码
		**********************************************************************************************/
		long Classify(SciVarArray &feaValues, SciVar *className, SciVarArray *classNames = NULL);

	private:
		void *pVar;
	};
}//SCIMV

#endif

