// Sci3DAxisTransform.h : Sci3DAxisTransform DLL 的主头文件
//

#pragma once

#include "Sci3DData.h"


enum Sci3DFlipAxisType
{
	SCI_3D_FILP_AXIS_X,
	SCI_3D_FILP_AXIS_Y,
	SCI_3D_FILP_AXIS_Z,
	SCI_3D_FILP_AXIS_XY,
	SCI_3D_FILP_AXIS_XZ,
	SCI_3D_FILP_AXIS_YZ,
	SCI_3D_FILP_AXIS_XYZ,
};

enum Sci3DRotateType
{
	SCI_3D_ROTATE_EXTRINSINC_ANGLES_XYZ,
	SCI_3D_ROTATE_EXTRINSINC_ANGLES_ZXY
};
namespace SCIMV
{


	class __declspec(dllexport) Sci3DAxisTransform
	{
	public:
		Sci3DAxisTransform();
		~Sci3DAxisTransform();
	public:
		/**********************************************************************************************************
		Function: FlipAxis
		Description:坐标翻转
		Input:
		srcPoseMatrix           输入姿态矩阵
		type                    翻转类型，详见枚举类型Sci3DFlipAxisType
		Output:
		dstPoseMatrix           输出坐标翻转后的姿态矩阵
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long FlipAxis(SciMatrix4 &srcPoseMatrix, int type, SciMatrix4 *dstPoseMatrix);

		/**********************************************************************************************************
		Function: TransformPoint
		Description:点变换(刚性)
		Input:
		srcPoseMatrix           输入姿态矩阵
		srcPoint                输入点
		Output:
		dstPoint                转换后的点
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long TransformPoint(SciVector3d &srcPoint, SciMatrix4 &srcPoseMatrix, SciVector3d *dstPoint);

		/**********************************************************************************************************
		Function: TransformPointArray
		Description:点数组变换(刚性),支持输入输出同名
		Input:
		srcPoseMatrix           输入姿态矩阵
		srcPointArray           输入点数组
		Output:
		dstPointArray           转换后的点数组
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long TransformPointArray(SciVector3dArray &srcPointArray, SciMatrix4 &srcPoseMatrix, SciVector3dArray *dstPointArray);
		
		/**********************************************************************************************************
		Function: TransformPoint
		Description:点变换(透视)
		Input:
		srcPoseMatrix           输入姿态矩阵
		srcPoint                输入点
		Output:
		dstPoint                转换后的点
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long PerspectTransformPoint(SciVector3d &srcPoint, SciMatrix4 &srcPoseMatrix, SciVector3d *dstPoint);

		/**********************************************************************************************************
		Function: TransformDirection
		Description:向量变换
		Input:
		srcPoseMatrix           输入姿态矩阵
		srcDirection                输入向量
		Output:
		dstDirection                转换后的向量
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long TransformDirection(SciVector3d &srcDirection, SciMatrix4 &srcPoseMatrix, SciVector3d *dstDirection);
		long TransformDirection(SciVector3d &srcDirection, SciMatrix3 &srcPoseMatrix, SciVector3d *dstDirection);
		/**********************************************************************************************************
		Function: TransformPointCloud
		Description:点云变换，,支持输入输出同名
		Input:
		srcPoseMatrix            输入姿态矩阵
		srcPointCloud                输入点云
		Output:
		dstPointCloud                转换后的点云
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long TransformPointCloud(SciPointCloud &srcPointCloud, SciPointCloud *dstPointCloud, SciMatrix4 &srcPoseMatrix);
		/**********************************************************************************************************
		Function: Transform3DShape
		Description:3Dshape变换
		Input:
		transformMatrix       输入姿态矩阵
		srcShape                   输入形状,支持所有类型的3DShape。
		Output:
		dstShape                  转换后的形状
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long Transform3DShape(Sci3DShape &srcShape, SciMatrix4 &transformMatrix, Sci3DShape *dstShape);

		/**********************************************************************************************************
		Function: GenTransformMatrix
		Description:生成转换矩阵，顺序为缩放-旋转-平移
		Input:
		rotateAngle          输入状态1的沿x轴，y轴和z轴的旋转角，范围[0,360]
		rotateType           旋转类型： 0：旋转角rotateAngle的顺序 x - y - z   1： 旋转角rotateAngle的顺序 z - y - x
		shift                偏移量
		scaleValues          状态1到状态2沿x，y和z方向的缩放比例
		Output:
		dstPoseMatrix        生成转换矩阵
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long GenTransformMatrix(SciVector3d &rotateAngle, int rotateType, SciVector3d &shift,
		 SciVector3d &scaleValues, SciMatrix4 *dstPoseMatrix);

		/**********************************************************************************************************
		Function: GenTransformMatrix
		Description:生成转换矩阵，顺序为旋转-平移
		Input:
		rotateAngle          输入状态1的沿x轴，y轴和z轴的旋转角，范围[0,360]
		rotateType           旋转类型： 0：旋转角rotateAngle的顺序 x - y - z   1： 旋转角rotateAngle的顺序 z - y - x
		shift                偏移量
		Output:
		dstPoseMatrix        生成转换矩阵
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long GenTransformMatrix(SciVector3d &rotateAngle, int rotateType, SciVector3d &shift, SciMatrix4 *dstPoseMatrix);

		/**********************************************************************************************************
		Function: GenTransformMatrix
		Description:生成转换矩阵，顺序为缩放-旋转-平移
		Input:
		rotateAngle          输入状态1的沿x轴，y轴和z轴的旋转角，范围[0,360]
		rotateType           旋转类型： 0：旋转角rotateAngle的顺序 x - y - z   1： 旋转角rotateAngle的顺序 z - y - x
		scaleValues          状态1到状态2沿x，y和z方向的缩放比例
		Output:
		dstPoseMatrix        生成转换矩阵
		
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long GenTransformMatrix(SciVector3d &rotateAngle, int rotateType, SciVector3d &scaleValues, SciMatrix3 *dstPoseMatrix);

		/**********************************************************************************************************
		Function: GenTransformMatrix_2d
		Description:将x_y平面上的转换，转换为旋转矩阵
		Input:
		p1                平面上的点1
		p2                平面上的点2
		angle1            角度1
		angle2            角度2
		Output:
		dstMatrix         输出目标矩阵
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long GenTransformMatrix(SciPoint &p1, SciPoint &p2, double angle1, double angle2, SciMatrix4 *dstMatrix);

		/**********************************************************************************************************
		Function: GetRotateAnglesFromTransformMatrix4
		Description:根据转换矩阵获取对应在各坐标轴上的旋转角和偏移量
		Input:
		srcMatrix            输入转换矩阵
		rotateType           输入旋转类型
		Output:
		angles               输出沿x，y， z轴的旋转角，范围[0,360]
		scaleValue           输出沿x，y，z轴上的缩放比例
		shiftValue           该转换对应的平移量
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long GetRotateAnglesFromTransformMatrix4(SciMatrix4 &srcMatrix, int rotateType, SciVector3d *angles, 
		SciVector3d *scaleValues, SciVector3d *shiftValue);
		/**********************************************************************************************************
		Function: GetRotateAnglesFromTransformMatrix3
		Description:根据转换矩阵获取对应在各坐标轴上的旋转角
		Input:
		srcMatrix            输入转换矩阵
		rotateType           输入旋转类型
		Output:
		angles               输出沿x，y， z轴的旋转角，范围[0,360] 
		scaleValue           输出沿x，y，z轴上的缩放比例
		Return:正确返回值为0，其他返回值详见错误码		
		**********************************************************************************************************/
		long GetRotateAnglesFromTransformMatrix3(SciMatrix3 &srcMatrix, int rotateType, SciVector3d *angles,
		 SciVector3d *scaleValue);
		/**********************************************************************************************************
		Function: IsPoseMatrix
		Description:判断该矩阵是否是姿态矩阵
		Input:
		srcMatrix            输入矩阵
		Return:正确返回值为true
		**********************************************************************************************************/
		bool IsPoseMatrix(SciMatrix4 &srcMatrix);
		/**********************************************************************************************************
		Function: IsPoseMatrix
		Description:判断该矩阵是否是姿态矩阵
		Input:
		srcMatrix            输入矩阵
		Return:正确返回值为true
		**********************************************************************************************************/
		bool IsPoseMatrix(SciMatrix3 &srcMatrix);

		/**********************************************************************************************************
		Function: VectorToDirectionZ
		Description:获取当前向量转换到z轴正方向的旋转矩阵
		Input:
		direction            输入向量
		Output:
		dstMatrix            目标旋转矩阵
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long VectorToDirectionZ(SciVector3d &direction, SciMatrix4 *dstMatrix);
		
		/**********************************************************************************************************
		Function: VectorToDirectionX
		Description:获取当前向量转换到x轴正方向的旋转矩阵
		Input:
		direction            输入向量
		Output:
		dstMatrix            目标旋转矩阵
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long VectorToDirectionX(SciVector3d &direction, SciMatrix4 *dstMatrix);
		
		/**********************************************************************************************************
		Function: VectorToDirectionY
		Description:获取当前向量转换到y轴正方向的旋转矩阵
		Input:
		direction            输入向量
		Output:
		dstMatrix            目标旋转矩阵
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long VectorToDirectionY(SciVector3d &direction, SciMatrix4 *dstMatrix);
		
		/**********************************************************************************************************
		Function: AxisAngleRotateVector
		Description:使用轴角变换向量
		Input:
		srcVector         输入向量
		axis              旋转轴向量
		angle             旋转角度，范围[0,360]
		Output:
		dstVector         输出变换后的向量
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long AxisAngleRotateVector(SciVector3d &srcVector, SciVector3d &axis, double angle, SciVector3d *dstVector);
		
		/**********************************************************************************************************
		Function: GenTransformMatrixByAxisAngle
		Description:将轴角变换转换成矩阵
		Input:
		axis              旋转轴向量
		angle             旋转角度
		Output:
		dstMatrix         输出目标矩阵
		Return:正确返回值为0，其他返回值详见错误码
		**********************************************************************************************************/
		long GenTransformMatrixByAxisAngle(SciVector3d &axis, double angle, SciMatrix3 *dstMatrix);
		
		/**********************************************************************************************************
		Function: TransformMatrixConvert
		Description:转换2d的矫正矩阵为3d下的旋转矩阵
		Input:
		src_2d            输入矫正矩阵

		Output:
		dst_3d            输出旋转矩阵
		Return:正确返回值为true
		**********************************************************************************************************/
		bool TransformMatrixConvert(SciMatrix &src_2d, SciMatrix4 *dst_3d);
		
	};

}