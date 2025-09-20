#pragma once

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

#pragma once
#include "SciData.h"
#include "windows.h"
#include "exception"

//#include "SciSPCClass.h"

/*
class SciSpcToolsDlg
{
public:
	SciSpcToolsDlg();
	~SciSpcToolsDlg();
public:
	long ShowDialog();
};*/
namespace SCIMV
{
	class SCI_DLL_EXPORTS  SciSpcDlg
	{
	public:
		SciSpcDlg();
		~SciSpcDlg();
	public:
		/******************************************************************************************************************
		Function: ShowDialog
		Description: 显示spc对话框
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long ShowDialog();

		/******************************************************************************************************************
		Function: LoadData
		Description: 加载数据
		Input:
			path			数据文件(csv)路径
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long LoadData(SciVar& path);

		/******************************************************************************************************************
		Function: SetData
		Description: 设置数据
		Input:
			srcData			输入数据矩阵
			pos				数据矩阵在表格中加载的起始位置,x和y不为负数
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long SetData(SciMatrix& srcData, SciPoint& pos);

		/******************************************************************************************************************
		Function: SaveData
		Description: 保存表格中的数据
		Input:
			path			数据保存路径
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long SaveData(SciVar& path);

		/******************************************************************************************************************
		Function: GetData
		Description: 获取表格中的数据
		Input:
			pos				需要获取的数据在表格中的起始位置
			height			数据行数
			width			数据列数
		Output:
			m_Data			获取到的数据矩阵
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long GetData(SciMatrix* m_Data, SciPoint& pos, int height, int width);

		/******************************************************************************************************************
		Function: SetCpkParam
		Description: 设置cpk参数
		Input:
			startPos				数据起始位置
			groupSize				每组数据容量，即每一组样本数，大于1
			groupNum				组数，大于2
			lsl						下规格线
			usl						上规格线，必须大于下规格线
			tarVal					目标值,介于上下规格之间
			method					标准差计算方式，0-极差法，1-方差法，2-合并标准差， 3-移动极差法
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long SetCpkParam(SciPoint& startPos, int groupSize, int groupNum, double lsl, double usl, double tarVal, int method);

		/******************************************************************************************************************
		Function: GetCpkParam
		Description: 获取cpk参数
		Output:
			startPos				数据起始位置
			groupSize				每组数据容量，即每一组样本数
			groupNum				组数
			lsl						下规格线
			usl						上规格线
			tarVal					目标值
			method					标准差计算方式，0-极差法，1-方差法，2-合并标准差， 3-移动极差法
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long GetCpkParam(SciPoint* startPos, int* groupSize, int* groupNum, double* lsl, double* usl, double* tarVal, int* method);

		/******************************************************************************************************************
		Function: SetGrrParam
		Description: 设置grr参数
		Input:
			startPos				数据起始位置
			groupSize				每组数据容量，即每一组样本数，每组数据不得少于5个，每组数据不得大于10个   5-10
			groupNum				组数,即每组样本每人重复测量次数 (测试人员数量和每人测试次数不得小于2个，每组数据不得少于5个)  2345...
			personNum				测试员数量(//测试人员数量和每人测试次数不得大于5个)2345
			lsl						下规格线
			usl						上规格线
			tarVal					目标值
			std_ratio				标准差倍数，由置信区间获得，5%置信区间，对应标准差倍数为5.15
			method					标准差计算方式，0-极差法，1-方差法
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long SetGrrParam(SciPoint& startPos, int groupSize, int groupNum, int personNum, double lsl, double usl, double tarVal, double std_ratio, int method);

		/******************************************************************************************************************
		Function: GetGrrParam
		Description: 获取grr参数
		Output:
			startPos				数据起始位置
			groupSize				每组数据容量，即每一组样本数
			groupNum				组数,即每组样本每人重复测量次数
			personNum				测试员数量
			lsl						下规格线
			usl						上规格线
			tarVal					目标值
			std_ratio				标准差倍数，由置信区间获得，5%置信区间，对应标准差倍数为5.15
			method					标准差计算方式，0-极差法，1-方差法
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long GetGrrParam(SciPoint* startPos, int* groupSize, int* groupNum, int* personNum, double* lsl, double* usl, double* tarVal, double* std_ratio, int* method);

		/******************************************************************************************************************
		Function: GetCpkValue
		Description: 获取cpk计算结果
		Output:
			result				cpk计算结果
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long GetCpkValue(SciEvaluateResult_CPK* result);

		/******************************************************************************************************************
		Function: GetGrrValue
		Description: 获取grr计算结果
		Output:
		result				grr计算结果
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long GetGrrValue(SciEvaluateResult_GRR* result);

	public:
		void* pVar;
	};

	class SCI_DLL_EXPORTS SciSpcAlg
	{
	public:
		SciSpcAlg();
		~SciSpcAlg();
	public:
		/******************************************************************************************************************
		Function: CalcCpkValue
		Description: 计算cpk结果
		Input:
			srcData					输入数据,每一行为一组，行数为组数，列数为组容量
			lsl						下规格线
			usl						上规格线
			tarVal					目标值
			stdType 				标准差计算方式，0-极差法，1-方差法，2-合并标准差， 3-移动极差法
		Output:
			result					cpk计算结果
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long CalcCpkValue(SciMatrix& srcData, double lsl, double usl, double tarVal, int stdType, SciEvaluateResult_CPK* result);

		/******************************************************************************************************************
		Function: CalcGrrValue
		Description: 计算grr结果
		Input:
			srcData					输入数据
			groupSize				每组数据容量，即样本个数 (组容量必须和SciMatrix& srcData的列数相等)
			groupNum				每个样本测试次数
			personNum				操作员数目（groupNum和personNum的乘积必须和SciMatrix& srcData的行数相等）
			lsl						下规格线
			usl						上规格线
			stdType					计算标准差方法，0：极值法，1：方差法
			coeff                   标准差倍数

		Output:
			result					grr计算结果
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long CalcGrrValue(SciMatrix& srcData, int groupSize, int groupNum, int personNum, int lsl, int usl, int stdType, int coeff, SciEvaluateResult_GRR* result);

		/******************************************************************************************************************
		Function: GetHistogramData
		Description: 计算数据直方图
		Input:
			srcData					输入数据
		Output:
			rangeArray				直方图子区间
			counts					每个子区间对应数据个数
			maxCount				子区间数据个数最大值
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long GetHistogramData(SciMatrix& srcData, SciVarArray* rangeArray, SciVarArray* counts, int* maxCount);

		/******************************************************************************************************************
		Function: CalcNormalDistribution
		Description: 计算正态分布对应值
		Input:
		value					输入数据
		meanValue               输入正态分布均值
		sigma                   输入正态分布标准差

		Output:
			normalDis           对应值的概率密度
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long CalcNormalDistribution(double value, double meanValue, double sigma, double *normalDis);

		/******************************************************************************************************************
		Function: SpcLimitParam
		Description: 获取spc控制限系数
		Input:
			type					系数类型
			num						组容量
		Output:
			ret						输出对应组容量的系数
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long SpcLimitParam(int type, int num, double* ret);

		/******************************************************************************************************************
		Function: GetData
		Description: 获取csv文件中指定位置的数据
		Input:
			path						csv文件路径
			startPos					需要获取的数据起始位置
			height						行数
			width						列数
		Output:
			m_data					输出对应位置的数据矩阵
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long GetData(SciVar& path, SciPoint& startPos, int height, int width, SciMatrix* m_data);

		/******************************************************************************************************************
		Function: SaveData
		Description: 将矩阵数据保存到csv文件中的指定位置
		Input:
			path						csv文件路径
			startPos					文件中写入数据的起始位置
			m_data						需要保存的数据矩阵
		Return: 成功返回0，其他返回值见错误码；
		******************************************************************************************************************/
		long SaveData(SciVar& path, SciPoint& startPos, SciMatrix& m_data);

	};

	class SCI_DLL_EXPORTS SciCpkChart {
	public:
		SciCpkChart(void* parent);
		SciCpkChart();
		~SciCpkChart();
		void SetParent(void* parent);
		//如果输入cpkResult不符合要求，返回SCI_ERR_SPC_INVALID_LIMIT  2201002。
		long DrawCpkChart(SciMatrix& srcData, SciEvaluateResult_CPK cpkResult);
	public:
		void* pData;


	};

}

