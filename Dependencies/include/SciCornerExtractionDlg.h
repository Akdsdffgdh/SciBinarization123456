/*************************************************
Copyright (C), 2006 SCI Machine Vision Co., Ltd. All rights reserved.
东莞市赛视软件有限公司
Version: 3.1.1901.0          //版本
Date: 2018.12.5         //完成日期
Description: 导出对话框类，实现界面的导出，实现角点检测功能
History: // 历史修改记录

v2.2.1605.0
1、添加错误码：假如第一个参数输入错误，例如超出范围则返回错误码 SCI_ERR_INPARA_1
2、添加标题图标。
3、拆分成界面类和算法类。

Date：2018.4.7
1、增加了三个参数接口：MaxnumCorners,  QualityLevel,  MinDistance

v3.1.1901.0
1、解决BUG:多次创建模块窗口后程序崩溃，解决方案：增加SciImageWnd销毁代码
2、补充了关于角点筛选系数的头文件注释说明及对应英文翻译
3、增加了对mask类型ROI的支持

Li Le 2016/05/10 2.2.1605.0 build this moudle
Ye JingYange 2018/12/5 3.1.1901.0 revise this moudle
*************************************************/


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
	class SCI_DLL_EXPORTS SciCornerExtractionDlg
	{
	public:
		SciCornerExtractionDlg(void);
		~SciCornerExtractionDlg(void);

		/***********************************************************************
		Function:					ShowDialog
		Description:				设置对话框参数
		Input:
		srcImage:					源图像
		Return:						成功返回0，其他返回参见错误码。
		***********************************************************************/
		long ShowDialog(SciImage &srcImage);

		/***********************************************************************
		Function:					SetParam
		Description:				设置对话框界面参数。
		Input:
		ROI							感兴趣区域，支持正矩阵、斜矩形、任意形状、Mask、无定义五种类型ROI，无定义类型ROI处理整幅图像；
		extractionCornerMethod      角点检测方法，0表示Harris方法，1表示Shi-Tomas方法；
		blockSize					角点检测的邻域大小，如3,5,7,9...该参数为奇数,取值范围3~501
		maxnumCorners				检测出的角点数量上限 范围1~1000000；
		filterRatio 				角点筛选系数，以角点强度最大值乘以角点筛选系数作为阈值，剔除阈值以下的角点，
		                            角点筛选系数越大，剔除角点越多，取值范围0.01~0.99；
		minDistance					角点间的最小距离，实际作用是 剔除间距太小角点 取值范围 1~10000；
		Return:						成功返回0，其他返回参见错误码。
		***********************************************************************/
		long SetParam(SciROI &ROI, int extractionCornerMethod, int  blockSize, int maxnumCorners, double filterRatio, int minDistance);

		/***********************************************************************
		Function:					GetParam
		Description:				获得对话框界面参数。
		Output:
		ROI							感兴趣区域，支持正矩阵、斜矩形、任意形状、Mask、无定义五种类型ROI，无定义类型ROI处理整幅图像；
		extractionCornerMethod      角点检测方法，0表示Harris方法，1表示Shi-Tomas方法；
		blockSize					角点检测的邻域大小，如3,5,7,9...该参数为奇数,取值范围3~501
		maxnumCorners				检测出的角点数量上限 范围1~1000000；
		filterRatio 				角点筛选系数，以角点强度最大值乘以角点筛选系数作为阈值，剔除阈值以下的角点，
		                            角点筛选系数越大，剔除角点越多，取值范围0.01~0.99；
		minDistance					角点间的最小距离，实际作用是 剔除间距太小角点 取值范围 1~10000；
		Return:						成功返回0，其他返回参见错误码。
		***********************************************************************/
		long GetParam(SciROI *ROI, int *extractionCornerMethod, int * blockSize, int *maxnumCorners, double *filterRatio, int *minDistance);

		/***********************************************************************
		Function:					Execute
		Description:				角点检测的执行函数
		Input:
		srcImage					源图像
		Output:
		cornersPointArray			角点检测的结果输出
		Return:						成功返回0，其他返回参见错误码。
		***********************************************************************/
		long Execute(SciImage &srcImage, SciPointArray *cornersPointArray);

	private:
		void *pVar;
	};

	class SCI_DLL_EXPORTS SciCornerExtraction
	{
	public:
		SciCornerExtraction(void);
		~SciCornerExtraction(void);

		/***********************************************************************
		Function:					ExtractCorners
		Description:				角点检测
		Input:
		srcImage                    源图像
		ROI							感兴趣区域，支持正矩阵、斜矩形、任意形状、Mask、无定义五种类型ROI，无定义类型ROI处理整幅图像；
		extractionCornerMethod      角点检测方法，0表示Harris方法，1表示Shi-Tomas方法；
		blockSize					角点检测的邻域大小，如3,5,7,9...该参数为奇数,取值范围3~501
		maxnumCorners				检测出的角点数量上限 范围1~1000000；
		filterRatio 				角点筛选系数，以角点强度最大值乘以角点筛选系数作为阈值，剔除阈值以下的角点，
		                            角点筛选系数越大，剔除角点越多，取值范围0.01~0.99；
		minDistance					角点间的最小距离，实际作用是 剔除间距太小角点 取值范围 1~10000；
		Output:
		cornersPointArray			角点检测的结果输出
		Return:						成功返回0，其他返回参见错误码。
		***********************************************************************/
		long ExtractCorners(SciImage &srcImage, SciROI &ROI, int extractionCornerMethod, int blockSize, int maxnumCorners, double filterRatio, int minDistance, SciPointArray *cornersPointArray);
	private:
		void *pVar;
	};
}
