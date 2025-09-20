#ifndef SCIGENROIDLG_H
#define SCIGENROIDLG_H

#ifdef DLL_EXPORTS
#undef DLL_EXPORTS
#endif

#define DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#endif

#include "SciData.h"

namespace SCIMV
{
class SCI_DLL_EXPORTS SciGenROIDlg
{
public:
    SciGenROIDlg(void);
    ~SciGenROIDlg(void);

    /******************************************************************************************************************
    Function: SetParam
    Description: 设置ROI
    Input:
        ROI               输入感兴趣区域
    Return: 成功返回0,其他返回值见错误码
    ******************************************************************************************************************/
    long SetParam(SciROI &ROI);

    /******************************************************************************************************************
    Function: ShowDialog
    Description: 显示界面
    Input:
        image               输入图片
    Return: 成功返回0,其他返回值见错误码
    ******************************************************************************************************************/
    long ShowDialog(SciImage &image);

    /******************************************************************************************************************
    Function: GetParam
    Description: 显示界面
    Output:
        ROI               输出感兴趣区域
    Return: 成功返回0,其他返回值见错误码
    ******************************************************************************************************************/
    long GetParam(SciROI *ROI);

private:
    void *pVar;
};
}




#endif // SCIGENROIDLG_H
