#pragma once
#include "SciData.h"

#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

//#ifndef BUILD_STATIC
//# if defined(QTLIBRARY_LIB)
//#  define QTLIBRARY_EXPORT Q_DECL_EXPORT
//# else
//#  define QTLIBRARY_EXPORT Q_DECL_IMPORT
//# endif
//#else
//# define QTLIBRARY_EXPORT
//#endif



enum SciMirrorType
{
	SCI_MIRROR_VER = 0,
	SCI_MIRROR_HOR,
	SCI_MIRROR_CENTER
};

namespace SCIMV
{
	class SCI_DLL_EXPORTS SciMirrorDlg
	{
	public:
		SciMirrorDlg();
		~SciMirrorDlg();
		/****************************************************************************************************
		Function:ShowDialog
		Description:显示图像镜像的对话框界面
		Input:
		image	源图
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		//long ShowDialog(SciImage &image);
		long ShowDialog(SciImage &image);
		/****************************************************************************************************
		Function:SetParam
		Description:设置界面参数。
		Input:
		mirrorType
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long SetParam(int mirrorType);

		/****************************************************************************************************
		Function:GetParam
		Description:获取界面参数。
		Output:
		mirrorType
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long GetParam(int *mirrorType);

		/****************************************************************************************************
		Function:Execute
		cute
		Description:执行函数
		Input:
		srcImage	源图像
		Output:
		dstImage	镜像图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long Execute(SciImage &srcImage, SciImage *dstImage);
	private:
		void *pVar;
	};

	class SCI_DLL_EXPORTS SciMirror
	{
	public:
		SciMirror(void);
		~SciMirror(void);
	public:

		/****************************************************************************************************
		Function:Mirror
		Description:图像镜像。水平镜像即绕Y轴翻转，垂直镜像即绕X轴翻转，中心镜像即绕X轴和Y轴翻转。
		Input:
		srcImage	源图像
		mirrorType	可选的镜像模式：SCI_MIRROR_CENTER，SCI_MIRROR_VER，SCI_MIRROR_HOR
		Output:
		dstImage	镜像图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long Mirror(SciImage &srcImage, SciImage *dstImage, int mirrorType);

	};

};