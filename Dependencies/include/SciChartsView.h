#ifndef SCICHARTSVIEW_H
#define SCICHARTSVIEW_H

#include <QtCore/qglobal.h>

#if defined(SCICHARTSVIEW_LIBRARY)
#  define SCICHARTSVIEWSHARED_EXPORT Q_DECL_EXPORT
#else
#  define SCICHARTSVIEWSHARED_EXPORT Q_DECL_IMPORT
#endif

#include "SciData.h"

#define  SCI_ERR_VAR_TYPE                			        1010023          	 //Wrong type of var. 表示输入的Var类型错误，不支持当前类型
#define  SCI_ERR_INPARA_1            	           			1020001          	 //Incorrect value of input para 1.
#define  SCI_ERR_INPARA_2            	           			1020002         	 //Incorrect value of input para 2.
#define  SCI_ERR_INPARA_3            	           			1020003         	 //Incorrect value of input para 3.

#define  SCI_ERR_CHART_AXIS_ALREADY_EXIST                 	1140001					//该轴已存在
#define  SCI_ERR_CHART_AXIS_NOT_EXIST                     	1140002					//该轴不存在
#define  SCI_ERR_CHART_AXIS_TYPE                          	1140003					//不支持的类型
#define  SCI_ERR_CHART_PARAMS_NOT_EQUAL                   	1140004					//参数1和参数2长度不相等
#define  SCI_ERR_CHART_ARRAY_EMPTY                        	1140005					//数组为空
#define  SCI_ERR_CHART_DATANAME_ALREADY_EXIST             	1140006					//数据名已存在
#define  SCI_ERR_CHART_DATANAME_NOT_EXIST                 	1140007					//数据名不存在
#define  SCI_ERR_CHART_DATANAME_TYPE                      	1140008					//不支持的类型
#define  SCI_ERR_CHART_PARAMS_ORDER                       	1140009					//参数次序错误

enum SciChartsViewTheme
{
    Light = 0,
    BlueCerulean,
    Dark,
    BrownSand,
    BlueNcs,
    HighContrast,
    BlueIcy,
    OtherTheme
};

enum SciChartsViewAlignmentFlag
{
    AlignLeft = 0x0001,
    AlignRight = 0x0002,
    AlignTop = 0x0020,
    AlignBottom = 0x0040
};

enum SciChartsViewSeriesType
{
    Line = 0,
    Spline,
    Scatter
};

enum SciChartsViewBarType
{
    Bar = 0,
    StackedBar,
    PercentBar,
    HorizontalBar,
    HorizontalStackedBar,
    HorizontalPercentBar
};

enum SciChartsViewBarLabelsPosition{
	Center = 0,
	InsideEnd,
	InsideBase,
	OutsideEnd
};

enum SciChartsViewMarkerType
{
    MarkerCircle,
    MarkerRectangle
};

enum SciChartsViewMarkLineType
{
    HorizontalMarkLine,
    VerticalMarkLine
};

enum SciChartsViewMarkLinePenStyle {  // pen style
	NoPen,
	SolidLine,
	DashLine,
	DotLine,
	DashDotLine,
	DashDotDotLine,
	CustomDashLine
};

class SCICHARTSVIEWSHARED_EXPORT SciChartsView
{
public:
    /*********************************************************************************************************************
    Function：SciChartsView
    Description：构造函数
    Input:
    parent                      父窗口，对于Qt传递QWidget* ，MFC传递句柄
    *********************************************************************************************************************/
    SciChartsView(void *parent);
    ~SciChartsView();

    /*********************************************************************************************************************
    Function：InitChart
    Description：初始化图表控件
    Input:
    chartTitle                 图表控件标题
    defaultX                   设置默认绑定的X轴；当添加数据时，该数据将绑定默认坐标轴
    defaultY                   设置默认绑定的Y轴；当添加数据时，该数据将绑定默认坐标轴
    chartTheme				图表控件风格，具体参考枚举SciChartsViewTheme
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long InitChart(SciVar chartTitle,
                   SciChartsViewAlignmentFlag defaultX = AlignBottom,
                   SciChartsViewAlignmentFlag defaultY = AlignLeft,
                   SciChartsViewTheme chartTheme = Light);

    /*********************************************************************************************************************
    Function：SetLegend
    Description：设置图示
    Input:
    alignType           设置图示位置，参考枚举SciChartsViewAlignmentFlag
    isVisiable			  true--显示图示  false--隐藏图示
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetLegend(SciChartsViewAlignmentFlag alignType, bool isVisiable = true);

    /*********************************************************************************************************************
    Function：CreateDefaultAxes
    Description：在添加数据后，根据图表的数据便捷添加坐标轴
    Others:     须在添加数据后调用该函数才能显示坐标轴
                    若对坐标轴有额外要求，比如双Y轴或者需要自定义坐标轴的不要使用该函数
    *********************************************************************************************************************/
    void CreateDefaultAxes(void);

    /*********************************************************************************************************************
    Function：AddAxis
    Description：添加坐标轴
    Input:
    axisTitle			  设置坐标轴标题
    alignType           设置坐标轴位置，参考枚举SciChartsViewAlignmentFlag
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long AddAxis(SciVar axisTitle, SciChartsViewAlignmentFlag alignType);

    /*********************************************************************************************************************
    Function：AddAxis
    Description：添加坐标轴
    Input:
    isVisiable			 true--显示坐标轴  false--隐藏坐标轴
    alignType           设置坐标轴位置，参考枚举SciChartsViewAlignmentFlag
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetAxisVisiable(bool isVisiable, SciChartsViewAlignmentFlag alignType);

    /*********************************************************************************************************************
    Function：SetAxisRange
    Description：根据alignType选择指定的坐标轴设置坐标轴数值范围
    Input:
    min                     设置最小值
    max                    设置最大值
    alignType           选定已添加的坐标轴，参考枚举SciChartsViewAlignmentFlag
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetAxisRange(double min, double max, SciChartsViewAlignmentFlag alignType);

    /*********************************************************************************************************************
    Function：SetAxisTickCount
    Description：根据alignType选择指定的坐标轴设置坐标轴刻度数
    Input:
    count                   刻度数
    alignType           选定已添加的坐标轴，参考枚举SciChartsViewAlignmentFlag
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetAxisTickCount(int count, SciChartsViewAlignmentFlag alignType);

	/*********************************************************************************************************************
	Function：SetAxisMinorTickCount
	Description：根据alignType选择指定的坐标轴设置坐标轴子刻度数
	Input:
	count                   刻度数
	alignType           选定已添加的坐标轴，参考枚举SciChartsViewAlignmentFlag
	Return: 返回0表示成功，其他返回值见错误码
	*********************************************************************************************************************/
    long SetAxisMinorTickCount(int count, SciChartsViewAlignmentFlag alignType);

    /*********************************************************************************************************************
    Function：SetAxisLabelFormat
    Description：根据alignType选择指定的坐标轴设置坐标轴刻度显示格式
    Input:
    format                刻度显示格式，参照c格式字符如%c，%d等
    alignType           选定已添加的坐标轴，参考枚举SciChartsViewAlignmentFlag
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetAxisLabelFormat(SciVar format, SciChartsViewAlignmentFlag alignType);

    /*********************************************************************************************************************
    Function：SetAxisCustomLabels
    Description：根据alignType选择指定的坐标轴设置坐标轴显示自定义刻度值
    Input:
    labelArray                  自定义刻度值数组(字符串类型)
    realValueArray              自定义刻度值数组对应的真实值
    alignType                   选定已添加的坐标轴，参考枚举SciChartsViewAlignmentFlag
    isCenter                    true--则刻度值显示在两个刻度中间  false--刻度值显示在对应刻度上
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetAxisCustomLabels(SciVarArray &labelArray, SciVarArray &realValueArray, SciChartsViewAlignmentFlag alignType, bool isCenter=true);

    /*********************************************************************************************************************
    Function：SetAxisShadesVisible
    Description：根据alignType选择指定的坐标轴设置坐标轴阴影
    Input:
    r g b                           阴影颜色
    isVisiable                   true--显示阴影  false--隐藏阴影
    alignType                  选定已添加的坐标轴，参考枚举SciChartsViewAlignmentFlag
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetAxisShadesVisible(int r, int g, int b, bool isVisiable, SciChartsViewAlignmentFlag alignType);

    /*********************************************************************************************************************
    Function：SetAxisLabelsAngle
    Description：根据alignType选择指定的坐标轴设置坐标轴刻度值角度
    Input:
    angle                      刻度值旋转角度
    alignType                  选定已添加的坐标轴，参考枚举SciChartsViewAlignmentFlag
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetAxisLabelsAngle(int angle, SciChartsViewAlignmentFlag alignType);

    /*********************************************************************************************************************
    Function：SetAxisGridLineVisible
    Description：根据alignType选择指定的坐标轴设置网格线是否可见
    Input:
    isVisible                  true:可见  false:不可见
    alignType                  选定已添加的坐标轴，参考枚举SciChartsViewAlignmentFlag
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetAxisGridLineVisible(bool isVisible, SciChartsViewAlignmentFlag alignType);

    /*********************************************************************************************************************
    Function：RemoveAxis
    Description：移除指定的坐标轴
    Input:
    alignType                  选定已添加的坐标轴，参考枚举SciChartsViewAlignmentFlag
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long RemoveAxis(SciChartsViewAlignmentFlag alignType);

	/*********************************************************************************************************************
	Function：setAxisColor
	Description：设置对应的轴颜色
	Input:
	r g b                    颜色
	alignType                  选定已添加的坐标轴，参考枚举SciChartsViewAlignmentFlag
	Return: 返回0表示成功，其他返回值见错误码
	*********************************************************************************************************************/
	long setAxisColor(int r, int g, int b, SciChartsViewAlignmentFlag alignType);

    /*********************************************************************************************************************
    Function：AddMarkLine
    Description：添加标记线，该标记线基于数据名对应的坐标系
    Input:
    value                         标记线对应的值
    text                           标记线显示的文本，最后标记线旁显示的文本为text+value
                                      (比如：text为"CL=",value为0.5，则显示"CL=0.5")
    r g b                           标记线颜色
    type                           标记线类型，参考枚举SciChartsViewMarkLineType
    dataName                 数据名
	lineWidth				线宽 默认为2
	penStyle				线型 默认为dashLine
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
	long AddMarkLine(double value, SciVar text, int r, int g, int b, SciChartsViewMarkLineType type, SciVar dataName, int lineWidth=2, SciChartsViewMarkLinePenStyle penStyle=DashLine);

	/*********************************************************************************************************************
	Function：AddMarkLine
	Description：添加标记线，该标记线基于数据名对应的坐标系，这个重载函数针对于上下可浮动的标记线
	Input:
	pointArray                     对应的每个点数组
	text                           标记线显示的文本，最后标记线旁显示的文本为text+value
	(比如：text为"CL",value为0.5，则显示"CL=0.5")
	r g b                           标记线颜色
	dataName                 数据名
	lineWidth				线宽 默认为2
	penStyle				线型 默认为dashLine
	Return: 返回0表示成功，其他返回值见错误码
	*********************************************************************************************************************/
	long AddMarkLine(SciPointArray &pointArray, SciVar text, int r, int g, int b, SciVar dataName, int lineWidth = 2, SciChartsViewMarkLinePenStyle penStyle = DashLine);

	/*********************************************************************************************************************
	Function：AddBackgroundColor
	Description：添加图表背景颜色
	Input:
	dataName                 数据名
	beginValue               描绘的Y轴起始值
	endValue				 描绘的Y轴结束值
	r g b					 背景颜色
	Return: 返回0表示成功，其他返回值见错误码
	*********************************************************************************************************************/
	long AddBackgroundColor(SciVar dataName, double beginValue, double endValue, int r, int g, int b);

    /*********************************************************************************************************************
    Function：AddSeries
    Description：添加数据，对应饼图一个片
    Input:
    dataName                 数据名
    value                    数值数据
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long AddSeries(SciVar dataName, SciVar value);

    /*********************************************************************************************************************
    Function：AddSeries
    Description：添加数据，对应柱形图
    Input:
    dataName                  数据名
    valueArray                数组数据
    barType                   柱形图类型，参考枚举 SciChartsViewBarType
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
	long AddSeries(SciVar dataName, SciVarArray &valueArray, SciChartsViewBarType barType, SciChartsViewBarLabelsPosition labelsPosition = Center);

    /*********************************************************************************************************************
    Function：AddSeries
    Description：添加数据，对应折线图、曲线图、散点图
    Input:
    dataName                 数据名
    pointArray               点数组数据
    seriesType               图表类型，参考枚举 SciChartsViewSeriesType
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long AddSeries(SciVar dataName, SciPointArray &pointArray, SciChartsViewSeriesType seriesType);

    /*********************************************************************************************************************
    Function：AddSeries
    Description：添加数据，对应箱型图
    Input:
    dataName                 数据名
    matrix                   二维数据(长度可不一致)
    Return: 返回0表示成功，其他返回值见错误码
    Others：                   数据中一列表示一个箱子
    *********************************************************************************************************************/
    long AddSeries(SciVar dataName, QVector<QVector<double>> &matrix);

    long AppendData(SciPoint &point, SciVar dataName);
    long AppendData(SciPointArray &pointArray, SciVar dataName);


    /*********************************************************************************************************************
    Function：SetSeriesColor
    Description：根据数据名设置图表对应的颜色
    Input:
    r g b                    颜色
    dataName                 数据名
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetSeriesColor(int r, int g, int b, SciVar dataName);

    /*********************************************************************************************************************
    Function：AttachAxis
    Description：将数据绑定坐标轴
    Input:
    dataName                 数据名
    alignType                  选定已添加的坐标轴，参考枚举SciChartsViewAlignmentFlag
    Return: 返回0表示成功，其他返回值见错误码
    Others：                   不支持饼图
    *********************************************************************************************************************/
    long AttachAxis(SciVar dataName, SciChartsViewAlignmentFlag alignType);

    /*********************************************************************************************************************
    Function：SetBarWidth
    Description：设置柱形图柱子宽度，默认为0.5；1表示一个柱子之间无间隔，可用于构建直方图
    Input:
    width                    柱子宽度
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetBarWidth(double width);

    /*********************************************************************************************************************
    Function：SetScatterShape
    Description：设置散点图点的形状
    Input:
    size                            点大小
    markerType               点样式，参考枚举SciChartsViewMarkerType
    dataName                 数据名
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetScatterShape(double size, SciChartsViewMarkerType markerType, SciVar dataName);

    /*********************************************************************************************************************
    Function：SetLineShape
    Description：设置直/折线的形状
    Input:
    linewidth                   线宽
    dataName                 数据名
    isDotted                    true--虚线  false--实线
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetLineShape(int linewidth, SciVar dataName, bool isDotted);//须判断series是否为Line或者Spline

	/*********************************************************************************************************************
	Function：setLinePointLableVisiable
	Description：设置直/折线的点位信息是否显示
	Input:
	isVisible                   是否显示
	dataName                 数据名
	Return: 返回0表示成功，其他返回值见错误码
	*********************************************************************************************************************/
	long setLinePointLableVisiable(bool isVisible, SciVar dataName);

	/*********************************************************************************************************************
	Function：setLinePointLableColorStyle
	Description：设置直/折线的点位信息颜色，字体样式
	Input:
	font                   字体样式
	dataName                 数据名
	Return: 返回0表示成功，其他返回值见错误码
	*********************************************************************************************************************/
	long setLinePointLableColorStyle(int r, int g, int b,QFont &font, SciVar dataName);

    /*********************************************************************************************************************
    Function：SetPieLabelVisiable
    Description：设置饼图标签是否可见
    Input:
    isVisible                   true--可见 false--不可见
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetPieLabelVisiable(bool isVisible);

	/*********************************************************************************************************************
	Function：RemoveBackgroundColor
	Description：清除数据名对应的背景
	Input:
	dataName                 数据名
	Return: 返回0表示成功，其他返回值见错误码
	*********************************************************************************************************************/
	long RemoveBackgroundColor(SciVar dataName);

    /*********************************************************************************************************************
    Function：RemoveSeries
    Description：清除数据名对应的图
    Input:
    dataName                 数据名
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long RemoveSeries(SciVar dataName);

    /*********************************************************************************************************************
    Function：RemoveAllSeries
    Description：清除所有数据
    *********************************************************************************************************************/
    void RemoveAllSeries(void);

    /*********************************************************************************************************************
    Function：SetOneColumnOfBarColor
    Description：根据数据名设置图表对应的颜色
    Input:
    r g b                    颜色
    cols                     整型数组，设置第n列bar的颜色
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetColumnsOfBarColor(int r, int g, int b, SciVarArray cols);

    /*********************************************************************************************************************
    Function：SetContentsMargins
    Description：设置图表距边界距离
    Input:
    left                    左边距
    top                     上边距
    right                   右边距
    bottom                  下边距
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long SetContentsMargins(double left, double top, double right, double bottom);

	/*********************************************************************************************************************
	Function：mapToSeriesValue
	Description：获取图像上点对应的数据值
	Input:
	X						X坐标
	y						y坐标
	realx					点对应的x坐标值
	realy					点对应的y坐标值
	Return: 返回0表示成功，其他返回值见错误码
	*********************************************************************************************************************/
	long mapToSeriesValue(double x, double y, double *realx,double *realy);

	/*********************************************************************************************************************
	Function：RegisterMessageCB
	Description：注册回调函数，返回鼠标移动的坐标值和对应图表上的坐标
	Input:
	func	注册函数回调函数
	Return: 返回0表示成功，其他返回值见错误码
	*********************************************************************************************************************/
	long RegisterMessageCB(void(*func)(QPoint, QPointF));

private:
    void* pVar;
};

#endif // SCICHARTSVIEW_H
