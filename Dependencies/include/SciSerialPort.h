#pragma once
#include <vector>

#define SCISERIALBUFLENGTH 30000//串口单次可读取最大长度
#define SCIERRORBUFSIZE 1024 //串口错误信息字符串获取buffer大小

enum Baud {SCI_CBR_110,SCI_CBR_300,SCI_CBR_600,SCI_CBR_1200,SCI_CBR_2400,SCI_CBR_4800,SCI_CBR_9600, SCI_CBR_14400,SCI_CBR_19200, SCI_CBR_38400,SCI_CBR_56000, SCI_CBR_57600, SCI_CBR_115200, SCI_CBR_128000, SCI_CBR_256000};

enum Parity {SCI_NONE, SCI_ODD, SCI_EVEN, SCI_MARK, SCI_SPACE};

enum DataBits {SCI_5BIT, SCI_6BIT,SCI_7BIT, SCI_8BIT};

enum Stopbits {SCI_ONE, SCI_ONE5, SCI_TWO};

enum FlowCtrl {SCI_NULL, SCI_HARDWARE, SCI_SOFTWARE};

class SerialPort;
class SciVarArray;



namespace SCIMV
{
	class __declspec(dllexport) SciSerialPort
	{
	private:

		SerialPort *SciPort;
	public:
		int m_SerialIndex;

	public:
		SciSerialPort(void);
		~SciSerialPort(void);

		//bool QuerySerialInfo(SciVarArray &listSerial);

		/************************************************************************
		Function: QuerySerialInfo
		Description: 枚举串口名
		Parameters:
		[out] listSerial: 获取的所有串口名列表
		Return : 成功返回0， 失败见错误码
		************************************************************************/
		bool SciSerialPort::QuerySerialInfo(std::vector<std::string> &listSerial);



		/************************************************************************
		Function: SciInitPort
		Description: 打开串口
		Parameters:
		[in] port		: 串口号
		[in] baud		: 波特率
		[in] parity		: 校检位
		[in] databits	: 数据位
		[in] stopbits	: 停止位
		[in] flowCtrl	: 流控制
		Return : 成功返回true， 失败false
		************************************************************************/
		bool InitPort(int port, int baud, int parity, int databits, int stopbits, int flowCtrl);




		/************************************************************************
		Function: SciInitPort
		Description: 打开串口
		Parameters:
		[in] port		: 串口号
		[in] baud		: 波特率
		[in] parity		: 校检位
		[in] databits	: 数据位
		[in] stopbits	: 停止位
		[in] flowCtrl	: 流控制
		Return : 成功返回true， 失败false
		************************************************************************/
		bool InitPort(const char* port, int baud, int parity, int databits, int stopbits, int flowCtrl);




		/************************************************************************
		Function: isOpen
		Description: 串口打开状态
		Return : 已打开返回true， 未打开返回false
		************************************************************************/
		bool IsOpen();




		/************************************************************************
		Function: SciSetReadTimeOuts
		Description: 设置读超时
		Parameters:
		[in] readTimeout : 读超时时间
		Return : 成功返回0， 失败见错误码
		************************************************************************/
		bool SetReadTimeOuts(int readTimeout);




		/************************************************************************
		Function: SciSetWriteTimeOuts
		Description: 设置写超时
		Parameters:
		[in] writeTimeout : 写超时时间
		Return : 成功返回0， 失败见错误码
		************************************************************************/
		bool SetWriteTimeOuts(int writeTimeout);


		/************************************************************************
		Function: ClearRXBuffer
		Description: 清除输入输出所有缓冲区，放弃所有串口输入输出操作
		Parameters:

		Return : 无。
		************************************************************************/
		void ClearRXBuffer();



		/************************************************************************
		Function: SciReadToPort
		Description: 读串口接收的字符串
		Parameters:
		[out] pBuffer : 串口接收到的字符串
		[out] length  : 串口接收到的字符串的长度
		Return : 成功返回0， 失败见错误码
		************************************************************************/
		bool ReadToPort(char *pBuffer, int *length);




		/************************************************************************
		Function: SciWriteToPort
		Description: 写串口发出的字符串
		Parameters:
		[in] pBuffer : 串口发出到的字符串
		[in] length  : 串口发出到的字符串的长度
		Return : 成功返回0， 失败见错误码
		************************************************************************/
		bool WriteToPort(const char *pBuffer, int length = 0);



		/************************************************************************
		Function: SciClosePort
		Description: 关闭串口
		Parameters:
		Return : 成功返回0， 失败见错误码
		************************************************************************/
		bool ClosePort(void);




		///************************************************************************
		//Function: getLastError
		//Description: 获取最后一次错误信息
		//Parameters:
		//	char* &ErrorInfo 错误详细信息字符串输出，错误信息缓存最大长度1024 byte
		//Return : 无错误返回0， 有错误返回错误详细信息
		//************************************************************************/
		//long getLastError(char* &ErrorInfo);

		/************************************************************************
		Function: getLastError
		Description: 获取最后一次错误信息
		Parameters:
		Return : 
			无错误返回""， 有错误返回错误详细信息描述字符串
		************************************************************************/
		const char* getLastError();





		/************************************************************************
		Function: EnableTimeoutBlock
		Description: 使能超时等待功能
		Parameters:
		[in] bState : 使能和去能超时等待功能，true:使能。 false :去能。
		Return :无
		************************************************************************/
		void EnableTimeoutBlock(bool bState);
	};




	////////////////////////////////////////////////////////////////////////////////////////////KS20200421
	class _declspec(dllexport) SciSerialPortArray
	{
	public:
		SciSerialPortArray(void);
		SciSerialPortArray(const SciSerialPortArray& SerialPortArray);
		~SciSerialPortArray(void);

	public:
		int Length() const;
		void Append(SciSerialPort& tcp);
		void Append(SciSerialPortArray& SerialPortArray);
		void Remove(int index);
		void Select(int index, SciSerialPort** tcp) const;
		void Replace(int index, SciSerialPort& tcp);
		void Insert(int index, SciSerialPort& tcp);
		void Clear();
		void Swap(int i, int j);

	public:
		SciSerialPort* operator [] (int index) const;
		SciSerialPortArray& operator = (const SciSerialPortArray& SerialPortArray);

	public:
		void*  m_pData;
	};


}
