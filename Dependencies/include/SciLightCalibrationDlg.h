#ifndef SCILIGHTCALIBRATION_GLOBAL_H
#define SCILIGHTCALIBRATION_GLOBAL_H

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
	class SCI_DLL_EXPORTS SciLightCalibrationDlg
	{
	public:
		SciLightCalibrationDlg();
		~SciLightCalibrationDlg();

		/**********************************************************************************************
		Function: ShowDialog
		Description: 显示算子界面
		Input:
		name		标定工程(*.lcal文件)路径，如果name为空，则不加载文件
		Return: 成功返回0，其他返回值见错误码。
		**********************************************************************************************/
		long ShowDialog(SciVar &name);

		/*********************************************************************************************
		Function：GetParam
		Description：获取标定文件路径
		Input：
		name		标定工程(*.lcal文件)路径
		Return：成功为0，错误参照错误码
		**********************************************************************************************/
		long GetParam(SciVar *name);

		/*********************************************************************************************
		Function：Execute
		Description：执行标定工程，获取标定ini文件
		Input：
		name		标定工程(*.lcal文件)路径
		Return：成功为0，错误参照错误码
		**********************************************************************************************/
		long Execute(SciVar &name);

		/*********************************************************************************************
		Function：GetResultFilePath
		Description：获取标定结果文件路径
		Input：
		name		标定结果(*.ini文件)路径
		Return：成功为0，错误参照错误码
		**********************************************************************************************/
		long GetResultFilePath(SciVar *resultFilePath);
	private:
		void* pVar;
	};

	class SCI_DLL_EXPORTS SciLightCalibration
	{
	public:
		SciLightCalibration();
		~SciLightCalibration();

		/******************************************************************************************************************
		Function：LightCalibration
		Description：光源标定，获取光源单位向量
		Input：
		circleCenter				标定球的球心像素坐标，同一组图片球心像素坐标应相同
		lightPoint					标定球上高光点的像素坐标
		circleRadius				标定球的像素半径
		Output:
		lightVector					长度为3的光源单位向量
		tilt						从球心指向右侧的方向与投射到平面中的光的方向之间的角度
		slant						摄像机光轴和照明方向之间的角度
		Return：成功为0，错误参照错误码
		*******************************************************************************************************************/
		long LightCalibration(SciPoint &circleCenter, SciPoint &lightPoint, float circleRadius, SciVarArray *lightVector, float *tilt, float *slant);

		/******************************************************************************************************************
		Function：AngleToVector
		Description：角度转向量，获取光源单位向量
		Input：
		tilt						从球心指向右侧的方向与投射到平面中的光的方向之间的角度,取值范围为[0，360]
		slant						摄像机光轴和照明方向之间的角度，取值范围为[0，90]
		Output:
		lightVector					长度为3的光源单位向量
		Return：成功为0,错误参照错误码
		*******************************************************************************************************************/
		long AngleToVector(float &tilt, float &slant, SciVarArray *lightVector);
	};
}
#endif // SCILIGHTCALIBRATIONDLG_H
