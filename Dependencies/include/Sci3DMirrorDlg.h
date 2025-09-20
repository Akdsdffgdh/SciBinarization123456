#pragma once
#include "SciData.h"
#include "Sci3DData.h"

#define  DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#else
#define SCI_DLL_EXPORTS __declspec(dllimport)
#endif

enum Sci3DMirrorType
{
	SCI_3DMIRROR_VER = 0,
	SCI_3DMIRROR_HOR,
	SCI_3DMIRROR_CENTER
};


namespace SCIMV
{
	class SCI_DLL_EXPORTS Sci3DMirrorDlg
	{
	public:
		Sci3DMirrorDlg();
		~Sci3DMirrorDlg();

		/****************************************************************************************************
		Function:ShowDialog
		Description:显示图像镜像的对话框界面
		Input:
		image	源图
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
	
		long ShowDialog(SciRangeImage &image);
		/****************************************************************************************************
		Function:SetParam
		Description:设置界面参数。
		Input:
		mirrorType  可选的镜像模式， 0 对应纵向对称， 1 对应水平对称， 2 对应中心对称， 默认值为0
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long SetParam(int mirrorType);

		/****************************************************************************************************
		Function:GetParam
		Description:获取界面参数。
		Output:
		mirrorType 可选的镜像模式 0 对应纵向对称， 1 对应水平对称， 2 对应中心对称，  默认值为0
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
		long Execute(SciRangeImage &srcImage, SciRangeImage *dstImage);

	private:
		void *pVar;
	};


	class SCI_DLL_EXPORTS Sci3DMirror
	{
	public:
		Sci3DMirror(void);
		~Sci3DMirror(void);
	public:

		/****************************************************************************************************
		Function:Mirror
		Description:图像镜像。水平镜像即绕Y轴翻转，垂直镜像即绕X轴翻转，中心镜像即绕X轴和Y轴翻转。
		Input:
		srcImage	源图像
		mirrorType	可选的镜像模式：SCI_3DMIRROR_CENTER，SCI_3DMIRROR_VER，SCI_3DMIRROR_HOR， 0 对应纵向对称， 1 对应水平对称， 2 对应中心对称， 默认值为0
		Output:
		dstImage	镜像图像
		Return:正确返回0，其他返回参见错误码。
		*****************************************************************************************************/
		long Mirror(SciRangeImage &srcImage, SciRangeImage *dstImage, int mirrorType);

	};

}



