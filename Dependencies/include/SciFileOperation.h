#ifndef SCIFILEOPERATION_H
#define SCIFILEOPERATION_H

#define DLL_EXPORTS
#ifdef DLL_EXPORTS
#define SCI_DLL_EXPORTS __declspec(dllexport)
#endif

#include <QVariant>
#include <vector>

#include "SciData.h"
#include "cv.h"


#define SCI_ERR_XML_NODE_NOT_FIND            				11602001 			//The node cannot be found
#define SCI_ERR_XML_ELEMENT_NOT_FIND            			11602002 			//The element cannot be found
#define SCI_ERR_XML_ELEMENT_CONVERSION          			11602003				 //Element type error
#define SCI_ERR_XML_STARTEND_NOT_MATCH          			11602004 			//The XML document format does not match
#define SCI_ERR_XML_FILE_NOT_OPEN               			11602005 			//File opening failed
#define SCI_ERR_XML_FILE_READ                   			11602006 			//XML file parse error, incorrect element name or node name
#define SCI_ERR_XML_ELEMENT_TOO_LITTLE          			11602007 			//XML has too little content
#define SCI_ERR_XML_ELEMENT_NULL                			11602008 			//The XML memory element is empty
#define SCI_ERR_XML_STORAGE_NOT_ENOUGH          			11602009 			//Insufficient memory space to allocate space
#define SCI_ERR_SETTINGS_ACCESS                 			11602010 			//Access error occurs; For example, write to a read-only file
#define SCI_ERR_SETTINGS_FORMAT                 			11602011 			//Format error; For example, loading an ini file in the wrong format
#define SCI_ERR_XML_MAT_DATA                    			11602012 			//Mat's data length does not match its type


class SCI_DLL_EXPORTS SciSettings
{
public:
    SciSettings(const QString &file = "settings.ini", const bool isLock = false);
    ~SciSettings();

    void Clear();//清除所有键值
    void Sync();//即刻保存，一般在析构函数和事件循环定期自动调用此函数，所以通常不需要自己调用
    int Status() const;//返回当前状态，0表示无错误，其它参考SCI_ERR

    /*********************************************************************************************************************
    Function：BeginGroup
    Description：为当前组附加前缀
    Calls : 在调用EndGroup()前，读写的键值对都将在该组下。
    Input:
        prefix		组名
    Others:	AllKeys()，ChildKeys()，ChildGroups()的查询都将基于该组下。
            默认情况下不设置任何组。
            使用组可以避免一遍又一遍地键入相同的设置路径。
    Example:
        settings.BeginGroup("mainwindow");
        settings.SetValue("size", win->size());
        settings.SetValue("fullScreen", win->isFullScreen());
        settings.EndGroup();

        settings.BeginGroup("outputpanel");
        settings.SetValue("visible", panel->isVisible());
        settings.EndGroup();

        以上代码等效于：
        settings.SetValue("mainwindow/size", win->size());
        settings.SetValue("mainwindow/fullScreen", win->isFullScreen());
        settings.SetValue("outputpanel/visible", panel->isVisible());

        生成了三个键值对如下
        __________________
        [mainwindow]
            size = xxx
            fullScreen = xxx
        [outputpanel]
            visible = xxx
    *********************************************************************************************************************/
    void BeginGroup(const QString &prefix);
    void EndGroup();
    QString Group() const;//返回当前所在的组名

    /*********************************************************************************************************************
    Function：BeginWriteArray
    Description：为当前组添加前缀，并开始写大小为size的数组。如果大小为-1（默认值），系统会自动根据索引的数目确定。
    Calls : 在调用EndArray()前，写入的键值对都将在该组下。
    Input:
        prefix		组名
        size           数组大小
    Others:	如果有许多同名key，可以使用数组实现更容易。
    Example:
        settings.BeginWriteArray("test");
        for (int i=0; i<5; i++)
        {
            settings.SetArrayIndex(i);
            settings.SetValue("key", "value");
        }
        settings.EndArray();

        生成了三个键值对如下
        __________________
        [test]
        size=5
        1\key=value
        2\key=value
        3\key=value
        4\key=value
        5\key=value
    *********************************************************************************************************************/
    void BeginWriteArray(const QString &prefix, int size = -1);

    /*********************************************************************************************************************
    Function：BeginReadArray
    Description：为当前组添加前缀，并开始从数组中读取
    Calls : 在调用EndArray()前，读取的键值对都将在该组下。
    Input:
        prefix		组名
    Return：
        返回数组大小
    Example:
        QVector <QString> valueList;
        int size = settings.BeginReadArray("test");
        for (int i=0; i<size; i++)
        {
            settings.SetArrayIndex(i);
            valueList.append(settings.GetValue("key").toString());
        }
        settings.EndArray();

    *********************************************************************************************************************/
    int BeginReadArray(const QString &prefix);
    void EndArray();
    void SetArrayIndex(int i);

    /*********************************************************************************************************************
    Function：AllKeys
    Description：获取所有键值
    Calls : 如果在前面调用了BeginGroup(),那么只获取该组下的key;
            ChildKeys()、ChildGroups()与BeginGroup()的使用方法同上。
    Return：
        返回键值数组
    *********************************************************************************************************************/
    QStringList AllKeys() const;
    //返回所有顶层key，例如对键值"fridge/color  fridge/size  sofa  tv", 则获取的键是"sofa  tv"；
    QStringList ChildKeys() const;
    //返回所有顶层组名，例如对键值"fridge/color  fridge/size  sofa  tv", 则获取的组是"fridge"；
    QStringList ChildGroups() const;

    bool IsWritable() const;//查询文件是否可写

    void SetValue(const QString &key, const QVariant &value);//设置键值对
    QVariant GetValue(const QString &key, const QVariant &defaultValue = QVariant()) const;//获取键对应的值

    void Remove(const QString &key);//删除某个键值对
    bool Contains(const QString &key) const;//查询是否包含某个键值对

    QString FileName() const;//返回文件名(包含路径)

private:
    void* pVar;
};

class SCI_DLL_EXPORTS SciXmlNode
{
public:
    /*********************************************************************************************************************
    Function: SciXmlNode
    Description：节点构造函数
    Example:
        SciXmlWriter writer;
        writer.Init("file", "Root");
        SciXmlNode *node = writer.rootNode;
        node->AddQStringElement("aaaa", "1111");
        SciXmlNode childNode;
        node->AppendChildNode("Child", &childNode);
        childNode->AddQStringElement("bbbb", "2233");
        writer.Write();
    *********************************************************************************************************************/
    SciXmlNode(const QString & nodeName="Root");
    ~SciXmlNode(void);

    long GetNodeName(QString* nodeName);

    /*********************************************************************************************************************
    Function: AppendChildNode
    Description：添加子节点
    Calls : 要在该节点下填加数据结构，需先AppendChildNode后再添加元素或节点
    Input:
        childNode		子节点名
    Output:
        childNode			输出子节点
    Others: 类似的，函数AppendMatNode,AppendSciVarNode,AppendSciVarArrayNode
        方便的可添加Mat，SciVar，SciVarArray类型的节点
    *********************************************************************************************************************/
    long AppendChildNode(const QString &childName, SciXmlNode *childNode);
    long AppendMatNode(const QString &childName, const cv::Mat &mat, SciXmlNode *childNode);
    long AppendSciVarNode(const QString &childName, const SciVar &var, SciXmlNode *childNode);
    long AppendSciVarArrayNode(const QString &childName, const SciVarArray &arr, SciXmlNode *childNode);

    /*********************************************************************************************************************
    Function:FindChildNode
    Description：通过childName寻找该节点下的子节点
    Calls : 若该节点下存在多个同名节点，则可通过index选择相应的子节点，index=0表示第一个同名节点
    Input
        childName		子节点名
        index				下标
    Output:
        childNode			输出子节点
    Return: 返回0表示成功，其他返回值见错误码
    Others:	调用FindMatNode、FindSciVarNode、FindSciVarArrayNode即可从xml文件中读取并获取
            相应的对象
     Example:
        SciXmlReader reader;
        reader.Init(file);
        reader.Parse();

        QString element1;
        reader.rootNode->GetQStringElement("aaaa", &element1);

        SciXmlNode childNote;
        reader.rootNode->FindChildNode("Child", &childNote);

        QString element2;
        childNote->GetQStringElement("bbbb", &element2);
    *********************************************************************************************************************/
    long FindChildNode(const QString &childName, SciXmlNode *childNode, int index=0);
    long FindMatNode(const QString &childName, SciXmlNode *childNode, cv::Mat *mat, int index=0);
    long FindSciVarNode(const QString &childName, SciXmlNode *childNode, SciVar *var, int index=0);
    long FindSciVarArrayNode(const QString &childName, SciXmlNode *childNode, SciVarArray *arr, int index=0);

    /*********************************************************************************************************************
    Function：AddQStringElement
    Description：该节点添加QString类型的文本
    Input:
        elementName		元素名
        value				元素值，即文本值
    Others:	类似的AddxxxxElement函数是添加不同类型的文本
    *********************************************************************************************************************/
    void AddQStringElement(const QString &elementName, const QString &value);
    void AddBoolElement(const QString &elementName, const bool &value);
    void AddIntElement(const QString &elementName, const int &value);
    void AddIntArrayElement(const QString &elementName, const std::vector<int> &value);
    void AddFloatElement(const QString &elementName, const float &value);
    void AddFloatArrayElement(const QString &elementName, const std::vector<float> &value);
    void AddDoubleElement(const QString &elementName, const double &value);
    void AddDoubleArrayElement(const QString &elementName, const std::vector<double> &value);
    void AddCharElement(const QString &elementName, const char &value);
    void AddCharArrayElement(const QString &elementName, const std::vector<char> &value);
    void AddWCharElement(const QString &elementName, const wchar_t &value);
    void AddWCharArrayElement(const QString &elementName, const wchar_t* value);
    void AddWCharArrayElement(const QString &elementName, const std::vector<wchar_t> &value);
    void AddPointElement(const QString &elementName, const cv::Point &value);
    void AddPoint2fElement(const QString &elementName, const cv::Point2f &value);
    void AddPoint2dElement(const QString &elementName, const cv::Point2d &value);
    void AddPointArrayElement(const QString &elementName, const std::vector<cv::Point> &value);
    void AddPoint2fArrayElement(const QString &elementName, const std::vector<cv::Point2f> &value);
    void AddPoint2dArrayElement(const QString &elementName, const std::vector<cv::Point2d> &value);
    void AddSciPointArrayElement(const QString &elementName, const SciPointArray &value);

    /*********************************************************************************************************************
    Function：GetQStringElement
    Description：通过elementName获取该节点对应元素的文本
    Calls : 注意该函数只能搜索该节点下的元素，不包含子节点的元素
              若该节点下存在多个同名元素，则可用index选择对应序号的元素，index=0表示第一个同名元素
    Input:
        elementName		元素名
        index					下标
    Output:
        value			输出元素值
    Return: 返回0表示成功，其他返回值见错误码
    Others:	类似的GetxxxxElement函数是获得不同类型的value，值得注意的是调用函数 \
    GetWCharArrayElement(const QString &elementName, wchar_t *&value, int index=0) \
    须记得用free()释放wchar_t*, 不然会造成内存泄漏
    *********************************************************************************************************************/
    long GetQStringElement(const QString &elementName, QString *value, int index=0);
    long GetBoolElement(const QString &elementName, bool *value, int index=0);
    long GetIntElement(const QString &elementName, int *value, int index=0);
    long GetIntArrayElement(const QString &elementName, std::vector<int> *value, int index=0);
    long GetFloatElement(const QString &elementName, float *value, int index=0);
    long GetFloatArrayElement(const QString &elementName, std::vector<float> *value, int index=0);
    long GetDoubleElement(const QString &elementName, double *value, int index=0);
    long GetDoubleArrayElement(const QString &elementName, std::vector<double> *value, int index=0);
    long GetCharElement(const QString &elementName, char *value, int index=0);
    long GetCharArrayElement(const QString &elementName, std::vector<char> *value, int index=0);
    long GetWCharElement(const QString &elementName, wchar_t *value, int index=0);
    ////使用wchar_t *作形参须注意的是该指针用完后须调用free释放
    long GetWCharArrayElement(const QString &elementName, wchar_t *&value, int index=0);
    long GetWCharArrayElement(const QString &elementName, std::vector<wchar_t> *value, int index=0);
    long GetPointElement(const QString &elementName, cv::Point *value, int index=0);
    long GetPoint2fElement(const QString &elementName, cv::Point2f *value, int index=0);
    long GetPoint2dElement(const QString &elementName, cv::Point2d *value, int index=0);
    long GetPointArrayElement(const QString &elementName, std::vector<cv::Point> *value, int index=0);
    long GetPoint2fArrayElement(const QString &elementName, std::vector<cv::Point2f> *value, int index=0);
    long GetPoint2dArrayElement(const QString &elementName, std::vector<cv::Point2d> *value, int index=0);
    long GetSciPointArrayElement(const QString &elementName, SciPointArray *value, int index=0);

public:
    friend class SciXmlWriter;
    friend class SciXmlReader;

private:
    void *pVar;
};

class SCI_DLL_EXPORTS SciXmlWriter
{
public:
    SciXmlWriter(const QString &file = "SciXml.xml", const QString &rootNodeName = "Root", const bool isLock = false);
    ~SciXmlWriter(void);

    /*********************************************************************************************************************
    Function: Init
    Description：SciXmlWriter初始化
    Calls : 如只调用构造函数SciXmlWriter(void)后须调用该函数进行初始化；
             如调用构造函数SciXmlWriter(const QString &file, const QString &rootNodeName) \
                则不需要调用该函数
    Input:
        file		xml文件名
        rootNodeName 根节点名
    *********************************************************************************************************************/
    void Init(const QString &file, const QString &rootNodeName, const bool isLock = false);

    /*********************************************************************************************************************
    Function: Write
    Description：生成xml文件
    Calls : 完成xml节点内容后须调用该函数生成xml文件，否则不生成xml文件。
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long Write(void);

public:
    SciXmlNode *rootNode;

private:
    void *pVar;
};

class SCI_DLL_EXPORTS SciXmlReader
{
public:
    SciXmlReader(const QString &file = "SciXml.xml");
    ~SciXmlReader(void);

    /*********************************************************************************************************************
    Function: Init
    Description：SciXmlReader初始化
    Calls : 如只调用构造函数SciXmlReader(void)后须调用该函数进行初始化；
            如调用构造函数SciXmlReader(const QString &file)则不需要调用该函数
    Input:
        file		xml文件名
    *********************************************************************************************************************/
    void Init(const QString &file);

    /*********************************************************************************************************************
    Function: Parse
    Description：解析xml文件
    Calls : 要获取节点内容前须调用该函数解析，否则无法获取。
    Return: 返回0表示成功，其他返回值见错误码
    *********************************************************************************************************************/
    long Parse(void);

public:
    SciXmlNode *rootNode;

private:
    void *pVar;
};


#endif // SCIFILEOPERATION_H

