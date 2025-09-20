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

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciSpc
	{
	public:
		SciSpc();
		~SciSpc();
	public:
		/******************************************************************************************************************
		Function: CalcCpkValue
		Description: 计算cpk结果
		Input:
			srcData					输入数据,每一行为一组，行数为组数，列数为组容量
			lsl						下规格线
			usl						上规格线
			tarVal					目标值
			stdType 				计算标准差方法， 0：极值法，1：方差法，2:组间标准差法，3：移动极差法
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
			groupSize				每组数据容量，即样本个数
			groupNum				每个样本测试次数
			personNum				操作员数目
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

}

