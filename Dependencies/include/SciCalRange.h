#ifndef SCICALRANGE_H
#define SCICALRANGE_H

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

	class SCI_DLL_EXPORTS SciCalRange
	{
	public:
		SciCalRange();
		~SciCalRange();

		/**********************************************************************************************************
		Function: CalValueRange
		Description:      计算图像高频数据区间
		Input:
		-srcRangeImage	  输入深度图像
		-ROI			  输入ROI，暂时只支持全图
		Output:
		-hMin			  输出高频数据最小值
		-hMax			  输出高频数据最大值
		-range			  输出所有高频区间数组，每一组包含2个值，分别为该区间最小值与最大值
		Return:             正确返回0
		**********************************************************************************************************/
		long CalValueRange(SciRangeImage &srcRangeImage, SciROI &ROI, float *hMin, float *hMax, Sci2DVarArray *range = NULL);
	private:

	};
}

#endif // SCICALRANGE_H
