#pragma once
#include "Sci3DData.h"
#include <vector>

enum Sci3DMatchMethod
{
	SCI_3D_MATCH_BY_HEIGHT = 0,

};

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
	enum SCI_3D_ICP_TYPE
	{
		SCI_3D_ICP_TRANSLATION = 0,
		SCI_3D_ICP_RIGID,
		SCI_3D_ICP_SIMILARITY,
		SCI_3D_ICP_AFFINE
	};



	////界面类
	//class SCI_DLL_EXPORTS Sci3DMatchDlg
	//{

	//public:
	//	Sci3DMatchDlg();
	//	~Sci3DMatchDlg();




	//};



	//算法类
	class SCI_DLL_EXPORTS Sci3DMatch
	{
	public:
		void *pVar;
	public:
		Sci3DMatch();
		~Sci3DMatch();







		////深度图匹配
		/******************************************************************************************************************
		Function：ImageDensityPreprocess
		Description：深度图全局匹配前的预处理，通过点云重采样，使得预处理后的数据能够具有相同的稀疏度。
		要求：
		深度图的点稀疏度需要一致，否则匹配失败率极高。点稀疏度的定义为，深度图的点稀疏度定义为：对应世界坐标系中的点云的稀疏度。
		Input：
		-srcRangeImage		待匹配深度图数据
		-templateImage      模板图
		-roi				ROI，暂时把接口加在这里，内部只有全局
		-sampleRate			采样率  大于0的整数，推荐值1,最好是1-5之间的整数
		-pixelRate			均匀化时格子的倍率，大于0的实数。推荐值1，最好是0.5-2之间的数值。
		Output:
		-dstRangeImage		预处理后的待匹配深度图
		-dstTemplateImage	预处理后的模板深度图
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long ImageDensityPreprocess(SciRangeImage &srcRangeImage, SciRangeImage& templateImage, Sci3DROI &roi,
			int sampleRate, double pixelRate,
			SciRangeImage*dstRangeImage, SciRangeImage* dstTemplateImage);

		/******************************************************************************************************************
		Function：ImageDensityPreprocess
		Description：深度图全局匹配前的预处理，通过点云重采样，使得预处理后的数据能够具有相同的稀疏度。
		要求：
		深度图的点稀疏度需要一致，否则匹配失败率极高。点稀疏度的定义为，深度图的点稀疏度定义为：对应世界坐标系中的点云的稀疏度。
		Input：
		-srcRangeImage		待匹配深度图数据
		-templateImage      模板图
		-roi				ROI，暂时把接口加在这里，内部只有全局
		-sampleRate			采样率  大于0的整数，推荐值1,最好是1-5之间的整数
		-pixelRate			均匀化时格子的倍率，大于0的实数。推荐值1，最好是0.5-2之间的数值。
		Output:
		-dstPoints			预处理后的待匹配点集
		-dstTemplatePoints	预处理后的待匹配点集
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long ImageDensityPreprocess(SciRangeImage &srcRangeImage, SciRangeImage& templateImage, Sci3DROI &roi,
			int sampleRate, double pixelRate,
			SciVector3dArray*dstPoints, SciVector3dArray* dstTemplatePoints);



		/******************************************************************************************************************
		Function：ImageMatch
		Description：深度图全局匹配, 原理为深度图曲率特征提取，通过提取的特征点调用ICP算法进行匹配。
		要求：
		深度图的点稀疏度需要一致，否则匹配成功率会很低。深度图的点稀疏度定义为：XY方向分辨率sqrt(xRes*yRes),近似约等于对应世界坐标系中的点云的稀疏度。
		如果两幅图的点稀疏度完全一致，没有必要进行以上预处理过程，可以直接等间隔采样后进行匹配。
		Input：
		-srcRangeImage		待匹配深度图数据
		-templateImage      模板图
		-roi				ROI，暂时把接口加在这里，内部只有全局
		-numFeaturePoints	匹配计算的特征点个数 （通过特征点ICP匹配）越大越慢，但是太小，可能错过最优解。图小，特征少，可以设置小一点。 推荐值：40
		-featurePointRadius 计算特征点的搜索半径，正数为真实距离，负数则乘以平均点距离 推荐值：-15
		-maxNumAttempts     ICP计算次数，越大越慢，但是太小，可能错过最优解，推荐值:40
		-numResults			保存的结果数，如果大于匹配计算结果，后面的结果都为0
		-precision			大于0，推荐0.1 - 10，比如3， 精度越小，重叠判断条件越苛刻，评分越低
		Output:
		-dstMatrix			转换矩阵
		-overlap			转换后的重合度[0,1],0为完全不重合，1为完全重合（距离足够小）
		-quality			匹配质量[0，1], 越接近1质量越好。定义为匹配后模板数据范围内的点/总点数的比值 （采样后)
		-confidence			匹配结果评价系数
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long ImageMatch(SciRangeImage &srcRangeImage, SciRangeImage& templateImage, Sci3DROI &roi,
			int numFeaturePoints, double featurePointRadius, int maxNumAttempts, double precision, SciMatrix4 *dstMatrix,
			double* overlap = nullptr, double* quality = nullptr, double *confidence = nullptr);



		long ImageMatch(SciRangeImage &srcRangeImage, SciRangeImage& templateImage, Sci3DROI &roi,
			int numFeaturePoints, double featurePointRadius, int maxNumAttempts, double precision, int numResult, std::vector<SciMatrix4> *dstMatrix,
			std::vector<double>* overlap = nullptr, std::vector<double>* quality = nullptr, std::vector<double>* confidence = nullptr);





		////symetry-ICP
		/******************************************************************************************************************
		Function：PointMatch
		Description：点集全局匹配, 使用了symetry ICP算法："见论文： A Symmetric Objective Function for ICP" 的ICP算法, 能处理非刚体变换，仿射变换。
		Input：
		-srcPoints				输入待匹配点集数据
		-ROI					ROI
		-templ					模板点集数据
		-MatchType				变换的类型。默认选rigid，刚体变换只有旋转和平移。如果只有平移，则选Translate。
		-maxNumAttempts			ICP计算次数，越大越慢，但是太小，可能不够精确，或者错过最优解，推荐值:40
		Output:
		-dstMat					变换矩阵
		-err                    误差（越小越好）
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long PointMatch(SciVector3dArray &srcPoints, Sci3DROI &ROI, SciVector3dArray &templ,
			SCI_3D_ICP_TYPE MatchType, int maxNumAttempts, SciMatrix4 *dstMat, double *err = NULL);





		/////AA-ICP和FRICP
		/******************************************************************************************************************
		Function：PointMatch ICP, 用了Anderson Acceleration的ICP算法和FRICP，也包括Sparse ICP（巨慢）
		Description： Paper: Fast and Robust Iterative Closest Point
		Input：
		-srcPoints				输入待匹配点集数据
		-ROI					ROI
		-templ					模板点集数据
		-method					0: ICP, 1: AA-ICP; 2: Fast ICP; 3: Robust ICP;
		4: ICP Point-to-plane; 5: Robust ICP point to plane; 6: Sparse ICP;7: Sparse ICP point to plane;
		-maxNumAttempts			ICP计算次数，越大越慢，但是太小，可能不够精确，或者错过最优解，推荐值:40
		-roughTransform			之前有粗匹配的结果，可以输入初始变换矩阵，没有的话，输入单位矩阵或者0矩阵即可
		Output:
		-dstMat					变换矩阵
		-err                    误差（越小越好）
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long PointMatch(SciVector3dArray &srcPoints, Sci3DROI &ROI, SciVector3dArray &templ,
			int method, int maxNumAttempts, SciMatrix4 &roughTransform, SciMatrix4 *dstMat, double *err = NULL);



		////Local ICP匹配
		/******************************************************************************************************************
		Function：PointMatch (ICP used for Local Match)
		Description：普通点集ICP匹配，经过粗匹配变换完成后，调用这个接口，实现精匹配。
		Input：
		-srcPoints				输入待匹配点集数据
		-ROI					ROI
		-templ					模板点集数据
		-MatchType				变换的类型。默认选rigid，刚体变换只有旋转和平移。如果只有平移，则选Translate。
		Output:
		-dstMat					变换矩阵
		-err                    误差（越小越好）
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long PointLocalMatchICP(SciVector3dArray &srcPoints, SciVector3dArray &refPoints,
			double maxDistance, int maxNumPointsToUse, int maxNumIterations, SciMatrix4 *dstMatrix);

		/////PPF-Feature
		/******************************************************************************************************************
		Function：点集匹配
		Description： Paper:"Robust Global Registration" by Gelfand etc al.
		and "Model Globally, Match Locally: Efficient and Robust 3D Object Recognition" by Drost et al.
		Input：
		-srcPoints				输入待匹配点集数据
		-ROI					ROI
		-templ					模板点集数据
		-roughTransform			之前有粗匹配的结果，可以输入初始变换矩阵，没有的话，输入单位矩阵或者0矩阵即可
		Output:
		-dstMat					变换矩阵
		-err                    误差（越小越好）
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long PointMatch(SciVector3dArray &srcPoints, SciVector3dArray &templ,
			std::vector<SciMatrix4> *dstMatrix,
			std::vector<double>* quality = nullptr);






		//long matchResultEvaluation(SciRangeImage &srcRangeImage, SciRangeImage& templateImage, std::vector<SciMatrix4> matrix, std::vector<double>* distance);



		//////////////////以下为底层算法类：
		/// returns a point cloud that contains feature points. the points have a given minimum distance to each other.
		/// the search radius of the feature point defines the sphere around each point in which the point properties are computed; the larger the radius, the larger 
		/// the structures in the object that can be described.
		/// the descriptor of the returned feature points is coded in the point colors: positive surface curvature is stored in the red, negative surface curvature is stored in the blue
		/// and the unsigned boundary curvature is stored in the green component of the color.
		/// the parameter "searchRadius" can be negative; then it is relative to the average pixel size, e.g. -15 means: radius = 15 * avg. pixel size.
		/// the parameter "minDistanceBetweenPoints" can be negative; then it is relative to the average pixel size.
		/// the parameter "maxNumPoints" limits the number of feature points that are computed.


		/******************************************************************************************************************
		Function：深度图特征点提取
		Description：原理为深度图曲率特征提取
		Input：
		-srcRangeImage		深度图数据
		-numFeaturePoints	计算曲率的搜索半径，相邻像素点数,如-5
		-minDistance		特征点最小点距离（小于该距离的两个点别剔除一个）如-5
		Output:
		-dstPoints			特征点数组
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long ImageFeaturePoints(SciRangeImage &srcRangeImage, double searchRadius, SciVector3dArray *dstPoints);



		/// calculates the point curvatures using an integral volume method.
		/// the curvature is signed (convex > 0, concave < 0) and ranged in [-1;1].
		/// the algorithm places a sphere with a given radius at each point; the surfacecurvature describes
		/// how much of the sphere volume is above or below the surface.
		/// a curvature value of 0 means that above and below is equally distributed, a (theoretical) value of 1 would mean that the 
		/// complete sphere volume is outside the surface, which means that the point would be a peak with infinite slope.
		/// the search radius can be negative, which means that it is relative to the average pixel size.
		/// the parameter "curvatures" must point to a double array with at least the size of the range image.
		//
		// see the section "2. Integral Volume Descriptor" in "Robust Global Registration" of Gelfand, Mitra, Guibas and Pottmann
		//
		/******************************************************************************************************************
		Function：体积积分法计算深度图曲率
		Description：
		Input：
		-srcRangeImage		深度图数据
		-numFeaturePoints	计算曲率的搜索半径，负数为相邻像素点数，如-5
		Output:
		-curvatures			曲率数组
		Return：成功返回0，其他见错误码表
		******************************************************************************************************************/
		long ImagePointCurvatures(SciRangeImage &srcRangeImage, double searchRadius, Sci3DDoubleArray* curvatures);




	};


}