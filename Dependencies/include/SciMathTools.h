#pragma once
#include "SciData.h"

namespace SCIMV
{


class __declspec(dllexport) SciStatistics
{
public:
	SciStatistics();
	~SciStatistics();
	/**********************************************************************************************************
	Function: Means
	Description: 计算数组均值
	Input:
		srcArray	输入数组
	Output:
		result		输出均值
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Means(SciVarArray &srcArray, SciVar *result);//均值
	/**********************************************************************************************************
	Function: Variance
	Description: 计算数组方差
	Input:
	srcArray	输入数组
	method		计算方法 0:已知均值无偏估计; 1:未知均值有偏估计; 2:未知均值无偏估计
	means       均值,方法0：均值为外部输入；方法1、2：均值由函数内部计算得到；因此方法0与2的结果不一定相等；
	Output:
	result		输出方差
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Variance(SciVarArray &srcArray, int method, SciVar &means, SciVar *result);//方差
	/**********************************************************************************************************
	Function: Standard
	Description: 计算数组标准差
	Input:
	srcArray	输入数组
	method		计算方法 0:已知均值无偏估计; 1:未知均值有偏估计; 2:未知均值无偏估计
	Output:
	result		输出方差
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Standard(SciVarArray &srcArray, int method, SciVar &means, SciVar *result);//标准差
	/**********************************************************************************************************
	Function: ExtremeRange
	Description: 计算数组极差
	Input:
	srcArray	输入数组
	Output:
	result		输出极差
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long ExtremeRange(SciVarArray &srcArray, SciVar *result);//极差
	/**********************************************************************************************************
	Function: Max
	Description: 计算数组最大值
	Input:
	srcArray	输入数组
	Output:
	result		输出最大值
	pos			输出最大值下标
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Max(SciVarArray &srcArray, SciVar *result, int *pos);//最大值
	/**********************************************************************************************************
	Function: Min
	Description: 计算数组最小值
	Input:
	srcArray	输入数组
	Output:
	result		输出最小值
	pos			输出最小值下标
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Min(SciVarArray &srcArray, SciVar *result, int *pos);//最小值
	/**********************************************************************************************************
	Function: Medium
	Description: 计算数组中值
	Input:
	srcArray	输入数组
	Output:
	result		输出中值
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Medium(SciVarArray &srcArray, SciVar *result);//中值
	/**********************************************************************************************************
	Function: Sum
	Description: 数组求和
	Input:
	srcArray	输入数组
	Output:
	result		输出数组的和
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Sum(SciVarArray &srcArray, SciVar *result);//求和
	/**********************************************************************************************************
	Function: Prod
	Description: 数组求积
	Input:
	srcArray	输入数组
	Output:
	result		输出数组的积
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Prod(SciVarArray &srcArray, SciVar *result);//求积
	/**********************************************************************************************************
	Function: Normalize
	Description: 数组归一化
	Input:
	srcArray	输入数组
	type		归一化类型，0：范围归一化；1：标准归一化
	var1		归一化参数1
	var2		归一化参数2
	Output:
	result		输出数组的积
	Return: 成功返回0，错误返回其他值；
	Others: 当归一化类型为范围归一化，var1代表归一化下界，var2代表归一化下界
			当归一化类型为标准归一化，var1代表均值，var2代表标准差
	**********************************************************************************************************/
	long Normalize(SciVarArray &srcArray, int type, SciVar &var1, SciVar &var2, SciVarArray *result);//归一化
	/**********************************************************************************************************
	Function: Sort
	Description: 数组排序
	Input:
	srcArray	输入数组
	direction	方向，0：升序；1：降序
	Output:
	result		输出排序后的数组
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Sort(SciVarArray &srcArray, int direction, SciVarArray *dstArray);//排序
	/**********************************************************************************************************
	Function: ArgSort
	Description: 数组排序
	Input:
	srcArray	输入数组
	direction	方向，0：升序；1：降序
	Output:
	result		输出排序后的数组索引
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long ArgSort(SciVarArray &srcArray, int direction, SciVarArray*dstIndex);//排序

};

enum SciMatrixDir //矩阵计算方向
{
	SCI_MATRIX_DIR_ROW = 0,
	SCI_MATRIX_DIR_COL = 1,
	SCI_MATRIX_DIR_ALL = 2
};

enum SciCalcType //矩阵计算类型
{
	SCI_MATRIX_CALC_WITH_ELEMENT = 0, //矩阵对应位置元素相加相乘或相减
	SCI_MATRIX_CALC_WITH_ROWS,    //矩阵1与矩阵2
	SCI_MATRIX_CALC_WITH_COLS
};

enum SciMatrixDecompose //矩阵分解方法
{
	SCI_MATRIX_QR_DECOMPOSE = 0,
};

enum SciSolveMethod //矩阵求解线性方程方法
{
	SCI_MATRIX_SOLVE_LU_DECOMPOSE = 0,  //LU分解法
	SCI_MATRIX_SOLVE_SVD,               //SVD分解法
	SCI_MATRIX_SOLVE_EVD,               //EVD分解法
	SCI_MATRIX_SOLVE_CHOLESKY_DECOMPOSE,//CHOLESKY分解法
	SCI_MATRIX_SOLVE_QR_DECOMPOSE,      //QR分解法
	SCI_MATRIX_SOLVE_MORMAL             //正规矩阵法
};

enum SciMatrixNormMethod //矩阵
{
	SCI_MATRIX_NORM_METHOD_L1 = 0,
	SCI_MATRIX_NORM_METHOD_L2,
	SCI_MATRIX_NORM_METHOD_INF,
};



class __declspec(dllexport) SciMatrixOperation
{
public:
	SciMatrixOperation();
	~SciMatrixOperation();
public:
	/**********************************************************************************************************
	Function: CreateMatrix
	Description: 创建指定大小和类型的矩阵
	Input:
		matrix_type		生成矩阵类型，包括常数矩阵和对角矩阵
		rows			生成矩阵的行数
		cols			生成矩阵的列数
		type			生成矩阵的数值类型
		var				生成的常数矩阵或者对角矩阵上的数据
	Output:
		dstMatrix		生成的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long CreateMatrix(int matrix_Type, int rows, int cols, int type, SciVar &var, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: Means
	Description: 计算矩阵的均值
	Input:
	srcMatrix		输入矩阵
	dir				计算均值方向，0为求取每一行的均值，返回一个列数为1的矩阵
								  1为求取每一列的均值，返回一个行数为1的矩阵
								  2为求取整个矩阵所有元素的均值，返回一个1*1的矩阵

	Output:
	dstMatrix		生成的均值矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Means(SciMatrix &srcMatrix, int dir, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: Sum
	Description: 计算矩阵的和
	Input:
	srcMatrix		输入矩阵
	dir				计算求和方向，0为求取每一行的和值，返回一个列数为1的矩阵
								  1为求取每一列的和值，返回一个行数为1的矩阵
								  2为求取整个矩阵所有元素的和值，返回一个1*1的矩阵

	Output:
	dstMatrix		生成的和值矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Sum(SciMatrix &srcMatrix, int dir, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: Max
	Description: 计算矩阵的最大值
	Input:
	srcMatrix		输入矩阵
	dir				计算最大值方向，0为求取每一行的最大值，返回一个列数为1的矩阵
									1为求取每一列的最大值，返回一个行数为1的矩阵
									2为求取整个矩阵所有元素的最大值，返回一个1*1的矩阵

	Output:
	dstMatrix		生成的最大值矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Max(SciMatrix &srcMatrix, int dir, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: Min
	Description: 计算矩阵的最小值
	Input:
	srcMatrix		输入矩阵
	dir				计算最大值方向，0为求取每一行的最小值，返回一个列数为1的矩阵
									1为求取每一列的最小值，返回一个行数为1的矩阵
									2为求取整个矩阵所有元素的最小值，返回一个1*1的矩阵

	Output:
	dstMatrix		生成的最小值矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Min(SciMatrix &srcMatrix, int dir, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: Copy
	Description: 拷贝矩阵数据
	Input:
		srcMatrix		输入矩阵
	Output:
		dstMatrix		拷贝数据后的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Copy(SciMatrix &srcMatrix, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: Transpose
	Description: 获取转置矩阵
	Input:
		srcMatrix		输入矩阵
	Output:
		dstMatrix		输出转置矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Transpose(SciMatrix &srcMatrix, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: Inverse
	Description: 获取逆矩阵
	Input:
		srcMatrix		输入方阵
	Output:
		dstMatrix		输出逆矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Inverse(SciMatrix &srcMatrix, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: Determinant
	Description: 获取行列式的值
	Input:
		srcMatrix		输入矩阵
	Output:
		result		输出行列式的值
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Determinant(SciMatrix &srcMatrix, double *result);

	/**********************************************************************************************************
	Function: BlockSelect
	Description: 矩阵中获取子矩阵
	Input:
		srcMatrix		输入矩阵
		leftTop			子矩阵左上角坐标
		height			子矩阵行数
		width			子矩阵列数
	Output:
	dstMatrix		输出子矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long BlockSelect(SciMatrix &srcMatrix, SciPoint &leftTop, int height, int width, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: BlockReplace
	Description: 覆盖矩阵中的子矩阵
	Input:
		srcMatrix		被覆盖矩阵
		subMatrix		覆盖矩阵
		leftTop			覆盖子矩阵位置
	Output:
		dstMatrix		被覆盖矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long BlockReplace(SciMatrix &srcMatrix, SciMatrix &subMatrix, SciPoint &leftTop, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: TypeConvert
	Description: 矩阵类型转换
	Input:
		srcMatrix		输入矩阵
		type			转换的类型
	Output:
		dstMatrix		输出转换后的指定类型的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long TypeConvert(SciMatrix &srcMatrix, int type, SciMatrix *dstMatrix);

	/**********************************************************************************************************
	Function: Hstack
	Description: 矩阵横向拼接
	Input:
		srcMatrix1		输入左矩阵
		srcMatrix2		输入右矩阵
	Output:
		dstMatrix		输出拼接后的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Hstack(SciMatrix &srcMatrix1, SciMatrix &srcMatrix2, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: Vstack
	Description: 矩阵纵向拼接
	Input:
		srcMatrix1		输入上矩阵
		srcMatrix2		输入下矩阵
	Output:
		dstMatrix		输出拼接后的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Vstack(SciMatrix &srcMatrix1, SciMatrix &srcMatrix2, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: Repeat
	Description: 矩阵块重复扩展
	Input:
		srcMatrix		输入矩阵
		rowCount		行方向上扩展数，取值范围[1, 50000]
		colCount		列方向上扩展数，取值范围[1, 50000]
	Output:
		dstMatrix		扩展后得到的矩阵,同时限制拓展后矩阵的行、列。
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Repeat(SciMatrix &srcMatrix, int rowCount, int colCount, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: Abs
	Description: 取矩阵中每一个元素的绝对值
	Input:
		srcMatrix		输入矩阵
	Output:
		dstMatrix		各元素取绝对值后得到的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Abs(SciMatrix &srcMatrix, SciMatrix *dstMatrix);

	/**********************************************************************************************************
	Function: AddMatrix
	Description: 矩阵相加
	Input:
		srcMatrix1		输入矩阵1
		srcMatrix2		输入矩阵2
	Output:
		dstMatrix		两矩阵相加后的到的矩阵
	Return: 成功返回0，错误返回其他值；
	Others
		***************************************************************************************************
		若两矩阵大小一致，则两矩阵对应位置元素相加
		若两矩阵行数一致，其中一个矩阵列数为1，计算的是矩阵1每一行的元素都加上矩阵2对应行上的元素
		若两矩阵列数一致，一种一个矩阵行数为1，计算的是矩阵1每一列的元素都加上矩阵2对应列上的元素
		Example:
			1、[1, 2, 3,                [2, 4, 8
				2, 4, 5, + [1, 2, 5] =   3, 6, 10
				4, 6, 8]                 5, 8, 13]
			2、[1, 2, 3,   [1,          [2, 3, 4
				2, 4, 5, +  2, =         4, 6, 7
				4, 6, 8]    5]           9, 11,13]
		矩阵相减，矩阵元素相乘同上
		***************************************************************************************************
	**********************************************************************************************************/
	long AddMatrix(SciMatrix &srcMatrix1, SciMatrix &srcMatrix2, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: AddConst
	Description: 矩阵每一个元素都加上一个常数得到的矩阵
	Input:
		srcMatrix		输入矩阵
		var		        输入的常数
	Output:
		dstMatrix		矩阵和常数相加后得到的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long AddConst(SciMatrix &srcMatrix, SciVar &var, SciMatrix *dstMatrix);

	/**********************************************************************************************************
	Function: SubMatrix
	Description: 矩阵相减
	Input:
		srcMatrix1		输入矩阵1
		srcMatrix2		输入矩阵2
	Output:
		dstMatrix		两矩阵相减后的到的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long SubMatrix(SciMatrix &srcMatrix1, SciMatrix &srcMatrix2, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: SubConst
	Description: 矩阵每一个元素都减去一个常数得到的矩阵
	Input:
		srcMatrix		输入矩阵
		var				输入的常数
	Output:
		dstMatrix		矩阵和常数相减后得到的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long SubConst(SciMatrix &srcMatrix, SciVar &var, SciMatrix *dstMatrix);

	/**********************************************************************************************************
	Function: MultiMatrixElement
	Description: 矩阵元素相乘
	Input:
		srcMatrix1		输入矩阵1
		srcMatrix2		输入矩阵2
	Output:
		dstMatrix		两矩阵元素相减后的到的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long MultiMatrixElement(SciMatrix &srcMatrix1, SciMatrix &srcMatrix2, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: MultiConst
	Description: 矩阵每一个元素都乘上一个常数得到的矩阵
	Input:
		srcMatrix		输入矩阵
		var				输入的常数
	Output:
		dstMatrix		矩阵和常数相乘后得到的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long MultiConst(SciMatrix &srcMatrix, SciVar &var, SciMatrix *dstMatrix);

	/**********************************************************************************************************
	Function: MultiMatrix
	Description: 矩阵相乘
	Input:
		srcMatrix1		输入矩阵1
		srcMatrix2		输入矩阵2
	Output:
		dstMatrix		矩阵和矩阵相乘后得到的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long MultiMatrix(SciMatrix &srcMatrix1, SciMatrix &srcMatrix2, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: MatrixPow
	Description: 矩阵的幂
	Input:
		srcMatrix		输入矩阵
		powNum			幂指数
	Output:
		dstMatrix		矩阵的幂
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long MatrixPow(SciMatrix &srcMatrix, int powNum, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: GetDiagonal
	Description: 获取矩阵的对角线元素
	Input:
		srcMatrix		输入矩阵
		pos				对角线偏移量，0即为主对角线，-1为下次对角线。1为上次对角线
	Output:
		dstMatrix		对角元素构成的列数为1的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long GetDiagonal(SciMatrix &srcMatrix, int pos, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: SetDiagonal
	Description: 设置矩阵的对角线元素
	Input:
		srcMatrix		输入矩阵，该函数的输入输出不考虑为同一个矩阵对象的问题
		srcDiag			输入需要替换的对角元素矩阵
		pos				对角线偏移量，0即为主对角线，-1为下次对角线。1为上次对角线
	Output:
		dstMatrix		输出矩阵，若该矩阵未初始化，则输出矩阵除对角线元素外，其余元素均为0
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long SetDiagonal(SciMatrix &srcMatrix, SciMatrix &srcDiag, int pos, SciMatrix *dstMatrix);

	/**********************************************************************************************************
	Function: Flatten
	Description: 将(m*n)矩阵转换成(1*mn)矩阵
	Input:
		srcMatrix		输入矩阵
	Output:
		dstMatrix		输出矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Flatten(SciMatrix &srcMatrix, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: Reshape
	Description: 将矩阵重新设定行数和列数
	Input:
		srcMatrix		输入矩阵
		row				新矩阵的行数
		col				新矩阵的列数
	Output:
		dstMatrix		输出矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Reshape(SciMatrix &srcMatrix, int row, int col, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: ReplaceElement
	Description: 将矩阵指定位置元素替换
	Input:
		srcMatrix		输入矩阵
		srcpointArray	需要替换元素的位置
		srcvarArray		对应位置元素替换后的值
	Output:
		dstMatrix		输出矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long ReplaceElement(SciMatrix &srcMatrix, SciPointArray &srcpointArray, SciVarArray &srcvarArray, SciMatrix *dstMatrix);

	/**********************************************************************************************************
	Function: Norm
	Description: 求取矩阵范数
	Input:
		srcMatrix		输入矩阵
		type			范数类型，0为L1范数， 1为L2范数， 2为无穷范数，，详见枚举类型Sci
	Output:
		norm			范数的值
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Norm(SciMatrix &srcMatrix, int type, SciVar *norm);
	/**********************************************************************************************************
	Function: Trace
	Description: 求取矩阵的迹
	Input:
		srcMatrix		输入方阵
	Output:
		trace			矩阵的迹
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Trace(SciMatrix &srcMatrix, SciVar *trace);
	/**********************************************************************************************************
	Function: Dot
	Description: 求取矩阵列向量的点乘
	Input:
		srcMatrix1		输入矩阵1
		srcMatrix2		输入矩阵2
	Output:
		dstMatrix		两个矩阵的列向量点乘构成的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Dot(SciMatrix &srcMatrix1, SciMatrix &srcMatrix2, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: Cross
	Description: 求取矩阵列向量的叉乘
	Input:
		srcMatrix1		输入矩阵1
		srcMatrix2		输入矩阵2
	Output:
		dstMatrix		两个矩阵的列向量叉乘构成的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Cross(SciMatrix &srcMatrix1, SciMatrix &srcMatrix2, SciMatrix *dstMatrix);

	//矩阵分解
	/**********************************************************************************************************
	Function: SVD
	Description: 求取矩阵SVD分解的结果
	Input:
		srcMatrix		输入矩阵	
	Output:
		s				奇异值矩阵（对角矩阵）
		u				奇异值分解左矩阵
		v				奇异值分解右矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long SVD(SciMatrix &srcMatrix, SciMatrix *s, SciMatrix *u, SciMatrix *v);
	/**********************************************************************************************************
	Function: EigenValueDecompose
	Description: 求取方阵的特征值分级
	Input:
		srcMatrix		输入矩阵
		type			输入矩阵类型0：实对称矩阵
	Output:
		eigenValues		特征值矩阵
		eigenVectors	特征向量
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long EigenValueDecompose(SciMatrix &srcMatrix, int type, SciMatrix *eigenValues, SciMatrix *eigenVectors);
	/**********************************************************************************************************
	Function: MatrixDecompose
	Description: 矩阵分解
	Input:
	srcMatrix		输入矩阵(不支持输入输出同对象)
	type			分解方式
					0：QR分解，输出Q矩阵和R矩阵
	Output:
	dstMatrix1
	dstMatrix2
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long MatrixDecompose(SciMatrix &srcMatrix, int type, SciMatrix *dstMatrix1, SciMatrix *dstMatrix2);
	//求解线性方程
	/**********************************************************************************************************
	Function: Solve
	Description: 求解线性方程组的解，即对线性方程Lx = R， 求解矩阵x
	Input:
		srcMatrixL		输入矩阵L
		srcMatrixR		输入矩阵R,左右矩阵的行数需要一致
		type			求解线性方程方法，
						0：LU分解法，要求左矩阵为方阵
						1：SVD分解法
						2：EVD分解法，左矩阵要求是正定对称矩阵；
						3：CHOLESKY分解法，原理：又称平方根分解法，将实对称矩阵分解成下三角矩阵和它转置的乘积；要求：左矩阵为正定对称矩阵；
						4：QR分解法
						5：正规方程解法
						详见枚举类型SciSolveMethod
	Output:
		result			结果矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long Solve(SciMatrix &srcMatrixL, SciMatrix &srcMatrixR, int type, SciMatrix *result);
	//矩阵排序
	/**********************************************************************************************************
	Function: SortMatrix
	Description: 对矩阵的某一行或者某一列进行排序，并按照该排序结果调整整个矩阵
	Input:
		srcMatrix		输入矩阵
		dir				排序方向，0沿行方向，1沿列方向，详见枚举类型SciMatrixDir
		pos				如果pos>0，则讲srcMatrix的第pos行或者第pos列排序
						如果pos = -1，则对矩阵的每一行或者每一列进行单独排序
		sortMode		排序模式，0升序，1降序
	Output:
		dstMatrix		输出结果矩阵
						1：pos=-1，输出srcMatrix每一行或者每一列排序后得到的矩阵
						2：pos>=0，输出srcMatrix所有列或者所有行按照指定行或者列的排序的索引进行调整
	***********************************************************************
	Example1：
	****输入矩阵[2, 1, 5;
				 3, 7, 1;
				 1, 4, 6]
	****dir = 0，沿行方向排序
	****pos = -1，所有行单独排序
	****sortMode = 0
	****输出矩阵[1, 2, 5;
				 1, 3, 7;
				 1, 4, 6]
	Example2：
	****输入矩阵[2, 1, 5;
				 3, 7, 1;
				 1, 4, 6]
	****dir = 0，沿行方向排序
	****pos = 1，对第一行进行排序
	****sortMode = 1，降序
	****输出矩阵[5, 2, 1;
				 1, 3, 7;
				 6, 1, 4]
	****说明：第1行排序的索引结果为[2,0,1]，将输入矩阵的每一列都按该索引调换位置
	***********************************************************************
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long SortMatrix(SciMatrix &srcMatrix, int dir, int pos, int sortMode, SciMatrix *dstMatrix);
	//矩阵排序获得索引
	/**********************************************************************************************************
	Function: SortIdxMatrix
	Description: 得到矩阵的某一行或者某一列排序后的索引
	Input:
	srcMatrix		输入矩阵
	dir				排序方向，0沿行方向，1沿列方向，详见枚举类型SciMatrixDir
	pos				如果pos>0，则讲srcMatrix的第pos行或者第pos列排序
					如果pos = -1，则对矩阵的每一行或者每一列进行单独排序
	sortMode		排序模式，0升序，1降序
	Output:
	dstMatrix		输出结果矩阵
					1：pos=-1，输出srcMatrix每一行或者每一列排序后索引构成的矩阵
					2：pos>=0，输出srcMatrix指定行或者列的排序的索引
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long SortIdxMatrix(SciMatrix &srcMatrix, int dir, int pos, int sortMode, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: AdjustOrder
	Description: 将矩阵的行或者列按照给定的顺序进行排序
	Input:
		srcMatrix		输入矩阵
		dir				排序方向，0沿行方向，1沿列方向，详见枚举类型SciMatrixDir
		orders			顺序矩阵
	Output:
		dstMatrix		输出排序后的矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long AdjustOrder(SciMatrix &srcMatrix, SciMatrix &order, int dir, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: SymmetricMatrix
	Description: 判断矩阵是否是实对称矩阵
	Input:
		srcMatrix		输入矩阵
		type			对称矩阵类型，0实对称矩阵， 1正定对称矩阵， 2半正定对称矩阵
	Return: 是对应的对称矩阵，返回true， 否则返回false
	**********************************************************************************************************/
	bool SymmetricMatrix(SciMatrix &srcMatrix, int type);
	/**********************************************************************************************************
	Function: Swap
	Description: 交换矩阵的两行或者两列
	Input:
		srcMatrix		输入矩阵
		dir				交换方向，0为交换两行，1为交换两列
		i,j				交换的行数或列数
	Output:
		dstMatrix		输出矩阵
	Return: 是对应的对称矩阵，返回true， 否则返回false
	**********************************************************************************************************/
	long Swap(SciMatrix &srcMatrix, int dir, int i, int j, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: MatrixToArray
	Description: 矩阵转一维数组
	Input:
	srcMatrix	输入矩阵
	Output:
	dstArray	输出数组
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long MatrixToArray(SciMatrix &srcMatrix, SciVarArray *dstArray);
	/**********************************************************************************************************
	Function: ArrayToMatrix
	Description: 一维数组转矩阵
	Input:
	srcArray	输入数组
	Output:
	dstMatrix	输出矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long ArrayToMatrix(SciVarArray &srcArray, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: GenRotateMatrix
	Description: 生成旋转矩阵
	Input:
	angle:	输入旋转角度
	Output:
	dstMatrix	输出矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long GenRotateMatrix(SciPoint &center, double angle, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: GenTranslationMatrix
	Description: 生成平移矩阵
	Input:
	shift_x :	  输入x方向平移量
	shift_y :	  输入y方向平移量
	Output:
	dstMatrix	输出矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long GenTranslationMatrix(double shift_x, double shift_y, SciMatrix *dstMatrix);
	/**********************************************************************************************************
	Function: GenScaleMatrix
	Description: 生成缩放矩阵
	Input:
	scale_x :	  输入x方向缩放系数
	scale_y :	  输入y方向缩放系数
	Output:
	dstMatrix	输出矩阵
	Return: 成功返回0，错误返回其他值；
	**********************************************************************************************************/
	long GenScaleMatrix(double scale_x, double scale_y, SciMatrix *dstMatrix);
private:
	void *pVar;
};

}
