// SciSpeed.h : main header file for the SciSpeed DLL
//

#pragma once


//config
#define  SCI_ERR_CONFIG_NO_NEEDED_FILE                    	11603001         	 //Did not find the corresponding language resource file
#define  SCI_ERR_CONFIG_SECTION_NAME                      	11603002         	 //The paragraph is incorrect

#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif


namespace SCIMV
{

	/**********************************************************************************************
	Function: SetGPU
	Description : 设置是否启动GPU加速
	Parameters:
	Input:
	isGPUSpeed      是否GPU加速
	Return		: 成功返回SCI_OK，其他返回值见错误码。
	**********************************************************************************************/
	long SCI_DLL_EXPORTS SciSetGPU(bool isGPUSpeed);

	/**********************************************************************************************
	Function: GetGPU
	Description : 读取是否启动GPU加速
	Parameters:
	Output:
	isGPUSpeed      是否GPU加速
	Return		: 成功返回SCI_OK.
	注意：假如不存在ini文件就会返回SCI_ERR_CONFIG_NO_NEEDED_FILE，isGPUSpeed赋值为false！！！！！
	**********************************************************************************************/
	long SCI_DLL_EXPORTS SciGetGPU(bool *isGPUSpeed);

	long SCI_DLL_EXPORTS SciGetMemType(int *MemType);
	/**********************************************************************************************
	Function: SciGetMemOpratingMode
	Description : 读取内存运行模式
	Parameters:
	Output:
	MemEfficiencyMode      内存运行模式
	0代表减少内存，速度一般模式
	1代表使用更多的内存，提高速度模式
	Return		: 成功返回SCI_OK.
	注意：假如不存在ini文件就会返回SCI_ERR_CONFIG_NO_NEEDED_FILE，MemEfficiencyMode赋值为0！！！！！
	**********************************************************************************************/
	long SCI_DLL_EXPORTS SciGetMemEfficiencyMode(int *MemEfficiencyMode);

	/**********************************************************************************************
	Function: SciSetMemOpratingMode
	Description : 设置内存运行模式
	Parameters:
	Output:
	MemEfficiencyMode      内存运行模式
	0代表减少内存，速度一般模式
	1代表使用更多的内存，提高速度模式
	Return		: 成功返回SCI_OK.
	注意：假如不存在ini文件就会返回SCI_ERR_CONFIG_NO_NEEDED_FILE，MemEfficiencyMode赋值为0！！！！！
	**********************************************************************************************/
	long SCI_DLL_EXPORTS SciSetMemEfficiencyMode(int MemEfficiencyMode);

	/**********************************************************************************************
	Function: SetTBB
	Description : 设置TBB加速线程数
	Parameters:
	Input:
	isTBBSpeed      TBB加速线程数，取值范围大于等于0，取0表示自动分配
	Return		: 成功返回SCI_OK，其他返回值见错误码。
	**********************************************************************************************/
	long SCI_DLL_EXPORTS SciSetTBB(int TBBSpeedType);

	/**********************************************************************************************
	Function: GetTBB
	Description :读取是否启动TBB加速
	Parameters:
	Output:
	isTBBSpeed      TBB加速线程数，取值范围大于等于0，取0表示自动分配
	Return		: 成功返回SCI_OK.
	注意：假如不存在ini文件就会返回SCI_ERR_CONFIG_NO_NEEDED_FILE，TBBSpeedType赋值为0！！！！！
	**********************************************************************************************/
	long SCI_DLL_EXPORTS SciGetTBB(int *TBBSpeedType);

	/**********************************************************************************************
	Function: SciFindConfig
	Description : 找SciConfig.ini是不是已存在
	Parameters:
	Input:
	Return		: 找到返回SCI_OK，找不到返回SCI_ERR_CONFIG_NO_NEEDED_FILE
	**********************************************************************************************/
	long SCI_DLL_EXPORTS SciFindConfig();

	//软件启动后只读一次ini文件,内部使用
	long SCI_DLL_EXPORTS SciGetStaticGPU(bool *isGPUSpeed_S);

	long SCI_DLL_EXPORTS SciGetStaticEfficiency(int *MemEfficiencyMode_S);

	long SCI_DLL_EXPORTS SciGetStaticTBB(int *TBBSpeedType_S);
}