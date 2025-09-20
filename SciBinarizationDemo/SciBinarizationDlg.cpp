// SciBinarizationDlg.cpp
#include "SciBinarizationDlg.h"
#include <QtCore/qglobal.h>
#include<SciBinarizationDlgI.h>
#include<SciBinarizationAlg.h>
#include<Alg.h>
#include <QMessageBox>


// 二值化参数结构体
struct SciBinarizationParams
{
    ThresholdMethod method;       // 二值化方法："MANUAL", "OTSU", "TRIANGLE"
    bool invert;          // 是否反转（目标为White时为true）
    int thresholdMin;     // 最小阈值（手动模式）
    int thresholdMax;     // 最大阈值（手动模式）
};

// **************************************************************
//       SciBinarizationDlg 界面类方法实现
// **************************************************************
SciBinarizationDlg::SciBinarizationDlg()
{
    pVar = new SciBinarizationParams;
    
}

SciBinarizationDlg::~SciBinarizationDlg() 
{
    SciBinarizationParams* tmp = (SciBinarizationParams*)pVar;
    if (pVar)
    {
        delete tmp;
    }

}

long SciBinarizationDlg::ShowDialog(SciImage& image)
{
    SciBinarizationDlgI m_Dlg;

    if ((image.Height()) && (image.Width()))
    {
        // 参数初始化
        m_Dlg.SetParam(((SciBinarizationParams*)pVar)->method,
            ((SciBinarizationParams*)pVar)->invert,
            ((SciBinarizationParams*)pVar)->thresholdMin,
            ((SciBinarizationParams*)pVar)->thresholdMax);
    }
        
    
   
    long lRet = m_Dlg.ShowDlg(image);
    if (lRet == SCI_OK)
    {
        
        m_Dlg.GetParam(&((SciBinarizationParams*)pVar)->method,
            &((SciBinarizationParams*)pVar)->invert,
            &((SciBinarizationParams*)pVar)->thresholdMin,
            &((SciBinarizationParams*)pVar)->thresholdMax);
    }
   
    return lRet;
}

long SciBinarizationDlg::SetDlgParam(ThresholdMethod method, bool invert, int thresholdMin, int thresholdMax)
{
    if (method < MANUAL || method > TRIANGLE)
    {
        return SCI_ERR_INPARA_1;
    }
    if (thresholdMin < 0 || thresholdMin > 255)
    {
        return SCI_ERR_INPARA_3;
    }
    if (thresholdMax < 0 || thresholdMax > 255)
    {
        return SCI_ERR_INPARA_4;
    }
    if (thresholdMin > thresholdMax)
    {
        return SCI_ERR_INPARA_4;
    }

    ((SciBinarizationParams*)pVar)->method=method;
    ((SciBinarizationParams*)pVar)->invert=invert;
    ((SciBinarizationParams*)pVar)->thresholdMin=thresholdMin;
    ((SciBinarizationParams*)pVar)->thresholdMax=thresholdMax;

    return SCI_OK;
}

long SciBinarizationDlg::GetDlgParam(ThresholdMethod* method, bool* invert, int* thresholdMin, int* thresholdMax)
{
    *method=((SciBinarizationParams*)pVar)->method;
    *invert=((SciBinarizationParams*)pVar)->invert;
    *thresholdMin=((SciBinarizationParams*)pVar)->thresholdMin;
    *thresholdMax=((SciBinarizationParams*)pVar)->thresholdMax;

    return SCI_OK;
}

long SciBinarizationDlg::Execute(SciImage& image, SciImage* dstImage)
{
    SciBinarizationAlg m_Alg;

    // SciImage转cv::Mat
    cv::Mat* imgPtr = static_cast<cv::Mat*>(image.pData);

    if (imgPtr == nullptr || imgPtr->empty())
    {
        return SCI_ERR_EMPTY_IMG;  // 使用已定义的错误码
    }

    
    // 执行二值化
    cv::Mat resultMat = m_Alg.SciBinarization(*imgPtr, ((SciBinarizationParams*)pVar)->method,
        ((SciBinarizationParams*)pVar)->thresholdMin,
        ((SciBinarizationParams*)pVar)->thresholdMax,
        ((SciBinarizationParams*)pVar)->invert);

    //将cv::Mat结果转换为SciImage
    cv::Mat* resultMatPtr = new cv::Mat(resultMat);
    dstImage->pData = resultMatPtr;
    if (resultMat.empty())
    {
        return SCI_ERR_BINARIZATION;
    }
    /*delete static_cast<cv::Mat*>(dstImage->pData);
    dstImage->pData = nullptr;*/
    return SCI_OK;
}


// **************************************************************
//       SciBinarization 算法类方法实现
// **************************************************************
SciBinarization::SciBinarization()
{
}

SciBinarization::~SciBinarization()
{
}
long SciBinarization::SciBinarizate(SciImage& srcImage, SciImage* dstImage, ThresholdMethod method, bool invert, int thresholdMin, int thresholdMax)
{
    SciBinarizationAlg m_Alg;

    // SciImage转cv::Mat
    cv::Mat* imgPtr = static_cast<cv::Mat*>(srcImage.pData);
    
    // 执行二值化
    cv::Mat resultMat = m_Alg.SciBinarization(*imgPtr, method,  thresholdMin, thresholdMax, invert);

    //将cv::Mat结果转换为SciImage
    cv::Mat* resultMatPtr = new cv::Mat(resultMat);
    dstImage->pData = resultMatPtr;
    if (resultMat.empty())
    {
        return SCI_ERR_BINARIZATION;
    }

   /* delete static_cast<cv::Mat*>(dstImage->pData);
    dstImage->pData = nullptr;*/
    return SCI_OK;
}

long SciBinarization::SciCaculateHist(SciImage& srcImage, SciROI& ROI, SciVarArray* histogramData)
{
    int iRoiType = ROI.ROIType();
    if ((iRoiType == SCI_ROI_CIRCLE) || (iRoiType == SCI_ROI_TORRUS) || (iRoiType == SCI_ROI_POLYGON) ||
        (iRoiType == SCI_ROI_IRREGULAR) || (iRoiType == SCI_ROI_LINE) || (iRoiType == SCI_ROI_ELLIPSE) ||
        (iRoiType == SCI_ROI_POINT))
    {
        return SCI_ERR_ROI_TYPE;
    }

    SciBinarizationAlg m_alg;
    long lRet = m_alg.CaculateHistogram(srcImage, ROI, histogramData);
    return lRet;
}