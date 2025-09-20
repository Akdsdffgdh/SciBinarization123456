// SciFastLoggerPrivate.h

#pragma once

#ifdef __linux__
#define SCI_DLL_EXPORTS __attribute__((visibility("default")))
#elif _WIN32
#define SCI_DLL_EXPORTS __declspec(dllexport)
#elif _WIN64
#define SCI_DLL_EXPORTS __declspec(dllexport)
#endif

//#define SCI_ERR_LOG_WRITE_BAD   104013001       //log write bad 日志写入失败
namespace SCIMV
{
	class SCI_DLL_EXPORTS SciFastLoggerPrivate
	{

	public:
		/**********************************************************************************************
		Function: SciFastLoggerPrivate
		一个循环2000行 单行日志最大可接收1000字符 3秒心跳包
		日志会在调用的exe里生成fastlog文件（SciVision_开头），如出现写入异常或想清空历史数据打开任务管理器杀死FastLoggerDaemon.dll
		**********************************************************************************************/
		SciFastLoggerPrivate();

		~SciFastLoggerPrivate();
		/**********************************************************************************************
		Function: Log
		Description: 日志信息写入。
		Input:Data:			写入的数据
			  moduleName	log调用的当前模块名
			  funtionName   log调用的当前函数
			  codeline		行号(可以使用宏__LINE__)
		Return: 成功返回SCI_OK(0)，写入失败返回SCI_ERR_LOG_WRITE_BAD(104013001)。
		**********************************************************************************************/
		long Log(const char*Data, const char*moduleName, const char *funtionName, int codeline);
		/**********************************************************************************************
		Function: GetInstance
		Description: 获取静态成员对象地址。
	    建议使用该函数写日志  SciFastLoggerPrivate::GetInstance()->Log("start","SciFastLoggerPrivate","Log",__LINE__)
		**********************************************************************************************/
		static SciFastLoggerPrivate *GetInstance();

	     
		
	private:
	static SciFastLoggerPrivate instance;
	void* pVar;
	
	};
}

