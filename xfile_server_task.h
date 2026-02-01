#ifndef XFILE_SERVER_TASK_H
#define XFILE_SERVER_TASK_H
#include "xcom_task.h"



class XFileServerTask : public XComTask
{
public:
	//接收消息回调函数
	virtual void ReadCB(const XMsg* msg);
	XFileServerTask() {};
private:
	//处理目录获取的消息，返回目录列表
	void GetDir(const XMsg* msg);
};

#endif