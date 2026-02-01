#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include "xthread_pool.h"
#include "xserver_task.h"
#include "xfile_server_task.h"
#include <thread>
using namespace std;
#ifdef _WIN32
#include <windows.h>
#else
#include <signal.h>
#endif
static void ListenCB(int sock, struct sockaddr* addr, int socklen, void* arg)
{
	auto task = new XFileServerTask();
	task->set_sock(sock);
	XThreadPool::Get()->Dispatch(task);
	cout << "listencb in main!!" << endl;
}
int main(int argc, char* argv[])
{
#ifdef _WIN32
	WSAData wsa;
	WSAStartup(MAKEWORD(2, 2), &wsa);
#else
	//使用断开连接的socket，会发出此信号，所以要屏蔽此信号
	//防止程序退出
	if (signal(SIGPIPE, SIG_IGN) == SIG_ERR)
	{
		return 1;
	}
#endif
	//从命令行获取端口号和线程数量
	int server_port = 21002;
	int server_count = 10;
	if (argc > 1)
	{
		server_port = atoi(argv[1]);
	}
	if (argc > 2)
	{
		server_count = atoi(argv[2]);
	}
	if (argc == 1)
	{
		cout << "xdisk_server port thread_count" << endl;
	}
	//初始化线程池
	XThreadPool::Get()->Init(server_count);
	XThreadPool server_pool;
	//用于监听的线程池
	server_pool.Init(1);
	auto task = new XServerTask();
	task->set_server_port(server_port);
	task->ListenCB = ListenCB;
	//将监听任务分发出去
	server_pool.Dispatch(task);
	while (1)
	{
		this_thread::sleep_for(chrono::seconds(10));
	}
#ifdef _WIN32
	
#else
#endif
	return 0;
}