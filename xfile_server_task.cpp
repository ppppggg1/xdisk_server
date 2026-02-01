#include "xfile_server_task.h"
#include "xmsg.h"
#include "xtools.h"
#include <iostream>
using namespace std;
void XFileServerTask::ReadCB(const XMsg* msg)
{
	cout << "服务器收到客户端发来的消息" << endl;
	switch (msg->type)
	{
	case MSG_GETDIR:
		
		cout << "type: MSG_GETDIR	read message:   " << msg->data << endl;
		this->GetDir(msg);
		break;
	default:
		break;
	}
}

void XFileServerTask::GetDir(const XMsg* msg)
{
	cout << "服务器给客户端发送消息" << endl;
	//判断指针不能为空
	if (!msg->data)return;

	string dir = GetDirData(msg->data);
	XMsg resmsg;
	resmsg.type = MSG_DIRLIST;
	resmsg.size = dir.size() + 1;
	resmsg.data = (char*)dir.c_str();
	cout << "type: MSG_DIRLIST	write message: " << dir << endl;
	this->WriteCB(&resmsg);
}
